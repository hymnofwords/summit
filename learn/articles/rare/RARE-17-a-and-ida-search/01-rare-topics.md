---
id: RARE-17.01
title: "A* and IDA*: searching with a guess"
level: L8
hard: true
prereqs: [ALG-04]
cues: ["A* search", "IDA*", "admissible heuristic", "fewest moves puzzle", "iterative deepening"]
---

> [!story]
> A courier must walk across a district of muddy and paved blocks. Each block has a known cost in minutes. The courier could try every direction outward from the depot, one ring at a time. But the courier also knows where the customer lives. A street that leads away from the customer is probably a poor first choice. Can that knowledge save work without ever giving a wrong answer?

This lesson answers yes, on one condition. The knowledge must never promise more than reality can deliver. A* uses it to order a shortest path search. IDA* uses it to cut a depth first search, using almost no memory.

### The picture

> [!picture]
> Picture a walker with a map and a ruler. The walker has already paid some minutes to reach a corner. The ruler gives the straight distance that still remains, which is a promise that no route can beat. The walker adds the two numbers and always continues from the corner with the smallest sum.
>
> | In the walk | In the search |
> |---|---|
> | Corner of a street | State |
> | Walking one block | Edge with a cost |
> | Minutes already paid | g |
> | Ruler distance to the customer | h, the heuristic |
> | Paid plus ruler | f = g + h |
> | List of corners still to try | Open set |

![A start, a current position and a goal. The cost paid so far plus the guess for the rest gives the score.](img/score.svg)

The ruler does not tell the walker which route to take. It only says which corners cannot possibly lie on a cheap route. That single ability is enough to skip large parts of the map.

### The idea in plain words

Dijkstra's method always expands the cheapest reached state. It looks only backward, at the cost already paid. So it spreads in every direction like spilled water. States on the far side of the start are expanded even though no sensible route passes through them.

A* looks both ways. It orders states by the cost paid plus an estimate of the cost still to come. A state that is cheap to reach but far from the goal waits in line. A state that is a little more expensive but close to the goal goes first.

The estimate is called a **heuristic**. It is **admissible** when it never exceeds the true remaining cost. With an admissible heuristic, the first time the goal leaves the queue its cost is the best possible. An estimate that sometimes exceeds the truth can hide the best route behind a large score.

A second property is stronger. A heuristic is **consistent** when, along every edge from u to v of cost w, the guess at u is at most w plus the guess at v. In words, one step can lower the guess by no more than the step costs. A consistent heuristic that is zero at the goal is always admissible. With consistency, each state needs to be expanded only once.

![Left, an even spread with no guess. Right, a narrow band leaning toward the goal.](img/spread.svg)

### A tiny example by hand

Take a grid with three rows and four columns. Entering a cell costs the digit written there, and `#` is a wall. The rows are 1911, 11#1 and 9111. We start at the top left and want the bottom right. Every step costs at least 1, so the count of rows and columns still to cross is a safe guess.

The table below was printed by a program that runs the search. It lists cells in the order they are expanded.

{{trace: RARE-17/astar.trace.md}}

Read the last column. Every expanded cell has score 5, which is exactly the answer. The expensive cells with a 9 were put in the queue with a score above 5 and never came out. Plain Dijkstra would also avoid the 9s here, but on a large map with cheap cells behind the start it would expand all of them first.

> [!pause] The guess at the start is 5 and the answer is 5
> What would the table look like if the cell in row 2, column 2 became a 9 instead?

The route through that cell now costs 13. The search must try other ways, so scores above 5 begin to come out of the queue. The guess only prunes hard when it is close to the truth.

### The precise version

A* keeps two things for each state: the best cost found so far, and an entry in a priority queue ordered by f.

1. Set the best cost of the start to 0 and every other cost to infinity. Push the start with f equal to its guess.
2. Pop the entry with the smallest f.
3. If its stored cost is worse than the best cost now known for that state, drop it. It is an old copy.
4. If the state is the goal, return its cost.
5. For each edge to a neighbour, compute the cost through the current state. If it improves the neighbour's best cost, record it and push the neighbour with that cost plus its guess.
6. When the queue is empty, the goal cannot be reached.

Compare this with Dijkstra. Only the key of the queue changes. With a guess that is always zero, the two are the same algorithm. This is why A* needs no new data structure and very little new code.

Keeping old copies in the queue instead of editing them is called lazy deletion. It is the usual way to work with `priority_queue`, which cannot change a key in place.

