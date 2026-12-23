---
id: DP-07.03
title: "DP over sorted events with binary search"
level: L5
hard: false
prereqs: [DP-07.02]
cues: ["bookings with start, end and pay", "at most k non-overlapping events", "weighted interval scheduling with a cooldown", "sort by end time then binary search", "dp over events in order", "which earlier event can come before this one", "n up to 2e5 intervals"]
---
> [!story] The charter drone
> A drone can fly one job at a time. Each booking has a start minute, an end minute and a pay. After a job ends the drone recharges for g minutes, so the next job must start at least g minutes after the last one ended. The owner's licence allows at most K jobs a day. Which jobs earn the most?
>
> The naive idea tries every subset: 2^n. A first DP tries, for each booking, every earlier booking it could follow: n² per layer. With 10^5 bookings that is 10^10 steps per layer.

[[DP-02.04]] solved weighted interval scheduling: sort by end time, then binary search for the last compatible talk. Here are two changes: a **recharge gap** and a **limit on the number of jobs**. Both fit the same shape, and seeing how is the point of this section.

### The picture: a line of finished parcels

> [!picture] A shelf of finished jobs
> Put the bookings on a shelf in order of finishing time, left to right. A new job looks at the shelf and asks: "which of these were finished early enough for me to follow them?" Because the shelf is sorted by finishing time, the answer is always a block at the left end. You only need to find where that block stops.
>
> | On the shelf | In the program |
> |---|---|
> | jobs in order of finishing | the sorted array |
> | "finished early enough" | end ≤ my start − g |
> | the block at the left end | the first `before[i]` jobs |
> | finding where it stops | `upper_bound` on the end times |
> | the best total in the block | `fewer[before[i]]` |
>
> The picture has limits. They are listed under "Where the picture breaks".

![Five bookings on a timeline. Booking D starts at 7, so with a gap of 1 an earlier booking must end by 6; a dashed line at 6 shows that A and B qualify.](img/03.svg)

### The idea in plain words

Sort by end time. Let `best[i]` be the most you can earn using only the first i bookings. For booking i you either skip it or take it. If you take it, the earlier part of your day can use only the block of jobs that finished in time. That block is a prefix, and the best over a prefix is already stored. Binary search finds where the prefix ends.

To limit the number of jobs, keep one table per count. A table for "at most k jobs" is built from the table for "at most k − 1 jobs".

### A tiny example by hand

The bookings are A (0–4, pay 5), B (2–6, pay 7), C (5–8, pay 4), D (7–10, pay 6) and E (9–12, pay 3). The gap is g = 1. The columns show the best totals with at most 1 job and at most 2.

> [!pause] Predict
> For D, which earlier jobs end early enough, and what is the best single job among them?
>
> <details class="answer">
> <summary>Look for ends no later than 6</summary>
>
> A and B end at 4 and 6, so both qualify. The best single job among them is B, paying 7.
>
> </details>

{{trace: DP-07/03.trace.md}}

Read row D. Its latest allowed end is 7 − 1 = 6, so `before` is 2: jobs A and B. Taking D with one earlier job earns 7 + 6 = 13. Row E does not beat it, so the answer with K = 2 is 13, from B and D.

### The precise version

Sort the bookings by end. Let `p[i]` be the number of bookings among the first i − 1 whose end is at most `start_i − g`. Let `best[k][i]` be the most earned with at most k jobs from the first i.

$$best[k][i] = \max\big(best[k][i-1],\; best[k-1][p[i]] + pay_i\big)$$

In words: skip job i and keep the old best, or take it on top of the best plan with one job fewer drawn from the compatible prefix. The base cases are `best[0][i] = 0` and `best[k][0] = 0`.

```pseudo
sort bookings by end
for i from 1 to n:
    p[i] ← number of ends ≤ start[i] − g          (binary search)
fewer ← zeros
repeat K times:
    now[0] ← 0
    for i from 1 to n:
        now[i] ← max(now[i−1], fewer[p[i]] + pay[i])
    fewer ← now
```

