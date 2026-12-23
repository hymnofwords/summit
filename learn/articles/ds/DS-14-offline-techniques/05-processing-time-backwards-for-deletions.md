---
id: DS-14.05
title: "Processing time backwards for deletions"
level: L6
hard: false
prereqs: [DS-14.04]
cues: ["process deletions backwards", "remove edges and count components", "reverse time", "deletions become insertions", "breaking apart"]
---

> [!story] The film run backwards
> A tower of glasses collapses. Nobody can say easily which glass touches which at each moment of the fall. Run the film backwards: the pieces fly together, and each glass takes its place, one after another. Now the whole thing is a construction, and building is easy to describe.
>
> For a DSU, "remove an edge" is a collapse, and "add an edge" is building. If the input contains only removals, read it backwards.

### The picture: the film in reverse

> [!picture] Collapse and construction
> What disappears at the time `k` forwards appears at the time `k` backwards.
>
> | In the film | In the program |
> |---|---|
> | the heap of broken glass at the end | the graph after **all** removals |
> | running the film backwards | going through the removals from the last to the first |
> | a glass flies back to its place | `unite` for the removed edge |
> | the picture between two moments | the answer for this moment |
> | showing the pictures in the right order | storing the answers at the index `k` |

![Answers are computed backwards and printed forwards.](img/reverse.svg)

### The idea in plain words

Build the final state first: all edges that are never removed. Its number of groups is the answer to the **last** question. Then put the last removed edge back: this is the state before the last removal, and so the answer to the last question but one. Go on until you reach the beginning.

### A tiny example by hand

{{trace: DS-14/reverse.trace.md}}

Every answer is read **before** the edge is put back.

> [!pause] Predict first
> Why does one read the answer first and add the edge afterwards?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The question is about the state **after** the removal. In this state the edge is missing.
>
> </details>

### The precise version

1. Mark all edges that are removed at some time.
2. Unite all unmarked edges.
3. For `k` from the last removal to the first: `answer[k]` = present number of groups. Then unite the edge that was removed at the time `k`.
4. Print the answers from the first to the last.

{{code: DS-14/reverse.teach.cpp region=solve}}

### Why it works

**The state at each step.** When `answer[k]` is read, the DSU contains exactly the edges that are never removed, and those removed at the times `k + 1` and later. These are precisely the edges that exist after the removal `k`.

**It holds at the start:** for the last `k`, no edge is removed later. **And it is passed on:** after the edge `k` has been added, the DSU contains the edges removed from the time `k` on, and that fits `k − 1`.

**Path compression is allowed here.** One never goes back to an earlier DSU. In the reversed time, everything only grows.

**In one breath.** Removing forwards is adding backwards, and a DSU can add.

**Check on the tiny example.** The triangle: after the first removal, a path remains: 1 group ✓.

### What it costs

One union per edge: `O(m·log n)` with this DSU, nearly `O(m)` with path compression. In a local run, 100,000 removals took 0.002 seconds. The segment tree over time ([[DS-14.03]]) can do the same, but it is about twenty times as slow and three times as long.

### Example problem E1: roads are closed

> **Problem.** All roads exist; `k` are removed in a given order. Print the number of groups after each removal.
>
> Limits: `n ≤ 7`, `m ≤ 9` in the tests.
>
> Example: removing a loop changes nothing.

**From first reading to a plan.** Only removals, all known: turn the time around.

**Testing.** Compared with relabelling after each removal.

{{code: DS-14/reverse.contest.cpp region=snippet}}

### An example with five vertices

The vertices 0 to 4. The edges: 0–1, 1–2, 2–0, 2–3, 3–4. Removed are, in this order: 2–3, 0–1, 2–0, 3–4. The edge 1–2 stays.

| backwards | state of the DSU | groups | answer number |
|---|---|:---:|:---:|
| start | 1–2 | 4 | 4 |
| put back 3–4 | 1–2, 3–4 | 3 | 3 |
| put back 2–0 | {0, 1, 2}, {3, 4} | 2 | 2 |
| put back 0–1 | the same: both are already together | 2 | 1 |
| put back 2–3 | everything together | 1 | the state before the first removal |

