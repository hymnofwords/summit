---
id: SRC-07.04
title: "Heuristic functions"
level: L3
hard: false
prereqs: [SRC-07.01]
cues: ["heuristic function", "admissible heuristic", "estimate of the remaining cost", "iterative deepening a star", "IDA star", "A star search", "eight puzzle", "sliding tile puzzle", "manhattan distance of tiles", "misplaced tiles", "solvable by inversion parity", "branch and bound with an estimate", "cheapest incoming edge bound", "lower bound for a tour", "estimate never too large", "search with a guess of the distance to go"]
---

> [!story] The satnav's straight line
> Mei Ling is driving to a seaside town she has never visited, and the road network is a tangle. Her satnav shows one extra number at every junction: the straight-line distance to the town. The number is a guess, since roads bend, but it has one useful property. The real drive can never be shorter than the straight line. When she stands at a junction 14 km from the town as the crow flies and her budget for the trip is 12 km, she does not need to explore the roads from there. When two junctions are both within budget, she tries the one with the smaller guess first. The guess is never exact. It is only never too optimistic in the wrong direction, and that is enough to make the search safe and quick.

In [[SRC-07.01]] the bound was "the least the rest can cost". Here we give that bound a name, a **heuristic**: a cheap function of the current state that estimates the cost still to pay. This article is about how to design one, the one property it needs to keep the answer correct, and how to use it in the two shapes that matter in contests: a depth-first search with a rising limit (called *iterative deepening A star*, or IDA star) and a branch and bound for a tour.

### The picture: the straight line on the satnav

> [!picture] A guess that is never too big
> The satnav's number is a lower bound on the rest of the journey. The search uses it twice: to drop branches that cannot fit the budget, and to try the promising ones first.
>
> | On the road | In the search |
> |---|---|
> | the straight-line distance to the town | the heuristic `h(state)` |
> | the distance driven so far | the cost so far `g(state)` |
> | the budget for the whole trip | the current limit |
> | "driven + straight line is over the budget" | `g + h > limit`: cut this branch |
> | no road is shorter than the straight line | `h` never exceeds the true remaining cost: *admissible* |
> | the smallest overshoot seen in a failed attempt | the next limit |

![Three rounds of iterative deepening with limits 10, 12 and 14. The numbers of boards looked at are 13, 38 and 130; the last round finds the solution.](img/rounds.svg)

The trace runs this on a real eight-puzzle board. Each round is a depth-first search with a limit on `moves + estimate`. A round that fails reports the smallest total that went over the limit, and that is the limit of the next round.

{{trace: SRC-07/ida.trace.md}}

The estimate of the starting board is 10, so the first round has limit 10 and finds no solution. The cheapest cut it saw was 12 (the totals move in steps of two for a reason explained below), so the second round has limit 12. The third round has limit 14 and finds the goal. Each round looks at more boards than the last, but the whole run is under two hundred boards.

### The idea in plain words

**A heuristic is an estimate of the cost to go.** Write `g` for the cost already paid and `h` for the estimate of the rest. The quantity `f = g + h` is the best guess of the total cost of a solution through this state.

**The one property: admissible.** The estimate must never be larger than the true remaining cost, for any state. That is the safe-bound rule of [[SRC-07.01]] again, in new clothes. When this holds, a state whose `f` is over the limit really cannot lead to a solution within the limit, so the cut is safe. And the first solution found by a search with increasing limits is a cheapest one, because every smaller limit has already failed.

**Designing an estimate by relaxing the rules.** The easiest way to get an admissible estimate is to solve an *easier* version of the problem exactly, since an easier problem never costs more. For the sliding-tile puzzle:

- *Allow a tile to jump to any square.* Then every misplaced tile needs one move, and the estimate is the **number of misplaced tiles**. Each misplaced tile needs at least one real move, so the true cost is at least this.
- *Allow a tile to slide over other tiles.* Then each tile needs as many moves as its row and column distances to its home, and the estimate is the sum of the **Manhattan distances**. In the real puzzle a tile can be blocked, so it needs at least that many.

The second relaxation is closer to the truth, so it is a stronger estimate: it is never smaller than the first. Look at what that does in the table below.

**Iterative deepening.** In a puzzle with unit-cost moves, breadth-first search finds a shortest solution but can keep many states in memory. IDA* searches one path at a time. In each round it cuts paths whose estimated total cost exceeds a limit. Start with the estimate at the root. If the round fails, try the smallest total that was cut. The same prefixes can be visited again, trading extra work for a smaller search stack.

**Parity of moves.** On the eight puzzle each move changes the Manhattan estimate by exactly one, up or down, and moves the blank to a square of the other colour. So the total `g + h` changes by 0 or 2 and its parity never changes. That is why the limits in the trace went 10, 12, 14. You can raise the limit by two, not by one, and nothing is lost.

