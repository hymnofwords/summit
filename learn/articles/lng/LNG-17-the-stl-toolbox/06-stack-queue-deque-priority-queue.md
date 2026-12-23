---
id: LNG-17.06
title: "Stack/queue/deque/priority_queue"
level: L1
hard: false
prereqs: [LNG-17.05]
cues: ["stack", "queue", "deque", "priority_queue", "LIFO", "FIFO", "push", "pop", "top", "front", "back", "min-heap", "greater", "brackets", "empty container", "adaptor", "cannot iterate"]
---

### Four ways of waiting

Think of four places where things wait.

- A pile of plates in a canteen. You put a plate on top, and you take the top plate. The last plate in is the first one out.
- A queue at a shop counter. Newcomers join at the back, and the customer at the front is served. The first in is the first out.
- A train that you can couple carriages to, or remove them from, at either end.
- The waiting room of a hospital, where the most urgent patient is called first, whatever the time of arrival.

Which of these lets you inspect the second item without serving the first? The train does. That distinction matters in C++. A `deque` lets you look inside as well as work at both ends. The other three give you a narrower choice of what to take next.

> [!picture]
> **Everyday picture: four ways to wait.** A stack of plates, a queue at a counter, a train with two ends, and an emergency room.
>
> | In the picture | In C++ |
> |---|---|
> | Put a plate on the pile | `st.push(x)` |
> | Look at the top plate | `st.top()` |
> | Take the top plate | `st.pop()` |
> | Join the back of the queue | `q.push(x)` |
> | Look at the customer at the front | `q.front()` |
> | The customer is served | `q.pop()` |
> | Couple a carriage at the front or at the back | `d.push_front(x)`, `d.push_back(x)` |
> | Remove a carriage at either end | `d.pop_front()`, `d.pop_back()` |
> | A patient arrives | `pq.push(x)` |
> | The most urgent patient | `pq.top()` |
> | The most urgent patient is called | `pq.pop()` |

![Four containers: a stack touches the top, a queue the front and back, a deque both ends, a priority queue the smallest or largest element](img/waiting.svg)

### The idea in plain words

The library calls `stack`, `queue` and `priority_queue` **adaptors**. Each wraps another container and exposes only selected operations. For example, a `queue` usually stores its items in a `deque`, but the queue hides the indexing operation.

| Container | You may touch | Order of service |
|---|---|---|
| `stack<T>` | the top | last in, first out |
| `queue<T>` | the front (read, remove) and back (read, add) | first in, first out |
| `deque<T>` | both ends, and any position by index | as you choose |
| `priority_queue<T>` | the top: the largest element | largest first (smallest first with `greater<>`) |

Neither the stack, nor the queue, nor the priority queue lets you walk through the elements, search for one, or read the element in the middle. There is no `begin()`. If you need that, use a `vector` or a `deque`.

### The precise version

Each operation in turn.

- **Stack.** `push(x)`, `pop()` (returns nothing), `top()`, `empty()`, `size()`. All take `O(1)`.
- **Queue.** `push(x)` adds at the back. `pop()` removes at the front and returns nothing. `front()` and `back()` read. All take `O(1)`.
- **Deque.** `push_back`, `push_front`, `pop_back`, `pop_front`, `front()`, `back()`, `d[i]`, and iterators. All of the end operations take `O(1)`. It is a little slower than a vector for plain reading, because its memory is in several blocks.
- **Priority queue.** `push(x)` and `pop()` take `O(log n)`. `top()` takes `O(1)`. The default is a **max-heap**: `top()` is the largest. For the smallest first, give it a third template argument:

```text
priority_queue<int, vector<int>, greater<>> pq;     // smallest on top
```

All of the operations that read or remove the top element need the container to be **non-empty**. Calling `top()`, `front()` or `pop()` on an empty one is undefined behaviour. The checking build of the library stops the program and prints a message:

{{code: LNG-17/empty-top.run.md}}

The first line "asking for top" is the program's own output. The rest is the library's message. Without the checking build, the same program may print garbage, or crash later, or seem to work. Test `empty()` first, always.

Note that `pop()` **returns nothing**. To use the top element and remove it, write two lines: `int x = st.top(); st.pop();`. This is a deliberate design: a `pop` that returns a copy of the element could not be written safely for all types.

### Example 1: brackets in order

A string holds the bracket characters `(`, `)`, `[`, `]`, `{`, `}`. Is it a correct bracket sequence, where every bracket is closed by its partner in the right order? The idea of a stack fits perfectly: every opening bracket waits for its closing partner, and the last one opened must be the first to close.

{{code: LNG-17/snippets.cpp region=brackets}}

(This version uses a `vector<char>` as the stack, with `push_back`, `back` and `pop_back`. This is common, and it needs no extra header. The `stack` type means the same, and it makes the intent clearer.)

Here are two runs, with the state of the stack after each character:

