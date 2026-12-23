---
id: GRD-03.06
title: "Scheduling with deadlines"
level: L8
hard: false
prereqs: [GRD-03.05]
cues: ["scheduling with deadlines", "drop the smallest", "unit jobs", "Moore-Hodgson", "heap scheduling"]
---

> [!story] The tailor
> A tailor works on one order per day. Each order has a last day and a price. An order that is not finished by its last day pays nothing. There are more orders than days, so some must be refused.
>
> If the tailor always takes the best-paid order first, an order for tomorrow may be lost while they work on one that could have waited a month. If they always take the most urgent, they may spend the day on something nearly worthless. The two wishes, "urgent first" and "valuable first", pull in different directions. The solution uses both: **urgent** decides the order in which we look, **valuable** decides who stays.

### The picture: a full calendar evicts the cheapest

> [!picture] Accept everything, then remove the worst
> The tailor goes through the orders by their last day and keeps a pile of accepted ones.
>
> | In the shop | In the program |
> |---|---|
> | the last day of an order | the deadline `d` |
> | the price | the profit |
> | accepting | push into the min-heap |
> | more accepted orders than days until `d` | heap size above `d` |
> | cancelling the worst-paid order | pop the smallest |

![Each arriving order causes at most one eviction](img/deadlines.svg)

### The idea in plain words

Process the orders by deadline. Accept each one. If the accepted orders no longer fit into the days available so far, cancel the cheapest of **all** accepted ones, not only the newest. It is the regret idea of [[GRD-03.02]]: an accepted order is a decision that can be taken back at a known price.

### A tiny example by hand

The orders (last day, price): (1, 5), (1, 9), (2, 4).

{{trace: GRD-03/deadlines.trace.md}}

Accept (1, 5): one order for one day. Accept (1, 9): two orders, but only one day. Cancel the 5. Accept (2, 4): two orders for two days. The total is `9 + 4 = 13`.

> [!pause] Predict first
> Now add the order (2, 7). What is the result?
>
> <details class="answer">
> <summary>Answer</summary>
>
> 16. After accepting it there are three orders for two days: 9, 4 and 7. The cheapest is 4, and it goes. `9 + 7 = 16`.
>
> </details>

### The precise version

All jobs take one unit of time. The job `i` must be done in one of the slots 1 to `d_i`.

1. Sort by deadline.
2. Push the profit into a min-heap and add it to the total.
3. If the heap has more than `d` elements, remove the smallest and subtract it.

{{code: GRD-03/deadlines.teach.cpp region=solve}}

One removal is enough. Before the push the heap had at most as many elements as the **previous** deadline allows, and that is no more than the current one allows.

**The actual plan.** The heap contains only the profits. For the plan, store the job numbers as well. In the end sort the accepted jobs by deadline and put them into the slots 1, 2, 3, … in this order.

### Why it works

**When does a set fit?** A set of unit jobs can be done on time exactly when, for each day `t`, at most `t` of its jobs have a deadline up to `t`.

*Necessary:* these jobs must all lie in the first `t` slots. *Enough:* sort the set by deadline and put the job at position `j` into slot `j`. Suppose the job has deadline `t`. The jobs at the positions 1 to `j` all have deadlines up to `t`, so `j ≤ t`. It is on time.

**In one breath.** The set always fits, and each removal throws away the least that has to go.

**In more detail.** Claim: after each deadline-sorted prefix, the heap is a most valuable set that fits, for the jobs seen so far.

The sets of jobs that fit form a matroid, as [[GRD-03.04]] listed. We look at one step. The new job `x` is added to the best set `H` of the previous jobs.

- If `H + x` fits, it is best. Any fitting set `B` of the seen jobs has `w(B − x) ≤ w(H)`, since `B − x` uses only previous jobs. So `w(B) ≤ w(H) + w(x)`.
- If `H + x` does not fit, then only the condition for the current deadline `d` is broken, because all earlier conditions held in `H` and `x` counts only for `d` and later. So `H + x` has exactly `d + 1` jobs, all with deadlines up to `d`. Removing **any one** repairs it: conditions for smaller days only become easier. Removing the cheapest gives the best subset of `H + x`. That it is also best among all fitting sets is the matroid property: when an element is added to a best basis, a new best basis is reached by one exchange inside the dependent set.

**Check on the tiny example.** After the job (1, 9), `H + x = {5, 9}` has 2 jobs for `d = 1`. Removing either would do, and the 5 is cheaper. ✓

### What it costs

`O(n log n)` for sorting and for the heap. The deadlines may be as large as `10^9`; the code never makes an array over the days.

### Example problem E1: the tailor

> **Problem.** Each job takes one day and pays only if it is done by its deadline. Print the largest total profit.
>
> Limits in the local tests: `n ≤ 11`.
>
> Example: `(1,5) (1,9) (2,4)` gives `13`.

**From first reading to a plan.** Unit time, a deadline, a value: that is this problem in its purest form. For jobs with different lengths, read on.

**Testing.** The comparison goes through all subsets and tests the condition for each day. Edge cases are equal deadlines, and one deadline far beyond `n`.

{{code: GRD-03/deadlines.contest.cpp region=snippet}}

### A second way: latest free slot

Sort by **profit**, largest first. Put each job into the latest free slot up to its deadline. If there is none, refuse it. Using the latest slot keeps the early ones free for urgent jobs.

A simple search for the slot costs `O(n²)` in the worst case. With union–find it is almost linear: each full slot points to the next free one on its left ([[DS-06]]). Both methods give the same total. This one also gives the plan at once, but it needs an array of slots, with deadlines cut down to `n`.

### Jobs of different lengths: as many as possible on time

Now each job has a length `t` and a deadline `d`, and all jobs count the same. The **Moore–Hodgson rule** is:

