## The 60-second version

A topological order lists the tasks of a directed graph so that every arrow `a -> b` has `a` before `b`. It exists exactly when the graph has no directed cycle, that is, when the graph is a DAG. Once you have an order, many problems become one pass over it.

- **Kahn's algorithm** keeps, for every task, the number of requirements not yet met. A queue holds the tasks with counter 0. Taking a task lowers the counters after it, and a counter that reaches 0 joins the queue. If fewer than `n` tasks are taken, there is a cycle ([[GR-06.01]]).
- **Rounds.** Taking all ready tasks at once gives rounds. The number of rounds is the longest chain of tasks, and the widest round is the largest number of tasks that can run together ([[GR-06.01]]).
- **Depth-first finishing order.** A task finishes after everything it points to, so the finishing list read backwards is an order. Use an explicit stack for long chains. Walking along requirements gives a build plan for one target, requirements first ([[GR-06.02]]).
- **The order is unique** exactly when every pair of neighbours in it is joined by an arrow ([[GR-06.02]]).
- **DP on a DAG.** Process the tasks in an order that puts requirements first. A maximum gives longest chains and earliest finish times, a backward pass gives latest times and slack, and a sum gives the number of routes, usually modulo a prime ([[GR-06.03]]).
- **No order.** Compare the number of tasks taken with `n`; a three-colour depth-first search returns an actual cycle; a prefix of rules is contradictory from some point on, so binary search finds the first clash ([[GR-06.04]]).

## Use this when

**Rules say "this before that" and you need a valid sequence, a plan or a check** that one exists ([[GR-06.01]], [[GR-06.04]]).

**You need the number of parallel rounds, or the largest number of tasks that can run at once** ([[GR-06.01]]).

**You need a plan for one target that includes only what the target needs** ([[GR-06.02]]).

**A value at a node depends on values at nodes that come earlier**, as in project schedules, route counts and DP tables ([[GR-06.03]]).

**You must say where a plan breaks**: the blocked tasks, a cycle, or the first rule that clashes ([[GR-06.04]]).

**Not this article:**
- Shortest paths with costs, including negative arrows: [[GR-04]].
- Groups of tasks that wait for each other in both directions: [[GR-07]].
- DP whose states are not a graph problem at heart: [[DP-01]].
- Cycles in undirected graphs: [[GR-03]].

## When you're stuck on a problem like this

Walk down these seven checks in order. Stop at the first line that exposes the problem.

