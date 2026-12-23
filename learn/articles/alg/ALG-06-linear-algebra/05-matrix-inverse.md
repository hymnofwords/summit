---
id: ALG-06.05
title: "Matrix inverse"
level: L7
hard: false
prereqs: [ALG-06.04]
cues: ["matrix inverse", "Gauss-Jordan", "singular matrix", "augmented matrix", "solve many right sides"]
---

> [!story] The way back from the mixer
> A paint mixer turns two basic colours into two shades by fixed recipes: "2 parts of red and 1 part of blue" and "1 part of each". Now a customer brings shades and wants to know how much red and blue they contain. If that happens once, you solve two equations. If it happens a thousand times a day, you want a machine that works **backwards**.
>
> This machine is the inverse matrix. It is computed once, and after that every answer is a single multiplication.

### The picture: two tables side by side

> [!picture] The recorder beside the workbench
> On the left lies the matrix, on the right a clean table with ones on the diagonal. Everything done on the left is repeated on the right.
>
> | In the workshop | In the program |
> |---|---|
> | the mixer | the matrix `A` |
> | the workbench | the left half of the row |
> | the recorder that notes every step | the right half, at the start the identity matrix `I` |
> | the workbench is tidy | on the left stands `I` |
> | the finished machine backwards | on the right stands `A^(−1)` |
> | a shade that can be mixed in two ways | no pivot: there is no inverse |

![What turns A into I turns I into B.](img/inverse.svg)

### The idea in plain words

Solve `A·x = b` for all right-hand sides at the same time. It is enough to solve it for the `n` unit vectors, since each `b` is a sum of multiples of them. So write all of them as `n` columns on the right and eliminate **once**.

### A tiny example by hand

The rows (2, 1) and (1, 1) modulo 5:

{{trace: ALG-06/inverse.trace.md}}

Test: `(2, 1)·(1, 4) = 2 + 4 = 6 = 1`, `(2, 1)·(4, 2) = 8 + 2 = 0`. The second row: `1 + 4 = 0`, `4 + 2 = 1` ✓.

> [!pause] Predict first
> Which determinant has this matrix, and what does it say?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `2 − 1 = 1`. It is not 0, so there is an inverse.
>
> </details>

### The precise version

`B` is the **inverse** of the square matrix `A` if `A·B = B·A = I`. There is one exactly when the rank is `n`, or when the determinant is not 0.

1. Append `I` on the right.
2. For each column: find a pivot, swap, divide, clear the column in **all** other rows. If there is no pivot, stop: there is no inverse.
3. Cut off the left half.

{{code: ALG-06/inverse.teach.cpp region=solve}}

For `n = 2` there is the formula: from the rows (a, b), (c, d) come (d, −b), (−c, a), each divided by `ad − bc`.

### Why it works

**Each row operation is a multiplication from the left** by a small matrix. For instance, swapping two rows is the multiplication by the identity matrix with these rows swapped. All steps together are a matrix `E`. On the left, `E·A = I`. On the right, `E·I = E`. So `E` stands there, and it is the inverse.

**Why also from the other side?** `E` is a product of invertible steps, so it has an inverse `F` itself. From `E·A = I` follows `A = F`, and `F·E = I` says `A·E = I`.

**Why no inverse without a full rank?** Then there is an `x ≠ 0` with `A·x = 0`. Any `B` would give `B·A·x = 0`, not `x`.

**In one breath.** The steps that tidy up `A` are the way back, and the identity matrix records them.

**Check on the tiny example.** With the formula: `ad − bc = 1`, so (1, −1), (−1, 2), that is (1, 4), (4, 2) modulo 5 ✓.

### A larger example

The rows (1, 2, 0), (0, 1, 3), (1, 0, 1) modulo 5. The left half is before the line, the right half after it.

| Step | Row 1 | Row 2 | Row 3 |
|---|---|---|---|
| start | 1 2 0 / 1 0 0 | 0 1 3 / 0 1 0 | 1 0 1 / 0 0 1 |
| clear column 1 | 1 2 0 / 1 0 0 | 0 1 3 / 0 1 0 | 0 3 1 / 4 0 1 |
| clear column 2 | 1 0 4 / 1 3 0 | 0 1 3 / 0 1 0 | 0 0 2 / 4 2 1 |
| divide by 2, clear column 3 | 1 0 0 / 3 4 3 | 0 1 0 / 4 3 1 | 0 0 1 / 2 1 3 |

Test with the first row of the matrix: `1·(3, 4, 3) + 2·(4, 3, 1) = (11, 10, 5) = (1, 0, 0)` ✓. Modulo 7 the same matrix has no inverse: its determinant is 7.

