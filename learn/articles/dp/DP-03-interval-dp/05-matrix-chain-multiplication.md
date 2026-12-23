---
id: DP-03.05
title: "Matrix-chain multiplication"
level: L4
hard: false
prereqs: [DP-03.04]
cues: ["matrix chain multiplication", "order of multiplication", "parenthesization", "minimise scalar multiplications", "p[l-1] * p[k] * p[r]", "split point cost depends on the three boundaries", "catalan number of bracketings", "associative operation with costly order", "reconstruct the bracketing", "n cubed interval dp"]
---

> [!story] The delivery route of rectangles
> A lab has four rectangular tables of numbers, called matrices, that must be multiplied in a fixed order. They have shapes 10 × 30, 30 × 5, 5 × 60 and 60 × 8, so each neighbouring pair fits together. Multiplying a table of shape `a × b` by one of shape `b × c` takes `a · b · c` scalar multiplications and gives a table of shape `a × c`. The result is the same however the products are grouped, but the work is not. Which grouping is cheapest?
>
> Grouping from the left costs 9,300 scalar multiplications. The best grouping costs 4,300. The worst of the five possible groupings costs 31,800.

Nothing is multiplied in this problem. It asks only for the **best order** in which to apply an operation that can be grouped in any way. The table is the one of section 04, with one change: the cost of the last step depends on the *three* boundaries of the two blocks being joined, not on a sum.

### The picture: a train of couplings

> [!picture] A train of cars joined by couplings
> A train is built from cars in a fixed order. Each joint between two neighbouring cars has a shape: the size of the plug on the left car's right end equals the size of the socket on the next car's left end. Joining two *blocks* of cars costs the product of three numbers: the free socket on the far left, the plug-and-socket in the middle (which disappears) and the free plug on the far right.
>
> | On the train | In the program |
> |---|---|
> | car `i` | matrix `i`, of shape `p[i - 1] × p[i]` |
> | a block of cars `l..r` | the product `A_l ⋯ A_r`, of shape `p[l - 1] × p[r]` |
> | the last coupling inside the block | the split after `k` |
> | the cost of that coupling | `p[l - 1] · p[k] · p[r]` |
> | the best cost for a block | `cost[l][r]` |

![A tree of products for four matrices of shapes 10 by 30, 30 by 5, 5 by 60 and 60 by 8. The first two multiply to shape 10 by 5 at cost 1500, the last two to shape 5 by 8 at cost 2400, and the final product costs 10 times 5 times 8 which is 400. The total is 4300.](img/chain.svg)

### The idea in plain words

**Shapes are in a list.** Matrix `i` has shape `p[i - 1] × p[i]`, so `n` matrices need `n + 1` numbers `p[0], ..., p[n]`. A block `l..r` multiplies out to shape `p[l - 1] × p[r]`: the inner sizes cancel.

**Choose the last product.** Any grouping ends with one product of a left block `l..k` and a right block `k + 1..r`. The left block has shape `p[l - 1] × p[k]` and the right `p[k] × p[r]`, so the last product costs `p[l - 1] · p[k] · p[r]`, which depends only on `l`, `k` and `r`, not on how the blocks were grouped inside.

**Same table as before.** `cost[l][r]` is the minimum over `k` of `cost[l][k] + cost[k + 1][r] +` the cost of the last product.

**Count of groupings.** For `n` matrices the number of groupings is the Catalan number `C(n - 1)`: 5 for four matrices, 4,862 for ten, and 1,767,263,190 for twenty. Trying them all is hopeless; the table has about `n²/2` cells.

### A tiny example by hand

Shapes 10 × 30, 30 × 5, 5 × 60, 60 × 8, so `p = 10 30 5 60 8`. The program calls the matrices boxes: box 1 is the first matrix.

> [!pause] Before the table: predict
> The pair of boxes 1 and 2 multiplies to a 10 × 5 table. What does that product cost? And what would boxes 2 and 3 cost, a product of 30 × 5 and 5 × 60?

{{trace: DP-03/chain.trace.md}}

Boxes 1 and 2 cost `10 · 30 · 5 = 1,500`; boxes 2 and 3 cost `30 · 5 · 60 = 9,000`. Joining them in the wrong place can be expensive: for the three boxes 1..3, splitting after box 1 costs `0 + 9,000 + 18,000 = 27,000`, but splitting after box 2 costs `1,500 + 0 + 3,000 = 4,500`. For all four boxes the best split is after box 2, giving `1,500 + 2,400 + 400 = 4,300`.

The five groupings cost 4,300 for `((1 2) (3 4))`, 6,000 for `(1 (2 (3 4)))`, 9,300 for `(((1 2) 3) 4)`, 25,800 for `(1 ((2 3) 4))` and 31,800 for `((1 (2 3)) 4)`.

### The precise version

