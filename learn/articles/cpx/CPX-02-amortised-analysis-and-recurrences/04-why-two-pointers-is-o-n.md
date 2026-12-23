---
id: CPX-02.04
title: "Why two pointers is O(n)"
level: L4
hard: false
prereqs: [CPX-02.01]
cues: ["two pointers complexity", "sliding window is linear", "nested while inside for", "monotonic stack complexity", "next greater element", "pointer only moves forward", "longest subarray with sum at most"]
---

> [!story] The two walkers
> A code review says: "You have a `while` inside a `for`. That is quadratic." The author replies: "The left pointer never goes back." Both look at the same eight lines. Only one of them has counted how far the left pointer can walk in total.
>
> It can walk `n` steps, ever. So the inner loop runs at most `n` times across the entire program, not `n` times per turn of the outer loop.

Sliding windows and monotonic stacks are the most common places where aggregate analysis is needed in contests. This section proves them linear, and shows the two ways the proof can fail.

### The picture: two walkers on one road

> [!picture] Neither walker turns back
> A front walker and a back walker move along a road of `n` paving stones. The back one may take several steps while the front one stands still. Neither ever goes backwards. Each takes at most `n` steps in the whole walk.
>
> | On the road | In the program |
> |---|---|
> | the front walker | `r` |
> | the back walker | `l` |
> | the stretch between them | the window |
> | one step | one pointer increment |
> | total steps | at most `2n` |

![Six array cells with the window between l and r; both move only to the right.](img/pointers.svg)

### The idea in plain words

**Count pointer moves, not loop entries.** Every turn of the inner loop moves `l` forward by one. `l` cannot pass `n`. So, over all turns of the outer loop together, the inner loop body runs at most `n` times.

### A tiny example by hand

Find the longest block of `2 1 3 4 1 1` with sum at most 7.

> [!pause] Before the table: predict
> At which `r` does `l` move more than once? How many pointer moves in total?

{{trace: CPX-02/window.trace.md}}

The total number of moves stays well under `12`.

### The precise version

**Window template.** For each `r` from `0` to `n - 1`: add `a[r]`; while the window is invalid, remove `a[l]` and increase `l`; record the answer.

**Claim.** The total work is `O(n)`, assuming adding and removing one element cost `O(1)`.

{{code: CPX-02/window.teach.cpp region=solve}}

Conditions needed:

1. `l` **never decreases.** It is declared outside the outer loop.
2. **Each step of the inner loop moves a pointer** (or removes an item for good).
3. **Updating the window is cheap.** A sum or a count is `O(1)`; a set is `O(log n)`.
4. **Correctness needs monotonicity:** if a window is invalid, every bigger one is too. That holds here because the numbers are non-negative.

### Why it works

**In one breath.** A counter that only rises and never passes `n` can rise at most `n` times.

**Proof of the bound.** Let `L` be the final value of `l`. The inner body increases `l` by one each time it runs, and nothing decreases it. So it runs exactly `L <= n` times over the whole program. The outer body runs `n` times. Total `O(2n)`.

**Proof the answer is right.** After the inner loop, `l` is the smallest start for which the window ending at `r` is valid. When `r` advances, the smallest valid start cannot move left: a start that was too early for the old `r` is still too early with one more non-negative number.

**Why** `l` **can stay at** `r + 1`**.** If `a[r]` alone exceeds the limit, the window empties: its sum is zero and its length `r - l + 1` is zero. The loop stops because `0 <= S`.

**Check on the tiny example.** `r` moved 6 times and `l` fewer than 6. ✓

### What it costs

`O(n)` time, `O(1)` extra memory, compared with `O(n^2)` for checking all blocks. For `n = 10^6` that is a million or two steps against five hundred billion.

{{code: CPX-02/window.contest.cpp region=snippet}}

### Example problem E1: the budget stretch

> **Problem.** Daily costs are listed. Find the longest run of consecutive days whose total is at most `S`.
>
> Limits: `1 ≤ n ≤ 2 x 10^5`, costs non-negative, `0 ≤ S ≤ 10^18`.
>
> Example: `2 1 3 4 1` with `S = 7` gives `3`.

**Plan.** The window template.

**Testing.** Compared with an `O(n^2)` check of every start.

### The second shape: a stack that waits

