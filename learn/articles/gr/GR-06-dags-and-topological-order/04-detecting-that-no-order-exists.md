---
id: GR-06.04
title: "Detecting that no order exists"
level: L4
hard: false
prereqs: [GR-06.01, GR-06.02]
cues: ["detecting that no order exists", "cycle in a directed graph", "directed cycle detection", "topological sort fails", "Kahn count less than n", "blocked tasks", "deadlock", "circular dependency", "three colours DFS", "white grey black", "back edge", "finding an actual cycle", "first rule that creates a cycle", "binary search on a prefix of the edges", "remove one edge to make a DAG", "almost acyclic graph", "self-loop is a cycle"]
---

> [!story] The deadlocked committee
> A town has three rules. A building needs a permit before work starts. An inspection must follow the building work. And, added by a well-meaning clerk, a permit may only be issued after an inspection. Nobody can start: the permit waits for the inspection, the inspection waits for the building, the building waits for the permit. No amount of cleverness helps, because the rules contradict each other. The honest answer to "in which order should we do these?" is "there is none, and here is the circle that proves it".

Sections 01 and 02 assumed that an order exists. This section is about the other case. You will learn how to detect a cycle, how to find one, how to find the first rule that causes it, and when one cancelled rule is enough to repair the plan.

### The picture: the pile of cards that never gets smaller

> [!picture] The cards left on the table
> Run the card game of section 01 until no card has counter 0. If cards are still on the table, every card left is waiting for another card that is also left. Follow "waits for" from any leftover card: you stay among the leftover cards and, because there are finitely many, you must come back to a card you have already seen. That loop is a cycle.
>
> | In the committee | In the program |
> |---|---|
> | rules that contradict each other | a directed cycle in the requirement graph |
> | the cards that were done | the tasks taken by Kahn's algorithm |
> | the cards left on the table | the *blocked* tasks: counter above 0 at the end |
> | a card waiting for another leftover card | a blocked task with a blocked requirement |
> | the circle of waiting | the cycle, found by walking back along blocked requirements |
> | a card that waits for the circle but is not in it | a blocked task downstream of a cycle |
> | adding rules one by one until the first deadlock | the shortest prefix of the rules that contains a cycle |

![The seven tasks with an extra arrow from six to three. Tasks one and two are taken and shown in green. Tasks three, four and six form a cycle drawn in red, and tasks five and seven wait for it. The counters of the five stuck tasks are 1, 1, 1, 2 and 2.](img/cycle.svg)

{{trace: GR-06/cycle.trace.md}}

### The idea in plain words

**An order exists if and only if there is no cycle.** If there is a cycle `x1 -> x2 -> ... -> x1`, an order would need `x1` before `x2` before ... before `x1`, which is impossible. If there is no cycle, section 01 showed that Kahn's algorithm takes every task.

**Test 1: count the taken tasks.** Run Kahn's algorithm. If it takes fewer than `n` tasks, there is a cycle. This costs nothing extra: you already have the count. The tasks that were not taken are the *blocked* tasks. They include every task on a cycle and every task that waits (directly or not) for a cycle.

**Test 2: three colours.** Run a depth-first search that gives each task a colour: white (not entered), grey (on the current path, the stack), black (finished). When the search looks at an arrow `u -> v`, the colour of `v` says what happens.
- White: go deeper.
- Black: `v` is finished, and `u -> v` is harmless.
- Grey: `v` is on the stack, so there is a path from `v` down to `u`. The arrow `u -> v` closes a cycle.

**Finding the cycle itself.** When the search meets a grey task `v` from `u`, the part of the stack from `v` to `u` is the cycle. The snippet below returns it. With Kahn's algorithm you can also walk: pick a blocked task, go to any blocked task it waits for, and repeat until a task repeats.

**Two colours are not enough.** A task that is already seen but black is fine. A search that uses only "seen" and "not seen" cannot tell a cross-link to a finished task from a link to a task on the current path. It would report a cycle in a diamond.

**Self-loops.** An arrow from a task to itself is a cycle of length 1. Kahn never releases such a task, and the colour search sees it as a link to a grey task (itself).

**First clash.** Suppose rules arrive one at a time and you must name the first rule after which the set is contradictory. A set of rules with a cycle stays contradictory when you add more rules. So the answer is monotone, and you can use a binary search on the prefix, with one Kahn run per probe (E2).

**One cancellation.** To test whether cancelling at most one rule repairs a plan, you can try lowering the counter of each task by one before the run. One lowered counter acts like a cancelled arrow into that task (E1).

### A tiny example by hand

Four tasks and the rules `1 -> 2`, `2 -> 3`, `3 -> 1`, `3 -> 4`.