Forwards: 2, 2, 3, 4 ✓. The removal of 0–1 changes nothing, since the way over 2 remains.

> [!pause] Quick check
> Which removal in this example cuts the graph into more pieces for the first time?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The first one, 2–3: from one group to two.
>
> </details>

### Questions between the removals

If questions such as "are `a` and `b` connected?" stand among the removals, read the whole list backwards: a question is answered with the present state, a removal becomes an adding. The answers are collected and printed in reverse order. Nothing else is new.

**Vertices that are removed.** "After each destroyed city: how many groups?" Begin with the cities that remain. When a city comes back, the number of groups first rises by 1. Then unite it with all neighbours that are **already there**. Each edge is looked at twice at most.

**Largest group.** Forwards, the maximum would be hard: it can fall. Backwards it only rises: `best = max(best, size of the new group)`. This is a second gain of the reversed time: not only the structure, but also the maximum becomes simple.

### Not only for graphs

**Destroyed fields.** A row of numbers; one field after another is destroyed. After each time: the largest sum of a connected piece that is still intact (all numbers positive). Backwards, a field appears and joins its left and right neighbours, if they are there. The sum of a group is stored at its root.

The values 4 1 6 2 3, destroyed are the places 3, 1, 5, 2, 4:

| backwards | intact | largest sum | answer number |
|---|---|:---:|:---:|
| start | nothing | 0 | 5 |
| place 4 comes back | 2 | 2 | 4 |
| place 2 | 1; 2 | 2 | 3 |
| place 5 | 1; 2 3 | 5 | 2 |
| place 1 | 4 1; 2 3 | 5 | 1 |

Forwards: 5, 5, 2, 2, 0.

**Removing from a sorted list.** "Remove the numbers one by one; after each removal, print the smallest distance between neighbours in the sorted order." Here the other direction is the easy one! In a linked list, **removing** costs `O(1)`: connect the predecessor to the successor. Inserting would need a search. So if the input contains only insertions, turn the time around as well, build the full sorted list, and remove. So the rule is not "backwards is better", but "choose the direction in which your structure has the cheap operation".

| Structure | cheap | expensive |
|---|---|---|
| DSU | unite | separate |
| linked list | take out | insert at the right place |
| maximum, minimum | insert | remove |
| BFS distances | shorter by new edges | longer by removed edges |

**A grid that is flooded.** The cells of a grid have heights. The water rises by one unit per day, and all cells with a height at most the water level are under water. "After each day: how many islands are left?" Forwards, islands shrink, fall apart and disappear. Backwards, the water falls: cells appear, and each new cell joins its dry neighbours. So sort the cells by height, start with the highest ones, and note the number of groups for each water level. Each cell has at most four neighbours, so there are at most `2·(number of cells)` unions. For the row of heights 3 1 2 4 1 3: at the level 1, the dry pieces are `3`, `2 4`, `3`: three islands. At the level 2 they are `3`, `4`, `3`: three. At the level 3 only `4`: one. Backwards: 4 appears (1), then both 3 (3 islands), then 2 joins 4 (still 3), then both 1 join everything (1).

### Paint that covers paint

"Stripes are painted on a wall one after another, later ones cover earlier ones. Which colour is visible at the end?" Forwards, each stripe repaints everything. Backwards, each field gets its colour only once: the first stripe that reaches it backwards is the last one forwards. With a DSU of the kind "next free field to the right", each field is visited once: nearly `O(n + q)`.

The same trick answers "how many stripes are still visible?": a stripe is visible if at least one field is free when it comes in reversed order.

**In numbers.** Five fields and three stripes: red on 1 to 4, blue on 2 to 3, green on 3 to 5. Backwards: green takes 3, 4, 5. Blue wants 2 and 3: only 2 is free. Red wants 1 to 4: only 1 is free. The wall shows red, blue, green, green, green. Five fields were painted, not nine, and every stripe is still visible.

### When it does not work

- **Adding and removing mixed.** Backwards, it is just as mixed. Then use [[DS-14.03]].
- **Online.** If the next removal depends on the last answer, one cannot start at the end.
- **The end state is unknown or huge,** for example "until the graph falls apart". Sometimes one can carry out all removals nevertheless and ignore the superfluous answers.

