---
id: DS-04.01
title: "Binary heap (sift up and down, build in O(n))"
level: L3
hard: false
prereqs: [ADH-01]
cues: ["binary heap", "heap", "priority queue inside", "sift up", "sift down", "heapify", "build heap in O(n)", "min-heap", "max-heap", "parent is i/2", "children 2i and 2i+1", "complete binary tree in an array", "k-th largest in a stream", "push_heap pop_heap make_heap", "why is build heap linear"]
---

> [!story] The waiting room that never sorts itself
> A small clinic has one doctor. Patients arrive all day, each with a number for urgency. The nurse could keep the whole waiting list sorted: every new patient is slotted into the right place, and the doctor takes the first. But with a hundred patients waiting, slotting means moving dozens of cards for every arrival. The nurse tries another way. She pins the cards on a board shaped like a pyramid, with one simple rule: **each card is more urgent than the two cards directly below it.** The board is never fully sorted. But the most urgent patient is always on the very top, and when a card is added or removed, she repairs the board by moving only a handful of cards along one path.
>
> That pyramid is a **binary heap**. It gives up the full order of a sorted list and keeps only as much order as to answer one question fast: "who is first?"

The heap is the structure inside `priority_queue`, and you have used it already ([[LNG-17.06]], [[LNG-18.05]]). This section opens the box. You will see how a heap lives in a plain array with no pointers, how a new element floats up and the root sinks down, and why building a heap from `n` numbers costs `O(n)` and not `O(n log n)`. The next section ([[DS-04.02]]) uses the same machinery to sort.

### The picture: a pyramid of triage cards

> [!picture] A pyramid of triage cards
> The clinic's board is a pyramid. The top has one card, the next row two, the next four, and so on, filled from left to right. The rule for the whole board is local: a card must be more urgent than each of the two below it. Nobody needs to compare cards in different branches. A new patient's card is pinned at the first free spot in the bottom row and swapped upwards while it is more urgent than the card above. When the doctor takes the top card, the nurse moves the last card of the bottom row to the top and lets it sink, each time swapping with the **more** urgent of the two cards below, until the rule holds again.
>
> | In the clinic | In C++ |
> |---|---|
> | the board | the heap |
> | one card | one element of the array |
> | the top card | `h[1]`, the smallest (min-heap) or largest (max-heap) |
> | "more urgent than the two cards below" | the heap property: `h[i] <= h[2i]` and `h[i] <= h[2i + 1]` in a min-heap |
> | pinning at the first free spot | `push_back`, then sift up |
> | taking the top and refilling it | move the last element to the root, then sift down |
> | the order the cards fill in, left to right, row by row | the array order, place 1, 2, 3, … |
> | rows of 1, 2, 4, 8 cards | at most `log2(n) + 1` rows |

![A pyramid of nine cards with 1 on top and every card smaller than the two below it. Below it the same nine numbers sit in an array with places 1 to 9. The children of place i are places 2i and 2i + 1.](img/triage.svg)

### The idea in plain words

A binary heap is two ideas glued together.

1. **A shape.** Imagine a binary tree where every row is full except possibly the last, and the last row is filled from the left. This is a **complete binary tree**. Its shape is decided by `n` alone: there is only one complete tree with `n` nodes.
2. **An order.** In a **min-heap**, every node is smaller than or equal to both its children. (In a max-heap, larger than or equal.) This is the **heap property**. It says nothing about left against right, and nothing about a node against its cousins.

Because the shape is fixed, you do not need pointers. Number the places row by row, starting at 1. Then:

- the parent of place `i` is place `i / 2` (rounded down),
- the left child is place `2i`,
- the right child is place `2i + 1`.

So the whole tree is an array `h[1..n]`. [[book:PAPS:128|(PAPS, §6.5.1)]] proves the index rules and uses the same numbering from 1. If you count places from 0 instead, the children of `i` are `2i + 1` and `2i + 2` and the parent is `(i - 1) / 2`. Both versions are in contest code. Pick one and stay with it.

