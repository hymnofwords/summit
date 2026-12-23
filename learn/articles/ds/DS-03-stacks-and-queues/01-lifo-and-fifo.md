---
id: DS-03.01
title: "LIFO and FIFO"
level: L2
hard: false
prereqs: [LNG-03]
cues: ["LIFO and FIFO", "stack", "queue", "last in first out", "first in first out", "push and pop", "top of the stack", "front of the queue", "std::stack", "std::queue", "std::deque", "ring buffer", "circular queue", "stack overflow and underflow", "stack in an array", "queue in an array", "empty before top or pop"]
---

### Two ways to wait

Most of the data structures you have met so far, such as arrays, vectors and maps, let you reach **any** item you like. A stack and a queue are different on purpose. They hide everything except one item, and that restriction is exactly why they are useful: when a problem says "process things in a certain order", the order is often *newest first* or *oldest first*, and these two structures give you those orders for free.

- A **stack** returns the item that arrived **last**. The rule is **LIFO**, *last in, first out*. You put items on the top and take them from the top.
- A **queue** returns the item that arrived **first**. The rule is **FIFO**, *first in, first out*. You add items at the back and take them from the front.

Both support only a handful of operations, and each costs `O(1)`, a fixed small amount of work, however many items are stored.

| | stack | queue |
|---|---|---|
| add an item | `push(x)` on the top | `push(x)` at the back |
| look at the item that comes out next | `top()` | `front()` |
| remove it | `pop()` | `pop()` |
| is anything stored? | `empty()` | `empty()` |
| how many? | `size()` | `size()` |

A third structure, the **deque** (say "deck", short for *double-ended queue*), lets you add and remove at **both** ends. It is the stack and the queue in one box, and it is the right tool when a problem grows or shrinks a list at both ends.

This section covers the three ideas that everything else in DS-03 builds on:

1. What the two orders look like, and how to tell from a statement which one it wants.
2. How a stack and a queue are built from a plain array, so that you can see why every operation is `O(1)`.
3. The mistakes that come with them, almost all of which are about touching an empty structure.

> [!picture]
> **Everyday picture: a pile of plates and a line at a counter.** In a cafeteria, clean plates are stacked in a pile. You add a plate on top, and you take a plate from the top. The plate at the bottom may stay there all day. At a shop counter, people stand in a line. A new customer goes to the back, and the person who has waited longest is served from the front.
>
> | In the cafeteria and the shop | In the data structure |
> |---|---|
> | the pile of plates | the stack |
> | putting a plate on top | `push(x)` |
> | taking the top plate | `pop()` (after reading `top()`) |
> | you can only see the top plate | only `top()` is visible |
> | the line of customers | the queue |
> | a new customer joins the back | `push(x)` |
> | the first customer in the line is served | `front()`, then `pop()` |
> | a plate at the bottom waits a long time | the oldest item of a stack comes out last |

![A pile of four plates with plate 4 on top, with push and pop arrows at the top of the pile, next to a line of four people numbered 1 to 4 where person 1 leaves from the front and new people join at the back.](img/plates.svg)

### The idea in plain words

**Push one to five, then take everything out.** Put `1, 2, 3, 4, 5` into a stack in that order, then pop until it is empty. You get `5 4 3 2 1`: the order is reversed. Put the same numbers into a queue and take them out: you get `1 2 3 4 5`, the same order. This one experiment contains the whole difference. **A stack reverses, a queue preserves.**

**Which one does a problem want?** Read the statement and ask who is served next.

- *The most recent unfinished thing* → stack. Typical clues: "the nearest open bracket", "undo the last action", "go back to where you came from", "the latest one that is still waiting".
- *The one that has waited longest* → queue. Typical clues: "in order of arrival", "first come, first served", "turns", "process the events in the order they were given".
- *Both ends matter* → deque. Typical clues: "add to the front or the back", "remove from either end".

**A stack in an array.** You do not need anything fancy. Keep an array `data` and a number `size`. The items are `data[0] … data[size − 1]`, and the top is `data[size − 1]`.

