---
id: ALG-06.03
title: "Determinant"
level: L7
hard: false
prereqs: [ALG-06.02]
cues: ["determinant", "row operations", "sign of permutation", "modular determinant", "singular matrix"]
---

> [!story] The stretched rubber sheet
> Draw a square with the area 1 on a rubber sheet and pull at the sheet. The square becomes a slanted parallelogram. Its new area says by how much **every** figure on the sheet has grown. A circle, a face, a letter: all by the same factor.
>
> This factor is the determinant. If it is 0, the sheet has been pressed into a line, and nobody can say any more where a point was before. If it is negative, the sheet has also been turned over.

### The picture: shear until it is a box

> [!picture] Same area, simpler shape
> A stack of cards can be pushed sideways without changing its volume. Do that until the slanted body becomes a box with right angles.
>
> | With the rubber sheet | In the matrix |
> |---|---|
> | the slanted figure | the rows as edges |
> | pushing the stack sideways | adding a multiple of one row to another |
> | turning the sheet over | swapping two rows: the sign changes |
> | the edges of the box | the pivots |
> | the volume | the product of the pivots |

![Shearing keeps area.](img/det.svg)

### The idea in plain words

Bring the matrix into the staircase form. Adding multiples of rows changes nothing. Each swap changes the sign. In the end, the product of the numbers on the diagonal is the answer.

### A tiny example by hand

The matrix with the rows (0, 1) and (1, 0):

{{trace: ALG-06/det.trace.md}}

One swap, then two pivots of 1: the result is −1.

> [!pause] Predict first
> And for the rows (2, 3) and (4, 6)?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The second row is twice the first. After clearing, it is zero, so the determinant is 0.
>
> </details>

### The precise version

The determinant of an `n` by `n` matrix is

`det A = Σ over all permutations π of sign(π)·a[1][π(1)]·a[2][π(2)]·…·a[n][π(n)]`.

`sign(π)` is 1 if the permutation has an even number of inversions, otherwise −1. For `n = 2` this is `ad − bc`.

It has three properties that suffice for the calculation:

1. If a multiple of one row is added to **another** row, it stays the same.
2. If two rows are swapped, it changes its sign.
3. For a triangular matrix, it is the product of the diagonal.

{{code: ALG-06/det.teach.cpp region=solve}}

### Why it works

**Swapping.** Each permutation is combined with one more swap. This reverses every sign.

**Two equal rows give 0.** Swap them: the matrix is the same, but the sign changes. So `d = −d`, and `d = 0`.

**Adding.** The formula contains exactly one factor from each row. So it is linear in each row. If `t` times row `k` is added to row `i`, the old determinant arises plus `t` times a determinant with two equal rows, that is 0.

**Triangular form.** A product is nonzero only if no factor is 0. In the last row only the last column is possible, then in the row above it only the one before, and so on. One permutation remains.

**In one breath.** Shear to a triangle, count the swaps, multiply the diagonal.

**Check on the tiny example.** `0·0 − 1·1 = −1` ✓.

### What it costs

`O(n³)`, in a local run 0.026 seconds for `n = 400` modulo `10^9 + 7`. The formula with permutations needs `n!·n` steps: only for `n ≤ 10`, but ideal for tests.

### Example problem E1: the determinant

> **Problem.** The determinant of a matrix of whole numbers modulo `10^9 + 7`.
>
> Limits in the local tests: `n ≤ 5`.
>
> Example: matrices with the determinant 0; a 1 by 1 matrix.

**From first reading to a plan.** Usually the word "determinant" does not appear. It hides behind "number of spanning trees" ([[ALG-06.06]]) or "disjoint paths" ([[CMB-07.05]]).

**Testing.** The sum over all permutations.

{{code: ALG-06/det.contest.cpp region=snippet}}

### A larger example

Rows (2, 3, 1), (4, 7, 5), (6, 18, 22).

1. Row 2 minus 2 times row 1: (0, 1, 3).
2. Row 3 minus 3 times row 1: (0, 9, 19).
3. Row 3 minus 9 times row 2: (0, 0, −8).

The diagonal: `2·1·(−8) = −16`. There was no swap.

