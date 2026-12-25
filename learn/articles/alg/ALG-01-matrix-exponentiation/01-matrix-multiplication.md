---
id: ALG-01.01
title: "Matrix multiplication"
level: L5
hard: false
prereqs: [GR-03]
cues: ["matrix multiplication", "row times column", "associative product", "identity matrix", "combine two transitions", "multiply matrices modulo"]
---

> [!story] The bakery's two price lists
> A bakery makes bread and cake. Each product needs some flour and some eggs. Two shops sell ingredients at different prices. What does each product cost at each shop?
>
> For each product and each shop you take the amounts needed, multiply by the prices, and add. Four such small sums fill a table of answers. That table is a matrix product.

A **matrix** is a rectangular table of numbers. Multiplying two matrices combines two sets of relations, "product uses ingredient" and "ingredient costs at shop", into one, "product costs at shop".

### The picture: a journey with a change in the middle

> [!picture] Every route through the middle
> To go from a start to an end through a middle layer, consider every middle stop, combine the two legs, and add up the results.
>
> | In the journey | In the product `C = A B` |
> |---|---|
> | starting place `i` | row of `A` |
> | middle stop `t` | column of `A`, row of `B` |
> | destination `j` | column of `B` |
> | combining two legs | `A[i][t] * B[t][j]` |
> | adding over all middle stops | the sum giving `C[i][j]` |

![The first row of A and the first column of B combine to give the top-left entry of the product.](img/product.svg)

### The idea in plain words

**Row meets column.** Entry `(i, j)` of the product walks along row `i` of the first matrix and down column `j` of the second, multiplying pairs and adding.

**Shapes must fit.** An `n x m` matrix times an `m x k` matrix gives `n x k`. The two inner numbers must agree.

**Order matters.** `A B` and `B A` are usually different, and one may not even exist.

### A tiny example by hand

> [!pause] Before the table: predict
> Compute the top-left entry of `[[1,2],[3,4]]` times `[[5,6],[7,8]]` before looking.

{{trace: ALG-01/product.trace.md}}

The four sums give `[[19, 22], [43, 50]]`. Notice that the middle index runs over both values each time, and that swapping the two matrices gives `[[23, 34], [31, 46]]`, a different table.

### The precise version

For `A` of size `n x m` and `B` of size `m x k`,

`C[i][j] = sum over t = 0..m-1 of A[i][t] * B[t][j]`, for `0 <= i < n`, `0 <= j < k`.

The **identity** matrix `I` has ones on the main diagonal and zeros elsewhere. `A I = I A = A` for square `A`.

{{code: ALG-01/product.teach.cpp region=solve}}

Rules to remember:

1. **Check the inner sizes,** `a` columns must equal `b` rows.
2. **Start** `c` **at zero** and add into it.
3. **Reduce modulo** `M` after each multiply-add, with 64-bit values.
4. **Loop order** `i, t, j` walks memory in sequence and is faster than `i, j, t`.

### Why it works

**In one breath.** Matrix multiplication is the rule for composing linear maps, and composing is associative.

**Proof of associativity.** `((A B) C)[i][l] = sum_j (sum_t A[i][t] B[t][j]) C[j][l]`. Reordering the finite sums gives `sum_t A[i][t] (sum_j B[t][j] C[j][l])`, which is `(A (B C))[i][l]`. Since each step is only rearranging additions and multiplications, the same holds modulo `M`.

Associativity is what makes fast powers possible: `M^8` may be computed as `((M^2)^2)^2` although it is defined as eight factors in a row.

**Check on the tiny example.** `C[0][0] = 1*5 + 2*7 = 19`. ✓

### What it costs

`n * m * k` multiplications. For square matrices of side `d` that is `d^3`.

| side `d` | operations for one product |
|:---|:---:|
| 2 | 8 |
| 10 | 1,000 |
| 100 | 1,000,000 |
| 500 | 125,000,000 |

Faster theoretical methods exist, such as Strassen's, which uses seven recursive products in place of eight. In contests they are almost never worth the code.

### Example problem E1: the bakery

> **Problem.** Given `A` of size `n x m` and `B` of size `m x k`, print `A B` modulo `10^9 + 7`.
>
> Limits: `1 ≤ n, m, k ≤ 100`, entries below `10^9 + 7`.
>
> Example: `[[1,2],[3,4]]` times `[[5,6],[7,8]]` prints `19 22` and `43 50`.

**Plan.** Three loops.

**Testing.** The program was compared with a version that accumulates each entry exactly in 128-bit integers and reduces once, with entries near the modulus.

**Contest version.**

{{code: ALG-01/product.contest.cpp region=snippet}}

### Reducing less often

