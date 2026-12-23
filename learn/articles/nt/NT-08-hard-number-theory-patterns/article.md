## The 60-second version

**Hard number theory** is a small kit: rewrite a condition with divisors, reverse a power, factor a large number, separate a prime from a factorial, count under a line, and climb one solution into all.

- **Sums over divisors:** [[NT-08.01]].
- **Logarithms and congruences:** [[NT-08.02]].
- **Factoring and gcd structure:** [[NT-08.03]].
- **Binomials modulo prime powers:** [[NT-08.04]].
- **Lattice points and fractions:** [[NT-08.05]].
- **Pell equations:** [[NT-08.06]].

## Use this when

**The statement talks about coprime pairs, gcd sums or divisor conditions** over a range too large for all pairs.

**An unknown sits in an exponent,** or several remainder conditions must hold together.

**A number up to** `10^18` **must be factored,** or a binomial is wanted modulo something that is not a large prime.

**Not this article:**
- Modular inverses, sieves and basic gcd: the earlier number theory topics.
- Convolution of counts: [[ALG-04]].

## When you're stuck on a problem like this

Work through these in order and stop at the first that gives a next step.

1. **Write the answer for tiny inputs** by brute force and look at the pattern.
2. **Think one prime at a time:** what do the exponents have to satisfy?
3. **Sum over the gcd value** and swap the order of summation.
4. **Is the unknown an exponent?** Baby-step giant-step, or a primitive root.
5. **Is there a floor in the formula?** Try the floor sum.
6. **Does the equation have two squares?** Complete the square and look for Pell.

### How the six ideas connect

Almost every technique here rests on one habit: **break the number into pieces that do not interact.** Primes are those pieces for divisor sums, for gcd and lcm, and for binomials. The remainder theorem puts the pieces back together. The second habit is **Euclid in disguise:** merging congruences, counting under a line, finding the simplest fraction and solving Pell's equation all shrink a pair of numbers by taking remainders, and so all run in logarithmically many steps or close to it.

That makes the order of study natural. Learn the divisor sums first, because they train the swap of summation. Then congruences, which give the extended Euclidean tool. Factoring and binomials use the prime view. The floor sum and fractions use the Euclidean view, and Pell's equation combines it with a recurrence.

**Signals in the limits.** A bound of `10^7` on `n` invites a sieve. A bound of `10^11` invites grouping equal quotients or a sublinear prefix sum. A value near `10^18` that must be factored points to rho. A modulus written as a product, or described as not necessarily prime, points to prime powers and the remainder theorem. A `k` near `10^18` for a recurrence points to fast powering.

**Working method in a contest.** Write the slow program first, then print its answers for small inputs beside the formula you hope is right. Number theory errors are usually single missing cases, and a table of thirty values finds them faster than rereading a proof. Keep the slow program; it becomes the checker for the fast one. When the formula agrees on every small input, only overflow is left, so run the largest allowed values once and look for negative or absurd outputs.

**Order of attack on a new problem.** Read the limits, name the piece that is too slow, and only then pick the tool from the list above. Most hard statements in this family are one change of variable away from a routine that is already written and tested.

## Cheat card

| You want | Use |
|---|---|
| coprime pairs | mu weights |
| sum of gcd | phi weights |
| solve a power equation | baby and giant steps |
| merge remainders | extended Euclid |
| factor a large number | Miller-Rabin and rho |
| binomial modulo p | Lucas |
| binomial modulo a prime power | unit part and Legendre |
| points under a line | floor sum |
| x squared minus D y squared | continued fraction |

**Numbers to remember.** A number below `10^18` has at most 103,680 divisors. The first twelve primes are enough bases for Miller-Rabin up to `2^64`. For `D = 61` the smallest Pell solution already has ten digits.

**Before you submit.** Test one, a prime, a prime power, a square `D`, a non-coprime modulus, and compare with brute force on random small inputs.

**The three most common bugs.** Overflow in a product before the remainder is taken. Treating a modulus as prime when it is not. Forgetting that two numbers in a congruence share a factor.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded.

**Run your code locally.** Open `learn/work/NT-08/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · The visible posts

For `1 <= i, j <= n` print the number of coprime pairs and the sum of `gcd(i, j)`.

One integer `n` with `1 <= n <= 120`.

**Sample input**

```input
4

