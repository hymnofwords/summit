---
id: DS-04.05
title: "Linked lists and when std::list helps"
level: L3
hard: false
prereqs: [DS-04.04]
cues: ["linked list", "doubly linked list", "std::list", "std::forward_list", "splice", "sentinel node", "next and prev arrays", "insert in the middle in O(1)", "erase with an iterator", "iterator stability", "reverse a linked list", "text editor cursor", "list vs vector", "when to use list", "delete from a sequence and join neighbours"]
---

> [!story] A treasure hunt of clue cards
> A scout leader hides a treasure and sets a trail. At the start is a card that says "look under the third bench". Under the bench is another card that says "find the red gate". And so on, until the last card shows the treasure. No card knows its **number** in the trail. Each one knows only where the next card is. If the leader wants to add a new stop between two existing ones, she does not renumber anything. She writes a new card whose clue points at the old next stop, and she changes one old card to point at the new one. Removing a stop is the same: the card before it is rewritten to point at the card after it.
>
> The price: if a scout wants the 40th stop, she has to follow every card from the start. A trail is easy to change and slow to look into.

This is the **linked list**. In contest code it is the structure that people expect to need more often than they do. This section shows what it does well (cheap insert and erase at a known place, iterators that never break), what it does badly (no random access, scattered memory), how to build one in two arrays so that no pointers are needed, and how `std::list` and `std::forward_list` fit. The last topic of the lesson is when you should reach for it, and the usual answer is "rarely, but there are a few jobs where nothing else is as good."

### The picture: clue cards

> [!picture] A trail of clue cards
> Every card holds a value and a pointer to the next card, and in the doubly linked version also a pointer to the previous one. A card at a known place can be added or removed by rewriting a few pointers. The cards are scattered over the camp site, so there is no formula to jump to the 40th. A special first card, the **sentinel**, stands for both ends of the trail. With a sentinel there are no special cases for an empty trail or for the first and last stops.
>
> | In the trail | In C++ |
> |---|---|
> | a clue card | a node: `value`, `next`, `prev` |
> | "the next stop is under the third bench" | the `next` link: an index or a pointer |
> | the card at the start of the trail | the head, or in a ring, the sentinel |
> | inserting a stop | two or four links change, nothing moves |
> | removing a stop | the neighbours are linked to each other |
> | counting to the 40th stop | following 40 links: `O(k)` |
> | the cards scattered over the camp | nodes at unrelated addresses: poor cache use |

![Four clue cards in a row, with arrows to the next card above and to the previous card below. Below, a new card 15 is inserted between 10 and 20 by redirecting four links.](img/clues.svg)

### The idea in plain words

A **singly linked list** has one pointer per node, `next`. A **doubly linked list** has two, `next` and `prev`, so that you can step in both directions and remove a node you hold without searching for its predecessor [[book:CLRS:352|(CLRS §10.2)]].

What costs what, if you already hold the position:

- **Insert after a node** `p`: create the node, set its `next` to `p`'s old next, set its `prev` to `p`, and fix the two neighbours. `O(1)`.
- **Erase a node** `p`: set `next[prev[p]] = next[p]` and `prev[next[p]] = prev[p]`. `O(1)`.
- **Find the** `k`**-th element, or search for a value:** follow the links. `O(k)`, or `O(n)`.

Compare a `vector`: an insert in the middle shifts every later element, `O(n)`, but reading element `k` is `O(1)`. The list and the vector are opposites. Which one wins depends on which operation you do a million times.

**The sentinel trick.** Without a sentinel, every insert and erase needs a test for "is this the first node?" and "is this the last?". With a dummy node at place 0 that stands for both ends, the list is a **ring**: the next of the last node is the sentinel, and the next of the sentinel is the first node. The two link updates above then work for every case, including an empty list, where the sentinel points at itself.

