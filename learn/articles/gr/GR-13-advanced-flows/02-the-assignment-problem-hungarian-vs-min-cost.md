---
id: GR-13.02
title: "The assignment problem: Hungarian method or min-cost flow"
level: L7
hard: false
prereqs: [GR-13.01]
cues: ["assignment problem", "Hungarian algorithm", "minimum cost perfect matching", "potentials", "n cubed"]
---

> [!story] The job board
> Three workers name a price for each of three jobs. Each worker gets one job and each job one worker. The manager wants the smallest total.
>
> With three workers there are 6 ways. With 20 workers there are about `2.4·10^18`, so trying all of them is out. Picking the cheapest price first is tempting and, as we will see, wrong.

The manager finds a better way: change the prices, without changing which plan is the best, until the best plan consists of zeros only.

### The picture: discounts that expose the best plan

> [!picture] Reduce prices until free pairs appear
> Lowering all prices of one worker by 2 makes every plan cheaper by exactly 2, because each plan uses that worker once. So the ranking of plans does not change.
>
> | On the board | In the program |
> |---|---|
> | the price of worker `i` for job `j` | `c[i][j]` |
> | the discount for worker `i` | the potential `u[i]` |
> | the discount for job `j` | the potential `v[j]` |
> | what remains to pay | the slack `c[i][j] − u[i] − v[j]`, never negative |
> | a free pair | a **tight** edge, with slack 0 |
> | a plan made of free pairs | an optimal assignment |

![No pair is ever cheaper than its discounts; tight pairs have slack 0](img/assign.svg)

### The idea in plain words

Subtract something from each row and each column so that no remaining price is negative. If you can then choose one zero in each row and each column, that choice is the best plan. No plan can have a remaining price below 0, and yours has exactly 0. The **Hungarian method** finds the discounts and the zeros together.

### A tiny example by hand

| | job 0 | job 1 | job 2 |
|---|:---:|:---:|:---:|
| worker 0 | 4 | 1 | 3 |
| worker 1 | 2 | 0 | 5 |
| worker 2 | 3 | 2 | 2 |

> [!pause] Predict first
> Take the smallest price in the whole table, cross out its row and column, and repeat. What total do you get?
>
> <details class="answer">
> <summary>Answer</summary>
>
> First 0 (worker 1, job 1). From the rest, 2 (worker 2, job 2). Then worker 0 must take job 0 for 4. The total is 6. The best plan costs 5, so this greedy rule fails.
>
> </details>

Now with discounts. Subtract the row minima 1, 0 and 2:

| | job 0 | job 1 | job 2 |
|---|:---:|:---:|:---:|
| worker 0 | 3 | 0 | 2 |
| worker 1 | 2 | 0 | 5 |
| worker 2 | 1 | 0 | 0 |

The column minima are 1, 0 and 0. Subtract 1 from job 0:

| | job 0 | job 1 | job 2 |
|---|:---:|:---:|:---:|
| worker 0 | 2 | 0 | 2 |
| worker 1 | 1 | 0 | 5 |
| worker 2 | 0 | 0 | 0 |

Workers 0 and 1 both have only one zero, at job 1. So no full plan of zeros exists yet. The smallest remaining price in their rows, outside job 1, is 1. Lower both rows by 1 and raise job 1 by 1:

| | job 0 | job 1 | job 2 |
|---|:---:|:---:|:---:|
| worker 0 | 1 | **0** | 1 |
| worker 1 | **0** | 0 | 4 |
| worker 2 | 0 | 1 | **0** |

Now the bold zeros form a full plan: `1 + 2 + 2 = 5`. The discounts add up to the same number: rows `2 + 1 + 2`, columns `1 − 1 + 0`, in total 5. ✓

The trace shows both plans for a smaller table, where the cheaper one is not on the main diagonal:

{{trace: GR-13/assign.trace.md}}

### The precise version

The potentials must be **feasible**: `u[i] + v[j] ≤ c[i][j]` for all pairs. An edge is tight when equality holds.

The method adds one row at a time. For a new row `i`:

1. Start a search tree at row `i`. Column 0 is a dummy column that holds row `i` for the moment.
2. For each column `j` outside the tree, keep `low[j]`: the smallest slack between `j` and a row in the tree. `way[j]` remembers from which column that row came.
3. Let `delta` be the smallest `low[j]`, at column `j1`. Raise `u` by `delta` for all rows in the tree and lower `v` by `delta` for all columns in the tree. Column `j1` becomes tight.
4. If `j1` is free, stop the search. Otherwise its row joins the tree, and step 2 repeats.
5. Walk back along `way` and shift every match by one. Row `i` is now matched, and no other row lost its match.

{{code: GR-13/assign.teach.cpp region=solve}}

Some help with the names: `row[j]` is the row matched to column `j`, or 0 if it is free. `used[j]` marks the columns in the tree. The line `low[j] -= delta` keeps the stored slacks right after the change of `u`. The result is `−v[0]`, because `v[0]` was lowered by every `delta`, and these add up to the total cost.

### Why it works

**In one breath.** The discounts are a lower limit for every plan, and the final plan reaches it.

**The lower limit.** Take any full plan. Its cost is the sum of `c[i][j]` over its pairs. Each pair costs at least `u[i] + v[j]`, and each row and each column appears once. So the cost is at least `Σu + Σv`.

**The final plan.** All its edges are tight, so its cost is exactly `Σu + Σv`. No plan can be cheaper.

**The change in step 3 is safe.** Look at the four kinds of pair:

- row in the tree, column in the tree: `+delta − delta`, unchanged;
- row in the tree, column outside: the slack drops by `delta`, but `delta` is the smallest such slack, so it stays non-negative;
- row outside, column in the tree: the slack grows;
- both outside: unchanged.

So tight edges inside the tree stay tight, existing matches survive, and at least one new edge becomes tight. The tree grows by one column each time, and after at most `n` steps it reaches a free one.

**Check on the tiny example.** The last step used `delta = 1`, the smallest slack from rows 0 and 1 to columns outside. ✓

CLRS proves the same theorem for maximum weight, where the labels must be **at least** the weight [[book:CLRS:936|(section 25.3)]].

### What it costs

For each of `n` rows the tree grows at most `n` times, and each growth looks at `n` columns: `O(n³)` in total, with `O(n)` extra memory.

| `n` | Hungarian | min-cost flow, SPFA | min-cost flow, Dijkstra |
|---:|---:|---:|---:|
| 100 | 0.0007 s | 0.010 s | 0.009 s |
| 300 | 0.004 s | 0.23 s | 0.21 s |
| 1,000 | 0.075 s | not run | not run |

These are measured times on random tables. For a full table the Hungarian method is about 50 times faster at `n = 300`.

### Which one should you use?

| Situation | Choice |
|---|---|
| a full table, one job each | Hungarian |
| most pairs are forbidden | min-cost flow on the allowed pairs |
| a worker may take up to 3 jobs | min-cost flow, capacity 3 at the worker |
| only `k` of the workers must be hired | min-cost flow with `k` units |
| more jobs than workers | Hungarian with rows ≤ columns, or dummy workers with price 0 |

### Example problem E1: hire everyone

> **Problem.** Given an `n × n` table of prices, print the smallest total for giving each worker one job.
>
> Limits in the local tests: `n ≤ 6`, prices may be negative.
>
> Example: the table above gives `5`.

**From first reading to a plan.** Each row once, each column once, smallest sum. For `n ≤ 10` you could try all orders, and for `n ≤ 20` a DP over subsets works. The Hungarian method covers all sizes and does not mind negative prices, since the potentials may be negative too.

**Testing.** The brute force tries all permutations. Edge cases are `n = 1` and tables where all prices are equal.

{{code: GR-13/assign.contest.cpp region=snippet}}

> [!pause] Quick check
> You want the **largest** total instead. What is the smallest change?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Change the sign of every price, run the same code, and change the sign of the result.
>
> </details>

### Where the picture breaks

> [!picture] Where the discounts mislead
> The discounts are a tool for a proof, not money.
>
> | The picture suggests | What is true |
> |---|---|
> | discounts are positive | they can be negative; job 1 was raised by 1 in the example |
> | the manager lowers prices for good | the original prices decide the answer |
> | a zero is a good choice at once | a zero may have to be given up later for another one |
> | one zero in each row is enough | the zeros must also lie in different columns |

### Mistakes and misconceptions

