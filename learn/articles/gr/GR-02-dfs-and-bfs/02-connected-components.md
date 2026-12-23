---
id: GR-02.02
title: "Connected components"
level: L3
hard: false
prereqs: [GR-02.01]
cues: ["connected components", "groups of nodes", "label each node with its group", "one search per group", "count the groups", "size of each component", "same component queries", "is the graph connected", "isolated nodes", "components of a random graph", "giant component", "scan all nodes and start a search from each unseen one", "component id array", "friend groups", "connected means one search reaches everything"]
---

> [!story] The islands and the ferries
> An archipelago has dozens of docks, and ferries run between some pairs of them. The harbour master wants to know which docks belong together: two docks belong together if you can get from one to the other by ferry, possibly changing boats on the way. She stands at dock 1 and has a clerk follow every ferry from dock to dock, chalking each dock with the number 1. Then she walks along the quay to the first dock with no chalk, starts a second clerk there, and chalks 2. She goes on to the next unchalked dock for a third clerk, and so on until every dock has a number. Docks with the same number form one island group: ferries run within it, and no ferry joins two groups. That is the whole method for finding connected components.

In an undirected graph, a **connected component** (or a *group*) is a maximal set of nodes in which any two can reach each other. Every node is in exactly one component. Finding them is the first thing to do with a graph you know nothing about: how many parts does it have, how big is each, and are these two nodes in the same part? The answer is a loop over the nodes that starts one search from each node that has not been reached yet.

### The picture: islands and ferries

> [!picture] Docks, ferries and numbered groups
> The scan along the quay decides where a search starts. The search decides which docks get the number.
>
> | On the archipelago | In the program |
> |---|---|
> | a dock | a node |
> | a ferry line | an edge |
> | the clerk who follows ferries from dock to dock | one depth-first or breadth-first search ([[GR-02.01]]) |
> | the number chalked on a dock | `label[v]`, the component of `v` |
> | walking along the quay | the loop `for s = 1..n` |
> | "no chalk yet" | `label[s] == 0` |
> | starting a new clerk | `label[s] = ++count;` and a new search |
> | an island group | a connected component |
> | a dock with no ferry | an isolated node: a component of size 1 |

![Three islands with docks: group 1 holds nodes one, two, three in a line, group 2 holds four and five, group 3 holds six, seven and eight in a triangle.](img/islands.svg)

The trace runs the scan on eight docks and six ferry lines. Each row is one stop of the harbour master on the quay.

{{trace: GR-02/comps.trace.md}}

Rows 2, 3, 5, 7 and 8 start no search: the dock already has a number from an earlier clerk. Only three docks, 1, 4 and 6, start a search, and that is the number of groups. At the end two docks are in the same group exactly when their labels are equal.

### The idea in plain words

**The loop.** For `s` from 1 to `n`, if `s` has no label yet, give it a new label and search from it, giving every node found the same label. A search finds exactly the nodes reachable from `s` ([[GR-02.01]]), and in an undirected graph those are the nodes in the component of `s`.

**One search per component.** The number of times the loop starts a search is the number of components. Each search costs the size of its component plus the edges inside it, so together the searches cost `O(n + m)`, the same as one search over the whole graph.

**What you can read from the labels.**

- *The number of groups* is the final value of `count`.
- *The size of each group* is the number of nodes with that label; count them while searching, or in a second array.
- *Same group?* is the test `label[a] == label[b]`, answered in constant time after one pass.
- *Is the graph connected?* It is, exactly when `count == 1`, or when one search from node 1 reaches all `n` nodes.
- A group of size 1 has no edge to a different node. If self-loops are allowed, it can still have loops; reserve “isolated” for a vertex of degree zero.

**Search method.** Depth-first or breadth-first both work, with a stack or a queue. The stack form avoids deep recursion, so it is the safe choice for a graph that can be a long chain.

**Edges that arrive over time.** If the question is "after each new edge, are `a` and `b` joined?", labelling again after every edge costs too much. A **disjoint-set union** (union–find) handles it in almost constant time per edge, and it is the subject of [[DS-06]]. When all the edges are known in advance, one pass of labelling is simpler and enough.