```

**Sample output**

```output
11 24
```

<details class="spoiler">
<summary>Hint for 01</summary>

Weight squares of quotients with mu and phi.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
1

```

```output
1 1
```

**Test 2** — An edge case

```input
12

```

```output
91 288
```

**Test 3** — A random case

```input
89

```

```output
4911 23561
```

**Test 4** — A larger case

```input
100

```

```output
6087 31080
```

**Test 5** — Another large case

```input
79

```

```output
3867 18224
```

</details>

<details class="spoiler">
<summary>Task 02 · The combination dial</summary>

#### 02 · The combination dial

Print the smallest `x >= 0` with `a^x = b (mod m)`, or `-1`.

`a b m` with `1 <= m <= 120`, `0 <= a, b <= 120`.

**Sample input**

```input
2 3 5

```

**Sample output**

```output
3
```

<details class="spoiler">
<summary>Hint for 02</summary>

Peel common factors, then baby-step giant-step.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
0 1 7

```

```output
0
```

**Test 2** — An edge case

```input
2 0 8

```

```output
3
```

**Test 3** — A random case

```input
119 80 13

```

```output
1
```

**Test 4** — A larger case

```input
6 4 12

```

```output
-1
```

**Test 5** — Another large case

```input
3 1 1

```

```output
0
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · The gear wheels</summary>

#### 03 · The gear wheels

Print the number of unordered pairs with `lcm(x, y) = n`.

One integer `n` up to `10^9`.

**Sample input**

```input
12

```

**Sample output**

```output
8
```

<details class="spoiler">
<summary>Hint for 03</summary>

Multiply 2e+1 over the primes.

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
72

```

```output
18
```

**Test 3** — A random case

```input
340458274

```

```output
68
```

**Test 4** — A larger case

```input
536870912

```

```output
30
```

**Test 5** — Another large case

```input
37752

```

```output
158
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · The seating cards</summary>

#### 04 · The seating cards

Print `C(n, k)` modulo `p^e`.

`n k p e` with `0 <= k <= n <= 400`, `p` prime.

**Sample input**

```input
9 3 3 2

```

**Sample output**

```output
3
```

<details class="spoiler">
<summary>Hint for 04</summary>

Separate the factors of p.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A second small case

```input
10 5 2 3

```

```output
4
```

**Test 2** — An edge case

```input
100 50 3 4

```

```output
0
```

**Test 3** — A random case

```input
331 221 5 2

```

```output
0
```

**Test 4** — A larger case

```input
400 1 7 3

```

```output
57
```

**Test 5** — Another large case

```input
255 128 2 6

```

```output
35
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · The orchard fence</summary>

#### 05 · The orchard fence

Print the number of points with `x, y >= 0` and `a x + b y <= c`.

`a b c` with `1 <= a, b <= 30`, `0 <= c <= 500`.

**Sample input**

```input
3 5 15

```

**Sample output**

```output
13
```

<details class="spoiler">
<summary>Hint for 05</summary>

A floor sum over the columns.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — A second small case

```input
1 1 0

```

```output
1
```

**Test 2** — An edge case

```input
7 2 100

```

```output
394
```

**Test 3** — A random case

```input
27 19 288

```

```output
94
```

**Test 4** — A larger case

```input
30 1 29

```

```output
30
```

**Test 5** — Another large case

```input
12 21 361

```

```output
284
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · The square parade</summary>

#### 06 · The square parade

Print the smallest positive solution of `x^2 - D y^2 = 1`, or `0 0` if `D` is a square.

One integer `D` with `2 <= D <= 60`.

**Sample input**

```input
7

```

**Sample output**

```output
8 3
```

<details class="spoiler">
<summary>Hint for 06</summary>

Convergents of the square root.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — A second small case

```input
4

```

```output
0 0
```

**Test 2** — An edge case

```input
2

```

```output
3 2
```

**Test 3** — A random case

```input
38

```

```output
37 6
```

**Test 4** — A larger case

```input
13

```

```output
649 180
```

**Test 5** — Another large case

```input
4

```

```output
0 0
```

</details>

</details>

### Where to return if you get stuck

- Task 01: the divisor identities in [[NT-08.01]].
- Task 02: peeling factors in [[NT-08.02]].
- Task 03: exponent choices in [[NT-08.03]].
- Task 04: the unit part in [[NT-08.04]].
- Task 05: reversed columns in [[NT-08.05]].
- Task 06: convergents in [[NT-08.06]].
