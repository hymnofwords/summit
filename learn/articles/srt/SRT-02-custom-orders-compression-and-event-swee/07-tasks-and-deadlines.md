---
id: SRT-02.07
title: "Tasks and deadlines"
level: L3
hard: false
prereqs: [SRT-02.06]
cues: ["tasks and deadlines", "order the tasks", "sum of finishing times", "shortest job first", "exchange argument", "swap adjacent tasks", "deadline minus finishing time", "weighted completion time", "Smith's rule", "sort by t over w", "one machine scheduling", "waiting time total", "deadlines do not matter", "greedy by swapping"]
---

> [!story] One lift, three cars
> A small garage has a single lift. Three cars are waiting, and the repairs take 5 hours, 2 hours and 1 hour. Every customer waits until **their own** car is finished. The owner wants the customers to wait as little as possible in total. She sets the long job first: the cars are done at hours 5, 7 and 8, and the customers wait `5 + 7 + 8 = 20` hours in all. Then she tries the short job first: the cars are done at hours 1, 3 and 8, a total of `1 + 3 + 8 = 12`. The last car finishes at hour 8 in both cases, because the total work is the same. What changed is how many customers had to wait for the long job.
>
> A rule follows: **if you must do jobs one after another and every job counts equally, do the short ones first.** This section proves it, and then extends it to jobs that matter different amounts.

The setting is called *one-machine scheduling*. The books present it as "tasks and deadlines": each task has a duration and a deadline, and doing it earns `deadline − finishing time` points ([[book:GCP:67|(GCP §4.2.3)]]). The surprise is that the deadlines do not affect the best order at all. The proof method, an **exchange argument**, is more important than the rule: it works for many greedy problems.

### The picture: one lift, short jobs first

> [!picture] A lift with a queue of cars
> The lift does one car at a time. The order of the cars decides when each is done. Look at two neighbours: a long job right before a short one. If you swap them, the long job is done later by the length of the short one, and the short job is done earlier by the length of the long one. The long job's customer loses a little, the short job's customer gains more. So the swap always helps. Keep swapping until no long job stands before a short one: that is the short-first order.
>
> | In the garage | In C++ |
> |---|---|
> | a car with a repair time | a task `(duration, deadline)` |
> | the order on the lift | the order of the sorted array |
> | the hour a car is ready | the finishing time: a running sum of durations |
> | the customer's waiting time | the finishing time (all customers arrived at hour 0) |
> | "swap two neighbours and see who gains" | the exchange argument |
> | the owner's total waiting | the sum of finishing times |
> | an important customer, who counts for more | a weight `w`; cost is `w` times the finishing time |

![Three cars of 5, 2 and 1 hours on one lift. Doing the long job first gives finishing times 5, 7 and 8 with a sum of 20. Doing the short job first gives 1, 3 and 8 with a sum of 12.](img/lift.svg)

### The idea in plain words

**The problem.** There are `n` tasks. Task `i` takes `t_i` time units and has a deadline `d_i`. You do them one after another with no breaks, in an order you choose. A task that finishes at time `x` earns `d_i − x` points (possibly negative). Choose the order that gives the largest total.

**The key observation.** The total is `Σ d_i − Σ x_i`. The first sum does not depend on the order. So the best order is the one that makes the **sum of the finishing times** as small as possible. The deadlines drop out of the problem.

**The rule.** Do the tasks in order of increasing duration. This is **shortest job first**.

**Why.** Suppose two neighbouring tasks stand in the order *long, short*. Let them start at time `T`, with durations `a` (long) and `b` (short), `a > b`. Their finishing times are `T + a` and `T + a + b`, a sum of `2T + 2a + b`. Swapped, they are `T + b` and `T + a + b`, a sum of `2T + a + 2b`. The swap lowers the sum by `a − b`, which is positive. Everything else is unchanged: the tasks before the pair finish at the same times, and the tasks after the pair start after `T + a + b` either way. So an order with a long task directly before a short one is never best. Only the sorted order has no such pair.