### What it costs

`O(n³)`, about three times the work of a single system, since the rows are twice as long and everything is cleared upwards as well. Each further right-hand side costs `O(n²)`.

### Example problem E1: the inverse or NO

> **Problem.** Print the inverse of a matrix modulo a small prime, or `NO`.
>
> Limits in the local tests: `n ≤ 3`, `p` is 2 or 3.
>
> Example: the 1 by 1 matrix (0) gives `NO`.

**From first reading to a plan.** Before you write an inverse, ask whether you need it. For **one** right-hand side, solve the system directly.

**Testing.** All `p^(n²)` matrices are tried out as `B`.

{{code: ALG-06/inverse.contest.cpp region=snippet}}

### When the inverse is worth it

**Many questions with the same matrix.** `q` right-hand sides cost `O(n³ + q·n²)`.

**Going backwards.** A state changes by `s → A·s` in each step. Then `s → A^(−1)·s` goes back. So you can walk through a sequence in both directions, or undo a prefix: with prefix products `P_i = A_1·…·A_i`, the product of the section from `l + 1` to `r` is `P_l^(−1)·P_r`. That answers range questions about matrix products in `O(k³)` without a tree, if all matrices are invertible.

**Small changes.** If `A` changes by a matrix of rank 1, `A' = A + u·v^T`, the new inverse is

`A^(−1) − (A^(−1)u)(v^T A^(−1))/(1 + v^T A^(−1) u)`.

That costs `O(n²)` in place of `O(n³)` (formula of Sherman and Morrison). If the denominator is 0, the new matrix has no inverse. A changed entry, row or column is always such a change.

Example over the fractions: the rows (2, 1), (1, 1) have the inverse (1, −1), (−1, 2). Now the first entry grows from 2 to 3. Then `u = v = (1, 0)`, so `A^(−1)u = (1, −1)`, `v^T A^(−1) = (1, −1)`, and the denominator is `1 + 1 = 2`. Subtract the products of (1, −1) and (1, −1), divided by 2: (1/2, −1/2), (−1/2, 3/2). Test: `(3, 1)·(1/2, −1/2) = 3/2 − 1/2 = 1` ✓ and `(3, 1)·(−1/2, 3/2) = 0` ✓.

This is useful in problems with many small updates and questions such as "what is the determinant now?" or "is there still a perfect matching?" After a few hundred updates with `double`, calculate the inverse anew, since the errors add up. Modulo a prime this is not necessary.

**Which entry may be deleted?** For a perfect matching with random numbers in the matrix: the edge `(i, j)` belongs to some perfect matching exactly when `A^(−1)[j][i] ≠ 0` (with a high probability). So one inversion answers it for all edges.

> [!pause] Quick check
> `A` has the inverse `B`. What is the inverse of `A²`?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `B²`. `A·A·B·B = A·B = I`.
>
> </details>

### Is there something faster than n³?

Strassen found in 1969 that two 2 by 2 matrices can be multiplied with 7 products in place of 8. Applied to blocks recursively, this gives `O(n^2.81)`. The seven products for (a, b; c, d) times (e, f; g, h):

`(a+d)(e+h)`, `(c+d)e`, `a(f−h)`, `d(g−e)`, `(a+b)h`, `(c−a)(e+f)`, `(b−d)(g+h)`.

For (1, 2; 3, 4) times (5, 6; 7, 8) these are 65, 35, −2, 8, 24, 22, −30. The top left entry is `65 + 8 − 24 − 30 = 19 = 1·5 + 2·7` ✓. The top right one is `−2 + 24 = 22`, the bottom left one `35 + 8 = 43`, the bottom right one `65 − 35 − 2 + 22 = 50`.

Multiplying, inverting, the determinant and solving systems are all equally hard in this sense: a faster method for one gives a faster one for the others. For contests with `n ≤ 500`, the simple method with three loops and a good order of access is the better choice.

### Matrices without a square form, and best approximations

If there are more equations than unknowns, there is usually no exact solution. Then one looks for the `x` for which the sum of the squared errors is smallest. It satisfies the **normal equations** `A^T·A·x = A^T·b`: the error must be perpendicular to all columns of `A`.

**Example.** A line `y = m·t + k` through (0, 1), (1, 2), (2, 2), (3, 4). The sums: `n = 4`, `Σt = 6`, `Σt² = 14`, `Σy = 9`, `Σty = 18`. So `4k + 6m = 9` and `6k + 14m = 18`. The solution is `m = 0.9`, `k = 0.9`.

