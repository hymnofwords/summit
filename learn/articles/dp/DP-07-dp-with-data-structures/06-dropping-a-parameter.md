---
id: DP-07.06
title: "Dropping a parameter"
level: L5
hard: false
prereqs: [DP-07.05]
cues: ["dp state too big", "one parameter can be computed from the others", "store a minimum instead of a boolean", "move a dimension into the value", "which machine or tree I am on does not matter", "two machines minimise finishing time", "interleaving two strings"]
---
> [!story] Two printers in a hurry
> A shop has two printers. Job i would take a_i minutes on printer A and b_i minutes on printer B. Each job goes on exactly one printer. Both can run at once. When is the earliest moment both are finished?
>
> The honest table records "after i jobs, can printer A be busy x minutes and printer B y minutes?" With n = 100 jobs and totals near 10^5 minutes, that is 100 · 10^5 · 10^5 = 10^12 cells. It will not fit.

The table stores many facts you will never use. Among all the states with the same A time, you only care about the one with the smallest B time. This section is about spotting that.

### The picture: a scoreboard with only the best entry

> [!picture] The best of each shelf
> A shop sorts finished orders into shelves by one number, the A time. On each shelf it keeps only the order with the smallest B time. Any other order on that shelf is worse in every way that matters, so it can be thrown away.
>
> | In the shop | In the program |
> |---|---|
> | the shelf number | the time on printer A |
> | the one kept order | `least[x]` |
> | a discarded order | a state that is never better |
> | the empty shelf | "no plan gives this A time" |
> | choosing where job i goes | two candidates, keep the smaller |
>
> The picture has limits. They are listed under "Where the picture breaks".

![A large three-dimensional yes-or-no table turns into a single row over A time, each cell holding the smallest B time.](img/06.svg)

### The idea in plain words

A parameter can often leave the state in one of three ways. It can be **recovered** from the other parameters. It can move into the **value**, when you only want the best of it. Or it can be **irrelevant**: two states that differ only in it behave the same from then on, so keep the better one.

### A tiny example by hand

Jobs are (3, 5), (2, 4) and (4, 2), written as (minutes on A, minutes on B). The columns are A times from 0 to 9, and each cell is the smallest B time. A dot means that A time is impossible.

> [!pause] Predict
> After the first job, which two cells are filled?
>
> <details class="answer">
> <summary>One job, two choices</summary>
>
> Put it on B: A time 0, B time 5. Put it on A: A time 3, B time 0.
>
> </details>

{{trace: DP-07/06.trace.md}}

The finishing time of a plan is the larger of its two totals, `max(x, least[x])`. The smallest over all cells is 5: at A time 5 the B time is 2 (jobs 1 and 2 on A, job 3 on B).

### The precise version

Let `least[x]` be the smallest total B time among plans whose total A time is exactly x. Start with `least[0] = 0` and all others impossible. Adding job (a, b):

$$least_{new}[x] = \min\big(least[x] + b,\; least[x-a]\big)$$

In words: either the job goes to B, adding b to the best B time with the same A time, or it goes to A, moving from A time x − a. The answer is the minimum over x of `max(x, least[x])`.

Because `least[x − a]` lies to the left, scan x from high to low, as in [[DP-07.05]].

### Why it works

**The reason in one breath:** for a fixed A time, a smaller B time can never hurt any later choice.

**The exchange step.** Suppose two plans for the first i jobs have the same x, with B times y < y'. Any way of placing the remaining jobs adds the same extra to A and the same extra to B in both plans. So the first plan finishes no later. Therefore we may discard the second.

**The recurrence.** A plan for i + 1 jobs with A time x either put job i on B, coming from A time x, or on A, coming from x − a. In each case keeping only the smallest earlier B time is safe, by the exchange step. So the new minimum is right.

**Why max at the end.** The shop is done when the slower printer finishes.

### What it costs

The cells are now `total + 1`, where `total` is the sum of the a_i. Time is O(n · total). With n = 100 and a_i up to 1,000, total is 10^5, giving 10^7 updates and 10^5 cells. The three-dimensional table would have needed 10^12 cells.

### The code

{{code: DP-07/06.cpp region=main}}

The B time never exceeds the sum of the b_i, so an `int` with a sentinel of 10^9 is enough here. Check that for your own limits. The program matched all 2^n assignments on 1,000 random inputs, including very unequal printers.

> [!why] Which side goes into the value
> Index by the quantity with the smaller range, and keep the other as the value. If the A times are tiny and the B times huge, index by A.

### Recovering a parameter from the others

Some parameters carry no information of their own. Consider merging two queues into one line. The next example shows it.

#### Example problem E1: did the line come from two queues?

**Statement.** Two queues, `a` and `b`, send people one at a time into a single line `c`. Each queue keeps its own order. Could `c` have been produced this way?

The first state you might write is (i, j, k): people taken from a, from b, and placed in c. But every person placed came from a or b, so **k = i + j** at all times. There is no reason to store k. The state is (i, j).

{{code: DP-07/06i.cpp region=main}}