**Linked lists in arrays.** Contest programmers rarely allocate nodes with `new`. They keep `value`, `next` and `prev` in three vectors, and the "pointer" is an index. A node number is assigned when it is created and never reused, so an erased node leaves a hole in the arrays and nothing else changes. This gives the speed of an array and the freedom of a list, and the code is short.

`std::list` is a doubly linked list with a sentinel inside, with an iterator interface. Its extras:

- **Iterators and references stay valid** when you insert or erase other elements. Only an iterator to an erased element dies. A `vector` iterator dies on any reallocation.
- `splice` moves elements from one list to another in `O(1)` (for a whole list, or a single element, or `O(count)` for a range) **without copying or reallocating**.
- `push_front`, `push_back`, `pop_front`, `pop_back`, `insert(it, x)`, `erase(it)`: all `O(1)`.
- No `operator[]`, no random-access iterators. `std::sort` does not work on it, and the member `l.sort()` does (it is a merge sort).

`std::forward_list` has only `next`: half the memory, no backward step. You insert **after** an iterator (`insert_after`), not before. It is for the rare case where memory matters and you never go backwards.

**Reversing a list** needs one pass: walk the list, and for each node, turn its `next` pointer around to point at the previous node you have seen. Three variables are enough, and no extra memory: `O(n)` time and `O(1)` space.

### A tiny example by hand

Start with only the sentinel at place 0. Insert 10 after the sentinel, 30 after place 1, then 20 after place 1. Erase the place that holds 30, then the place that holds 10. The table prints the `next` and `prev` arrays after each step, indexed by place from 0, and reads the list by following `next` from the sentinel.

{{trace: DS-04/linked-list.trace.md}}

Follow the second row. After the first insert, the node at place 1 holds 10. Its `next` is 0 (the sentinel) and its `prev` is 0. The sentinel's `next` is 1 and its `prev` is 1: a ring of two nodes. The third row adds 30 as place 2 after place 1, so the ring reads `0 → 1 → 2 → 0`. The fourth row adds 20 as place 3 **between** place 1 and place 2, and the list reads `10 20 30`. Look at which entries changed: `next[1]`, `prev[2]`, and the two entries of the new place. Nothing was shifted.

The fifth row erases place 2: `next[3]` becomes 0 and `prev[0]` becomes 3. The list reads `10 20`. The values at place 2 are left as they were, but nothing points at it any more. The last row erases place 1 and leaves `20`.

### The precise version

**A doubly linked list in arrays.** Place 0 is the sentinel.

{{code: DS-04/snippets.cpp region=ll-array}}

`insertAfter(p, x)` appends a new place to the three vectors and links it in four assignments. The order matters: `prev[next[p]] = id` must come before `next[p] = id`, because it reads the old `next[p]`. `erase(p)` is two assignments, and it assumes `p` is not the sentinel. `toVector` walks from the sentinel until it comes back to it.

`std::list`. The standard version, with three things you cannot do with a `vector`.

{{code: DS-04/snippets.cpp region=ll-std-list}}

The iterator `two` points at the element 2. Later the code inserts at the front, appends all of list `b` by `splice` (which empties `b` in `O(1)`) and erases an element, and `*two` is still 2. The result vector reads `0 1 2 3 10 2 0`: the list contents, the value read through the old iterator, and the size of `b` after the splice.

**Reversing a singly linked list.** Here the list is in a `next` array with `-1` for the end.

{{code: DS-04/snippets.cpp region=ll-reverse}}

Each step saves the next node, points the current node backwards, and moves both variables on. The new head is the old tail.

**What the checking build says about a vector.** The `std::list` iterator survived 1,000 appends. The same test on a `vector` is caught by the debug mode of the library.

{{code: DS-04/list-invalid.run.md}}

The first line shows that the list iterator still reads 1 after a thousand `push_back` calls. The vector's iterator is dead after the vector reallocated, and the checking build stops the program with "attempt to dereference a singular iterator". In a normal build the same read is undefined behaviour: it may print garbage, or work by luck.

### Why it works

