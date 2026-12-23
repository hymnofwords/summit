---
id: GR-09.05
title: "Knight's tours"
level: L5
hard: false
prereqs: [GR-09.04]
cues: ["knight's tours"]
---

> [!story]
> A museum has placed a numbered exhibit on every square of a chessboard. You start at a specified square and may move only as a knight moves in chess. Can you visit every exhibit once? The floor plan is fixed, but the order is yours to discover. A promising move can leave two remote exhibits accessible only through a square you already visited.

### The picture

> [!picture]
> Draw one vertex per square and connect squares which differ by one row and two columns, or two rows and one column. Once a square has been visited, it disappears from the remaining choices. The number beside a candidate square counts its currently available exits.
>
> | In the situation | In the method |
> |---|---|
> | Square | Vertex |
> | Legal knight jump | Undirected edge |
> | Exhibit already visited | Marked vertex |
> | Available exits | Unvisited neighbours |
> | Complete visit list | Hamiltonian path |

![Knight graph choices and the onward-degree ordering.](img/05.svg)

### The idea in plain words

A knight's tour is a Hamiltonian path in a very special graph. The graph has one vertex for every square of a rectangular board, and two vertices are adjacent precisely when a knight can jump between them. The goal is to visit every vertex once. The path can start at a square specified by the problem.

A tour is **open** when it only needs to visit every square once. A closed tour additionally needs a legal jump from its last square back to its first square. The final jump of a closed tour closes a cycle; it is not a second visit to the first square in the printed sequence.

The knight graph has small degree. No square has more than eight possible knight jumps, and a corner has only two on an ordinary 8 by 8 board. This asymmetry is useful. If we postpone every corner until late in the journey, the squares needed to enter those corners might already have been used. We can give difficult-to-reach squares priority as we search.

This is Warnsdorf's rule. Among the legal unvisited destinations, first try the destination with the smallest number of unvisited neighbours. The word **first** matters. We are choosing an order in which to explore alternatives. If that choice eventually fails, undo it and try the next candidate.

### A tiny example by hand

Number the squares of a five by five board by row, from 0 to 24. Start at square 0. The knight can move to square 7, at row 1 column 2, or square 11, at row 2 column 1. These are symmetric. Suppose we select 7.

From 7 the legal squares are 0, 4, 10, 14, 16 and 18. Square 0 is already used. To rank the others count their legal unvisited exits. Square 4 has only two legal neighbours, 7 and 13. After we move there, 7 will be used and only 13 remains. Square 10 has four neighbours, 1, 7, 17 and 21, giving three after excluding 7. Square 14 has four neighbours, 3, 7, 17 and 23, giving three after excluding 7. Square 16 has four neighbours, 5, 7, 13 and 23, also giving three. Square 18 has four neighbours, 7, 9, 11 and 21, also giving three.

The priority is therefore 4, then the four squares of onward degree three in increasing ID order. Going to 4 now is attractive because it has a single remaining exit. The next jump, to 13, can carry the route back into the board. If that extension ultimately traps us, the search can return to 7 and try 14 instead.

| Current square | Candidate | Usable exits after arriving |
|---|---:|---:|
| 7 | 4 | 1 |
| 7 | 14 | 3 |
| 7 | 16 | 3 |
| 7 | 18 | 3 |
| 7 | 10 | 3 |

> [!pause] Before looking at the next paragraph, imagine arriving at square 4 when square 13 has already been visited
> When could that choice still succeed?

Only when square 4 is the final square of the requested open tour. Otherwise it is a dead end. A candidate with no exits can be exactly what we need at the final step, and fatal at any earlier step. Warnsdorf ordering alone does not distinguish these circumstances. The completion condition of our search handles them.

### The precise version

Use zero-based coordinates r and c. A jump is legal when the absolute row and column changes are 1 and 2 in either order. Their product is 2, which makes a particularly short independent test for a reported jump. Check bounds before converting a destination back to its integer vertex ID r times the number of columns plus c.

For each vertex, precompute its legal neighbours. Maintain a Boolean array used and an ordered vector path. At entry to the recursive procedure, path contains a legal sequence of distinct vertices beginning with the prescribed start, and used identifies exactly the vertices in that sequence.

If the vector has as many elements as the board has squares, return success. Otherwise take the unused neighbours of the current endpoint. For each candidate v, count its unused neighbours in the current state. The current endpoint is already marked, so it is excluded. v itself cannot be its own neighbour. Sort the candidates by that count, breaking ties by vertex ID. For each candidate in that order, mark v, append it, and recurse. If recursion succeeds, keep the complete path. If recursion fails, pop v and unmark it before considering the next candidate.

The ordering is dynamic. A square with six neighbours on the empty board could have only one unused neighbour after twenty jumps. Sorting by static degree would lose the information about the actual remaining graph. Because each count is cheap on a knight graph, we can recompute it every time without maintaining a separate mutable degree array.