**Kahn.** The counters are 1 for every task: task 1 waits for 3, task 2 for 1, task 3 for 2, task 4 for 3. No task has counter 0, so nothing is taken. Zero of four tasks are taken: there is a cycle. All four tasks are blocked, although task 4 is not on the cycle: it waits for task 3.

**Colours.** Enter 1 (grey). Enter 2 (grey). Enter 3 (grey). From 3, the first arrow goes to 1, which is grey. The stack is `1, 2, 3`, so the cycle is `1, 2, 3, 1`.

### The precise version

**Count test.**
1. Run Kahn's algorithm and count the tasks taken.
2. If the count is below `n`, the untaken tasks are blocked and a cycle exists.

{{code: GR-06/snippets.cpp region=blocked}}

**Colour search with the actual cycle.**
1. Give every task colour 0 (white). For each white start, push it and make it grey (1).
2. For the top task `u`, take its next arrow `u -> v`. If `v` is grey, return the part of the stack from `v` to the top, followed by `v`. If `v` is white, make it grey and push it.
3. When `u` has no arrows left, make it black (2) and pop it.

{{code: GR-06/snippets.cpp region=dfs-cycle}}

How likely is a cycle in random rules? The table below draws `m` random requirements between 1000 tasks, in any direction. The share of acyclic graphs falls quickly around `m = n`, and the number of blocked tasks explodes:

{{code: GR-06/cycle.run.md}}

Rules to remember:

1. **Compare the taken count with** `n`. Do not look only at whether the queue started empty.
2. **Blocked is not the same as on a cycle.** Tasks that wait for a cycle are blocked too.
3. **Use three colours in a directed search.** Grey means "on the current path".
4. **Report a cycle only for a grey task.** A black task is a finished branch.
5. **Count a self-loop as a cycle.**
6. **A longer prefix cannot repair a cycle.** That is why binary search on prefixes is valid.

### Why it works

**In one breath.** A cycle blocks every task on it and everything after it, and conversely a stuck run always contains a cycle among its leftovers.

**Count test.** If there is a cycle, no task of the cycle is ever taken. The first task of the cycle to be taken would need its cycle predecessor to be taken before it, but that predecessor is also on the cycle and was not yet taken. So fewer than `n` tasks are taken. If there is no cycle, section 01 proved that all tasks are taken. Together: a cycle exists exactly when the count is below `n`.

**A cycle inside the leftovers.** Let `U` be the blocked tasks. Each task in `U` has a counter above 0, which means at least one arrow into it comes from a task that was not taken, that is, from `U`. Start anywhere in `U` and keep stepping to such a predecessor. The steps stay in `U`, which is finite, so some task repeats, and the arrows between the two visits to it form a cycle.

**Colour search finds a cycle when one exists.** If the search meets a grey `v` from `u`, the stack from `v` to `u` is a chain of arrows (each task on the stack was entered from the one below), and `u -> v` closes it, which is a cycle. Conversely, let a cycle exist, and let `x` be the first task of it that the search enters. At that moment every other task of the cycle is still white. A search from `x` reaches every task that it can get to through white tasks before it finishes `x`, so all the cycle tasks are entered while `x` is on the stack. Let `y` be the task of the cycle with the arrow `y -> x`. When the search examines this arrow, `x` is still grey, so the cycle is reported.

**Monotone prefixes.** Adding a rule only adds arrows. A cycle in the first `k` rules is still there in the first `k + 1`. So "the first `k` rules contain a cycle" is false up to some `k` and true from then on, and binary search finds the boundary.

**One cancelled arrow.** Lower the counter of a task `v` by one and run Kahn. If the run takes all tasks, cancel the arrow into `v` whose tail is taken last; the order found respects every other arrow, so the graph minus that arrow is acyclic. Conversely, suppose cancelling an arrow into `v` leaves an acyclic graph, but the lowered run gets stuck with leftover set `U`. Every leftover task has a predecessor in `U`, and `v`, if left over, has at least two arrows from `U`, because its lowered counter is still positive. Cancelling any one arrow into `v` leaves every task of `U` with a predecessor in `U`, so a cycle remains. That contradicts the assumption. So trying every `v` is a correct test.

**Check on the tiny example.** All four tasks are blocked. The cycle `1, 2, 3` is real, and cancelling `3 -> 1` leaves the chain `1, 2, 3, 4`, which is acyclic.

### What it costs

One Kahn run or one colour search costs `O(n + m)`. The first clash with a binary search costs `O((n + m) log m)`, since each probe rebuilds the counters for a prefix. The one-cancellation test runs Kahn once per task with a positive counter: `O(n (n + m))`, which is fine for `n` up to a few hundred and `m` up to `10^5`. Memory is `O(n + m)` in every case.