> [!picture]
> Think of a waiting room where tickets are numbered by total promised trip time, not by arrival. A traveller who finds a faster way to the same corner takes a new ticket. The old ticket is still in the pile, and whoever draws it later sees that a better one has been served and throws it away.
>
> | In the waiting room | In the code |
> |---|---|
> | Ticket number | f |
> | Traveller's minutes so far | g |
> | Faster way found | Relaxation that improves best cost |
> | Stale ticket | Entry with g above the best cost |
> | First ticket for the customer | Goal popped, answer final |

### Why it works

> [!why] A promise that is never too high cannot make a good route look bad enough to be skipped.

Suppose the goal is popped with cost C, and some cheaper route of cost D exists, with D below C. Look at that cheaper route just before the pop. Its first state that has not yet been expanded with its correct cost is waiting in the queue. Call it x. All states before it on the route were handled correctly, so the queue holds x with its true cost along the route.

The score of x is its cost so far plus its guess. The guess is at most the cost of the rest of the route from x. So the score of x is at most D. The queue pops the smallest score first. It cannot pop the goal with score C while x, with score at most D, is waiting. This contradicts the assumption.

Note what the proof used. It used only that the guess never exceeds the true remaining cost. It also used that the search may push a state again when a better cost appears. With a consistent heuristic a state is never improved after it is expanded. With a merely admissible one it can be, and a version that marks states as closed and refuses to reopen them can return a wrong answer.

Check the proof against the trace. The best route costs 5, and every state on it had score 5. No state with a higher score was ever needed.

### Why consistency removes reopening

Take a consistent guess and follow any edge from u to v with cost w. The score of v reached through u is the cost to u plus w plus the guess at v. Consistency says w plus the guess at v is at least the guess at u. So the new score is at least the score of u. Scores never go down along a route.

It follows that the queue pops scores in an order that never decreases, just as Dijkstra pops distances. When a state is popped, every route not yet explored has a score at least as large. For one fixed state the guess is a fixed number, so a smaller score would mean a smaller cost. None can appear later. The first expansion is therefore final, and a closed set is safe.

The Manhattan guess on a grid with step costs of at least 1 is consistent. One step changes the guess by exactly one, and costs at least one.

### A second example by hand

The sliding puzzle has eight tiles and one gap on a 3 by 3 board. A move slides a tile into the gap. We want the fewest moves to reach 123, 456, 78 with the gap last.

A good guess is the sum, over all tiles, of the rows plus columns between the tile and its home. This is the **Manhattan distance**. One move slides one tile by one cell, so the sum changes by exactly one. Therefore the sum can never exceed the number of moves still needed.

For the board 123, 406, 758 the program prints:

{{trace: RARE-17/idastar.trace.md}}

The guess is 2 and the answer is 2: slide the 5 up, then the 8 left. Here the guess is exact. On hard boards the guess is far below the truth, because tiles block each other.

The gap is not counted. Counting it would break the promise, because a single move changes both the tile and the gap, and the sum could then drop by two.

### Tie breaking

Many states often share the smallest score. On an open field with unit costs, every cell of a whole rectangle can have the same score. Expanding all of them is allowed but wasteful. Among equal scores, prefer the state with the larger cost so far. Such a state has the smaller guess, so it is closer to the goal by the estimate. With the tuple used here you can store the negated cost as the second field. The answer does not change, because only the order among equal scores changes.

### Getting the path back

The search returns a cost. To recover the route, keep a parent for each state and set it whenever the best cost improves. After the goal is popped, follow parents from the goal to the start and reverse the list. In IDA* the current recursion stack already is the route, so push the move before the recursive call and pop it after a failure.

### IDA*: the same guess without the queue

A* stores every state it has seen. A 3 by 3 puzzle has 181,440 reachable boards, which is fine. A 4 by 4 puzzle has about ten trillion, which is not. Memory runs out long before time does.

**IDA***, iterative deepening A*, stores only the current path. It runs a depth first search that refuses to go past a bound on f. It starts with the bound equal to the guess at the start. If the search fails, it raises the bound and starts again.

![Three rounds of deepening. Each round stops where the score passes the bound.](img/deepen.svg)

The first bound that succeeds is the answer. Every smaller bound was searched completely and contained no solution, and the guess never cuts a real one. Restarting sounds wasteful. In a tree where each level is several times larger than the one above, the last round dominates the total, so the repeats cost only a constant factor.

For the 3 by 3 puzzle the parity of g plus h is the same at every node, because each move changes g by one and h by one. So the bound can rise by 2 each time. In general the safe rule is to set the next bound to the smallest score that was cut.

The pancake problem shows the rounds well. A stack of pancakes of different sizes must be sorted, smallest on top. One move puts a spatula under some pancake and flips everything above it. Count a **gap** wherever two neighbours do not have consecutive sizes, and count the plate as size n plus one.

![A stack with four gaps. One flip changes only one neighbouring pair.](img/gaps.svg)

