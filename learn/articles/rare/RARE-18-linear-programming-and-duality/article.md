## The 60-second version

**A linear objective over linear limits is maximised at a corner, and a price list proves it.**

A linear program asks for the best value of `c · x` subject to `A x ≤ b` and `x ≥ 0`. The simplex method walks from corner to corner of the allowed region, one Gaussian-style pivot at a time, until no neighbouring corner is better. Every program has a dual built from the same numbers: one price per row. Any legal price list is a ceiling on every plan, and at the optimum the two values are equal. Full lesson: [[RARE-18.01]].

## Use this when

**Amounts may be fractional** and every rule is a weighted sum compared with a number.

**The limits are small,** at most a few hundred variables and rows.

**A guaranteed value or a mixed strategy** is asked for.

**A problem looks hard from one side,** and its dual is a flow, a cut or a shortest path.

**Not this article:**
- Whole-number choices with small limits: [[DP-01]].
- Pure difference constraints: [[GR-04]].
- Capacities on a network: use a flow algorithm.

## When you're stuck on a problem like this

Work through these in order and stop at the first that gives a next step.

1. **Name one variable per independent choice.**
2. **Write each rule as an at-most row.** A rule you cannot write this way means the model is not linear.
3. **Count variables.** With two, intersect half-planes or search on one of them.
4. **Are all right sides non-negative?** One phase is enough; otherwise use two.
5. **Must answers be whole numbers?** Check for a flow, matching or interval structure that guarantees it.
6. **Write the dual.** It may be smaller, or a problem you already know.
7. **Are all rows of the form t_v - t_u at most w?** Use shortest paths.

## Cheat card

| Item | Rule |
|---|---|
| standard form | maximise, at-most rows, variables at least zero |
| at least | negate the row |
| equality | two rows |
| free variable | difference of two |
| entering | smallest index with negative objective entry |
| leaving | smallest ratio over positive entries |
| prices | objective row under the slacks |
| check | plan legal, prices legal, equal values |
| slack row | price is zero |
| used variable | its dual row is tight |

**Do not round a fractional optimum** and assume it is the best whole-number plan.

### A checklist before submitting

**Right sides** are non-negative, or the two-phase code is used. **Every comparison** with zero has a tolerance. **Ties** in the ratio test use the smallest basic index. **Unboundedness** is either impossible by the statement or reported. **Negative zero** is printed as zero. **Matrix dimensions** match the order in which the statement lists rows and columns.

### Precision

Dense simplex in double precision is reliable for small integer data. Trouble appears when coefficients differ by many orders of magnitude, when rows are nearly parallel, or when the answer is the small difference of large numbers. Scale the units so that typical entries are near one, keep the tolerance well below the accuracy the statement asks for, and compare the plan value with the price value as a free self-test.

### Reading the limits

Under a hundred variables and rows, the dense code is instant. A few hundred is usually fine. When the statement allows thousands of either, the intended solution is almost never a general simplex: look for a greedy order, a parameter search, a geometric description or a flow. A very small number of variables with very many rows suggests half-plane intersection or a randomised incremental method.

### Where the theory is used without solving anything

Duality is often a proof tool. To show that a greedy answer is optimal, exhibit prices with the same total. To find why a model is infeasible, look for a non-negative combination of rows that reads zero is at most a negative number. To bound a minimisation from below, for instance inside a search, any legal dual solution will do, even a rough one.

### Modelling patterns worth memorising

**Blending.** Mix raw materials to meet minimum contents at least cost. One variable per material, one row per content.

**Scheduling shares.** A machine splits its time between jobs. One variable per pair of machine and job, one row limiting each machine to the whole period and one row per job demanding its full amount. To minimise the finishing time, make that time a variable on the right side by moving it to the left of each machine row.

**Fairness.** Maximise the smallest amount anyone receives: add a variable that every share must reach.

**Fitting.** Choose a line that minimises the largest vertical error over points: the unknowns are slope, intercept and error, all but the last free in sign, with two rows per point.

**Mixed strategies.** Probabilities are variables, each opposing choice gives a row, and the guaranteed value is the quantity maximised.

