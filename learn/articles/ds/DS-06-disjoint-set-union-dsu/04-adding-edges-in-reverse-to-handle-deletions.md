---
id: DS-06.04
title: "Adding edges in reverse to handle deletions"
level: L4
hard: false
prereqs: [DS-06.03]
cues: ["adding edges in reverse to handle deletions", "offline reverse processing", "deletions become insertions", "union find cannot delete", "process in reverse order", "reverse time", "time travel", "offline queries", "first time two nodes are disconnected", "last day you can still cross", "flooding grid", "top to bottom path", "virtual node", "virtual top and bottom", "remove edges one by one", "monotone connectivity", "reverse the order of operations", "offline trick"]
---

> [!story] The demolition film
> A city closes one bridge every morning. The mayor wants to know on which morning the harbour first loses its road to the capital. A surveyor could redraw the map each day, but that is slow. A cleverer surveyor films the demolition and plays the film **backwards**. In reverse, the bridges are rebuilt one per day, and the question becomes "on which day of the rebuilding do the harbour and the capital first get joined?". Joining towns is the one thing a union-find does well.

A union-find can join sets but cannot split them. A problem that **removes** edges looks out of reach. The way out is to read the whole list of events first (an **offline** method) and then run time backwards, so that every removal turns into an addition.

### The picture: the film played backwards

> [!picture] Closing roads forwards, opening them backwards
> The same list is read in two directions.
>
> | In the film | In the program |
> |---|---|
> | the order in which bridges close | the list `p[1], p[2], ..., p[m]` of removals |
> | the picture after `k` closures | the graph with the edges `p[k+1..m]` |
> | playing the film backwards | looping `j` from `m` down to 1 |
> | rebuilding a bridge | `unite` the two ends of edge `p[j]` |
> | "are the harbour and the capital joined?" | `find(1) == find(n)` |
> | the day the link first appears in the reverse film | the position `j` where the answer is read |

![Two timelines. The top one runs left to right: roads close one after another, and towns one and five lose their connection after the second closure. The bottom one runs right to left: the same roads open one after another and towns one and five become connected at the matching moment.](img/reverse.svg)

The trace runs the film backwards on five roads. It starts with no roads and opens them in the order 4, 2, 5, 1, 3. Towns 1 and 5 first meet when road 1 opens, and that tells us the forward answer.

{{trace: DS-06/reverse.trace.md}}

### The idea in plain words

**Why a deletion is hard.** The union-find stores trees. Removing an edge may split a set into two, but the trees, after compression, no longer record which edge held what together. There is no cheap way to undo.

**Why an insertion is easy.** Adding an edge is one `unite`.

**The trick.** If you know all events in advance, list them in time order and walk through the list from the end to the start:
- a **removal** at time `t` is an **insertion** when you walk backwards past time `t`,
- a **query** at time `t` is answered when the walk reaches time `t`, using the graph as it was then,
- the graph at the start of the backwards walk consists of the edges that are never removed.

**The recipe.**
1. Read all the events.
2. Build the final graph: all edges that survive to the end. Add them to a fresh union-find.
3. Walk the events from last to first. For a removal, unite its ends. For a query, answer it and store the answer under the query's number.
4. Print the stored answers in the original order.

**A monotone question.** Many problems ask for the *first time* something stops being true ("the first day the harbour is cut off"). The graph gets weaker as edges disappear, so "connected" is true for a prefix of the days and false afterwards. In reverse, the graph gets stronger, and "connected" turns on exactly once. The first moment it turns on in the reverse walk marks the boundary.

**Grids and cells.** The same idea works for a **grid** where cells flood or burn one by one. Run time backwards: cells appear, and each new cell is united with its dry neighbours. To ask whether the top row is joined to the bottom row, add two **virtual nodes**, one for "the top" and one for "the bottom". Unite every top-row cell with the first, every bottom-row cell with the second. Then the question is `find(top) == find(bottom)`.

**What the method cannot do.** It needs the events up front. If the next event depends on an earlier answer (an online problem), you cannot reverse time. Other tools handle that case, such as a divide and conquer over time ([[DS-14]]) or link-cut trees ([[DS-18]]).

### A tiny example by hand

Five towns. Roads: road 1 joins 1-2, road 2 joins 2-5, road 3 joins 1-3, road 4 joins 3-4, road 5 joins 4-5. The roads close in the order 3, 1, 5, 2, 4. Find the first closure after which towns 1 and 5 are cut apart.