{{trace: LNG-17/brackets.trace.md}}

In the first run, every closing bracket meets the matching opening bracket on top of the stack, and at the end the stack is empty: correct. In the second run, `)` meets `[` on top of `(`. The pair does not match, so the string is wrong. The stack finds the error at once, at the first character that breaks the nesting.

There are three ways for a sequence to fail: a closing bracket with an empty stack, a closing bracket against the wrong partner, and opening brackets left on the stack at the end. The code tests all three, and the test string `"("` (one open bracket left) is a good one to keep in your tests.

### Example 2: joining ropes with a priority queue

You have ropes of different lengths. Joining two ropes costs the sum of their lengths, and gives one rope. You must join all ropes into one, at the lowest total cost. A good plan: always join the **two shortest** ropes. A min-heap hands them out:

{{code: LNG-17/snippets.cpp region=min-heap}}

For the ropes `4 1 7 2`, the table shows each step:

{{trace: LNG-17/heap.trace.md}}

The two shortest are `1` and `2`, which cost `3`, and the new rope of length `3` goes back into the heap. Next come `3` and `4`, costing `7`. Last, `7` and `7`, costing `14`. The total is `3 + 7 + 14 = 24`. Each step takes `O(log n)`, and there are `n − 1` steps, so the whole job takes `O(n log n)`.

> [!why]
> **Why joining the two shortest ropes is optimal.** Draw the joins as a binary tree: each rope is a leaf, and each join is a node that has the two joined ropes as children. A rope of length `ℓ` is paid once for each join that it takes part in, which is once for each node on its path to the root. So the total cost is the sum of `ℓ · depth(ℓ)` over all leaves. In an optimal tree, some two leaves are **siblings at the deepest level**, because every deepest leaf has a sibling that is also a leaf. Swap the two shortest ropes into those two places. This never raises the sum: it moves a longer rope up and a shorter rope down. So some optimal tree joins the two shortest ropes first. That replaces them by one rope of length `a + b` and leaves a problem with one rope fewer, to which the same argument applies. This is the idea of Huffman's algorithm for compression codes.

### Example 3: cards and circles with queue and deque

A game: a stack of cards numbered `1` to `n`, with `1` on top. Repeat: throw the top card away, and move the next card to the bottom. Which card remains? A `deque` does exactly what the game says:

{{code: LNG-17/snippets.cpp region=deque-cards}}

For `n = 4`, the cards are `1 2 3 4`. Throw `1`, move `2` to the bottom: `3 4 2`. Throw `3`, move `4`: `2 4`. Throw `2`, move `4`: `4`. The last card is `4`. A `queue` would do as well, since the game uses only the front and the back, and so does the second function, `serveOrder`, in which every `step`-th person in a circle leaves: the others walk to the back of the queue, and the one at the front leaves.

Both jobs take `O(n)` for a full game with `step = 2`, because each card is pushed and popped a constant number of times. With a plain vector and `erase(begin())`, the same game takes `O(n²)`.

### What it costs

| Operation | `stack` | `queue` | `deque` | `priority_queue` |
|---|---|---|---|---|
| push | `O(1)` | `O(1)` | `O(1)` at both ends | `O(log n)` |
| pop | `O(1)` | `O(1)` | `O(1)` at both ends | `O(log n)` |
| look at the top / front | `O(1)` | `O(1)` | `O(1)` | `O(1)` |
| index `d[i]` | not offered | not offered | `O(1)` | not offered |
| build from `n` elements | `O(n)` | `O(n)` | `O(n)` | `O(n)` from a vector |

A priority queue is much faster than a `multiset` for the one job "give me the smallest": in our measurement, one million rounds of "take the smallest, add a new one" took over a second with a multiset, and under a tenth of a second with a priority queue ([[LNG-17.09]]). A heap is a flat array, and a tree is a chain of nodes in scattered memory.

### Where the picture breaks

At the shop counter, you can see the whole queue and count the customers. In the library, `queue` offers no walk and no search. If you need to know whether a value is somewhere in the queue, you must keep a second structure, such as a `set` or an array of flags.

Also, the hospital has a rule for equal urgency: first come, first served. A `priority_queue` has **no** such rule. When two elements have equal priority, their order of leaving is not specified. If the order among equals matters, add a counter as a second field: `(priority, arrival number)`, with `greater<>`.

A third difference: a patient who gets worse can be moved up in the line. A priority queue has no way to change the priority of an element that is already inside. The usual remedy is to push the element again with the new priority, and to skip old entries when they come out.

### Common mistakes

> [!watch]
> `top()`, `front()` **or** `pop()` **on an empty container.** Symptom: a crash, or a garbage value, mostly on small or edge cases. Cause: the container is empty. Fix: test `!st.empty()` before.

