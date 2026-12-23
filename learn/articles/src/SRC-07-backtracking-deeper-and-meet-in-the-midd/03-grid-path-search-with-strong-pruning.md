---
id: SRC-07.03
title: "Grid path search with strong pruning"
level: L3
hard: false
prereqs: [SRC-07.01]
cues: ["grid path search", "self-avoiding walk", "count paths of exact length", "path must not revisit a cell", "parity of a grid walk", "manhattan distance bound", "not enough moves left", "flood fill bound", "reachable cells bound", "longest path on a small grid", "snake on a grid", "backtracking on a grid with walls", "bit mask grid", "prune by distance to target", "checkerboard colouring", "walk of exactly k steps"]
---

> [!story] The hiker with a pedometer
> Imran has a day-pass to walk from the car park to a lighthouse, and the pass says the walk must take exactly 7 moves on a square grid of paths, counting each step to a neighbouring square. His pedometer shows how many steps he has taken. Halfway along he stands four squares from the lighthouse with only two steps left. He does not need to try anything: two steps cannot cover four squares. Later he notices something stranger. The lighthouse is five squares from the car park, and 7 minus 5 is an even number, so a 7-move walk is possible. If the pass had said 6 moves, he could stop planning at the car park, because on a grid every step switches between "odd" and "even" squares, and no wandering can fix that.

Searches on a grid are the most common backtracking problems because the picture is easy to draw and the number of walks explodes quickly. A 6 by 6 board holds millions of self-avoiding walks. Two cheap facts remove most of them: a walk cannot be shorter than the straight distance to the target, and a walk can only be as long as the number of squares it can still reach. This article shows the three bounds that do the work, **distance**, **parity** and **reachable cells**, and the bit-mask trick that makes the last one fast.

### The picture: a pedometer on a checkerboard

> [!picture] Compare steps left with distance to go
> At every square the hiker compares two numbers: the steps he has left and the distance to the lighthouse. The walk is only worth continuing if the first is at least the second, and if their difference is even.
>
> | On the path | In the search |
> |---|---|
> | the pedometer's steps left | `L - steps` |
> | the distance to the lighthouse, ignoring obstacles | the Manhattan distance `|r - tr| + |c - tc|` |
> | the distance around hedges and walls | the shortest-path distance from a breadth-first search from T |
> | squares alternate dark and light, as on a chess board | the parity of `r + c` changes with each move |
> | "I cannot get there in time" | return 0 for this branch |
> | the hiker can only still visit what he can reach | the flood-fill count of free squares |

![A five by five grid. A walker with seven moves to go from S to T. Cell A is reached after four moves with three left and distance three, so it is kept. Cell B has distance five with three moves left, so it is cut.](img/pedometer.svg)

The trace lists the squares a walker could stand on, how many moves are left and the distance to T. The target is at row 2, column 3, and the start is at row 0, column 0.

{{trace: SRC-07/parity.trace.md}}

Every row keeps going except the one at row 4, column 0: after 4 moves it has 3 left and stands 5 away, so it is cut. The paragraph under the table adds the parity fact: with `L = 7` the difference `7 - 5 = 2` is even, but with `L = 6` it would be 1 and odd, so no walk of exactly 6 moves exists. The search would stop before the first move.

### The idea in plain words

**Bound 1, enough moves.** From a square at distance `dist` from T, a walk needs at least `dist` more moves. If `L - steps < dist`, nothing below this square can reach T in time. This is a lower bound on the remaining moves (compare [[SRC-07.01]]), and it is safe because no walk can be shorter than the shortest path.

**Which distance.** Two choices:

- **Manhattan distance** `|r - tr| + |c - tc|`. It ignores walls and costs nothing. It is a lower bound for the true distance, so it is safe.
- **True distance around the walls**, from one breadth-first search from T before the main search starts. It is exact when the walker is allowed to revisit squares, and it is a safe lower bound when the walker may not. It costs `O(h·w)` once, and every call is a table look-up.

The stronger bound cuts more. When the walls make a pocket or a detour, the gap between the two can be large.