1. **Reverse order of closure:** 4, 2, 5, 1, 3. Start with no roads.
2. **Open road 4 (3-4).** Towns 1 and 5 are not joined.
3. **Open road 2 (2-5).** Not joined: town 1 is alone.
4. **Open road 5 (4-5).** Not joined: town 1 is still alone.
5. **Open road 1 (1-2).** Now 1-2-5 is a path: joined. This road closed at position 2 of the forward list.

So the roads at positions 2 to 5 (roads 1, 5, 2, 4) join towns 1 and 5, and the roads at positions 3 to 5 (roads 5, 2, 4) do not. In forward time: after two closures (roads 3 and 1) the towns are cut apart. The answer is 2.

**A flooded grid.** A grid with one row of three cells. Days of flooding: 2, 1, 3. On day `t` a cell is dry when its number is greater than `t`. With one row, any dry cell is a crossing. The cell with day 3 stays dry through day 2, so the answer is 2: on day 3 it floods and nothing is dry.

### The precise version

There is no new data structure in this section: the union-find is the one from [[DS-06.02]], and the new part is the order in which the edges are fed to it. The whole method is this loop:

    union-find on the n towns, starting with no edges
    for j = m, m - 1, ..., 1:
        unite the two ends of the edge that is removed at step j
        if the condition you are watching now holds:
            report j and stop

For a problem with queries mixed in, replace the check by a query that stores its answer, and then print the answers in the original order. The two example problems below are complete programs.

Rules to remember:

1. **Read all events before answering any.** The method is offline.
2. **Start from the graph that survives to the end.** Edges that are never removed are added first.
3. **Walk the list from the last event to the first.**
4. **A removal becomes a** `unite`; a query is answered as it is reached.
5. **Store answers by query number,** and print them in the original order.
6. **Check the direction of the final answer carefully.** Decide whether the answer is the position where the reverse walk stops, or the position directly before or after it. Test on a tiny case by hand.

### Why it works

**In one breath.** Taking the forward graph after `k` removals and adding back the removed edges one by one gives the graph after `k - 1` removals, and so on; the reverse walk visits all these graphs in order, each one adding a single edge to the previous.

**The sequence of graphs.** Let `G_k` be the graph after the first `k` removals, with the edges `p[k+1..m]`. Then `G_m` has no edges and `G_{k-1} = G_k` plus the edge `p[k]`. The loop that starts at `G_m` and adds `p[m], p[m-1], ...` passes through `G_m, G_{m-1}, ..., G_0` in this order, and after adding `p[j]` the union-find represents exactly `G_{j-1}`.

**The first cut.** Connectivity of towns 1 and `n` is monotone in the set of edges: if they are connected in a graph, they are connected in any graph with more edges. So the values `k` for which they are connected in `G_k` form a prefix `0, 1, ..., k*`, and the first cut happens after `k* + 1` removals. In the reverse walk, let `j` be the first position at which adding `p[j]` connects the two towns. Then they are connected in `G_{j-1}` and not in `G_j`. So `k* = j - 1` and the answer `k* + 1` is `j`. If they never become connected, they are not connected in `G_0` and the answer is 0.

**The flooded grid.** On day `t` the dry cells are those with a number greater than `t`. Going from day `hw` down to day 0, cells with day `d` appear when `t` falls below `d`. After the cells with numbers `d, d + 1, ..., hw` are in, the dry set is exactly that of day `d - 1`. The first time the virtual top and bottom are joined, at the largest `d`, the dry set of day `d - 1` has a crossing, and the dry set of day `d` (without the cell with number `d`) had none. So the last day with a crossing is `d - 1`. The same monotonicity argument applies: as `t` grows, dry cells only disappear.

**Check on the tiny examples.** The five-road example gives 2, as the table shows, and a direct check agrees: after closing roads 3 and 1, town 1 has no road left. The stress tests compare both programs with simple ones that rebuild the graph and search it for every `k` or every day, on a thousand random inputs each.

### What it costs

The reverse walk makes `m` unites and finds, so the cost is `O(m log n)`, or nearly `O(m)` with compression. A rebuild-and-search method costs `O(m (n + m))`. For a grid with `h * w` cells, the walk makes `h * w` activations with four neighbours each, so about `5 h w` operations.

### Example problem E1: the first cut

> **Problem.** There are `n` towns (`n ≥ 2`) and `m` two-way roads. The roads are closed one at a time in a given order `p[1], ..., p[m]` (a permutation of the road numbers). Print the smallest `k` such that after closing the roads `p[1], ..., p[k]` towns 1 and `n` can no longer reach each other. If they cannot reach each other even before any road is closed, print 0.
>
> Limits: `2 ≤ n ≤ 2 * 10^5`, `0 ≤ m ≤ 2 * 10^5`.
>
> Example: `n = 5`, roads (1,2), (2,5), (1,3), (3,4), (4,5), closing order 3, 1, 5, 2, 4. The answer is 2.

