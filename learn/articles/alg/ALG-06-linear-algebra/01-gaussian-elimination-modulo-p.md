---
id: ALG-06.01
title: "Gaussian elimination modulo p"
level: L7
hard: false
prereqs: [DP-08]
cues: ["Gaussian elimination", "system of linear equations", "modulo a prime", "pivot", "free variables"]
---

> [!story] The market without price tags
> A stall sells bags of fruit without price tags for single pieces. One apple and one pear cost 3 coins. One apple and two pears cost 5 coins. What does a pear cost? You compare the two bags: the second one has one pear more and costs 2 coins more. So a pear costs 2, and an apple 1.
>
> You have just subtracted one equation from another. If you do this in a fixed order, with 500 bags and 500 kinds of fruit, it is called Gaussian elimination. The method never needs a clever idea. That is its strength.

### The picture: a staircase of equations

> [!picture] From bags to a staircase
> Each round makes one kind of fruit disappear from all bags but one.
>
> | At the market | In the program |
> |---|---|
> | a bag with its price | a row of the table, the price at the end |
> | a kind of fruit | a column, a variable |
> | taking bags off each other | subtracting a multiple of one row from another |
> | the one bag that keeps the fruit | the **pivot row** |
> | two equal bags with different prices | a row `0 = 2`: no solution |
> | a fruit that is never pinned down | a **free variable** |

![Row operations never change the set of solutions.](img/gauss.svg)

### The idea in plain words

Choose a row in which the first variable occurs. Divide it so that the variable has the factor 1. Subtract suitable multiples of it from all other rows until the variable occurs nowhere else. Go on with the next variable and the next row. At the end the solution can be read off.

We calculate **modulo a prime** `p`. Then all numbers stay small and exact, and every number except 0 can be divided by.

### A tiny example by hand

`x + y = 3` and `x + 2y = 5` modulo 7. A row is written as its two factors and the right-hand side.

{{trace: ALG-06/gauss.trace.md}}

The last table says `x = 1`, `y = 2`.

> [!pause] Predict first
> What happens if the second equation is `2x + 2y = 5`?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Twice the first row is `2 2 6`. The difference is `0 0 6` (since 5 − 6 = −1 = 6). That says `0 = 6`: no solution.
>
> </details>

### The precise version

Given are `rows` equations with `vars` unknowns modulo a prime `p`. `r` is the number of finished pivot rows. For each column `c`:

1. Search from row `r` downwards for a row with a nonzero number in the column `c`. If there is none, the variable `c` is free: next column.
2. Swap this row to the place `r`, and multiply it by the inverse of the pivot.
3. Subtract a multiple of it from every other row so that the column becomes 0 there.
4. Increase `r`.

Afterwards the rows from `r` on have only zeros on the left. If one of them has a nonzero right-hand side, there is no solution. Otherwise there are `vars − r` free variables, and `p^(vars − r)` solutions.

{{code: ALG-06/gauss.teach.cpp region=solve}}

### Why it works

**No solution is lost or added.** Three operations are used: swap two rows, multiply a row by a nonzero number, add a multiple of one row to another. Each of them can be undone by an operation of the same kind. So the new system has exactly the same solutions as the old one.

**The end can be read off.** Each pivot column contains a single 1. So each pivot variable stands in exactly one equation, together with free variables only. Choose the free ones in any way; then the others are determined.

**Why a prime?** Step 2 divides. Modulo 6, for example, 2 has no inverse. For composite moduli see below.

**In one breath.** Every step can be undone, and after the last one each equation names one variable.

**Check on the tiny example.** `1 + 2 = 3` and `1 + 4 = 5` ✓.

### What it costs

For each pivot, all rows are changed over their whole length: `O(rows · vars · min(rows, vars))`, so `O(n³)` for `n` equations with `n` unknowns. The determinant program of [[ALG-06.03]], which only clears downwards, took 0.026 seconds for `n = 400` in a local run. For `n = 500` you are well within a second, for `n = 2000` you are not.

### Example problem E1: count the solutions

