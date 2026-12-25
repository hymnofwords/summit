---
id: GR-06.02
title: "DFS finishing order"
level: L4
hard: false
prereqs: [GR-06.01]
cues: ["DFS finishing order", "topological sort with DFS", "reverse postorder", "finishing times", "enter and exit times", "iterative DFS", "explicit stack", "recursion depth", "stack overflow in DFS", "build order by DFS", "dependency closure", "unique topological order", "Hamiltonian path in a DAG", "adjacent tasks joined by an arrow", "visit prerequisites first", "postorder"]
---

> [!story] The librarian's reading list
> A student wants to read book 7. Its cover says "read books 5 and 6 first". Book 5 says "read book 3 first", and book 3 says "read book 1 first". Book 1 needs nothing, so the student reads it and puts it on the *done shelf*. Then book 3, then book 5. Book 6 asks for book 4, which asks for books 2 and 3. Book 3 is already on the shelf. At the end the shelf holds 1, 3, 5, 2, 4, 6, 7. Read from left to right, it is a valid reading order. The student never counted anything: they only went as deep as the notes asked, and shelved a book when its notes were all done.

That shelf is the **finishing order** of a depth-first search. Section 01 built a valid order by counting. This section builds one by going deep, and then uses it for two new questions: is the order unique, and what must be built for one target?

### The picture: a clock that ticks on every move

> [!picture] Open a book, close a book
> Give the search a clock. It ticks when the search enters a task and when it finishes the task. A task is *finished* when all the tasks it points to are finished.
>
> | In the library | In the program |
> |---|---|
> | opening a book | entering a task (the clock ticks) |
> | following "read this first" deeper | moving along an arrow to an unseen task |
> | closing a book when all its notes are done | finishing the task (the clock ticks) |
> | the done shelf, in the order books were closed | the finishing list |
> | a book already on the shelf | a task that is already finished: skip it |
> | the notes you have not looked at yet | the arrows left to try, kept in `next[u]` |
> | the pile of open books on the desk | the explicit stack |

![The seven tasks with two numbers beside each: the moment the search entered the task and the moment it finished the task. Below, the finishing list 7, 6, 4, 2, 5, 3, 1 and the same list read backwards, 1, 3, 5, 2, 4, 6, 7.](img/dfs.svg)

{{trace: GR-06/dfs.trace.md}}

### The idea in plain words

**Depth-first search.** Start at a task. Look at its arrows one by one. Go along an arrow to a task that has not been seen, and repeat from there. When a task has no arrow left to try, it is finished: write it down and step back to the task that sent you here.

**The key fact.** In an acyclic graph, if there is an arrow `u -> v`, then `v` finishes before `u`. The task `u` cannot be finished while an arrow of it is untried, and the search of `v` is either already over or happens inside the search of `u`.

**The order.** Because of that fact, every arrow points from a later position to an earlier one in the finishing list. So the list *read backwards* has every arrow pointing forwards: it is a topological order.

**Both directions work.** If you walk along the arrows `a -> b` ("`b` comes after `a`"), reverse the finishing list. If you instead walk from a task to its **requirements** (the arrows backwards), the finishing list itself is the order, with requirements first. The second form is the librarian's shelf, and it is what E2 asks for.

**Where to start.** To order the whole graph, try every task as a start in increasing order, and skip those already seen. To order only what one target needs, start once at the target and walk to requirements.

**No recursion.** A recursive search is shorter to write but goes as deep as the longest chain. On a chain of a million tasks that is a million nested calls, which can overflow the stack. The usual fix is an explicit stack, as in the snippet. You keep for each task a counter `next[u]` of the arrows tried so far. Run the table below to see how deep searches go.

**Kahn or DFS?** Kahn's algorithm works by waves and is also easy to adapt to rounds and counting. The depth-first order is natural when you need a plan for one target, when you also need the times of entering and finishing, or when you need to find a cycle (section 04).

### A tiny example by hand

Four tasks with arrows `1 -> 3`, `2 -> 3`, `2 -> 4`. Search from task 1, trying tasks in increasing order.

1. Enter 1. Its only arrow goes to 3. Enter 3. Task 3 has no arrows: finish 3. Back at 1: finish 1.
2. Task 2 is unseen: enter 2. Its first arrow goes to 3, which is already finished: skip it. Its second arrow goes to 4: enter 4, finish 4. Back at 2: finish 2.