### Example problem E1: one cancellation

> **Problem.** A plan has `n` tasks and `m` requirements `a b`, meaning `a` must be finished before `b`. The requirements may contradict each other. You may cancel at most one requirement. Print `YES` if the remaining requirements can then all be respected by one order of the tasks, and `NO` otherwise.
>
> Limits: `1 ≤ n ≤ 500`, `0 ≤ m ≤ 10^5`. A requirement may join a task to itself, and the same requirement may repeat.
>
> Example: for the seven tasks of the traces with the extra requirement `6 3`, the answer is `YES`. Cancelling `6 3` restores the plan.

**Plan.**
1. **Run Kahn** on the original counters. If it takes all `n` tasks, print `YES`.
2. **Try each task** `v` with a positive counter: lower its counter by one, run Kahn on the copy, and check whether it takes all `n` tasks.
3. **Print** `YES` if any attempt worked, otherwise `NO`.

{{code: GR-06/oneless.teach.cpp region=solve}}

The program was compared with a brute force that deletes each requirement in turn (and none) and tests the rest for a cycle with a transitive closure. The random inputs have 1 to 6 tasks and 0 to 9 requirements chosen uniformly, so self-loops and repeats are common. The hand-made inputs include one task and no requirement (YES), one task with a self-loop (YES), one task with two self-loops (NO), two tasks that need each other (YES), two cycles of two tasks that share a task (NO), a cycle of three (YES), the seven tasks of the traces with `6 3` (YES), two separate cycles of three (NO), and a cycle of three plus one more arrow that shares an edge with it (YES).

**Cost.** `O(n (n + m))`.

**Contest version.**

{{code: GR-06/oneless.contest.cpp region=snippet}}

### Example problem E2: the first clash

> **Problem.** `m` requirements `a b` are announced one by one over `n` tasks. After how many announcements does the set of requirements first become contradictory, so that no order respects all of them? Print that number, or `-1` if all `m` requirements are consistent.
>
> Limits: `1 ≤ n ≤ 2 * 10^5`, `0 ≤ m ≤ 2 * 10^5`. A requirement may join a task to itself.
>
> Example: the ten requirements `1 2`, `1 3`, `2 4`, `3 4`, `3 5`, `4 6`, `5 6`, `6 3`, `6 7`, `5 7` give `8`. The eighth requirement, `6 3`, closes the cycle `3 4 6 3`.

**Plan.**
1. **Test all the requirements** with Kahn. If they are consistent, print `-1`.
2. **Binary search** for the smallest `k` such that the first `k` requirements contain a cycle. For each probe, build the counters from the first `k` requirements and run Kahn.
3. **Print the answer** `k`.

{{code: GR-06/firstclash.teach.cpp region=solve}}

The program was compared with a brute force that tests every prefix for a cycle with a transitive closure. The random inputs have 1 to 6 tasks and 0 to 9 requirements, with self-loops allowed in about a quarter of the inputs. The hand-made inputs include one task with no requirement (-1), one task with a self-loop (1), two tasks that need each other (2), a cycle of three (3), the ten requirements of the example (8), a cycle closed by the fourth requirement of four (4), a chain of four tasks (-1), and a repeated requirement followed by its reverse (3).

**Cost.** `O((n + m) log m)`.

**Contest version.**