> **Problem.** Count the solutions of a system modulo a small prime, and print the solution if there is only one.
>
> Limits in the local tests: `n ≤ 5`, `m ≤ 4`.
>
> Example: no solution; many solutions.

**From first reading to a plan.** The unknowns appear only with constant factors, and never multiplied by each other. So it is linear. The number of solutions is 0 or a power of `p`.

**Testing.** All `p^m` vectors are tried out.

{{code: ALG-06/gauss.contest.cpp region=snippet}}

### A larger example with a swap

Modulo 7: `2x + y + 3z = 1`, `4x + 2y + z = 2`, `x + 5y + 5z = 4`.

1. The pivot in the first row is 2, its inverse is 4. The row becomes `1 4 5 | 4`.
2. Row 2 minus 4 times row 1: `0 0 2 | 0`. Row 3 minus row 1: `0 1 0 | 0`.
3. In the second column, row 2 has a 0, but row 3 has a 1. **Swap** them.
4. Clear the column: row 1 becomes `1 0 5 | 4`.
5. The pivot in the third column is 2. After dividing and clearing: `1 0 0 | 4`, `0 1 0 | 0`, `0 0 1 | 0`.

So `x = 4`, `y = z = 0`. Check: `8 = 1`, `16 = 2`, `4 = 4` modulo 7 ✓.

### All solutions, not only one

If variables are free, the set of solutions is "one particular solution plus every solution of the system with zeros on the right". For each free variable `f`, a basic solution is built like this: `x_f = 1`, the other free ones 0, and each pivot variable gets **minus** the number in its row at the column `f`.

**Example.** `x + 2y + z = 4` modulo 5 alone. The pivot is `x`; `y` and `z` are free. Particular solution: (4, 0, 0). Basic solutions: (−2, 1, 0) = (3, 1, 0) and (−1, 0, 1) = (4, 0, 1). In total 25 solutions.

> [!pause] Quick check
> How many solutions has a system with 5 unknowns, 3 pivots and no contradiction modulo 2?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `2^2 = 4`.
>
> </details>

### Three kinds of numbers

**Modulo a prime:** exact. Choose any nonzero pivot.

**Fractions of whole numbers:** exact but the numbers grow. Often it is enough to calculate modulo one or two large primes. If the true answer is a fraction `u/v`, one gets `u·v^(−1)`. If the statement asks for exactly that, you are done.

**Floating-point numbers:** choose the row with the **largest** absolute value in the column as the pivot. Otherwise small pivots multiply the rounding errors. Whether a number "is zero" has to be decided with a tolerance, and that decision can be wrong. See [[ALG-06.07]].

### Composite moduli and many right-hand sides

**Modulo a product of different primes:** solve for each prime and combine with the Chinese remainder theorem ([[NT-05.01]]).

**Modulo any `m`:** eliminate with Euclid's algorithm in place of a division. Take two rows, and subtract the smaller leading number from the larger one as often as it fits, then swap, until one of them is 0. That costs one more factor `log m` in the worst case.

**The same left side, many right sides:** append all right sides as additional columns. Or store the elimination as a **decomposition**: `P·A = L·U` with a permutation `P`, a lower triangular matrix `L` (the multipliers) and an upper triangular matrix `U` (the staircase). Then each new right side costs only `O(n²)`: first solve `L·y = P·b` from top to bottom, then `U·x = y` from bottom to top.

Example: the rows (2, 3, 1), (4, 7, 5), (6, 18, 22) give the multipliers 2, 3, 9, so `L` has the rows (1, 0, 0), (2, 1, 0), (3, 9, 1), and `U` has the rows (2, 3, 1), (0, 1, 3), (0, 0, −8).

### Where the picture breaks

> [!picture] Where the market differs
> Prices are positive, and nobody sells 3/7 of a bag.
>
> | The picture suggests | What is true |
> |---|---|
> | prices are positive | modulo `p` there is no "positive"; 6 and −1 are the same modulo 7 |
> | a system for whole numbers is solved like this | for whole-number solutions one needs a different method |
> | too few bags mean: unsolvable | they mean many solutions; contradictions can arise even with few equations |
> | more bags help | equations that follow from others bring nothing |

### Mistakes and misconceptions

