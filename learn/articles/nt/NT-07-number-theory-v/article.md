## The 60-second version

Up to about 10^12, simple loops up to `√n` solve number theory problems. This topic is about what lies beyond. It has three groups:

**Taking a single large number apart**

- Is it prime? [[NT-07.01]]
- What are its factors? [[NT-07.02]]
- How do the powers behave, and how do I solve `x^k = a`? [[NT-07.03]]
- And `x² = a`? [[NT-07.04]]

**Adding up over very many numbers**

- Sums of `φ`, `μ` or primes up to 10^11: [[NT-07.05]]
- Sums of rounded linear fractions: [[NT-07.06]]

**Doing the arithmetic safely and fast**

- Without slow divisions: [[NT-07.07]]
- Without overflow: [[NT-07.08]]

Learn [[NT-07.08]] first. Every program for large numbers needs it, and it takes ten minutes.

## Use this when

- **The numbers have 13 to 19 digits,** and trial division is too slow.
- **A power, a root or an order modulo a prime** is asked for.
- **A sum runs to 10^10 or more** and contains divisors, rounding or remainders.
- **An intelligent brute force is right but the remainders dominate** the running time.

**Not this article:**

- Sieves and factoring up to 10^7: [[NT-02]].
- Euclid, inverses, φ and the Chinese remainder theorem: [[NT-04]] and [[NT-05]].
- Möbius inversion, Dirichlet convolution and discrete logarithms: [[NT-06]].

## When you're stuck on a problem like this

Work through these in order and stop at the first one that gives a next step.

1. **Look at the sizes.** They nearly decide the method. See the table below.
2. **Factor what is given.** `n`, `p − 1`, differences of the inputs. Many statements become clear when the factors are on the table.
3. **Is the modulus prime?** Then use a primitive root in your thoughts: products become sums, powers become multiples.
4. **Write a table for small moduli.** Which remainders occur? How often? Patterns by `p mod 4` or `gcd(k, p − 1)` show themselves quickly.
5. **Does the sum contain `⌊n/d⌋`?** Group equal values.
6. **Does it contain `⌊(a·i + b)/m⌋` or a remainder?** Floor sum.
7. **Can the sum be related to an easier one** by a sum over divisors? Then Du's sieve.
8. **Results wrong only for large inputs?** Look for an overflow before you doubt the theory.

## Cheat card

| Task | Method | Size |
|---|---|---|
| prime up to 10^7, many numbers | sieve | memory decides |
| prime up to 10^18 | Miller–Rabin, 12 fixed bases | 10^5 numbers and more |
| factors up to 10^18 | Pollard's rho | about `n^(1/4)` rounds |
| order of `a` | start with `p − 1`, divide out primes | factors needed |
| `x^k = a` | logarithm to a primitive root | `√p` |
| `x² = a` | Euler's test, Tonelli–Shanks | `log² p` |
| `Σ φ`, `Σ μ` up to `n` | Du's sieve | `n^(2/3)` |
| number of primes up to `n` | Lucy | `n^(3/4)/log n` |
| `Σ ⌊(a·i+b)/m⌋` | cut off and turn | `log m` |
| `a·b mod m` for large `m` | `__int128` | — |

**Numbers to remember**

| Fact | Value |
|---|---|
| most divisors up to 10^9 | 1,344 |
| most divisors up to 10^18 | 103,680 |
| average distance of primes near 10^18 | 41 |
| primes up to 10^6 | 78,498 |
| primitive root of 998244353 | 3 |
| smallest Carmichael number | 561 |
| `√(2^64)` | about 4.29·10^9 |

**The mistakes that cost the most time**

1. `a * b % m` without 128 bits.
2. Exponents reduced modulo `p` in place of `p − 1`.
3. Special cases: 0, 1, 2, even numbers, squares of primes.
4. Pollard's rho started on a prime number.
5. `gcd(k, p − 1)` ignored: too few or too many solutions.
6. A slow map in the inner loop of a method that is meant for 10^11.

**Before you submit.** Compare with a simple loop for all inputs up to 1,000 and all primes up to 100. Then run the largest input and check two things: the time, and a self-test of the result. For factors: is their product `n`, and is each prime? For roots: is `x²` really `a`? Such a self-test costs one line and finds overflow at once.

**What to keep in your template.** Five functions cover nearly the whole topic: `mulmod` with 128 bits, `powmod`, `isPrime`, `factorise` and `floorSum`. Together they have about 60 lines. Test them once, thoroughly, with the self-tests above, and store the tests beside them. Primitive roots, Tonelli–Shanks and Du's sieve are short enough to be written when needed, if you know the idea.

**An example of the whole process.** "For a prime `p ≤ 10^18` and a number `k ≤ 10^9`: how many different values does `x^k` take modulo `p`?" Table for `p = 7`: `k = 1` gives 7 values, `k = 2` gives 4, `k = 3` gives 3, `k = 6` gives 2. Without the 0: 6, 3, 2, 1. That is `6/k` for divisors `k` of 6. For `k = 4`: 3 values besides 0, like `k = 2`. So `gcd(k, p − 1)` counts. With a primitive root it is clear: `x^k` has the step count `k·y`, and the multiples of `k` modulo `p − 1` are the multiples of the gcd. The answer: `(p − 1)/gcd(k, p − 1) + 1`. No factoring, no power, one line. The table showed the way, and the primitive root gave the reason.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded.

