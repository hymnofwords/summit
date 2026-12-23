## The 60-second version

Hard counting problems rarely need a hard theorem. They need the right **way to take the object apart**, so that each object is counted exactly once. This topic collects the ways that come back again and again:

- **Counted too often because of symmetry?** Average over the group: [[CMB-07.01]]. The same lesson has inclusion–exclusion for objects that must avoid several things.
- **Built from labelled pieces?** Ask what the last item does, or hang the numbers on a series: [[CMB-07.02]].
- **Defined by "never" or "connected"?** Cut at the first failure: [[CMB-07.03]].
- **An average, or sizes that add up?** Contributions and products of polynomials: [[CMB-07.04]].
- **Several paths that must not touch, or all Euler circuits?** A determinant: [[CMB-07.05]].
- **Unordered sums, or objects defined by themselves?** Pentagonal numbers and Lagrange inversion: [[CMB-07.06]].
- **Ups and downs, or sums of powers?** Eulerian and Bernoulli numbers: [[CMB-07.07]].

## Use this when

- **The answer is a number modulo a prime,** and a list of all objects is far too long.
- **The statement says "considered the same if",** "connected", "without touching", "the order does not matter" or "expected".
- **A DP exists but is too slow,** and its sum has the form "size `i` and size `n − i`".

**Not this article:**

- Binomials, stars and bars, first inclusion–exclusion: [[CMB-01]] and [[CMB-02]].
- Slower introductions to Burnside, Stirling numbers and the reflection trick: [[CMB-04]] and [[CMB-05]].
- How to multiply and invert series: [[ALG-04]] and [[ALG-05]].

## When you're stuck on a problem like this

Work through these in order and stop at the first one that gives a next step.

1. **Write the brute force** and print the answers for `n = 1` to 8. Look for familiar numbers, using the table below.
2. **What is labelled?** Items, boxes, both or neither? Is an order given? Most wrong formulas answer this question wrongly.
3. **Remove one special element:** the last, the largest, vertex 1. What remains, and in how many ways can it have come from there?
4. **Is a direct count hard? Count the opposite,** or allow violations and correct with signs.
5. **Is the object a set or a sequence of simpler ones?** Then think of `exp` or `1/(1 − A)`.
6. **Can the bad cases be paired** by a mirror, a swap of tails or a change of one element?
7. **Change the order of summation.** Contributions of single pieces are often easier than whole objects.
8. **Correct but too slow?** A sum over `i + j = n` is a convolution. A sum that depends on `gcd` goes over divisors.

## Cheat card

| You see | Tool | First check |
|---|---|---|
| the same after rotation | average of fixed colourings | list the complete group |
| every type must occur | alternating sum over missing types | `n = k = 1` |
| divide into groups | Stirling and Bell | are the groups named? |
| never below a line | mirror | the line is −1, not 0 |
| connected, named vertices | subtract by the part of vertex 1 | 1, 1, 4, 38 |
| "random", "on average" | add the chances of small events | `n = 2` by hand |
| no equal neighbours | blocks with signs, multiply | `AAB` gives 1 |
| paths without contact | determinant | order of the goals |
| number of Euler circuits | trees × `Π(deg − 1)!` | direction of the trees |
| sums without order | pentagonal recurrence | 1, 2, 3, 5, 7, 11 |
| object defined by itself | Lagrange inversion | the factor `1/n` |
| number of ups and downs | insert the largest | row sum `n!` |

**Sequences worth recognising**

| First values | What it is |
|---|---|
| 1, 2, 5, 14, 42, 132 | Catalan |
| 1, 2, 5, 15, 52, 203 | Bell |
| 1, 2, 3, 5, 7, 11, 15 | partitions |
| 1, 1, 4, 38, 728 | connected graphs with names |
| 1, 3, 16, 125 | trees with names, from `n = 2` |
| 1, 3, 13, 75, 541 | ordered partitions into blocks |
| 0, 1, 2, 9, 44, 265 | permutations without fixed point |
| 1, 1, 2, 5, 16, 61 | zigzag permutations |

Be careful with 1, 2, 5: three rows of the table begin like that. Compute at least six values.

**The mistakes that cost the most time**

1. Mixing named and nameless objects.
2. Counting an object once for every way of taking it apart, because the special element was not fixed.
3. One wrong sign, which small tests with `n ≤ 2` do not show.
4. Dividing modulo a prime without an inverse.

**An example of the whole process.** How many strings of `n` letters from `a, b, c` contain each letter an even number of times? The brute force gives 1, 0, 3, 0, 21 for `n = 0` to 4. The positions are labelled, so use exponential series. One letter with even counts has the series `1 + x²/2! + x⁴/4! + … = (e^x + e^(−x))/2`. Three letters: the third power, `(e^(3x) + 3e^x + 3e^(−x) + e^(−3x))/8`. Read off the coefficient: `(3^n + 3 + 3·(−1)^n + (−3)^n)/8`. For `n = 4` that is `(81 + 3 + 3 + 81)/8 = 21`. ✓ Four steps: compute small cases, decide what is labelled, translate, check. No clever idea was needed, only the right table.

