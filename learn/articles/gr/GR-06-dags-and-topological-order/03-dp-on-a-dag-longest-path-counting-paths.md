---
id: GR-06.03
title: "DP on a DAG (longest path, counting paths)"
level: L4
hard: false
prereqs: [GR-06.01, GR-06.02]
cues: ["DP on a DAG", "dynamic programming on a directed acyclic graph", "longest path in a DAG", "critical path", "critical path method", "earliest start and latest finish", "slack", "float of a task", "project length", "counting paths in a DAG", "number of routes modulo", "routes through a given vertex", "forward and backward DP", "process in topological order", "states form a DAG", "weighted longest chain", "paths modulo 998244353", "overflow in path counting"]
---

> [!story] The wall chart
> A site manager pins a chart on the wall. Each task has a duration in days and a note of what must be finished before it. The manager wants three answers. When can the whole job be finished? Which tasks must not slip, because any delay moves the end date? And, for a different chart of delivery routes, in how many ways can a lorry get from the depot to the shop? All three answers come from one habit: go through the tasks in an order where requirements come first, and let each task *read* what its neighbours already know.

This section is about **dynamic programming on a DAG**. The picture is simple. A value at a task depends only on values at tasks that come earlier in a topological order. Once you have the order from section 01 or 02, every question below becomes a single pass.

### The picture: time flowing along the arrows

> [!picture] A river that only flows forwards
> Think of the arrows as water channels. Information flows along them. A task cannot be started until the water from every incoming channel has arrived. So the start time of a task is set by its slowest incoming channel.
>
> | On the wall chart | In the program |
> |---|---|
> | the days a task takes | `days[v]` |
> | the day a task can start at the earliest | `start[v]`, the largest `finish[u]` over its requirements `u` (0 if none) |
> | the day it can finish at the earliest | `finish[v] = start[v] + days[v]` |
> | the end date of the project | the largest `finish`, called `length` |
> | the day a task must finish at the latest | `lateFinish[v]`, the smallest `lateFinish[w] - days[w]` over tasks `w` after it (`length` if none) |
> | days a task can slip without moving the end | slack: `lateFinish[v] - finish[v]` |
> | tasks with slack 0 | critical tasks: they lie on a longest chain |
> | ways to get to a place | `ways[v]`: the sum of `ways[u]` over the arrows `u -> v` |

![The seven tasks of the running example with their earliest windows: task one 0 to 2, task two 2 to 5, task three 2 to 3 with slack two, task four 5 to 9, task five 3 to 5 with slack four, task six 9 to 10, task seven 10 to 12. The critical chain one, two, four, six, seven is drawn thick.](img/dp.svg)

{{trace: GR-06/dp.trace.md}}

### The idea in plain words

**One pass in a good order.** Take the tasks in a topological order. When you reach a task, every task that points to it has already been handled, so its value can be computed from finished values. This is the whole method. The order is the only new ingredient, and it comes from section 01 or 02.