**Bound 2, parity.** Colour the grid like a chess board. Each move goes from a dark square to a light one or back. After `k` moves the walker is on the starting colour if `k` is even and on the other colour if `k` is odd. To end on T after exactly `L` moves, the colour of T must match: `L` and the start-to-T distance must be both even or both odd. The difference `L - dist` is the same at every square of a valid walk, because every move lowers the moves-left by one and changes the distance by exactly one. So one check at the start is enough, and it is the same check as `(L - dist)` is even at every later square.

**Bound 3, reachable squares.** If the task is to find the *longest* walk, what bounds the best walk from here? The number of free squares the head can still reach through squares that are not yet on the walk. A walk cannot visit a square it cannot reach. So `steps + reachable <= best` means no longer walk exists below this call. The count is one flood fill (breadth-first or depth-first) from the head, and it also catches the case where the walker has cut the board in two and will leave a whole room unvisited.

**How much work does a cut save?** A parity check and a distance lookup each take constant time after preparation. A flood fill can visit all 36 cells on a 6 by 6 board. If it prevents thousands of calls, that is a bargain. Near a leaf, checking the only possible next step can be cheaper.

**Count the head once.** Imagine a snake already occupying four cells. From the head a fill reaches the head itself and two unused cells. The snake can grow to at most six cells, or five moves. The program starts at zero moves, so `steps` is 3 here. The mask in the contest code has three set bits, so subtract one before adding to `steps`. The upper bound is `3 + 3 - 1 = 5` moves. The bound is optimistic because the two unused cells might lie on different branches that a single snake cannot visit together.

### A tiny example by hand

A 3 by 3 board with no walls, S in the top left corner, T in the bottom right corner, `L = 4`.

- The distance from S to T is 4. `L - dist = 0` is even. Parity passes.
- At any square, moves left must be at least the distance. The walker may only move right or down, since each other move would make the distance grow while the moves left shrink.
- The count of such walks is the number of ways to choose which 2 of the 4 moves are "down": `C(4,2) = 6`. (The same argument as for choosing positions in a sequence; you will meet it properly in [[CMB-01]].)

With `L = 6` the parity test passes (6 - 4 = 2). The extra two moves must be spent on one step away from T and back towards it, such as a detour around a square. A hand count finds 4 walks that never visit a square twice. With `L = 5` the parity test fails and the answer is 0 straight away.

### The precise version

Two small pieces of code. First, the reach test: whether a square at distance `dist` can still reach T with `left` moves, including parity.

{{code: SRC-07/snippets.cpp region=reach-test}}

Second, the reachable-squares bound with a 64-bit mask. On a board of at most 64 squares, every set of squares is one `unsigned long long`, bit `r·w + c`. Spreading from a set of squares by one step in the four directions is a few shifts, with the first and last columns masked so that a shift does not wrap to the next row. When `w == 64`, the board has one row: skip the vertical shifts, because shifting a 64-bit value by 64 is undefined in C++.

{{code: SRC-07/snippets.cpp region=flood-mask}}

Rules to remember:

1. **Check the end square first.** Arriving at T with `steps == L` counts as one walk. Arriving with another number of steps counts as none. In both cases return, because the walk cannot continue through T and come back (T is already on the walk).
2. **Mark and unmark.** Set the visited flag before the recursive call and clear it after. Walls count as visited from the start.
3. **Order the tests.** Parity and distance first, since they are free, then the loop. A flood fill goes before the loop, never inside it.
4. **Use the right shift guards.** `front << 1` wraps from the last column of row `r` into the first column of row `r + 1`. Mask the result with `~leftCol`. Likewise `front >> 1` with `~rightCol`. If `w < 64`, vertical shifts by `w` safely drop bits beyond the top or bottom. If `w == 64`, skip them: a shift by 64 is undefined.
5. **Restart the count for the head.** The flood fill from the head includes the head itself. Subtract one, or start from the neighbours.

### Why it works