1. Sort by deadline. Add each job to the plan and its length to the clock.
2. If the clock passes the deadline of the current job, remove the **longest** job from the plan.

Take (length, deadline): (4, 5), (3, 6), (2, 7), (2, 8).

| job | clock | too late? | removed | plan |
|:---:|:---:|:---:|:---:|:---|
| (4, 5) | 4 | no | | 4 |
| (3, 6) | 7 | yes, 7 > 6 | 4 | 3 |
| (2, 7) | 5 | no | | 3, 2 |
| (2, 8) | 7 | no | | 3, 2, 2 |

Three jobs are on time. Removing the longest frees the most time for the future, and the number of jobs is the same whichever one goes.

> [!pause] Quick check
> Why is the longest removed here, but the cheapest above?
>
> <details class="answer">
> <summary>Answer</summary>
>
> In both cases, remove what helps the most and costs the least. With unit jobs, each removal frees the same time, so only the value matters. With equal values, only the freed time matters.
>
> </details>

With **both** different lengths and different values, no such rule works. That problem contains the knapsack problem. Sort by deadline and use a DP over the time.

### Other deadline problems at a glance

| What is asked | Method |
|---|---|
| all jobs, smallest largest lateness | earliest deadline first, [[GRD-03.01]] |
| unit jobs, largest profit | this lesson |
| different lengths, most jobs on time | Moore–Hodgson |
| jobs also have a release time, unit length | go through the days; heap of open jobs by deadline |
| different lengths and values | DP |

### Where the picture breaks

> [!picture] Where the tailor differs
> The rule depends on unit time and on knowing all orders in advance.
>
> | The picture suggests | What is true |
> |---|---|
> | the tailor works while accepting | accepting is only planning; the days are filled at the end |
> | cancelling an order costs reputation | with a penalty for cancelled orders, use price plus penalty as the value |
> | orders come in over the week | then the future is unknown, and no rule is always best |
> | a big order takes a week | different lengths need another method |

### Mistakes and misconceptions

> [!watch] Taking the most valuable first and doing it at once
> For (2, 9) and (1, 8): doing the 9 on day 1 loses the 8. The best is 17: the 8 on day 1, the 9 on day 2. If you go by value, use the **latest** free slot.

> [!watch] Refusing the new job instead of the cheapest
> For (1, 5) and then (1, 9), refusing the newcomer gives 5 instead of 9. Push first, then remove the smallest.

> [!watch] Sorting by profit and using the heap method
> The proof needs growing deadlines: "at most `d` jobs in the heap" is only the right test if all jobs in it have deadlines up to `d`. With the order (3, 9), (1, 5), (1, 4), the heap after the second job has 2 elements and `d = 1`, and the program throws away the 5, though both jobs fit.

> [!watch] Comparing with the day number instead of the deadline
> The size of the heap must be compared with the deadline of the job just added. A counter of the loop has no meaning here.

> [!watch] Forgetting jobs with deadline 0
> Such a job can never be done. The code handles it: the heap gets 1 element, `1 > 0`, and the job may leave again. But it may also throw out a **cheaper** job. With sorted deadlines, all jobs in the heap then have deadline 0, so nothing is lost.

> [!watch] Using the unit-job rule for longer jobs
> For (length 3, deadline 3, value 10) and (length 1, deadline 3, value 9), counting jobs says both fit. They need 4 days.

> [!watch] Adding all profits in `int`
> 10^5 jobs with a profit of 10^5 each give `10^10`. The total needs 64 bits, even if the heap can hold `int`.

### Check yourself

**1. Compute by hand.** (2, 10), (2, 20), (2, 30), (3, 5). What is the best profit?

<details class="answer">
<summary>Answer</summary>

55. For day 2 keep 20 and 30. The job (3, 5) fits on day 3.

</details>

**2. Predict.** All deadlines are at least `n`. What does the program return?

<details class="answer">
<summary>Answer</summary>

The sum of all profits. The heap never becomes too large.

</details>

**3. True or false.** The accepted jobs may be done in the order in which they left the heap.

<details class="answer">
<summary>Answer</summary>

False. The heap order is by profit. The plan must be sorted by deadline.

</details>

**4. Find the bug.** A learner removes elements with `while (kept.size() > deadline)` and sorts by deadline in **falling** order.

<details class="answer">
<summary>Answer</summary>

With falling deadlines the test for a small deadline throws out jobs that could be done later. For (2, 9), (1, 5): after the second job, 2 elements and `d = 1`, so the 5 goes. But both fit. Sort in rising order.

</details>

**5. What changes if.** two tailors work at the same time?

<details class="answer">
<summary>Answer</summary>

Then `2·d` jobs fit up to day `d`. Compare the size of the heap with `2·d`. The proof stays the same.

</details>

**6. Compute by hand.** Moore–Hodgson for (length, deadline): (2, 2), (2, 3), (2, 4).

<details class="answer">
<summary>Answer</summary>

Two jobs. After the second, the clock is 4 > 3, so one of the 2s goes. After the third, the clock is 4, on time.

</details>

**7. Explain it back.** Why is a single removal enough after each job?

<details class="answer">
<summary>Answer</summary>

The set fitted before. One more job makes it too large by at most one.

</details>

### Change one thing

Instead of a profit, each job that is **not** done costs a fine. Predict the change.

None in the program. The total fine is the sum of all fines minus the fines of the jobs that are done. So make the "profit" of the done jobs as large as possible and subtract at the end.

### Quick recap

- Look at jobs by deadline; let the heap decide by value.
- A set of unit jobs fits if at most `t` jobs have deadlines up to `t`, for each `t`.
- Too many? Remove the cheapest of all accepted jobs.
- Different lengths, equal values: remove the longest.
- Different lengths and values: DP.
