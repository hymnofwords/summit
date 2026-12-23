---
id: GRD-02.02
title: "Exchange arguments, and scheduling by deadline or length"
level: L3
hard: false
prereqs: [GRD-02.01]
cues: ["exchange argument", "swap two neighbours", "inversion", "earliest due date first", "minimise the largest lateness", "scheduling by deadline", "scheduling by length", "shortest job first", "least slack first fails", "no idle time", "transform an optimal solution into the greedy one", "adjacent swap proof", "lateness", "which key for which goal"]
---

> [!story] The teacher and the photo bench
> A teacher must seat the class on a long bench for a photo. The rule is "the tallest child sits on the right". The children sit in some random order. She walks along the bench, and whenever two neighbours are in the wrong order, she swaps them. Each swap fixes one wrong pair and cannot break any other pair, because the rest of the bench does not move. After enough swaps, the bench is in order.
>
> Now suppose somebody tells her that the children have to be arranged to give the best possible photo, in some sense she does not know. If every swap that puts two children into the rule's order keeps the photo at least as good, then the sorted bench is at least as good as the one she started with. That is an **exchange argument**: change any solution step by step into the greedy one, and show that no step makes it worse.

An exchange argument is the second of the two standard ways to justify a greedy rule ([[book:KT:142|(KT chapter 4 intro)]], [[book:CPH:70|(CPH ch. 6)]], [[book:ERK:179|(Erickson, greedy chapter)]]). [[GRD-01.06]] showed the swap in one sentence. This section writes it as a full proof, applies it to the goal "make the worst lateness small", and shows how the choice of goal decides the sorting key.

### The picture: neighbours on a bench

> [!picture] Fixing one wrong pair at a time
> A schedule is a row of jobs, like children on a bench. Each job has a due date. Two neighbours stand in the wrong order when the one due later stands first. Swap them. Only these two jobs change their finishing times: the job that moves later finishes where its partner used to finish, and the job that moves earlier finishes sooner. Every job before the pair and after the pair finishes at exactly the same time as before.
>
> | On the bench | In the schedule |
> |---|---|
> | a child | a job with a duration and a due date |
> | the order on the bench | the order in which the jobs run |
> | two neighbours in the wrong order | an **inversion**: a job due later runs directly before one due earlier |
> | swapping them | an exchange of two adjacent jobs |
> | nobody else moves | the other jobs keep their finishing times |
> | a sorted bench | a schedule with no inversions: jobs in order of due date |
> | how good the photo is | the goal, here the largest lateness |

![Four jobs in a row with their due dates 9, 9, 6, 8. The two highlighted neighbours with due dates 9 and 6 swap places. Only those two jobs change finishing times.](img/bench.svg)

### The idea in plain words

An exchange argument has four steps.

1. **Take any optimal solution** `O`. You do not know what it looks like, and you do not need to.
2. **If it is not the greedy solution, find a place where it differs.** For orders, this is a pair of neighbours that the greedy rule would put the other way round.
3. **Exchange.** Change `O` at that place so that it agrees more with greedy, and show that the new solution is **at least as good**.
4. **Repeat.** Each exchange removes one difference, and there are only finitely many. At the end, `O` has become the greedy solution without ever getting worse. So the greedy solution is at least as good as `O`, which was optimal.

The only real work is step 3: a short calculation on the two jobs that move. For the exchange to be that short, the swap must change **only** the two jobs involved. In a schedule with no gaps this holds for adjacent jobs, because together they occupy the same stretch of time before and after the swap.

**Which delay are we minimising?** Each of the `n` jobs is available at time 0, takes `t_i` units and is due at `d_i`. Run one job at a time without gaps. In this lesson “lateness” means `max(0, finish − due)`, also called **tardiness**. An early job contributes zero. To minimise the largest such delay, use **earliest due date first** (EDD). Durations determine finishing times but do not enter the sort key [[book:KT:151|(KT §4.2)]].

**The proof.**

