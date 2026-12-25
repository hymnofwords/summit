---
id: GR-06.01
title: "Kahn's algorithm (in-degrees)"
level: L4
hard: false
prereqs: [LNG-18]
cues: ["Kahn's algorithm", "topological order", "topological sort", "in-degree", "in-degree counters", "directed acyclic graph", "DAG", "task dependencies", "prerequisites", "course prerequisites", "build order", "queue of ready tasks", "process the sources first", "waves", "rounds of parallel work", "levels of a DAG", "layers of a DAG", "longest chain of requirements", "peak number of tasks at once", "parallel schedule"]
---

> [!story] Socks before shoes
> You are getting dressed. The shoes need socks first. The belt needs trousers first, and so do the shoes if you tuck in the laces. Nobody writes the whole morning in order. Instead, every item sits on a card, and each card says what it still needs. You pick any card with nothing left to wait for, do it, and cross it off every other card that was waiting for it. You repeat until the pile is empty. Nobody ever has to think about the order as a whole.

That card game is **Kahn's algorithm**. It turns a set of "this before that" rules into a valid order, and it does so by counting. This section gives the algorithm, the rounds version, and a proof. Section 02 builds the same order with a depth-first search. Section 03 uses the order to do dynamic programming. Section 04 asks what happens when the rules contradict each other.

### The picture: cards with counters

> [!picture] Cards that count what they still need
> Every task is a card. Every rule "`a` before `b`" is a note on card `b` that says "needs `a`". The number of notes on a card that are still unmet is its **counter**. A card with counter 0 is ready.
>
> | In the dressing story | In the program |
> |---|---|
> | a card for each item | task `v`, numbered 1 to `n` |
> | "shoes need socks first" | an arrow `a -> b`: `a` must come before `b` |
> | the number of unmet notes on a card | `waiting[v]`, the in-degree of `v` |
> | the pile of cards that can be done now | the queue of tasks with counter 0 |
> | doing a task and crossing it off other cards | taking `u` and lowering `waiting[v]` for every `v` after `u` |
> | the order in which you did things | the topological order |
> | two notes on one card from the same item | two parallel arrows: each one counts once |

![Seven tasks with arrows between them. Each task has a small counter: task one has 0, tasks two and three have 1, task four has 2, task five has 1, tasks six and seven have 2. Task one stands in the queue strip below the picture.](img/kahn.svg)

{{trace: GR-06/kahn.trace.md}}

### The idea in plain words

**The rules.** A *requirement* is an arrow `a -> b` and means "task `a` must be finished before task `b` starts". All the arrows together form a directed graph. A **topological order** is a list of all the tasks in which every arrow points forwards: for each `a -> b`, task `a` stands earlier in the list than `b`.

**Not unique.** In the dressing story, socks and trousers can go on in either order. A graph usually has many topological orders. Some problems accept any of them; others fix a tie-breaking rule in the statement. Read that part carefully.

**Counters.** For each task, count the arrows that point **into** it. This number is the **in-degree**. It says how many requirements the task is still waiting for. At the start, a task with in-degree 0 needs nothing, so it is ready.

**The loop.** Keep a queue of ready tasks. Take one, put it at the end of the answer list, and imagine it done. For every arrow `u -> v` that leaves it, lower the counter of `v` by one. If that counter hits 0, the last requirement of `v` has been met a moment ago, so `v` joins the queue. Stop when the queue is empty.

**What the loop proves.** If every task was taken, the answer list is a topological order. If some tasks were never taken, the rules contain a cycle (section 04). So the same loop builds the order and checks that one exists.

**Rounds.** You can run the loop in rounds. In round 1, take every task that has counter 0. After that round, collect every task whose counter has dropped to 0 as a result. They form round 2. Repeat. The number of rounds is the length of the longest chain of requirements, counted in tasks. The size of the biggest round is the largest number of tasks that could run at the same time if work were unlimited. Both numbers are useful in contests, and we use them in E2.

**Why a queue?** Any container would work. A queue is the usual choice because it is cheap and simple. A stack gives another valid order. A priority queue lets you choose which ready task goes first by a rule you set, which matters when a problem asks for a particular order. The correctness argument below does not depend on the container.

### A tiny example by hand

Four tasks: 1 is socks, 2 is trousers, 3 is shoes, 4 is belt. The arrows are `1 -> 3`, `2 -> 3` and `2 -> 4`.

**Counters.** Task 1: 0. Task 2: 0. Task 3: 2 (needs 1 and 2). Task 4: 1 (needs 2). The queue holds 1 and 2.