**Solvable or not.** Half of all arrangements of the tiles cannot be turned into the goal. For the 3 by 3 board the test is the number of *inversions*: pairs of tiles (not counting the blank) that are in the wrong order when read row by row. A sideways move does not change the reading order. An up or down move jumps one tile over two others and changes the inversion count by 0 or 2. So the parity of the inversion count never changes, and the goal has 0 inversions. A board with an odd count is unsolvable. Without this test, the search on such a board would run forever.

### A tiny example by hand

Start: `1 2 3 / 4 0 6 / 7 5 8`. The goal is `1 2 3 / 4 5 6 / 7 8 0`.

- Misplaced tiles: 5 and 8 are away from home, so 2. (The blank is not counted.)
- Manhattan distances: tile 5 stands at row 2, column 1, its home is row 1, column 1: distance 1. Tile 8 stands at row 2, column 2, home is row 2, column 1: distance 1. Total 2.
- The real answer is 2 moves: slide 5 up, then 8 left. The estimate is exact here.

On a harder board the estimate is below the true value, and the search does the extra work in rounds. In the trace above the estimate was 10 and the real answer 14.

### The precise version

The iterative-deepening loop is the same for every problem. It takes a function `search(limit)` that returns -1 when it finds a solution and otherwise the smallest total cost that went over the limit.

{{code: SRC-07/snippets.cpp region=deepening}}

Rules to remember:

1. **Return the overshoot.** When a branch is cut because `g + h > limit`, return `g + h` and let the caller keep the smallest. That value is the next limit. Do not add one to the limit and try again, since that wastes rounds.
2. **Update** `h` **incrementally.** When one tile moves, only its own distance changes. The estimate of the child is the old estimate plus `away(tile, blank) - away(tile, to)`. Recomputing the whole sum at every call costs nine times as much.
3. **Never undo the last move.** Remember the cell the blank came from and skip it. It removes the pointless back-and-forth moves for free.
4. **Test solvability first.** One quick inversion count, and an odd count prints `-1`.
5. **Stop when** `h = 0`. In the eight puzzle `h = 0` means every tile is home, which means the blank is home too.

### Why it works

**In one breath.** Each unsuccessful round rules out solutions up to its limit. A safe estimate lets us raise that limit without skipping the optimum.

**The full argument.**

*Claim 1. A round with limit T succeeds exactly when some solution costs at most T.* Assume a nonnegative estimate h that never exceeds the true remaining cost, so h is zero at a goal. Check the limit before accepting a goal. A goal that passes has actual cost at most T.

For the other direction, follow a cheapest solution of cost c at most T. At any prefix, let g be the actual cost so far. The rest of this particular solution costs c − g. Since h cannot exceed the cheapest remaining cost, it cannot exceed c − g either. Therefore g + h is at most c at **every prefix**. No cutoff blocks this solution. This argument uses accumulated cost, so it also applies when different moves have different positive costs.

*Claim 2. The next limit cannot jump over the optimum.* Suppose a round fails although a solution exists. Look at the first cutoff along an optimal path. Its estimated total exceeds T and is at most the optimum by the argument above. The smallest rejected total across the whole search is no larger. Using that value as the next limit makes progress without passing the optimum. In these finite puzzles, positive integer costs give finite depth within each limit.

*Conclusion.* The first successful round has limit `T` such that no cheaper solution exists (by Claim 2 for the earlier rounds) and a solution of cost `<= T` exists (Claim 1). Its cost is exactly the limit, since if the solution cost less, an earlier round would have found it.

For the tour search the argument is the one in [[SRC-07.01]]: a safe lower bound never cuts the optimum.

**Check on the tiny example.** The estimate 2 is also the true cost, so round 1 with limit 2 finds the solution at once.

### What it costs

The stronger the estimate, the fewer boards are looked at. The table below counts the boards seen by a search on one board for each solution length, with no estimate at all, with misplaced tiles, and with Manhattan distances.

{{code: SRC-07/heuristic.run.md}}

At 14 moves the plain search looks at about 21,000 boards, misplaced tiles need 756, and Manhattan distance needs 80. At 18 moves, plain search was not even run, the weaker estimate looks at 5,579 boards, and the stronger one at 92. At 22 moves it is 43,276 against 1,596. The numbers rise in jumps, since each board is one particular random board, but the gap between the columns is the lesson: a better estimate is worth far more than a faster computer.

### Example problem E1: the sliding-tile puzzle

> **Problem.** A 3 by 3 board holds the tiles 1 to 8 and one empty square (0). A move slides a tile that is next to the empty square into it. Print the least number of moves that turns the board into `1 2 3 / 4 5 6 / 7 8 0`, or `-1` if it cannot be done.
>
> Sample input: `8 1 3`, `4 0 2`, `7 6 5`. Sample output: `14`.