- **No gaps.** Pushing any job earlier to remove an idle gap never makes a lateness larger, so an optimal schedule can be assumed to have no gaps.
- **A bubble-sort fact.** If a schedule has jobs in an order that is not sorted by due date, then there is a pair of **adjacent** jobs `i` then `j` with `d_i > d_j`. (If every adjacent pair were in order, the whole list would be in order.)
- **The exchange.** Let the pair start at time `s`. Before the swap, `i` finishes at `s + t_i` and `j` at `s + t_i + t_j`. After the swap, `j` finishes at `s + t_j` (earlier than before), and `i` finishes at `s + t_i + t_j`, which is the time `j` used to finish at. The lateness of `j` fell or stayed. The lateness of `i` after the swap is `(s + t_i + t_j) - d_i`, and because `d_i > d_j` this is less than `(s + t_i + t_j) - d_j`, which was the lateness of `j` before. So after the swap, no job in the pair is later than **the worse of the two was before**. The worst lateness of the whole schedule does not go up.
- **Repeat.** Each swap of an adjacent inversion lowers the number of inversions by exactly one. The number is at most `n(n - 1) / 2`, so we reach a schedule with no inversions after finitely many swaps, and the largest lateness never rose.
- **Ties.** Schedules with no inversions can still differ in the order of jobs with equal due dates. But among jobs with the same due date, the last one has the largest lateness in any order, and the last one finishes at the same time in every order. So all inversion-free schedules have the same worst lateness.

Together: every optimal schedule can be turned into the sorted one without getting worse, so the sorted schedule is optimal.

**Choosing the key from the goal.** The same family of problems has different best orders for different goals. Three goals and three keys:

| Goal | Best order | Proof idea |
|---|---|---|
| smallest sum of finishing times | shortest first | swapping a long job before a short one saves `a - b` ([[SRT-02.07]]) |
| smallest weighted sum of finishing times | smallest `t / w` first | the swap gain is `t_x w_y - t_y w_x` ([[SRT-02.07]]) |
| smallest largest lateness | earliest due date first | the swap above |

There is a tempting fourth key, **least slack first** (`due - duration`, smallest first). Take job P with `t = 1, d = 2` (slack 1) and job Q with `t = 10, d = 10` (slack 0). Least slack runs Q first: Q finishes at 10 (lateness 0), P at 11 (lateness 9). Earliest due date runs P first: P finishes at 1 (lateness 0), Q at 11 (lateness 1). The slack rule gives 9 and EDD gives 1.

How often do the keys fail? A test on 5000 random job sets of 3 to 6 jobs, with every order tried as the reference:

{{code: GRD-02/keys-compare.run.md}}

Shortest first is optimal for the sum of finishing times in all 5000 sets, and earliest due first is optimal for the largest lateness in all 5000. Each one is best for the other goal in only a few sets: shortest first reaches the best largest lateness in 921 sets, and earliest due first reaches the best sum in 483. Least slack first is best for the largest lateness in 3571 sets, so it is wrong in 29% of them. A wrong key often matches the right answer on a small example, which is why one sample test is not enough.

### A tiny example by hand

Four jobs `(duration, due)`: A `(3, 6)`, B `(2, 8)`, C `(1, 9)`, D `(4, 9)`. Sort by due date: A, B, C, D (C and D share the date 9, and any order of the two is fine).

{{trace: GRD-02/lateness.trace.md}}

The finishing times are 3, 5, 6 and 10. Only D is late, by 1. The last line of the trace tries all 24 orders: the best possible largest lateness is 1 (so EDD is optimal) and the worst order gives 4.

Now watch the exchange at work. Start from the bad order D, C, A, B and fix one wrong adjacent pair at a time.

{{trace: GRD-02/exchange.trace.md}}

Each row swaps one pair that was in the wrong order. The number of inversions goes 4, 3, 2, 1, 0, one step at a time, and the largest lateness goes 2, 2, 2, 1, 1: it never rises. At the end the order is A, B, D, C, which is sorted by due date (the tie between C and D is in the other order than before, and still gives 1).

### The precise version

**The schedule and its lateness.** Jobs as `(duration, due)`, run in the given order.

{{code: GRD-02/snippets.cpp region=edf-order}}

`worstLateness` keeps a clock and the maximum of `clock - due`. Because `worst` starts at 0, a job that is early counts as 0. `byDueDate` sorts by due date, which is the rule.

**Counting inversions.**

{{code: GRD-02/snippets.cpp region=inversions}}

A schedule has no inversions exactly when it is sorted by due date. The function is `O(n^2)`, which is fine for a check on small inputs and for the proof's counting argument.

**The exchange itself.**

{{code: GRD-02/snippets.cpp region=swap-neighbours}}

The function takes a schedule and the place of an adjacent inversion, swaps the two jobs, and returns whether the largest lateness stayed the same or fell. The check ran on 500 random schedules of up to six jobs, at every inversion in each of them. It never returned false.

### Why it works

**The swap changes only two jobs.** Jobs before the pair start and end where they did. The pair occupies the time from `s` to `s + t_i + t_j` in both orders. So the jobs after the pair also start at `s + t_i + t_j`. Only `i` and `j` have different finishing times, and the calculation above covers both.