There is also a safe parity check. Colour the board like a chessboard. Every knight jump changes the parity of r+c because one coordinate changes by an odd number and the other by an even number. All paths therefore alternate colours. On an odd-area rectangular board, colour zero has one more square than colour one when the top-left square is colour zero. A tour has an odd number of vertices, so both endpoints have the majority colour. We can reject a prescribed minority-colour start immediately.

For a closed tour the numbers of squares of each colour must agree. A closed tour contains equally many of both colours. These are necessary conditions, and many boards passing these conditions still have no tour. A one-row board with more than one square, for example, contains no knight edge.

### Why it works

Separate the proof of the search from the motivation for the candidate ordering. The ordering is a heuristic. The search is exhaustive, subject to the valid parity rejection.

Our invariant holds at the start because the path is the single chosen square. Each extension chooses an unused legal neighbour, maintaining distinctness and legality. A successful recursive leaf has covered the board by the length check, so its vector is a valid open tour. That proves soundness.

For completeness, consider any solution beginning with the current partial path. Unless the current path is already full, its next square must be one of the unvisited neighbours listed by the algorithm. The search tries every such neighbour, unless it has already found a successful completion. Induct on the number of remaining squares. If a solution extends one of those candidates, recursion will discover one. After a failed candidate, restoring both path and used gives the next candidate exactly the original search state. No genuine extension can be lost through a permanently marked vertex from an abandoned branch.

The colour rejection preserves completeness because an alternating sequence of odd length begins and ends in its majority colour. An odd-area rectangular board contains exactly one more square of colour zero, so a start of colour one would require one more square of colour one than actually exists. This is independent of the search order.

Warnsdorf's insight is that consuming a hard-to-contact vertex early often leaves flexible vertices to repair the remainder of the route. It is a local measurement, however. It cannot identify all disconnected remaining portions or guarantee that a proposed continuation can be completed. Even two candidates with equal onward degree can have drastically different consequences. Keeping the backtracking logic turns that practical preference into a complete decision procedure.

A completed path can be checked independently without replaying the search. Verify its length, its first vertex, the range and uniqueness of every ID, and the legality of every adjacent jump. A closed tour needs the additional last-to-first check. This is useful both in practice problems with many valid outputs and when debugging a heuristic.

### What it costs

Let N be the number of squares. Precomputing neighbours requires O(N) time and memory because each square has only eight potential moves. The recursion depth is at most N. At a single search node, at most eight candidates each have at most eight neighbour checks, and sorting at most eight items is constant work. The path, marks, graph and active recursion use O(N) space.

The number of search nodes is the uncertain part. A loose upper bound is O(8^N) because each level has at most eight branches. The actual number depends strongly on the board, start, tie order and existence of a tour. On an ordinary 8 by 8 board Warnsdorf ordering usually performs extremely well, and the reference implementation has been checked from every one of the 64 starts. That empirical result is specific to this implementation and board.

For much larger boards a recursive exhaustive search may consume too much time or stack. A constructive tour specialised to a supported family of boards is a different algorithm. A time-limited heuristic can report failure to find a tour within its budget, but that outcome cannot prove nonexistence.

### C++20 code

The reference defines the board with positive rows and columns and a valid start ID. It is intended for small boards, in particular the 8 by 8 practice task. The return type is an optional path, with an empty optional representing proven failure after the search or parity test.

{{code: GR-09/routes.hpp region=knight}}

Notice when the mark is set and cleared. The candidate must be marked before computing the choices of its child. On returning from a successful child, the procedure returns immediately, preserving the full solution. A failed child leaves its own extensions restored, and the parent then removes the candidate itself. This symmetric update is the important part of backtracking, regardless of how candidates were ranked.

The following related helper from the previous lesson explores subsets explicitly for arbitrary small graphs.

{{code: GR-09/routes.hpp region=hamilton}}

It is worth comparing the storage requirements. With 64 knight squares a dense subset table is too large. Warnsdorf search holds only one partial path and its alternatives. It achieves useful performance by exploiting the sparse board geometry, while subset DP would provide a bounded exponential count on much smaller graphs.

### Example problem E1

**Tour from a given square.** An 8 by 8 board is initially empty. Input consists of one vertex ID s between 0 and 63. Print a list of 64 IDs beginning with s, visiting each square once with valid knight jumps.

The output is a witness. The problem can accept any route passing the validity conditions. It is useful to produce a deterministic route so that two runs on the same input are easily compared, but there is no requirement to match a particular sample sequence.

Build the neighbour list once. Call the ordered search from s. For each recursive node, rank unused neighbours by their current onward degree. Stop only when the path reaches length 64. If a particular branch leaves a remaining square unreachable, lower recursion eventually fails and the marks are restored.

