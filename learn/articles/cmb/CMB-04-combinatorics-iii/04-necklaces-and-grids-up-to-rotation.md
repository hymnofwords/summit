---
id: CMB-04.04
title: "Necklaces and grids up to rotation"
level: L5
hard: false
prereqs: [CMB-04.03]
cues: ["colour a grid up to rotation", "square tiles rotated", "four rotations of a board", "orbits of cells", "cube face colouring", "count patterns under 90 degree turns"]
---

> [!story] The tile factory
> A factory prints square tiles with an `n x n` pattern of dots in `k` colours. A customer can lay a tile any way up, so patterns that differ only by a quarter turn are the same product. How many products are there?
>
> For `n = 3` and two colours there are 512 patterns. Drawing and comparing them by hand is an afternoon; for `n = 100` it is impossible.

[[CMB-04.02]] counted necklaces. A square grid under rotation uses the same lemma with a different group: the four turns. All the work is counting how many cells must share a colour.

### The picture: cells on a carousel

> [!picture] Turning the board carries cells in circles
> A quarter turn moves each cell to another. Follow one cell for four turns and it comes back. The cells visited form a group. A pattern survives the turn only if each group has one colour.
>
> | On the carousel | In the count |
> |---|---|
> | a turn | a symmetry |
> | the cells carried together | a cycle of the permutation |
> | one colour per group | `k` choices per cycle |
> | the whole board survives | `k^(number of cycles)` |
> | four turns | average of four terms |

![A four by four grid; cells sharing a letter are carried into each other by a quarter turn.](img/grid.svg)

### The idea in plain words

**For each rotation, count its cycles of cells.** The pattern fixed by the rotation chooses one colour per cycle, so there are `k^cycles` of them. Average over the four rotations.

The cycle counts are simple formulas in `n`, so no grid is ever built.

### A tiny example by hand

A `2 x 2` grid with two colours.

> [!pause] Before the table: predict
> Under a half turn, which pairs of cells must match?

{{trace: CMB-04/grid.trace.md}}

No turn: all 16 patterns. Quarter turns: all four cells are one cycle, `2` patterns each. Half turn: two cycles, `4`. The total `24` divided by `4` is `6`.

### The precise version

With `c = n^2` cells:

| rotation | cycles of cells |
|:---|:---:|
| none | `c` |
| 180° | `ceil(c / 2)` |
| 90° and 270° | `ceil(c / 4)` |

The count is `(k^c + k^ceil(c/2) + 2 k^ceil(c/4)) / 4`.

{{code: CMB-04/grid.teach.cpp region=solve}}

Rules to remember:

1. `ceil(c/2)` covers the fixed centre cell when `n` is odd.
2. `ceil(c/4)` likewise.
3. `c` **can be** `10^18`**;** exponentiate with a fast power.
4. **Divide by 4** with a modular inverse.

### Why it works

**In one breath.** A pattern is unchanged by a turn exactly when it is constant on each cycle of the turn's cell permutation.

**Proof.** A turn `g` sends cell `x` to cell `g(x)`. A pattern `f` is fixed when `f(g(x)) = f(x)` for every `x`, which by repeating gives `f` constant along each cycle, and conversely. Cycles are chosen independently, so there are `k^cycles` fixed patterns. For the quarter turn, cell `(r, c)` goes to `(c, n-1-r)`. Four applications return it. No cell other than the centre returns sooner, so cycles have length 4 except the centre (length 1) when `n` is odd. Hence `floor(c/4) + (c mod 4) = ceil(c/4)` since `c mod 4` is `0` or `1` for squares. For the half turn, cycles have length 2 except the centre, giving `ceil(c/2)`.

Then apply Burnside, with group of size 4.

**Check on the tiny example.** `c = 4`: `16 + 4 + 2 + 2 = 24`. ✓

### What it costs

Four fast powers, `O(log c)`.

| `n` | `k` | products |
|:---:|:---:|:---:|
| 1 | 2 | 2 |
| 2 | 2 | 6 |
| 3 | 2 | 140 |

For `n = 3, k = 2`: `(512 + 32 + 8 + 8) / 4 = 140`.

The exponent is about the number of cells, `n²`. A fast power needs about `2 · log₂ n` squarings for it. Even for `n = 10^9` that is around 60 per power.

Listing the boards instead works only for tiny ones. A 3 × 3 board with two colours has 512 colourings, but a 6 × 6 board already has `2^36`, about 7·10^10.

### Example problem E1: the tile factory

> **Problem.** Count `n x n` grids over `k` colours up to rotation, modulo `10^9 + 7`.
>
> Limits: `1 ≤ n ≤ 10^9`, `1 ≤ k ≤ 10^9`.
>
> Example: `n = 2, k = 2` gives `6`.

**Plan.** Compute `c = n^2` as a 64-bit integer, then the four powers.

**Testing.** The program was compared with a brute force that rotates every grid and keeps the smallest form, for small boards.

**Contest version.**

{{code: CMB-04/grid.contest.cpp region=snippet}}

**Exponent size.** `n^2` up to `10^18` fits in `long long`. The fast power accepts it directly; there is no need to reduce the exponent.