**In one breath.** Each bound says "no completion below here is possible" or "no better completion is possible", and each is true because it is a fact about every walk on the grid, not only the ones the search would have tried.

**The full argument.**

*Claim 1: a walk with `m` moves left from a square at distance `d` needs `m >= d`.* A single move changes either the row or the column by one, so it changes the Manhattan distance by at most one. To bring the distance from `d` to 0 takes at least `d` moves. The distance around walls is at least the Manhattan distance, since a path around walls is also a path through the open board, so the claim is only stronger with it.

*Claim 2: a walk of exactly `L` moves from S to T needs `L ≡ dist(S, T) (mod 2)`.* Each move changes `r + c` by +1 or -1. After `L` moves the value `r + c` has changed by a number with the same parity as `L`. At T the value is `tr + tc`, and `tr + tc - sr - sc` has the same parity as `|tr - sr| + |tc - sc|`, because `|x|` and `x` differ by an even amount. So the parities of `L` and of the distance agree, or the walk does not exist. The same holds when the distance is measured around walls, since that is also a path of grid moves.

*Claim 3: a walk from the head can only visit squares reachable from the head through free squares.* Each square on the future walk is joined to the head by the earlier part of the future walk, which uses only free squares. So the number of squares it can visit is at most the number reached by the flood fill, and `steps + reachable` is an upper bound on the moves of any walk below this call. If it is `<= best`, nothing longer than `best` lies below.

**Check on the tiny example.** On the 3 by 3 board with `L = 4`, a first move up or left from S leaves the board, and the move to a square already on the walk is blocked. So of the four possible first moves only right and down remain, which is the count of monotone paths.

### What it costs

For a board with `n` squares the number of self-avoiding walks grows roughly like `2.6^n`, so even a 6 by 6 board has far too many to count one by one. The bounds change the base of that growth, not the form. The table below was produced by a program that counts the calls on a 6 by 6 board with a pocket of walls around T, with a target in a pocket so that the true distance is twice the Manhattan one.

{{code: SRC-07/pathcalls.run.md}}

The answer is the same in all three columns, and the program checks it. With no pruning the search makes 54 calls for `L = 8` and 2,094 for `L = 14`. Manhattan distance cuts those to 24 and 805. The true distance cuts them to 15 and 735. The gap between the last two columns is small here but grows as the walls get twistier. On a board with a long wall between S and T, the Manhattan bound is almost no help while the true distance is decisive.

### Example problem E1: walks of an exact length

> **Problem.** On an `h` by `w` board (`2 <= h, w <= 6`) some squares are walls. A walker starts at S and walks up, down, left or right, one square per move, never stepping on a wall or on a square it has already visited. Count the walks that arrive at T after exactly `L` moves (`1 <= L <= 20`). A walk ends the moment it reaches T.
>
> Sample input: `3 3 4` and the rows `S..`, `...`, `..T`. Sample output: `6`.

**Plan.**
1. **State.** Position, number of moves used, and a `seen` table. Walls are never entered.
2. **Parity at the start.** If `L - dist(S, T)` is odd, print 0.
3. **Distance at every square.** If the moves left are fewer than the distance to T, return 0.
4. **Count.** Reaching T counts one walk if exactly `L` moves were used.

{{code: SRC-07/walks.teach.cpp region=solve}}

The program was compared with a plain search that has no pruning and only stops at `L` moves. The random inputs have a height and width from 2 to 5, `L` from 1 to 12, and between 0 and 39 per cent of the squares as walls. S and T are random squares. The hand-made inputs include a 2 by 2 board, a one-move walk, a 3 by 3 board with `L` = 4, 6 and 8, a 3 by 3 board with a wall in the middle, a 4 by 4 board with two walls, a 4 by 4 board where the difference `L - dist` is odd (answer 0), an empty 6 by 6 board with `L = 10` and `L = 12`, and a 5 by 5 board with `L = 12`.

**Cost.** Each call does a handful of operations. The number of calls is shown in the table above.

**Contest version.** Replace the Manhattan distance by the exact distance around the walls, from one breadth-first search from T, and check the parity once with that distance.