Two repair moves keep the heap property after a change.

- **Sift up** (also called bubble up or float): the element at place `i` is smaller than its parent. Swap them, and repeat from the parent's place. It stops when the parent is not larger, or at the root.
- **Sift down** (bubble down, sink, heapify): the element at place `i` is larger than one of its children. Swap it with the **smaller** child (in a min-heap), and repeat from there. It stops when no child is smaller, or at a leaf.

Pushing is "add at the end, sift up". Popping the top is "move the last element to the root, shrink by one, sift down". Both walk along a single root-to-leaf path, and a complete tree with `n` nodes has height `floor(log2 n) + 1` rows, so both cost `O(log n)`. Looking at the top is `h[1]`: `O(1)`.

### A tiny example by hand

Build a min-heap from the nine numbers `9 6 8 2 4 1 7 3 5`, placed in the array in that order. The array is not a heap yet: place 1 holds 9 and its children are 6 and 8. **Bottom-up building** sinks every non-leaf, starting from the last non-leaf (place `n / 2 = 4`) back to place 1. The leaves, places 5 to 9, are one-element heaps already.

{{trace: DS-04/heap-build.trace.md}}

Read the rows.

- **Place 4** holds 2. Its children, places 8 and 9, hold 3 and 5. Two is not larger than either, so nothing moves.
- **Place 3** holds 8. Its children are 1 and 7. The smaller is 1, so 8 and 1 swap: one swap.
- **Place 2** holds 6, with children 2 and 4. Swap with 2. The 6 is now at place 4 with children 3 and 5, so swap with 3. Two more swaps (three in all).
- **Place 1** holds 9, with children 2 and 1. Swap with 1. The 9 now sits at place 3, with children 8 and 7. Swap with 7. Two more swaps: **five in all**.

The final array `1 2 7 3 4 8 9 6 5` is a min-heap: place 1 is the smallest of all, and every place is at most its children (place 3 holds 7 with children 8 and 9, place 4 holds 3 with children 6 and 5).

### The precise version

**The layout.** Places count from 1 and `h[0]` is unused.

{{code: DS-04/snippets.cpp region=heap-layout}}

The `static_assert` checks one example: place 6's parent is 3, and place 3's children are 6 and 7.

**Sift up.** Float the element at place `i` up while it is smaller than its parent.

{{code: DS-04/snippets.cpp region=heap-siftup}}

**Sift down.** Sink the element at place `i`. The variable `n` is the number of elements in the heap, so that places beyond `n` are treated as absent. Choosing the **smaller** child is essential: if you swapped with the larger child, the smaller child would end up above it, and the heap property would break.

{{code: DS-04/snippets.cpp region=heap-siftdown}}

**Push and pop.**

{{code: DS-04/snippets.cpp region=heap-push-pop}}

`heapPush` appends and floats up. `heapPop` takes the top, moves the last element to place 1, and sinks it. The check `h.size() > 1` skips the sift when the heap became empty.

**Build the heap in one pass.**

{{code: DS-04/snippets.cpp region=heap-build}}

The loop starts at `n / 2`, the last place that has a child, and goes down to 1. Each call to `siftDown` assumes both subtrees below `i` are already heaps, which is true because they were fixed earlier in the loop.

**The library version.** `make_heap`, `push_heap` and `pop_heap` do the same on a `vector`, and `priority_queue` wraps them.

{{code: DS-04/snippets.cpp region=heap-stl}}

By default they build a **max**-heap, so the sorted list of pops comes out largest first: `5 4 3 2 1`. For a min-heap, pass `greater<int>()` to every call, or use `priority_queue<int, vector<int>, greater<int>>`.

### Why it works