**The insert keeps the ring intact.** Before: `p → q`, with `prev[q] = p`. After inserting `x` after `p`: set `next[x] = q`, `prev[x] = p`, then `prev[q] = x` and `next[p] = x`. Now `p → x → q`, and the `prev` links agree with the `next` links in both directions. The invariant is: **for every place** `v` **in the ring,** `prev[next[v]] = v` **and** `next[prev[v]] = v`. The four assignments restore it in the only two places where it was cut. With a sentinel, `q` may be the sentinel and `p` may be the sentinel, and the same four assignments still work.

**The erase keeps the invariant.** Before: `a → p → b`. After the two assignments `next[a] = b` and `prev[b] = a`, the ring reads `a → b`, and both link directions agree. The node `p` is unreachable. The memory is not reused in the array version, which is fine in a contest as long as the total number of inserts fits in the arrays.

**The reversal.** The invariant of the loop is: **the nodes already visited form a reversed list that starts at** `prevNode`**, and** `head` **is the start of the part that has not been visited.** Each step moves the first unvisited node onto the front of the reversed part. When `head` reaches the end, the reversed part is the whole list.

**The costs follow from the shape.** A position is not a number, so reaching it costs one step per node. But once you hold the position, the change touches a fixed number of links, regardless of the length.

### What it costs

| Operation | `vector` | `std::list` | `forward_list` |
|---|---|---|---|
| read element `k` | `O(1)` | `O(k)` | `O(k)` |
| push back | `O(1)` amortised | `O(1)` | `O(n)` (no tail) |
| push front | `O(n)` | `O(1)` | `O(1)` |
| insert at a held position | `O(n)` | `O(1)` | `O(1)` after the position |
| erase at a held position | `O(n)` | `O(1)` | `O(1)` after the position |
| transfer a whole sequence of `m` elements into the middle of `n` elements | `O(n + m)` | `O(1)` for whole-list splice with equal allocators | `O(m)` for whole-list splice_after with equal allocators |
| iterators after insertion or erasure | reallocation invalidates all, otherwise those at or after the change | only erased elements lose their iterators | only erased elements lose their iterators |
| memory per element | the element | element + 2 pointers + allocation | element + 1 pointer + allocation |
| cache behaviour | excellent | poor | poor |
| sort | `std::sort` | `l.sort()` | `l.sort()` |

For a vector of a few thousand elements, the shifting of an insert is often **faster** than the pointer-chasing of a list, because the shifting is a fast memory copy within the cache. The list begins to win only when the elements are large, or the sequence is long and you insert or erase at positions you already hold.

### Example problem E1: a line editor

> **Problem.** A text starts empty, with the cursor at its end. There are `q` commands:
> - `I c`: insert the letter `c` at the cursor. The cursor stays right after it.
> - `L`: move the cursor one place left. If it is at the start, nothing happens.
> - `R`: move the cursor one place right. If it is at the end, nothing happens.
> - `B`: delete the letter right before the cursor (backspace). If there is none, nothing happens.
>
> Print the final text, or `(empty)` if it is empty.
>
> Limits: q up to 2·10^5.

With a `string`, an insert or a backspace in the middle shifts everything after the cursor: `O(n)` per command, and `O(q²)` in all if the text grows long and the cursor stays near the front. The list does each command in `O(1)`.

**Plan.**
1. Keep the text in a `std::list<char>` and the cursor as an **iterator** that points at the element **after** the cursor (the end iterator if the cursor is at the end).
2. `I c`: `text.insert(cursor, c)` puts `c` before the cursor. The cursor iterator keeps pointing at the same element, so the cursor ends up right after `c`, which is what the command wants.
3. `L`: if the cursor is not `begin()`, step it back. `R`: if the cursor is not `end()`, step it forward.
4. `B`: if the cursor is not `begin()`, erase `prev(cursor)`. The cursor iterator stays valid, because only another element was erased.

{{code: DS-04/editor.teach.cpp region=solve}}

