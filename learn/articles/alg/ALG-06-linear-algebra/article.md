## The 60-second version

A linear system asks for unknowns that appear only with constant factors. **Gaussian elimination** solves it with one repeated step: take a pivot and clear its column. The same program answers a whole row of questions, depending on what you read off at the end:

| You read off | You get | Section |
|---|---|---|
| the last column | a solution | [[ALG-06.01]] |
| the number of pivots | the rank, the number of solutions | [[ALG-06.04]] |
| the product of the pivots | the determinant | [[ALG-06.03]] |
| the recorded operations | the inverse | [[ALG-06.05]] |

Four sections are about models, that is, how a problem becomes a matrix:

- switches, parity, cycles: numbers modulo 2 with bitsets, [[ALG-06.02]];
- the number of spanning trees: a determinant, [[ALG-06.06]];
- average number of steps: one equation per state, [[ALG-06.07]];
- limits and "how many are really independent": [[ALG-06.08]].

Learn [[ALG-06.01]] very well, so that you can write it in ten minutes. The rest consists of small changes.

## Use this when

- **Unknowns influence each other in circles,** and each relation is linear.
- **"Even or odd", "toggles", "XOR of a subset".**
- **Counting spanning trees** or disjoint paths.
- **`n` is at most about 500,** or a few thousand with bits.
- **"How many of these are really needed?"**

**Not this article:**

- Powers of matrices, recurrences: [[ALG-01]].
- The XOR basis with all its questions: [[ALG-03]].
- Interpolation, linear recurrences from values: [[ALG-05]].

## When you're stuck on a problem like this

1. **Name the unknowns.** One per switch, per state, per edge? Their number decides whether `O(n³)` is possible.
2. **Write one relation in words,** then as an equation. Is it linear? Products of two unknowns, `min` and `max` are not.
3. **Choose the numbers.** Exact answer modulo `p`, parity, or `double`?
4. **What is asked?** One solution, the number of solutions, or only whether there is one?
5. **Too many unknowns?** Look for a band, levels, a tree, symmetry, or a first row that determines everything.
6. **Can some equations be replaced?** Only as many as there are unknowns can be independent.
7. **If the problem wants a limit or a proof:** make vectors out of the objects and look at the rank.

## Cheat card

| Task | Method | Cost |
|---|---|---|
| system with `n` unknowns | elimination | `O(n³)` |
| the same modulo 2 | bitset rows | `O(n³/64)` |
| further right-hand sides | `L`, `U` or the inverse | `O(n²)` each |
| band with the width `w` | elimination within the band | `O(n·w²)` |
| one row changed | Sherman–Morrison | `O(n²)` |
| test `A·B = C` | random vector | `O(n²)` |
| spanning trees | Laplacian without one vertex | `O(n³)` |
| expected steps | `E_v = 1 + Σ p·E_w` | `O(n³)` |
| number of XOR values | `2^rank` | `O(n·bits)` |

**What the end of the elimination tells you**

| Sign | Meaning |
|---|---|
| a row `0 = nonzero` | no solution |
| pivots = unknowns | exactly one |
| `k` columns without a pivot | `p^k` solutions |
| pivots < `n` in a square matrix | determinant 0, no inverse |

**The mistakes that cost the most time**

1. `r` moved on although the column had no pivot.
2. The factor `a[i][c]` overwritten during the row operation.
3. Negative remainders.
4. The start state forgotten on the right-hand side.
5. States that cannot reach the goal left in the system.
6. The full Laplacian in place of the reduced one.

**A word about numbers.** The same elimination runs over three kinds of numbers. Modulo a prime it is exact, and any nonzero pivot will do. Modulo 2 it is exact and 64 times faster. With `double` it is fast but not exact: take the largest pivot, and do not trust a decision about "zero". If a statement gives whole numbers and asks a yes-or-no question, calculate modulo a random large prime rather than with `double`.

**How to practise.** Write the elimination once from memory, with a count of the pivots and a test for contradictions. Then change it step by step: first into the determinant, then into the inverse, then into the version with bitsets. Each change concerns only two or three lines. If you can explain why these lines change, you know the topic.

**Before you submit.** Put the solution back into the **original** equations: `O(n²)`, and any mistake in the elimination shows itself. For counting tasks, compare with brute force for `n ≤ 4` and `p` equal to 2 and 3. Small primes are good tests: they produce many zeros, and so free variables, swaps and contradictions.

**An example of the whole process.** "On a board with 200 columns and 5 rows there are lamps. A press changes a cell and its neighbours. Can everything be switched off?" The unknowns: 1000 presses, parity, linear. With bitsets, `1000³/64 ≈ 1.6·10^7` steps: finished. If there were 10^5 columns, step 5 helps: choose the presses of the **first column** (5 unknowns), and the following ones are forced. Each cell becomes a vector with 5 bits and a constant. At the end 5 equations remain. The same idea, but the board is now walked through only once.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded.

**Run your code locally.** Open `learn/work/ALG-06/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · The market ledger

n equations in m unknowns modulo a prime p, each row is m coefficients and a right side. Print the number of solutions; if it is exactly one, print the values after it.

`n m p`, then n rows.

**Sample input**

```input
2 2 7
1 1 3
1 2 5

