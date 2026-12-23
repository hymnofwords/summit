## The 60-second version

**Sums over divisors can be turned around, and hard double loops become single loops.** This topic collects the tools that do it, plus two logarithmic-style algorithms from the same family of questions.

- **Mobius inversion** recovers the exact value from divisor totals ([[NT-06.01]]).
- **Coprime pairs and gcd sums** swap the order of summation ([[NT-06.02]]).
- **A linear sieve** gives `phi` and its prefix sums ([[NT-06.03]]).
- **Dirichlet convolution** is the algebra behind all three ([[NT-06.04]]).
- **Baby-step giant-step** finds an unknown exponent in `sqrt(m)` ([[NT-06.05]]).
- **Floor sums** count points under a line in logarithmic time ([[NT-06.06]]).

## Use this when

**A condition on a gcd** appears inside a sum over many pairs.

**You know totals over divisors or multiples** and need the individual values.

**The unknown is an exponent** modulo a number up to about `10^12`.

**A sum of rounded-down linear terms** has too many terms to add.

**Not this article:**
- A single gcd, inverse or power: earlier number theory topics.
- Primality or factoring of one huge number: a different family of tests.
- Sums of floors of anything that is not linear in `i`.

## When you're stuck on a problem like this

Work through these in order and stop at the first that gives a next step.

1. **Can you swap the two sums** so the divisor is outermost?
2. **Is the condition gcd equal to 1?** Insert the Mobius weights.
3. **Is the gcd itself summed?** Write it as a sum of `phi`.
4. **Does the inner part depend only on** `n/d`**?** Group equal quotients.
5. **Do you know the totals but want the parts?** Invert over divisors or multiples.
6. **Is the unknown in the exponent?** Split it into a big part and a small part.
7. **Is it a sum of floors or remainders of a linear term?** Use the floor sum.

## Cheat card

**Pick the tool.**

| You want | You write |
|---|---|
| exact value from divisor totals | sum of `mu(d) F(n/d)` |
| coprime pairs | sum of `mu(d) (n/d)(m/d)` |
| sum of gcds | sum of `phi(d) (n/d)(m/d)` |
| all `phi` up to `n` | linear sieve |
| combine two divisor functions | loop divisor, then multiples |
| exponent `x` | table `b a^j`, stride `a^s` |
| sum of floors | peel, then flip |

**Numbers to remember.** A quotient `n // d` takes about `2 sqrt(n)` values. The divisor-multiple loop costs about `n ln n`. Coprime pairs are about 61 percent of all pairs. Baby-step giant-step for `m = 10^9` needs about 32,000 entries.

**Before you submit.** Use 64 bits for every product of quotients and every prefix sum. Make residues non-negative before printing. Check `n = 1` and `m = 1`. Test the logarithm on a modulus that is not prime.

**The three most common bugs.** A sieve without the `break` at the smallest prime. A block end that looks at only one of two quotients. A logarithm that assumes the base is invertible.

**A way of checking any divisor formula.** Every identity in this topic can be tested in a few lines: compute both sides for every `n` up to two hundred with plain loops and compare. Do this before optimising. An error in a sign or an argument shows up almost at once, usually by `n = 4`, the first number with a repeated prime, or by `n = 6`, the first with two different primes. If those two cases agree by hand, the structure of the formula is very likely right.

**How the six lessons connect.** The first four are one idea seen four times: a sum over divisors, turned around or reordered. Read them in order, and after each one rewrite the previous result in the new language; inversion becomes a single line once convolution is available. The last two stand alone. They belong here because each replaces a loop that is far too long with a short one by finding structure in the arithmetic: the logarithm splits an exponent into two halves that can be matched, and the floor sum turns a picture of points on its side until the numbers become small. If a contest problem resists, ask which of those two moves applies: splitting the unknown, or swapping what is being counted.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded.

**Run your code locally.** Open `learn/work/NT-06/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Strands without a motif

Count strings of length `n` over `k` letters that are not a shorter string repeated, modulo 1,000,000,007 (`n ≤ 10^6`, `k ≤ 10^9`).

One line holds `n k`.

**Sample input**

```input
6 2

```

**Sample output**

```output
54
```

<details class="spoiler">
<summary>Hint for 01</summary>

All strings are the sum of primitive counts over divisors, so invert with `mu`.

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
2 3

```

```output
6
```

**Test 3** — A small random case

```input
4 2

```

```output
12
```

**Test 4** — A larger case

```input
30 3

```

```output
116245003
```

**Test 5** — Another large case

```input
12 7

```

```output
841167109
```

</details>

<details class="spoiler">
<summary>Task 02 · The orchard</summary>

#### 02 · The orchard

Print the number of coprime pairs `(i, j)` with `i ≤ n`, `j ≤ m`, then the sum of `gcd(i, j)` over all such pairs (`n, m ≤ 10^6`).

One line holds `n m`.

**Sample input**

```input
6 6

```

**Sample output**

```output
23 61
```

<details class="spoiler">
<summary>Hint for 02</summary>

Sum over the divisor, not over the pair.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
1 1

```

```output
1 1
```

**Test 2** — An edge case

```input
60 7

```

```output
280 736
```

**Test 3** — A small random case

```input
3 3

```

```output
7 12
```

**Test 4** — A larger case

```input
80 80