The finishing list is `3, 1, 4, 2`. Read backwards: `2, 4, 1, 3`. Check each arrow: `1 -> 3` has 1 in position 3 and 3 in position 4; `2 -> 3` has positions 1 and 4; `2 -> 4` has positions 1 and 2. All point forwards.

This order is different from the `1, 2, 3, 4` of section 01. Both are valid.

### The precise version

**Whole graph.**
1. For `start = 1..n`: if `start` is unseen, mark it seen, and push it on the stack.
2. While the stack is not empty, look at the top `u`. If `u` has an untried arrow `u -> v`, move the pointer `next[u]` forward; if `v` is unseen, mark it and push it.
3. Otherwise, `u` is finished: append it to the finishing list and pop it.
4. At the end, reverse the list.

{{code: GR-06/snippets.cpp region=dfs-order}}

How deep does the stack get? The table below uses graphs of 10^3 to 10^6 tasks. In a single chain the stack holds every task. When the arrows jump forward by one to three steps at random, the deepest path still takes about half of the tasks:

{{code: GR-06/depth.run.md}}

Rules to remember:

1. **Mark a task seen when you push it,** not when you pop it. Otherwise a task can be pushed twice.
2. **Finish a task only when its arrows are used up.** The pointer `next[u]` is what makes this work without recursion.
3. **Reverse for arrows that point forward.** Do not reverse if you walked along requirements.
4. **Start from every unseen task.** One start only reaches what it can reach.
5. **The answer depends on the order of the arrow lists.** Sort them if the statement fixes a rule.
6. **The method assumes there is no cycle.** On a cyclic graph it still prints a list, but the list is not an order; section 04 shows how to detect that.

### Why it works

**In one breath.** A task finishes only after everything it points to has finished, so in the finishing list it stands to the right of all its successors.

**The claim.** In a graph without cycles, for every arrow `u -> v`, task `v` finishes before task `u`.

**The proof.** Look at the moment the search examines the arrow `u -> v`. The task `u` is on the stack at that moment, because only the task at the top looks at its arrows. There are three cases for `v`.
- `v` is already finished. Then it finished before `u`, since `u` is not finished yet.
- `v` is unseen. The search enters `v` now, and `v` is pushed above `u`. A task above `u` on the stack is finished before `u` is popped. So `v` finishes before `u`.
- `v` is on the stack, so it was entered earlier and is not finished. Every task above `v` was entered from the one below it by an arrow, so there is a path of arrows from `v` up to `u`. Together with `u -> v`, this is a cycle. The assumption rules this case out.

In each possible case `v` finishes before `u`.

**Conclusion.** Every arrow goes from a task that finishes later to one that finishes earlier. Read the list backwards and every arrow goes forwards.

**Uniqueness.** There is exactly one valid order if and only if every two neighbours in some valid order are joined by an arrow. Suppose neighbours `x, y` in a valid order have no arrow `x -> y`. Then swapping them breaks no rule: an arrow `y -> x` would contradict the order, and an arrow `x -> y` is absent. So a second order exists. Conversely, if every neighbouring pair is joined by an arrow, the whole list is a chain `o_1 -> o_2 -> ... -> o_n`. Any valid order must put `o_1` before `o_2`, `o_2` before `o_3`, and so on, which fixes the whole list.

**Check on the tiny example.** The order `2, 4, 1, 3` has neighbours `(2, 4)`, `(4, 1)` and `(1, 3)`. The pair `(4, 1)` has no arrow, so `4` and `1` can swap and the order is not unique.

### What it costs

Each task is pushed and popped once, and each arrow is tried once: `O(n + m)` time. The stack and the pointers need `O(n)` memory. The check of neighbouring pairs in the uniqueness test is also `O(n + m)` with a marker array. An explicit stack removes the depth limit of recursion, and a recursive version is fine only when the chains are known to be short.

### Example problem E1: a unique schedule

> **Problem.** A project has `n` tasks and `m` requirements `a b`, meaning `a` must be finished before `b`. The requirements contain no cycle. Print `YES` if there is exactly one order of all tasks that respects every requirement, and `NO` otherwise.
>
> Limits: `1 ≤ n ≤ 2 * 10^5`, `0 ≤ m ≤ 2 * 10^5`. Requirements may repeat.
>
> Example: for the seven tasks of the traces, the answer is `NO`. Tasks 2 and 3 can be swapped.