> [!watch] Choosing the cheapest pair first
> The example gives 6 instead of 5. The cheap price 0 forces worker 0 into the job that costs 4. Local cheapness ignores what the choice blocks.

> [!watch] Taking each worker's cheapest job
> Workers 0 and 1 both want job 1. The sum of the row minima, `1 + 0 + 2 = 3`, is only a lower limit. No plan reaches it here.

> [!watch] Mixing 0-based prices with 1-based potentials
> The code uses index 0 as a dummy column, so prices are read as `c[i0 − 1][j − 1]`. Without the shift, the program reads outside the table for the last row.

> [!watch] Not updating `low` after changing the potentials
> The stored slacks are then too large by `delta`. The next `delta` is wrong, some real slack becomes negative, and the final plan is not optimal.

> [!watch] Using a large number for a forbidden pair that is too small
> If "forbidden" is 1,000 and real totals can reach 5,000, a plan may take the forbidden pair on purpose. Choose a value larger than any legal total, and check at the end that no forbidden pair was used.

> [!watch] Running it with more rows than columns
> Then some row can never find a free column, and the inner loop finds no `j1`. Swap rows and columns, or add dummy columns.

> [!watch] Starting a fresh search from all rows after each match
> This is right, but it costs `O(n⁴)`. Keeping `low[j]` from step to step is what saves a factor of `n`. At `n = 1,000` that is up to a thousand times more work.

### Check yourself

**1. Compute by hand.** The table `4 1 / 2 3`: what are the two plans, and which is cheaper?

<details class="answer">
<summary>Answer</summary>

`4 + 3 = 7` and `1 + 2 = 3`. The second one is cheaper.

</details>

**2. Predict.** All prices in one row go up by 10. What happens to the best plan and to the total?

<details class="answer">
<summary>Answer</summary>

The plan stays, and the total rises by 10. Every plan uses this row exactly once.

</details>

**3. True or false.** If the potentials are feasible and their sum equals the cost of a plan, the plan is optimal.

<details class="answer">
<summary>Answer</summary>

True. The sum is a lower limit for all plans. This is a certificate you can check in `O(n²)` without trusting the program.

</details>

**4. Find the bug.** A learner raises `u` for the tree's rows, but forgets to lower `v` for the tree's columns.

<details class="answer">
<summary>Answer</summary>

For matched pairs inside the tree, `u + v` becomes larger than the price. The slack is negative, so the matching is no longer made of tight edges and the lower limit is wrong.

</details>

**5. What changes if.** there are 3 workers and 5 jobs?

<details class="answer">
<summary>Answer</summary>

Two jobs stay open. With rows as workers the method works directly, since each row still finds a column. In the code, the loops over `j` must then run to the number of columns instead of `n`. The potentials of the columns that stay free remain 0.

</details>

**6. Explain it back.** Why does lowering a whole row not change which plan wins?

<details class="answer">
<summary>Answer</summary>

Every plan contains exactly one entry of that row. All totals fall by the same amount, so their order stays.

</details>

**7. Estimate the cost.** `n = 500` and 20 test cases. Is one second enough?

<details class="answer">
<summary>Answer</summary>

`20 · 500³ = 2.5·10^9` is the upper limit, which looks bad. The measured time for `n = 1,000` was 0.075 s, so `n = 500` takes about 0.01 s and 20 cases about 0.2 s. The bound is rarely reached, but test with difficult tables too.

</details>

### Change one thing

The jobs have to be done by the workers as before, but now you want to make the **most expensive single pair** as cheap as possible. Predict whether this method applies.

It does not: the total is replaced by a maximum, and discounts no longer cancel. Search for the answer instead. For a limit `X`, keep only the pairs with price at most `X` and test with a plain matching whether everyone can be placed. Binary search over the sorted prices finds the smallest such `X`; see [[SRC-05]].

### Quick recap

- Subtracting from a row or column never changes the best plan.
- Feasible potentials give a lower limit; a plan of tight pairs reaches it.
- The Hungarian method adds one row at a time in `O(n²)`, `O(n³)` in total.
- Use min-cost flow for sparse tables or workers with several jobs.
- For the maximum, change the signs.
- The final potentials are a certificate: anyone can check them against the table without repeating the search.
