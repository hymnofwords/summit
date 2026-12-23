---
id: LNG-12.03
title: "dr/dc direction arrays"
level: L1
hard: false
prereqs: [LNG-12.02]
cues: ["4 directions", "8 directions", "neighbours", "dr dc", "dx dy", "knight moves", "turn right", "turn left"]
---

### Copy-paste misery on eight sides

Suppose you want to count how many `#` mines touch each empty cell `.` on a map.

Without direction arrays, beginners write eight almost identical blocks of code. Check `(r - 1, c)`, check `(r + 1, c)`, check `(r, c - 1)`, check `(r, c + 1)`, and four more diagonals. Eight copies mean eight chances to mistype a minus sign or drop a boundary guard.

In Principles of Algorithmic Problem Solving (Chapter 4), the author shrinks a 300-line chess solution down to fewer than 140 lines. The biggest cleanup replaces copy-pasted directional blocks with one direction table and one loop.

That trick is called `dr`/`dc` direction arrays. Once you learn it, every neighbour check shrinks to five clean lines.

> [!picture]
> **Everyday picture: a compass rose on a transparent card.** Print four spokes pointing Up, Right, Down, and Left onto clear plastic. Beside each spoke, write `(row change, col change)`: `U (-1, 0)`, `R (0, +1)`, `D (+1, 0)`, `L (0, -1)`. Drop the centre dot on any cell `(r, c)`. Read `(r + dr[d], c + dc[d])` for `d = 0..3` to visit all four neighbours without rewriting a single formula.
>
> | Compass card | C++ code |
> |---|---|
> | Centre dot resting on a square | Current cell `(r, c)` |
> | Four spokes `U, R, D, L` | Index `d = 0, 1, 2, 3` |
> | Row step printed on spoke `d` | `dr[d]` |
> | Column step printed on spoke `d` | `dc[d]` |
> | Candidate square pointed to | `(nr, nc) = (r + dr[d], c + dc[d])` |
> | Rotating the card 90° clockwise | `d = (d + 1) % 4` |

![dr and dc 4-direction compass showing U, R, D, L offsets and modulo 4 turning rules](img/dr-dc.svg)

### Where the picture breaks

A plastic compass works on any wide table, so every spoke always lands on paper. On a grid, placing the compass at `(0, 0)` points `U` to `(-1, 0)` and `L` to `(0, -1)` — outside the array. Direction arrays generate **candidate** neighbours only. You must check bounds before touching `g[nr][nc]`.

Spoke order matters too! List `U, D, L, R` instead of clockwise `U, R, D, L`, and `(d + 1) % 4` jumps from Up to Down instead of turning right. Whenever turning is involved, always order `dr` and `dc` clockwise.

### The three standard tables to memorise

Keep these three constant tables ready in your toolbox.

{{code: LNG-12/snippets.cpp region=dir-tables}}

Look at each one:

1. **4 cardinal neighbours (**`DR4`, `DC4`**)** share an edge (orthogonal adjacency). Clockwise order: `U, R, D, L`. Used in mazes, BFS on grids, and rook moves.
2. **8 neighbours (**`DR8`, `DC8`**)** share an edge or a corner (king moves). Clockwise order from North. Used in Minesweeper, Conway's Game of Life, and CP4-1 Section 4.2.5 Flood Fill.
3. **8 knight jumps (**`DRK`, `DCK`**)** list all `(±2, ±1)` and `(±1, ±2)` leaps.

Run a five-second sanity check whenever you type a table from memory:

- `DR4`/`DC4`: every pair has `|dr| + |dc| == 1`, and both sums equal `0`.
- `DR8`/`DC8`: every pair has `max(|dr|, |dc|) == 1` and is not `(0, 0)`, all 8 pairs differ, and both sums equal `0`.
- `DRK`/`DCK`: every pair has `|dr| + |dc| == 3` with `min(|dr|, |dc|) == 1`, and both sums equal `0`.

That quick check catches typos immediately, like typing `{-1, 1}` twice instead of `{-1, -1}` and `{-1, 1}`.

### Turning right, turning left, and reversing

With clockwise `0 = U, 1 = R, 2 = D, 3 = L`, turning takes one arithmetic line.

{{code: LNG-12/snippets.cpp region=turns}}

> [!why]
> **Why** `turnLeft` **adds** `3` **instead of subtracting** `1`: In C++, the remainder operator `%` keeps the sign of the left operand. So `(0 - 1) % 4` evaluates to `-1`, not `3`. On the next line, `dr[-1]` reads **before** the start of the array and triggers undefined behaviour. Adding `3` keeps the dividend non-negative for every `d` in `{0, 1, 2, 3}`, wrapping `0` safely to `3`.