1. **What is a task, and what is an arrow?** Write "`a` must come before `b`" in words, and decide which way the arrow points ([[GR-06.01]]).
2. **Can the arrows contain a cycle?** If yes, decide what the answer is then: "impossible", the blocked tasks, or the first clash ([[GR-06.04]]).
3. **Do you need an order, or only a count?** For counts of rounds or widths, use the rounds version ([[GR-06.01]]).
4. **Is the order fixed by the statement?** Then the container and the order of the lists matter; sort them to match ([[GR-06.02]]).
5. **What is the value at a task, and where does it come from?** Write it as a function of the tasks that point to it ([[GR-06.03]]).
6. **Does the DP need an extra flag?** A "used the free ticket" flag doubles the states; each state is still a DAG node ([[GR-06.03]]).
7. **How big is the input?** Long chains need an explicit stack, counts need a modulus, totals need `long long` ([[GR-06.02]], [[GR-06.03]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Counters | `for each arrow a -> b: after[a].push_back(b); ++waiting[b];` |
| Kahn | `for v: if (!waiting[v]) order.push_back(v); for (i = 0; i < order.size(); ++i) for v in after[order[i]]: if (--waiting[v] == 0) order.push_back(v);` |
| Cycle test | `order.size() < n` |
| Rounds | repeat: take all ready tasks as one round, collect the newly ready tasks as the next round |
| DFS order | explicit stack, `next[u]` pointer; finish `u` when its arrows are used up; reverse the finishing list |
| Longest chain | `start[v] = max(start[v], finish[u])`; `finish[u] = start[u] + days[u]` in order |
| Slack | latest finish `= min(lateFinish[w] - days[w])` over the tasks `w` after it; slack 0 means critical |
| Count routes | `ways[source] = 1`; `ways[v] = (ways[v] + ways[u]) % MOD` along each arrow |
| Cancel one rule | lower one counter by one, run Kahn, restore |

**Numbers to remember.** A DAG on `n` tasks has at most `n(n - 1)/2` arrows. A ladder of 63 stages with two towns each has `2^63` routes, which overflows 64 bits. A chain of 10^6 tasks makes a recursive search 10^6 calls deep.

**The three most common bugs.** Pushing a task twice or counting repeated arrows once. Running a DP in the order of the numbers when arrows do not point from small to large. Treating "the queue started empty" as the only sign of a cycle.

### Practice assignment · Four problems

These four tasks read their input from standard input and print the answer. They practise counters that run backwards (01), reachability stored in bit sets along an order (02), a DP with a flag (03), and a simulation with a heap (04).

**Run your code locally.** Open `learn/work/GR-06/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Safe stations

A metro network has `n` stations (`1 ≤ n ≤ 2 * 10^5`) and `m` one-way tunnels (`0 ≤ m ≤ 5 * 10^5`). A tunnel `a b` leads from station `a` to station `b`. A tunnel may lead from a station to itself, and two stations may be joined by several tunnels. A station is *terminal* if no tunnel leaves it. A train that has arrived at a station may leave through any tunnel there. A station is *safe* if every possible journey that starts there reaches a terminal station after a finite number of tunnels, so that no journey can go round for ever. Print the number of safe stations.

The first line holds `n` and `m`. Each of the next `m` lines holds `a b`.

**Sample input**

```input
7 10
1 2
1 3
2 4
3 4
3 5
4 6
5 6
6 7
5 7
6 3

```

**Sample output**

```output
1
```

<details class="spoiler">
<summary>Hint for 01</summary>

Turn the arrows round. Keep for each station the number of tunnels that leave it. Start a queue with the terminal stations, whose number is 0. When a station is taken from the queue, it is safe, so for every station with a tunnel into it, lower that station's number by one. A station whose number reaches 0 has all its tunnels leading to safe stations, so it is safe too and joins the queue. Stations on a cycle, and stations with a route into a cycle, never reach 0. Count each tunnel once, even a loop or a repeated tunnel. The answer is the number of stations taken.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — Seven stations and no cycle, so every station is safe

```input
7 9
1 2
1 3
2 4
3 4
3 5
4 6
5 6
6 7
5 7

```

```output
7
```

**Test 2** — A pair of stations that lead into each other, a station with a loop, and a safe tail

```input
6 6
1 2
2 1
2 4
3 3
4 5
5 6

```

```output
3
```

**Test 3** — A chain that ends in a loop, so no station is safe

```input
2 2
1 2
2 2

```

```output
0
```

**Test 4** — A big input: 200,000 stations, many tunnels, and 1,500 pairs of stations with tunnels both ways

This case is too long to print here. The local checker runs it as test 4 of this task.

</details>

#### 02 · Comparable pairs

A project has `n` tasks (`1 ≤ n ≤ 3000`) and `m` requirements (`0 ≤ m ≤ 20000`). A requirement `a b` means that task `a` must be finished before task `b`. The requirements contain no cycle, and a requirement may appear more than once. Two different tasks `x` and `y` are *linked* if there is a chain of one or more requirements that leads from `x` to `y`. Count the ordered pairs `(x, y)` with `x ≠ y` for which `x` is linked to `y`.

The first line holds `n` and `m`. Each of the next `m` lines holds `a b`.

**Sample input**

```input
7 9
1 2
1 3
2 4
3 4
3 5
4 6
5 6
6 7
5 7

```

**Sample output**

```output
18
```

<details class="spoiler">
<summary>Hint for 02</summary>

Get an order with Kahn's algorithm. Then go through the order from the last task to the first. For each task `u`, keep a bit set of the tasks that can be reached from `u`, including `u` itself. It is the union of the bit sets of the tasks that come directly after `u`, plus the bit for `u`. When you reach `u`, all those sets are final, because they belong to tasks later in the order. Add the size of the set minus one to the answer. A bit set of 3000 bits has 47 machine words, so `m` unions are fast. The answer can be a few million, which still fits `long long` comfortably.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — Four tasks and no requirement

```input
4 0

```

```output
0
```

**Test 2** — A chain of five tasks whose requirements go from large numbers to small numbers

```input
5 4
5 4
4 3
3 2
2 1

```

```output
10
```

**Test 3** — A diamond with one repeated requirement

```input
4 5
1 2
1 2
2 4
1 3
3 4

```

```output
5
```

**Test 4** — A big input: 3,000 tasks and about 20,000 requirements

This case is too long to print here. The local checker runs it as test 4 of this task.

</details>

#### 03 · One free ticket

A map has `n` towns (`1 ≤ n ≤ 2 * 10^5`) and `m` one-way flights (`0 ≤ m ≤ 5 * 10^5`). Flight `a b w` goes from town `a` to town `b` and costs `w` (`1 ≤ w ≤ 10^9`). The flights contain no cycle, and several flights may join the same pair of towns. You start in town 1 and want to reach town `n`. You have one free ticket, which makes any one flight of your trip cost nothing. You may also decide not to use it. Print the least total cost of a trip from town 1 to town `n`, or `-1` if there is no trip. If `n = 1` the trip is empty and costs 0.

The first line holds `n` and `m`. Each of the next `m` lines holds `a b w`.

**Sample input**

```input
7 9
1 2 4
1 3 2
2 4 1
3 4 6
3 5 3
4 6 5
5 6 2
6 7 7
5 7 9

```

**Sample output**

```output
5
```

<details class="spoiler">
<summary>Hint for 03</summary>

Keep two numbers for each town: the cheapest cost to be there without having used the ticket, and the cheapest cost to be there with the ticket already used. Process the towns in a topological order. For a flight from `u` to `v` of cost `w`, the first number of `v` can come from the first number of `u` plus `w`. The second number of `v` can come from the second number of `u` plus `w`, or from the first number of `u` with this flight free, which costs nothing. The answer is the smaller of the two numbers at town `n`. Use `long long`: a trip can cost far more than `2^31`. Towns are not numbered in the order of the flights, so do not loop over the numbers.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — Town 3 cannot be reached from town 1

```input
3 1
1 2 5

```

```output
-1
```

**Test 2** — Flights that go from town 1 to 3, from 3 to 2 and from 2 to 4

```input
4 3
1 3 5
3 2 4
2 4 6

```

```output
9
```

**Test 3** — A dear first flight followed by a cheap one

```input
3 2
1 2 9
2 3 1

```

```output
1
```

**Test 4** — A big input: 200,000 towns on a backbone of dear flights, with 100,000 extra flights

This case is too long to print here. The local checker runs it as test 4 of this task.

</details>

#### 04 · Workshop

A workshop has `n` tasks (`1 ≤ n ≤ 2 * 10^5`), `m` requirements (`0 ≤ m ≤ 5 * 10^5`) and `c` workers (`1 ≤ c ≤ n`). A requirement `a b` means task `a` must be finished before task `b` can start. The requirements contain no cycle. Every task takes exactly one day. Each morning, the tasks that are *ready* are those whose requirements were all finished on earlier days. The workers do the `c` ready tasks with the smallest numbers (or all of them, if fewer than `c` are ready). A task finished today makes other tasks ready only tomorrow. Print the number of days until all tasks are finished.

The first line holds `n`, `m` and `c`. Each of the next `m` lines holds `a b`.

**Sample input**

```input
7 9 2
1 2
1 3
2 4
3 4
3 5
4 6
5 6
6 7
5 7

```

**Sample output**

```output
5
```

<details class="spoiler">
<summary>Hint for 04</summary>

Keep a counter of unmet requirements for every task and a min-heap of ready tasks. Each day, pop up to `c` tasks from the heap into a list for today. Only after the picks are made, go through the list: lower the counters of the tasks after each of them, and push the ones that reach 0. They will be on the heap tomorrow. If you push them before you finish picking, tasks released today may start today. Count the days until `n` tasks have been done. A day always has at least one ready task, because the requirements contain no cycle.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — Four tasks, two workers, and task 3 must come before task 4: the smallest numbers are picked first

```input
4 1 2
3 4

```

```output
3
```

**Test 2** — Five independent tasks and two workers

```input
5 0 2

```

```output
3
```

**Test 3** — The seven tasks of the sample, but with a single worker

```input
7 9 1
1 2
1 3
2 4
3 4
3 5
4 6
5 6
6 7
5 7

```

```output
7
```

**Test 4** — A big input: 200,000 tasks, 300,000 requirements and 50 workers

This case is too long to print here. The local checker runs it as test 4 of this task.

</details>
