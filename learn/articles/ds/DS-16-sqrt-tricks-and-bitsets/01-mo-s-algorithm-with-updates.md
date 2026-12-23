---
id: DS-16.01
title: "Mo's algorithm with updates"
level: L6
hard: true
prereqs: [DS-11.04]
cues: ["Mo's algorithm with updates", "offline range queries with point changes", "distinct values with updates", "Mo with time"]
---

> [!story] The gallery that repaints itself
> A gallery has 100,000 paintings in a row. A photographer is asked 100,000 things: "how many different colours hang between painting l and painting r?"
>
> In [[DS-11.04]] the walls never changed, so the questions could be reshuffled freely. Now a painter walks in between the questions and changes single paintings. Each question must be answered for the wall as it was at that moment.

Plain Mo's algorithm sorts the questions and slides one window between them. A change breaks the sorting, because a question answered "too early" or "too late" sees the wrong wall. The repair is to stop treating time as something that only flows. **Time becomes a third knob** that you can turn forwards and backwards.

You need the whole list of changes and questions before you start. That is what **offline** means.

### The picture: a video with a rewind button

> [!picture] The restorer's log
> The painter keeps a notebook: "painting 4 went from blue to red". With the notebook you can put the wall in any past state. Turn a page forwards to repaint, turn it backwards to restore. The photographer now has three controls: the left edge of the frame, the right edge, and the notebook.
>
> | In the gallery | In the program |
> |---|---|
> | the frame's left edge | pointer `l` |
> | the frame's right edge | pointer `r` |
> | the page of the notebook | pointer `t`, the number of changes applied |
> | turning one page | apply or undo one change |
> | a photo request | a query `(l, r, t)` |

**Where the picture breaks.** A real painter repaints whole rooms. Here each page changes exactly one painting. A change to a whole range would cost as much as its length each time you turned that page.

![The window holds indices 1 to 4, and the time pointer sits after the first change.](img/01.svg)

### The idea in plain words

Give every question a **time stamp**: the number of changes that happened before it. Now a question is a point in three dimensions, (left end, right end, time). Sort the points so that consecutive ones are close in all three. Walk from point to point, one step at a time, keeping the answer up to date.

The only new move is turning a notebook page. It must update the answer only if the changed painting is inside the current frame.

> [!pause] Predict
> The frame covers indices 0 to 3. A page changes index 5. What must the program do to the counts of colours?
>
> <details class="answer">
> <summary>Look at the frame first</summary>
>
> Nothing to the counts. It still has to change the array itself, so that index 5 is right when the frame reaches it later.
>
> </details>

### Turning a page both ways

A change is stored as a position and a value. To apply it, swap the stored value with the array value. The notebook now holds the old value. Applying the same entry again swaps back, which undoes it. One function does both directions.

If the position is inside the window, first remove the old value from the counts, then add the new one. If it is outside, only swap.

{{code: DS-16/moupd.hpp region=solve}}

The helper `stat` is whatever you want to know about the window. It offers `add`, `remove` and `value`. For distinct colours it keeps a count per colour and the number of colours that are not zero.

{{code: DS-16/moupd.hpp region=stats}}

### A first worked example

The array is `1 2 1 3 2 1`, with index 0 first. Three changes arrive over time: index 1 becomes 1, then index 4 becomes 3, then index 0 becomes 2. Four questions are mixed in. The block size is 3, chosen small so that you can see it work.

Question 1 asks about [0, 3] before any change. Question 2 asks about [2, 5] after two changes. Question 3 asks about [0, 3] after all three. Question 4 asks about [1, 4] after one.

> [!pause] Predict the order
> All four left ends sit in block 0 and all right ends in block 1. Which key decides the order?
>
> <details class="answer">
> <summary>The third key</summary>
>
> Time. The order is questions 1, 4, 2, 3, with 0, 1, 2 and 3 changes applied.
>
> </details>

{{trace: DS-16/01.trace.md}}

The frame pointers moved 12 times and the time pointer 3 times. Each row's "values inside" already reflects the changes up to that time. Look at question 3: index 0 holds 2, index 1 holds 1. That is the wall after all three pages.

### The precise version