**Three aggregators.** The same pass can do different jobs by changing how the values from the incoming arrows are combined.
- **Maximum** (plus the task's own cost): the longest chain, in days. This is the earliest possible finish of each task.
- **Minimum:** the shortest chain. It works with negative costs too, which Dijkstra's algorithm cannot do ([[GR-04]]).
- **Sum:** the number of different chains that reach the task. This counts routes.

**Slack.** To find which tasks can slip, run the pass again backwards. Each task gets a *latest* finish: the project length minus the longest chain that must follow it. The difference between the latest and the earliest finish is the slack. A task with slack 0 lies on some longest chain.

**Counting through a vertex.** The number of routes from `s` to `t` that visit `c` is the number of routes from `s` to `c` times the number of routes from `c` to `t`. Each route visits `c` at most once because the graph has no cycle, so a route through `c` splits into exactly one first half and one second half. The forward pass gives the first factor. A pass on the reversed order gives the second.

**Modulus.** Route counts grow fast. A ladder with two towns per stage has `2^L` routes, which overflows 64 bits at `L = 63`. Problems ask for the answer modulo a prime. Reduce after every addition. The table below shows both the overflow and the reduced value.

**DP on a DAG is everywhere.** Many dynamic programming problems have states that form a DAG, such as grid cells that point right and down, or `(index, last value)` pairs that point to later indices. When you see "each state depends on smaller states", you are reading a DAG, and the order of the loops is a topological order.

### A tiny example by hand

Four tasks with durations `2, 4, 1, 3` days. Arrows: `1 -> 3`, `2 -> 3`, `3 -> 4`.

**Forward pass.** A valid order is `1, 2, 3, 4`.
- Task 1 starts at 0 and finishes at 2. Task 2 starts at 0 and finishes at 4.
- Task 3 needs both. It starts at `max(2, 4) = 4` and finishes at 5.
- Task 4 starts at 5 and finishes at 8. The project length is 8.

**Backward pass.** Every task starts with a latest finish of 8.
- Task 4 has no task after it: latest finish 8.
- Task 3 must finish early enough for task 4 (3 days): `8 - 3 = 5`.
- Tasks 1 and 2 must finish early enough for task 3 (1 day): `5 - 1 = 4`.

**Slack.** Task 1: `4 - 2 = 2`. Task 2: `4 - 4 = 0`. Task 3: `5 - 5 = 0`. Task 4: `8 - 8 = 0`. So tasks 2, 3 and 4 are critical, and task 1 can slip by 2 days.

**Counting.** Routes from task 1 along the arrows: `ways[1] = 1`, `ways[3] = 1`, `ways[4] = 1`. Task 2 is not reachable from task 1, so `ways[2] = 0`.

### The precise version

**Forward pass (earliest times).**
1. Get an order in which every task follows its requirements.
2. Set `start[v] = 0` for all `v`.
3. For each `u` in the order: `finish[u] = start[u] + days[u]`; for each `v` after `u`: `start[v] = max(start[v], finish[u])`.
4. The project length is the largest `finish`.

{{code: GR-06/snippets.cpp region=dp-longest}}

**Backward pass (latest times).** Set `lateFinish[v] = length`. For `u` in the reverse order and each `v` after `u`: `lateFinish[u] = min(lateFinish[u], lateFinish[v] - days[v])`. A task is critical if `lateFinish[u] == finish[u]`.

**Counting routes.** `ways[source] = 1`, and for `u` in the order and each arrow `u -> v`: `ways[v] += ways[u]`, reduced modulo the prime.

{{code: GR-06/snippets.cpp region=dp-count}}

The next table shows what happens when routes grow in a ladder of `L` stages with two towns each. It lists the true count, the value in a 64-bit signed integer, and the value modulo 998244353:

{{code: GR-06/paths.run.md}}

Rules to remember:

1. **Process in a topological order,** not in the order of the task numbers, unless every arrow goes from a smaller number to a larger one.
2. **Start counts from the source only.** The other values start at 0.
3. **Reduce modulo after every addition,** and use `long long` for the intermediate value.
4. **The project ends at the largest finish,** which is not always at the task with the largest number.
5. **The latest finish of a task with no successor is the project length.**
6. **All tasks with slack 0 are critical,** not only the ones on a single longest chain you found.

### Why it works

**In one breath.** A value at a task is a function of the values at its requirements, so by the time the task is processed every input is final.

**The order.** In a topological order every arrow `u -> v` has `u` before `v`. So when the loop reaches `v`, it has already pushed the contributions of all arrows into `v`.

**Longest chain.** Let `f(v)` be the length of the longest chain that ends at `v`, counted in days and including `v`. A chain that ends at `v` is either the single task `v` or ends with an arrow `u -> v`. In the second case the best choice is the longest chain ending at `u`. So `f(v) = days[v] + max(0, max over u of f(u))`, which is exactly the forward pass. By induction along the order, `finish[v] = f(v)`.

**Slack and the longest chain.** Let `g(v)` be the length of the longest chain that starts right after `v` (excluding `v`). The backward pass computes `lateFinish[v] = length - g(v)`, by the same argument in the other direction. A longest chain through `v` has length `f(v) + g(v)`. This is at most `length`, and it equals `length` exactly when `finish[v] = lateFinish[v]`, which is slack 0. So slack 0 is the same as "lies on a chain of the full length".

**Counting.** The routes to `v` are split by the last arrow `u -> v`. Different last arrows give different routes, and each arrow carries every route to `u` forward. So `ways[v]` is the sum of `ways[u]`, as the loop computes. Repeated arrows count separately, as the problem usually wants.

**Through a vertex.** A route from `s` to `t` through `c` is a route from `s` to `c` followed by a route from `c` to `t`. No route repeats a task, so each route splits at `c` in exactly one way, and every pair of a first half and a second half gives a route. The count is the product.

**Check on the tiny example.** `f(3) = 1 + max(2, 4) = 5` and `g(3) = 3`, so the chain through 3 has length 8 = `length`: task 3 is critical. For task 1, `f(1) = 2` and `g(1) = 1 + 3 = 4`, so the chain through 1 has length 6, which is less than 8, and the slack is `8 - 6 = 2`.

### What it costs

The pass touches each task and each arrow once: `O(n + m)`, after `O(n + m)` for the order. Memory is `O(n + m)`. Durations up to `10^9` and `2 * 10^5` tasks give totals up to `2 * 10^14`, which needs `long long`. Counting with a modulus needs `long long` for the sum before reducing. For several values per task, such as a state with a flag, multiply the memory and the time by the number of states.

### Example problem E1: the critical tasks

> **Problem.** A project has `n` tasks. Task `v` takes `d_v` days. There are `m` requirements `a b`, meaning `a` must be finished before `b` can start. The requirements contain no cycle. A task starts as soon as all its requirements are finished (at day 0 if it has none), and any number of tasks can run at the same time. Print the number of days the whole project takes and the number of *critical* tasks. A task is critical if delaying its start by one day would delay the end of the project.
>
> Limits: `1 ≤ n ≤ 2 * 10^5`, `0 ≤ m ≤ 2 * 10^5`, `1 ≤ d_v ≤ 10^9`.
>
> Example: for the seven tasks of the traces with durations `2 3 1 4 2 1 2` the output is `12 5`. The critical tasks are 1, 2, 4, 6 and 7.

**Plan.**
1. **Get an order** with Kahn's algorithm.
2. **Forward pass** for `start`, `finish` and the project length.
3. **Backward pass** for `lateFinish`.
4. **Count the tasks** with `lateFinish == finish`.

{{code: GR-06/critical.teach.cpp region=solve}}

The program was compared with a brute force that walks every path from a task with no requirement to a task with nothing after it, takes the largest total as the length, and marks the tasks that lie on a path with that total. The random inputs have 1 to 7 tasks, durations from 1 to 4 or from 1 to 12, a hidden random order and up to 10 forward arrows. The hand-made inputs include one task of 5 days (5 1), two independent tasks of 3 and 4 days (4 1), two independent tasks of 4 days (4 2), a chain of three tasks of 1, 2 and 3 days (6 3), a diamond of four one-day tasks (3 4), a chain of three tasks of `10^9` days (3000000000 3), the seven tasks of the traces (12 5), and three tasks of two days with a repeated requirement and a shortcut (6 3).

**Cost.** `O(n + m)`.

**Contest version.**

{{code: GR-06/critical.contest.cpp region=snippet}}

### Example problem E2: routes through a town

> **Problem.** A map has `n` towns and `m` one-way flights `a b` from town `a` to town `b`. The flights contain no cycle. Several flights may join the same pair of towns, and they count as different. Print the number of routes from town 1 to town `n` that visit town `c`, modulo 998244353. A route is a sequence of flights, and the empty route counts when `1 = n`.
>
> Limits: `1 ≤ n ≤ 2 * 10^5`, `0 ≤ m ≤ 2 * 10^5`, `1 ≤ c ≤ n`.
>
> Example: for the seven towns of the traces with `c = 5` the answer is `2`: the routes `1 3 5 7` and `1 3 5 6 7`.

**Plan.**
1. **Get an order** of the towns.
2. **Forward pass:** `fromStart[v]` is the number of routes from town 1 to `v`.
3. **Backward pass** on the reversed order: `toEnd[u]` is the number of routes from `u` to town `n`.
4. **Print** `fromStart[c] * toEnd[c]` modulo the prime.

{{code: GR-06/through.teach.cpp region=solve}}

The program was compared with a brute force that counts routes exactly with a memoised recursion on the pair (town, "has `c` been visited") and reduces modulo the prime at the end. The random inputs have 1 to 7 towns, a hidden random order, up to 11 forward flights, and a random `c`. The hand-made inputs include one town (1), two towns with one flight and `c = 1` (1), two towns with no flight (0), a pair of repeated flights followed by one more (2), the seven towns of the traces with `c = 5` and with `c = 4` (2 each), a case where town 1 cannot reach town `n` (0) and a ladder of 32 stages with two towns each, in which the number of routes is `2^32` and the program must print it modulo the prime (301989884).

**Cost.** `O(n + m)`.

**Contest version.**

{{code: GR-06/through.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the river stops helping
> The picture of water in channels explains the passes. It leaves out some details.
>
> | The picture says | What to remember |
> |---|---|
> | the water arrives from every channel | for maximum and sum it does; for a minimum, unreachable tasks must keep an "infinite" value, not 0 |
> | the end of the project is at the last task | it is at the largest finish, and several tasks may share it |
> | there is one critical chain | there can be many, and slack 0 marks them all |
> | the numbers are small | route counts explode and need a modulus or a big integer |
> | any order will do | only an order that puts requirements first is correct |
> | the DP needs a graph | it needs states and arrows; the picture of a grid or a table is a DAG too |

### Mistakes and misconceptions

> [!watch] Going through tasks in number order
> The loop `for v = 1..n` is correct only if every arrow goes from a smaller to a larger number. Otherwise a value is read before it is final.

> [!watch] Starting every count at 1
> Only the source starts with 1. If every town starts with 1, the program counts routes from every town, which is a different number.

> [!watch] Forgetting the modulus
> A route count can exceed 64 bits at 63 stages. Reduce after each addition, and make sure the sum before the reduction fits in `long long`.

> [!watch] Taking the finish of the last task as the project length
> To the example, add a task 5 that takes one day and has no arrows. It may stand last in the order, and it finishes on day 1. The program prints 1, but the project needs 8 days. The position in the order says nothing about the time. Take the **largest** `finish` over all tasks.

> [!watch] Wrong start for the latest times
> A task with nothing after it can finish at the project length at the latest. Starting `lateFinish` at 0 makes everything critical or negative.

> [!watch] Marking one path as critical
> Two chains of tasks both take 8 days. You walk back from the last task along one chain and mark it. Somebody shortens a task there, and the project still takes 8 days. The other chain was critical too. Compute the slack of every task: all tasks with slack 0 are critical, on every chain.

> [!watch] Giving 0 to places that cannot be reached
> You want the longest route from town 1. There are the roads `1 -> 3` (length 1) and `2 -> 3` (length 5). If all distances start at 0, town 2 passes on 5, and the answer for town 3 is 5 instead of 1. Mark unreachable towns with a very small value, and do not pass anything on from them.

### Check yourself

**1. The tiny example.** In the example above, what is `finish[3]`?

<details class="answer">
<summary>Show answer</summary>

5. Task 3 starts when both tasks 1 and 2 are done, at day `max(2, 4) = 4`, and takes 1 day.

</details>

**2. Slack.** What is the slack of task 1 in the tiny example, and why?

<details class="answer">
<summary>Show answer</summary>

2 days. Task 3 cannot start before day 4 because of task 2, while task 1 finishes at day 2 if it starts at once.

</details>

**3. A diamond.** Arrows `1 -> 2`, `1 -> 3`, `2 -> 4`, `3 -> 4`. How many routes from 1 to 4?

<details class="answer">
<summary>Show answer</summary>

2: `1 2 4` and `1 3 4`. By the DP, `ways[2] = ways[3] = 1` and `ways[4] = 1 + 1`.

</details>

**4. Overflow.** A ladder has 40 stages with two towns each. Does the route count fit in 64 bits?

<details class="answer">
<summary>Show answer</summary>

Yes. There are `2^40` routes, which is about `10^12`. The count would overflow a signed 64-bit integer at 63 stages.

</details>

**5. The order.** Why is the DP wrong if you loop over the towns in number order but a flight goes from town 5 to town 2?

<details class="answer">
<summary>Show answer</summary>

When the loop is at town 2, the value of town 5 has not been computed yet, so the arrow `5 -> 2` contributes nothing or a stale value.

</details>

**6. Through a town.** Town `c` cannot be reached from town 1. What is the answer to E2?

<details class="answer">
<summary>Show answer</summary>

0. The forward count at `c` is 0, so the product is 0.

</details>

### Example problem E3: arrows that say nothing new

A project plan has the arrows `a -> b`, `b -> c` and `a -> c`. The last one is superfluous, because `a` already comes before `c`. How many arrows remain when all superfluous ones are removed? The result is the **transitive reduction**, and for a graph without cycles there is exactly one.

Go through the tasks from the last to the first and keep for each task the set of everything behind it. At task `v`, look at its targets in topological order, the nearest first. If a target is already in the set, a detour leads there, and the arrow can go. Otherwise the arrow stays, and the target's whole set joins the set of `v`.

{{code: GR-06/tidy.main.cpp region=reduce}}

The order of the targets matters. If `c` is checked before `b`, the arrow `a -> c` looks necessary. With bitsets the cost is `O(n · m / 64)`, fine for a few thousand tasks ([[DS-16.03]]).

### Variants and extensions

- **Shortest chain.** Replace the maximum by a minimum and start from the source with 0 and all others at infinity ([[GR-04]]).
- **Number of longest chains.** Keep the length and the count together; when two incoming values tie, add their counts.
- **Extra state.** A flag such as "used a free ticket" doubles the states; each state is still a DAG node.
- **Counting all pairs.** For `n` up to a few thousand, a set of reachable tasks stored as a bit set per task answers "how many pairs are connected".
- **Memoised recursion.** The same recurrence can run top-down with a cache; use it only when depth is small.
- **Project crashing.** Shortening only critical tasks reduces the end date; non-critical tasks are free to slip.

### What to practise next

- Compute earliest and latest finish times for a graph of your own with six tasks and find its critical tasks by slack.
- Change E2 to count routes that avoid a given town, using two passes.
- Continue with [[GR-06.04]]: what to do when no order exists.

### Quick recap

- Dynamic programming on a DAG processes the tasks in a topological order, so each value is computed from final values.
- Taking the maximum of finishes along incoming arrows gives the earliest finish; the largest finish is the project length.
- A second pass in reverse order gives latest finishes; slack zero marks exactly the critical tasks.
- Counting routes adds the counts along arrows, and the answer is usually asked modulo a prime.
- Routes through a town are the product of routes into it and routes out of it.
- The cost is `O(n + m)`; use `long long` for totals and reduce counts after every addition.