```

**Sample output**

```output
1 1 2
```

<details class="spoiler">
<summary>Hint for 01</summary>

Eliminate, then count free variables.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
1 1 5
0 3

```

```output
0
```

**Test 2** — An edge case

```input
1 2 5
1 1 2

```

```output
5
```

**Test 3** — A random case

```input
2 1 3
1 1
1 2

```

```output
0
```

**Test 4** — A larger case

```input
3 3 7
1 1 1 6
2 1 0 4
0 1 3 4

```

```output
1 1 2 3
```

**Test 5** — Another large case

```input
2 2 3
1 2 1
2 1 1

```

```output
0
```

</details>

<details class="spoiler">
<summary>Task 02 · The hallway switches</summary>

#### 02 · The hallway switches

n lamp equations in m switches over parity, each row is m bits and the wanted bit. Print the number of switch subsets that work.

`n m`, then n rows.

**Sample input**

```input
3 3
1 1 0 1
0 1 1 1
1 0 1 0

```

**Sample output**

```output
2
```

<details class="spoiler">
<summary>Hint for 02</summary>

Bitset elimination.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
1 1
0 1

```

```output
0
```

**Test 2** — An edge case

```input
1 3
1 1 1 0

```

```output
4
```

**Test 3** — A random case

```input
2 2
1 1 0
1 1 1

```

```output
0
```

**Test 4** — A larger case

```input
3 3
1 1 0 1
1 1 1 0
0 1 1 0

```

```output
1
```

**Test 5** — Another large case

```input
2 4
0 0 0 0 0
0 0 0 0 0

```

```output
16
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · The tilted floor</summary>

#### 03 · The tilted floor

Print the determinant of an integer matrix modulo 1000000007, as a value from 0 upward.

`n`, then n rows.

**Sample input**

```input
2
0 1
1 0

```

**Sample output**

```output
1000000006
```

<details class="spoiler">
<summary>Hint for 03</summary>

Track the sign.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
1
-7

```

```output
1000000000
```

**Test 2** — An edge case

```input
2
1 2
2 4

```

```output
0
```

**Test 3** — A random case

```input
3
2 1 1
4 3 3
8 7 9

```

```output
4
```

**Test 4** — A larger case

```input
3
0 0 1
0 1 0
1 0 0

```

```output
1000000006
```

**Test 5** — Another large case

```input
3
0 2 1
0 3 4
0 5 6

```

```output
0
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · The recipe box</summary>

#### 04 · The recipe box

Print the rank of an n by m matrix modulo a prime p.

`n m p`, then n rows.

**Sample input**

```input
2 2 3
1 2
2 1

```

**Sample output**

```output
1
```

<details class="spoiler">
<summary>Hint for 04</summary>

Count pivots.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A second small case

```input
2 2 5
1 2
2 1

```

```output
2
```

**Test 2** — An edge case

```input
2 2 5
2 1
4 2

```

```output
1
```

**Test 3** — A random case

```input
3 3 5
0 1 2
0 2 4
0 0 1

```

```output
2
```

**Test 4** — A larger case

```input
3 2 3
0 0
1 1
0 1

```

```output
2
```

**Test 5** — Another large case

```input
4 3 5
1 2 0
0 1 1
1 3 1
2 4 0

```

```output
2
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · The cable company</summary>

#### 05 · The cable company

Print the number of spanning trees modulo 1000000007. Loops and repeated edges may occur.

`n m`, then m edges numbered from 0.

**Sample input**

```input
3 3
0 1
1 2
2 0

```

**Sample output**

```output
3
```

<details class="spoiler">
<summary>Hint for 05</summary>

Drop one row and column.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — A second small case

```input
3 1
0 1

```

```output
0
```

**Test 2** — An edge case

```input
3 3
1 0
1 2
2 0

```

```output
3
```

**Test 3** — A random case

```input
2 2
0 1
0 1

```

```output
2
```

**Test 4** — A larger case

```input
4 5
0 1
1 2
2 3
3 0
0 2

```

```output
8
```

**Test 5** — Another large case

```input
3 4
0 0
0 1
1 2
2 2

```

```output
1
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · The paint shelf</summary>

#### 06 · The paint shelf

Print the number of distinct subset XORs and the largest one.

`n`, then n values.

**Sample input**

```input
3
5 3 6

```

**Sample output**

```output
4 6
```

<details class="spoiler">
<summary>Hint for 06</summary>

One slot per leading bit.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — A second small case

```input
1
0

```

```output
1 0
```

**Test 2** — An edge case

```input
3
5 5 5

```

```output
2 5
```

**Test 3** — A random case

```input
4
9 12 5 3

```

```output
8 15
```

**Test 4** — A larger case

```input
3
1 2 4

```

```output
8 7
```

**Test 5** — Another large case

```input
2
8 7

```

```output
4 15
```

</details>

</details>

### Where to return if you get stuck

- Task 01: elimination in [[ALG-06.01]].
- Task 02: bitsets in [[ALG-06.02]].
- Task 03: signs in [[ALG-06.03]].
- Task 04: pivots in [[ALG-06.04]].
- Task 05: the Laplacian in [[ALG-06.06]].
- Task 06: the basis in [[ALG-06.08]].