> [!watch]
> **Expecting** `pop()` **to return the value.** Symptom: a compile error such as "void value not ignored". Cause: `pop` returns nothing. Fix: `auto x = st.top(); st.pop();`.

> [!watch]
> **A max-heap where a min-heap is needed.** Symptom: the wrong element comes out first, with no error. Cause: `priority_queue<int>` hands out the largest. Fix: `priority_queue<int, vector<int>, greater<>>`, or push the negated values.

> [!watch]
> **Walking through a stack or queue.** Symptom: a compile error about `begin`. Cause: the adaptors have no iterators. Fix: copy to a local variable and pop everything in a loop, or use a `deque`/`vector` for the job.

> [!watch]
> **Clearing a priority queue.** Symptom: a compile error, `no member named clear`. Cause: the adaptors have no `clear()`. Fix: `pq = {};` or `while (!pq.empty()) pq.pop();`, or declare it inside the loop.

> [!watch]
> **Equal priorities treated as first-come first-served.** Symptom: output that differs from the expected order on ties. Cause: `priority_queue` is not stable. Fix: add an arrival number as a second field.

> [!watch] **Changing a value that is already in the heap.** Symptom: the heap returns an item with an outdated priority. Cause: the heap holds a **copy**. If `dist[v]` becomes smaller later, the entry inside does not change. Fix: push a new entry, and when you take one out, skip it if it no longer agrees with `dist[v]`.


### Check yourself

1. **Q1:** In what order do the numbers leave a stack after `push(1)`, `push(2)`, `push(3)`?

<details class="answer">
<summary>Show answer</summary>

The order is `3, 2, 1`. The last push leaves 3 on top. Popping it exposes 2, then popping 2 exposes 1.

</details>

2. **Q2:** In what order do they leave a queue after the same pushes?

<details class="answer">
<summary>Show answer</summary>

The order is `1, 2, 3`. Each push adds to the back, so the first value pushed remains at the front until the first pop.

</details>

3. **Q3:** Which of the four allows `d[i]`?

<details class="answer">
<summary>Show answer</summary>

Only the `deque`. A stack, queue and priority queue offer no indexing and no iteration.

</details>

4. **Q4:** What does `priority_queue<int, vector<int>, greater<>>` give back first after pushing `5 1 3`?

<details class="answer">
<summary>Show answer</summary>

`1`. With `greater<>` the smallest element is on top.

</details>

5. **Q5:** For the brackets `"(()"`, which of the three failure cases happens?

<details class="answer">
<summary>Show answer</summary>

Opening brackets are left on the stack at the end: one `(` is never closed. No closing bracket meets an empty stack or a wrong partner.

</details>

6. **Q6:** You need the smallest and the largest element again and again, and both may be removed. Why is one `priority_queue` not enough, and what do you use?

<details class="answer">
<summary>Answer</summary>

A heap shows only one end; the other one is somewhere inside and cannot be found quickly. A `multiset` is sorted, so `begin()` is the smallest and `prev(end())` the largest, and both can be erased in `O(log n)`.

</details>

### Variants and extensions

- **Monotonic stack and deque.** A stack or deque that keeps its elements in sorted order helps with "nearest smaller value" and "maximum in every window". This is [[DS-12]].
- **BFS.** A queue holds the next positions to visit in a breadth-first search ([[GR-02]]). A deque supports the 0–1 variant.
- **Heaps inside.** How a heap keeps the smallest on top in `O(log n)`, and how a tree balances itself, is the content of [[DS-04]]. Stacks and queues as data structures get their own treatment in [[DS-03]].
- **Custom order.** A priority queue can use a comparator: `priority_queue<T, vector<T>, Cmp>`. The comparator is the reverse of `sort`'s: the element that is `<` goes *later* ([[LNG-18]]).
- `vector` **as a stack.** `push_back`, `back` and `pop_back` give a stack with iteration, and without the header.
- `list`. A doubly linked list is rarely better than a `deque`.

### What to practise next

- **Drill 1:** run the bracket function on `""`, `"("`, `")"`, `"()()"` and `"(]"`. Predict each answer first.
- **Drill 2:** solve practice problem 03, "Joining ropes", and compare the result with the numbers in the trace.
- **Drill 3:** write the card game with a `vector` and `erase(begin())`, and time it for `n = 10^5` against the deque version.

### Quick recap

- A stack serves the newest item, a queue the oldest, a deque either end, a priority queue the largest (or smallest).
- For `d = {10, 20, 30}` in a `deque`, `d[1]` reads `20` and a range loop sees all three values. The three adaptors offer neither indexing nor iterators.
- Test `empty()` before `top`, `front` and `pop`. `pop` returns nothing.
- `priority_queue` is a max-heap by default. Add `greater<>` for a min-heap.
- Equal priorities come out in no fixed order. Add a second field if it matters.
- A stack matches nested structures, a queue matches waiting in turn, a heap matches repeated "give me the smallest".
