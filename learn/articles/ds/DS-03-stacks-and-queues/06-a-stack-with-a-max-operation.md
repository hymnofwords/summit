---
id: DS-03.06
title: "A stack with a max operation"
level: L2
hard: false
prereqs: [DS-03.05]
cues: ["a stack with a max operation", "stack with max", "stack with min", "cache the maximum", "store the answer with each item", "augmented stack", "queue with minimum", "min queue from two stacks", "queue from two stacks", "amortised constant time", "each item moves once", "O(1) maximum after pop", "extra information per item", "undo the maximum", "designing a data structure"]
---

### Asking one more question of a stack

A plain stack answers "what is on top?". Suppose the statement also asks: *"at any moment, what is the **largest** value in the stack?"* Pushes and pops keep coming, and the question arrives between them, perhaps `10^5` times.

The slow answer scans the whole stack on every question: `O(n)` each, `O(n²)` in total. A better answer notices that the maximum is only needed for the stack **as it is now**, and the stack only ever changes at the top. That is a big hint: whatever the maximum was before an item was pushed, it will be that again once the item is popped.

So we make every item **carry the answer for the pile below and including itself**. This is a small and very general design trick: *store with each item the extra fact you will need, computed when the item arrives.* The fact is correct for as long as the item is on the stack, and it disappears together with the item.

Then we use the same trick, with two stacks, to build a **queue** that answers "what is the smallest value waiting?" in `O(1)`. This is the first time you will see a structure built from two simpler ones, and the idea behind the min-queue in [[DS-12.04]].

> [!picture]
> **Everyday picture: a pile of trays with a sticker on each.** Each tray in a pile has a number on it. When you place a new tray, you write a sticker on it: *the biggest number in the pile, counting this tray and everything under it*. To find the biggest number now, you only read the sticker on the top tray. If you remove the top tray, its sticker goes with it, and the sticker on the new top tray tells you the biggest number of what is left. You never search.
>
> | With the trays | In the structure |
> |---|---|
> | the pile of trays | the stack |
> | the number on a tray | the value |
> | the sticker | the cached maximum stored with the item |
> | writing the sticker when placing a tray | `max(new value, sticker of the tray below)` |
> | reading the biggest number | read the sticker on the top item: `O(1)` |
> | removing a tray | pop: item and sticker leave together |
> | the sticker on the tray below | the answer for what remains: already correct |

![A pile of five trays with values 3 1 4 1 5 from bottom to top, each with a sticker showing the biggest value up to that tray: 3, 3, 4, 4, 5. Removing the top tray removes its sticker, and the next sticker says 4.](img/stickers.svg)

### The idea in plain words

**One variable is not enough.** Try the simplest idea: keep one number `M`, the maximum of the stack. A push is easy: `M = max(M, x)`. A pop is the problem. If the item you remove is `M`, what is the maximum of the rest? You do not know, and you would have to scan everything. The single variable forgets history.

**One number per item is enough.** Instead of one maximum, keep one for **every height of the stack**. Store pairs `(value, maximum so far)`.

- `push(x)`: the new maximum is `x` if the stack is empty, otherwise `max(x, maximum of the top item)`. Store `(x, that)`.
- `pop()`: remove the top pair. Nothing else to do: the pair below already holds the correct maximum for what remains.
- `max()`: read the second half of the top pair.

All three are `O(1)`. The memory is `O(n)`, one extra number per item.

For pushes `3, 1, 4, 1, 5` the pairs are `3/3`, `1/3`, `4/4`, `1/4`, `5/5`: the second number never decreases while we push, and it rises exactly when a new record value arrives. After two pops (the 5, then the 1), the top pair is `4/4`, so the maximum is 4: it was written when the 4 was pushed and is still true.

**A less wasteful version.** Many of the stored maxima are repeated (`3, 3, 4, 4`). You can keep a second stack that only gets a new entry when a *new record* arrives, together with a count for ties. It saves memory in the best case but is more delicate (ties!), so the plain pair version is the one to reach for first.