A flip changes exactly one pair of neighbours, the pair at the spatula. So one move removes at most one gap, and the gap count is a safe guess. Here is what the program reports for one stack of five.

{{trace: RARE-17/pancake.trace.md}}

The first rounds are tiny and fail. The last round succeeds. The guess started below the truth, so the bound had to climb.

> [!pause] Why can a flip never remove two gaps at once?

Pancakes above the spatula keep their neighbours, only in reverse order. Pancakes below do not move. The only neighbour pair that changes is the one across the spatula.

One more habit saves time. Inside the search, test the bound before testing for the goal. A goal found beyond the bound would not be a shortest one, and returning it early is a quiet source of wrong answers. In the code above the bound test is the first line, and the goal test is the second.

Recursion depth equals the number of moves so far, which the bound limits. For puzzles this is a few dozen frames, so the stack is never a concern.

### What it costs

For A*, each push and pop costs the logarithm of the queue size. The work is proportional to the number of states whose score is below the answer, plus ties. With a perfect guess and careful tie breaking, that is close to the length of the path. With a zero guess it is the whole of Dijkstra.

For IDA*, memory is proportional to the depth of the answer. Time is proportional to the number of paths, not the number of states. A state reached by two different move orders is searched twice. This is harmless in puzzles with few repeated positions and ruinous in open grids, where there are enormously many paths of the same length.

| Situation | Prefer | Reason |
|---|---|---|
| Grid or road map | A* | few states, many paths |
| Large puzzle, small answer | IDA* | states do not fit in memory |
| No useful guess | Dijkstra or BFS | nothing to gain |
| All costs equal, one start and one goal | bidirectional BFS | often simpler |
| Negative edge costs | Bellman-Ford | neither method applies |

Improving the guess is usually worth more than tuning the code. A guess that is larger, while still safe, never makes A* expand more states, apart from ties.

### How to choose a guess

Start by asking which rule of the problem makes it hard, then drop it. If walls are dropped, a grid walk becomes a count of steps. If the other tiles are dropped, a sliding puzzle becomes a sum of distances. If the order of flips is dropped, sorting pancakes becomes a count of broken neighbour pairs.

Then check the guess on tiny cases. Run a breadth first search backward from the goal, which gives the true remaining cost of every state. Compare the guess with it for all of them. One state where the guess is larger is a counterexample, and you find it in seconds instead of after a wrong verdict. The same loop can test consistency, by checking every edge.

Finally weigh the price. A guess that takes a thousand operations but cuts the tree by ten is a loss. A guess updated in constant time that cuts the tree in half is a gain.

### C++20 code

First the A* search on a weighted grid. The guess is the number of rows and columns left, which is safe because every step costs at least 1.

{{code: RARE-17/astar.teach.cpp region=solve}}

Three lines deserve attention. The check for an outdated copy must come after the pop. The goal test also comes after the pop, never at the moment of pushing. The queue is ordered by f first, and the pair layout in the tuple does that.

Next the IDA* solver for the eight puzzle.

{{code: RARE-17/idastar.teach.cpp region=solve}}

The guess is updated in constant time per move: remove the old distance of the moved tile and add the new one. The board is changed and then restored, so no copies are made. The parity test rejects impossible boards before any search. Without it the loop would raise the bound forever.

The compact pancake solver shows how small IDA* can be.

{{code: RARE-17/pancake.contest.cpp region=snippet}}

### Example problem E1

**Fewest slides.** You are given a 3 by 3 board as nine numbers, with 0 for the gap. Print the fewest slides that reach the sorted board, or -1.

Start with the parity test. On a board of odd width, a slide keeps the parity of the number of out of order pairs among the tiles. The sorted board has none, so an odd count means -1. Then run IDA* with the Manhattan guess. The hardest solvable boards need 31 moves, so the bound rises at most about fifteen times.

A check by brute force is easy here. A breadth first search over boards, stored as strings, finds the true distance. Comparing the two on thousands of scrambled boards is how this solver was tested.

### Example problem E2

**Cheapest walk with walls.** Given a grid of digits and walls, print the cheapest cost from one corner to the other. The guess is the step count times the smallest digit on the board. Any larger multiplier might exceed the truth on a route through cheap cells.

Ask what happens if moves may go diagonally at the same cost. The row plus column count then becomes unsafe, since one diagonal step reduces it by two. The larger of the two differences is the safe guess.

### Where the picture breaks

The ruler picture assumes a space where a geometric distance bounds the cost. Many state spaces have no geometry. There the guess comes from a **relaxed problem**: remove a rule, solve the easier problem exactly, and use its cost. Ignoring that tiles block each other gives the Manhattan sum. A relaxation can only add options, so its cost never exceeds the real one.