### Why it works

**The reason in one breath:** in the sorted order, the jobs that can come before job i form exactly the first `p[i]` jobs.

**The prefix claim.** A job j can precede i when `end_j ≤ start_i − g`. The ends are sorted, so the jobs that satisfy this are a prefix. It cannot include job i itself, because `end_i > start_i ≥ start_i − g`. So the prefix lies entirely before i.

**The recurrence.** Take an optimal plan for (k, i). Either it does not use job i, and then it is a plan for (k, i − 1). Or it does, and job i has the largest end in the plan. All its other jobs finished at least g before job i starts, so they are among the first `p[i]`. They number at most k − 1. So the rest is a plan for (k − 1, p[i]). The recurrence takes the better of the two.

**Why sorting by end, not start.** With ends sorted, "finished early enough" is a prefix. With starts sorted, a job that started early may still be running.

### What it costs

Sorting O(n log n), one binary search per job, then K passes of n steps. Total O(n log n + nK). Memory is O(n) since each layer needs only the one before.

With K large and n = 2·10^5, nK is 4·10^10, too slow. If K is at least the largest number of jobs that fit, the limit stops mattering. Drop the layers and keep a single table (that is the unlimited version). Binary search needs sorted data and nothing more.

### The code

{{code: DP-07/03.cpp region=main}}

The lambda sorts by end. `ends` is a copy used only for searching. `before[i]` is found once and reused in every layer. The order of the two loops matters: the outer loop counts jobs, the inner one walks the shelf. `fewer` is the finished previous layer, so job i can never be taken twice.

The program was checked against every subset on 1,000 random inputs, including touching ends, zero gaps and limits of one.

> [!why] When two pointers can replace the search
> If you sort by start as well, the values `start_i − g` only increase, so a single pointer can walk forward over the ends. That is O(n) after sorting. The binary search is simpler and does not care about the order of the queries.

The contest version below shows what happens when K is at least n. The limit can never bind, so one table updated in order is enough. It searches directly in the sorted jobs, so no separate array of ends is needed.

{{code: DP-07/03c.cpp region=snippet}}

The comparison in the lambda asks "is this time before that job's end?". `upper_bound` then returns the first job ending after the cut, which is the size of the block. It searches only the first i jobs, so a job can never follow itself.

### Example problem E1: which jobs, not only how much

**Statement.** Same bookings. Report the chosen jobs for the two-job answer of 13 in the table.

**Reasoning.** The table already contains the story. Walk backwards from the last row of the two-job layer. If `two[i]` equals `two[i − 1]`, job i was not needed. Otherwise it was taken: record it, jump to `before[i]`, and drop to the one-job layer.

```pseudo
i ← n, k ← K
while k > 0 and i > 0:
    if best[k][i] = best[k][i−1]:
        i ← i − 1
    else:
        output job i
        i ← p[i], k ← k − 1
```

On the example: `two[5] = 13` equals `two[4]`, so E is skipped. `two[4] = 13` differs from `two[3] = 9`, so D is taken. Jump to i = 2 with one job left. `one[2] = 7` differs from `one[1] = 5`, so B is taken. The plan is B then D: 7 + 6 = 13.

Recovering the choice needs all K layers, O(nK) memory. If you only need the value, keep two.

### Variations you will meet

- **Jobs end when they start.** A booking with zero length makes `end = start`, so the prefix could contain job i itself. Restrict the search to indices before i.
- **Gap depends on the pair** (travel between two places). The compatible set is no longer a single prefix. Group by place, or use a tree as in [[DP-07.02]].
- **Pay falls if you are late.** The value of following job j then depends on `end_j`, so store `best[j] + c·end_j` in a tree and ask for its maximum. This is the trick of [[DP-07.01]] again.
- **Sorted by start instead.** Define `best[i]` as the most earned from job i to the end. Then search for the first job that starts at `end_i + g` or later. Either direction works; pick one and stay with it.