**Why not a heap?** A heap (priority queue) can give the maximum of a set, but removing an arbitrary item is awkward, and the stack always removes the *newest* item. The pair trick uses the stack discipline to avoid all the extra work ([[DS-04]]).

**A queue with a minimum.** Now the harder one: a **queue** (push at the back, pop from the front) that can report its smallest value. The trick above does not work directly: the item that leaves is the oldest, not the newest, so we cannot discard the sticker "with the item", since the stickers of the items after it count it.

Build the queue from **two stacks**:

- `in`: new items are pushed here.
- `out`: items are popped from here.

When `out` is empty and you need to pop, move **everything** from `in` to `out`, one item at a time. Moving reverses the order, so the oldest item ends on top of `out`. Both stacks are min-stacks: each item carries the smallest value at or below it.

- `push(x)`: `in.push(x)`.
- `pop()`: if `out` is empty, move all of `in` over (pop from `in`, push to `out`). Then pop from `out`.
- `min()`: the smaller of the two stack minima (ignore a stack that is empty).

The minimum of the queue is the smaller of "the smallest in `out`" and "the smallest in `in`", and each is read in `O(1)` from the sticker on its top.

**Why is it fast?** A single `pop` may move many items. But every item moves from `in` to `out` at most once, because after the move it is in `out`, and from there it can only leave. So over any run of operations the number of moves is at most the number of pushes, and each operation costs `O(1)` on average. This is again **amortised** analysis, the same argument as for the monotonic stack ([[CPX-02]]).

For pushes `5, 2, 8`, then a pop, the first pop moves all three items (3 moves) and returns 5; the later pops move nothing, since `out` still holds `2` and `8`.

### The precise version

A stack in which every item carries the largest value at or below it:

{{code: DS-03/maxstack.cpp region=max-stack}}

A queue with a minimum, built from two such stacks (here with minima), counting the moves:

{{code: DS-03/maxstack.cpp region=min-queue}}

{{trace: DS-03/maxstack.trace.md}}

The first table pushes `3 1 4 1 5` and shows each pair, then pops the 5 and the 1: the maximum falls from 5 to 4 without any search. The second table follows the two-stack queue. After the first three pushes the minimum is 2. The first pop moves all three items (the "items moved" column jumps from 0 to 3), and every later pop of those items costs no more moves. After `1` and `9` arrive the minimum is 1, and it stays 1 while 2 and 8 leave. The last line says both structures matched a scan of the plain contents on 120,000 random steps, and that no item ever crossed over more than once.

### Example 1 · The stack with a max

Push 3, 1, 4, 1, 5, and watch the pairs.

| action | stack from bottom to top (value/max) | max |
|---|---|---:|
| push 3 | `3/3` | 3 |
| push 1 | `3/3 1/3` | 3 |
| push 4 | `3/3 1/3 4/4` | 4 |
| push 1 | `3/3 1/3 4/4 1/4` | 4 |
| push 5 | `3/3 1/3 4/4 1/4 5/5` | 5 |
| pop → 5 | `3/3 1/3 4/4 1/4` | 4 |
| pop → 1 | `3/3 1/3 4/4` | 4 |

When the 5 leaves, the maximum falls straight to 4. When the second 1 leaves, it stays 4. The program never compared anything beyond the new value and the sticker below it.

### Example 2 · The queue with a minimum

Follow `5, 2, 8`, then pop, then `1, 9`, then two more pops.

1. Push 5, 2, 8 on `in`. The `in` stack has minima `5, 2, 2` (bottom to top). The queue minimum is 2.
2. Pop. `out` is empty, so move: pop 8 from `in` and push it on `out`, then 2, then 5. Now `out` has 8, 2, 5 from bottom to top. The first item pushed onto `out` is 8, so its sticker is 8. Then 2 goes on with sticker `min(2, 8) = 2`. Then 5 goes on with sticker `min(5, 2) = 2`. The top of `out` is 5, the oldest item. Pop it. Return 5. Three moves.
3. The queue now holds `2, 8`. `out` has 8, 2 and its top sticker is 2. `in` is empty. The minimum is 2.
4. Push 1 and 9 on `in`. Its minima are `1, 1`. The queue minimum is `min(2, 1) = 1`.
5. Pop: `out` is not empty, so no move. Return 2. Pop again: return 8. The queue holds `1, 9`; `out` is empty, `in` holds both, the minimum is 1.