For each number, find the next strictly greater one to its right. Keep a stack of positions that are still waiting. A new value answers and removes every waiting position with a smaller value.

{{trace: CPX-02/nge.trace.md}}

{{code: CPX-02/nge.teach.cpp region=solve}}

The inner `while` can pop many positions at once, as when `6` arrives. But each position is pushed once and popped at most once. So there are at most `n` pushes and `n` pops in the whole run: `O(n)`.

The waiting values are always non-increasing from bottom to top. That is why the scan can stop at the first value that is not smaller: everything under it is at least as large.

{{code: CPX-02/nge.contest.cpp region=snippet}}

### How to write the proof in one line

State the quantity, its direction and its limit.

| code shape | the line that proves it |
|:---|:---|
| sliding window | "`l` only increases and is at most `n`" |
| monotonic stack | "each index is pushed once, popped at most once" |
| merging two sorted lists | "each step advances `i` or `j`, both at most `n`" |
| three-sum with sorted array | "for each fixed first element, the two pointers meet in at most `n` steps", giving `O(n^2)` |

The last line is worth noting: two pointers inside an outer loop that **resets** them is `n` per outer step. That is still far better than the triple loop.

### Worked example: cheap and wrong

Let the costs be `6 -5 3`, with `S = 4`. The window meets 6, which is too much, and drops it. It goes on with `-5` and `3` and reports length 2. But the whole block has sum 4 and length 3.

The count of pointer moves is still at most `2n`. So the **cost** proof holds, and the **answer** is wrong. The two proofs are separate. Cost needs only "pointers never go back". Correctness needs "a longer block never has a smaller sum", and negative values destroy it.

### Where the picture breaks

> [!picture] Where the walkers stop helping
> The bound needs walkers that never turn back.
>
> | The picture says | What to remember |
> |---|---|
> | the back walker never returns | a reset inside the outer loop restores the quadratic bound |
> | a longer window is worse | with negative numbers it may become valid again, and the method is wrong |
> | each step is cheap | recomputing the window's sum or maximum from scratch adds a factor |
> | the answer follows the walkers | "count subarrays with sum exactly k" with negatives needs a hash map |

**Negative numbers.** With `a = 5, -5, 3` and `S = 4`, the whole array has sum `3` and is valid. The window drops `5` at `r = 0` and never gets it back, answering `2`. The running time is still linear, but the answer is wrong. Speed and correctness are separate proofs.

### Mistakes and misconceptions

> [!watch] Declaring l inside the loop
> `for r: int l = 0; while ...` restarts the walk each time and costs `O(n^2)`.

> [!watch] Adding up the window again in each step
> The pointers move only `2n` times, but `accumulate` over a window of length `n/2` costs `n/2` each time. The whole is quadratic again, and the code still looks like two pointers. Keep the sum in a variable: add the entering value and subtract the leaving one.

> [!watch] Calling it quadratic from the nesting
> There is a `while` inside a `for`, and `n = 10^5`. "That is `10^10`", you think, and throw the solution away. But the left pointer only moves forwards, at most `n` steps in the whole run. Together there are `2·10^5` steps. Ask how often the inner line runs **in total**.

> [!watch] Using it with negative values
> For `5 -4 3` and the limit 4, the window `5 -4 3` with the sum 4 is allowed. But the pointer moves on at the first 5, since `5 > 4`, and you find length 2. With negative values a longer window can have a smaller sum. Use prefix sums instead.

> [!watch] Popping with the wrong comparison
> `<=` instead of `<` in the next greater element answers equal values, which are not strictly greater.

> [!watch] Forgetting unanswered positions
> For `5 3 1` no element has a larger one behind it. All three stay in the stack, and nobody writes their answers. If the array was not filled before, it contains random numbers or the values of the last test. Fill it with the "none" value first, here `0`.

> [!watch] Stopping the left pointer too early
> With `while (sum > 7 && l < r)` the window always keeps one element. For the single value 9 and the limit 7 the program reports the length 1, but no block is allowed. Let `l` go up to `r + 1`. The window is then empty, with the sum 0 and the length 0.

### Check yourself

**1. Predict.** For `a` sorted in decreasing order, how many pops does next greater make?

<details class="answer">
<summary>Is anything ever larger?</summary>

None. Each new value is smaller than the top, so all `n` positions stay in the stack.

</details>