### Why reducing the exponent is risky

If you wish to reduce a huge exponent modulo `p - 1` (Fermat), the base must not be divisible by `p`. With `k = p`, the power is `0` but the reduced exponent might give `1`. Keeping the true exponent avoids the trap.

### Adding flips

With reflections the group has eight elements. The two axis flips fix `k^(n ceil(n/2))` patterns. The two diagonal flips fix `k^(n(n+1)/2)`. Then divide the total of all eight by 8. For `n = 2, k = 2`: rotations give 24, axis flips `2 * 4 = 8`, diagonal flips `2 * 8 = 16`, total `48 / 8 = 6`.

### Worked example: a cube

Colour the six faces of a cube with `k` colours, counting rotations of the cube as the same. The 24 rotations sort by type:

| type | number | face cycles |
|:---|:---:|:---:|
| identity | 1 | 6 |
| quarter turn about a face axis | 6 | 3 |
| half turn about a face axis | 3 | 4 |
| turn about a corner | 8 | 2 |
| half turn about an edge | 6 | 3 |

The count is `(k^6 + 3k^4 + 12k^3 + 8k^2) / 24`. For `k = 2` that is `(64 + 48 + 96 + 32) / 24 = 10`.

The recipe never changes: list symmetries, count cycles, average.

### Necklaces again, with a condition

Suppose adjacent beads must differ. Then `Fix(r)` is the number of proper colourings of a cycle of length `g = gcd(r, n)`, which is `(k-1)^g + (-1)^g (k-1)`, and `0` when `g = 1` since a single bead touches itself. The average gives the count of proper necklaces. For `n = 4, k = 3`: terms `18, 0, 6, 0` sum to `24`, divided by `4` gives `6`.

### Worked example: exactly two black tiles

A `3 x 3` board, exactly `a` cells black, the rest white, counted up to rotation. A fixed pattern colours whole cycles. The cycles are:

- no turn: nine of length 1,
- quarter turn, left and right: two of length 4 and the centre,
- half turn: four of length 2 and the centre.

| black cells | no turn | quarter turns | half turn | boards |
|:---:|:---:|:---:|:---:|:---:|
| 1 | 9 | 1 + 1 | 1 | `12 / 4 = 3` |
| 2 | 36 | 0 + 0 | 4 | `40 / 4 = 10` |
| 4 | 126 | 2 + 2 | 6 | `136 / 4 = 34` |

One black cell: corner, edge or centre, so 3. ✓ For four black cells under a quarter turn one of the two long cycles must be black, so 2 ways. Under a half turn choose two of the four pairs: 6.

### Worked example: how many dice are there?

Write the numbers 1 to 6 on the faces of a cube. All six are different, so no rotation except "no turn" can leave a numbering as it is. Burnside gives `720 / 24 = 30` different dice.

On a real die, opposite faces add up to 7. The number of such numberings is `6 · 4 · 2 = 48`: choose the face for 1, then for 2, then for 3. Their partners are forced. Again only "no turn" fixes them: `48 / 24 = 2`. So there are two real dice, a left-handed and a right-handed one.

When all labels are different, Burnside becomes plain division. That was the special case in which dividing works.

### Worked example: a pyramid with four faces

A tetrahedron has 12 rotations: no turn, 8 turns about a corner (one face stays, three move in a cycle), and 3 half turns about the middle of an edge (two pairs of faces are exchanged). With `k` colours:

`(k^4 + 8·k^2 + 3·k^2) / 12 = (k^4 + 11 k^2) / 12`.

For `k = 2` that is `(16 + 44) / 12 = 5`: with 0, 1, 2, 3 or 4 black faces, one each. ✓ On such a small body every two faces are neighbours, so the number of black ones already says everything.

**How to list the rotations of a body** without forgetting any: count for one face how many places it can go to, and in how many ways it can be turned there. Tetrahedron `4 · 3 = 12`, cube `6 · 4 = 24`, dodecahedron `12 · 5 = 60`. If your list has another length, something is missing.

### Where the picture breaks

> [!picture] Where cycle counting stops being enough
> Cycles must be free to choose.
>
> | The picture says | What to remember |
> |---|---|
> | one colour per cycle | constraints between cycles need a DP on the quotient shape |
> | cycles have clean formulas | odd and even sizes differ; test both |
> | only turns | a torus that also scrolls has `n^2` shifts, needing gcds of two shifts |
> | colours unlimited | fixed colour counts need a knapsack over cycle lengths |

### Mistakes and misconceptions

> [!watch] Rounding the number of cycles down
> In a 3 by 3 grid, the half turn has four pairs and the centre: 5 cycles. `9 / 2 = 4` forgets the centre. Together with the quarter turns, two colours give 134 instead of 140. Round up: `(c + 1) / 2` and `(c + 3) / 4`.

> [!watch] Counting only one quarter turn
> The turns by 90° and by 270° are two different moves with the same number of fixed grids. For 2 by 2 the sum is `16 + 2 + 4 + 2 = 24`. With only one of them it is 22, which 4 does not divide.