- `push(x)`: write `data[size] = x`, then increase `size`.
- `pop()`: decrease `size`. The old value is still in memory, but nobody reads it.
- `top()`: read `data[size − 1]`.

Each operation touches a fixed number of cells, so each is `O(1)`. This is exactly how `std::stack` works, using a `deque` or a `vector` inside.

**A queue in a ring.** A queue is harder, because items leave from one end and arrive at the other. If you only move a `front` index forward when someone leaves, the used part of the array drifts to the right, and eventually you run out of room even though most cells are free.

The cure is to treat the array as a **ring**: after the last cell comes the first one again. Keep `head` (where the oldest item sits) and `size`. The next free cell is `(head + size) % capacity`. The `%` (remainder) is what makes the ring: if the position reaches the end, it wraps to 0.

- `push(x)`: write into cell `(head + size) % capacity`, increase `size`.
- `front()`: read cell `head`.
- `pop()`: move `head` to `(head + 1) % capacity`, decrease `size`.

Freed cells are reused, so a ring of 4 cells can serve millions of items, as long as it never holds more than 4 at the same moment.

**The deque.** Use `push_front`, `push_back`, `pop_front` and `pop_back` to change either end. Read the ends with `front()` and `back()`. A C++ deque also provides constant-time indexing with `d[i]`, though its elements need not occupy one continuous block of memory.

**Overflow and underflow.** With a fixed array, pushing into a full structure is an **overflow**. Taking from an empty one is an **underflow**. The default C++ stack and queue grow as needed, but a push can still fail if memory runs out. But `top()`, `front()` and `pop()` on an empty one are **undefined behaviour**: the program may crash, or print nonsense, or seem to work. The rule is easy: **test** `empty()` **before every** `top()`, `front()` **or** `pop()`.

**A detail that surprises people.** In C++, `pop()` removes the item but **returns nothing**. To use the item, read `top()` or `front()` first, then `pop()`.

For example, write `cout << s.top();` first, and then `s.pop();`.

### The precise version

A stack stored in an array, with a capacity. `push` says `false` when there is no room:

{{code: DS-03/basic.cpp region=array-stack}}

A queue stored in a ring, using the remainder to wrap:

{{code: DS-03/basic.cpp region=ring-queue}}

And the library versions. The loop reads each item first and removes it afterwards, which is the pattern to remember:

{{code: DS-03/basic.cpp region=library-versions}}

{{trace: DS-03/basic.trace.md}}

The first table shows the reversal: the stack gives `5 4 3 2 1` and the queue `1 2 3 4 5`. The second table follows a ring of four cells. The head moves from cell 0 to 1 and then 2 as items leave. The fifth step fills the ring, the sixth push is refused, and the last push lands in cell 1, a cell that was freed earlier. The last lines report that both array versions matched the library on 120,000 random operations, including every full and empty moment, and print weighted sums that show how the same list reads in stack order and queue order.

### Example 1 · Reversing a word

Print the letters of `table` backwards without using a loop that counts down.

Push the letters in order: `t, a, b, l, e`. Now pop them one at a time and print: `e, l, b, a, t`. The stack hands the letters back in the opposite order from how they arrived. The same trick reverses any sequence: a list of numbers, the words in a sentence, the nodes of a chain you can only walk forward.

This is also the idea behind "go back": if you push each place you visit, the top of the stack is always the place you came from most recently, and popping takes you one step back.

### Example 2 · A ring that wraps

A ring of 4 cells starts empty, with `head = 0`.

1. Push 10, 20, 30. They land in cells 0, 1, 2 (the next free cell is `(0 + size) % 4`).
2. Pop. The answer is 10, the oldest. `head` moves to cell 1, and the queue is `20 30`.
3. Push 40 and 50. The next free cell is `(1 + 2) % 4 = 3` for 40 and `(1 + 3) % 4 = 0` for 50. The item 50 lands in cell **0**, the cell freed in step 2. This is the wrap.
4. The queue now holds `20 30 40 50` and is full. A push now is refused.
5. Pop 20: `head` becomes 2, and one cell is free again. Pushing 70 goes to `(2 + 3) % 4 = 1`, the cell where 20 used to live.