An independent checker need not hard-code that route. Read exactly 64 integers, inspect their range before indexing a seen array, reject repeats, and check the first ID. Convert consecutive pairs to row and column and compute the product of the absolute differences. Every product must equal two. These simple conditions are sufficient to certify the submitted witness.

If the input instead asks for a closed tour, change the success test: when the path is full, accept exactly when the endpoint is adjacent to the starting square. If that test fails, recursion backtracks and explores the remaining alternatives. Also reject odd-area boards before starting a closed-tour search.

A further improvement for boards with obstacles is a connectivity test on the remaining unvisited vertices together with the current endpoint. An extension must connect them via its future jumps. If they are disconnected, the branch is impossible. It takes more time per search node and can pay off on difficult instances. Always prove a pruning condition before using it, because an overly aggressive rejection can make a complete search incorrect.

### Where the picture breaks

The exhibit story captures the requirement to visit each square once. Unlike a person walking through corridors, a knight jumps directly between two squares, regardless of anything in between. A low onward degree is only local evidence. It is possible to reach an area with plenty of immediate exits and still isolate a distant part of the board.

### Mistakes and misconceptions

> [!watch] Mixing up edges and squares
> A tour visits every **square** once. On 8 by 8 there are 168 possible jumps, and the tour uses 63 of them. If you mark jumps as used instead of squares, the knight returns to the same squares. This is Hamilton, not Euler.

> [!watch] Ranking by the original number of exits
> At the start a corner has two exits. Later one of them may be used, and then only one is left: now it is urgent. If you sort by the numbers of the empty board, you go elsewhere and lock the corner. Count the **unvisited** exits in every step.

> [!watch] Refusing every square without an exit
> A square with 0 free exits is a dead end, except for the last square of the tour. If you always skip such squares, move 64 is never made, and no solution is found. Allow it when exactly one square is left.

> [!watch] Taking the rule for a theorem
> "Go where the fewest exits are" often works at once, but ties can lead into a dead end. A program without a way back then reports "impossible" for a board that has a tour. Use the rule for the **order** of the tries, and keep the backtracking.

> [!watch] Forgetting to clear a failed square
> You try square 7, it fails, and you go on with 11. If 7 is still marked, a later tour through 7 is impossible, and the search misses solutions. Undo everything after the return: the mark and the entry in the path.

> [!watch] Missing the final closed-tour jump.
> You have visited all squares and print the tour. For a **closed** tour, the last square must be a knight's jump away from the first. On a 5 × 5 board this is never possible: with 25 squares, the first and the last have the same colour, and a jump changes the colour. Test this last jump.

> [!watch] Applying the parity rule to the wrong colour.
> On an odd-area rectangle starting at (0,0) colour zero is the majority. For obstacles recompute colour counts.

### Check yourself

Is the knight graph bipartite?

<details class="answer">
<summary>Think about r+c.</summary>

Yes. Each move changes the parity of the coordinate sum.

</details>

Can a tour of a 5 by 5 board start on (0,1)?

<details class="answer">
<summary>Count endpoint colours.</summary>

No. The tour has 13 squares of one colour and 12 of the other, so it must begin on the colour with 13. `(0, 1)` has the other one.

</details>

How many legal jumps does a corner of an 8 by 8 board have?

<details class="answer">
<summary>List positive coordinate changes.</summary>

Two: (1,2) and (2,1). All others leave the board.

</details>

Why calculate degree after excluding the current endpoint?

<details class="answer">
<summary>Is it available later?</summary>

It has already been visited and cannot appear again in a valid tour.

</details>

What does failed recursion restore?

<details class="answer">
<summary>Inspect both mutable structures.</summary>

It removes the square from the path and marks it as free again. The next candidate then sees the board as it was before.

</details>

Does an even-area board guarantee a closed tour?

<details class="answer">
<summary>Consider a one-row board.</summary>

No. Equal colour counts are necessary but insufficient. A board with no edges cannot have a nontrivial closed tour.

</details>

### Change one thing

Require that the tour finish on a given target square. Skip any candidate equal to the target unless it is the last remaining square, and at the full-length base case check that it is the target. On an even-area board the given start and target must have opposite colours. On an odd-area board they must both have the majority colour.

### Variants and extensions

A board with blocked cells changes the graph and colour counts. Index the surviving squares, add only legal jumps among them, and use the surviving vertex count as the completion length. For a meaningful impossibility certificate, keep exhaustive search or proven pruning. For a time-limited contest solution on a large feasible board, try alternative tie orders or investigate constructive patterns supported by the problem's dimensions.

{{trace: GR-09/05.trace.md}}

### Quick recap

A knight's tour is a Hamiltonian path of the knight graph. Use the alternating colours to reject impossible endpoints, keep a legal distinct partial path, and try unvisited neighbours in increasing onward degree. Undo unsuccessful extensions. For a closed tour, also test the edge connecting the final square to the start.
