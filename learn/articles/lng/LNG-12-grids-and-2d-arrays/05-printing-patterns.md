---
id: LNG-12.05
title: "Printing patterns"
level: L1
hard: false
prereqs: [LNG-12.04]
cues: ["pattern", "hollow rectangle", "checkerboard", "diamond", "pyramid", "snake", "ASCII art", "draw grid"]
---

### Turning tricky counters into one clean rule

Early contest problems love asking you to print a geometric shape: a hollow frame, a checkerboard, a diamond, concentric rings, or a snaking wall.

Beginners often attack these with tangled counters like `spacesLeft`, `starsNow`, `goingUp`, and `firstRow`. One tiny off-by-one mistake shifts every remaining line out of shape.

There is a calmer, cleaner habit. Ask one single question about every cell `(r, c)`: what character belongs right here? Express the shape as a boolean rule on `(r, c)`, and nested loops draw the entire picture in ten lines.

> [!picture]
> **Everyday picture: a weaving loom.** The loom builds a rug one horizontal row at a time. Across row `r`, the shuttle moves from column `c = 0` to `W - 1`. At each square `(r, c)`, the loom reads its pattern card and places either a dark thread `#` or a light thread `.`.
>
> | Weaving loom | C++ code |
> |---|---|
> | Blank woven rug | `vector<string> g(H, string(W, '.'));` |
> | Shuttle row index (top to bottom) | Outer loop `for (int r = 0; r < H; ++r)` |
> | Thread column index (left to right) | Inner loop `for (int c = 0; c < W; ++c)` |
> | Pattern card rule for `(r, c)` | Boolean condition picking `'#'` or `'.'` |
> | Finished rug output | `for (const string& row : g) cout << row << '\n';` |

![Three 5 by 5 pattern grids showing hollow frame, checkerboard parity, and Manhattan diamond rules](img/patterns.svg)

### Where the picture breaks

On a real rug, every square is a physical knot of thread. In a terminal, a space `' '` looks invisible even though it counts as a character. One extra trailing space causes **Wrong Answer** on strict checkers even when the shape looks perfect to your eyes.

Also, a loom weaves strictly forward from top to bottom. Your `vector<string>` canvas lets you jump back and overwrite any `(r, c)` later. That helps enormously for overlapping boxes or turtle paths.

### Hollow rectangle (frame)

Draw `#` along all four outer edges and `.` everywhere inside. A cell `(r, c)` sits on the border when `r == 0 || r == H - 1 || c == 0 || c == W - 1`.

{{code: LNG-12/snippets.cpp region=pattern-frame}}

Watch how cleanly degenerate sizes behave:

- `H = 1, W = 4`: every cell satisfies `r == 0`, printing `####`.
- `H = 3, W = 1`: every cell satisfies `c == 0`, printing three lines of `#`.
- `H = 1, W = 1`: prints one `#`.

Zero special `if (H == 1)` branches needed!

### Checkerboard parity and enlarged tiles

Step one square up, down, left, or right on a grid. Notice `r + c` always changes by `+1` or `-1`. So its parity `(r + c) % 2` flips at every single orthogonal step!

{{code: LNG-12/snippets.cpp region=pattern-checker}}

> [!why]
> **Why** `(r / A + c / B) % 2` **draws enlarged chessboards:** Integer division `r / A` groups rows `0 .. A - 1` into block row `0`, rows `A .. 2A - 1` into block row `1`, and so on. Likewise, `c / B` groups columns into width-`B` block columns. Taking parity of the block coordinates colours every whole `A × B` tile uniformly while flipping colour across every tile border.

**Test the seams.** For tiles two rows high and three columns wide, cells `(1,2)`, `(1,3)`, `(2,2)`, and `(2,3)` have parities 0, 1, 1, 0. Crossing one boundary changes colour. Crossing both restores it. If the first pair has the same colour, check which divisor you used for columns.

### Diamonds and concentric square rings