`edit` takes the commands as `(op, letter)` pairs and returns the final text. Notice what makes it work: the cursor is an iterator, and an iterator of a `std::list` is not invalidated by an insert or an erase elsewhere. With a `vector` and an index you would have to shift everything.

The program was checked against a brute-force program that keeps a `std::string` and an index and uses `insert` and `erase` in the middle, on 1,000 random command lists and 6 hand-made ones. The random lists have 1 to 16 commands over the letters `a` to `d`, in three mixes: about 60%, 30% and 80% inserts, with the rest split between `L`, `R` and `B`. The hand-made ones cover `B` alone, `L` alone, an insert followed by a backspace, two inserts then a move left, an insert and a move right, three moves left at the start followed by a backspace, and a mix of inserts, moves and a final backspace.

**Cost.** `O(q)` time and `O(q)` memory.

**Contest version.** The cursor splits the text in two: the letters before it, and the letters after it in reverse. Each command is a push or a pop at the cursor, on a plain `string` used as a stack.

{{code: DS-04/editor.contest.cpp region=snippet}}

`I` pushes onto `before`. `L` moves the last letter of `before` to `after`, and `R` does the reverse. `B` pops from `before`. At the end, reverse `after` and glue the two parts. It has no list and no iterators, it is shorter, and it is cache-friendly, and it passed the same tests. This is the usual outcome: **an editing problem with one cursor is two stacks.** Use the list when you need many cursors or want to remove elements that you reach by other means.

### Where the picture breaks

- **The trail is followed by a person.** A scout can see all the cards at a glance. A processor follows an address, waits for memory, and then follows the next one. Each step of a long traversal is a likely cache miss.
- **An index can save a search.** With unique, small, non-negative ids, store an iterator for each live id in a vector. Erasing by id then takes constant time. Mark the entry absent immediately after erasing. If several nodes share a value, that value alone cannot identify which node to remove.
- **A trail is one chain.** The same node idea builds trees, graphs (the "forward star" lists of edges in arrays are linked lists) and hash chains. Whenever you see `next` in a data structure, you are looking at a linked list.
- **Removing cards frees memory.** In the array version, the erased place is not reused. If the program inserts and erases millions of times, either recycle places through a free list or make the arrays large enough.

### Mistakes and misconceptions

> [!watch] Choosing list because inserting in the middle is O(1)
> That is `O(1)` **once you hold the place**. Finding the place is `O(n)` unless you already have an iterator. A `std::list` insert at index `k` costs `O(k)`.

> [!watch] Using std::sort on a list
> `std::sort` needs random-access iterators and does not compile for `std::list`. Call the member `l.sort()`, or copy to a `vector`, sort, and copy back.

> [!watch] Using the iterator after erase
> `l.erase(it)` kills `it`. Write `it = l.erase(it)` in a loop (it returns the iterator to the next element), or save the next one first.

> [!watch] Forgetting that size of a list is not index
> `l.size()` is `O(1)` in modern libraries, but there is no `l[i]`. `*next(l.begin(), i)` works and costs `O(i)`: a loop over all indices is quadratic.

> [!watch] Updating the links in the wrong order
> In `insertAfter`, `prev[next[p]] = id` must be written before `next[p] = id`. Written the other way, it reads the new `next[p]` and the old successor keeps a wrong `prev`.

> [!watch] Forgetting the sentinel in an empty or one-element list
> Without a sentinel, every case of "first", "last", "only" needs its own branch, and one of them is usually missed. Add the sentinel and the branches disappear.

> [!watch] Using a list where a vector is faster
> For small or medium sequences, a `vector` with an insert in the middle is often faster in practice. Measure before you choose the list for speed.

### Check yourself

**1. Predict.**
Start from the ring `10 → 20 → 30` (with a sentinel). Insert 25 after the node holding 20, then erase the node holding 10. What does the list read?

<details class="answer">
<summary>Show answer</summary>

`20 25 30`. The insert gives `10 20 25 30`, and the erase links the sentinel directly to 20.

</details>