**Plan.**
1. **Check solvability.** Count inversions among the tiles; odd means print `-1`.
2. **Estimate.** The sum of the Manhattan distances of the tiles, updated by one subtraction per move.
3. **Deepen.** Start with the limit equal to the estimate. In each round, cut a branch when `moves + estimate` exceeds the limit, remember the smallest value that was cut, and stop when the estimate reaches 0.

{{code: SRC-07/puzzle8.teach.cpp region=solve}}

The program was compared with a breadth-first search over all 181,440 reachable boards. The random inputs are one third completely shuffled boards (half of them unsolvable), one third boards reached by up to 11 random moves from the goal, and one third by up to 59 random moves. The hand-made inputs include the solved board, a board one move away, a board two moves away, an unsolvable board with two tiles swapped, two boards that need 31 moves (the hardest possible), and a few more.

**Cost.** A round visits all boards with `f` at most the limit. The tables above show the numbers.

**Contest version.** Put the distances in a table `md[tile][cell]`, so that updating the estimate is two look-ups.

{{code: SRC-07/puzzle8.contest.cpp region=snippet}}

If many boards are asked, with the same goal, a single breadth-first search from the goal over all 181,440 states answers every query by one look-up. IDA star is the tool for a board too big to enumerate.

### Example problem E2: the shortest tour

> **Problem.** There are `n` cities (`2 <= n <= 12`) and a cost `d[i][j]` to go from city `i` to city `j` (the costs are positive and need not be the same in both directions). Find the cheapest tour that starts at city 0, visits every other city exactly once and returns to city 0.
>
> Sample input: `4` and the rows `0 10 15 20`, `10 0 35 25`, `15 35 0 30`, `20 25 30 0`. Sample output: `80`.

**Plan.**
1. **Estimate.** Every city is entered exactly once (city 0 when the tour comes home), and each entry costs at least the cheapest edge entering that city. So the cost of the rest is at least the sum of these cheapest edges over the cities still to be entered. This is a relaxation: it forgets that two cities cannot both use the same edge.
2. **Search.** Extend the tour city by city; cut when `cost + estimate >= best`.
3. **Order.** Try the nearest unvisited city first, so that good tours are found early ([[SRC-07.02]]).

{{code: SRC-07/tsp.teach.cpp region=solve}}

The program was compared with a brute-force program that tries every order of the cities, on up to 9 cities. The random inputs have 2 to 8 cities, costs between 1 and 3, 1 and 20 or 1 and 1,000, and half of them are symmetric. The hand-made inputs include two cities with equal costs, two cities where the two directions cost 1 and 1,000, three cities with equal costs, nine cities whose costs are all equal (all 1 or all 1,000), a random matrix of nine cities, costs equal to the difference of the numbers, and two patterned matrices.

**Cost.** In the worst case, all `(n - 1)!` tours. The bound removes most of them on ordinary data, but not on data where all costs are equal, because then no tour is cheaper than another and nothing is cut after the first.

**Contest version.** For `n` up to about 15 or 16, the subset table needs no search at all: the cheapest way to start at city 0, visit exactly the cities of a set and stand at city `v`.

{{code: SRC-07/tsp.contest.cpp region=snippet}}

It runs in `O(2^n · n^2)` time and does not depend on the data. The search with a good estimate can be faster on easy data and is the only choice when the state does not fit a table. Know both.

### Where the picture breaks

> [!picture] The satnav knows the geography
> The straight-line distance comes free from the map. In a search the estimate has to be designed for the problem, and each design costs time per call.
>
> | The satnav says | The search must also handle |
> |---|---|
> | the straight line is always available | an estimate must be derived from a relaxed problem, by you |
> | closer to the town is better | with a bad estimate the search is still correct, only slower |
> | the real drive is never shorter than the line | if the estimate is too big, the answer is wrong, not slower |
> | one number per junction | the estimate costs time at every call, so it should be updated, not recomputed |

### Mistakes and misconceptions

> [!watch] An estimate that is sometimes too large
> One state where `h` exceeds the true cost can cut the only solution, and the program prints a longer answer or none. Test the estimate by comparing the answer with a plain search on small inputs. All the suites in this article do that.

> [!watch] Raising the limit by one
> It is correct but wasteful. When a round fails, use the smallest overshoot as the next limit, so that every round has a chance to succeed.

> [!watch] Forgetting the solvability test
> The short loop assumes a solution exists. On the eight puzzle check inversion parity first. For a general finite search, distinguish a round that cut some branches from one that exhausted every possibility. If there was no cutoff and no goal, there is no larger threshold to try. Report failure instead of repeating the same round.

> [!watch] Recomputing the estimate from scratch
> A nine-tile sum at every call is nine times the work of updating one tile. Keep a running estimate and change it by the difference for the tile that moved.