### What an answer report should contain

A value alone cannot be checked by hand. A plan together with a price list can: confirm that the plan obeys every row, that the prices make every product cost at least its profit, and that the two totals agree. Those three checks take time proportional to the size of the data and involve none of the pivoting code, so they make an excellent assertion during testing.

### Common surprises

A program may have many optimal corners, so a statement that asks for the plan rather than the value needs a special checker or a tie rule. An objective of all zeros turns the question into pure feasibility. A redundant equality leaves the artificial variable in the basis at value zero after the first phase, which the code must pivot out or ignore.

### Practice assignment · Three problems

Three tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 and 03 are folded.

**Run your code locally.** Open `learn/work/RARE-18/Practice`, write your solution in `01.cpp` (through `03.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · The workshop

Products may be made in fractions. Print the largest earnings with four decimals.

`n m`, then the n earnings, then m lines of n usages followed by the amount available. All numbers are non-negative and every product uses something.

**Sample input**

```input
2 3
4 3
2 1 10
1 1 7
1 0 4

```

**Sample output**

```output
24.0000
```

<details class="spoiler">
<summary>Hint for 01</summary>

Standard form, one phase.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
1 1
5
2 9

```

```output
22.5000
```

**Test 2** — An edge case

```input
2 2
3 5
1 0 4
3 2 18

```

```output
45.0000
```

**Test 3** — A random case

```input
2 3
3 5
1 0 4
0 2 12
3 2 18

```

```output
36.0000
```

**Test 4** — A larger case

```input
3 3
2 3 4
3 2 1 10
2 5 3 15
1 1 1 6

```

```output
20.0000
```

**Test 5** — Another large case

```input
2 2
1 9
1 1 8
1 4 12

```

```output
27.0000
```

</details>

<details class="spoiler">
<summary>Task 02 · Orders that must be met</summary>

#### 02 · Orders that must be met

As before, but some rows are minimum demands, written with negative numbers. Print the largest value of c times x with four decimals, or infeasible.

`n m`, then c, then m lines of n coefficients followed by the right side, each meaning at most. The first row bounds the sum of the variables.

**Sample input**

```input
2 3
-2 -3
-1 -1 -4
1 0 3
0 1 3

```

**Sample output**

```output
-9.0000
```

<details class="spoiler">
<summary>Hint for 02</summary>

Two phases.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
1 2
1
1 3
-1 -5

```

```output
infeasible
```

**Test 2** — An edge case

```input
1 2
-1
1 8
-1 -3

```

```output
-3.0000
```

**Test 3** — A random case

```input
2 2
1 1
1 1 5
-1 -1 -5

```

```output
5.0000
```

**Test 4** — A larger case

```input
2 3
5 2
1 1 6
-1 0 -2
0 1 3

```

```output
30.0000
```

**Test 5** — Another large case

```input
2 3
1 4
1 1 9
-2 -1 -6
1 -1 2

```

```output
36.0000
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · The two-strategy duel</summary>

#### 03 · The two-strategy duel

The row player has two rows and pays nothing to mix them at random. Print the value of the game with four decimals.

`2 n`, then two lines of n payoffs to the row player.

**Sample input**

```input
2 3
3 0 5
1 4 2

```

**Sample output**

```output
2.0000
```

<details class="spoiler">
<summary>Hint for 03</summary>

Shift the entries to be positive and solve one program.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
2 1
4
-4

```

```output
4.0000
```

**Test 2** — An edge case

```input
2 2
1 -1
-1 1

```

```output
0.0000
```

**Test 3** — A random case

```input
2 2
5 5
5 5

```

```output
5.0000
```

**Test 4** — A larger case

```input
2 3
-3 -2 -1
-6 -5 -4

```

```output
-3.0000
```

**Test 5** — Another large case

```input
2 4
2 7 -1 4
6 -3 8 1

```

```output
2.7500
```

</details>

</details>

### Where to return if you get stuck

- Task 01: the precise version in [[RARE-18.01]].
- Task 02: the two-phase section in [[RARE-18.01]].
- Task 03: example problem E2 in [[RARE-18.01]].