Remember Manhattan distance from `LNG-12.04`. On a `(2k + 1) × (2k + 1)` square centred at `(k, k)`, cells with `abs(r - k) + abs(c - k) <= k` form a solid diamond. Change `<=` to `==` for a hollow diamond outline.

{{code: LNG-12/snippets.cpp region=pattern-diamond}}

For **concentric square rings** on any `H × W` grid, measure the distance to the nearest edge:

- `int ring = min({r, c, H - 1 - r, W - 1 - c});`
- Outer frame has `ring == 0`, next frame inside has `ring == 1`, next has `ring == 2`.
- Print `ring % 2 == 0 ? '#' : '.'`.

That single expression replaces thirty lines of messy four-side painting loops!

### Alternating / snaking rows

Suppose even rows (`0, 2, 4, ...`) fill completely with `#`. Odd rows alternate having `#` only at the right end (`W - 1`) and only at the left end (`0`).

{{code: LNG-12/snippets.cpp region=pattern-snake}}

Check `(r / 2) % 2` on the first four odd rows:

- `r = 1`: `1 / 2 == 0`, `0 % 2 == 0` → right end (`W - 1`).
- `r = 3`: `3 / 2 == 1`, `1 % 2 == 1` → left end (`0`).
- `r = 5`: `5 / 2 == 2`, `2 % 2 == 0` → right end (`W - 1`).
- `r = 7`: `7 / 2 == 3`, `3 % 2 == 1` → left end (`0`).

Using `(r / 2) % 2` removes any mutable `bool onRight = true;` flag that might accidentally toggle twice.

### Other one-line shapes to know

- **Plus sign (**`+`**)** on odd `n × n` with `mid = n / 2`: `r == mid || c == mid`.
- **X-cross (**`X`**)** on `n × n`: `r == c || r + c == n - 1`.
- **Left triangle** of height `n`: `c <= r`.
- **Right triangle** of height `n`: `c >= n - 1 - r`.
- **Centred pyramid** of height `n`: row `r` prints `n - 1 - r` leading spaces, then `2 * r + 1` stars (no trailing spaces!).

### Worked example 1: concentric rings on a 5 × 5 grid

Evaluate `ring = min({r, c, 4 - r, 4 - c})` on every cell of a `5 × 5` grid:

| `r \ c` | `0` | `1` | `2` | `3` | `4` |
|---:|:---:|:---:|:---:|:---:|:---:|
| `0` | `0` (`#`) | `0` (`#`) | `0` (`#`) | `0` (`#`) | `0` (`#`) |
| `1` | `0` (`#`) | `1` (`.`) | `1` (`.`) | `1` (`.`) | `0` (`#`) |
| `2` | `0` (`#`) | `1` (`.`) | `2` (`#`) | `1` (`.`) | `0` (`#`) |
| `3` | `0` (`#`) | `1` (`.`) | `1` (`.`) | `1` (`.`) | `0` (`#`) |
| `4` | `0` (`#`) | `0` (`#`) | `0` (`#`) | `0` (`#`) | `0` (`#`) |

Three crisp alternating rings from one formula! Notice it even works identically on rectangular grids like `5 × 8`.

### Worked example 2: solid diamond on a 5 × 5 grid

Here `k = 2`, so the centre is `(2, 2)`. Check `abs(r - 2) + abs(c - 2) <= 2`:

| `r` | Distances for `c = 0..4` | Output row |
|---:|:---:|:---:|
| `0` | `4, 3, 2, 3, 4` | `..#..` |
| `1` | `3, 2, 1, 2, 3` | `.###.` |
| `2` | `2, 1, 0, 1, 2` | `#####` |
| `3` | `3, 2, 1, 2, 3` | `.###.` |
| `4` | `4, 3, 2, 3, 4` | `..#..` |

Change `<= 2` to `== 2` and the exact same table gives the hollow diamond outline `..#..`, `.#.#.`, `#...#`, `.#.#.`, `..#..`.

### Drawing into a buffer first for overlapping shapes