Only the first pop did any moving. This is the typical pattern: a burst of work followed by many cheap steps.

### Example 3 · A queue of numbers and a window

Suppose numbers arrive one by one, and you keep only the last `k` of them: each time a new number arrives, the oldest leaves once the queue is longer than `k`. A queue with a minimum then gives the smallest of the last `k` numbers after every arrival, in `O(1)` per step. This is the fixed-size window that the sliding-window problems use, and the two-stack min-queue is one of two standard ways to do it. The other uses a deque of candidates and is the subject of [[DS-12.03]].

> [!why]
> **Why "store the answer with the item" works.** An item on a stack can only be removed when everything above it is already gone. So the stack below an item **never changes while the item is there**. Any fact about "the pile up to here" is fixed at the moment the item arrives, and it stays true until the item leaves. That makes the fact safe to compute once, store, and read for free. It works for the maximum, the minimum, the sum, the count of distinct values: anything that can be combined step by step from the pile below and the new item. A queue does not have this property (its front changes), which is why it needs two stacks.

### What it costs

| Structure | `push` | `pop` | `max` / `min` | Memory |
|---|---|---|---|---|
| stack with max | `O(1)` | `O(1)` | `O(1)` | `O(n)` (two numbers per item) |
| queue with min from two stacks | `O(1)` | `O(1)` amortised | `O(1)` | `O(n)` |
| plain stack + scan for max | `O(1)` | `O(1)` | `O(n)` | `O(n)` |

The worst single `pop` of the two-stack queue costs `O(n)` (when `out` is empty and `in` is full), but any `m` operations cost `O(m)` in total. If a problem asks for a worst-case guarantee on *every* operation, this structure is not enough, but contests almost never do.

### Where the picture breaks

- **Stickers can be read, not computed, on a real tray.** In the program the sticker is computed from the one below. This needs the combination (here, `max`) to be something you can compute from the old answer and the new value. A "median of the pile" cannot be done this way.
- **Removing a tray from the middle is allowed in the real world.** In a stack only the top leaves. If items can leave from anywhere, the sticker below would be wrong, and you need another structure ([[DS-15]]).
- **A sticker costs paper.** Each pair stores two numbers, so memory doubles. If memory is tight, use the record-only version or store positions.
- **A queue is not a pile.** The two-stack queue works because moving reverses the order. Without that reversal the oldest item would be at the bottom.
- **The worst case is not guaranteed.** A single operation may move every item. In real-time systems that is a problem; in a contest, only the total matters.

### Common mistakes

> [!watch]
> **Keeping a single** `max` **variable.** Symptom: correct until a pop removes the maximum, then wrong. Cause: the variable cannot go back to an older value. Fix: store the maximum with each item.

> [!watch]
> **Computing the sticker from the wrong neighbour.** Symptom: wrong maxima on non-empty stacks, or a crash on the first push. Cause: the first item has no item below. Fix: if the stack is empty, the sticker is the value itself, otherwise `max(value, sticker of the top)`.

> [!watch]
> **Moving only part of** `in` **to** `out`. Symptom: the queue returns items out of order. Cause: moving stops early, so a newer item ends up under an older one. Fix: move **all** of `in`, and only when `out` is empty.

> [!watch]
> **Moving when** `out` **is not empty.** Symptom: items come out in the wrong order. Cause: the transfer happened too early, so newer items are on top of the older ones. Fix: transfer only when `out` is empty.

> [!watch]
> **Forgetting the empty side in** `min()`. Symptom: a crash, or the minimum of an empty stack read as garbage. Cause: one of the two stacks is empty. Fix: if `in` is empty, answer from `out`; if `out` is empty, answer from `in`; otherwise take the smaller.

