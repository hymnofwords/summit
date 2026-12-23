---
id: ALG-06.04
title: "Rank"
level: L7
hard: false
prereqs: [ALG-06.03]
cues: ["rank", "linear independence", "dimension of row space", "pivot count", "rank nullity"]
---

> [!story] The witness who tells nothing new
> Three witnesses give statements. The first: "The thief is taller than the guard." The second: "The guard is taller than the cook." The third: "The thief is taller than the cook." The third one has said nothing new. It follows from the first two. You have three statements, but only two pieces of information.
>
> The rank counts the pieces of information in a table of numbers. It is the number of rows that remain if you cross out everything that follows from the others.

### The picture: who survives?

> [!picture] Statements and information
> Take the statements one after another and remove from each what is already known.
>
> | In court | In the matrix |
> |---|---|
> | a statement | a row |
> | "follows from the others" | the row is a sum of multiples of other rows |
> | what is left after removal | the row after clearing |
> | a statement with something new | a row with a pivot |
> | the number of really new statements | the **rank** |

![Order of removal does not change the count.](img/rank.svg)

### The idea in plain words

Some rows bring new information, and some only repeat what the others already say. If the third row is the sum of the first two, it tells you nothing new. The **rank** is the number of rows that really count.

Elimination finds this out by itself. A row that only repeats others turns into zeros. A row with something new keeps a pivot.

Eliminate as usual and count the pivots. Whether a row disappears depends on the order. **How many** disappear does not.

### A tiny example by hand

The rows (1, 2) and (2, 1), with two different moduli:

{{trace: ALG-06/rank.trace.md}}

Modulo 3, `2·(1, 2) = (2, 4) = (2, 1)`: the second row follows from the first. Modulo 5 it does not. So the rank depends on the numbers one calculates with.

> [!pause] Predict first
> What is the rank over the ordinary fractions?
>
> <details class="answer">
> <summary>Answer</summary>
>
> 2. The determinant is `1 − 4 = −3`, not 0. It is divisible by 3, and this explains the case modulo 3.
>
> </details>

### The precise version

A set of rows is **linearly independent** if none of them is a sum of multiples of the others. The **rank** of a matrix is the largest number of independent rows. It equals the number of pivots in the elimination.

{{code: ALG-06/rank.teach.cpp region=solve}}

Here only the rows below are cleared. For counting, that is enough and saves time.

### Why it works

**The span stays the same.** The **span** is the set of all sums of multiples of the rows. No row operation changes it, since each can be undone.

**Pivot rows are independent.** Look at the first pivot column. Only the first pivot row has a nonzero number there (below it is all zero). So its factor in a sum that gives 0 must be 0. Then the second one, and so on.

**So the count is fixed.** With `r` independent rows modulo `p`, the span has exactly `p^r` elements: each choice of factors gives a different one. The span does not depend on the order, so neither does `r`.

**Rows and columns give the same number.** In the staircase form, there are `r` pivot rows and `r` pivot columns. Column operations clear the rest until only `r` ones remain. Neither kind of operation changes the row rank or the column rank.

**In one breath.** The span has `p^r` elements however you calculate, and so `r` is the same each time.

**Check on the tiny example.** Modulo 3, the span of the two rows is {(0, 0), (1, 2), (2, 1)}: `3^1` elements ✓.

### What it costs

`O(rows · cols · rank)`. If the rank is small, elimination is quickly finished.

### Example problem E1: the rank

> **Problem.** The rank of a matrix modulo a prime.
>
> Limits in the local tests: `n, m ≤ 4`.
>
> Example: a matrix of zeros.

**From first reading to a plan.** Words such as "how many are really needed", "follows from", "can be generated" point to it.

**Testing.** Generate the whole span by brute force. Its size is `p^r`.

{{code: ALG-06/rank.contest.cpp region=snippet}}

### Rows that arrive one by one

Over the fractions, the rows (1, 2, 1, 0), (2, 4, 3, 1), (0, 0, 1, 1), (1, 2, 0, 2) arrive one after another. Keep a pivot row for each leading column.