{{code: SRC-07/walks.contest.cpp region=snippet}}

### Example problem E2: the longest snake

> **Problem.** On an `h` by `w` board (`1 <= h, w <= 6`) some squares are walls. A snake starts at S, moves one square at a time up, down, left or right, and can never enter a wall or a square it has visited. Find the largest number of moves it can make.
>
> Sample input: `3 3` and the rows `S..`, `...`, `...`. Sample output: `8`.

The snake can visit all nine squares, which is 8 moves. If S is moved to the top middle the best is 7.

**Plan.**
1. **Walk.** Depth-first search over all walks from S, with `best` updated at every call.
2. **Bound.** Before the loop, flood-fill the free squares that the head can still reach, and return if `steps + reachable <= best`.
3. **Good first walks.** The loop order (up, down, left, right) is fixed. A better first walk would give a better `best` earlier, which is the idea of [[SRC-07.02]]. A rule such as "try the neighbour with the fewest free neighbours first" often finds long walks early.

{{code: SRC-07/snake.teach.cpp region=solve}}

The program was compared with a plain depth-first search without the bound, on boards of at most 20 squares. The random inputs have between 0 and 44 per cent of the squares as walls. The hand-made inputs include a 1 by 1 board, a single row with S at the end and with S in the second place, a 2 by 2 board with two walls, 3 by 3 boards with S in a corner and in the middle of the top row, a 4 by 4 board, a 4 by 5 board with S inside, a 3 by 3 board whose two walls split it, and a 5 by 4 board with walls.

**Cost.** One flood fill costs `O(h·w)` per call. A walk that seals off a room is cut as soon as it does so, because the squares of the sealed room stop counting.

**Contest version.** On a board of at most 64 squares the whole board is one 64-bit mask, and the flood fill becomes a loop of shifts. The tests `steps + popcount(spread) - 1 <= best` replace the explicit stack and the mark array.