See the real program output from `turn-demo.cpp`:

{{code: LNG-12/turn-demo.run.md}}

To turn backwards (180°), write `(d + 2) % 4`. Up (`0`) swaps with Down (`2`). Right (`1`) swaps with Left (`3`).

### Mapping direction letters to indices

Commands often arrive as letters like `'U'`, `'R'`, `'D'`, `'L'` (or `'N'`, `'E'`, `'S'`, `'W'`). Convert the letter into `d` once using a lookup string:

- `const string dirs = "URDL";`
- `int d = (int)dirs.find(ch);`
- `int nr = r + DR4[d], nc = c + DC4[d];`

To convert `d` back into a letter when printing, write `"URDL"[d]`. If the problem uses compass letters, swap `"URDL"` to `"NESW"`. The rest of your code stays identical.

### Worked example 1: Minesweeper 8-neighbour counting

Read `mines.teach.cpp`, which counts how many `#` mines surround every `.` cell using `DR8` and `DC8`.

{{code: LNG-12/mines.teach.cpp}}

Input file `mines.in`:

{{code: LNG-12/mines.in}}

Verified output of `mines.teach.cpp`:

{{code: LNG-12/mines.run.md}}

Trace cell `(1, 1)` across all 8 spokes:

| `d` | Compass | `dr[d]` | `dc[d]` | `(nr, nc)` | In bounds? | `g[nr][nc]` | Running `cnt` |
|---:|:---:|---:|---:|:---:|:---:|:---:|---:|
| 0 | N | -1 | 0 | `(0, 1)` | yes | `'#'` | 1 |
| 1 | NE | -1 | +1 | `(0, 2)` | yes | `'.'` | 1 |
| 2 | E | 0 | +1 | `(1, 2)` | yes | `'.'` | 1 |
| 3 | SE | +1 | +1 | `(2, 2)` | yes | `'#'` | 2 |
| 4 | S | +1 | 0 | `(2, 1)` | yes | `'.'` | 2 |
| 5 | SW | +1 | -1 | `(2, 0)` | yes | `'.'` | 2 |
| 6 | W | 0 | -1 | `(1, 0)` | yes | `'.'` | 2 |
| 7 | NW | -1 | -1 | `(0, 0)` | yes | `'.'` | 2 |

Final output at `(1, 1)` is `2`, matching the verified run output!

### Worked example 2: sliding rays for rooks, bishops, and queens

Direction arrays also simplify sliding pieces and laser beams. As PAPS Chapter 4 shows, repeatedly add `(dr, dc)` until you hit a wall or leave the board.

{{code: LNG-12/snippets.cpp region=ray-cast}}

Pass `(0, 1)` for a rightward rook ray. Pass `(1, 1)` for a down-right bishop ray. Call it inside a loop over all 8 pairs `(DR8[d], DC8[d])` for a queen. One 10-line function replaces eight copy-pasted loops.

### Writing 8 directions with a `-1..+1` double loop

When direction **order** does not matter, you can replace `DR8`/`DC8` with two tiny loops:

- `for (int dr = -1; dr <= 1; ++dr)`
- `for (int dc = -1; dc <= 1; ++dc)`
- `if (dr == 0 && dc == 0) continue;`

Use `DR4`/`DC4` or `DR8`/`DC8` whenever order matters (turning, printing names, tie-breaking). Use the `-1..+1` double loop when order does not matter and you want zero risk of mistyping an 8-element table.

### Custom direction sets (diagonals only, forward-only, hex grids)

Nothing restricts `dr`/`dc` to 4 or 8 directions. Any problem with fixed relative jumps fits the exact same pattern:

- **Diagonals only (bishop /** `X` **neighbours):** `DRD = {-1, -1, 1, 1}`, `DCD = {-1, 1, -1, 1}` (length 4).
- **Forward and right only (monotone grid walks):** `DR = {0, 1}`, `DC = {1, 0}` (length 2).
- **White chess pawn captures:** `DR = {-1, -1}`, `DC = {-1, 1}` (up-left and up-right).
- **Black chess pawn captures:** `DR = {1, 1}`, `DC = {-1, 1}` (down-left and down-right).
- **Distance-2 orthogonal jumps:** `DR = {-2, 0, 2, 0}`, `DC = {0, 2, 0, -2}` (length 4).

Look at what Principles of Algorithmic Problem Solving (Chapter 4) did with this idea. Instead of writing separate `rookMoves()`, `bishopMoves()`, `queenMoves()`, `kingMoves()`, and `knightMoves()` functions, one single helper `directionMoves(dirs, maxSteps, r, c)` handles **all five pieces!** Passing `maxSteps = 1` produces King and Knight moves; passing `maxSteps = 8` produces Rook, Bishop, and Queen moves.

### Using a `pair<int, int>` direction array vs parallel `dr`/`dc`

You will see two styles in C++ solutions:

1. **Parallel arrays:** `constexpr int dr[4] = {-1, 0, 1, 0}; constexpr int dc[4] = {0, 1, 0, -1};`
2. **Array of pairs:** `constexpr array<pair<int, int>, 4> DIRS = {{{-1, 0}, {0, 1}, {1, 0}, {0, -1}}};`

Both run at identical speed. Parallel arrays stay super short to type during a timed contest (`int nr = r + dr[d], nc = c + dc[d];`). Pairs shine when you want to pass a whole direction set into a helper function as one parameter (as PAPS Chapter 4 does with `const vii& D`).

Pick whichever style matches your habit and stick with it consistently inside a single solution.

### Turning by arbitrary multiples of 90° and counting opposite pairs

With clockwise `U = 0, R = 1, D = 2, L = 3`, turning `k` quarter-turns clockwise works even when `k` is huge or negative:

- `d = (d + int(k % 4) + 4) % 4;`

Reduce the signed turn count before adding it. If `k` is the largest signed integer of its type, even `1 + k` would overflow. The remainder fits in `[-3, 3]`, so the final dividend lies between 1 and 10.

Check `k = -1` (left turn): `((0 - 1) % 4 + 4) % 4 = (-1 + 4) % 4 = 3`. Check `k = 400` (100 full spins): stays unchanged. Check `k = 2` (about-face): flips `U ↔ D` and `R ↔ L`.

And remember an instant check for **adjacent opposite directions.** If you step in direction `d` and then immediately step in direction `(d + 2) % 4`, you walk right back to your previous cell! In backtracking and path problems later, skipping `nd == (d + 2) % 4` avoids pointless back-and-forth steps.

### Reading CP4-1's flood fill preview (where `dr`/`dc` goes next)

In Competitive Programming 4 (Book 1, Section 4.2.5), Steven Halim introduces the exact 8-direction `dr`/`dc` pattern to solve *flood fill* on implicit 2D grid graphs (such as counting connected lakes of `'W'` tiles in `UVa 469 — Wetlands of Florida`). Notice the three rules used there match everything you learned right here:

1. Check row and column bounds before reading `grid[r][c]`.
2. Stop if `grid[r][c]` does not match the target symbol.
3. Mark the current cell visited (`grid[r][c] = '.'`) before looping `for (int d = 0; d < 8; ++d)` to visit `(r + dr[d], c + dc[d])`.

You will build full recursive DFS and queue-based BFS on grids in `GR-01` and `GR-02` later. Mastering `dr`/`dc` right now gives you a head start on every graph-on-a-grid problem in the curriculum!

### Debugging direction bugs in 30 seconds

When a directional program fails on a sample, print one line per step: `cerr << r << ',' << c << " dir=" << d << " -> " << nr << ',' << nc << '\n';`. Watch the very first step where `(nr, nc)` moves in an unexpected way. Nine times out of ten, you spot a swapped sign (`+1` vs `-1`), a non-clockwise table entry, or an accidental `(d - 1) % 4` immediately.

Also test a **single cell** `(0, 0)` on a `3 × 3` grid when every direction runs. Only two of the four cardinal steps (`R` and `D`) and three of the eight king steps (`R`, `DR`, `D`) should survive the bounds guard. Seeing the exact rejected coordinates printed confirms your compass orientation matches row-down, column-right coordinates.

### Common mistakes

> [!watch]
> **Duplicate entry inside** `DR8`/`DC8`. Symptom: diagonal counts are off by 1 on specific corners only. Cause: typing `{-1, 1}` twice and omitting `{-1, -1}`. Fix: verify all 8 pairs are distinct and both array sums equal `0`.

> [!watch]
> **Writing** `(d - 1) % 4` **on a left turn.** Symptom: crash or garbage step when facing Up (`d == 0`). Cause: C++ computes `-1 % 4 == -1`, indexing `dr[-1]`. Fix: always write `(d + 3) % 4`.

> [!watch]
> **Non-clockwise order in** `DR4`/`DC4`. Symptom: turning right sends the robot backwards or sideways. Cause: listing `U, D, L, R` instead of `U, R, D, L`. Fix: order clockwise starting from Up.

> [!watch]
> **Counting** `(r, c)` **itself in a** `-1..+1` **loop.** Symptom: live cells count one extra neighbour. Cause: forgetting `if (dr == 0 && dc == 0) continue;`. Fix: always skip the zero offset.

> [!watch]
> **Modifying** `r` **and** `c` **inside the neighbour loop.** Symptom: the loop drifts diagonally across the map instead of inspecting neighbours of `(r, c)`. Cause: writing `r += dr[d];` instead of using fresh variables. Fix: always compute `int nr = r + dr[d], nc = c + dc[d];`.

> [!watch]
> **Checking one cell and reading another.** Symptom: every neighbour looks the same, and the count is 0 or 8. Cause: you test `inBounds(nr, nc)`, but then read `g[r][c]`. Fix: use `nr, nc` in both places. Test it on a grid with exactly one mine.

> [!watch]
> **Using eight directions when only sides count.** Symptom: two cells that touch at a corner are counted as one region instead of two. Cause: the statement says "share a side", and your loop runs over `DR8`. Fix: underline the word "side" or "corner" in the statement, and choose the table after that.

### Time and space complexity

Each cell checks a constant number of directions (`4` or `8`). Scanning all cells and neighbours takes $O(HW)$ time and $O(1)$ extra space. At `H = W = 1000`, trying all eight directions makes eight million attempts. Boundary checks reject some attempts before any neighbour is read.

### Check yourself

1. **Q1:** With clockwise `U=0, R=1, D=2, L=3`, what is `turnLeft(0)` using `(d + 3) % 4`?

<details class="answer">
<summary>Show answer</summary>

`(0 + 3) % 4 = 3`, which is Left (`L`). Three right turns are one left turn.

</details>
2. **Q2:** What does `(0 - 1) % 4` evaluate to in C++20?

<details class="answer">
<summary>Show answer</summary>

`-1`, which accesses out-of-bounds memory if passed to `dr[...]`. Never use `(d - 1) % 4`.

</details>
3. **Q3:** You type `dr = {-1, -1, 0, 1, 1, 1, 0, -1}` and `dc = {0, 1, 1, 1, 0, -1, -1, 1}`. How does the sum check catch the bug?

<details class="answer">
<summary>Show answer</summary>

The two sums must be 0, because every direction has its opposite. Here `dc` adds up to `+2`: `{-1, 1}` stands there twice, and `{-1, -1}` is missing.

</details>
4. **Q4:** How many legal knight moves exist from the middle of a large empty board?

<details class="answer">
<summary>Show answer</summary>

All `8`. In the middle no offset leaves the board, but near the border some of them do.

</details>
5. **Q5:** What happens if you call `countReachableRay(g, r, c, 0, 0)` on an open cell?

<details class="answer">
<summary>Show answer</summary>

Infinite loop! Because `(nr, nc)` never moves away from `(r, c)`. Direction vectors must be non-zero.

</details>

6. **Q6:** With the clockwise orders, how do you get the direction opposite to `d` for 4 and for 8 directions?

<details class="answer">
<summary>Answer</summary>

Go half of the way round: `(d + 2) % 4` and `(d + 4) % 8`. This works only if the table is in clockwise order.

</details>

### What to practise next

- **Drill 1:** Count how many `.` cells have at least 2 orthogonal (`DR4`/`DC4`) `#` neighbours.
- **Drill 2:** Print all legal knight destinations from `(r, c)` on an `8 × 8` chessboard using `DRK`/`DCK`.
- **Drill 3:** Count how many empty squares a queen at `(r, c)` reaches along all 8 rays using `countReachableRay`.
- **Try online:** `AtCoder ABC 075 B — Minesweeper` and `AtCoder ABC 096 C — Grid Repainting 2` (linked in the Practice panel).

### Quick recap

- Order `DR4`/`DC4` clockwise (`U, R, D, L`) so right is `(d + 1) % 4` and left is `(d + 3) % 4`.
- Never write `(d - 1) % 4` in C++; negative remainders break array indexing.
- Store candidate coordinates in fresh `nr, nc` variables so `(r, c)` stays anchored.
- Verify any hand-typed direction table using the sum-equals-zero check.
- One ray loop handles rooks, bishops, queens, and lasers cleanly.
