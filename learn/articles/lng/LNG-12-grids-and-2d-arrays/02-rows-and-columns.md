---
id: LNG-12.02
title: "Rows and columns"
level: L1
hard: false
prereqs: [LNG-12.01]
cues: ["row sum", "column sum", "diagonal", "transpose", "rotate 90", "row-major", "anti-diagonal"]
---

### Why `g[x][y]` quietly breaks people

In school maths, the first number `x` goes **right.** The second number `y` goes **up.** In grid programming, the first index `r` goes **down.** The second index `c` goes **right.**

That single flip trips up almost everyone during week one. Someone tries moving right with `g[r + 1][c]` and drops straight down into the next row. Someone checks the top row with `r == H - 1` and actually inspects the bottom row.

You can avoid that confusion forever. Stop naming grid indices `x` and `y`. Call them `r` (row) and `c` (column). Say "row down, column across" every time you write `g[r][c]`.

> [!picture]
> **Everyday picture: a spreadsheet seen from two edges.** Down the left edge, rows are numbered `0, 1, 2, ...` growing downward. Across the top edge, columns are numbered `0, 1, 2, ...` growing rightward. Reading across a row keeps your left finger fixed while your right finger sweeps across columns. Reading down a column keeps your top finger fixed while your left finger drops through rows.
>
> | Spreadsheet | C++ grid `g[r][c]` |
> |---|---|
> | Row label down the left edge | First index `r` (`0 .. H - 1`, grows downward) |
> | Column label across the top edge | Second index `c` (`0 .. W - 1`, grows rightward) |
> | Sweeping across row `r` | Fixed `r`, inner loop `c = 0 .. W - 1` |
> | Sweeping down column `c` | Fixed `c`, inner loop `r = 0 .. H - 1` |
> | Flipping across top-left diagonal | Transpose: `T[c][r] = g[r][c]` |
> | Quarter-turn clockwise | Rotation: `R[c][H - 1 - r] = g[r][c]` |

![Row and column orientation with a 2 by 3 grid transposed to 3 by 2](img/rows-cols.svg)

### Where the picture breaks

On paper, flipping a spreadsheet is instant. In C++, a transposed `H × W` grid becomes a brand-new `W × H` grid. Writing `g[c][r] = g[r][c]` in place on a rectangular grid crashes out of bounds immediately.

Even on a square grid (`H == W`), writing `g[c][r] = g[r][c]` inside a full nested loop overwrites half the matrix before you read it! If you swap in place on a square, loop only over the upper triangle `c > r` and call `swap(g[r][c], g[c][r])`.

### Computing row sums and column sums in one pass

Suppose you have an `H × W` integer grid and need every row sum and every column sum.

The naive approach writes two separate nested loops. First row-by-row for `rowSum`, then column-by-column for `colSum`. That works, yet one row-major pass computes both at the same time.

{{code: LNG-12/snippets.cpp region=row-col-sums}}

This single pass gives two big wins. First, the code is shorter and harder to break with mismatched loop bounds. Second, it visits memory in row-major order, which is how C++ stores each row continuously in RAM.

Watch the types. Even when every matrix entry fits in `int`, `rowSum` and `colSum` should be `vector<long long>`. Summing 1,000 numbers of size `10^9` easily overflows a 32-bit `int`.

> [!why]
> **Why row-major order is faster:** Inside a `vector<vector<int>>`, elements `g[r][0], g[r][1], g[r][2]` sit side by side in memory. When your CPU reads `g[r][0]`, the hardware cache loads the next several elements into fast L1 memory for free. Jumping down a column (`g[0][c], g[1][c], g[2][c]`) hops between separate heap allocations and triggers a cache miss on almost every read. On a `3000 × 3000` grid, row-major loops can run 4× to 6× faster.

### Diagonals and constant index families

On a square `n × n` grid, two diagonals stand out:

- **Main diagonal** (top-left to bottom-right): every cell has `r == c`. Cells are `(0, 0), (1, 1), ..., (n - 1, n - 1)`.
- **Anti-diagonal** (top-right to bottom-left): every cell has `r + c == n - 1`. Cells are `(0, n - 1), (1, n - 2), ..., (n - 1, 0)`.

{{code: LNG-12/snippets.cpp region=diagonals}}