> [!watch] Using the number of rows in place of the number of pivots
> "3 equations, 3 unknowns, so one solution" is false for `x + y = 1`, `2x + 2y = 2`, `z = 0`. Count pivots.

> [!watch] `r` and `c` always increased together
> If a column has no pivot, only `c` moves on. For `0·x + y = 1` a program with one common index would find no pivot at all.

> [!watch] Checking for a contradiction too early
> The rows are `x + y = 1` and `x + 2y = 2`. After the column of `x`, the second row has a 0 in front and 1 on the right. "0 = 1, no solution", says a hasty test. But the row still contains `y`, and `x = 0, y = 1` works. A row is empty only when **all** columns are done.

> [!watch] Negative remainders
> In C++, `(a − b) % p` may be negative. Then `a == 0` fails for −7 mod 7 = 0, but other tests such as output are wrong. Add `p`.

> [!watch] Decimals for a yes-or-no question
> "Is there a solution?" depends on whether a number is exactly 0. With `double`, `0.1 + 0.2 - 0.3` is about 5·10^-17, not 0, and a system with a solution seems to have none. Calculate modulo a prime or with fractions.

> [!watch] Forgetting to copy the factor
> In `a[i][j] -= a[i][c] * a[r][j]`, the number `a[i][c]` is overwritten in the first step. Store it in `f` before.

> [!watch] The power formula for a modulus that is no prime
> Modulo 6, the number 5 is its own inverse, because `25 = 1`. The formula gives `5^4 = 625 = 1`, which is wrong. And 2 has no inverse at all. Split the modulus into primes, or use the extended Euclidean algorithm.

### Check yourself

**1. Compute by hand.** `x + y = 1`, `x − y = 0` modulo 5.

<details class="answer">
<summary>Answer</summary>

`2x = 1`, so `x = 3` and `y = 3`. Check: `6 = 1` ✓.

</details>

**2. Predict.** How many solutions has the same system modulo 2?

<details class="answer">
<summary>Answer</summary>

None. Modulo 2, `x − y = x + y`: it is 1 and 0 at the same time.

</details>

**3. True or false.** A system with more unknowns than equations always has several solutions.

<details class="answer">
<summary>Answer</summary>

False. It may have none: `x + y = 0`, `x + y = 1` with a third unknown `z`.

</details>

**4. Find the bug.** The loop in step 3 starts at `j = 0` and uses `a[i][c]` directly.

<details class="answer">
<summary>Answer</summary>

Up to column `c` this is harmless, since there are zeros on the left. At `j = c`, `a[i][c]` becomes 0, and all later columns are left unchanged.

</details>

**5. What changes if.** only the question "is there exactly one solution?" is asked?

<details class="answer">
<summary>Answer</summary>

Count pivots. It is so exactly when `r = vars` and there is no contradiction. Clearing upwards is then unnecessary.

</details>

**6. Compute by hand.** The basic solution of `x + 3y = 0` modulo 7?

<details class="answer">
<summary>Answer</summary>

(4, 1). Set the free variable `y = 1`; then `x = −3 = 4` modulo 7.

</details>

**7. Explain it back.** Why may you subtract a multiple of one row from another without changing the solutions?

<details class="answer">
<summary>Answer</summary>

Whoever satisfies both old equations satisfies the new one. And by adding the multiple back, the old one follows from the new ones.

</details>

### Change one thing

The table is a **band**: each equation contains only variables whose numbers differ by at most `w`. Predict the cost.

Each pivot row has at most about `2w` nonzero entries, and only `w` rows below contain the variable. So `O(n·w²)`. For chains (`w = 1`), it is linear. For this, the variables may have to be renumbered so that neighbours are close together: that is the problem of **bandwidth reduction**. It is hard in general, but numbering by a breadth-first search from an outer vertex works well in practice.

### Quick recap

- One pivot per column, clear the column everywhere else.
- All steps can be undone, so the solutions stay the same.
- `0 = nonzero`: none. Otherwise `p^(free variables)` solutions.
- `O(n³)`; with bands much less.
- For many right-hand sides, keep `L` and `U`.