**Matrix-chain order.**
1. Read `p[0..n]`.
2. For every `l`, `cost[l][l] = 0`.
3. For `len = 2, ..., n`, for every `l` with `r = l + len - 1 ≤ n`:
   `cost[l][r] = min over k in [l, r) of (cost[l][k] + cost[k + 1][r] + p[l - 1] · p[k] · p[r])`.
4. The answer is `cost[1][n]`. To print the grouping, store the best `k` and read it back recursively, as in the trace.

{{code: DP-03/chain.teach.cpp region=solve}}

Rules to remember:

1. `n` **matrices,** `n + 1` **dimensions.** The indices `l - 1`, `k`, `r` in `p` are the three boundaries.
2. **Use the shape, not the position.** The joined cost is a product of three dimensions, not of positions.
3. **Costs can be big.** One product of shapes 2000 × 2000 × 2000 is `8 · 10^9`, which does not fit in 32 bits.
4. **Matrices with equal neighbours are the same problem.** All that matters is the list of boundaries.

### Why it works

**In one breath.** The last product splits the chain into two blocks whose inner groupings are free, and the last product's cost depends on the three boundaries only.

**Proof.** We show `cost[l][r]` is the least number of scalar multiplications to compute the product of matrices `l..r`, by induction on `r - l`.

- *Base case.* One matrix needs no multiplication: cost 0.
- *Step.* Any grouping of `l..r` ends with a product of a block `l..k` and a block `k + 1..r`, for some `k`. The groupings inside the two blocks are independent of each other and of the last product, because the shapes of the two blocks are fixed by `l`, `k`, `r` whatever the groupings. So the cost is a grouping of the left block plus a grouping of the right block plus `p[l - 1] · p[k] · p[r]`. The best over groupings and over `k` is the cell. ∎

**Why the shapes are fixed.** The inner dimensions of a product cancel: the product of `l..k` always has shape `p[l - 1] × p[k]`, however it is grouped.

**Check on the tiny example.** The book's own small case, shapes 10 × 100, 100 × 5 and 5 × 50, costs 7,500 grouped as `((1 2) 3)` and 75,000 as `(1 (2 3))`. The table prints 7,500. ✓

### What it costs

`O(n²)` cells, `O(n)` splits each: `O(n³)` time and `O(n²)` memory. For `n = 400` that is about `10^7` steps. There is an `O(n log n)` algorithm for this problem, but it is much more complex and is not needed in contests; the cubic table is the standard solution. Values: the answer for dimensions up to `10^3` and a few hundred matrices needs `long long`.

### Example problem E1: the chain of tables

> **Problem.** `n` matrices are to be multiplied in the given order; matrix `i` has `p[i - 1]` rows and `p[i]` columns. Multiplying a table with `a` rows and `b` columns by one with `b` rows and `c` columns costs `a · b · c`. Print the least total cost of multiplying all `n`.
>
> Limits: `1 ≤ n ≤ 400`, `1 ≤ p[i] ≤ 1000`.
>
> Example: `p = 3 4 5` gives 60. `p = 10 100 5 50` gives 7,500. `p = 5 10 3 12 5` gives 405.

**Plan.** The table above.

The program was compared with a brute force that tries every grouping by plain recursion without a table. The random inputs have 1 to 8 matrices with dimensions from 1 to 60. The hand-made inputs include a single matrix (0), two matrices `3 4 5` (60), `10 100 5 50` and its mirror `50 5 100 10` (7,500 each), four unit matrices (3), `5 10 3 12 5` (405) and the classic six-matrix chain `30 35 15 5 10 20 25` (15,125).

**Cost.** `O(n³)` time, `O(n²)` memory.

**Contest version.**