**Plan.**
1. **Build a valid order** with the depth-first finishing order, reversed.
2. **Check the neighbours.** For each position `i`, test that an arrow goes from the task at `i` to the task at `i + 1`. Use a marker array: mark all successors of the task at `i` with the value `i`, then look at the next task.
3. **Print** `YES` if every pair passed, otherwise `NO`.

{{code: GR-06/unique.teach.cpp region=solve}}

The program was compared with a brute force that counts the permutations of the tasks that respect every requirement and compares the count with 1. The random inputs have 1 to 7 tasks, a hidden random order, arrows between neighbours of that order with a random probability, and up to three extra forward arrows, so both answers are common. The hand-made inputs include one task (YES), two tasks with no requirement (NO), two tasks with one requirement (YES), a chain of three tasks with the shortcut `1 3` added (YES), one task before two others (NO), the seven tasks of the traces (NO), a chain of four with a shortcut (YES), two separate requirements `1 2` and `3 4` (NO), and one requirement given twice (YES).

**Cost.** `O(n + m)`.

**Contest version.**

{{code: GR-06/unique.contest.cpp region=snippet}}

### Example problem E2: a build plan

> **Problem.** A build system has `n` tasks and `m` requirements `a b`, meaning `a` must be built before `b`. The requirements contain no cycle. You are given a target task `t`. Print how many tasks must be built to build `t` (including `t`), and then a build plan that follows this rule: start with `t`, visit the requirements of a task in increasing order of number, and write a task in the plan when all of its requirements are written.
>
> Limits: `1 ≤ n ≤ 2 * 10^5`, `0 ≤ m ≤ 2 * 10^5`, `1 ≤ t ≤ n`.
>
> Example: for the seven tasks of the traces and `t = 7`, the output is the line `7` and then the line `1 3 5 2 4 6 7`. The target 7 needs 5 and 6. The search goes 7, 5, 3, 1 and writes 1, 3, 5. Then it goes 6, 4, 2 and writes 2, 4, 6, 7.

**Plan.**
1. **Collect the requirements** of every task and sort each list.
2. **Run one depth-first search** from `t` with an explicit stack, always taking the next requirement of the task on top.
3. **Write a task** when its list is used up.
4. **Print the number of tasks written, then the plan.**

{{code: GR-06/buildplan.teach.cpp region=solve}}

The program was compared with a brute force that runs a recursive search on an adjacency matrix, trying the requirements of each task from 1 upwards. The random inputs have 1 to 7 tasks, a hidden random order, up to 10 forward arrows, and a random target. The hand-made inputs include one task (the plan is that task), three tasks with no requirement and target 2 (only task 2), the chain `1 -> 2 -> 3` with target 3 (1 2 3), the seven tasks of the traces with targets 7, 4 and 1 (the plan for 4 is 1 2 3 4, and for 1 it is the single task 1), and a task whose two requirements are each given twice.

**Cost.** `O(n + m log m)`, where the `log m` comes from sorting the requirement lists.

**Contest version.**