**Plan.**
1. **Union-find** on the `n` towns with no roads.
2. **For** `j = m` **down to 1:** unite the ends of road `p[j]`. If towns 1 and `n` are now in the same set, print `j` and stop.
3. **If the loop ends,** print 0.

{{code: DS-06/firstcut.teach.cpp region=solve}}

Reading the loop: the roads `p[j..m]` are the roads that are still open after `j - 1` closures. The first time they connect 1 and `n`, closing road `p[j]` is what cuts them apart.

The program was compared with a plain one that, for every `k`, rebuilds the open roads and runs a search. The random inputs have 2 to 7 towns and up to 9 roads, which may repeat or join a town to itself, with a random closing order. The hand-made inputs include two towns and no road (answer 0), one road, two roads in a chain closed in either order (answer 1 each time), a third town that no road reaches (answer 0), a square of four roads closed in order 1, 2, 3, 4 and in order 4, 3, 2, 1 (answer 3 each time), a triangle (answer 2), and a pair of parallel roads where closing both is needed (answer 2).

**Cost.** `O(m log n)`.

**Contest version.**

{{code: DS-06/firstcut.contest.cpp region=snippet}}

### Example problem E2: the last dry crossing

> **Problem.** A grid has `h` rows and `w` columns. Cell `(r, c)` floods at the start of day `d(r, c)`, where the numbers are all different and are exactly `1, 2, ..., h * w`. After day `t`, a cell is dry if its number is greater than `t`. On day 0 every cell is dry. Print the largest `t` (between 0 and `h * w`) such that on day `t` there is a path of dry cells from the top row to the bottom row, moving up, down, left or right.
>
> Limits: `1 ≤ h, w` and `h * w ≤ 2 * 10^5`.
>
> Example: the grid with rows `5 1 9`, `2 6 3`, `8 4 7` has answer 2. On day 2 the cells with numbers 5, 9, 6, 3, 8, 4, 7 are dry, and the column on the right (9, 3, 7) is a crossing. On day 3 the cell with number 3 is flooded, and nothing connects the rows.

**Plan.**
1. **Order the cells** by flood day. `at[d]` is the cell that floods on day `d`.
2. **Two extra nodes:** `top` and `bottom`.
3. **For** `d = h * w` **down to 1:** make cell `at[d]` dry. Unite it with `top` if it is in the first row, with `bottom` if it is in the last row, and with every dry neighbour.
4. **When** `top` **and** `bottom` **first meet,** the dry set is that of day `d - 1`. Print `d - 1`.

{{code: DS-06/crossing.teach.cpp region=solve}}

With every cell dry (day 0) a path always exists, because a column of dry cells joins the rows, so the loop always ends with a result. The final `return 0` is only a guard.

The program was compared with a plain one that tries every day and runs a breadth-first search from the top row. The random inputs have 1 to 4 rows and columns with a random order of days. The hand-made inputs include one cell (answer 0), one row of three cells with days 2, 1, 3 (answer 2), two rows in one column with the days 1 then 2 and 2 then 1 (answer 0 each time), two grids of two rows and two columns (answer 1 each time), the grid of nine numbers in order and in reverse (answer 2 each time), the example above, and one column of four cells (answer 0).

**Cost.** `O(h w log(h w))`.

**Contest version.**