**Directed graphs are different.** In a directed graph "reachable" is not symmetric: `a` may reach `b` without `b` reaching `a`. The groups where everyone reaches everyone are the *strongly connected components* of [[GR-07]]. Everything in this article is for undirected graphs.

### A tiny example by hand

Eight nodes and the roads `1-2`, `2-3`, `4-5`, `6-7`, `7-8`, `8-6`.

- Scan `s = 1`: no label. New label 1; the search finds 2 (from 1) and 3 (from 2). Labels: `1 1 1 . . . . .`.
- Scan `s = 2`, `s = 3`: both already labelled; skip.
- Scan `s = 4`: no label. New label 2; the search finds 5. Skip `s = 5`.
- Scan `s = 6`: no label. New label 3; the search finds 7 and 8. Skip 7 and 8.
- Three groups, of sizes 3, 2, 3. The question "are 3 and 6 in the same group?" compares labels 1 and 3: no.

### The precise version

The labelling with an explicit stack. It returns the labels and the number of groups.

{{code: GR-02/snippets.cpp region=components}}

Rules to remember:

1. **Label 0 means "not found yet",** so the first group gets label 1. A label of `-1` or `0` for "unseen" must differ from every real label.
2. **Give the label when you push,** not when you pop, so no node is pushed twice.
3. **Start the scan at 1 and cover all** `n` **nodes.** A missing node is a missing component.
4. **Keep the sizes** if you will need them: a counter that grows while the search runs is enough.
5. **Make the lists symmetric:** every undirected edge goes into both lists ([[GR-01.02]]).
6. **Clear the labels** for every test case.

### Why it works

**In one breath.** A search from `s` labels exactly the component of `s`, and the scan guarantees that every node ends up in the component of some node where a search was started.

**The full argument.** We prove two facts.

*Each search labels exactly one whole component.* Let `s` start a search with label `k`. By the argument for depth-first search ([[GR-02.01]]), the search reaches exactly the nodes reachable from `s` that were not labelled yet. In an undirected graph, the nodes reachable from `s` are exactly its component `C(s)`. We claim that no node of `C(s)` was labelled before this search. Suppose some node `x` in `C(s)` was labelled by an earlier search started at `s'`. That search labelled the whole component of `s'`, and `x` is in it, so `C(s') = C(x) = C(s)`. But then `s` was in `C(s')` and was labelled by that earlier search, and a search at `s` would not have been started: a contradiction. So the new search labels all of `C(s)`, and only `C(s)`.

*Every node gets a label.* The loop visits every `s`; a node that is unlabelled when the loop reaches it starts a search and gets labelled, so after the loop no node is unlabelled.

*Counting.* Each component has exactly one search start (the first of its nodes the scan meets), so the number of searches is the number of components.

*Same label if and only if same component.* Two nodes got the same label if and only if they were reached by the same search, which means they are in the same component.

**Check on the tiny example.** The scan starts searches at 1, 4 and 6: three components. The labels are `1 1 1 2 2 3 3 3`, and nodes 6 and 8 share the label 3, as they share the triangle.

### What it costs

`O(n + m)` for the whole labelling, `O(1)` to answer "same group?" afterwards. The table below shows what the groups of a *random* graph look like: 100,000 nodes and a growing number of random roads. It counts groups with the loop above.

{{code: GR-02/giant.run.md}}

With 20,000 roads there are 80,000 groups and the largest has only 16 nodes: most nodes are alone. Around 50,000 roads, half a road per node, something changes. The largest group jumps to 1,652 nodes, and at 60,000 roads it holds almost a third of all nodes (31,394). With 300,000 roads the graph has 286 groups, and one of them holds 99,714 of the 100,000 nodes. This sample illustrates the giant-component transition in a uniformly random graph, near average degree one. Arbitrary input graphs need not behave this way: a path on a small subset and many isolated nodes can have a very different component profile. This is why the largest group is an interesting quantity, and why the number of groups alone says little about their sizes.

### Example problem E1: friend groups

> **Problem.** `n` people and `m` friendships `a b` (loops and repeated pairs may appear). A *group* is a set of people who are all connected by chains of friends. Print the size of the largest group and the number of people who are alone (their group has only themselves).
>
> Limits: `1 <= n <= 10^5`, `0 <= m <= 2 · 10^5`.
>
> Sample input: `9 6` and the friendships `1 2`, `2 3`, `4 5`, `6 7`, `7 8`, `8 6`. Sample output: `3 1`.

