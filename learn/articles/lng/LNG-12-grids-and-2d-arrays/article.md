## The 60-second version

Read `g[r][c]` as **row first, column second**. In this grid, increasing `r` moves down and increasing `c` moves right. Test on a rectangle such as `2 × 5`. A square can hide a swap of height and width.

- Store packed character grids in `vector<string> g(H)` and integer grids in `vector<vector<int>> g(H, vector<int>(W))` ([[LNG-12.01]]).
- Read packed rows with `cin >> g[r]`. If spaces are cells, discard the rest of the dimensions line once, then use `getline` for each row ([[LNG-12.01]]).
- Compute both row and column sums in one cache-friendly row-major pass using `long long` ([[LNG-12.02]]).
- Diagonals on `n × n` obey `r == c` and `r + c == n - 1`; transpose (`t[c][r] = g[r][c]`) and 90° clockwise rotation (`rot[c][H - 1 - r] = g[r][c]`) swap dimensions to `W × H` ([[LNG-12.02]]).
- Replace repeated `if` blocks with clockwise `DR4`/`DC4` (`U, R, D, L`), `DR8`/`DC8`, or `DRK`/`DCK` tables ([[LNG-12.03]]).
- Turn right with `(d + 1) % 4`, reverse with `(d + 2) % 4`, and turn left with `(d + 3) % 4` — never `(d - 1) % 4` ([[LNG-12.03]]).
- Place `inBounds(nr, nc, H, W)` on the **left** of `&&`, or pad with a 1-cell sentinel border (`(H + 2) × (W + 2)`) ([[LNG-12.04]]).
- Express ASCII patterns as one rule per cell `(r, c)` — borders, checkerboards, diamonds, and concentric Chebyshev rings ([[LNG-12.05]]).
- For simultaneous ticks, keep `cur` read-only, write every new state to `nxt`, and call `cur.swap(nxt)` at the end of the round ([[LNG-12.06]]).

## Use this when

**You are on Ladder day 45.** Read [[LNG-12.01]] and [[LNG-12.02]], then solve task 02 (`Rotate grid 90° clockwise`). Focus on `vector<string>`, `r` going down, `c` going right, and testing rectangular inputs like `2 × 3` and `1 × 4`.

**You are on Ladder day 46.** Read [[LNG-12.03]] and [[LNG-12.04]], then solve task 01 (`Minesweeper neighbour counts`). Focus on clockwise `DR8`/`DC8`, short-circuit bounds checks, and testing `1 × 1`, `1 × 5`, and `5 × 1`.

**You are on Ladder day 47.** Read [[LNG-12.05]] and [[LNG-12.06]], then solve tasks 03 (`Pattern drawer`) and 04 (`Robot walk`). Practise per-cell predicates, `(d + 3) % 4` turns, wall blocking, and `cur`/`nxt` buffers for simultaneous updates.

**Your program crashes or returns garbage on edge cells.** Move `inBounds(nr, nc, H, W)` to the **left** of `&&` and confirm you checked `c < W` rather than `c < H`: [[LNG-12.04]].

**A robot crashes or walks in the wrong direction after turning left.** Replace `(d - 1) % 4` with `(d + 3) % 4` and verify `DR4`/`DC4` are ordered clockwise (`U, R, D, L`): [[LNG-12.03]].

**A rotation or transpose passes on a** `3 × 3` **sample and fails on hidden tests.** Test `2 × 3` and `1 × 4`: verify output dimensions swapped to `W × H` and check all four corners: [[LNG-12.02]].

**A Game of Life or cellular simulation produces distorted patterns.** Never overwrite `cur` while reading neighbours from the same round; write to a fresh `nxt` buffer and call `cur.swap(nxt)`: [[LNG-12.06]].

**Not this article:**
- 1D arrays, `std::vector`, and frequency arrays: [[LNG-10]].
- Reading single strings, `getline`, and ASCII tricks: [[LNG-11]].
- Nested loops, step counting, and basic simultaneous updates: [[LNG-08]].
- Flood fill, BFS, and DFS on implicit grid graphs: `GR-01` and `GR-02`.

## When you're stuck on a problem like this

Walk down these eight checks in order. Stop at the first line that exposes the bug.