| New row | Reduced with | What is left | Rank |
|---|---|---|:---:|
| (1, 2, 1, 0) | nothing | (1, 2, 1, 0), pivot in column 1 | 1 |
| (2, 4, 3, 1) | 2 times the first | (0, 0, 1, 1), pivot in column 3 | 2 |
| (0, 0, 1, 1) | the second pivot row | (0, 0, 0, 0): nothing new | 2 |
| (1, 2, 0, 2) | first the first, then the second | (0, 0, −1, 2), then (0, 0, 0, 3): pivot in column 4 | 3 |

Three things can be seen here. The second column never gets a pivot: it is twice the first one. The third row is not zero itself, but it follows from the first two: `(2, 4, 3, 1) − 2·(1, 2, 1, 0)`. And the pivots stand in the columns 1, 3, 4, so exactly these three **columns** of the original matrix are independent.

A fifth row could raise the rank to at most 4. As column 2 depends on column 1 in all rows so far, only a row that breaks this relation can do it, for example (1, 0, 0, 0).

**Used the other way round:** if you must choose 3 rows that carry all the information, take the first, second and fourth one. This choice is not the only one: the third one could stand in place of the second.

### What the rank says about equations

Let `A` be the matrix, `b` the right-hand side and `[A | b]` the matrix with this extra column.

| Condition | Solutions of `A·x = b` |
|---|---|
| rank of `[A | b]` is larger than that of `A` | none |
| equal, and equal to the number of unknowns | exactly one |
| equal, but smaller | `p^(unknowns − rank)` |

**Rank and kernel.** The solutions of `A·x = 0` are called the kernel. Its dimension is `unknowns − rank`. Together: rank + dimension of the kernel = number of columns. It is the bookkeeping of information: each unknown is either determined or free.

### Rules for estimates

- The rank is at most the smaller side of the matrix.
- `rank(A·B) ≤ min(rank A, rank B)`: what is lost in one step does not come back.
- `rank(A + B) ≤ rank A + rank B`.
- A matrix of the form `a[i][j] = u_i·v_j` has the rank 1 (or 0). A form such as `a[i][j] = x_i + y_j` has a rank of at most 2.
- If one entry, one row or one column is changed, the rank changes by at most 1.

**An example of the use.** `a[i][j] = i + j` for `n = 1000`. Without calculation: `x_i = i`, `y_j = j`, so the rank is at most 2. The first two rows (2, 3, 4, …) and (3, 4, 5, …) are not multiples of each other, so it is exactly 2.

> [!pause] Quick check
> What is the rank of the multiplication table `a[i][j] = i·j`?
>
> <details class="answer">
> <summary>Answer</summary>
>
> 1. Each row is a multiple of the first.
>
> </details>

### Low rank saves time

If a matrix with `n` rows and columns has the rank `r`, it can be written as `U·V` with `U` of the form `n × r` and `V` of the form `r × n`. Then:

- A product with a vector costs `O(n·r)` in place of `O(n²)`.
- Powers: `(U·V)^k = U·(V·U)^(k−1)·V`, and `V·U` is only `r × r`. So for `a[i][j] = u_i·v_j`, the power is a single number: `(v·u)^(k−1)·a[i][j]`.

**Example.** `u = (1, 2)`, `v = (3, 1)`: the matrix has the rows (3, 1), (6, 2). `v·u = 5`. So the cube is 25 times the matrix: (75, 25), (150, 50). Check the square: (3·3 + 1·6, 3·1 + 1·2) = (15, 5), five times the first row ✓.

**Spotting low rank in a statement.** Look for entries that are built from "something about the row" times "something about the column". `(x_i + y_j)²` is `x_i² + 2·x_i·y_j + y_j²`: three such products, so the rank is at most 3. `(x_i + y_j)^k` has at most the rank `k + 1`. But `max(i, j)` or `gcd(i, j)` have the full rank `n`: there the shortcut does not exist, and you need another idea.

### Random checks

"Is `A·B = C`?" can be tested in `O(n²)`: choose a random vector `x` and compare `A·(B·x)` with `C·x`. If the matrices differ, then `D = A·B − C` has a rank of at least 1, and so at most a share of `1/p` of all `x` satisfy `D·x = 0`. This is Freivalds' test. It is also useful as a self-test in your program.

**The rank of a matrix with unknowns.** Replace the unknowns by random numbers modulo a large prime. With a high probability, one gets the largest possible rank. For example, the largest matching in a general graph: put a random `x_e` at `(u, v)` and `−x_e` at `(v, u)` for each edge. The rank is twice the size of the largest matching.