**The push.** Before the push, every parent-child pair satisfies the heap property. After appending the new element at place `n`, only one pair can be wrong: the new element and its parent. If they are out of order, swap them. Now the old parent sits below the new element, and it was not larger than its own other child, so that pair is still fine. The new element, which is smaller than the old parent, is also not larger than the old parent's other child. The only pair that can still be wrong is the new element and its new parent. So the invariant is: **everything is correct except possibly the pair (current place, its parent)**. Each swap raises the place by one level, so the loop ends after at most `log2 n` steps.

**The pop.** After moving the last element `x` to the root, the two subtrees below the root are untouched heaps. The only possible violation is between `x` and its children. If `x` is not larger than both, the heap is fine. Otherwise swap with the smaller child `c`. Now `c` is above both `x` and `c`'s old sibling, and `c` was not larger than its sibling, so that pair is fine. The only possible violation is again at `x`, one level lower. So the invariant is: **both subtrees below the current place are heaps, and the current element is the only possible violator**. The loop ends at a leaf at the latest.

**Why the build is linear.** A sift down from place `i` costs at most the **height** of that place (the number of levels below it), not the height of the whole tree. In a heap of `n` elements, about `n / 2` places are leaves (height 0, cost 0), about `n / 4` have height 1, about `n / 8` have height 2, and so on. The total work is at most

`n/4 · 1 + n/8 · 2 + n/16 · 3 + …  =  n · (1/4 + 2/8 + 3/16 + …)`.

The series in brackets adds up to 1, so the total is at most `n` swaps, not `n log n`. [[book:CLRS:236|(CLRS §6.3)]] gives the proof using at most `n / 2^(h+1)` nodes of height `h`, and [[book:PEARLS:162|(Programming Pearls, §14.2)]] explains the same idea with two small functions, `siftup` and `siftdown`.

**Check on the tiny example.** The build made 5 swaps for `n = 9`, well below the bound `n = 9` and far below the `9 · log2 9 ≈ 28` that a naive count would give. A sink from a place can travel at most the height of that place, the number of rows below it. In this tree, places 4, 3, 2 and 1 have heights 1, 1, 2 and 3, and the sinks made 0, 1, 2 and 2 swaps, never more than the height.

### What it costs

| Operation | Time | Notes |
|---|---|---|
| look at the top | `O(1)` | `h[1]` |
| push | `O(log n)` worst case, `O(1)` on average for random data | the new element floats up |
| pop the top | `O(log n)` | the last element sinks |
| build from `n` elements | `O(n)` | bottom-up sifts |
| build by `n` pushes | `O(n log n)` worst case | an input in decreasing order sends every element to the top |
| find an arbitrary element | `O(n)` | the heap has no order between branches |
| remove an arbitrary element | `O(n)` to find, `O(log n)` to fix | `priority_queue` cannot do it |
| memory | `n` elements, no pointers | a `vector` |

A test counted the swaps for building a heap from random numbers in two ways.

{{code: DS-04/heap-cost.run.md}}

Pushing one by one made about 1.28 swaps per element on random data. The bottom-up build made about 0.74. Both are linear on random input. The difference is in the worst case: for an input in decreasing order, `n` pushes into a min-heap make roughly `n log2 n` swaps (about 2·10^7 for `n = 10^6`), while the bottom-up build never exceeds `n`. The build is the one with a guarantee. The C++ function `make_heap` is also linear [[book:CLRS:229|(CLRS ch. 6)]].

### Example problem E1: the k-th largest so far

> **Problem.** Numbers arrive one at a time. After each number, print the k-th largest of the numbers that have arrived so far, or `-1` if fewer than `k` have arrived. (Equal numbers count separately.)
>
> Limits: n up to 2·10^5, k up to n, numbers between −10^9 and 10^9.

**Plan.**
1. Keep a **min-heap of at most** `k` **numbers**: the `k` largest seen so far. Its root is the smallest of those, which is exactly the k-th largest.
2. When a number arrives and the heap holds fewer than `k`, push it.
3. Otherwise, if the new number is **larger than the root**, it belongs among the `k` largest and the old root does not. Replace the root by the new number and sink it. If it is not larger, ignore it.
4. After each number, print the root, or `-1` if the heap has fewer than `k` numbers.