1. **Did I read** `H` **(rows) and** `W` **(columns) in the order the statement specifies?** Test with a non-square `2 × 5` grid ([[LNG-12.01]]).
2. **Did I subtract** `1` **from any 1-based input coordinates right after reading?** Stay 0-based internally everywhere ([[LNG-12.01]]).
3. **Did I confuse** `r` **(down) with** `y` **(up), or forget to swap** `H` **and** `W` **during transpose/rotation?** Check all four corners on `2 × 3` ([[LNG-12.02]]).
4. **Are** `DR4`/`DC4` **ordered clockwise (**`U, R, D, L`**), with** `sum(dr) == 0` **and** `sum(dc) == 0`? Check for duplicate pairs in `DR8` ([[LNG-12.03]]).
5. **Did I write** `(d + 3) % 4` **instead of** `(d - 1) % 4` **for left turns?** C++ keeps the negative sign on `-1 % 4` ([[LNG-12.03]]).
6. **Is** `inBounds(nr, nc, H, W)` **on the left side of** `&&` **before** `g[nr][nc]`? Check `c < W`, never `c < H` ([[LNG-12.04]]).
7. **Does my pattern rule work on** `1 × 4`, `3 × 1`,** and** `1 × 1` **with no extra trailing spaces?** Check every line length ([[LNG-12.05]]).
8. **Am I mutating** `cur` **in place during a simultaneous tick, or ignoring cycles when** `K > 10^7`? Use `nxt` + `swap` ([[LNG-12.06]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Read packed char grid | `vector<string> g(H); for (int r = 0; r < H; ++r) cin >> g[r];` |
| Read a grid with spaces | After the dimensions, use `in.ignore(numeric_limits<streamsize>::max(), '\n');` once. Then `getline(in, g[r]);` per row. |
| Row & col sums (`long long`) | One loop: `rowSum[r] += g[r][c]; colSum[c] += g[r][c];` |
| Main / anti-diagonal (`n × n`) | `r == c` / `r + c == n - 1` (centre counted once if odd `n`) |
| Transpose (`W × H`) | `t[c][r] = g[r][c];` |
| Rotate 90° clockwise (`W × H`) | `rot[c][H - 1 - r] = g[r][c];` |
| 4-way clockwise (`U, R, D, L`) | `DR4 = {-1, 0, 1, 0}`, `DC4 = {0, 1, 0, -1}` |
| Turn right / back / left | `(d + 1) % 4` / `(d + 2) % 4` / `(d + 3) % 4` |
| Bounds guard (left of `&&`) | `0 <= r && r < H && 0 <= c && c < W` |
| Sentinel border | `(H + 2) × (W + 2)` filled with wall or `'.'`; real cells `1..H, 1..W` |
| Torus wrap | `((r + dr) % H + H) % H` |
| Mirror bounce (`/` and `\`) | `/` → `d ^ 1`, `\` → `d ^ 3` |
| Manhattan / Chebyshev | `abs(r1 - r2) + abs(c1 - c2)` / `max(abs(r1 - r2), abs(c1 - c2))` |
| Simultaneous tick | Read `cur`, write `nxt`, then `cur.swap(nxt);` |

**The three most common bugs.** Indexing `g[nr][nc]` before checking `inBounds(nr, nc, H, W)` (or checking `c < H` instead of `c < W`). Writing `(d - 1) % 4` when turning left (reads `dr[-1]`!). Overwriting `cur` in place while counting neighbours from the same round.

### Practice assignment · Four problems

Each task asks for one complete C++20 program practising 8-direction `dr`/`dc` neighbour counting (01), rectangular 90° clockwise rotation (02), rule-per-cell ASCII pattern drawing (03), and turn-and-walk robot simulation with wall blocking (04). Plan about an hour for all four.

**Run your code locally.** Open `learn/work/LNG-12/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Minesweeper neighbour counts

Read integers `H` and `W`, followed by `H` lines of `W` characters (`'.'` for empty, `'#'` for mine). Replace each `'.'` with the digit `0`–`8` counting how many of its **8 neighbours** contain `'#'`. Leave every `'#'` unchanged.

**Sample input**

```input
3 4
.#..
....
..#.
```

**Sample output**

```output
1#10
1221
01#1
```

<details class="spoiler">
<summary>Hint for 01</summary>

Use `DR8`/`DC8` (all 8 offsets) and put `0 <= nr && nr < H && 0 <= nc && nc < W` on the **left** side of `&&` before reading `g[nr][nc]`. Verify all 8 offset pairs are distinct and check `c < W`, never `c < H`.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — Single empty cell `1 × 1`

```input
1 1
.
```

```output
0
```

**Test 2** — Rectangular `2 × 5` grid

```input
2 5
#...#
..#..
```

```output
#212#
12#21
```

**Test 3** — Ring of mines around an empty centre

```input
3 3
###
#.#
###
```

```output
###
#8#
###
```

**Test 4** — Single column `5 × 1`

```input
5 1
#
.
#
.
#
```

```output
#
2
#
2
#
```

</details>

#### 02 · Rotate grid 90 degrees clockwise

Read integers `H` and `W`, followed by `H` lines of `W` characters. Rotate the entire grid **90° clockwise.** Print the new dimensions `W H` on line 1, followed by `W` lines of `H` characters.

**Sample input**

```input
2 3
123
456
```

**Sample output**

```output
3 2
41
52
63
```

<details class="spoiler">
<summary>Hint for 02</summary>

Create a new grid `vector<string> rot(W, string(H, '.'));` and assign `rot[c][H - 1 - r] = g[r][c];`. Remember to print `W` then `H` on line 1.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — Single cell `1 × 1`

```input
1 1
z
```

```output
1 1
z
```

**Test 2** — Single row `1 × 4`

```input
1 4
abcd
```

```output
4 1
a
b
c
d
```

**Test 3** — Single column `4 × 1`

```input
4 1
a
b
c
d
```

```output
1 4
dcba
```

**Test 4** — Square `3 × 3`

```input
3 3
abc
def
ghi
```

```output
3 3
gda
heb
ifc
```

</details>

#### 03 · Pattern drawer (F / C / D)

Read a mode character (`F`, `C`, or `D`) and two integers `H` and `W`.
- Mode `F`: draw a **hollow frame** (`'#'` on the four borders, `'.'` inside).
- Mode `C`: draw a **checkerboard** (`'#'` where `(r + c) % 2 == 0`, `'.'` otherwise).
- Mode `D`: draw a **solid diamond** centred at `(H / 2, W / 2)` with Manhattan radius `min(H / 2, W / 2)` (`'#'` where `abs(r - mr) + abs(c - mc) <= rad`, `'.'` otherwise).

**Sample input**

```input
F 4 5
```

**Sample output**

```output
#####
#...#
#...#
#####
```

<details class="spoiler">
<summary>Hint for 03</summary>

Write one boolean condition per cell `(r, c)`. For `F`, check `r == 0 || r == H - 1 || c == 0 || c == W - 1`. For `D`, use `<= rad` so the diamond is solid, not hollow.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — Thin `1 × 4` frame

```input
F 1 4
```

```output
####
```

**Test 2** — Rectangular `3 × 4` checkerboard

```input
C 3 4
```

```output
#.#.
.#.#
#.#.
```

**Test 3** — Solid `5 × 5` diamond

```input
D 5 5
```

```output
..#..
.###.
#####
.###.
..#..
```

**Test 4** — Solid `3 × 3` diamond

```input
D 3 3
```

```output
.#.
###
.#.
```

</details>

#### 04 · Robot walk on a grid

Read `H W sr sc` (0-based starting cell), `H` lines of `W` characters (`'.'` open, `'#'` wall), and a command string containing `F` (step forward one cell), `R` (turn right 90°), and `L` (turn left 90°). The robot **starts facing North (**`U`**).** If `F` would leave the grid or enter a `'#'` wall, the robot stays in place and keeps its direction. Print the final `r c dir` where `dir` is one of `U`, `R`, `D`, `L`.

**Sample input**

```input
3 4 2 0
.#..
..#.
....
RFFFLFFRFLF
```

**Sample output**

```output
0 3 U
```

<details class="spoiler">
<summary>Hint for 04</summary>

Use clockwise `DR4 = {-1, 0, 1, 0}`, `DC4 = {0, 1, 0, -1}` with initial `d = 0`. Turn right with `(d + 1) % 4` and turn left with `(d + 3) % 4` (never `(d - 1) % 4`). Check `inBounds(nr, nc, H, W) && g[nr][nc] != '#'` before updating `r` and `c`.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — `1 × 1` grid with left turn at `d = 0`

```input
1 1 0 0
.
LFRFLF
```

```output
0 0 L
```

**Test 2** — Blocked moves between walls

```input
3 3 1 1
.#.
...
.#.
FLFRFLF
```

```output
0 0 L
```

**Test 3** — Walking into a wall on the edge

```input
2 3 1 2
..#
...
LFFRFF
```

```output
0 0 U
```

**Test 4** — Reaching the top-left corner wall

```input
3 3 2 2
#..
...
...
FFLFF
```

```output
0 1 L
```

</details>