At no point did any item move. Only the two numbers `head` and `size` changed. That is why a ring queue is fast and uses no extra memory.

### Which one is it? A quick test

Suppose a statement says: *"Customers arrive and each is served in the order they came; report when the last one leaves."* Oldest first: queue. Suppose another says: *"A text editor supports typing and deleting the last typed letter."* The most recent letter is the first to go: stack. A third says: *"Items are added at the front or back; at the end print the list."* Both ends: deque.

If you cannot tell, write the statement as a tiny example with three items and ask in which order you want them back. That one question decides it.

> [!why]
> **Why restrict the operations?** A stack puts the most recent item on top. A queue serves the oldest item first. Choosing one tells a reader which item the algorithm must handle next. The default C++ versions use a deque, so adding or removing one item at the relevant end takes constant time. With a vector-backed stack, a push can move all the elements during reallocation, so its constant-time bound is amortised.

### What it costs

| Operation | Stack | Queue | Deque |
|---|---|---|---|
| add at an end | `O(1)` | `O(1)` | `O(1)` |
| read the next item | `O(1)` | `O(1)` | `O(1)` |
| remove the next item | `O(1)` | `O(1)` | `O(1)` |
| memory | `O(n)` for `n` stored items | `O(n)` | `O(n)` |

By default, `std::stack` and `std::queue` use a `deque`. Adding one item at either end takes constant time. If you choose a `vector` for a stack instead, a push into a full buffer can move all `n` items. Across many pushes the cost is still **amortised** `O(1)` ([[CPX-02]]).

Value ranges: a stack of `n = 10^6` ints uses about 4 MB. Store `long long` when the values can pass `2·10^9`.

### Where the picture breaks

- **Plates are all alike.** In the picture a plate is a plate. In a program every item carries a value, and you often need to store *extra* facts with it (a position, a count, a running maximum). Use a `pair` or a small struct.
- **A line of people can change its mind.** Real people leave the middle of a queue or push in. A queue data structure never does. If an item in the middle must be removed, a queue is the wrong tool.
- **You can look at a whole pile.** A real pile can be inspected by walking round it. A stack hides everything but the top. If you need to inspect all items, store them in a vector and use it as a stack (`push_back`, `back`, `pop_back`).
- **A shop has one door.** A deque has two, and this is a different structure. Be careful not to use a deque when a plain queue suffices: it can hide a bug where you take from the wrong end.
- **Real plates break when you drop them.** A program never "drops" anything, but it can **underflow** by taking from an empty structure. The picture does not warn about this because no one tries to take a plate from an empty pile.

### Common mistakes

> [!watch]
> **Reading** `top()` **or** `front()` **on an empty structure.** Symptom: a crash, a strange number, or random behaviour that changes between runs. Cause: undefined behaviour from reading memory that holds nothing. Fix: write `if (!s.empty())` before every read, and run your tests with `-D_GLIBCXX_DEBUG`, which turns the mistake into a clear error.

> [!watch]
> **Expecting** `pop()` **to return the item.** Symptom: a compile error, or the popped value is lost. Cause: in C++ `pop()` returns `void`. Fix: read first (`int x = s.top();`), then `s.pop();`.

> [!watch]
> **Mixing up the two orders.** Symptom: all outputs are in reverse order, or all are in the right order but for the wrong reason on the samples. Cause: a stack was used where "oldest first" was needed, or the other way round. Fix: push three items in your head and check the order out against the statement.

> [!watch]
> **Forgetting the wrap in a ring.** Symptom: an index out of range, or a queue that "runs out of room" after a few operations. Cause: the next free cell was computed as `head + size` without the remainder. Fix: always `(head + size) % capacity`, and `(head + 1) % capacity` when `head` moves.

> [!watch]
> **Using a vector as a queue by erasing the front.** Symptom: a time limit exceeded on large inputs. Cause: `v.erase(v.begin())` shifts every other item, so it costs `O(n)`. Fix: use `std::queue`, or keep a `head` index and move it forward.