**Weights.** Now give each task a weight `w_i` that says how much its waiting costs, and minimise `Σ w_i x_i`. Take two neighbours `x` then `y`, starting at `T`. Their cost is `w_x (T + t_x) + w_y (T + t_x + t_y)`. Swapped it is `w_y (T + t_y) + w_x (T + t_y + t_x)`. The difference (first minus swapped) is `t_x w_y − t_y w_x`. So `x` should go before `y` exactly when `t_x w_y < t_y w_x`, that is when `t_x / w_x < t_y / w_y`. This is **Smith's rule**: sort by the ratio of duration to weight, smallest first, compared by cross-multiplication ([[SRT-02.03]]). The unweighted rule is the case `w = 1`.

### A tiny example by hand

Four tasks `(duration, deadline)`: `A (3, 9)`, `B (1, 4)`, `C (2, 12)`, `D (4, 6)`. Sort by duration: `B, C, A, D`.

{{trace: SRT-02/tasks.trace.md}}

The finishing times are 1, 3, 6 and 10. The points are `4 − 1 = 3`, `12 − 3 = 9`, `9 − 6 = 3`, and `6 − 10 = −4`. The total is 11. The last task earns a negative score, and that is allowed: it finished after its deadline. The trace also tries all 24 orders: the best total is 11, the worst is 1. Shortest first found the best.

Notice that task `D` has the tightest deadline (6) and is placed last. Deadlines were not used for the order. The sum `Σ d = 31` is fixed, and the sum of finishing times is `1 + 3 + 6 + 10 = 20`, so the total is `31 − 20 = 11`.

### The precise version

**Tasks and deadlines.**

{{code: SRT-02/snippets.cpp region=tasks-by-duration}}

The function sorts the pairs by duration (the deadline is the second sort key and only breaks ties), then keeps a running time and adds `deadline − time` after each task. For the tasks `(4,2) (3,10) (2,8) (4,15)` it returns 6, the book's value.

**The swap, in one line.**

{{code: SRT-02/snippets.cpp region=tasks-swap-gain}}

If a longer task `a` stands before a shorter task `b`, swapping changes the total score by `a − b`, which is positive.