Each product of two residues is below about `10^18`, and a signed 64-bit integer holds about `9.2 * 10^18`. So you may add up to eight such products before reducing. A common trick is to use unsigned 64-bit sums and reduce every few terms, or to accumulate in `unsigned __int128`. It can make the multiplication several times faster.

### Matrices as transitions

A square matrix can describe a machine: entry `T[i][j]` counts the ways to move from state `i` to state `j` in one step. Then `T T` counts two-step moves, because the middle stop `t` is summed over. The rest of this article follows from this one idea.

For example, with a row vector `v` of counts per state, `v T` gives the counts after one step, at a cost of only `d^2`. If you need one vector after a few steps, stepping the vector is cheaper than multiplying matrices.

### Worked example: chain of sizes

Multiplying `10 x 100`, `100 x 5`, `5 x 50`. In the order `(A B) C` the cost is `10*100*5 + 10*5*50 = 7,500`. In the order `A (B C)` it is `100*5*50 + 10*100*50 = 75,000`. The result is the same, the work differs tenfold. Choosing the order well is the classic interval DP, see [[DP-03]].

### A vector is a thin matrix

A list of `d` numbers can be written as a `1 x d` row or a `d x 1` column, and the same rule applies. A row times a matrix gives a row, and a matrix times a column gives a column. Which you use depends on how you defined the transition: if `T[i][j]` means "from `i` to `j`", multiply a row vector on the left; if it means "new `i` from old `j`", multiply a column vector on the right. Both appear in this article, and mixing them up is the single most common source of wrong answers that look almost right.

### Worked example: turn, then move

Matrices describe movements of the plane. A quarter turn to the left sends the point `(x, y)` to `(-y, x)`. A shift by `(3, 0)` sends it to `(x + 3, y)`. A shift is not a sum of multiples of `x` and `y`, so give every point a third coordinate that is always 1. Then both are `3 x 3` matrices:

- turn: `[[0, -1, 0], [1, 0, 0], [0, 0, 1]]`
- shift: `[[1, 0, 3], [0, 1, 0], [0, 0, 1]]`

The point stands on the right as a column, so the step done **first** stands closest to it. "Turn, then shift" is `shift · turn = [[0, -1, 3], [1, 0, 0], [0, 0, 1]]`. Apply it to `(2, 1)`: `x = -1 + 3 = 2` and `y = 2`. Check by hand: the turn gives `(-1, 2)`, the shift gives `(2, 2)`. ✓

In the other order, `turn · shift` has the first two rows `[0, -1, 0]` and `[1, 0, 3]`. It sends `(2, 1)` to `(-1, 5)`. A different place. That is what "order matters" means on a map.

**Why bother?** Suppose 1,000 movements shall be applied to 100,000 points. One by one that is `10^8` steps. Multiply the movements together first: 999 products of `3 x 3` matrices, about 27,000 multiplications. Then apply **one** matrix to each point. This is what every game and drawing program does.

### Checking a product without computing it

A friend claims that `A B = C` for matrices of side 1,000. Computing the product again costs `10^9` steps. There is a cheaper test, **Freivalds' check**. Pick a random column `r` and compare `A (B r)` with `C r`. Both need only products of a matrix with a column: about three million steps.

On the tiny example with `r = (1, 1)`: `B r = (11, 15)`, then `A (B r) = (11 + 30, 33 + 60) = (41, 93)`. And `C r = (19 + 22, 43 + 50) = (41, 93)`. ✓ If the last entry had been 51, `C r` would be `(41, 94)`, and the error is found.

Can a wrong `C` slip through? Only if the random `r` happens to hide the difference. With entries chosen at random modulo a prime `p`, that happens with probability at most `1/p`. For `p = 10^9 + 7` one test is enough. The idea is worth remembering beyond matrices: **checking can be far cheaper than computing.**

### Where the picture breaks

> [!picture] Where the journey changes
> The add-and-multiply rule is one choice among several.
>
> | The picture says | What to remember |
> |---|---|
> | multiply legs, add routes | for cheapest routes, add legs and take the minimum instead, see [[ALG-01.04]] |
> | any order of travel | the order of matrices cannot be swapped |
> | the middle layer is small | large dense matrices are too slow |
> | exact numbers | counts must be reduced modulo something, or they overflow |

### Mistakes and misconceptions

> [!watch] Multiplying entry by entry
> For `[[1,2],[3,4]]` and `[[5,6],[7,8]]` this gives `[[5,12],[21,32]]`. The real product is `[[19,22],[43,50]]`. An entry combines a complete **row** with a complete **column**, because every middle stop must be added up.

> [!watch] Swapping the two factors
> In the example `A B` begins with 19, but `B A` begins with 23. If a program computes `base * result` once and `result * base` another time, this may still work for powers of a single matrix, and it fails as soon as two different matrices are mixed. Fix one order.