{{code: SRC-07/snake.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] The hiker can look around and reason
> The hiker sees the whole map and knows at a glance that a pocket is a dead end. The search sees only the cell it stands on, plus what you compute.
>
> | The hiker says | The search must also handle |
> |---|---|
> | "this is a dead end" | detected only by a flood fill or a count of free neighbours |
> | I never walk on my own footprints | an explicit `seen` table, set and cleared around every call |
> | walls are in my way | walls are squares marked as already used |
> | the distance is as the crow flies | the true distance around walls needs a breadth-first search |
> | a longer walk is more steps of the same kind | longer walks are exponentially more numerous, so the bounds matter more |

### Mistakes and misconceptions

> [!watch] Parity is a test, not a cut at every call
> The difference `L - dist` stays the same along a walk. It does not need to be re-checked at every square when the distance is exact, and it would be wasted work. It does need a check at the start, and a missing check means the search runs to the end on an impossible question.

> [!watch] Using the Manhattan distance as an exact distance
> Around a wall the real path is longer. A bound that uses the Manhattan distance is safe but weak. A bound that uses the Manhattan distance and *claims* it is the real length is wrong, and the program will count walks that are not walks.

> [!watch] A wrap-around shift
> `front << 1` moves the last column of one row onto the first column of the next. Without the column masks a mask-based flood fill leaks through the board edge, and the bound is too large (still safe, but weak) or the neighbour test finds a neighbour that is not there.

> [!watch] Forgetting to mark T as the end
> In the counting problem a walk ends at T. If the search keeps going from T, it may leave and come back, or count a walk of the wrong length. Return as soon as T is reached.

> [!watch] Forgetting to unmark
> The `seen` flag must be cleared on the way back, or the second branch sees a board full of footprints. Set and clear in matching pairs, around the call.

> [!watch] A flood fill inside the loop
> A flood fill before the loop costs one scan per call. One inside the loop costs four. Do the check once and return early.

> [!watch] Counting squares in place of moves
> On a board with 1 row and 3 squares, the walk from one end to the other has 2 moves but visits 3 squares. If `steps` starts at 1 for the start square, the search compares squares with a limit in moves, and right walks are cut. Write next to the variable which of the two it counts, and test on this tiny board.

### Check yourself

**1. Which cuts?** The walker is at distance 6 from T with 5 moves left. Which bound fires?

<details class="answer">
<summary>Show answer</summary>

Bound 1: five moves cannot cover a distance of six. Return 0. Parity is also off here (5 - 6 = -1 is odd), but the distance test already catches it.

</details>

**2. Parity.** On an open board the start is at (1, 1), T is at (4, 5) and `L = 10`. Is there a walk of exactly 10 moves?

<details class="answer">
<summary>Show answer</summary>

The distance is `3 + 4 = 7`. The difference `10 - 7 = 3` is odd, so no walk of exactly 10 moves exists, even on an empty board. The answer is 0 without any search.

</details>

**3. Why does the parity of the difference never change?** Show it in one line.

<details class="answer">
<summary>Show answer</summary>

Each move lowers the moves left by exactly one, and changes the distance by exactly one (towards or away). So `left - dist` changes by 0 or 2 on every move: its parity is fixed.

</details>

**4. Which distance?** A wall of five squares separates S from T except at one end. Manhattan distance says 4. Which bound cuts more, and why?

<details class="answer">
<summary>Show answer</summary>

The true distance around the wall, which may be 10 or more. At a square beside the wall the Manhattan bound sees "4 moves needed" and allows walks that bounce into the wall. The true distance sees "10 needed" and cuts them if fewer moves are left. The stronger the walls, the bigger the gap.

</details>

**5. Spot the bug.** A mask flood fill uses `front << 1 | front >> 1 | front << w | front >> w` and nothing else. On a board with `w = 4` the head is on the right edge. What goes wrong?

<details class="answer">
<summary>Show answer</summary>

`front << 1` moves the head one bit up, which is the first square of the next row. The spread leaks through the board edge, so the program thinks squares are reachable that are not. The fix is `(front << 1) & ~leftCol` and `(front >> 1) & ~rightCol`, where the masks hold the bits of the first and the last column.

</details>

**6. Counting or best?** The bound `steps + reachable <= best` is used in E2. Can it be used in E1, where we count the walks?

<details class="answer">
<summary>Show answer</summary>

No. There is no `best` in a counting problem, and a cut against any value would remove walks that must be counted. E1 uses only the distance and the parity, which are facts about whether any walk exists below, not about how good it is.

</details>

### Variants and extensions

- **Different step sets.** A knight, a king, or a hex board change the distance and the parity rule. A king move can change `r + c` by 0, so there is no parity cut for a king.
- **Cut off the room.** Besides the flood-fill count, check whether the free squares are still connected. If the walk has split the board, one part can never be visited, and a longest-walk search can stop at once.
- **Stopping early.** If you only need to know whether a walk of length `L` exists, return as soon as the first one is found. The bounds then also help to find it sooner.
- **Weights.** If every square has a cost and you want the cheapest walk, the same ideas apply with the cost so far plus the distance to T as the bound ([[SRC-07.01]]).
- **Bigger boards.** Past about 60 squares the 64-bit mask no longer fits. Use two masks, or `bitset`.

### What to practise next

- Continue with [[SRC-07.04]]: heuristics, where the "distance to go" is only an estimate, and the search deepens until the estimate is exact enough.
- Add a call counter to a path search of your own and compare the three bounds.
- Try the snake search with the loop in a different order, as in [[SRC-07.02]], and see whether the count of calls changes.

### Quick recap

- On a grid, a walk needs at least the distance to T in moves, and the exact length must have the same parity as that distance.
- Parity is a single check at the start. Distance is checked at every square.
- For the longest walk, the flood-fill count of free squares bounds what the walk can still reach.
- A 64-bit mask makes the flood fill a few shifts; guard the edge columns and skip vertical shifts when `w == 64`.
- The true distance around walls (from one breadth-first search) is stronger than the Manhattan distance.