> [!watch]
> **Clearing between test cases.** Each pop takes constant time, so popping `n` items costs `O(n)` in total. A fresh local stack keeps cases separate. For your own fixed array of integers, you can reuse the storage by resetting the size to zero.

> [!watch] **Pushing a copy and changing the original.** Symptom: an edit has no effect on the item in the stack. Cause: `s.push(item); item.count = 5;` stores the old state, because `push` copies. Fix: change the item first and then push it, or change the stored one: `s.top().count = 5`.


### Check yourself

1. **Q1:** Push 4, 8, 15 into a stack and then pop twice. What is printed, in order?

<details class="answer">
<summary>Show answer</summary>

15 and then 8. The top is the item pushed last, and after the first pop the top is 8. The stack still holds 4.

</details>

2. **Q2:** Push 4, 8, 15 into a queue and then pop twice. What is printed?

<details class="answer">
<summary>Show answer</summary>

4 and then 8. A queue returns the oldest item first. The queue still holds 15.

</details>

3. **Q3:** A ring has 5 cells, `head = 3` and `size = 4`. In which cell does the next pushed item go?

<details class="answer">
<summary>Show answer</summary>

`(3 + 4) % 5 = 2`. The queue holds cells 3, 4, 0 and 1, and the next free cell is 2.

</details>

4. **Q4:** What is wrong with `int x = s.pop();` for a `std::stack<int> s`?

<details class="answer">
<summary>Show answer</summary>

`pop()` returns `void`, so the line does not compile. Write `int x = s.top(); s.pop();`.

</details>

5. **Q5:** A statement says "serve the customers in the order they arrived". Which structure fits, and why?

<details class="answer">
<summary>Show answer</summary>

A queue. The customer who arrived first has waited longest and must come out first, and a queue gives items back in arrival order.

</details>

6. **Q6:** You push 1, 2, 3 into a stack, then move everything into a queue by popping. In which order do the items leave the queue?

<details class="answer">
<summary>Answer</summary>

3, 2, 1. The stack reverses the order once, and the queue keeps the order in which it receives the items.

</details>

### Variants and extensions

- **Two stacks make a queue.** Put new items on one stack, take from the other, and move everything over when the second is empty. This is the key to the min-queue at the end of this article ([[DS-03.06]]).
- **A stack inside recursion.** Every function call is pushed on the **call stack** and popped when it returns. A deep recursion can overflow it ([[LNG-16]], [[SRC-04]]).
- **Queues for layers.** A breadth-first search takes the oldest waiting place first, and the queue is what makes it explore by distance ([[GR-02]], and a first look in [[DS-03.04]]).
- **Priority queues.** If "who is next" depends on a value, not on arrival time, use a heap ([[DS-04]]).
- **Other containers.** The standard library gathers all of these, with `vector`, `deque`, `set` and `map`, in the toolbox article ([[LNG-17]]).
- **Amortised cost.** Why a growing vector still pushes in `O(1)` on average is explained in [[CPX-02]].

### What to practise next

- **Drill 1:** by hand, push `1 2 3 4 5 6` into a stack and a queue, pop three from each, and write what remains.
- **Drill 2:** write the array stack and the ring queue, and test them against `std::stack` and `std::queue` on random operations ([[CON-03.07]]).
- **Drill 3:** make the ring queue refuse a push when full and report the refusal, then make it grow instead by copying to a bigger ring.

### Quick recap

- A stack returns the newest item (LIFO). A queue returns the oldest (FIFO). A deque works at both ends.
- Every operation is `O(1)`: a stack needs an array and a size, a queue needs a ring with `head` and `size`.
- The ring wraps with `%`: the next free cell is `(head + size) % capacity`.
- In C++ read `top()` or `front()` first, then call `pop()`, which returns nothing.
- Check `empty()` before every read or removal.
- To choose: ask who is served next. The most recent unfinished thing is a stack, the one that waited longest is a queue.