**Weights (Smith's rule).**

{{code: SRT-02/snippets.cpp region=tasks-smith}}

The comparator is `t_x * w_y < t_y * w_x`: cross-multiplication, no division. The loop adds the duration to the clock and adds `w · clock` to the cost. For the jobs `(3, 1)` and `(1, 3)` the cheaper order puts `(1, 3)` first: `3·1 + 1·4 = 7`, against `1·3 + 3·4 = 15` the other way.

### Why it works

**Any unsorted order has a bad adjacent pair.** If the order is not sorted by the key (duration, or the ratio), there are two neighbours that are out of order. (If every neighbouring pair is in order, then by transitivity the whole list is sorted.) Swap them. By the computation above, the cost does not increase, and it strictly decreases when the two keys are different.

**Repeating the swaps ends at a sorted order.** Each swap removes one inversion (a pair out of order), and there are at most `n(n − 1)/2` inversions. So after finitely many swaps, we reach a sorted order, and its cost is not larger than the cost we started with. Starting from a best order, we reach a sorted order that is also best. Every sorted order has the same cost, since swapping two neighbours with equal keys changes nothing.

**Why the deadlines drop out.** The score is `Σ d_i − Σ x_i`. Only the second sum depends on the order. Minimising `Σ x_i` is the unweighted problem.

**Why the cross-product is the right test.** The ratio `t / w` is a positive number, and the comparison `t_x / w_x < t_y / w_y` is equivalent to `t_x w_y < t_y w_x` for positive weights. This relation is a strict weak order, the same as comparing the real ratios, so `sort` can use it ([[SRT-02.01]]).

**Check on the tiny example.** The best of all 24 orders is 11, and shortest first achieves 11. The swap argument also tells us why the worst order, 1, is the longest-first order `D, A, C, B`: finishing times 4, 7, 9, 10, points `2 + 2 + 3 − 6 = 1`.

### What it costs

| Step | Cost |
|---|---|
| sort by duration or by ratio | `O(n log n)` |
| one pass for the total | `O(n)` |
| memory | `O(1)` beyond the array |
| size of the answer | at most `n · max(w) · n · max(t)` |

For `n = 2·10^5` and `t, w ≤ 1000`, a finishing time is at most `2·10^8`, a weighted term at most `2·10^11`, and the total at most about `4·10^16`: it fits in `long long`. With larger limits the total can exceed `9.2·10^18` and needs `__int128` ([[LNG-19.08]]). The cross products are at most `10^6` here.

### Example problem E1: the weighted queue

> **Problem.** There are `n` jobs on one machine. Job `i` takes `t_i` minutes and has weight `w_i`. The jobs run one after another in an order you choose, starting at time 0. The cost of an order is the sum over all jobs of `w_i` times the time at which job `i` finishes. Print the smallest possible cost.
>
> Limits: n up to 2·10^5, `t_i` and `w_i` between 1 and 1000.

**Plan.**
1. Sort the jobs so that `x` comes before `y` when `t_x · w_y < t_y · w_x`.
2. Walk through the sorted jobs with a clock. The clock is the finishing time of the job done last. Add `w · clock` to the answer.

{{code: SRT-02/smith.teach.cpp region=solve}}

The comment in the code states the exchange argument in two lines. `goesFirst` takes two jobs and compares the cross products. `bestCost` sorts a copy and accumulates.

The program was checked against a brute-force program that tries every order of the jobs (`next_permutation`, `n ≤ 7`). The random inputs have 1 to 7 jobs with times and weights in three ranges: 1 to 3 (many equal ratios), 1 to 10, and 1 to 1000. 1,000 random inputs and 6 hand-made inputs agreed. The hand-made ones cover a single job, two jobs where the order matters (3 minutes with weight 1 against 1 minute with weight 3), three jobs with the same ratio, three equal jobs, the extreme values 1 and 1000 in different positions, and two jobs with opposite extreme values.

**Cost.** `O(n log n)` time, `O(n)` memory for the copy.

**Contest version.** A pair `(time, weight)` and the same cross-multiplication comparator in a lambda.

{{code: SRT-02/smith.contest.cpp region=snippet}}

The lambda uses `auto` parameters ([[LNG-19.04]]) and reads `first` as the time and `second` as the weight. It passed the same tests. The comparator needs `long long` operands: the products are up to `10^6` here, and `ll` keeps larger limits safe.

### Where the picture breaks

- **Only the order matters.** The argument assumes that each job runs without a break, that all jobs are ready at time 0, and that the machine never waits. If jobs arrive over time (release times), or can be paused, the rule changes.
- **Different goals, different keys.** The same machine with a different aim needs a different order. To minimise the **largest lateness** (`finish − deadline`), sort by **deadline**. To maximise the **number of jobs finished on time**, use a heap and drop the longest job when the deadline is missed. Deadlines come back in those problems, and not in the sum problem.
- **Constraints between jobs.** If a job must come after another (precedence), the exchange argument works only on pairs that are free to swap.
- **Customers do not all arrive at hour 0.** The picture has every car waiting from the start. If cars arrive at different hours, the lift may have to wait for the next car, and shortest first is no longer always best.

### Mistakes and misconceptions

> [!watch] Sorting by deadline although only the sum counts
> Tasks of length 5 (deadline 6) and 1 (deadline 9). By deadline the ends are 5 and 6, sum 11. The short one first: 1 and 6, sum 7. In `Σ(d − x)` the deadlines are a fixed amount, so only the lengths decide.

> [!watch] Forgetting that the score can be negative
> A task that finishes after its deadline earns a negative score. Do not clamp the score at zero unless the statement says so. Use `long long`.

> [!watch] Dividing t by w
> `double` ratios can tie or misorder close fractions. Use the cross product, as in [[SRT-02.03]].

> [!watch] Overflowing the total
> With large `n`, `t` and `w` the total grows fast. Estimate it first: `n · max(w) · n · max(t)`.

> [!watch] Wrong direction in the weighted rule
> The job with the **smallest** `t / w` goes first. A job that is short or important goes early. Reversing the comparison gives the worst cost.

> [!watch] Using the exchange argument on non-neighbours
> The swap computation is for **adjacent** jobs. Swapping two jobs that are far apart also moves the jobs between them, and the gain is no longer a simple difference.

> [!watch] Assuming the rule when jobs have release times
> With release times a machine may have to wait, and "shortest first" can be wrong. Check the statement for the start times.

### Check yourself

**1. Predict.**
Durations 4, 1, 3. All customers arrive at time 0. What is the smallest sum of finishing times, and in which order?

<details class="answer">
<summary>Show answer</summary>

Order 1, 3, 4: finishing times 1, 4, 8, sum 13. Any other order is worse (for example 4, 3, 1 gives 4 + 7 + 8 = 19).

</details>

**2. Find the bug.**
A program must maximise `Σ (d − x)` and sorts the tasks by deadline. What is wrong?

<details class="answer">
<summary>Show answer</summary>

The deadlines do not affect the best order, because `Σ d` is a constant. The tasks must be sorted by duration. Sorting by deadline is the right rule for a different goal, the smallest maximum lateness.

</details>

**3. Weights.**
Jobs `(t, w)`: `(2, 3)` and `(5, 10)`. Which goes first, and what is the cost?

<details class="answer">
<summary>Show answer</summary>

Compare `2 · 10 = 20` with `5 · 3 = 15`. Since `20 > 15`, `(5, 10)` goes first (its ratio `0.5` is smaller than `0.67`). The cost is `10 · 5 + 3 · 7 = 71`. The other order costs `3 · 2 + 10 · 7 = 76`.

</details>

**4. Gain of a swap.**
A task of 9 minutes stands directly before a task of 4 minutes. What does swapping them change, if all customers count equally?

<details class="answer">
<summary>Show answer</summary>

The total of finishing times drops by `9 − 4 = 5`: the long task finishes 4 later, the short one finishes 9 earlier.

</details>

**5. Ties.**
Two jobs have the same ratio `t / w`. Does their order matter?

<details class="answer">
<summary>Show answer</summary>

Swapping adjacent jobs with equal ratios leaves the weighted total unchanged. Their cross-products are equal, so `t_x w_y − t_y w_x = 0`. The pair takes the same combined time either way, so later jobs finish at the same times too. Within a sorted block of ties you can choose any order.

</details>

**6. Overflow.**
`n = 10^6`, `t, w ≤ 10^6`. Can the weighted cost fit in `long long`?

<details class="answer">
<summary>Show answer</summary>

No. A finishing time can reach `10^12`, a weighted term `10^18`, and the sum over `10^6` jobs `10^24`. Use `__int128` for the total, or reduce the limits.

</details>

### Variants and extensions

- **Smallest maximum lateness.** Sort by deadline (earliest deadline first). The same swap argument shows it.
- **Most jobs on time.** Go through the jobs by deadline, keep the chosen ones in a max-heap by duration, and when the total time passes the deadline, drop the longest chosen job.
- **Two machines.** The exchange argument no longer gives a simple rule. The problem becomes a partition problem.
- **Release times.** With a machine that can wait, the order of "who is ready" matters. Some versions allow pausing a job (the shortest remaining time rule).
- **Sort by a ratio in other places.** The same cross-product comparison orders items by value per weight in the fractional knapsack ([[SRT-02.03]]).

### What to practise next

- **Drill 1:** write the tasks-and-deadlines function and compare it with a brute force over all permutations for `n ≤ 8`, including negative scores.
- **Drill 2:** solve the weighted queue with sort by `t / w` as a `double`, and find an input where it fails against the cross-product version.
- **Drill 3:** solve "smallest maximum lateness" by sorting by deadline, and check it against a brute force.

### Quick recap

- One machine, jobs one after another, every job counting equally: shortest first minimises the sum of finishing times.
- For the score `Σ (d − x)` the deadlines do not matter: `Σ d` is a constant.
- With weights, sort by `t / w`, smallest first, compared as `t_x · w_y < t_y · w_x`.
- Proof by exchange: an adjacent pair in the wrong order can be swapped without increasing the cost. Repeating this reaches the sorted order.
- Use `long long` for the totals and cross products. Estimate the size first.
- A different goal (largest lateness, number of late jobs) needs a different rule.