> [!watch] Not setting the result to zero
> With `+=` on a matrix that still holds the previous product, all old numbers are added in. The first multiplication is right, the second wrong. Create a new matrix full of zeros inside the function.

> [!watch] Adding up in `int`
> Two residues near 10^9 have a product near 10^18. An `int` ends at about 2·10^9, so the first multiplication is already lost. Store entries as `long long`, or write `1LL * a[i][t] * b[t][j] % MOD`.

> [!watch] Writing into the matrix you are reading
> In the example the first entry becomes 19. The next one then reads this 19 as if it were the old 1, and gives `19·6 + 2·8 = 130` instead of 22. Write into a new matrix, and assign it at the end.

> [!watch] Taking all ones as the neutral matrix
> All ones times `[[1,2],[3,4]]` gives `[[4,6],[4,6]]`, not the matrix itself. The neutral one has 1 on the diagonal and 0 elsewhere: each row then picks exactly one row of the other matrix.

> [!watch] Reducing only after the inner loop
> Each term is up to 10^18, and `long long` ends at 9.2·10^18. From about ten terms on, the sum may overflow before the `%` comes. A 2 by 2 test never shows it. Reduce after each addition, or subtract `8 * MOD * MOD` when the sum exceeds it.

### Check yourself

**1. Predict.** Size of a `3 x 4` times `4 x 2` product.

<details class="answer">
<summary>Outer sizes</summary>

`3 x 2`. The inner 4s must agree and disappear; the outer numbers remain.

</details>

**2. True or false.** `(A B) C = A (B C)`.

<details class="answer">
<summary>Associative</summary>

True. Both sum over all ways to go from row to column through two middle stops. Only the order of adding differs.

</details>

**3. Find the bug.** `c[i][j] = a[i][t] * b[t][j]` inside the loop over `t`.

<details class="answer">
<summary>Sum</summary>

`=` keeps only the last term of the sum. Use `+=`, on an entry that starts at 0.

</details>

**4. What changes if...** all entries are 0 or 1 and you only care whether a route exists?

<details class="answer">
<summary>Boolean product</summary>

Use `or` in place of `+` and `and` in place of `·`. With bitsets, 64 entries are handled at once.

</details>

**5. Compute by hand.** `[[1,1],[1,0]]` squared.

<details class="answer">
<summary>Rows and columns</summary>

`[[2,1],[1,1]]`. The top-left entry, for example, is `1·1 + 1·1`.

</details>

**6. Explain it back.** Why does `T T` count two-step routes?

<details class="answer">
<summary>Middle stop</summary>

Each term chooses the middle state, and the sum covers all choices.

</details>

### Worked example: a two-step shop chain

Factories send goods to warehouses, warehouses send to shops. Let `A[f][w]` be the number of trucks from factory `f` to warehouse `w`, and `B[w][s]` the number from warehouse `w` to shop `s`. Then `(A B)[f][s]` counts the factory-to-shop truck pairs through any warehouse.

With `A = [[2, 1], [0, 3]]` and `B = [[1, 0], [4, 2]]`, the entries are `2*1 + 1*4 = 6`, `2*0 + 1*2 = 2`, `0*1 + 3*4 = 12` and `0*0 + 3*2 = 6`. So factory 1 has `6` routes to shop 1. Reading one entry back into words is the best way to check that the order of the two matrices is right.

### A test you can always run

Check `multiply(multiply(A, B), C) == multiply(A, multiply(B, C))` on random small matrices. It catches swapped indices and forgotten reductions in seconds. Also check `multiply(A, I) == A`.

### Memory layout

`vector<vector<>>` is convenient and fast enough up to side 200. For heavier work, a fixed-size `array<array<long long, D>, D>` avoids allocation on each product, which matters when the matrix is tiny and powered inside a loop many thousands of times.

### Change one thing

Matrices are sparse, with few non-zero entries. Predict a speed-up. Skip `t` when `a[i][t] == 0`, or store lists of non-zero entries.

### Variants and extensions

- **Matrix–vector products.** For a few steps, multiply a vector by the matrix each time. One step costs `n²`, not `n³`.
- **Yes/no matrices with bitsets.** If entries only say "reachable or not", a row fits in a bitset and one product costs `n³/64` ([[DS-16.03]]).
- **Other pairs of operations.** Replace (add, multiply) by (min, add) for cheapest walks ([[ALG-01.04]]) or by (max, min) for widest paths. The code keeps its shape.
- **Gaussian elimination.** It solves a system of linear equations with the same kind of table ([[ALG-06.01]]).

### What to practise next

- Multiply two `3 x 3` matrices by hand.
- Check `A I = A` in code.
- Continue with recurrences.

### Quick recap

- Row times column, summed over the middle.
- `n x m` times `m x k` is `n x k`.
- Associative but not commutative.
- Cost `d^3` for square matrices.