> [!watch] Using `n` instead of `n²`
> A 2 by 2 grid has four cells and 16 colourings with two colours. The necklace formula with `n = 2` sees only two beads and 4 colourings. Count cells first, `c = n · n`, and derive the cycles from `c`.

> [!watch] Adding reflections that are not allowed
> For 3 by 3 and two colours there are 140 grids up to turning, but only 102 if you may also turn the tile over. A printed tile has a back side, so flipping is not possible there. Decide from the statement.

> [!watch] `n * n` in `int`
> From `n = 46,341` on, the square no longer fits. The exponent becomes negative, and the power loop ends at once with 1. Write `long long c = 1LL * n * n`.

> [!watch] Dividing the remainder by 4
> Modulo 7, the sum 24 becomes 3, and `3 / 4` is 0. The right value is 6. Multiply by the inverse of 4 modulo the prime.

> [!watch] Reducing the exponent modulo the prime
> To keep `n²` small, somebody writes `n² % p` in the exponent. Modulo 5 you have `2^5 = 32 = 2`, but the exponent `5 % 5 = 0` gives 1. Exponents repeat with `p - 1`, not with `p`. Up to `n = 10^9`, `n²` fits into 64 bits, so do not reduce at all.

### Check yourself

**1. Predict.** Cycles under a quarter turn for `n = 3`?

<details class="answer">
<summary>ceil(9/4)</summary>

`3`: corners, edge middles, centre.

</details>

**2. True or false.** For `n = 1` the answer is `k`.

<details class="answer">
<summary>One cell</summary>

True. With one cell, all four turns fix all `k` colourings, and `4k / 4 = k`.

</details>

**3. Find the bug.** `(k^c + k^(c/2) + k^(c/4)) / 4`

<details class="answer">
<summary>Four terms</summary>

There are two quarter turns, left and right, so this term occurs twice. And for an odd side the middle cell stays alone: use `⌈c/2⌉` and `⌈c/4⌉`.

</details>

**4. What changes if...** only half turns are allowed?

<details class="answer">
<summary>Smaller group</summary>

Two moves remain: `(k^c + k^ceil(c/2)) / 2`.

</details>

**5. Compute by hand.** Cube with `k = 1`.

<details class="answer">
<summary>Sum of coefficients</summary>

`(1+3+12+8)/24 = 1`.

</details>

**6. Explain it back.** Why does a fixed pattern have to be constant on a cycle?

<details class="answer">
<summary>Repeat the equality</summary>

The turned grid must equal the old one, so each cell has the colour of the cell that moves onto it. Follow this round the cycle: all are equal.

</details>

### Worked example: the three by three board

Label the cells of a `3 x 3` board by the group they fall into under a quarter turn: the four corners form one group, the four edge middles another, the centre a third. A pattern unchanged by a quarter turn picks three colours, so `8` patterns for two colours.

Under a half turn, opposite cells pair up: two corner pairs, two edge pairs and the centre, five groups, `32` patterns. No turn: `2^9 = 512`. The average is `(512 + 8 + 32 + 8) / 4 = 140`.

### Counting cycles by program

When the symmetry is unfamiliar, do not derive formulas. Write the symmetry as an array `to[x]`, follow cycles with a visited flag, and count them, as in [[NT-05.07]]. Then add `k^cycles`. This works for any board and any set of symmetries, and it is the safest way to check a formula you derived by hand.

### Limited numbers of each colour

Suppose exactly `a` cells must be black. A fixed pattern chooses whole cycles to be black, so you need the number of ways to pick cycles whose sizes add to `a`. For the quarter turn on `3 x 3` the sizes are `4, 4, 1`. With `a = 4`: choose one of the two 4-cycles, `2` ways. With `a = 5`: one 4-cycle and the centre, `2` ways. This is a small knapsack over cycle sizes, done once per symmetry.

For `a = 1` only patterns using the centre survive a turn: identity `9`, each turn `1`, total `12 / 4 = 3`: a corner, an edge middle, or the centre.

### Why the same method counts dice and molecules

Nothing in the argument used colours or squares. It needs a set of positions, a group moving them, and independent choices per position. Chemists use it to count isomers and game designers to count distinct tiles.

### Change one thing

The grid wraps around, and you may scroll it as well as turn it. Predict the difficulty. There are `4 n^2` symmetries, and each needs its own cycle count; for small `n` compute cycles by simulation.

### Variants and extensions

- **Any group of moves.** List the moves by their cycle lengths. This list, written as a polynomial, is the cycle index ([[CMB-05.01]]).
- **Triangle and hexagon boards** with their own turns.
- **A fixed number of each colour.** For a move, each cycle gets one colour. Count the ways with a small knapsack over the cycles.
- **A check by force.** For tiny sizes, turn every colouring in all ways, keep the smallest version, and count the different ones.

### What to practise next

- Check the `n = 3` count with your brute force.
- Derive the flip formulas yourself.
- Continue with identities.

### Quick recap

- Cycles of cells per symmetry.
- `k^cycles` fixed patterns.
- Average over the group.
- Watch the centre cell.