The groups are `{1, 2, 3}`, `{4, 5}`, `{6, 7, 8}` and `{9}`. The largest has 3 members, and one person (9) is alone.

**Plan.**
1. **Scan** the people. An unlabelled person starts a search.
2. **Size.** The search returns the number of nodes it found. Keep the largest, and count how many searches returned 1.

{{code: GR-02/groups.teach.cpp region=solve}}

The program was compared with a brute-force program that builds the table of who can reach whom with the triple loop of [[GR-01.03]] and then counts, for every person, the people in their row. The random inputs have 1 to 10 people and up to 11 friendships, with loops and repeated pairs. The hand-made inputs include one person with no friend or with a loop, two friends, four people with no friendship, a triangle with a loop on a fourth person and a fifth person alone, a chain of 14, three separate pairs, and a star on eight people.

**Cost.** `O(n + m)`.

**Contest version.** A breadth-first search per group, with a queue whose final size is the size of the group.

{{code: GR-02/groups.contest.cpp region=snippet}}

### Example problem E2: same group or not

> **Problem.** The same friendships, followed by `q` questions `a b`. For each, print `YES` if `a` and `b` are in the same group and `NO` otherwise.
>
> Limits: `1 <= n <= 10^5`, `0 <= m <= 2 · 10^5`, `1 <= q <= 2 · 10^5`.
>
> Sample input: `9 6 3`, the six friendships above, then the questions `1 3`, `4 6`, `9 9`. Sample output: `YES`, `NO`, `YES`.

Nodes 1 and 3 are in group 1. Nodes 4 and 6 are in groups 2 and 3. A person is always in the same group as themselves.

**Plan.**
1. **Label once** with the scan, using any search.
2. **Answer** each question by comparing two labels. No search is run per question.

{{code: GR-02/samegroup.teach.cpp region=solve}}

The program was compared with a brute-force program that fills the who-can-reach-whom table and reads one cell per question. The random inputs have 1 to 10 people, up to 9 friendships and 1 to 8 questions. The hand-made inputs include one person asking about themselves, two people with no friendship, three people with a repeated edge written both ways, a four-chain with questions in both directions, five people in two pairs, and a chain of 14 asked about its two ends.

**Cost.** `O(n + m + q)`.

**Contest version.** A queue instead of recursion, and the same comparison per question.