**Test by expansion along the first row:** `2·(7·22 − 5·18) − 3·(4·22 − 5·6) + 1·(4·18 − 7·6) = 2·64 − 3·58 + 30 = −16` ✓.

### Rules that save calculation

- `det(A·B) = det A · det B`: stretch twice, multiply the factors.
- `det(A^(−1)) = 1/det A`.
- The determinant stays the same if rows and columns are exchanged. So all rules hold for columns as well.
- If one row is multiplied by `t`, the determinant is multiplied by `t`. If the **whole** matrix is multiplied by `t`, it is multiplied by `t^n`.
- **Block form:** if there is a block of zeros at the bottom left, the determinant is the product of the determinants of the two diagonal blocks.

**Known patterns.** The Vandermonde matrix with the rows `(1, x_i, x_i², …)` has the determinant `Π for i < j of (x_j − x_i)`. For `x = 1, 2, 3`: `1·2·1 = 2`. So it is nonzero for different `x_i`. That is the reason why a polynomial of degree `n − 1` is determined by `n` points.

**A small change.** If only one row changes, one does not need to start again: `det(A + u·v^T) = det A·(1 + v^T·A^(−1)·u)`. With the inverse at hand, that costs `O(n²)`.

> [!pause] Quick check
> `A` is 3 by 3 with the determinant 5. What is the determinant of `2A`?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `2³·5 = 40`.
>
> </details>

### Exact values for whole numbers

Sometimes the real value is wanted, not the remainder. Three ways:

1. **With several primes.** Compute it modulo two or three primes and combine. Hadamard's bound says how large it can be: at most the product of the row lengths.
2. **Without fractions (Bareiss).** Replace each step by `a[i][j] = (a[i][j]·a[k][k] − a[i][k]·a[k][j]) / previous pivot`. The division always works out exactly. The numbers in between are themselves determinants of smaller parts, so they do not grow too much.
   For the example above: with the pivot 2, the rest becomes (2, 6), (18, 38). For instance, `7·2 − 4·3 = 2` and `22·2 − 6·1 = 38`. In the next step, `(38·2 − 18·6)/2 = −32/2 = −16`. The last number is the determinant itself, and no fraction has appeared.
3. **Zero or not?** Compute it modulo a random large prime. If the result is not 0, the determinant is certainly not 0. If it is 0, it is so with a high probability.

### Where determinants appear in problems

- **Areas and volumes.** The cross product in the plane is the 2 by 2 determinant, the volume in space the 3 by 3 one ([[GEO-03.08]]). "Three points on a line" and "four points in a plane" are determinants equal to 0.
- **Changing the units of counting.** The whole-number points of the plane are covered by the steps (2, 1) and (1, 3). Which share of all points can be reached? The parallelogram has the area `2·3 − 1·1 = 5`, so every fifth point. In general, the number of classes of points is the absolute value of the determinant.
- **Counting trees and paths.** See [[ALG-06.06]] and [[CMB-07.05]].
- **A test for matchings.** Put a random number at `(i, j)` if the pair is allowed, otherwise 0. If the determinant modulo a large prime is not 0, there is a perfect matching. If it is 0, there is none, with a high probability. The reason: different matchings give different products, and they cancel only by a rare accident.
- **Recurrences for band matrices.** Let `D_n` be the determinant of the matrix with 2 on the diagonal and −1 beside it. Expansion gives `D_n = 2·D_(n−1) − D_(n−2)`, with `D_1 = 2`, `D_2 = 3`. So `D_n = n + 1`. For such matrices, no elimination is needed at all.

### Cramer's rule and permanents

**Cramer's rule:** the solution of `A·x = b` is `x_i = det(A_i)/det A`, where in `A_i` the column `i` is replaced by `b`. For `n = 2` and `n = 3` this is handy, and for proofs too: it shows that the solutions are fractions with the denominator `det A`. For larger `n`, elimination is faster.

**The permanent** is the same sum without signs. For a matrix of zeros and ones it counts the perfect matchings of a bipartite graph. It looks simpler, but the trick with the equal rows no longer works. No fast method is known; with subsets it takes `O(2^n·n)`. Modulo 2 both are the same, since there `−1 = 1`: so the **parity** of the number of matchings is easy.

