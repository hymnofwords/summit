---
id: LNG-12.04
title: "Staying in bounds"
level: L1
hard: false
prereqs: [LNG-12.03]
cues: ["inBounds", "out of bounds", "short circuit", "border padding", "sentinel", "torus wrap", "Manhattan distance"]
---

### The crash that hides on interior samples

Suppose you test your neighbour counter on the middle cell of a `5 × 5` map. Everything prints cleanly. You submit to the judge, and test 1 immediately fails with **Runtime Error** or **Wrong Answer.**

Why? Corner cell `(0, 0)` only has two orthogonal neighbours and three diagonal neighbours. When your loop steps Up to `(-1, 0)` or Left to `(0, -1)`, C++ does not warn you. Reading `g[-1][0]` reads memory owned by something else, or crashes on the spot.

Staying inside grid borders is a basic habit. Still, one mistake with evaluation order or swapped `H`/`W` breaks solutions even for experienced solvers.

> [!picture]
> **Everyday picture: a fenced garden with a gate check.** Before stepping off your current stone `(r, c)`, glance at the map. Ask: "Does `(nr, nc)` sit inside the fence?" Only if the answer is **yes** do you walk over and inspect that square. If the answer is **no,** stop at the gate and skip that direction completely.
>
> | Fenced garden | C++ code |
> |---|---|
> | Area inside the wooden fence | `0 <= nr < H` and `0 <= nc < W` |
> | Checking the map before stepping | `if (inBounds(nr, nc, H, W) && g[nr][nc] == '#')` |
> | Stepping first and checking later | `if (g[nr][nc] == '#' && inBounds(nr, nc, H, W))` (crash!) |
> | Extra brick wall around the outside | Padding the grid to `(H + 2) × (W + 2)` |
> | Wrap-around hedge across opposite edges | `((r + dr) % H + H) % H` |

![Left panel shows guard-before-indexing short-circuit check; right panel shows a 2 by 2 grid padded inside a 4 by 4 ring of hash walls](img/bounds.svg)

### Where the picture breaks

In a real garden, stepping outside puts your foot on mud immediately. In a C++ release build (`-O2`, no sanitizers), reading `g[r][W]` or `g[-1][c]` can quietly return `'\0'` or a stray byte from a nearby row. It can pass local tests by pure luck and fail on the judge!

With a sentinel border of walls, the picture breaks if the problem allows wrapping around a torus, or treats walking off the board as escaping. Always match the border symbol to the exact rule of the problem.

### The `inBounds` helper function

Write this tiny helper once and reuse it everywhere.

{{code: LNG-12/snippets.cpp region=in-bounds}}

Check all four inequalities one by one:

- `0 <= r` (not `1 <= r` when 0-based!)
- `r < H` (not `r <= H`, because the last row is `H - 1`!)
- `0 <= c` (not `0 < c`, because column `0` is valid!)
- `c < W` (not `c <= W`, and never accidentally `H`!)

One super common typo on rectangular grids is writing `0 <= r && r < H && 0 <= c && c < H`. That checks `H` twice instead of `W`. Test every grid program on both `1 × 5` and `5 × 1` to expose swapped bounds right away.

> [!why]
> **Why short-circuit order saves your program:** In C++, logical AND (`&&`) evaluates left to right and stops the instant the left side is `false`. In `inBounds(nr, nc, H, W) && g[nr][nc] == '#'`, when `(nr, nc)` is `(-1, 0)`, `inBounds` returns `false` and `g[-1][0]` is **never read.** Reverse the two sides, and C++ evaluates `g[-1][0]` **first** — triggering undefined behaviour before `inBounds` ever runs. The same rule holds in `while` loops (such as ray-casting): always put `inBounds` on the left of `&&`.

### The sentinel border padding trick