{{code: GR-02/samegroup.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] A harbour master can see the whole map
> She knows which docks exist. A program must be told, and it can be wrong in more ways.
>
> | The harbour says | The program must also handle |
> |---|---|
> | ferries run both ways | the lists must contain both directions; a missing reverse edge splits a group in two |
> | a dock appears on the map | a node that appears in no edge still needs a label: loop over `1..n`, not over the edges |
> | the number on a dock stays | for the next test case the labels must be reset |
> | groups never change | if edges arrive during the run, relabelling each time is too slow: use union–find ([[DS-06]]) |
> | one kind of ferry | with arrows (a directed graph) the picture changes: use [[GR-07]] |

### Mistakes and misconceptions

> [!watch] Looping over the edges instead of the nodes
> A node with no edge is never visited if the loop runs over edges. It is a group of its own and must be counted. Loop over `1..n`.

> [!watch] A missing reverse edge
> With only `adj[a].push_back(b)` the search follows arrows, not friendships, and the groups come out too small and depend on the direction of the input lines.

> [!watch] The label zero
> If `label` starts at 0 and the first group is also numbered 0, the first group never looks labelled and is searched again. Start the group numbers at 1.

> [!watch] Labels left over from the last test
> In test 1, node 3 got the label 2. In test 2 it counts as visited, no search starts there, and one group is missing. Fill the first `n + 1` entries with 0 at the beginning of each test.

> [!watch] Running a search per question
> Answering `q` questions with a fresh search each is `O(q · (n + m))`. Label once, compare labels.

> [!watch] Counting the groups as "searches minus one" or "edges"
> The number of groups is the number of searches started, not the number of edges and not `n - m` unless the graph has no cycle (an undirected forest has `n - m` components; with cycles, `n - m` undercounts by the number of independent extra edges).

> [!watch] Comparing labels of nodes that were never visited
> You label only the group of node 1, and then ask whether 5 and 6 are together. Both have the label 0, so you answer "yes", although nobody has looked at them. Start a search from **every** node without a label before you answer the first question.

**Why does the outer loop matter?** Try four docks with just one ferry, between 2 and 3. Starting only at dock 1 finds no ferry. Starting only at the ends of ferries misses both isolated docks. Scan all four docks instead. Dock 1 gets label 1, docks 2 and 3 share label 2, and dock 4 gets label 3. The scan starts three searches even though the input lists only one edge.

### Check yourself

**1. Count.** An undirected graph has 7 nodes and the edges `1-2`, `2-3`, `1-3`, `4-5`. How many components, and what are their sizes?

<details class="answer">
<summary>Show answer</summary>

Four: `{1, 2, 3}` (size 3), `{4, 5}` (size 2), `{6}` and `{7}` (size 1 each). The triangle has a cycle, so counting `n - m = 3` would be wrong.

</details>

**2. Forest.** A graph with no cycle has 10 nodes and 6 edges. How many components?

<details class="answer">
<summary>Show answer</summary>

`10 - 6 = 4`. In a forest every edge joins two different components, so each edge lowers the count by one, from 10 singletons to `10 - 6`. This works only without cycles.

</details>

**3. Connected?** How can one search tell you whether a graph is connected?

<details class="answer">
<summary>Show answer</summary>

Search from node 1 and count the nodes entered. The graph is connected exactly when the count is `n`, because the search finds the whole component of node 1.

</details>

**4. Cost.** The scan starts 5,000 searches in a graph with `n = 10^5` and `m = 2 · 10^5`. What is the total cost?

<details class="answer">
<summary>Show answer</summary>

`O(n + m)`, about `10^5 + 4 · 10^5` basic steps. The number of searches does not matter, because each node is entered by exactly one search and each list is read once.

</details>

**5. Queries.** `q = 2 · 10^5` questions "same group?" on a graph with `10^5` nodes and `2 · 10^5` edges. What is the cheapest correct approach?

<details class="answer">
<summary>Show answer</summary>

Label the groups once in `O(n + m)`, then answer each question with one comparison of two labels. The total is `O(n + m + q)`.

</details>

**6. Spot the bug.** The scan is `for (int s = 1; s <= n; ++s) if (!label[s]) { count++; dfs(s); }` and `dfs` sets `label[v] = 1` for every node it enters. What goes wrong when you ask whether two nodes are in the same group?

<details class="answer">
<summary>Show answer</summary>

Every node gets the label 1, so every pair of nodes looks like it is in the same group. The search must write the group's own number, `count`, as the label.

</details>

### Variants and extensions

- **Sizes and the sorted list of sizes** are one counter per search, and a sort at the end.
- **Components of a grid** are flood fills ([[GR-02.03]]): the nodes are cells and the edges are neighbouring open cells.
- **Union–find** gives the same groups for edges that arrive online, and also supports "merge these two groups" ([[DS-06]]).
- **Counting the edges in a component** is half the sum of the degrees of its nodes; it separates trees (edges `= size - 1`) from groups that have cycles.
- **Strongly connected components** for directed graphs ([[GR-07]]) and **bridges** that split a group ([[GR-08]]) are the two natural next steps.

### What to practise next

- Continue with [[GR-02.03]]: components on a grid, where the lists are replaced by the four directions.
- Label a random graph and print the sorted sizes of its groups; compare with the table above.
- Write the labelling with breadth-first search, then with union–find, and check that they agree.

### Quick recap

- A component is a maximal set of nodes that can reach each other; every node is in exactly one.
- Scan all nodes; each unlabelled node starts one search and a new label; the nodes found get that label.
- The number of searches is the number of components; two nodes share a group exactly when their labels agree.
- The whole labelling costs `O(n + m)`; each "same group?" question then costs `O(1)`.
- Loop over nodes, not edges, so isolated nodes count; write both directions of every edge.
- For edges arriving online use union–find; for directed graphs use strongly connected components.