Watch the centre cell when `n` is odd! Suppose a problem asks for the sum of both diagonals without counting the centre twice. Cell `(n / 2, n / 2)` sits in both `mainSum` and `antiSum`. Subtract `g[n / 2][n / 2]` once when `n % 2 == 1`. When `n` is even, the two diagonals share zero cells.

Even more powerful is the general rule for all diagonals on any `H × W` grid:

- Cells share a `\` diagonal (down-right) if and only if `r - c` is equal.
- Cells share a `/` diagonal (up-right) if and only if `r + c` is equal.

For example, `(0, 2)`, `(1, 3)`, and `(2, 4)` all have `r - c == -2`. Later in `SRC-04` (N-Queens), these two values let you test whether two queens share a diagonal in $O(1)$ time. Shift `r - c` by `+(W - 1)` before using it as an array index so it never goes negative.

### Transpose and 90° clockwise rotation

Two transforms appear constantly in grid problems: **transpose** and **rotate.**

In a **transpose,** rows become columns and columns become rows. Cell `(r, c)` moves to `(c, r)`. New height is `W`, and new width is `H`.

In a **90° clockwise rotation,** the top row becomes the rightmost column. The bottom row becomes the leftmost column. Cell `(r, c)` moves to `(c, H - 1 - r)`.

{{code: LNG-12/snippets.cpp region=transpose-rot}}

Other common transforms follow the same corner-check method:

- **90° counter-clockwise:** `ccw[W - 1 - c][r] = g[r][c]` (or call `rotateCW` three times).
- **180° rotation:** `rev[H - 1 - r][W - 1 - c] = g[r][c]` (keeps dimensions `H × W`).
- **Horizontal flip (left–right mirror):** `reverse(row.begin(), row.end())` on each row.
- **Vertical flip (top–bottom mirror):** `reverse(g.begin(), g.end())`.

Notice a clean identity. **Transpose first, then reverse every row** yields the exact same grid as a 90° clockwise rotation. Our stress test `rotate` cross-checks both formulas on 1,000 random rectangular grids.

### Worked example 1: checking all four corners of a 2 × 3 rotation

Test `rot[c][H - 1 - r] = g[r][c]` on `H = 2, W = 3`:

| Old cell `(r, c)` | Value | New `(c, H - 1 - r)` | Corner role |
|:---:|:---:|:---:|---|
| `(0, 0)` | `'1'` | `(0, 1)` | top-left → top-right |
| `(0, 2)` | `'3'` | `(2, 1)` | top-right → bottom-right |
| `(1, 0)` | `'4'` | `(0, 0)` | bottom-left → top-left |
| `(1, 2)` | `'6'` | `(2, 0)` | bottom-right → bottom-left |

Input file `rotate.in`:

{{code: LNG-12/rotate.in}}

Verified output of `rotate.teach.cpp`:

{{code: LNG-12/rotate.run.md}}

Row `0` (`123`) became the rightmost column reading down. Row `1` (`456`) became the leftmost column reading down. Every corner matches!

### Worked example 2: valid sub-grid top-left corners

Suppose you want to inspect every `h × w` rectangle inside an `H × W` grid. Which top-left corners `(r0, c0)` stay completely inside the board?

Take `H = 3, W = 4, h = 2, w = 3`.

- Valid `r0` values: `0` (covers rows `0, 1`) and `1` (covers rows `1, 2`). Notice `H - h = 3 - 2 = 1`.
- Valid `c0` values: `0` (covers cols `0, 1, 2`) and `1` (covers cols `1, 2, 3`). Notice `W - w = 4 - 3 = 1`.
- Total placements: `(H - h + 1) * (W - w + 1) = 2 * 2 = 4`.

So loop `for (int r0 = 0; r0 <= H - h; ++r0)` and `for (int c0 = 0; c0 <= W - w; ++c0)`. Never write `< H - h` by mistake! Check `H == h`: `<=` runs once (`r0 = 0`), while `<` runs zero times. That matches the fencepost rule from `LNG-08.05`.

### Comparing every rotation and reflection at a glance

Many grid puzzle statements say "you may rotate or flip the grid freely". Knowing the exact coordinate mapping for every symmetry of a rectangle saves minutes of trial and error during contests.

| Symmetry | New dimensions | Where old `(r, c)` lands | Keeps shape if `H != W`? |
|---|---|---|---|
| Identity (0°) | `H × W` | `(r, c)` | yes |
| Rotate 90° clockwise | `W × H` | `(c, H - 1 - r)` | no (swaps) |
| Rotate 180° | `H × W` | `(H - 1 - r, W - 1 - c)` | yes |
| Rotate 270° CW (90° CCW) | `W × H` | `(W - 1 - c, r)` | no (swaps) |
| Flip left–right (horizontal) | `H × W` | `(r, W - 1 - c)` | yes |
| Flip top–bottom (vertical) | `H × W` | `(H - 1 - r, c)` | yes |
| Transpose (`\` diagonal) | `W × H` | `(c, r)` | no (swaps) |
| Anti-transpose (`/` diagonal) | `W × H` | `(W - 1 - c, H - 1 - r)` | no (swaps) |

Notice a neat trick when you must test all **4 rotations** of a square grid against a target pattern. Do not write four separate formulas! Write one clean `rotateCW(g)` function, then loop four times: check match, then replace `g = rotateCW(g)`. If flips are allowed too (all **8 symmetries** of a square), repeat the four rotations once after reversing every row.

### Scanning columns for streaks, maxima, and all-equal lines

A frequent L1 task asks whether any entire row or any entire column matches a condition — for example, checking a Tic-Tac-Toe winner, counting empty columns to delete (grid compression), or finding the column with the tallest stack of `#`.