1. Replace each change by `(position, new value)` and number them in order.
2. Give each question `t` = the number of changes before it.
3. Pick a block size `B`. Sort questions by `(l / B, r / B, t)`.
4. Start with an empty window `l = 0, r = -1` and `t = 0`.
5. For each question, move `t` to its target, then `r` and `l`.
6. Record the answer under the question's original number.

Moving time first or last both work, because each flip checks the window as it is at that moment.

### Why it works

> [!why] One sentence
> The counts always describe the current window of the current array.

**What is being proved.** After the four pointer loops and the time loop, `stat` describes exactly the values at indices l to r in the array after `t` changes.

**Start.** The window is empty, the array is the original one and `stat` is empty.

**Each step keeps it.** Growing the window adds the value now standing at the new index. Shrinking removes the value now standing at the old index. Flipping change `i` when its position is inside removes the value that was there and adds the new one. Outside the window it alters only the array.

**Undo is exact.** After applying change `i`, the entry holds the replaced value. Flips happen in order: forwards as `t` grows and backwards as it shrinks. So the change undone is always the last one applied. The swap restores what it replaced.

**End.** Every question is visited once, with `t`, `l` and `r` at its targets. So each recorded value is the right answer.

**A check on the example.** In row 2 of the trace the window is [1, 4] after one change. The array is then `1 1 1 3 2 1`, so the window reads `1 1 3 2`, and there are three colours.

### Why blocks of n^(2/3)

Here is the part that differs most from plain Mo. Call the number of changes `c`. The sort makes groups, one for each pair (block of `l`, block of `r`). There are about `n / B` choices for each block, so about `(n / B)²` groups.

| Movement | Cost in total |
|---|---|
| left end, inside a group | at most `B` per question: `qB` |
| right end, inside a group | at most `B` per question: `qB` |
| right end, sweeping from group to group | `n` for each block of `l`: `n²/B` |
| time, inside one group only forwards | at most `c` per group: `(n/B)² · c` |

With `q = c = n` the sum is about `nB + n²/B + n³/B²`. The first term grows with `B` and the last one shrinks. They meet where `B = n³/B²`, which gives `B = n^(2/3)`. The total is then about `n^(5/3)`.

> [!picture] Sorting a library in three directions
> Imagine shelves arranged by room, then by bay, then by date of return. A librarian walking the books in this order finishes one bay in date order before moving on.
>
> | In the library | In the sort |
> |---|---|
> | the room | block of `l` |
> | the bay in that room | block of `r` |
> | the date card | time `t` |
> | walking to the next date card | turning notebook pages |
> | bigger bays | more walking inside, fewer bays to visit |

**Where the picture breaks.** A librarian may skip between shelves freely. Here the distance in time is paid page by page, one change at a time.

### Worked example: choosing the block

For `n = q = 100,000` the value `n^(2/3)` is about 2,154. The square root of `n` is about 316. A test run used 100,000 random operations, half changes and half questions, with both sizes. With block 316 it took about 8.8 seconds on one machine. With block 2,154 it took about 1.5 seconds. Your machine will differ, but the gap comes from the `n³/B²` term.

### What it costs

| Part | Cost |
|---|---|
| sorting | `O(q log q)` |
| moves, with `q` and `c` about `n` | `O(n^(5/3))` |
| memory | `O(n + q + V)` for `V` values |

Plan on about 10^5 elements. At 2·10^5 the estimate grows to about 6·10^8 moves, which needs very cheap `add` and `remove`.

The values must be small enough to index a count array. Compress them first, and include every value that any change introduces. In the program the array has size `n + q`, which covers all of them.

### Example problem E1: the drawer of gloves

> A drawer is a row of `n` slots, each holding one glove of some design. Sometimes a glove is swapped for another design. Count the pairs of slots in [l, r] that hold the same design, at that moment.

**First attempt.** For each question, count designs in the range and add `k(k-1)/2`. That is `O(n)` per question, so `10^10` steps at the largest sizes.

**The observation.** Adding one glove of a design with `k` copies already in the window creates exactly `k` new pairs. Removing one destroys `k - 1`, counted before the removal. So `add` and `remove` are one line each. That is the whole new problem: the window, the time pointer and the sort stay as they are.