1. Take 1. Its only arrow goes to 3, so the counter of 3 falls from 2 to 1. Nothing joins the queue.
2. Take 2. Its arrows go to 3 and 4. The counter of 3 falls to 0, and the counter of 4 falls to 0. Both join the queue.
3. Take 3. It has no arrows. Take 4. It has no arrows.

The order is `1, 2, 3, 4`. In rounds: round 1 is `{1, 2}`, round 2 is `{3, 4}`. There are 2 rounds, and the widest round has 2 tasks.

### The precise version

**Input.** `n` tasks, numbered 1 to `n`, and a list of arrows `a -> b`. Repeated arrows and arrows from a task to itself are allowed in the input; they behave correctly if you treat each arrow separately.

**Steps.**
1. Build `after[u]`, the list of tasks that wait for `u`. Build `waiting[v]`, the number of arrows pointing into `v`.
2. Put every task with `waiting[v] == 0` into the queue.
3. While the queue is not empty: take the front `u`; append it to the order; for every `v` in `after[u]` do `--waiting[v]`, and if the counter is now 0, push `v`.
4. If the order has `n` tasks, it is a topological order. Otherwise there is a cycle.

{{code: GR-06/snippets.cpp region=kahn}}

The same loop in rounds:

{{code: GR-06/snippets.cpp region=waves}}

Here are the rounds for a graph with seven tasks. Every arrow leads into a later round, and a task waits only for its slowest requirement. Task 7 needs 5 and 6, so it comes one round after 6.

![Seven tasks in five rounds; each task stands one round after its latest requirement.](img/waves.svg)

How wide do rounds get in practice? The table below draws random acyclic graphs of 2000 tasks and reports the number of rounds and the size of the widest round as the number of requirements grows:

{{code: GR-06/waves.run.md}}

Rules to remember:

1. **Count arrows, not neighbours.** Two arrows from `a` to `b` add 2 to `waiting[b]`, and taking `a` removes 2.
2. **Seed the queue with every task whose counter is 0.** Do not seed it only with task 1.
3. **Push a task exactly when its counter becomes 0.** It can happen only once, so no task enters the queue twice.
4. **The queue can be the answer.** A vector with a moving index, as in the snippet, holds the order and works as the queue.
5. **Compare the size with** `n`. The result is a full order only if it has `n` tasks.
6. **Copy the counters when you need them again.** The loop destroys them.

### Why it works

**In one breath.** A task is taken only after all its requirements were taken, and if some task is never taken, the untaken tasks must contain a cycle.

**The order is valid.** Take any arrow `a -> b`. Task `b` joins the queue when its counter reaches 0. That counter included the arrow `a -> b`, and the arrow is removed only when `a` is taken. So `b` is queued after `a` was taken, and `b` is taken after `a`. In the answer list `a` stands before `b`.

**Nothing is lost when there is no cycle.** Suppose the graph has no cycle, but some tasks are never taken. Call that set `U`. At the end of the run, every task in `U` has a counter above 0. Each unit of that counter is an arrow from a task that was never taken, because the arrows from taken tasks were all removed. So every task in `U` has a predecessor in `U`. Start at any task of `U`, step to a predecessor in `U`, and step again. The set is finite, so the walk must repeat a task, and the repeated part is a cycle. That contradicts the assumption, so `U` is empty.

**Rounds.** Say the round of a task is 1 plus the largest round among its requirements (and 1 if it has none). A task is released in round `r + 1` exactly when its last requirement is taken in round `r`. By induction on the round number, the round of a task in the loop is the number defined above, and this number is the length of the longest chain of requirements that ends at the task.

**Check on the tiny example.** Task 3 needs 1 and 2, which are in round 1, so 3 is in round 2. Task 4 needs 2 only, so it is also in round 2. The longest chain has two tasks (for instance 2 then 4), which matches the 2 rounds.

### What it costs

Building `after` and `waiting` reads each arrow once: `O(m)`. The loop takes each task once and touches each arrow once: `O(n + m)` in total. Memory is `O(n + m)`. All counters fit in a 32-bit integer. The queue never holds more than `n` tasks. The running time does not depend on how the arrows are ordered in the input.

### Example problem E1: tasks that can ever be done

> **Problem.** A factory has `n` tasks and `m` requirements `a b`, meaning task `a` must be finished before task `b` can start. Some requirements may contradict each other, so not every task can necessarily be done. A task can be done once all of its requirements are done. Print the number of tasks that can be finished.
>
> Limits: `1 ≤ n ≤ 2 * 10^5`, `0 ≤ m ≤ 2 * 10^5`. A requirement may join a task to itself, and the same requirement may appear several times.
>
> Example: for the seven tasks of the traces with the extra requirement `6 3`, the answer is `2`. Only tasks 1 and 2 can be done. Task 3 waits for task 6, which waits for task 4, which waits for task 3.