The program keeps one row over j. `can[j]` says whether the first i people of `a` and the first j of `b` can form the first i + j of `c`. The first length check matters: the recovery k = i + j only makes sense if the lengths add up.

**Check on a tiny case.** With `a = a`, `b = b` and `c = ab`, the answer is YES. With `c = abx` it is NO, since the lengths do not add up. It agreed with a direct search on 1,000 random inputs.

The same move appears whenever a count is fixed by others. If a grid walk goes only right and down, the number of steps is row + column. If every item is in exactly one of two boxes and you know how many are placed, one box's count tells you the other.

### Making a parameter irrelevant

A squirrel jumps between trees and collects acorns as it falls, and flying to another tree costs the same height from every tree. Then "which tree I am on" matters only for going straight down. Flights care only about the height. So keep, for each height, the best value over all trees in one extra array. That removes the tree from the flight transition and turns O(height · trees²) into O(height · trees). The book uses such a puzzle; the idea, not the numbers, is what to keep.

The test for this move: **ask what the future can see.** If two states with different values of a parameter offer exactly the same moves and costs, the parameter is irrelevant and you keep the better one.

### A checklist before you write the table

1. Is any parameter a formula of the others? Remove it.
2. Do you only want the smallest or largest of one parameter? Make it the value.
3. Do two states differing only in one parameter have identical futures? Keep the better.
4. Is a parameter bounded by the input more tightly than you think? Shrink its range.
5. After dropping something, write the **meaning of the cell** in one sentence. If you cannot, you dropped something you needed.

Write down the removed parameter as a comment next to the table, with the formula that gives it back. Whoever reads the code later will look for it, and that person is usually you, two weeks before the next contest.

A clear comment costs one line.

### Where the picture breaks

- **One kept item is enough only if "smaller is never worse".** If a later rule needs B time exactly 7, the discarded orders mattered.
- **A shop could keep two entries.** When two goals conflict and neither dominates, you must keep both.
- **Recovered parameters need exactness.** Recovery fails if the formula has rounding or if not every item is placed.
- **The value can hold only one number.** Two parameters in the value need an ordering between them.

### Mistakes and misconceptions

> [!watch] Scanning upwards
> Ascending x reuses a job on printer A. One job (1, 9) answers 1. It printed 9, and two such jobs gave 18 instead of 2.

> [!watch] Forgetting the B option
> Writing `min(onA, least[x])` keeps the old value without adding b. One job (9, 1) answers 1, but this printed 0.

> [!watch] Adding instead of taking the larger
> `x + least[x]` is total work, not finishing time. Two jobs (5, 5) give 5; this gave 10.

> [!watch] Capacity from one job
> The A time can reach the **sum** of the a_i. Three jobs (5, 100) give 15; with capacity 5 it printed 200.

> [!watch] Off by one in the recovered index
> In the queue merge the letter just placed is `c[i + j − 1]`. Using `c[i + j]` answers NO for `a`, `b`, `ab`.

> [!watch] Skipping the length check
> With `a = a`, `b = b` and `c = abx`, the last letter is never looked at: the table ends when both words are used up. It says YES for `ab`, and nobody asks about the `x`. Test `|a| + |b| = |c|` first. The dropped parameter `k = i + j` is right only then.

> [!watch] Dropping something the future needs
> If a rule said "no two consecutive jobs on A", the state would need to remember the last printer. Test: can two states with the same kept values now behave differently?

### Check yourself

**1. What can be recovered?**
State (row, column, steps) for walks that only go right or down.

<details class="answer">
<summary>Count the moves</summary>

Drop the steps. Each step goes right or down, so their number is always row plus column.

</details>

**2. Value or index?**
a_i ≤ 10^9 and b_i ≤ 10 for 100 jobs. Which time do you index?

<details class="answer">
<summary>Index the smaller range</summary>

B, because its total is at most `100 · 10 = 1000`. Indexing by A would need up to 10^11 cells. Store the smallest A time.

</details>

**3. Predict.**
Every job has a = b. What is the answer for jobs 7, 7, 7, 7?

<details class="answer">
<summary>Split evenly</summary>

14. Two jobs on each printer, and both finish at the same time.

</details>

**4. Explain the exchange.**
Why is (x, y) with y < y' always at least as good as (x, y')?

<details class="answer">
<summary>What do later jobs add?</summary>

The same amounts to both, so the order between them never flips.

</details>

**5. Find the flaw.**
A student drops the A time and keeps only the smallest B time. Why is that wrong?

<details class="answer">
<summary>Can you still compute the finish?</summary>

The finishing time needs both, and many plans with different A times cannot be compared by B alone.

</details>

**6. Variant.**
Three printers. How does the table change?

<details class="answer">
<summary>Two times become the index</summary>

Index by (A time, B time) and store the smallest C time. Only one of the three times can be the stored value.

</details>

### Change one thing

Add a switching cost: each time consecutive jobs go to different printers, the shop waits 1 minute. Now two states with the same A time can behave differently, depending on the last printer. Add one bit to the state, the last printer. A dropped parameter can come back the moment the rules change.

The next section handles states that are sparse rather than redundant: [[DP-07.07]].