{{code: DS-04/kthstream.teach.cpp region=solve}}

The heap is a struct with a `vector` `h` and `h[0]` unused, so the children of `i` are `2i` and `2i + 1`. `push` appends and floats up. `replaceTop` writes the new value at place 1 and sinks it with the smaller-child rule. That does one sift instead of a pop followed by a push.

The program was checked against a brute-force program that sorts everything seen so far after each arrival, on 1,000 random small inputs and 6 hand-made inputs. The random inputs use up to 12 numbers and `k` from 1 to 5, in four kinds: only values 0 to 3 (many repeats), the whole range of ±10^9, increasing and decreasing. The hand-made inputs cover a single number with `k = 1`, `k` larger than `n`, five equal numbers, increasing and decreasing runs of six, and the extreme values ±10^9 with `k = 3`.

**Cost.** Each number costs one comparison with the root and at most one sift of `log2 k` steps: `O(n log k)` in all, with memory `O(k)`.

**Contest version.** `priority_queue` with `greater<int>`: push, and pop when the size passes `k`.

{{code: DS-04/kthstream.contest.cpp region=snippet}}

It passed the same tests. After the pop, the heap holds the `k` largest numbers, and `top()` is the smallest of them: the k-th largest.

### Where the picture breaks

- **A clinic board can be read at a glance.** A heap cannot be searched. To find a patient other than the first, you walk the whole array: `O(n)`. If you need to find or delete by value, you need a `set` ([[DS-04.04]]).
- **The nurse looks at the whole board.** A heap compares only a parent with its children. Two cards on neighbouring branches have no known order. Printing the array does not give a sorted list.
- **The most urgent patient can change urgency.** A heap cannot change a card in place. The usual trick is to push a new card and ignore the old one when it comes to the top ("lazy deletion", [[LNG-18.05]]).
- **A board has as many rows as it needs.** The array version has a hidden cost: when the vector grows, it may reallocate. That is amortised `O(1)` per push, but one push can be slow.

### Mistakes and misconceptions

> [!watch] Believing the array is sorted
> `1 2 7 3 4 8 9 6 5` is a valid min-heap, and it is not sorted. Only place 1 is guaranteed to be the minimum.

> [!watch] Sinking towards the larger child
> In a min-heap, always swap with the **smaller** child. With the larger child, the smaller one ends up as the child of a larger parent, and the heap property breaks. In a max-heap the rule flips.

> [!watch] A sift down that forgets the second child
> `c + 1 <= n` must be checked before `h[c + 1]` is read. For a node with only a left child, `h[c + 1]` is outside the heap.

> [!watch] Off-by-one between 0-based and 1-based
> With places from 1, the children are `2i` and `2i + 1`. With places from 0, they are `2i + 1` and `2i + 2`. Mixing the two makes every parent point to the wrong place.

> [!watch] Building the heap from place 1 upward
> The build loop must go **down** from `n / 2` to 1. Going upward sinks a card before its subtrees are heaps, and the invariant is lost.

> [!watch] Using a max-heap for the k largest
> To keep the `k` largest, you need a **min**-heap: its root is the one to throw out. A max-heap of size `k` keeps the `k` smallest.

> [!watch] Expecting priority_queue to be a min-heap
> `priority_queue<int>` is a max-heap. Pass `greater<int>` as the third template argument for a min-heap ([[LNG-18.05]]).

### Check yourself

**Which child should rise?** A min-heap loses its root. The last value, 9, moves to the top, with children 5 and 2. Is swapping with the first smaller child enough?

<details class="answer">
<summary>Show the reasoning</summary>

Swapping with 5 leaves 2 below 5, so the root still breaks the rule. Lift 2 instead. It is no larger than either 5 or 9. Only the branch that received 9 can still need repair. That single remaining branch explains why sifting follows one path.