**Plan.**
1. **Count the arrows** into every task.
2. **Run the loop.** Start with the tasks that have counter 0.
3. **Count how many tasks were taken.** A task is taken exactly when it can be finished.
4. **Print that count.**

{{code: GR-06/completable.teach.cpp region=solve}}

The program was compared with a brute force that keeps marking a task as finished when all its requirements are finished, until nothing changes. The random inputs have 1 to 7 tasks and 0 to 10 requirements, drawn uniformly, so self-loops and repeated requirements occur often. The hand-made inputs include one task with no requirement (1), one task that must precede itself (0), two tasks that need each other (0), three tasks where the requirement `1 2` is given twice and `2 3` once (3), a cycle of three tasks (0), the seven tasks of the traces (7), and the same seven tasks with the extra requirement `6 3` (2).

**Cost.** `O(n + m)`.

**Contest version.**

{{code: GR-06/completable.contest.cpp region=snippet}}

### Example problem E2: the peak crew

> **Problem.** A project has `n` tasks and `m` requirements `a b`, meaning `a` must be finished before `b`. The requirements contain no cycle. Work goes in rounds. In round 1 every task with no requirement is done. In each later round, every task whose requirements were all done in earlier rounds is done. Each task takes one round, and any number of tasks can run in the same round. Print the largest number of tasks in one round, which is the size of the crew you need.
>
> Limits: `1 ≤ n ≤ 2 * 10^5`, `0 ≤ m ≤ 2 * 10^5`. Requirements may repeat.
>
> Example: for the seven tasks of the traces the answer is `2`. The rounds are `{1}`, `{2, 3}`, `{4, 5}`, `{6}`, `{7}`.

**Plan.**
1. **Count the arrows** into every task.
2. **Start the first round** with the tasks of counter 0.
3. **For each round** record its size. Lower the counters of the tasks after each member, and collect the tasks that reach 0. They are the next round.
4. **Print the largest size.**

{{code: GR-06/crew.teach.cpp region=solve}}

The program was compared with a brute force that finds the round of every task by repeating "round of `b` is at least round of `a` plus one" for every arrow, `n` times, and counts the tasks per round. The random inputs are acyclic: 1 to 7 tasks, a hidden random order, and 0 to 10 arrows that always point from an earlier task to a later one in that order, with repeats allowed. The hand-made inputs include one task (1), three tasks with no requirements (3), two tasks with one requirement (1), a chain of four tasks (1), one task that must precede three others (3), one requirement given three times (1), the seven tasks of the traces (2) and five tasks where tasks 1 and 2 must both precede tasks 3, 4 and 5 (3).

**Cost.** `O(n + m)`.

**Contest version.**