Follow one simple template for column scanning:

1. Outer loop fixes the column: `for (int c = 0; c < W; ++c)`.
2. Initialise your per-column flag or counter **inside** the outer loop (for example, `bool allDot = true;` or `long long sum = 0;`).
3. Inner loop sweeps down every row: `for (int r = 0; r < H; ++r)`.
4. Record the answer **after** the inner loop finishes for column `c`.

Putting `bool allDot = true;` **above** the outer loop is a classic beginner trap. Once column `0` sets `allDot = false`, columns `1 .. W - 1` stay stuck at `false` forever! Keeping per-column state tightly scoped inside the `for (int c = ...)` block makes that bug impossible.

### Checking a rectangular grid for symmetry

Suppose a problem asks whether the grid matches its **left–right reflection** across the vertical axis. A row like `"aba"` passes this test even if the row beneath it is `"cdc"`.

Compare `g[r][c]` against `g[r][W - 1 - c]` for every `r` from `0` to `H - 1` and every `c` from `0` to `W / 2 - 1`. If `W` is odd, the exact middle column `c == W / 2` mirrors onto itself, so you never need to check it.

For a **top–bottom reflection** across the horizontal axis, compare `g[r]` with `g[H - 1 - r]` for `0 <= r < H / 2`. The two rows above fail immediately because their first letters differ. Each string comparison can still inspect all `W` characters, so the worst case takes `O(HW)` time.

### Quick debugging guide for row/column bugs

- Output looks sideways? Check whether you printed `g[c][r]` instead of `g[r][c]`.
- Output crashes only on non-square inputs? Search your code for every `H` and `W`. Verify the outer loop stops at `H`, the inner loop stops at `W`, and any transpose/rotate allocates `vector<string>(W, string(H, '.'))`.
- Diagonals look shifted by 1 on even grids? Check `r + c == n - 1`, never `r + c == n`.
- Totals turn negative? Switch `rowSum`, `colSum`, `mainSum`, and `antiSum` from `int` to `long long`.

### Common mistakes

> [!watch]
> **Naming grid indices** `x` **and** `y`. Symptom: moving "up" goes left, or moving "right" goes down. Cause: mixing Cartesian `(x, y)` axes with row-column order `(r, c)`. Fix: always name them `r` (down) and `c` (right).

> [!watch]
> **Writing** `g[c][r] = g[r][c]` **in place.** Symptom: crash on rectangular grids, or mirrored half-garbage on square grids. Cause: dimensions swap when `H != W`, and full loops overwrite unread values even when `H == W`. Fix: allocate a separate `W × H` target grid `t`.

> [!watch]
> **Double-counting the centre cell of odd** `n × n` **diagonals.** Symptom: answer is too big by `g[n / 2][n / 2]` on `3 × 3` and `5 × 5` tests. Cause: `(n / 2, n / 2)` belongs to both `r == c` and `r + c == n - 1`. Fix: subtract `g[n / 2][n / 2]` once if `n % 2 == 1`.