**2. Find the bug.**
`void insertAfter(int p, int x) { id = new place; next[p] = id; prev[next[p]] = id; ... }`. What is wrong?

<details class="answer">
<summary>Show answer</summary>

`next[p]` is overwritten first, so `prev[next[p]]` then refers to the new node itself and the old successor keeps a stale `prev`. First read the old successor (`q = next[p]`), then set `prev[q] = id` and `next[p] = id`.

</details>

**3. Complexity.**
You must perform 2·10^5 insertions at positions that you reach by index (`insert at index k`). Vector or list?

<details class="answer">
<summary>Show answer</summary>

A vector is simpler and, for this size, usually faster. A list needs `O(k)` steps to reach the index. Both are `O(n)` per operation, and the vector's shifting is a cache-friendly memory move. For better, use a balanced structure with sizes ([[DS-04.04]]).

</details>

**4. Iterator validity.**
After `l.splice(l.end(), other)`, is an iterator that pointed into `other` still valid? Into which list does it point now?

<details class="answer">
<summary>Show answer</summary>

Yes, it stays valid. It now points into `l`, at the same element, which has moved from `other` to `l`.

</details>

**5. Two stacks.**
A text editor has a cursor and the operations insert, backspace, left, right. Name a structure with no list in it that does each operation in `O(1)`.

<details class="answer">
<summary>Show answer</summary>

Two stacks: the letters before the cursor and the letters after the cursor in reverse order. Insert and backspace use the first stack, and moving left or right moves one letter from one stack to the other.

</details>

**6. Reverse by hand.**
For the list `1 → 2 → 3 → end`, write the three variables `prevNode`, `head`, `following` after the first loop turn.

<details class="answer">
<summary>Show answer</summary>

Before the turn: `prevNode = end`, `head = 1`. The turn saves `following = 2`, sets `next[1] = end`, then `prevNode = 1` and `head = 2`. After it: `prevNode = 1`, `head = 2`, `following = 2` (the saved value).

</details>

### Variants and extensions

- **Free lists.** Recycle erased places by keeping a stack of unused indices, so the arrays never grow beyond the maximum number of live nodes.
- **Forward star (adjacency lists in arrays).** `head[v]`, `next[e]`, `to[e]` store a graph as linked lists of edges. It is the same idea as this section, used a great deal in graph problems.
- **Skip lists** put several linked lists on top of each other for `O(log n)` search without rotations.
- **XOR lists** store `prev ^ next` in one field. They are a curiosity, and a bad fit for modern C++ iterators.
- **Linked lists for "delete and join".** When elements of a sequence are removed one by one and you need the neighbours of the removed one, `prev` and `next` arrays give them in `O(1)`. Combined with sorting the elements by value, this is a common offline trick: process the elements from the largest or smallest, remove each after use, and look at its neighbours.
- **Ropes and gap buffers** are the structures behind real editors, and they are the better answer if text is very long.

### What to practise next

- **Drill 1:** write the array list with `insertAfter`, `erase` and `toVector`, and test it against `std::list` on 1,000 random operations.
- **Drill 2:** reverse the list in place using the array version, and print it forward and backward to check that `prev` and `next` still agree.
- **Drill 3:** solve the editor problem with `std::list`, with two stacks, and with a `string` and an index, and compare the three times on `q = 2·10^5` commands of insert-at-front.

### Quick recap

- A linked list stores order in links: `next` (and `prev`). Insert and erase at a held position are `O(1)`. Reaching a position by index is `O(k)`.
- A sentinel node removes every "empty / first / last" special case.
- Arrays `next` and `prev` with an index as a pointer are the fast and short way to write a list in a contest.
- `std::list` keeps iterators valid and has `splice`, and it costs memory and cache misses. `forward_list` saves one pointer.
- For an editor with one cursor, two stacks are simpler and faster than a list.
- A list is the right tool for "delete and join the neighbours" and for moving big pieces around with `splice`. For almost everything else, use a `vector`.