**2. True or false.** The inner loop of the window runs at most once per outer step.

<details class="answer">
<summary>Look at a large arrival</summary>

False. In one step it can run many times. Only the total is limited, because each element is removed at most once.

</details>

**3. Find the bug.** `if (sum > S) sum -= a[l++];`

<details class="answer">
<summary>One removal may not suffice</summary>

It must be `while`. One large value may force several small ones out, and `if` removes only one of them.

</details>

**4. What changes if...** the window must have at most `k` distinct values?

<details class="answer">
<summary>Same walkers, new bookkeeping</summary>

Keep counts in an array or map and the number of distinct keys. Adding and removing are still cheap.

</details>

**5. Compute by hand.** Next greater for `2 7 3 5`.

<details class="answer">
<summary>Run the stack</summary>

`2, 0, 4, 0`, with positions counted from 1. After 2 comes 7, after 3 comes 5, and the 0 stands for "none".

</details>

**6. Explain it back.** Why is the stack non-increasing?

<details class="answer">
<summary>What happens before a push?</summary>

All smaller values are popped first, so the new value goes on top of something at least as large.

</details>

### Worked example: counting valid blocks

The same walk counts instead of maximising. After shrinking, the valid blocks ending at `r` are exactly those starting anywhere from `l` to `r`: there are `r - l + 1` of them. Adding that number for every `r` counts all blocks with sum at most `S` in `O(n)`, although the count itself can be about `n^2 / 2`. For `n = 2 x 10^5` that is twenty billion, so the total needs 64 bits.

### Worked example: at most k distinct values

The question: what is the longest block of `1 2 1 3 2 2` with at most 2 distinct values?

| r | value | after shrinking, l | counts inside | length |
|:---:|:---:|:---:|:---|:---:|
| 0 | 1 | 0 | 1:1 | 1 |
| 1 | 2 | 0 | 1:1, 2:1 | 2 |
| 2 | 1 | 0 | 1:2, 2:1 | 3 |
| 3 | 3 | 2 | 1:1, 3:1 | 2 |
| 4 | 2 | 3 | 3:1, 2:1 | 2 |
| 5 | 2 | 3 | 3:1, 2:2 | 3 |

The answer is 3. At `r = 3` the left pointer moved twice in one step. Over the whole run it moved three times. The bookkeeping is a count per value and the number of values with a positive count. Both change by one per pointer move.

### Worked example: the largest rectangle

Bars of heights `2 1 5 6 2 3` stand side by side. The largest rectangle inside them has area 10, from the bars of heights 5 and 6. Keep a stack of positions with increasing heights. When a lower bar arrives, pop taller ones: for each popped bar the new position is its right limit, and the position now on top is its left limit. Every bar is pushed once and popped once, so the whole job is linear, although one arrival may close many rectangles.

### When the pointers come from both ends

In a sorted array, to find two values with a given sum, start one pointer at each end. If the sum is too small, raise the left one; if too large, lower the right one. The pointers approach each other and the distance between them falls by one every step, so there are at most `n - 1` steps. The quantity that proves the bound here is the gap, which only shrinks.

The correctness argument is separate again. If `a[l] + a[r]` is too small, then `a[l]` added to anything at or before `r` is also too small, so `l` can be discarded for good.

### A test harness idea

Count pointer moves in a debug build and assert that the count is at most `2n`. An accidental reset, or a `while` that moves a pointer backwards, fails the assertion on a small input long before it times out on a big one. The same trick works for a stack: assert that pushes are at most `n` and pops at most pushes.

### Change one thing

Ask for the shortest block with sum **at least** `S`. Predict the loop. Shrink while the window is still valid, recording its length before each removal. The same two walkers give `O(n)`; only the moment of recording changes.

### Variants and extensions

- **Window maximum** uses a monotonic deque, `O(n)` by the same count.
- **Largest rectangle in a histogram** is a monotonic stack.
- **Merging sorted arrays** is two pointers with one on each.
- **Recurrences** come next, for algorithms that call themselves.

### What to practise next

- Add a move counter to your window code and check it never passes `2n`.
- Solve next smaller element to the left.
- Continue with recurrences.

### Quick recap

- A pointer that only rises moves at most `n` times.
- Each index is pushed and popped once.
- Speed and correctness need separate arguments.
- Negative values break the window.