### Where the picture breaks

- **A real shelf shows one order.** Sorting by end is chosen because "compatible" is then a prefix. A different rule needs a different order.
- **The shelf does not overlap.** Jobs on the timeline overlap freely; only the chosen ones may not.
- **Picking greedily by pay from the shelf is wrong.** The most valuable job may block two good ones. The DP compares both.
- **The block is a prefix only when the gap is fixed.** Gaps that vary by pair break it.

### Mistakes and misconceptions

> [!watch] Sorting by start
> With bookings (7–9, 9), (7–8, 4), (8–12, 24), (16–17, 28), unlimited and no gap, sorting by start prints 61 instead of 56. It joins jobs that overlap.

> [!watch] Using `lower_bound` for the block
> A job ending exactly at `start − g` is allowed. Bookings (0–5, 3) and (5–9, 4) with no gap give 7. `lower_bound` prints 4.

> [!watch] Forgetting the gap
> With g = 2, bookings (0–5, 3) and (6–9, 4) cannot both run. Ignoring g prints 7 instead of 4.

> [!watch] Reading the current layer
> Using `now[before]` instead of `fewer[before]` ignores the job limit. With K = 1 and two disjoint jobs paying 5 and 9, it prints 14, not 9.

> [!watch] Forcing each job
> Dropping the "skip" option makes the last job compulsory. Two jobs paying 9 then 1 with K = 1 print 1.

> [!watch] Using the previous index instead of the search
> `fewer[i − 1]` assumes the previous job is compatible. Jobs (0–5, 3) and (1–6, 4) overlap, yet this prints 7.

> [!watch] Totals in an `int`
> Three jobs of 10^9 each make 3·10^9, and the program prints −1294967296. The pay of one job looks harmless, so the error is easy to miss. All tables, and the pay when it is added, should be `long long`.

### Check yourself

**1. Compute p.**
Ends are 3, 5, 5, 8, the gap is 1 and a job starts at 6. What is p?

<details class="answer">
<summary>Ends at most five</summary>

`p = 3`: three jobs end by 5, and with the gap of 1 that is the latest allowed end.

</details>

**2. Why is the job itself never in its own block?**

<details class="answer">
<summary>Compare its end with its start</summary>

Its end is after its start, so its end is greater than start − g.

</details>

**3. Predict.**
K = 1. What does the DP return?

<details class="answer">
<summary>Only one job may run</summary>

The largest single pay. The layer is built from the all-zero layer.

</details>

**4. Change the goal.**
Count the plans with the maximum pay. What must each cell hold?

<details class="answer">
<summary>A pair again</summary>

(best pay, number of ways). Skipping and taking are two different plans; add counts when they tie.

</details>

**5. Find the bug.**
A student sorts by end, but searches `starts` for the cut. Why is the answer wrong?

<details class="answer">
<summary>Which array is sorted?</summary>

Binary search needs the sorted array, which holds ends. Starts are not sorted, and the meaning is also wrong.

</details>

**6. Estimate.**
n = 10^5 and K = 100. Fine?

<details class="answer">
<summary>Multiply</summary>

10^7 cell updates plus 1.7·10^6 search steps. Yes.

</details>

### Change one thing

Let the drone also earn a bonus of 2 for every full 10 minutes of rest between two jobs. The compatible set is still a prefix, but the value of following job j now depends on its end time. The bonus is `2·floor((start_i − g − end_j)/10)`, and the floor stops us from splitting it into "j part" plus "i part". Group the earlier jobs by `end mod 10` and keep one running maximum per group. That is ten prefix arrays in place of one. Ask what changes when the period is 10^6 instead of 10, and why the trick would then be useless.

The next section charges penalties when an interval closes, which needs a tree that can add to a whole range: [[DP-07.04]].