### Where the picture breaks

> [!picture] Where the rubber sheet differs
> Areas are positive real numbers. Here one also calculates modulo `p`.
>
> | The picture suggests | What is true |
> |---|---|
> | the determinant measures "how large" the numbers are | the rows (1000, 1000), (1000, 1001) have the determinant 1000, not a million |
> | almost flat means small determinant | modulo `p` there is no "almost" |
> | 0 modulo `p` means flat | only modulo `p`: the matrix may be invertible over the fractions |
> | the volume tells the shape | infinitely many matrices have the same determinant |

### Mistakes and misconceptions

> [!watch] Forgetting the sign in swaps
> The program is then right for half of all tests. A test with the rows (0, 1), (1, 0) shows it.

> [!watch] Dividing the pivot row and forgetting the factor
> The matrix has 2 and 3 on the diagonal and zeros elsewhere: the determinant is 6. If each pivot row is divided by its pivot, the diagonal becomes 1, 1, and the program prints 1. Each division also divides the determinant. Multiply the answer by the pivot before you divide the row.

> [!watch] Multiplying the changed row
> "3 times row 2 minus 2 times row 1" as the new row 2 multiplies the determinant by 3.

> [!watch] Starting the product at 0
> Then every determinant is 0, whatever the matrix. A product starts with the number that changes nothing, 1. This also gives the right value for the matrix with 0 rows, which occurs when you cross out the only row of a tiny graph.

> [!watch] Using `double` and rounding
> For `n = 20` with numbers up to 100, the value can have over 40 digits. A `double` has 16.

> [!watch] A determinant for a table that is not square
> For 2 rows and 3 columns there is none: no product takes one number from every row **and** every column. A program without a test stops at the second pivot and prints something. If you want to know how independent the rows are, compute the rank.

> [!watch] `det(A + B) = det A + det B`
> False: for two identity matrices with `n = 2`, the left side is 4 and the right side is 2.

### Check yourself

**1. Compute by hand.** The rows (3, 1), (5, 2)?

<details class="answer">
<summary>Answer</summary>

1: `3·2 − 1·5`.

</details>

**2. Compute by hand.** The rows (2, 1, 1), (1, 3, 2), (1, 0, 0)?

<details class="answer">
<summary>Answer</summary>

Expand along the last row: `1·(1·2 − 1·3) = −1`.

</details>

**3. Predict.** What happens to the determinant if the rows are written in reverse order for `n = 4`?

<details class="answer">
<summary>Answer</summary>

Nothing. Four rows are reversed by two swaps, and each swap changes the sign once, so the two changes cancel.

</details>

**4. True or false.** A matrix with a row of zeros has the determinant 0.

<details class="answer">
<summary>Answer</summary>

True. Each product contains one factor from this row, so each is 0.

</details>

**5. Find the bug.** A program swaps the rows even if `sel == c` and changes the sign each time.

<details class="answer">
<summary>Answer</summary>

Swapping a row with itself is no swap. The sign may change only for `sel != c`.

</details>

**6. What changes if.** the modulus is not prime?

<details class="answer">
<summary>Answer</summary>

The pivot may have no inverse. Eliminate with Euclid's algorithm between two rows, and count the swaps.

</details>

**7. Explain it back.** Why does a matrix with the determinant 0 have no inverse?

<details class="answer">
<summary>Answer</summary>

`det A · det A^(−1)` would have to be 1. In the picture: the sheet has been pressed flat, and different points have fallen onto one another.

</details>

### Change one thing

You need the determinant after deleting row `i` and column `j`, for **all** `i` and `j`. Predict a method in `O(n³)`.

If `det A ≠ 0`: `A^(−1)[j][i] = (−1)^(i+j)·M_ij/det A`, where `M_ij` is the wanted determinant. So compute the inverse once and read off all values.

### Quick recap

- The determinant is the factor by which volumes grow, with a sign.
- Elimination: shearing changes nothing, swapping changes the sign.
- Product of the pivots; `O(n³)`.
- 0 means: rows depend on each other, no inverse.
- The permanent looks similar, but is hard.