Suppose every cell inspects its 8 neighbours (as in Minesweeper or Conway's Game of Life). Instead of calling `inBounds` inside the tightest inner loop, wrap your `H × W` grid inside an `(H + 2) × (W + 2)` grid filled with a harmless **sentinel** border.

{{code: LNG-12/snippets.cpp region=pad-grid}}

Place all real cells at rows `1 .. H` and columns `1 .. W`:

- Counting `#` mines? Pad with `'.'`. Stepping off the board sees `'.'`, adding `0` to the count.
- Blocking a robot at walls `#` or edges? Pad with `'#'`. Stepping off the board hits `'#'`, stopping the robot automatically.

Read `mines.contest.cpp` to see how clean the inner loop becomes:

{{code: LNG-12/mines.contest.cpp}}

Not a single `if (inBounds(...))` check inside the inner loop!

Be consistent with 1-based coordinates inside the padded grid. Print rows `1 .. H` and columns `1 .. W`, never `0 .. H - 1`. Shift any starting coordinate `(sr, sc)` from 0-based input by `+1`.

Padding adds only `2H + 2W + 4` extra cells. Even for a `1 × 1` grid, it creates a safe `3 × 3` grid where all 8 neighbours of `(1, 1)` exist in memory.

### Wrapping around a torus

Some problems join the top edge to the bottom edge, and the left edge to the right edge. Step left from column `0`, and you appear at column `W - 1`. Step down from row `H - 1`, and you appear at row `0`.

{{code: LNG-12/snippets.cpp region=wrap-torus}}

Take height 3 and start at row 0. A displacement of −7 gives a C++ remainder of −1. Add the height once to reach row 2. One correction suffices because the remainder has magnitude less than the positive height. The helper widens **before** adding the displacement. For example, row 1,900,000,000 plus 2,000,000,000 would overflow a signed 32-bit integer even though wrapping at height 2,000,000,000 gives a valid row of 1,900,000,000.

### Clamping to the border

Other problems say: "If a step leaves the board, ignore it" or "stay at the edge."

- **Ignore invalid step:** compute `nr = r + dr`, `nc = c + dc`; commit `r = nr; c = nc;` only when `inBounds(nr, nc, H, W)` and the target cell is open.
- **Clamp (no walls):** `r = max(0, min(H - 1, r + dr));` and `c = max(0, min(W - 1, c + dc));`.

Read the wording carefully. Bouncing reverses direction. Clamping stops at the edge without turning. Wrapping teleports across to the opposite side. Those three rules give completely different answers on the first step past any border.

### Manhattan and Chebyshev distances

On an empty grid with no walls, you do not need a simulation to compute shortest distance.

{{code: LNG-12/snippets.cpp region=manhattan}}

- **4 directions (**`U, R, D, L`**):** each move changes either `r` or `c` by `1`. Shortest path is **Manhattan distance:** `abs(r1 - r2) + abs(c1 - c2)`.
- **8 directions (chess king):** each diagonal move changes both `r` and `c` by `1` at once. Shortest path is **Chebyshev distance:** `max(abs(r1 - r2), abs(c1 - c2))`.

Both formulas run in $O(1)$ time and replace long loops cleanly.

### Worked example 1: tracing border counts on a 1 × 5 strip

Count how many of a cell's 4 orthogonal neighbours lie inside a `1 × 5` grid (`H = 1, W = 5`):

| Cell `(r, c)` | Up `(-1,0)` | Right `(0,+1)` | Down `(+1,0)` | Left `(0,-1)` | Valid count |
|:---:|:---:|:---:|:---:|:---:|---:|
| `(0, 0)` | out | `(0, 1)` ok | out | out | **1** |
| `(0, 1)` | out | `(0, 2)` ok | out | `(0, 0)` ok | **2** |
| `(0, 2)` | out | `(0, 3)` ok | out | `(0, 1)` ok | **2** |
| `(0, 3)` | out | `(0, 4)` ok | out | `(0, 2)` ok | **2** |
| `(0, 4)` | out | out | out | `(0, 3)` ok | **1** |

Notice how a `1 × 5` grid exposes **two** classic bugs at once. First, a corner cell on a 1-row strip has only `1` neighbour, not `2`. Second, if you wrote `c < H` instead of `c < W`, columns `1..4` would all be wrongly rejected!

### Worked example 2: wrapping a robot jump on a 3 × 4 torus

Start at `(r, c) = (0, 1)` on a `3 × 4` torus (`H = 3, W = 4`). Execute two jumps:

1. Jump `dr = -5, dc = 0` (five steps Up):
   - `(0 + (-5)) % 3 = -2`
   - `(-2 + 3) % 3 = 1`
   - New cell: `(1, 1)`.
2. Jump `dr = 0, dc = -9` (nine steps Left):
   - `(1 + (-9)) % 4 = -8 % 4 = 0`
   - `(0 + 4) % 4 = 0`
   - New cell: `(1, 0)`.

Verify step 2 by hand: walking left 8 steps returns to column `1` (`8 = 2 * 4`). One more step left lands at column `0`. Exact match!

### Choosing between the three boundary strategies

Different problems want different behaviour at the edge of the board. Pick the right mechanism before typing code:

| Problem wording | Strategy | Key snippet |
|---|---|---|
| "Skip neighbours outside the board" | Short-circuit guard | `if (inBounds(nr, nc, H, W) && g[nr][nc] == '#')` |
| "Cells outside the board act like empty `.`" | Sentinel `.` border | `(H + 2) × (W + 2)` filled with `'.'` |
| "Borders act like solid walls `#`" | Sentinel `#` border | `(H + 2) × (W + 2)` filled with `'#'` |
| "Stop and keep current position" | Conditional commit | `if (inBounds(...) && ok) { r = nr; c = nc; }` |
| "Opposite edges connect (wrap around)" | Positive modulo | `((r + dr) % H + H) % H` |
| "Bounce straight back off the wall" | Flip direction | `d = (d + 2) % 4;` |

### Using `.at()` and sanitizers while testing locally

On your local computer, C++ gives you two automatic guardrails that catch out-of-bounds bugs on the very line they happen:

1. Compile with AddressSanitizer / UndefinedBehaviorSanitizer (`-fsanitize=address,undefined` on Linux/WSL) or `_GLIBCXX_DEBUG` on MinGW. With `_GLIBCXX_DEBUG`, `g[r][c]` aborts immediately and prints the exact invalid index!
2. While debugging a stubborn grid problem, temporarily change `g[nr][nc]` to `g.at(nr).at(nc)`. Unlike `[]`, `.at()` checks bounds at runtime and throws `std::out_of_range` instantly instead of returning silent garbage.

Remember to remove debug flags before benchmarking huge `1000 × 1000` inputs, because bounds checks slow tight inner loops.

### Border cells, interior cells, and corner cells

Sometimes a problem asks you to process the **perimeter** separately from the **interior:**

- **Perimeter (outer ring):** `r == 0 || r == H - 1 || c == 0 || c == W - 1`. Count on an `H × W` grid: `2H + 2W - 4` when `H >= 2` and `W >= 2`. Watch `H == 1` or `W == 1`! The formula `2 * 1 + 2 * 5 - 4 = 8` **double-counts** a `1 × 5` strip (real count is `5`). Always check `min(H, W) == 1` before using `2H + 2W - 4`.
- **Interior (strictly inside):** `1 <= r && r <= H - 2 && 1 <= c && c <= W - 2`. Count is `max(0, H - 2) * max(0, W - 2)`.
- **Four corners:** `(0, 0)`, `(0, W - 1)`, `(H - 1, 0)`, `(H - 1, W - 1)`. Again, on a `1 × 1` grid all four expressions name the **same** cell!

### Two-step boundary rule for multi-cell pieces and shapes

What if you place a `k × k` stamp or move a distance of `L` steps? Check the **furthest** corner (`r + k - 1 < H && c + k - 1 < W`), never only the anchor cell `(r, c)`. For a chess knight jumping `(±2, ±1)`, checking `inBounds(nr, nc, H, W)` suffices because the knight jumps straight over intermediate squares. For a rook or laser sliding across cells, check `inBounds` and walls at **every** intermediate square step by step.

One extra check helps when a problem asks for the **largest** empty square or rectangle containing `(r, c)`. Start with `size = 1`, and expand outward layer by layer. Before scanning the new bottom row `r + size` and new right column `c + size`, check `r + size < H && c + size < W` first so expansion stops cleanly right at the grid border.

### Common mistakes

> [!watch]
> **Writing** `g[nr][nc]` **before** `inBounds(nr, nc, H, W)`. Symptom: crash or silent garbage on border cells. Cause: `&&` evaluates left to right, so the array read happens first. Fix: always place `inBounds` on the left of `&&`.

> [!watch]
> **Writing** `c < H` **instead of** `c < W`. Symptom: passes square samples, fails rectangular grids. Cause: copy-pasting the row bound for the column check. Fix: test `1 × 5` and `5 × 1` grids locally.

> [!watch]
> **Writing** `r <= H` **or** `c <= W`. Symptom: reads one cell past the end on the bottom or right border. Cause: confusing 1-based upper bound with 0-based `<`. Fix: write `0 <= r && r < H && 0 <= c && c < W`.

> [!watch]
> **Writing** `(r + dr) % H` **when** `dr` **is negative.** Symptom: negative row index crashes the program. Cause: C++ preserves the sign of the dividend. Fix: write `((r + dr) % H + H) % H`.

> [!watch]
> **Printing rows** `0 .. H + 1` **of a padded grid.** Symptom: output has extra border rows and columns. Cause: forgetting that real data lives at `1 .. H` and `1 .. W`. Fix: keep loop limits at `1 .. H` and `1 .. W` for both updates and output.

> [!watch]
> **A border of one cell for longer jumps.** Symptom: king moves work, and knight moves crash near the edge. Cause: one ring of padding protects steps of length 1, but a knight goes up to 2 cells. Fix: use a ring of width 2, or call `inBounds`.

> [!watch]
> **Testing only the end of a slide.** Symptom: in the row `.#..` a rook gets from column 0 to column 3, straight through the wall. Cause: you check that column 3 is inside and free, and not the cells between. Fix: go cell by cell, and stop at the first wall.

### Time and space complexity

Each `inBounds` check takes $O(1)$ time with zero extra memory. Sentinel padding adds $O(H + W)$ extra cells, tiny next to $O(HW)$. Manhattan and Chebyshev distances both take $O(1)$ time.

### Check yourself

1. **Q1:** On a `1 × 1` grid, how many of `(0, 0)`'s 4 orthogonal neighbours are in bounds?

<details class="answer">
<summary>Show answer</summary>

`0`. The grid has a single cell, and every step leaves it.

</details>
2. **Q2:** Why does `if (g[nr][nc] == '#' && inBounds(nr, nc, H, W))` invoke undefined behaviour at `(nr, nc) = (-1, 0)`?

<details class="answer">
<summary>Show answer</summary>

Because `&&` evaluates its left operand first, reading `g[-1][0]` before `inBounds` runs.

</details>
3. **Q3:** In a sentinel-padded grid for Minesweeper on an `H × W` map, what character fills the border ring and what dimensions does the padded grid have?

<details class="answer">
<summary>Show answer</summary>

Dimension `(H + 2) × (W + 2)`, filled with `'.'` so border steps never add to the mine count.

</details>
4. **Q4:** What is `((0 - 1) % 5 + 5) % 5`?

<details class="answer">
<summary>Show answer</summary>

`4`: `-1 % 5` is `-1` in C++, and `-1 + 5 = 4`. This is the last index of a row of length 5.

</details>
5. **Q5:** What is the shortest number of 8-direction king moves from `(1, 1)` to `(4, 6)`?

<details class="answer">
<summary>Show answer</summary>

Chebyshev distance `max(|1 - 4|, |1 - 6|) = max(3, 5) = 5` moves.

</details>

6. **Q6:** You want to use padding for knight moves on an `H × W` board. How large is the padded grid, and where is the old cell `(0, 0)`?

<details class="answer">
<summary>Answer</summary>

`(H + 4) × (W + 4)`, with two extra rows or columns on each side. The old `(0, 0)` is now at `(2, 2)`.

</details>

### What to practise next

- **Drill 1:** Given `H`, `W`, and a 1-based cell `(r, c)`, print how many of its 4 orthogonal neighbours lie inside the grid.
- **Drill 2:** Solve Minesweeper twice — once with `inBounds`, once with a sentinel-padded `(H + 2) × (W + 2)` grid — and compare outputs on `1 × 1` and `1 × 5`.
- **Drill 3:** Simulate a `U/D/L/R` walk on a wrapping torus using `stepWrap`.
- **Try online:** `AtCoder ABC 250 A — Adjacent Squares` (linked in the Practice panel).

### Quick recap

- Always place `inBounds(nr, nc, H, W)` on the **left** side of `&&` so C++ short-circuits before indexing `g[nr][nc]`.
- Check `0 <= r && r < H && 0 <= c && c < W` with `<` (never `<=`) and `W` for columns.
- Sentinel padding (`(H + 2) × (W + 2)`) removes inner-loop bounds checks cleanly.
- Use `((x % m) + m) % m` for negative wrap-around offsets.
- Always test `1 × 1`, `1 × 5`, and `5 × 1` grids locally.