{{code: GR-06/buildplan.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the reading list stops helping
> The librarian's shelf explains the finishing order. It leaves out some details.
>
> | The picture says | What to remember |
> |---|---|
> | the student reads the shelf left to right | true when you walked along requirements; for forward arrows you read it backwards |
> | a book is on the shelf once | the `seen` mark makes sure each task is written once |
> | the shelf is a plan for one book | starting from every unseen task builds one order for the whole graph |
> | a note can send you in circles | with a cycle, a task can be entered again while open; the plain method does not notice (section 04) |
> | the order is the only right one | the shelf depends on the order of the notes, and other shelves are also correct |
> | the desk can hold any number of open books | the stack is as deep as the longest chain of requirements, so use an explicit stack |

### Mistakes and misconceptions

> [!watch] Marking tasks as seen too late
> If you mark a task only when it is popped, it can be pushed many times, and the running time can grow beyond `O(n + m)`.

> [!watch] Forgetting to reverse
> In the example, the search finishes the tasks in the order `3, 1, 4, 2`. Printed like this, the shoes (3) come before the socks (1): every arrow points backwards. A task finishes only after all that depend on it. Reverse the list, and check one arrow by hand: `2, 4, 1, 3`.

> [!watch] Recursion on long chains
> A chain of 10^5 or 10^6 tasks can overflow the call stack. Use the stack and the pointer array.

> [!watch] Starting from one task only
> With the arrows `1 -> 3` and `2 -> 3`, a search from task 1 finishes 3 and 1. Task 2 is never seen, and the printed list has only two entries. No arrow leads to a source, so nobody can find it from elsewhere. Start a search from **each** task that is still unseen.

> [!watch] Testing uniqueness by counting sources
> The arrows are `1 → 2` and `1 → 3`. There is only one source, so "the order is unique". But `1, 2, 3` and `1, 3, 2` are both valid. Further down, two tasks can be free at the same time. An order is unique only if each pair of **neighbours** in it is joined by an arrow.

> [!watch] Believing the order depends only on the graph
> The finishing order depends on the order of the arrow lists and of the start tasks. If a statement fixes the rule, sort the lists to match it.

> [!watch] Writing tasks down on entering
> Arrows `1 -> 2`, `1 -> 3` and `3 -> 2`. If you write each task down when you enter it, you get `1 2 3`, and the arrow `3 -> 2` points backwards. On leaving, you get `2 3 1`, which reversed is `1 3 2`, a valid order. The line that writes stands **after** the loop over the arrows.

### Check yourself

**1. The key fact.** An arrow `u -> v` and no cycle. Which task finishes first?

<details class="answer">
<summary>Show answer</summary>

Task `v`. The search of `u` cannot finish while the arrow to `v` is untried, and `v` is finished either before `u` was entered or inside the search of `u`.

</details>

**2. The tiny graph.** Arrows `1 -> 2` and `1 -> 3`. Searching from 1 in increasing order, what is the finishing list, and what is the order?

<details class="answer">
<summary>Show answer</summary>

Finishing list `2, 3, 1`; the order is `1, 3, 2`. Both `1 -> 2` and `1 -> 3` point forwards in it.

</details>

**3. Walking requirements.** Arrows `1 -> 2` and `2 -> 3`. You search from 3 along the requirements. What is the list, and do you reverse it?

<details class="answer">
<summary>Show answer</summary>

From 3 you go to 2, then to 1. The list is `1, 2, 3` and you do not reverse it: requirements finish first.

</details>

**4. Uniqueness.** A valid order is `1, 2, 3` and the only arrows are `1 -> 2` and `1 -> 3`. Unique?

<details class="answer">
<summary>Show answer</summary>

No. The neighbours 2 and 3 have no arrow between them, so `1, 3, 2` is also valid.

</details>

**5. The depth.** What is the deepest stack on a graph that is one chain of `n` tasks?

<details class="answer">
<summary>Show answer</summary>

`n` tasks, when the search starts at the head of the chain. A recursive version would need `n` nested calls.

</details>

**6. The cost.** Why does every arrow cost O(1) in the search?

<details class="answer">
<summary>Show answer</summary>

The pointer `next[u]` moves forward over an arrow once. An arrow is tried only while its tail is on top of the stack, and a task is on the stack only once.

</details>

### Variants and extensions

- **Both directions.** Walk along requirements to get the plan directly, or along forward arrows and reverse the list.
- **Entering times.** The enter and finish numbers give an interval for each task; nested intervals mean "reachable from".
- **Counting orders.** The number of topological orders of a small graph can be found with a table over subsets of tasks; there is no fast general method.
- **Longest chain.** A depth-first search with a table of results per task gives the longest chain ([[GR-06.03]]).
- **Cycle detection.** A third colour for "on the stack" finds cycles ([[GR-06.04]]).
- **Component structure.** Finishing times are the first step of the algorithm for strongly connected components in a general directed graph.

### What to practise next

- Run the search by hand on the seven tasks of the traces with the arrow lists in decreasing order, and compare the order with the one in the trace.
- Change E1 to print the first pair of neighbours that could swap.
- Continue with [[GR-06.03]]: dynamic programming over the order.

### Quick recap

- A depth-first search finishes a task when all tasks after it are finished.
- In a graph without cycles, every arrow points from a later finish to an earlier one, so the finishing list read backwards is a valid order.
- Walking along requirements instead gives the plan directly, requirements first.
- Use an explicit stack and a pointer per task so deep chains do not overflow.
- The order is unique exactly when every pair of neighbours is joined by an arrow.
- The cost is `O(n + m)`.