```

```output
3931 19008
```

**Test 5** — Another large case

```input
17 64

```

```output
695 2358
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · The fraction cabinet</summary>

#### 03 · The fraction cabinet

For each of `q` numbers `n`, print `phi(1) + ... + phi(n)` (`q ≤ 10^5`, `n ≤ 10^7`).

`q`, then the numbers.

**Sample input**

```input
3
1 4 10

```

**Sample output**

```output
1
6
32
```

<details class="spoiler">
<summary>Hint for 03</summary>

One linear sieve up to the largest question.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
1
1

```

```output
1
```

**Test 2** — An edge case

```input
2
2 2

```

```output
2
2
```

**Test 3** — A small random case

```input
4
17 86 59 44

```

```output
96
2272
1086
604
```

**Test 4** — A larger case

```input
4
200 7 100 3

```

```output
12232
18
3044
4
```

**Test 5** — Another large case

```input
4
27 64 82 65

```

```output
230
1260
2060
1308
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · Two workshops</summary>

#### 04 · Two workshops

Given arrays `f` and `g` of length `n`, print their Dirichlet convolution. On the next line set `f(1) = 1` and print the inverse of `f` (`n ≤ 2·10^5` with small values).

`n`, then `f`, then `g`.

**Sample input**

```input
6
1 1 1 1 1 1
1 1 1 1 1 1

```

**Sample output**

```output
1 2 2 3 2 4
1 -1 -1 0 -1 1
```

<details class="spoiler">
<summary>Hint for 04</summary>

Loop over a divisor, then over its multiples.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A second small case

```input
1
5
7

```

```output
35
1
```

**Test 2** — An edge case

```input
4
1 2 0 3
1 0 0 0

```

```output
1 2 0 3
1 -2 0 1
```

**Test 3** — A small random case

```input
6
3 0 3 0 -1 0
-3 1 4 -2 -1 -2

```

```output
-9 3 3 -6 0 -3
1 0 -3 0 1 0
```

**Test 4** — A larger case

```input
8
1 -1 -1 0 -1 1 -1 0
1 2 3 4 5 6 7 8

```

```output
1 1 2 2 4 2 6 4
1 1 1 1 1 1 1 1
```

**Test 5** — Another large case

```input
7
-1 1 4 -1 3 -1 0
0 -4 1 2 -1 2 4

```

```output
0 4 -1 -6 1 -17 -4
1 -1 -4 2 -3 9 0
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · The lost dial</summary>

#### 05 · The lost dial

For each query `a b m` print the smallest `x ≥ 0` with `a^x ≡ b (mod m)`, or `-1` (`m ≤ 10^9`, `q ≤ 100`).

`q`, then one query per line.

**Sample input**

```input
3
3 13 17
2 3 8
5 1 11

```

**Sample output**

```output
4
-1
0
```

<details class="spoiler">
<summary>Hint for 05</summary>

Table `b·a^j`, stride `a^s`, and a gcd test for composite moduli.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — A second small case

```input
2
0 0 1
7 1 9

```

```output
0
0
```

**Test 2** — An edge case

```input
3
0 1 5
0 0 5
2 0 8

```

```output
0
1
3
```

**Test 3** — A small random case

```input
6
138 224 424
7 7 11
3 1 8
245 103 264
173 43 275
61 62 77

```

```output
35
1
0
-1
5
3
```

**Test 4** — A larger case

```input
4
6 4 8
2 4 8
10 0 100
4 2 6

```

```output
2
2
2
-1
```

**Test 5** — Another large case

```input
4
2 8 22
296 68 407
12 6 17
33 148 215

```

```output
3
-1
11
25
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · Crates under the roof</summary>

#### 06 · Crates under the roof

For each query `n m a b` print the sum of `floor((a·i + b)/m)` for `0 ≤ i < n` (`q ≤ 10^5`, values up to `10^9`, `a < m`).

`q`, then one query per line.

**Sample input**

```input
2
4 10 6 3
6 2 1 0

```

**Sample output**

```output
3
6
```

<details class="spoiler">
<summary>Hint for 06</summary>

Peel whole parts, then count by rows.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — A second small case

```input
1
1 1 0 0

```

```output
0
```

**Test 2** — An edge case

```input
2
10 3 0 2
10 3 3 0

```

```output
0
45
```

**Test 3** — A small random case

```input
5
10 22 43 78
20 9 55 89
35 2 73 54
10 11 78 83
58 28 0 65

```

```output
120
1350
22654
390
116
```

**Test 4** — A larger case

```input
3
5 3 7 4
50 1 90 90
50 40 40 40

```

```output
28
114750
1275
```

**Test 5** — Another large case

```input
7
36 30 70 12
1 39 32 54
48 26 61 78
36 31 53 19
15 12 22 47
47 20 63 7
50 6 45 69

```

```output
1470
1
2768
1082
243
3399
9750
```

</details>

</details>

### Where to return if you get stuck

- Task 01: inversion in [[NT-06.01]].
- Task 02: swapping sums in [[NT-06.02]].
- Task 03: the sieve in [[NT-06.03]].
- Task 04: the loops in [[NT-06.04]].
- Task 05: the two tables in [[NT-06.05]].
- Task 06: peel and flip in [[NT-06.06]].