</details>

**1. Predict.**
Push 5, 3, 8, 1 one after another into an empty min-heap. What is the array (places 1 to 4) after the last push?

<details class="answer">
<summary>Show answer</summary>

`1 3 8 5`. After pushing 5: `5`. After 3: it floats above 5: `3 5`. After 8: `3 5 8`. After 1: it sits at place 4, the child of place 2 (holding 5), swaps with 5 and then with 3 at place 1: `1 3 8 5`.

</details>

**2. Find the bug.**
A sift down for a min-heap reads `if (c + 1 <= n && h[c + 1] > h[c]) ++c;`. What goes wrong?

<details class="answer">
<summary>Show answer</summary>

It picks the **larger** child. After the swap the smaller child sits below a larger one. The test must be `h[c + 1] < h[c]` for a min-heap.

</details>

**3. Which places are leaves?**
In a heap of 11 elements numbered from 1, which places are leaves, and where does the build loop start?

<details class="answer">
<summary>Show answer</summary>

Places 6 to 11 are leaves (their children, places 12 and above, do not exist). The build loop starts at `n / 2 = 5` and goes down to 1.

</details>

**4. Complexity.**
You must build a heap from 10^6 numbers. Compare `make_heap` with 10^6 calls to `push_heap` on worst-case input.

<details class="answer">
<summary>Show answer</summary>

`make_heap` is `O(n)`: at most about 10^6 swaps. Repeated pushes of a decreasing sequence into a min-heap take `O(n log n)`: about 20 swaps each at the end, around 2·10^7 in all.

</details>

**5. Parents and children.**
Place 13 in a 1-based heap: what is its parent, and what are the children of place 6?

<details class="answer">
<summary>Show answer</summary>

The parent of 13 is `13 / 2 = 6`. The children of 6 are places 12 and 13.

</details>

**6. Choose the heap.**
You must keep the 3 smallest numbers seen so far in a stream. A min-heap or a max-heap, and why?

<details class="answer">
<summary>Show answer</summary>

A **max**-heap of size 3. Its root is the largest of the three, which is the first one to throw out when a smaller number arrives.

</details>

### Variants and extensions

- `d`**-ary heaps.** Each node has `d` children. Pushes get cheaper (shorter paths), pops get dearer (compare `d` children). Dijkstra's algorithm with many edges sometimes uses `d = 4`.
- **Index heaps (decrease-key).** Keep a second array that stores each item's place in the heap, so you can change one item's value and sift it. Useful for Dijkstra.
- **Two heaps for the median.** A max-heap of the lower half and a min-heap of the upper half give the running median in `O(log n)` per number.
- **Merging heaps.** Binary heaps cannot be merged quickly. Leftist, skew and pairing heaps can, but contests rarely need them.
- **Heap of events.** A sweep over time often keeps pending events in a heap, which is the idea of [[SRT-02]].

### What to practise next

- **Drill 1:** by hand, build a min-heap from `7 3 9 1 6 2` with the bottom-up loop. Write the array after each sink and count the swaps.
- **Drill 2:** write `siftUp`, `siftDown` and `buildHeap` from memory for a max-heap, with places from 0. Test on 20 random arrays against `is_heap`.
- **Drill 3:** write a function `isMinHeap(h)` that checks the heap property for every place, and use it to test your push and pop on 1,000 random operations.

### Quick recap

- A heap is a complete binary tree stored in an array: parent `i / 2`, children `2i` and `2i + 1` (from place 1).
- The heap property is local: each node is not larger than its children (min-heap). Only the top is the minimum.
- Push: append, sift up. Pop: move the last to the root, sift down by the smaller child. Both `O(log n)`.
- Building bottom-up, from `n / 2` down to 1, is `O(n)`, because most nodes sit near the bottom and sink only a little.
- To keep the `k` largest of a stream, use a min-heap of size `k`: `O(n log k)`.
- A heap cannot search or remove by value.