The picture also suggests that the walker heads toward the goal. A* does not commit to a direction. It keeps every open corner and returns to an old one as soon as its score is the smallest.

### Mistakes and misconceptions

> [!watch] Using a guess that can exceed the truth.
> The answer may be too large. A guess of ten times the distance makes the search rush at the goal and can return an expensive route when a cheap detour exists.

> [!watch] Stopping when the goal is first seen
> The goal is put into the queue with the cost 9. A way with 8 is still waiting, since its middle part looked more expensive. Only when the goal is **taken out** is no better one left.

> [!watch] Working on old copies
> A state lies in the queue with the costs 7 and later 5. If the 7 is not skipped when it comes out, all its neighbours are looked at again. The answer stays right, but the time multiplies. Compare with the stored distance first.

> [!watch] Closing states with a guess that is admissible but not consistent.
> A state expanded too early can later receive a better cost. Either allow it to be reopened or prove consistency.

> [!watch] Running IDA* on a puzzle without a solution
> Half of all positions of the 15-puzzle cannot be solved. The bound then grows from 40 to 42, 44 and so on, and each round takes many times longer than the last. The program never says "no". Test the parity of the position first.

> [!watch] Raising the bound by a guessed step.
> Raising by two is valid only when every score has the same parity. Otherwise take the smallest cut score, or raise by one with integer costs.

> [!watch] Taking back the last move
> Up, down, up, down: every second step returns to the same position. With four directions the tree grows by the factor 4 instead of 3 for each level, after 20 levels that is 300 times as large. Hand over the last move, and leave out its reverse.

> [!watch] Computing the estimate from scratch
> On a 4 by 4 board you add up 15 distances at every position. But a move shifts **one** tile, and only its distance changes by 1. Update the old value: 2 steps instead of 15.

### Check yourself

What does admissible mean?

<details class="answer">
<summary>Compare with the truth.</summary>

The estimate is never larger than the true remaining cost. Then a cheaper way is never thrown away because it looks too expensive, and the first goal taken out is the best.

</details>

What is A* when the guess is always zero?

<details class="answer">
<summary>Look at the key.</summary>

Dijkstra's algorithm, since the queue is ordered by cost so far only.

</details>

Is the larger of two admissible guesses admissible?

<details class="answer">
<summary>Each is at most the truth.</summary>

Yes. The larger one is still at most the truth, and it prunes at least as much.

</details>

Is the sum of two admissible guesses admissible?

<details class="answer">
<summary>Think about double counting.</summary>

Not in general. It is safe only when no single move is counted by both, as with disjoint groups of tiles.

</details>

Why does IDA* find a shortest solution?

<details class="answer">
<summary>Look at the earlier rounds.</summary>

Each smaller bound was searched completely, and the guess never cuts a route whose real length fits the bound.

</details>

Why is IDA* poor on an open grid?

<details class="answer">
<summary>Count paths, not cells.</summary>

The number of monotone paths grows exponentially with the grid size, and IDA* does not remember visited cells.

</details>

Does a better guess ever change the answer?

<details class="answer">
<summary>Safety is the only requirement.</summary>

No. Every admissible guess gives the same optimal cost. Only the work differs.

</details>

### Change one thing

Suppose the courier may stop at the customer only after visiting a locker somewhere on the map. The state is now the cell together with one bit that says whether the locker was visited. The guess must respect the new rule. Before the visit it can be the distance to the locker plus the distance from the locker to the customer. After the visit it is the distance to the customer. Both are lower bounds, and the search itself does not change at all. This is the usual pattern: enlarge the state, then find a relaxed version to bound it.

### Variants and extensions

**Weighted A*** multiplies the guess by a factor above one. It is faster and may return a route up to that factor worse than the best, when the original guess is consistent. It is useful in heuristic contests and wrong where the exact optimum is required.

**Pattern databases** precompute exact costs for a small part of the puzzle, such as only four of the tiles, and use them as guesses. Adding disjoint databases that count only their own tiles' moves stays admissible.

**Potentials** give another view. With a consistent guess, replacing each edge cost w by w minus h(u) plus h(v) gives non-negative costs, and Dijkstra on the new costs is exactly A*.

**Branch and bound** for optimisation problems is the same idea turned around: an optimistic bound on a partial solution lets the search abandon it.

### Quick recap

A* orders states by cost paid plus a safe guess, and returns when the goal is popped. A safe guess never exceeds the truth, and a consistent one never drops faster than the edge costs. IDA* replaces the queue with repeated depth first searches under a rising bound, trading repeated work for tiny memory. The quality of the guess decides almost everything about the running time.
