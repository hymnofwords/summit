## The 60-second version

**A sum with a huge upper limit and a small exponent is a polynomial, so a few small values decide it.**

`1^k + 2^k + … + n^k` has degree `k+1` in `n`. Compute it for `n = 0 … k+1`, then use **Lagrange interpolation** to read off the value at any `n`, even `10^18`, modulo a prime. With consecutive sample points the evaluation is linear in `k`. The full lesson is [[RARE-07.01]].

## Use this when

**The upper limit is enormous** and a second parameter is small: `n ≤ 10^18` with `k ≤ 10^6` or less.

**The answer can be argued to be a polynomial** of bounded degree: a sum of powers, a nested sum, the number of ways under a size limit, a tree DP over values.

**You can compute small cases** by a slower program.

**Not this article:**
- Binomials and modular inverses: [[CMB-01]].
- Transforms used to shift many samples at once: [[ALG-04]].

## When you're stuck on a problem like this

Work through these in order and stop at the first that gives a next step.

1. **Name the large parameter** and treat everything else as fixed.
2. **Brute force** the answer for values 0 to 15.
3. **Take differences** until the row is constant. The number of rounds is the degree.
4. **Prove the degree bound:** count free choices and summations.
5. **Sample one more point than the degree** at consecutive integers.
6. **Interpolate** with prefix products, suffix products and inverse factorials.
7. **Test** with extra samples; the value must not change.

## Cheat card

| Item | Value |
|---|---|
| degree of the sum of k-th powers | k+1 |
| samples needed | k+2 |
| nested sum of k-th powers | degree k+2 |
| general points | O(m^2) |
| consecutive points | O(m) plus sampling |
| modulus | a prime larger than the degree |

**Formula.** For samples at 0 to m−1: the term for i is y_i times the product of (n−j) over j other than i, divided by i! (m−1−i)!, with sign minus when m−1−i is odd.

**Closed forms to check against.** The sum of the first n integers is n(n+1)/2. The sum of squares is n(n+1)(2n+1)/6. The sum of cubes is the square of the first.

**The three most common bugs.** One sample too few. A forgotten alternating sign. Using `n` without reducing it modulo the prime.

**Before you submit.** Try `n = 0`, `n = 1`, `k = 0`, a value of `n` smaller than the number of samples, and `n = 10^18`.

### What interpolation does not do

It does not tell you whether the sequence is a polynomial. It returns a number for any samples at all. Functions with floors, remainders, minimums or exponentials in `n` will agree at the samples and be wrong elsewhere. Some of these are polynomial on each residue class of `n` modulo a small number; then interpolate separately inside each class.

It also does not work over the integers in floating point for large degree. The weights grow quickly and cancel, so rounding errors swamp the answer. Contest problems ask for the result modulo a prime for exactly this reason.

### Where this sits among the other methods

For `k` up to about a hundred, a matrix power of size `k+2` or the quadratic recurrence on binomials also works and needs no idea about polynomials. Bernoulli numbers give explicit coefficients, which helps when very many values of `n` share one `k`. Interpolation is the method with the least code for one `n` and a large `k`, and it carries over unchanged to quantities that have no named formula.

### Worked examples of the recognition step

**Total volume of boxes.** For every side length up to `n = 10^12`, add the volume of a cube with that side. The term is a polynomial of degree three, so the running total has degree four and five samples decide it.

**Pairs with a bounded larger element.** Count pairs `1 ≤ a < b ≤ n` weighted by `a·b`. For a fixed `b` the inner sum has degree three in `b`, so the total has degree four. There is no need to derive the closed form: compute the first five totals with two loops and interpolate.

**Colourings.** A path of five vertices can be properly coloured with `n` colours in `n(n−1)^4` ways. The degree equals the number of vertices. For an arbitrary small graph, count colourings for `n = 0 … V` by search over subsets and interpolate at the huge number of colours.

**A tree with value limits.** Assign to every vertex a value from 1 to `D` so that no child exceeds its parent, with `D` up to `10^9` and a few thousand vertices. The direct table over vertices and values is impossible, but the count at the root is a polynomial in `D` of degree at most the number of vertices. Fill the table for `D` up to one more than that and interpolate.

In all four the work splits the same way: a slow exact program for tiny limits, a written argument for the degree, and one call to the interpolation routine.

### A method for proving the degree

Treat each summation over a range that ends at the current variable as adding one to the degree, and each multiplication of independent polynomials as adding their degrees. A constant has degree zero, and a factor equal to the current value has degree one. Walk through the recurrence that defines the quantity and record the degree of each table entry. If a step takes a maximum or minimum of two expressions, or divides with rounding, stop: the result is not one polynomial.

### Practice assignment · Three problems

Three tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 and 03 are folded.

**Run your code locally.** Open `learn/work/RARE-07/Practice`, write your solution in `01.cpp` (through `03.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · The orange pyramid

Print the sum of `i^k` for `i` from 1 to `n`, modulo 1000000007.

`n k` with `n` up to 10^18 and `k` up to 2000.

**Sample input**

```input
5 2

```

**Sample output**

```output
55
```

<details class="spoiler">
<summary>Hint for 01</summary>

How many samples fix a polynomial of degree `k+1`?

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
0 0

```

```output
0
```

**Test 2** — An edge case

```input
7 0

```

```output
7
```

**Test 3** — A random case

```input
1000000000000000000 3

```

```output
1500625
```

**Test 4** — A larger case

```input
1000000008 5

```

```output
1
```

**Test 5** — Another large case

```input
100 1

```

```output
5050
```

</details>

<details class="spoiler">
<summary>Task 02 · Three readings</summary>

#### 02 · Three readings

A polynomial of degree below `m` takes the given values at `m` distinct positions. Print its value at `t`, modulo 1000000007.

`m t`, then `m` lines `x y`.

**Sample input**

```input
3 10
0 0
1 1
2 4

```

**Sample output**

```output
100
```

<details class="spoiler">
<summary>Hint for 02</summary>

One switch per point.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
1 5
0 7

```

```output
7
```

**Test 2** — An edge case

```input
2 3
1 1
2 2

```

```output
3
```

**Test 3** — A random case

```input
3 0
1 1
2 4
3 9

```

```output
0
```

**Test 4** — A larger case

```input
2 7
7 9
8 1

```

```output
9
```

**Test 5** — Another large case

```input
3 20
2 7
5 40
9 140

```

```output
745
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · Pyramid of pyramids</summary>

#### 03 · Pyramid of pyramids

Print the sum over `i` from 1 to `n` of (1^k + … + i^k), modulo 1000000007.

`n k` with `n` up to 10^18 and `k` up to 2000.

**Sample input**

```input
4 1

```

**Sample output**

```output
20
```

<details class="spoiler">
<summary>Hint for 03</summary>

One more summation raises the degree by one.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
0 0

```

```output
0
```

**Test 2** — An edge case

```input
1 3

```

```output
1
```

**Test 3** — A random case

```input
10 2

```

```output
1210
```

**Test 4** — A larger case

```input
1000000000000000000 4

```

```output
520312625
```

**Test 5** — Another large case

```input
5000000000 7

```

```output
77439776
```

</details>

</details>

### Where to return if you get stuck

- Task 01: the sum of powers in [[RARE-07.01]].
- Task 02: the general formula in [[RARE-07.01]].
- Task 03: the nested sum in [[RARE-07.01]].