> [!watch]
> **Forgetting to print swapped dimensions** `W H` **after rotating.** Symptom: checker rejects an otherwise accurate grid. Cause: copying `cout << H << ' ' << W` from the input header. Fix: print `cout << W << ' ' << H` and test on `2 × 3` and `1 × 4`.

> [!watch]
> **Using** `r0 < H - h` **for sub-grid windows.** Symptom: misses the last row and last column, or prints `0` when `H == h`. Cause: off-by-one fencepost error. Fix: write `r0 <= H - h` and `c0 <= W - w`.

> [!watch]
> **Taking the transpose for the rotation.** Symptom: for the rows `123` and `456` you print `14`, `25`, `36`, but the judge expects `41`, `52`, `63`. Cause: `t[c][r]` only mirrors the grid. Fix: a clockwise turn also reverses each new row, so write `t[c][H - 1 - r]`.

> [!watch]
> **Resetting the column sum in the wrong place.** Symptom: the first column is right, and every later sum is too large. Cause: `sum = 0` stands before both loops, so the second column continues with the first one's total. Fix: set it to 0 inside the loop over `c`, before the loop over `r`.

### Time and space complexity

Computing both row and column sums takes $O(HW)$ time and $O(H + W)$ extra memory. Constructing a transposed or rotated copy takes $O(HW)$ time and $O(HW)$ memory. Summing the two diagonals of an `n × n` square takes $O(n)$ time and $O(1)$ extra memory.

### Check yourself

1. **Q1:** On a `4 × 6` grid, what are the dimensions of its transpose and its 90° clockwise rotation?

<details class="answer">
<summary>Show answer</summary>

Both become `6 × 4`: the 6 columns turn into 6 rows, and the 4 rows into 4 columns.

</details>
2. **Q2:** In a `5 × 5` grid, which cell sits on both the main diagonal and the anti-diagonal?

<details class="answer">
<summary>Show answer</summary>

Cell `(2, 2)`, where `r == c` and `r + c == 4`.

</details>
3. **Q3:** Do cells `(1, 4)` and `(3, 2)` share a `\` diagonal or a `/` diagonal?

<details class="answer">
<summary>Show answer</summary>

A `/` diagonal, because `r + c` is 5 for both cells. On a `\` diagonal, `r - c` would be equal, but here it is -3 and 1.

</details>
4. **Q4:** What is the quickest two-step check that `rot[c][H - 1 - r]` is right on any `H × W` grid?

<details class="answer">
<summary>Show answer</summary>

Check all four corners on a non-square `2 × 3` grid, or check against "transpose then reverse each row".

</details>
5. **Q5:** How many `3 × 2` sub-grids fit inside a `5 × 5` grid?

<details class="answer">
<summary>Show answer</summary>

`(5 - 3 + 1) * (5 - 2 + 1) = 3 * 4 = 12` sub-grids.

</details>

6. **Q6:** You rotate a `2 × 3` grid clockwise twice. Which size does it have, and where is the old cell `(0, 0)`?

<details class="answer">
<summary>Answer</summary>

It is `2 × 3` again, turned upside down. The old `(0, 0)` first goes to `(0, 1)` and then to `(1, 2)`, the opposite corner.

</details>

### What to practise next

- **Drill 1:** Given an `H × W` integer grid, print the 0-based index of the row with the largest sum (ties: smallest index).
- **Drill 2:** Given an `n × n` square grid, print the sum of both diagonals, counting the centre cell only once.
- **Drill 3:** Rotate an `H × W` character grid 90° counter-clockwise and test on `2 × 4` and `4 × 1`.
- **Try online:** `AtCoder ABC 237 B — Matrix Transposition` (linked in the Practice panel).

### Quick recap

- Always name grid coordinates `r` (down) and `c` (right), never `x` and `y`.
- Compute both row and column sums in one cache-friendly row-major pass using `long long`.
- Main diagonal obeys `r == c`, anti-diagonal obeys `r + c == n - 1`, and general diagonals share `r - c` or `r + c`.
- Transpose (`t[c][r] = g[r][c]`) and 90° clockwise rotation (`rot[c][H - 1 - r] = g[r][c]`) both swap dimensions to `W × H`.
- Always test transforms on a non-square `2 × 3` grid.