When shapes overlap, or arrive in arbitrary order, allocate a blank canvas `vector<string> canvas(H, string(W, '.'));`. Paint each shape onto `canvas` in order, then print all rows once at the end.

If the bounding box is unknown upfront (like a turtle path in `Kattis:juryjeopardy`), record all visited coordinates first. Compute `minR, maxR, minC, maxC`. Allocate size `(maxR - minR + 1) × (maxC - minC + 1)` and shift every point by `(-minR, -minC)`.

### Quick reference table of classic `(r, c)` formulas

Keep this cheat sheet handy when sketching ASCII art problems on paper.

| Shape | Grid size | Condition for `'#'` (0-based `r, c`) |
|---|---|---|
| Solid filled rectangle | `H × W` | always `true` |
| Hollow frame | `H × W` | `r == 0 \|\| r == H - 1 \|\| c == 0 \|\| c == W - 1` |
| Checkerboard | `H × W` | `(r + c) % 2 == 0` |
| Enlarged checkerboard (`A × B` tiles) | `(NA) × (NB)` | `(r / A + c / B) % 2 == 0` |
| Vertical stripes | `H × W` | `c % 2 == 0` |
| Horizontal stripes | `H × W` | `r % 2 == 0` |
| Main diagonal (`\`) | `n × n` | `r == c` |
| Anti-diagonal (`/`) | `n × n` | `r + c == n - 1` |
| X-cross | `n × n` | `r == c \|\| r + c == n - 1` |
| Plus sign (`+`) | odd `n × n` | `r == n / 2 \|\| c == n / 2` |
| Left-aligned lower triangle | `n × n` | `c <= r` |
| Right-aligned lower triangle | `n × n` | `c >= n - 1 - r` |
| Solid diamond | `(2k+1) × (2k+1)` | `abs(r - k) + abs(c - k) <= k` |
| Hollow diamond | `(2k+1) × (2k+1)` | `abs(r - k) + abs(c - k) == k` |
| Concentric rings | `H × W` | `min({r, c, H - 1 - r, W - 1 - c}) % 2 == 0` |

### Turning a word description into a formula step by step

Suppose a statement describes a brand-new pattern you have never seen before. Do not guess wildly in code. Follow this three-step paper method:

1. **Draw the** `n = 5` **sample with row and column numbers** along the left and top edges (`0, 1, 2, 3, 4`).
2. **List the coordinates** `(r, c)` **of every** `#` **cell** in rows `0, 1, 2`. Look at `r + c`, `r - c`, `abs(r - mid)`, `min(r, c)`, or `r % k`.
3. **Test your formula on** `n = 1`, `n = 2`,** and one rectangular size** (like `3 × 6`) before typing it into `main()`.

That two-minute paper check saves twenty minutes of blind trial and error!

### Printing numbered or lettered patterns

Some problems print numbers or letters instead of `#` and `.`:

- **Row-major counter:** `1, 2, 3, ...` across each row equals `r * W + c + 1`.
- **Snaking numbers** (odd rows go right to left!): on even `r`, print `r * W + c + 1`; on odd `r`, print `r * W + (W - c)`.
- **Alphabet triangle:** row `r` prints `char('A' + r)` repeated `r + 1` times, or `char('A' + c)` for `c = 0 .. r`.
- **Distance heatmap from** `(sr, sc)`: print `abs(r - sr) + abs(c - sc)` (check whether spaces separate multi-digit numbers!).

When printing multi-digit numbers, check spacing requirements carefully. Always test `n = 4` (where `10` appears) so two-digit columns line up exactly as specified.

### Comparing your output character by character

When a pattern problem fails with Wrong Answer and both outputs *look* alike on screen, pipe them into a quick comparison:

- Print row lengths: `cerr << row.size() << '\n';`
- Print a visible marker around each line: `cerr << '[' << row << "]\n";`

Brackets reveal invisible trailing spaces, missing leading spaces, and stray `\r` characters instantly!

### Worked example 3: enlarged checkerboard with `N = 2, A = 2, B = 3`

Suppose you must draw a `2 × 2` grid of large tiles where every tile is `2` rows tall and `3` columns wide. Total output dimensions are `(2 * 2) × (2 * 3) = 4 × 6`.

Trace each row using `((r / A) + (c / B)) % 2 == 0 ? '#' : '.'`:

- `r = 0`: `r / 2 == 0`. Columns `0, 1, 2` have `c / 3 == 0` (`###`); columns `3, 4, 5` have `c / 3 == 1` (`...`). Output: `###...`.
- `r = 1`: `r / 2 == 0`. Exact same block row! Output: `###...`.
- `r = 2`: `r / 2 == 1`. Columns `0, 1, 2` have `1 + 0 = 1` (`...`); columns `3, 4, 5` have `1 + 1 = 2` (`###`). Output: `...###`.
- `r = 3`: `r / 2 == 1`. Exact same block row! Output: `...###`.

Notice we did not need four nested loops (`for tileR`, `for innerR`, `for tileC`, `for innerC`) at all! One clean formula maps every `(r, c)` straight to its tile parity.

### Worked example 4: centred pyramid without trailing spaces

Draw a pyramid of height `n = 4`. Row `r` (`0 .. n - 1`) prints:

- `n - 1 - r` leading spaces `' '`
- `2 * r + 1` stars `'*'`
- immediately `'\n'` (zero trailing spaces!)

| Row `r` | Spaces `3 - r` | Stars `2r + 1` | Rendered line (inside brackets) |
|---:|---:|---:|---|
| `0` | `3` | `1` | `[   *]` |
| `1` | `2` | `3` | `[  ***]` |
| `2` | `1` | `5` | `[ *****]` |
| `3` | `0` | `7` | `[*******]` |

Check `string(n - 1 - r, ' ') + string(2 * r + 1, '*')` in C++. Using the `std::string(count, char)` constructor builds each line in one readable expression and guarantees zero accidental trailing spaces.

### Worked example 5: shifting negative coordinates onto a canvas

Suppose a turtle starts at `(0, 0)` and walks through `(0, 0), (-1, 0), (-1, -2), (1, -2), (1, 1)`. You want to draw every visited cell as `'.'` and unvisited cells as `'#'`.

Negative indices cannot go directly into `vector<string>`. Compute the bounding box across all visited points first:

- `minR = -1, maxR = 1` → height `H = maxR - minR + 1 = 3`
- `minC = -2, maxC = 1` → width `W = maxC - minC + 1 = 4`

Now allocate `vector<string> canvas(3, string(4, '#'));`. Map each point `(r, c)` to `(r - minR, c - minC) = (r + 1, c + 2)`. Every coordinate lands strictly inside `0 .. H - 1` and `0 .. W - 1` with zero wasted margin!

### Common mistakes

> [!watch]
> **Using brittle counters instead of** `(r, c)` **rules.** Symptom: pattern shifts wrongly on the second half of a diamond or pyramid. Cause: manual `spaces--` / `stars += 2` counters fall out of sync. Fix: compute every cell directly from `r` and `c`.

> [!watch]
> **Using** `r % 2` **instead of** `(r / 2) % 2` **on snaking rows.** Symptom: every odd row puts `#` on the same side instead of alternating. Cause: odd numbers all share `r % 2 == 1`. Fix: divide by `2` first so pairs of rows alternate.

> [!watch]
> **Extra trailing spaces on pyramids.** Symptom: strict judge returns Wrong Answer on a shape that looks identical on screen. Cause: padding the full width with `' '` after the last `'*'`. Fix: stop printing right after the last visible character on each line.

> [!watch]
> **Writing** `== rad` **when a solid diamond is wanted (or** `<= rad` **for hollow).** Symptom: interior is empty instead of filled, or vice versa. Cause: mixing distance equality with inequality. Fix: `<= rad` fills inside; `== rad` draws the outline.

> [!watch]
> **Using** `r == H` **or** `c == W` **on a frame border.** Symptom: bottom and right borders are completely missing. Cause: valid 0-based borders end at `H - 1` and `W - 1`. Fix: write `r == 0 || r == H - 1 || c == 0 || c == W - 1`.

> [!watch]
> **A diamond with an even size.** Symptom: for `n = 4` the top row has one star and the bottom row three. Cause: `mid = n / 2` is 2, but the true middle lies between 1 and 2. Fix: read whether `n` is always odd. If not, use doubled distances such as `abs(2 * r - (n - 1))`.

> [!watch]
> **The line break in the wrong loop.** Symptom: every character stands on a line of its own, or the whole picture is one line. Cause: `cout << '\n'` stands inside the loop over `c`, or after both loops. Fix: put it after the inner loop, but still inside the loop over `r`.

### Time and space complexity

Printing an `H × W` pattern outputs `HW` characters, so time complexity is $O(HW)$ (optimal). Printing directly row by row uses $O(1)$ extra memory. Using a `vector<string>` canvas uses $O(HW)$ memory.

### Check yourself

1. **Q1:** On a `4 × 5` grid, which cells belong to the hollow frame border?

<details class="answer">
<summary>Show answer</summary>

Every `(r, c)` where `r == 0 || r == 3 || c == 0 || c == 4`.

</details>
2. **Q2:** What symbol appears at `(2, 3)` in a checkerboard starting with `'#'` at `(0, 0)`?

<details class="answer">
<summary>Show answer</summary>

`'.'`, because `2 + 3 = 5` is odd, and `'#'` stands where the sum is even.

</details>
3. **Q3:** In an enlarged checkerboard with block height `A = 2` and width `B = 3`, which block holds `(3, 4)`?

<details class="answer">
<summary>Show answer</summary>

Block `(3 / 2, 4 / 3) = (1, 1)`. Since `1 + 1 = 2` is even, it matches the top-left tile colour.

</details>
4. **Q4:** What is `ring = min({r, c, 6 - r, 6 - c})` at cell `(2, 5)` on a `7 × 7` grid?

<details class="answer">
<summary>Show answer</summary>

`min({2, 5, 4, 1}) = 1` (one step inside the right border).

</details>
5. **Q5:** On row `r = 5` of `snakeRows(7, 4)`, which column holds `'#'`?

<details class="answer">
<summary>Show answer</summary>

`(5 / 2) % 2 = 2 % 2 = 0`, so `'#'` sits at the right end, column `W - 1 = 3`.

</details>

6. **Q6:** How many cells does the border of a `4 × 5` frame have?

<details class="answer">
<summary>Answer</summary>

14. The two rows have 5 each and the two columns 4 each, which makes 18. The four corners were counted twice, so subtract 4.

</details>

### What to practise next

- **Drill 1:** Print a hollow diamond of odd size `n` using `abs(r - mid) + abs(c - mid) == mid`.
- **Drill 2:** Print concentric square rings on any `H × W` grid using `min({r, c, H - 1 - r, W - 1 - c}) % 2`.
- **Drill 3:** Print an `(N * A) × (N * B)` enlarged checkerboard using `((r / A) + (c / B)) % 2`.
- **Try online:** `AtCoder ABC 250 B — Enlarged Checker Board` and `AtCoder ABC 264 B — Nice Grid` (linked in the Practice panel).

### Quick recap

- Think per cell `(r, c)` with a boolean rule instead of juggling counters.
- Frame = `r == 0 || r == H - 1 || c == 0 || c == W - 1`; checkerboard = `(r + c) % 2`; diamond = `abs(r - k) + abs(c - k) <= k`.
- `min({r, c, H - 1 - r, W - 1 - c})` draws concentric rings in one expression.
- Paint into a `vector<string>` canvas first when shapes overlap or bounds are discovered dynamically.
- Watch trailing spaces, separators, and exact symbols on every line.