### Where the picture breaks

> [!picture] Where the film differs
> A film shows only what happened. The program can ask new questions on the way back.
>
> | The picture suggests | What is true |
> |---|---|
> | backwards everything is a mirror image | the answer belongs to the state after the removal: read first, then add |
> | the film starts with the first scene | the work begins with the state after everything, which must be built first |
> | the film can stop at any place | only with all removals known in advance |
> | everything returns to its place | an edge that was removed twice exists only once: clean the input |

### Mistakes and misconceptions

> [!watch] Adding before reading
> Then all answers are shifted by one: 1, 2, 2, 3 in place of 2, 2, 3, 4.

> [!watch] Starting from an empty graph
> Backwards in time, the last state is the start. It contains all edges that were never removed. If you begin with nothing, every answer has too many groups. Unite these edges first, then read the last answer.

> [!watch] Printing in the order of calculation
> The answers arise from back to front: 4, 3, 2, 2 instead of 2, 2, 3, 4. Every number is right, only the order is not. Store each one at the index of its question, and print at the end.

> [!watch] The same edge removed twice
> If the input contains the edge number 3 twice, the first removal counts. Backwards, the edge must not appear before the **earlier** one has been reached.

> [!watch] Double edges treated as one
> If there are two roads 1–2 and one is closed, the other one remains. Mark by the number of the edge, not by its ends.

> [!watch] Uniting with something that does not exist yet
> Going backwards, planet 3 returns, and it has an edge to 5. But 5 returns only later. If you unite now, groups are joined over a planet that is not there. Unite only with neighbours that are already present.

> [!watch] Forgetting that a returning vertex is a group
> There are 2 groups. Vertex 7 returns and joins one of them: still 2. If you only count the successful union, you get 1. First add 1 for the vertex, then subtract 1 for each successful union.

### Check yourself

**1. Compute by hand.** The path 1–2–3–4, removed are first 2–3 and then 1–2. The answers?

<details class="answer">
<summary>Answer</summary>

2 and 3. After closing 2–3, the groups are {1, 2} and {3, 4}. After closing 1–2, vertex 1 is alone as well.

</details>

**2. Compute by hand.** For the five fields above: the sum before the first destruction?

<details class="answer">
<summary>Answer</summary>

`4 + 1 + 6 + 2 + 3 = 16`.

</details>

**3. Predict.** All edges are removed. What is the last answer?

<details class="answer">
<summary>Answer</summary>

`n`. Without edges every vertex is a group of its own.

</details>

**4. True or false.** For this method, the DSU must do without path compression.

<details class="answer">
<summary>Answer</summary>

False. Nothing is undone here, only added, so path compression is allowed.

</details>

**5. Find the bug.** A program marks only the edge that is removed last, and unites all others at the start.

<details class="answer">
<summary>Answer</summary>

The edges removed earlier would be present in states in which they are already gone.

</details>

**6. What changes if.** each removal is followed by the question "how many pairs of vertices are still connected?"

<details class="answer">
<summary>Answer</summary>

Keep the sum of `s(s − 1)/2` over the groups. On uniting groups with `s` and `t` vertices, `s·t` is added.

</details>

**7. Explain it back.** Why is a maximum easier backwards?

<details class="answer">
<summary>Answer</summary>

Backwards the groups only grow, so the maximum can only rise. Forwards, the largest group can fall apart, and then one would have to search for the second largest.

</details>

### Change one thing

The input contains only **insertions** of edges, but the question after each one is "is there still an edge whose removal would separate the graph?" Predict whether turning the time around helps.

Rather not. Here adding is the easy direction: bridges disappear when edges are added, and a DSU can merge the vertices along a cycle ([[GR-08.03]]). So one should stay with forward time. First ask which direction makes the structure simple.

### Quick recap

- Only removals: go backwards, and they become insertions.
- Start with the final state; read, then add.
- Print the answers in the original order.
- Maximum and group sums only grow backwards.
- For linked lists it is the other way round: removing is the cheap direction.