The matrix `A^T·A` is symmetric, and `x^T·A^T·A·x = |A·x|² ≥ 0`. If the columns are independent, it is even greater than 0 for `x ≠ 0`. Such matrices are called **positive definite**. For them elimination works without any swaps, since all pivots are positive.

### Where the picture breaks

> [!picture] Where the mixer differs
> A mixer produces no negative amounts of paint.
>
> | The picture suggests | What is true |
> |---|---|
> | every backwards recipe can be carried out | the inverse may contain negative numbers: "take away 1 part of blue" |
> | almost equal recipes are as good as different ones | with floating-point numbers, nearly dependent rows give huge entries and large errors |
> | the way back is as short as the way there | a matrix with few nonzero entries can have an inverse without any zeros |
> | one machine per task | the inverse depends on the modulus |

### Mistakes and misconceptions

> [!watch] Computing the inverse for one system
> For a single `A·x = b` you need one elimination with one extra column. The inverse needs `n` extra columns, about three times the work, and with `double` it also brings larger errors. It pays off only if many right-hand sides come one after another.

> [!watch] Clearing only downwards
> The matrix has the rows `1 1` and `0 1`. Below the diagonal there is nothing to clear, so the program stops and returns the right side: the unit matrix. But the inverse has the rows `1 −1` and `0 1`. The left side must become exactly `I`. Clear above each pivot as well.

> [!watch] Multiplying in the wrong order
> From `A·x = b` follows `x = A^(−1)·b`. From `x·A = b` (row vectors) follows `x = b·A^(−1)`. And `(A·B)^(−1) = B^(−1)·A^(−1)`: the last step is undone first.

> [!watch] Changing only the left half of the rows
> Each step that works on `A` must also be done on the right half. If the loop over `j` ends at `n`, the right side stays the unit matrix, and that is your "inverse". Let `j` run up to `2n`, and test with `A · B`.

> [!watch] Inverting each number on its own
> For (2, 1; 1, 1) this gives (1/2, 1; 1, 1). Multiplied by the matrix, the first entry is `2·1/2 + 1·1 = 2`, not 1. The inverse is (1, −1; −1, 2). Only for a diagonal matrix may you invert the entries.

> [!watch] Not testing whether a pivot was found
> In (1, 2; 2, 4) the second column has no pivot left. The search for one ends at row `n`, behind the matrix, and the program swaps with memory that does not belong to it. Test the result of the search and report "not invertible".

> [!watch] "No zeros, so it is invertible"
> (1, 2; 2, 4) has no 0, but its second row is twice the first. The determinant is `4 − 4 = 0`, and there is no inverse. On the other hand (0, 1; 1, 0) has two zeros and is invertible. Only independent rows count.

### Check yourself

**1. Compute by hand.** The inverse of the rows (3, 1), (5, 2) over the whole numbers?

<details class="answer">
<summary>Answer</summary>

(2, −1) and (−5, 3). The determinant is 1, so you swap the diagonal and change the other two signs.

</details>

**2. Predict.** For which `p` has the matrix (1, 2; 3, 1) no inverse?

<details class="answer">
<summary>Answer</summary>

Only for `p = 5`. The determinant is `1 − 6 = −5`, and that is 0 modulo 5 alone.

</details>

**3. True or false.** If `A·B = I` for square matrices, then also `B·A = I`.

<details class="answer">
<summary>Answer</summary>

True for square matrices, as shown above. For other shapes it is false.

</details>

**4. Find the bug.** A program computes `P_r·P_l^(−1)` for the product of the section `l + 1 … r`.

<details class="answer">
<summary>Answer</summary>

`P_r = P_l·X`. So `X = P_l^(−1)·P_r`, with the inverse on the left.

</details>

**5. What changes if.** the matrix is triangular?

<details class="answer">
<summary>Answer</summary>

The inverse is triangular as well, and clearing in one direction is enough.

</details>

**6. Compute by hand.** The inverse of a permutation matrix?

<details class="answer">
<summary>Answer</summary>

The matrix of the reverse permutation: the same matrix with rows and columns exchanged.

</details>

**7. Explain it back.** Why does the right half contain the inverse at the end?

<details class="answer">
<summary>Answer</summary>

It has seen the same operations as `A`. Together they are the matrix that turns `A` into `I`.

</details>

### Change one thing

You only want the **first column** of the inverse. Predict the cost.

That is the solution of `A·x = e_1`, a single system: `O(n³)` with a smaller factor, or `O(n²)` if `L` and `U` are known.

### Quick recap

- Append `I`, clear completely, cut off the left half.
- An inverse exists exactly for a full rank.
- Worth it for many right-hand sides, for going back and for small changes.
- `(A·B)^(−1) = B^(−1)·A^(−1)`.
- For a single system: solve directly.