{{code: DP-03/chain.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the train stops helping
> A train has a fixed order of cars and a cost that is a product of three boundary numbers.
>
> | The picture says | What to remember |
> |---|---|
> | the cost of a join depends on three boundaries | only for this problem; in section 04 it was a sum of coins, in section 03 a length |
> | only the order of grouping matters | the *order of the matrices* is fixed; swapping them changes the product, since matrix multiplication does not commute |
> | the cost model is exact | the number of scalar multiplications is a model; real speed also depends on memory and fast algorithms |
> | the table gives the best grouping | there may be several groupings with the same cost; the stored `k` gives one of them |
> | this is special to matrices | any associative operation with a cost that depends on the shapes of the two blocks has the same table |

### Mistakes and misconceptions

> [!watch] Multiplying the cheapest pair first
> "Always multiply the pair with the smallest cost" is a natural rule. For the shapes `3 2 15 21` (three matrices) it costs 1,035, while the best grouping costs 756. On 3000 random chains of 3 to 6 matrices it differs from the table on 1,628.

> [!watch] Indexing the dimensions wrongly
> Using `p[l] · p[k] · p[r]` instead of `p[l - 1] · p[k] · p[r]` shifts every shape by one. On `p = 10 30 5 60 8` it prints 11,100 instead of 4,300.

> [!watch] Counting matrices instead of dimensions
> A chain of `n` matrices has `n + 1` dimensions. Reading `n` numbers leaves the last matrix without a column count.

> [!watch] Overflow in one product
> A single product of dimensions 2000, 2000 and 2000 is `8 · 10^9`, beyond the range of a 32-bit integer. Use `long long` for `p` and for the table.

> [!watch] Believing the order of the matrices can change
> Matrix multiplication is associative, so the grouping may change. It is not commutative, so the order of the matrices may not. The table only chooses brackets.

> [!watch] Brute force on a long chain
> The number of groupings for 20 matrices is 1,767,263,190. Recursion without a table repeats the same sub-chains over and over.

> [!watch] Starting the minimum at 0
> A new cell looks for the smallest price. If it starts at 0, no price is smaller, and every answer is 0. Start with a very large number. Only the cells for a single matrix are 0, since there is nothing to multiply.

### Check yourself

**1. Predict.** Two matrices of shapes 3 × 4 and 4 × 5. What is the cost?

<details class="answer">
<summary>How many products are there?</summary>

60. There is only one product, `3 · 4 · 5`, so nothing has to be chosen.

</details>

**2. True or false.** The cheapest grouping always starts by multiplying the neighbouring pair whose product is the cheapest.

<details class="answer">
<summary>What is the counterexample?</summary>

False. The "cheapest pair first" rule disagrees with the table on 1,628 of 3,000 random chains. On `3 2 15 21` it costs 1,035 against 756.

</details>

**3. Find the bug.** A program prints 11,100 for `p = 10 30 5 60 8`. What is wrong?

<details class="answer">
<summary>Which dimension is used on the left?</summary>

It uses `p[l]` where `p[l - 1]` is needed. The left block `l..k` has `p[l - 1]` rows, so the three numbers of the last product are `p[l - 1]`, `p[k]` and `p[r]`.

</details>

**4. What changes if...** you also have to print the grouping?

<details class="answer">
<summary>What does the table forget?</summary>

The table keeps only costs. Store the best `k` for each `(l, r)` and read it back: for `(1, n)` print the bracket around the left block `1..k` and the right block `k + 1..n`, each printed the same way.

</details>

**5. Compute by hand.** Shapes 10 × 100, 100 × 5, 5 × 50. Which grouping is cheaper and by how much?

<details class="answer">
<summary>Try both</summary>

`((1 2) 3)` costs `5,000 + 2,500 = 7,500`. `(1 (2 3))` costs `25,000 + 50,000 = 75,000`. The first is ten times cheaper.

</details>

**6. Explain it back.** In three sentences, say why the cost of the last product depends only on `l`, `k` and `r`.

<details class="answer">
<summary>What shape does a block have?</summary>

A block `l..k` always has shape `p[l - 1] × p[k]`, because the inner dimensions cancel in any grouping. So the last product always multiplies shapes `p[l - 1] × p[k]` and `p[k] × p[r]`, and costs `p[l - 1] · p[k] · p[r]`.

</details>

### Change one thing

Replace the shapes by `p = 10 30 5 60 8` and list all groupings. Predict first: how much worse is the worst grouping than the best?

The five groupings cost 4,300, 6,000, 9,300, 25,800 and 31,800, so the worst costs about 7.4 times the best. Output of `learn/work/DP-03/demos/v05.py`:

```text
  ((1 2) (3 4)) 4300
  (1 (2 (3 4))) 6000
  (((1 2) 3) 4) 9300
  (1 ((2 3) 4)) 25800
  ((1 (2 3)) 4) 31800
```

### Variants and extensions

- **Counting groupings.** Replace the minimum by a sum of products: `ways[l][r] = Σ ways[l][k] · ways[k + 1][r]` gives the Catalan numbers.
- **Evaluating an expression.** Put an operator between numbers, and ask for the largest or smallest value over all bracketings; keep both a smallest and a largest value per cell.
- **Triangulating a polygon.** A convex polygon cut into triangles has the same table: the split is the apex of the triangle on the side `l..r`.
- **Printing the plan.** Store the best split for each cell.

### What to practise next

- Build the table by hand for `p = 10 100 5 50` and check 7,500.
- Count the groupings of 5 matrices by the recurrence for the number of ways, and check 14.
- Continue with the next section: optimal binary search trees.

### Quick recap

- A chain of `n` matrices has `n + 1` dimensions; block `l..r` has shape `p[l - 1] × p[r]`.
- The last product costs `p[l - 1] · p[k] · p[r]`.
- `cost[l][r] = min over k (cost[l][k] + cost[k + 1][r] + p[l - 1] · p[k] · p[r])`.
- `O(n³)` time and `O(n²)` memory; use `long long`.
- The grouping can be printed from the stored splits.