{{code: GR-06/firstclash.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the deadlock picture stops helping
> The committee story explains the cycle. It leaves out some details.
>
> | The picture says | What to remember |
> |---|---|
> | the people in the circle are stuck | the blocked set is larger: it also holds everything that waits for the circle |
> | there is one circle | there can be many cycles, and Kahn's algorithm blocks all of them at once |
> | you can see the circle | Kahn only counts; to get a cycle you walk back or use the colour search |
> | removing the clerk's rule fixes it | one rule may fix every cycle, or you may need several; E1 asks for at most one |
> | the first bad rule is not visible from the list alone | it depends on the order of announcement and needs a test per prefix |
> | any search spots a circle | only a search that tells "on the path" from "finished" does |

### Mistakes and misconceptions

> [!watch] Looking only at the start
> The rules are `1 → 2`, `2 → 3` and `3 → 2`. Task 1 is free, so the plan seems possible. But after task 1, the tasks 2 and 3 wait for each other. A source at the beginning proves nothing. Compare at the end: 1 of 3 tasks was taken, so there is a cycle.

> [!watch] Treating every blocked task as part of the cycle
> Tasks that wait for a cycle are blocked but not on it. If a problem asks for the cycle, extract it.

> [!watch] Forgetting self-loops
> The requirement `2 2` says that task 2 waits for itself, so no order exists. If you skip pairs with equal numbers when reading, the program prints an order. Kahn's algorithm needs no special case: the counter of task 2 starts at 1 and never falls. Only do not throw the arrow away.

> [!watch] Two colours in a directed search
> The rules `1 → 2`, `1 → 3`, `2 → 4`, `3 → 4` form a diamond without a cycle. The search reaches 4 through 2, and later again through 3. With only "seen" and "not seen", the second visit looks like a cycle. Only a **grey** task, still on the present path, closes one. Use three colours.

> [!watch] Off-by-one in the prefix search
> The answer is the smallest `k` with a cycle in the first `k` requirements, counted from 1. Binary search on `k` between 1 and `m`.

> [!watch] Changing the counters for good
> There are two separate cycles, 1 with 2 and 3 with 4. One cancelled requirement cannot repair both, so the answer is `NO`. But if you lower the counter of 1 and later that of 3 without restoring the first, both cycles are open, and you print `YES`. Work on a copy in each attempt.

> [!watch] Trusting the finishing list without a test
> The reversed finishing order always contains all tasks, even if there is a cycle. For `1 -> 2` and `2 -> 1` it is `1 2`, and the second arrow is broken. The length of the list tells you nothing here. Test every arrow afterwards, or look for a grey task during the search.

### Check yourself

**1. A hidden cycle.** Tasks 1 to 4 and requirements `1 -> 2`, `2 -> 3`, `3 -> 2`. How many tasks does Kahn take?

<details class="answer">
<summary>Show answer</summary>

Tasks 1 and 4: task 1 has counter 0 and task 4 is isolated. Tasks 2 and 3 are blocked, since each waits for the other.

</details>

**2. Blocked or on the cycle.** In the tiny example, which tasks are blocked and which are on the cycle?

<details class="answer">
<summary>Show answer</summary>

All four are blocked. Only 1, 2 and 3 are on the cycle; task 4 waits for task 3.

</details>

**3. A false alarm.** Arrows `1 -> 2`, `1 -> 3`, `2 -> 4`, `3 -> 4`. A search that only marks tasks as seen reports a cycle. Why?

<details class="answer">
<summary>Show answer</summary>

After finishing 2 and 4, the search reaches 3 and tries `3 -> 4`. Task 4 is seen, so the program claims a cycle. But 4 is black (finished), not grey, and there is no cycle.

</details>

**4. Monotone.** The first 5 rules are contradictory. What about the first 6?

<details class="answer">
<summary>Show answer</summary>

Also contradictory. The cycle of the first 5 rules is still among the first 6, so the answer to "is there a cycle" never goes from yes back to no.

</details>

**5. A self-loop.** A task has the rule `a a`. What does Kahn do with it?

<details class="answer">
<summary>Show answer</summary>

The task has a counter of at least 1 that only the task itself could lower, and it is never taken. It counts as blocked and as a cycle.

</details>

**6. Lowering a counter.** Why does lowering the counter of `v` by one imitate cancelling an arrow into `v`?

<details class="answer">
<summary>Show answer</summary>

`v` is released one decrement early, as if the last arrow into it did not exist. The remaining decrement then makes the counter negative, which never pushes `v` again.

</details>

### Variants and extensions

- **Print the cycle.** Use the three-colour search, or walk along blocked requirements from a blocked task.
- **Why the leftover set matters.** The blocked set is a certificate: it explains exactly which tasks cannot be done.
- **Cancelling several rules.** Finding the fewest rules to cancel is hard in general; do not look for a fast method without limits on the input.
- **Strongly connected groups.** All tasks on common cycles form groups, and the groups themselves form a DAG ([[GR-07]]).
- **Adding rules online.** Rebuild the counters per probe, as in E2, or use a structure designed for incremental cycle detection.
- **Undirected graphs.** A cycle in an undirected graph is found by a union-find or a search that skips the parent ([[GR-03]]).

### What to practise next

- Draw a graph of eight tasks with two separate cycles and list the blocked tasks.
- Change E2 so that it prints the cycle that closes at the first clash.
- Return to [[GR-06.01]] and check that every statement there still holds when you ask the same questions of a graph with a cycle.

### Quick recap

- A topological order exists exactly when the requirements contain no directed cycle.
- Kahn's algorithm reveals a cycle when it takes fewer than `n` tasks; the untaken tasks are blocked, which includes tasks that wait for a cycle.
- A depth-first search with three colours finds an actual cycle: an arrow to a grey task closes one.
- A self-loop is a cycle; a repeated requirement is not.
- The first clash in a list of rules is found by binary search on the prefix, because a cycle never disappears when rules are added.
- Lowering one counter by one tests whether cancelling a single requirement repairs the plan.