**Run your code locally.** Open `learn/work/NT-07/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · The forged coins

For each of `q` numbers say whether it is prime.

The first line holds `q`, then the numbers, up to about `10^12`.

**Sample input**

```input
4
2
15
41
561

```

**Sample output**

```output
YES
NO
YES
NO
```

<details class="spoiler">
<summary>Hint for 01</summary>

Deterministic Miller–Rabin.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
3
2047
3215031751
97

```

```output
NO
NO
YES
```

**Test 2** — An edge case

```input
4
1
0
3
999999999989

```

```output
NO
NO
YES
YES
```

**Test 3** — A random case

```input
5
2047
45
28
1373653
2047

```

```output
NO
NO
NO
NO
NO
```

**Test 4** — A larger case

```input
5
1373653
25326001
101
7919
37

```

```output
NO
NO
YES
YES
YES
```

**Test 5** — Another large case

```input
5
2047
2047
2047
2047
41

```

```output
NO
NO
NO
NO
YES
```

</details>

<details class="spoiler">
<summary>Task 02 · The lost walker</summary>

#### 02 · The lost walker

Print how many prime factors `n` has, with multiplicity, then the factors in increasing order.

One integer, up to about `10^12`.

**Sample input**

```input
12

```

**Sample output**

```output
3
2 2 3
```

<details class="spoiler">
<summary>Hint for 02</summary>

Pollard's rho with a primality test.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
97

```

```output
1
97
```

**Test 2** — An edge case

```input
1024

```

```output
10
2 2 2 2 2 2 2 2 2 2
```

**Test 3** — A random case

```input
24316088078

```

```output
5
2 31 137 149 19213
```

**Test 4** — A larger case

```input
8051

```

```output
2
83 97
```

**Test 5** — Another large case

```input
999962000357

```

```output
2
999979 999983
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · The clock hand</summary>

#### 03 · The clock hand

Print the smallest primitive root modulo the prime `p`.

One prime.

**Sample input**

```input
7

```

**Sample output**

```output
3
```

<details class="spoiler">
<summary>Hint for 03</summary>

Test against the prime factors of `p - 1`.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
2

```

```output
1
```

**Test 2** — An edge case

```input
41

```

```output
6
```

**Test 3** — A random case

```input
3

```

```output
2
```

**Test 4** — A larger case

```input
191

```

```output
19
```

**Test 5** — Another large case

```input
2999

```

```output
17
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · The locksmith</summary>

#### 04 · The locksmith

Print the smaller `x` with `x² = a (mod p)`, or -1.

Two integers `a p`, `p` prime.

**Sample input**

```input
2 7

```

**Sample output**

```output
3
```

<details class="spoiler">
<summary>Hint for 04</summary>

Euler test, then Tonelli–Shanks.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A second small case

```input
3 7

```

```output
-1
```

**Test 2** — An edge case

```input
0 5

```

```output
0
```

**Test 3** — A random case

```input
2 17

```

```output
6
```

**Test 4** — A larger case

```input
2 12289

```

```output
3100
```

**Test 5** — Another large case

```input
4 257

```

```output
2
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · The staircase</summary>

#### 05 · The staircase

Print the sum of `floor((a i + b) / m)` for `i` from 0 to `n - 1`.

Four integers `n m a b`.

**Sample input**

```input
4 10 6 3

```

**Sample output**

```output
3
```

<details class="spoiler">
<summary>Hint for 05</summary>

Remove whole parts, then swap the axes.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — A second small case

```input
1 1 5 7

```

```output
7
```

**Test 2** — An edge case

```input
5 3 7 2

```

```output
25
```

**Test 3** — A random case

```input
53 38 42 13

```

```output
1514
```

**Test 4** — A larger case

```input
60 7 100 99

```

```output
26109
```

**Test 5** — Another large case

```input
24 19 69 39

```

```output
1040
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · The census</summary>

#### 06 · The census

Print the sum of `phi(1..n)`.

Two integers: `n` and a suggested sieve limit.

**Sample input**

```input
6 2

```

**Sample output**

```output
12
```

<details class="spoiler">
<summary>Hint for 06</summary>

Du's sieve.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — A second small case

```input
10 1

```

```output
32
```

**Test 2** — An edge case

```input
2 5

```

```output
2
```

**Test 3** — A random case

```input
1864 36

```

```output
1056374
```

**Test 4** — A larger case

```input
3000 10

```

```output
2736188
```

**Test 5** — Another large case

```input
896 17

```

```output
244270
```

</details>

</details>

### Where to return if you get stuck

- Task 01: the chain in [[NT-07.01]].
- Task 02: the cycle in [[NT-07.02]].
- Task 03: the order test in [[NT-07.03]].
- Task 04: the loop in [[NT-07.04]].
- Task 05: the swap in [[NT-07.06]].
- Task 06: the blocks in [[NT-07.05]].