**The key inequality.** It is `d_i > d_j`, the definition of an inversion, used once: the job `i` that moves to the end of the pair finishes at the old finishing time of `j`, but is due later, so it is late by less than `j` was.

**The number of inversions goes down by exactly one.** The swap changes the relative order of the two jobs and of no other pair. So the number decreases by one, and the process stops after at most `n(n - 1) / 2` swaps. This is the same counting that explains why bubble sort ends.

**Why the argument fails for a different goal.** Take the goal "smallest sum of finishing times". The swap of an inversion by due date can increase the sum, because the longer job may move earlier. So EDD is not the best order for that goal, and the exchange for that goal swaps by duration.

**Check on the tiny example.** In the second trace, step 3 swaps C and B and lowers the largest lateness from 2 to 1. That is allowed: a swap may improve the schedule, it only must not make it worse.

### What it costs

| Step | Cost |
|---|---|
| sort by due date | `O(n log n)` |
| one pass with a clock | `O(n)` |
| the proof | the number of exchanges is at most `n(n - 1) / 2`, but the program never makes them |
| size of the numbers | the clock reaches `Σ t_i`, up to about `n · max t`: use `long long` |

### Example problem E1: the workshop queue

> **Problem.** A workshop has `n` jobs. Job `i` takes `t_i` time units and must be finished by time `d_i`. The jobs run one after another from time 0. A job that finishes at time `x` is late by `max(0, x - d_i)`. Print the smallest possible value of the largest lateness.
>
> Limits: n up to 2·10^5, 1 ≤ t_i ≤ 10^9, 0 ≤ d_i ≤ 4·10^9.

**Plan.**
1. Sort the jobs by due date, earliest first.
2. Run them with a clock. After each job, update `worst = max(worst, clock - due)`.
3. Print `worst`. It starts at 0, so if every job is on time the answer is 0.

{{code: GRD-02/lateness.teach.cpp region=solve}}

The clock reaches `n · max t = 2·10^14`, so the clock and the due dates are `long long`.

The program was checked against a brute-force program that tries every order of the jobs (`next_permutation`) and keeps the smallest largest lateness. The random inputs have 1 to 7 jobs in three kinds: durations 1 to 3 with due dates 0 to 8 (many ties), durations 1 to 9 with due dates up to 30, and durations and due dates up to 10^9 and 4·10^9. 1,000 random inputs and 6 hand-made inputs agreed. The hand-made ones cover a single job due at time 0, a single job due long after it finishes, three equal jobs that are all due at the same early moment, three jobs due far in the future, three jobs of 10^9 with due dates 10^9, 2·10^9 and 3·10^9, and the four-job example above.

**Cost.** `O(n log n)` time, `O(n)` memory.

**Contest version.** Store the pairs as `(due, duration)`, so that the default sort is by due date.

{{code: GRD-02/lateness.contest.cpp region=snippet}}

The expression `(clock += t) - d` updates the clock and reads it in one go. It passed the same tests.

### Where the picture breaks

- **A bench has no gaps.** The exchange assumes the jobs run back to back. If jobs arrive at different times (release times), the machine may have to wait, and EDD is no longer optimal. With release times and preemption, a variant of EDD still works; without preemption the problem is hard.
- **Children do not interact.** In a schedule, the swap is local because the total time of the pair is unchanged. If the cost of a job depends on how many jobs ran before it (for example, a job gets slower with each run), the swap is not local.
- **One bench.** With several machines, the neighbours on one machine are not the only thing that matters, and the argument becomes a different one. [[GRD-02.04]] treats two machines with a different rule.
- **"No worse" is not "better".** An exchange argument proves that the greedy solution is as good as any other. It does not say the optimal solution is unique. Two orders with different jobs first can both be optimal.

### Mistakes and misconceptions

> [!watch] Swapping jobs that are not neighbours
> The exchange calculation is for adjacent jobs. Jobs far apart change the finishing times of everything between them, and the two-job calculation no longer covers the case.

> [!watch] Using the least slack rule
> "Due minus duration" feels like the most urgent thing, and it fails on the two-job example above. The earliest due date is the right key for the worst lateness.

> [!watch] Sorting by duration for lateness
> Shortest first minimises the sum of finishing times. For the largest lateness it can be far off: a long job with an early due date is run last.

> [!watch] Forgetting that lateness has a floor of zero
> A job that finishes early has negative `clock - due`. Start `worst` at 0, or the answer can be negative when every job is early.

> [!watch] Proving only one direction
> "The swap does not make `O` worse" shows that sorted is not worse than `O`. You also need that the process ends, which is the count of inversions.