### Where the picture breaks

> [!picture] Where the courtroom differs
> A witness statement is true or false. A row has no truth, only a relation to the others.
>
> | The picture suggests | What is true |
> |---|---|
> | the third witness is the superfluous one | any one of the three can be left out in many cases; it depends on the order |
> | the rank belongs to the numbers | it belongs to numbers **and** modulus |
> | almost the same statement brings almost nothing | either a row depends on the others or it does not |
> | information can be added up | the rank of two tables together is at most the sum |

### Mistakes and misconceptions

> [!watch] Counting the nonzero rows before eliminating
> (1, 1), (2, 2), (3, 3) are three nonzero rows with the rank 1.

> [!watch] The rank with `double`
> The rows (0.1, 0.3) and (0.3, 0.9) should have the rank 1. After rounding, about 10^(−17) may remain in place of 0, and the program says 2.

> [!watch] Moving on to the next row without a pivot
> The rows are `0 1` and `0 2`, so the rank is 1. Column one has no pivot. If `r` moves on all the same, the search in column two begins at the second row, finds the 2 and reports rank 2. Row one was never used. Raise `r` only when a pivot was found.

> [!watch] Assuming that the rank modulo `p` is the rank over the fractions
> It can be smaller. With a random large prime, it is nearly always the same. It is never larger.

> [!watch] "The rank is n, so any n rows are independent"
> Only some `n` rows are. In (1, 0), (2, 0), (0, 1) the first two are not.

> [!watch] Forgetting the matrix without rows
> If the input has 0 equations, `a[0].size()` reads a row that does not exist, and the program crashes. The rank is 0, and all variables are free. Pass the number of columns separately, or test `a.empty()` first.

> [!watch] Changing the matrix in place and using it later
> You compute the rank, and afterwards you want to test a solution with the same matrix. With a reference parameter `&`, it now contains the staircase and not your input. The test fails although the solution is right. Pass a copy, as the function here does, or keep the original under another name.

### Check yourself

**1. Compute by hand.** The rank of the rows (1, 1, 0), (0, 1, 1), (1, 0, 1) modulo 2 and over the fractions?

<details class="answer">
<summary>Answer</summary>

Modulo 2: the third is the sum of the first two, so 2. Over the fractions the determinant is 2, so 3.

</details>

**2. Predict.** A 5 by 8 matrix has the rank 3. How many free variables does `A·x = 0` have?

<details class="answer">
<summary>Answer</summary>

5: every column without a pivot is a free variable, `8 − 3`.

</details>

**3. True or false.** Swapping columns changes the rank.

<details class="answer">
<summary>Answer</summary>

False. It only renames the variables, and the dependencies stay the same.

</details>

**4. Compute by hand.** The rank of `a[i][j] = (i + j) mod 2`?

<details class="answer">
<summary>Answer</summary>

Two different kinds of rows, (0, 1, 0, …) and (1, 0, 1, …): 2.

</details>

**5. Find the bug.** A program tests "are the vectors independent?" by checking whether two of them are multiples of each other.

<details class="answer">
<summary>Answer</summary>

Three vectors can depend on each other without any two doing so: (1, 0), (0, 1), (1, 1).

</details>

**6. What changes if.** rows are added one by one and the rank is asked after each?

<details class="answer">
<summary>Answer</summary>

Keep a basis with one pivot row per column. Reduce the new row with it. If something is left, it is a new pivot row: `O(cols · rank)` per row.

</details>

**7. Explain it back.** Why does the order of the elimination not matter for the count?

<details class="answer">
<summary>Answer</summary>

Each step keeps the span the same, and its size is `p^rank`. So every order must end with the same rank.

</details>

### Change one thing

Each row has a weight, and you want independent rows with the largest total weight. Predict the algorithm.

Greedy: take the rows in falling order of their weights and keep each one that is independent of those kept. It works because the independent sets form a matroid ([[GRD-03.04]]), as in Kruskal's algorithm.

### Quick recap

- Rank = number of pivots = number of independent rows = number of independent columns.
- The span modulo `p` has `p^rank` elements.
- Rank + number of free variables = number of columns.
- Forms such as `u_i·v_j` and `x_i + y_j` have rank 1 and at most 2.
- Rank arguments often replace a calculation.