> [!watch] Believing a stronger estimate always pays
> A more accurate estimate can cost more per call than it saves in calls. Misplaced tiles are cheaper per call than Manhattan distance but weaker. Measure both on the largest input you expect.

> [!watch] Mixing the bound and the order
> The estimate decides which branches are cut. The order of the neighbours decides how early a good answer is found. They help one another, but they are separate tools. Cutting needs a safe bound. Ordering needs only a sensible guess.

> [!watch] Adding two safe estimates
> Misplaced tiles and Manhattan distance are both never too large. Their **sum** can be: if one tile is one step from its place, it is `1 + 1 = 2`, but one move is enough. The search then cuts the right solution. Take the larger of the two. The maximum of two safe estimates is safe.

### Check yourself

**1. Admissible?** A student estimates a puzzle as "the number of misplaced tiles times 2". Is it admissible?

<details class="answer">
<summary>Show answer</summary>

No. A tile that is one move from home would cost 2 in the estimate and 1 in reality. The estimate exceeds the true cost, so a branch with that board could be cut though it holds the optimum.

</details>

**2. Which is stronger?** Misplaced tiles or Manhattan distance, and how can you tell without running anything?

<details class="answer">
<summary>Show answer</summary>

Manhattan distance. Every misplaced tile has distance at least 1, so the Manhattan sum is never smaller than the number of misplaced tiles. Both are admissible, so the larger is the better one: it cuts at least as much.

</details>

**3. Next limit.** A round with limit 10 cuts branches with totals 12, 14 and 12. What is the next limit, and why not 11?

<details class="answer">
<summary>Show answer</summary>

12, the smallest total that was cut. A limit of 11 would cut exactly the same branches, since no branch has a total of 11. It would fail and waste a round. (On the eight puzzle the totals also have a fixed parity, so 11 could never be a total at all.)

</details>

**4. Solvable?** The board is `1 2 3 / 4 5 6 / 8 7 0`. Is it solvable?

<details class="answer">
<summary>Show answer</summary>

No. Reading the tiles in order gives `1 2 3 4 5 6 8 7`, which has one inversion (8 before 7). One is odd, and the goal has none. Sliding tiles never changes the parity, so this board cannot reach the goal.

</details>

**5. Why the cheapest incoming edge?** In E2, why is "sum of the cheapest edge entering each unvisited city" a safe estimate?

<details class="answer">
<summary>Show answer</summary>

Each unvisited city must be entered once by some edge of the rest of the tour, and the home city is entered once at the end. An entry into a city costs at least its cheapest incoming edge. The rest of the tour pays one entry per such city, so it pays at least their sum. The real tour may be forced to use dearer edges, but never cheaper ones.

</details>

**6. When do you pick the subset table?** For `n = 14`, search with the estimate or the subset table?

<details class="answer">
<summary>Show answer</summary>

The table. It needs `2^14 · 14 = 229,376` states with `14` moves each, about three million steps, and does not depend on the data. The search could take far longer on adversarial costs such as all equal ones. Use the search when `n` is too large for the table and the data is not adversarial, or when the state cannot be put in a table.

</details>

### Variants and extensions

- **A star.** Keep the states in a priority queue ordered by `f` instead of searching depth-first. It looks at fewer states than IDA star but needs memory for all of them. IDA star is the contest choice, since the memory stays small and the code is short.
- **Pattern databases.** For a bigger sliding puzzle, precompute the exact cost of getting a subset of the tiles home and use that as the estimate. It is far stronger than the Manhattan sum.
- **Consistency.** An estimate is *consistent* when it never drops by more than the cost of one step. Manhattan distance is consistent. It means `f` never decreases along a path, which makes a priority-queue A star safe without re-opening states.
- **Weighted estimates.** Multiply `h` by a factor above 1 to find a good answer faster at the price of losing optimality. Used in practice, not in exact-answer problems.
- **Other relaxations.** For a tour, a minimum spanning tree of the unvisited cities is a stronger estimate than the cheapest incoming edges.

### What to practise next

- Continue with [[SRC-07.05]]: another way to beat exponential search, splitting it into two halves.
- Write the two estimates for the eight puzzle yourself and print the number of boards looked at, as the table does.
- Try the tour search with the cities visited in the plain order and see how many more calls it makes.

### Quick recap

- A heuristic estimates the cost still to pay; the search cuts a branch when `g + h` exceeds the limit.
- The estimate must never be larger than the truth (admissible). Too small only slows the search; too large breaks it.
- Get an admissible estimate by solving a relaxed version of the problem.
- Iterative deepening raises the limit to the smallest overshoot, finds a cheapest answer and uses little memory.
- Stronger estimates matter more than faster code, and an unsolvable input needs its own test.