> [!watch] Letting the clock overflow
> With durations up to 10^9 and 2·10^5 jobs, the clock is 2·10^14. An `int` clock fails on the largest inputs.

> [!watch] Assuming a swap never changes the result
> The swap can change the largest lateness (it may go down). The claim is "does not go up", and you need the inequality `d_i > d_j` to prove it.

### Check yourself

**1. Predict.**
Jobs `(duration, due)`: `(4, 5)`, `(2, 6)`, `(3, 12)`. What does EDD give for the largest lateness?

<details class="answer">
<summary>Show answer</summary>

EDD gives `(4,5), (2,6), (3,12)`. The running finish times are 4, 6 and 9. Subtracting the deadlines gives `−1, 0, −3`. Clamping early finishes to zero gives three zero delays. The maximum is 0, which is optimal since delays cannot be negative.

</details>

**2. Find the bug.**
A solution sorts the jobs by `due - duration` and prints the largest lateness. Give a two-job input where it is wrong.

<details class="answer">
<summary>Show answer</summary>

Jobs `(1, 2)` and `(10, 10)`. The slack rule runs the second job first, giving a largest lateness of 9. Earliest due date runs `(1, 2)` first and gives 1.

</details>

**3. Count the inversions.**
The due dates in the schedule's order are `7, 3, 9, 3`. How many inversions are there, and what is the smallest number of adjacent swaps that sorts them?

<details class="answer">
<summary>Show answer</summary>

Pairs `(7,3)`, `(7,3)` with the last 3, `(9,3)`: three inversions. The pair `(3,3)` is not an inversion. Each adjacent swap removes one inversion, so the smallest number of adjacent swaps is 3.

</details>

**4. Which step is the exchange?**
In the proof, which line uses `d_i > d_j`, and what would go wrong without it?

<details class="answer">
<summary>Show answer</summary>

The line that says the lateness of `i` after the swap is less than the lateness of `j` before. It compares `(s + t_i + t_j) - d_i` with `(s + t_i + t_j) - d_j`. Without `d_i > d_j`, job `i` could be later than `j` was, and the worst lateness could go up.

</details>

**5. Different goal.**
You want the smallest **sum** of finishing times for jobs with durations 4, 1 and 3. In which order do you run them, and why is EDD not the right rule?

<details class="answer">
<summary>Show answer</summary>

Shortest first: 1, 3, 4, with finishing times 1, 4, 8 and sum 13. Due dates play no role in the sum, so sorting by due date has no reason to give the smallest sum. The swap that lowers the sum is a long job before a short one.

</details>

**6. Gaps.**
A machine is idle for 3 time units before job X. Why can an optimal schedule be assumed to have no idle time?

<details class="answer">
<summary>Show answer</summary>

Starting every later job 3 earlier makes each finishing time smaller by 3 or leaves it unchanged, so no lateness rises. Idle time never helps when all jobs are available at time 0.

</details>

### Variants and extensions

- **Largest lateness with release times.** Jobs cannot start before they arrive. If a running job can be paused, always run the available job with the earliest due date. Without pausing, the problem is hard.
- **The number of late jobs.** Instead of the largest lateness, minimise how many jobs finish late. The rule is a variation that uses a heap ([[GRD-02.03]]).
- **Unit jobs with profits.** Each job takes one slot and pays if it is on time. Greedy with a heap again ([[GRD-02.03]]).
- **Two machines in a row.** The exchange is on two numbers per job and gives Johnson's rule ([[GRD-02.04]]).
- **A tie-free key by adding a second sort key.** If the order is printed, break ties by the input index. The proof allows any order among equal due dates.

### What to practise next

- **Drill 1:** write the exchange proof for "smallest sum of finishing times" in five lines, with the swap gain `a - b`.
- **Drill 2:** run the E1 code on random inputs against the brute force, then change the sort key to `due - duration` and find the smallest input that the stress test reports.
- **Drill 3:** redo the proof for a version in which an early job counts as a negative lateness (so the goal is the smallest largest value of `finish - due`, with no floor at 0). Does earliest due date still win? Check it by starting `worst` at the lowest possible value in the program and running the stress test.

### Quick recap

- An exchange argument takes any optimal solution and turns it into the greedy one by swaps, showing that no swap makes it worse.
- For schedules the swap is of two **adjacent** jobs, which only changes those two finishing times.
- For the smallest largest lateness the rule is earliest due date first. Durations do not matter.
- The goal decides the key: duration for the sum of finishing times, ratio `t / w` for the weighted sum, due date for the worst lateness.
- Least slack first is a tempting but wrong key.
- The proof ends because each swap removes exactly one inversion.