**Choosing between a formula and a table.** A formula is fast but valid only for exactly its problem. A table with `O(n²)` survives small changes, such as "no group larger than 10". If the limits allow the table, take the table.

**Before you submit.** Compare with the brute force up to `n = 8`. Test `n = 0` or `n = 1` and `k = 0`, `k = n`, `k > n`. Check the exponents: they may need 64 bits, and they are reduced modulo `p − 1`, not `p`. Make sure that factorials are precomputed up to the largest argument, for example `2n` for Catalan numbers.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded.

**Run your code locally.** Open `learn/work/CMB-07/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · The bead shop

Count necklaces of `n` beads in `k` colours, rotations considered equal.

`n k`.

**Sample input**

```input
4 2

```

**Sample output**

```output
6
```

<details class="spoiler">
<summary>Hint for 01</summary>

Burnside.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
1 5

```

```output
5
```

**Test 2** — An edge case

```input
6 2

```

```output
14
```

**Test 3** — A random case

```input
8 4

```

```output
8230
```

**Test 4** — A larger case

```input
2 3

```

```output
6
```

**Test 5** — Another large case

```input
5 3

```

```output
51
```

</details>

<details class="spoiler">
<summary>Task 02 · The dinner tables</summary>

#### 02 · The dinner tables

Print the number of ways to split `n` guests into `k` non-empty groups, and the total over all `k`.

`n k`.

**Sample input**

```input
3 2

```

**Sample output**

```output
3 5
```

<details class="spoiler">
<summary>Hint for 02</summary>

Alone or join.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
4 2

```

```output
7 15
```

**Test 2** — An edge case

```input
1 1

```

```output
1 1
```

**Test 3** — A random case

```input
9 3

```

```output
3025 21147
```

**Test 4** — A larger case

```input
5 5

```

```output
1 52
```

**Test 5** — Another large case

```input
6 0

```

```output
0 203
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · The town bridges</summary>

#### 03 · The town bridges

Print the number of connected labelled graphs on `n` vertices.

One integer.

**Sample input**

```input
3

```

**Sample output**

```output
4
```

<details class="spoiler">
<summary>Hint for 03</summary>

Subtract the part of vertex 1.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
1

```

```output
1
```

**Test 2** — An edge case

```input
2

```

```output
1
```

**Test 3** — A random case

```input
4

```

```output
38
```

**Test 4** — A larger case

```input
6

```

```output
26704
```

**Test 5** — Another large case

```input
5

```

```output
728
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · The two couriers</summary>

#### 04 · The two couriers

Couriers go from (0,1) to (n, m+1) and from (1,0) to (n+1, m) with right and up steps. Count pairs that share no corner.

`n m`.

**Sample input**

```input
1 1

```

**Sample output**

```output
3
```

<details class="spoiler">
<summary>Hint for 04</summary>

A 2 by 2 determinant.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A second small case

```input
0 0

```

```output
1
```

**Test 2** — An edge case

```input
3 3

```

```output
175
```

**Test 3** — A random case

```input
5 5

```

```output
19404
```

**Test 4** — A larger case

```input
1 0

```

```output
1
```

**Test 5** — Another large case

```input
2 4

```

```output
105
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · The coin drawer</summary>

#### 05 · The coin drawer

Print the number of partitions of `n`.

One integer.

**Sample input**

```input
4

```

**Sample output**

```output
5
```

<details class="spoiler">
<summary>Hint for 05</summary>

Pentagonal recurrence.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — A second small case

```input
0

```

```output
1
```

**Test 2** — An edge case

```input
1

```

```output
1
```

**Test 3** — A random case

```input
6

```

```output
11
```

**Test 4** — A larger case

```input
100

```

```output
190569292
```

**Test 5** — Another large case

```input
200

```

```output
999001584
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · The queue of heights</summary>

#### 06 · The queue of heights

Print the number of permutations of `n` with exactly `k` descents.

`n k`.

**Sample input**

```input
3 1

```

**Sample output**

```output
4
```

<details class="spoiler">
<summary>Hint for 06</summary>

Insert the largest.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — A second small case

```input
4 2

```

```output
11
```

**Test 2** — An edge case

```input
1 0

```

```output
1
```

**Test 3** — A random case

```input
8 3

```

```output
15619
```

**Test 4** — A larger case

```input
2 1

```

```output
1
```

**Test 5** — Another large case

```input
5 0

```

```output
1
```

</details>

</details>

### Where to return if you get stuck

- Task 01: rotations in [[CMB-07.01]].
- Task 02: the table in [[CMB-07.02]].
- Task 03: subtraction in [[CMB-07.03]].
- Task 04: tail swap in [[CMB-07.05]].
- Task 05: the recurrence in [[CMB-07.06]].
- Task 06: insertion in [[CMB-07.07]].