{{code: GR-06/crew.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the cards stop helping
> The dressing story explains the loop. It leaves out some details.
>
> | The picture says | What to remember |
> |---|---|
> | you can see the whole pile | the program sees only counters; it never looks for a cycle directly |
> | each note is a different item | arrows can repeat, and each copy counts, which is why counters count arrows |
> | there is one right way to dress | many orders are valid; the container decides which one you get |
> | every task takes the same time | rounds assume one unit each; real durations need the dynamic programming of [[GR-06.03]] |
> | a card never needs itself | an arrow from a task to itself is legal input, and the task can then never be taken |
> | the rounds are independent | a task released in round `r + 1` waited for a task of round `r`, so rounds form a chain |

### Mistakes and misconceptions

> [!watch] Counting distinct neighbours
> If the input repeats an arrow, `waiting[b]` must grow once per copy. A program that deduplicates only on the counting side, but not on the lowering side, ends with a counter that never reaches 0.

> [!watch] Seeding the queue with task 1 only
> Socks (1) and trousers (2) both have the counter 0. If only task 1 is queued, it lowers the counter of the shoes to 1, and the queue is empty. One of four tasks is taken, and the program reports a cycle that does not exist. Loop over all tasks, and queue **every** one with the counter 0.

> [!watch] Expecting one fixed answer
> For the four tasks of the example, `1, 2, 3, 4` and `2, 4, 1, 3` are both valid. You compare your output with the sample, see a difference, and look for an error that is not there. Check instead whether each arrow points forwards. If the statement demands a tie rule, such as "smallest first", use a priority queue.

> [!watch] Reversing the arrow
> An arrow `a -> b` puts the counter on `b`. If you build the counters on `a` instead, you get the reverse order, which is correct for the reversed arrows only.

> [!watch] Pushing a task twice
> Push only when the counter becomes exactly 0. A test like `<= 0` or a second push at the start can duplicate a task.

> [!watch] Reusing destroyed counters
> The first run orders the four tasks correctly. The second run, on the same counters, starts with 0 everywhere. All four tasks are queued at once, and no arrow is respected any more. A cycle would not be found either. Kahn's loop uses the counters up. Copy the array before each run, or count the arrows again.

> [!watch] Using a plain queue when the smallest list is asked for
> Three tasks and the arrow `1 -> 2`. The queue begins with 1 and 3, then 2 is added behind them: `1 3 2`. The smallest order is `1 2 3`. When the statement asks for the smallest list, always take the smallest free task, with a priority queue.

### Check yourself

**1. The counters.** Four tasks with arrows `1 -> 2`, `1 -> 3`, `2 -> 4`, `3 -> 4`. What are the starting counters?

<details class="answer">
<summary>Show answer</summary>

Task 1 has 0, tasks 2 and 3 have 1, and task 4 has 2.

</details>

**2. The first step.** For the same graph, what is in the queue after task 1 is taken?

<details class="answer">
<summary>Show answer</summary>

Tasks 2 and 3. Both counters dropped from 1 to 0 when task 1 was taken. Task 4 still has counter 2.

</details>

**3. Repeated arrows.** The arrow `1 -> 2` appears twice. What is the counter of task 2, and when does it reach 0?

<details class="answer">
<summary>Show answer</summary>

It is 2. Taking task 1 walks through both copies in `after[1]` and lowers the counter twice, so it reaches 0 at that moment.

</details>

**4. Rounds.** How many rounds does the graph of question 1 have, and how wide is the widest?

<details class="answer">
<summary>Show answer</summary>

Three rounds: `{1}`, `{2, 3}`, `{4}`. The widest round holds 2 tasks.

</details>

**5. The cost.** Why does the loop touch each arrow only once?

<details class="answer">
<summary>Show answer</summary>

An arrow `u -> v` is looked at when `u` is taken, and a task is taken only once. So each arrow causes exactly one decrement.

</details>

**6. A warning sign.** At the start, every task has a counter of at least 1. What does that tell you?

<details class="answer">
<summary>Show answer</summary>

The queue is empty from the beginning, so nothing can be taken. There must be a cycle: following arrows backwards from any task never ends. Section 04 explains this fully.

</details>

### Example problem E3: the smallest order, and the smallest labels

Two tasks sound alike and need different programs.

**The order that is smallest in the dictionary.** Among all valid orders, print the one whose first task is as small as possible, then the second, and so on. Replace the queue by a priority queue that hands out the smallest ready task. The first place can only go to a ready task, so the smallest ready one is the best choice, and the same argument repeats. The cost is `O((n + m) log n)`.

**The smallest labels.** Now give each task a label from 1 to `n`, along the arrows, so that task 0 gets the smallest possible label, then task 1, and so on. The first program is wrong here. Take three tasks and the single arrow `2 -> 0`. The smallest order is `1 2 0`, which gives task 0 the label 3. But the order `2 0 1` gives it the label 2.

The way out is to work from the end. Hand out the **largest** label first, and give it to the largest task that nobody still waits for. So big numbers go to big tasks, and small tasks are kept for the small labels.

{{code: GR-06/tidy.main.cpp region=labels}}

Here `in[v]` lists the tasks before `v`, and `out[v]` counts the tasks after it. For the example: tasks 0 and 1 have nobody after them. Task 1 gets the label 3. Then 0 gets 2, and 2 gets 1 ✓.

### Variants and extensions

- **Other containers.** A stack gives another valid order. A priority queue lets you pick the next ready task by a rule.
- **Reverse order.** Build counters from the out-degree on the reversed graph to take tasks last-first.
- **Longest chain and peak width.** The number of rounds and the widest round are order-independent facts about the graph.
- **Limited workers.** With at most `c` tasks per round, repeatedly take the `c` best ready tasks; this is a simulation, not a shortcut.
- **Checking a given order.** Store the position of each task and test every arrow in `O(n + m)`.
- **Depth-first alternative.** Section [[GR-06.02]] builds an order without counters.

### What to practise next

- Run the loop by hand on a graph of your own with eight tasks and write the counters after each step.
- Change E2 to print the number of rounds instead, and check that it equals the longest chain.
- Continue with [[GR-06.02]]: the same order from a depth-first search.

### Quick recap

- A requirement `a -> b` means `a` comes before `b`; a topological order respects every requirement.
- Kahn's algorithm keeps a counter of unmet requirements for each task and a queue of tasks with counter 0.
- Taking a task lowers the counters after it; a counter that reaches 0 puts its task in the queue.
- If all `n` tasks were taken, the list is a valid order; otherwise the requirements contain a cycle.
- The rounds version gives the longest chain (number of rounds) and the peak width (largest round).
- The cost is `O(n + m)`, and repeated arrows count once each.