> [!watch]
> **Asking for the maximum of an empty structure.** Symptom: undefined behaviour. Cause: no item, no sticker. Fix: decide what the statement expects (often `-1`) and test `empty()` first.

> [!watch] **Popping the item but not its sticker.** Symptom: the maximum stays at a value that is already gone. Cause: two separate stacks are used, one for items and one for maxima, and only one of them is popped. Fix: store pairs (item, maximum so far) in a single stack, so that both always go together.


### Check yourself

1. **Q1:** Push 2, 7, 3. What pairs are stored, and what is the maximum after popping once?

<details class="answer">
<summary>Show answer</summary>

The pairs are `2/2`, `7/7`, `3/7`. After one pop (the 3) the top pair is `7/7`, so the maximum is 7.

</details>

2. **Q2:** Push 5, 1, 6 and pop twice. What is the maximum now?

<details class="answer">
<summary>Show answer</summary>

The maximum is 5. Store each value with the maximum up to that point, giving `5/5`, `1/5`, `6/6`. Removing 6 exposes the saved maximum 5 immediately, even though the exposed value is 1. Removing 1 leaves `5/5`.

</details>

3. **Q3:** In the two-stack queue, pushes `4, 9, 2`, then a pop. What does `out` look like, and what is returned?

<details class="answer">
<summary>Show answer</summary>

Moving gives `out` (bottom to top) `2, 9, 4`. The top is 4, the oldest item, which is returned. `out` keeps `2, 9`.

</details>

4. **Q4:** Why is the total cost of `m` queue operations `O(m)` even though a pop can move many items?

<details class="answer">
<summary>Show answer</summary>

Each item moves from `in` to `out` at most once. The number of moves is at most the number of pushes, so the total work over all operations is linear.

</details>

5. **Q5:** Can the same two-stack trick give the median of the queue?

<details class="answer">
<summary>Show answer</summary>

No. The stored fact must be computable from the pile below and the new item. A median of the pile cannot be updated that way. A median needs another structure, such as two heaps or an ordered set.

</details>

6. **Q6:** The stack holds 4, 1, 7 from bottom to top, each with the minimum so far. What are the stored pairs, and what is the minimum after one pop?

<details class="answer">
<summary>Answer</summary>

`(4, 4)`, `(1, 1)`, `(7, 1)`. After popping 7 the top pair is `(1, 1)`, so the minimum is still 1.

</details>

### Variants and extensions

- **Other facts.** Store the sum, the minimum, the gcd, or the number of items bigger than the top: anything combined step by step.
- **Only record changes.** Keep the second stack of maxima only for new records, with counts for ties, to save memory.
- **Min-queue by deque.** A deque of candidates in increasing order gives the queue minimum without two stacks, and is the standard tool for sliding windows ([[DS-12.03]], [[SRC-02]]).
- **Amortised thinking.** Both structures rely on "each item moves once" ([[CPX-02]]).
- **Queue by two stacks.** The reversal trick is the classic construction of a queue from stacks ([[DS-03.01]]).
- **Heavier needs.** For the maximum with removals from anywhere, use an ordered set or a heap with lazy deletion ([[DS-04]], [[DS-15]]).

### What to practise next

- **Drill 1:** by hand, push `6 2 9 4`, write the pairs, then pop twice and write the maximum after each.
- **Drill 2:** write the min-queue and test it against a scan of a `deque` on random operations ([[CON-03.07]]).
- **Drill 3:** change the pair to store the sum of the pile, and read the total in `O(1)`.

### Quick recap

- To answer "maximum of the stack" fast, store with each item the maximum at or below it.
- Push computes it from the item below, pop discards it, and the top item always holds the answer.
- The fact is safe to store because the pile below an item never changes while the item is there.
- A queue with a minimum uses two min-stacks: push to `in`, pop from `out`, move all of `in` to `out` only when `out` is empty.
- Each item moves at most once, so the cost is `O(1)` amortised.
- Handle empty structures explicitly, and never keep a single maximum variable.