{{code: DS-06/crossing.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the film stops helping
> The film explains the reversal. It leaves out some points.
>
> | The picture says | What to remember |
> |---|---|
> | the film can always be played backwards | only when you know the whole list in advance. If later events depend on earlier answers, the method is not available |
> | the first time they join in reverse is the answer | check the off-by-one. The forward answer is the closure that cuts, which is the same position `j` as the opening that joins |
> | each opening adds one road | roads may repeat or join a town to itself; the `unite` does nothing in that case |
> | the graph at the start is empty | only if every road is removed. Roads that survive to the end must be added first |
> | one question per film | the film can answer many questions at once, each at its own moment, as long as the answers are stored by number |
> | cells flood one at a time | each cell has a unique day here. If several cells flood on the same day, process them together before asking |

### Mistakes and misconceptions

> [!watch] Starting from an empty graph when some edges are never removed
> If a road stays open to the end, it belongs to the graph at the start of the reverse walk. Add all surviving edges first, and then walk through the removals.

> [!watch] Off-by-one in the answer
> The reverse walk stops at the position `j` where the towns first join. The forward question "after how many closures are they cut apart" has the answer `j`, not `j - 1` and not `j + 1`. Check it with a tiny example by hand.

> [!watch] Printing in the wrong order
> The answers arise from the last question to the first. Printed at once, they stand upside down: `no yes yes` instead of `yes yes no`. Store each under the number of its question, and print from front to back.

> [!watch] Forgetting the virtual nodes
> Asking "is there a path from the top row to the bottom row" without virtual nodes needs a pair of loops over all top and bottom cells after every step. Two extra nodes make it one `find` comparison.

> [!watch] Uniting with a cell that is not dry yet
> A cell appears only when its day is reached in the reverse walk. Keep a `dry` array and unite a new cell only with neighbours that are already dry.

> [!watch] Trying to delete in the union-find
> No trick will make a normal union-find forget an edge. If the events are not known in advance, choose another structure ([[DS-14]], [[DS-18]]).

> [!watch] Removing an edge that exists twice
> Two roads lead from A to B, and one is closed. If you remove "the edge A-B" from the final state, both are gone, and the groups fall apart too early. Give each road its own number, and mark the closed **numbers**, not the pairs of towns.

### Check yourself

**1. Why offline?** Why does the method need all the events before it can answer the first query?

<details class="answer">
<summary>Show answer</summary>

Because it starts from the end. The state at the start of the reverse walk is the graph after all removals, and each step goes back in time. Without knowing the later events you cannot build that starting graph.

</details>

**2. Reverse order.** The roads are closed in the order 3, 1, 4, 2. In which order does the reverse walk open them?

<details class="answer">
<summary>Show answer</summary>

2, 4, 1, 3. The reverse walk begins with the last closure and undoes it first.

</details>

**3. Reading the answer.** In a problem with 4 roads, the reverse walk first joins the two towns when it opens the road at closing position 3. What is the forward answer?

<details class="answer">
<summary>Show answer</summary>

3. Opening the road at position 3 joins them, so the roads at positions 3 and 4 are enough, and the roads at position 4 alone are not. In forward time the towns are connected after 2 closures and cut apart after the third.

</details>

**4. A grid by hand.** The grid has rows `3 4` and `1 2`. What is the last day with a dry crossing?

<details class="answer">
<summary>Show answer</summary>

1. On day 1 the cell with number 1 is flooded, and the dry cells are those with 3, 4 and 2. The column on the right (4 and 2) is a crossing. On day 2 the cells with 3 and 4 are dry in the top row only, and the bottom row is flooded, so there is no crossing.

</details>

**5. Mixed events.** A list has removals and questions in time order: remove A, ask Q1, remove B, ask Q2. In which order does the reverse walk handle them?

<details class="answer">
<summary>Show answer</summary>

It reads the list backwards: answer Q2 (with the graph after both removals), then add B back, then answer Q1, then add A back. Q1 is answered with the graph after removing A but not B.

</details>

**6. Spot the bug.** A program runs the reverse walk from an empty graph, but three roads are never closed. What goes wrong?

<details class="answer">
<summary>Show answer</summary>

The three surviving roads are missing during the whole walk, so the graph is too weak at every step. The towns look connected too late, and every answer is too small or too large. The three roads must be united first, before the walk begins.

</details>

### Variants and extensions

- **Mixed removals and questions.** Keep one list of events in time order. Walk it backwards, unite on a removal, and store the answer of each question under its number.
- **Node removal.** Remove a node by removing all its edges, or treat the node as appearing in reverse and unite it with its present neighbours.
- **Several pairs at once.** If several pairs of towns must all stay connected, test every pair with `find` after each step and stop when all hold.
- **Time of an edge.** If each edge has a "dies at time" label, sort the edges by it and add them from the latest to the earliest.
- **Binary search on the answer.** For "the last day such that" questions you can also binary search on `t` and test with a union-find, at a cost of an extra `log`.
- **Online deletions.** For cases without offline knowledge, see divide and conquer over time ([[DS-14]]) and dynamic trees ([[DS-18]]).

### What to practise next

- Go on to [[DS-06.05]], where each item also remembers on which side of a split it lies.
- Write the reverse walk for a mixed list of removals and queries and test it against a plain method.
- Make a flooding grid problem of your own with a rectangle that must stay connected, and solve it with virtual nodes.

### Quick recap

- A union-find cannot delete, but a list of events known in advance can be read backwards.
- Removals become unites, queries are answered when the walk reaches them, and edges that survive are added first.
- "The first time something fails" becomes "the first time it holds" in reverse; the position of that moment is the answer.
- For grids, virtual top and bottom nodes turn the crossing test into one comparison.
- Always check the off-by-one on a tiny example.
- The cost is one `unite` per event, nearly constant each.