The `EqualPairs` struct above does this. The statistic's type is a template parameter, so the solver needs no edit.

**Check.** The values `0 0 1 0` contain three equal pairs among the zeros. Adding them in order gives 0, then 1 for the second zero, then 2 for the fourth glove: three in total.

### What it cannot do

**Online questions.** If each question depends on the previous answer, you cannot sort. Then you need a persistent structure or blocks on the array.

**Changes of a whole range.** A range change costs its length in each flip. Use a segment tree when the question allows one.

**Expensive add.** If `add` is `O(log n)`, the total gains that factor. Try to make `add` constant.

**The mex.** The smallest missing value needs a second structure over the counts, such as blocks of values with a fast update and a `O(√V)` search. Updates stay `O(1)` and the query pays the square root once.

### Mistakes and misconceptions

> [!watch] Ignoring whether the change is inside the window
> On `0 1 2`, ask [0, 1], change index 2 to 3, ask [0, 1] again. The right answers are 2 and 2. Without the test the second answer is 3, because a value that was never counted is removed.

> [!watch] Assigning instead of swapping
> Writing `a[pos] = other` loses the old value. With eight zeros, ask [4, 7] at time 0 and [0, 0] after the change to index 5. The sort visits the later question first. Undoing then leaves the new value in place, and the first answer becomes 2 instead of 1.

> [!watch] Forgetting to move time backwards
> Time can drop between groups. Dropping the second `while` gives the same wrong 2 as above.

> [!watch] Sizing the count array by the first values only
> A change may bring a value never seen before. With `Stat(n)` instead of `Stat(n + q)`, writing 3 into a two-element array goes past the end. The run printed 1 where 2 is right. Undefined behaviour can print anything.

> [!watch] Using a block of √n
> The answers stay right and the program slows. The measured case above went from 1.5 to 8.8 seconds.

> [!watch] Stamping time with the question's position
> `t` counts changes only, not all operations. Using the line number as `t` asks for changes that do not exist.

> [!watch] Undoing in the wrong order
> Entries must be flipped last first when going back. Flipping change 2 then change 3 again breaks the swap chain for a position changed twice.

### Check yourself

**1. Compute.** A list has 3 changes before question 5 and 7 before question 6. What `t` does each get?

<details class="answer">
<summary>Count only the changes</summary>

Question 5 has `t = 3` and question 6 has `t = 7`.

</details>

**2. True or false.** Flipping the same entry twice restores the array.

<details class="answer">
<summary>A swap undone</summary>

True, when no other flip to the same position happens in between.

</details>

**3. What changes if** there are no changes at all?

<details class="answer">
<summary>Every t is zero</summary>

The method is still correct. The block size `n^(2/3)` is no longer the best one, so use `√n` as in plain Mo.

</details>

**4. Predict.** A change writes the value already there, inside the window. What do the counts do?

<details class="answer">
<summary>Remove then add the same</summary>

They end where they started, after one removal and one addition. This is harmless.

</details>

**5. Find the bug.** A solver sorts by `(l / B, t, r)`.

<details class="answer">
<summary>Which pointer roams?</summary>

The right end can now jump anywhere inside a time-sorted group, so it may move `n` per question.

</details>

**6. Which technique?** 10^5 questions "how many distinct values in [l, r]" mixed with point changes, all given at once.

<details class="answer">
<summary>Three knobs</summary>

Mo with updates, with blocks of `n^(2/3)`: point changes become a third pointer, time.

</details>

**7. Explain it back.** Why does the block size depend on the number of changes?

<details class="answer">
<summary>Balance two costs</summary>

Larger blocks mean more end movement inside a group but fewer groups. Each group pays for the time pointer once. With few changes, smaller blocks win.

</details>

**Change one thing.** Ask for the number of values that occur exactly twice. Only the statistic changes: track `count == 2` before and after each add or remove. The assignment's first task asks for this.

### Book shelf for this lesson

The mapped pages treat only the static version: [[book:GCP:272|GCP §15.1 (p. 263)]] for square-root ideas. Updates are a standard extension that the pages do not cover, so the claims here rest on the proof above and on tests against a direct simulation. For the static method see [[DS-11.04]].
