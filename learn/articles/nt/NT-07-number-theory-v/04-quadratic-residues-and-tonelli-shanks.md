---
id: NT-07.04
title: "Quadratic residues and Tonelli–Shanks"
level: L7
hard: false
prereqs: [NT-07.03]
cues: ["quadratic residue", "square root modulo prime", "Tonelli-Shanks", "Euler criterion", "Legendre symbol"]
---

> [!story] The square stamp
> A machine takes a number from 0 to 6, squares it and stamps the remainder modulo 7 on a card. Some cards never appear, however often you use the machine: 3, 5 and 6. And 2 appears twice, from 3 and from 4.
>
> Now somebody gives you a card and asks: is it from the machine, and which number was put in? For `p = 7` you look it up. For `p ≈ 10^18` there is no table. The first question can be answered with a single power. The second one takes a small, beautiful procedure.

### The picture: two halves of the dial

> [!picture] Even and odd steps
> Take the clock from [[NT-07.03]]. Squaring doubles the number of steps. So the squares are exactly the numbers with an even step count.
>
> | At the machine | In the mathematics |
> |---|---|
> | a card that can appear | a **quadratic residue** |
> | a card that never appears | a non-residue |
> | the two numbers behind a card | `r` and `p − r` |
> | testing the card | `a^((p−1)/2)` is 1 or −1 |
> | finding the number | the method of Tonelli and Shanks |

![At most s rounds, where p − 1 = q·2^s](img/tonelli.svg)

### The idea in plain words

First a guess that is **almost** a root: `r = a^((q+1)/2)`, where `q` is the odd part of `p − 1`. Its square is `a·t` with an error factor `t = a^q`. The error has a special form: squared often enough, it becomes 1. Each round multiplies `r` with a suitable correction so that the error needs fewer squarings to become 1. When it is 1, `r² = a`.

### A tiny example by hand

{{trace: NT-07/tonelli.trace.md}}

The squares are 0, 1, 2, 4. For `a = 2`: `2^3 = 8 = 1`, so it is a square. `p − 1 = 6 = 3·2`, so `q = 3`, and `r = 2^((3+1)/2) = 2² = 4`. `4² = 16 = 2` ✓. Here no correction is needed.

> [!pause] Predict first
> Is 5 a square modulo 7? Use the power test.
>
> <details class="answer">
> <summary>Answer</summary>
>
> `5³ = 125 = 6 = −1`. No.
>
> </details>

Every square except 0 appears twice in the table, because `x` and `7 − x` have the same square. So only half of the six non-zero numbers can be squares. The power test sorts them: the third power is 1 for 1, 2 and 4, and it is 6, which means −1, for 3, 5 and 6.

### The precise version

Let `p` be an odd prime and `a ≠ 0` modulo `p`.

**Euler's test:** `a^((p−1)/2) = 1` if `a` is a square, and `−1` otherwise. This value is called the **Legendre symbol** `(a/p)`.

**The root for `p = 3` modulo 4:** `r = a^((p+1)/4)`.

**The root in general (Tonelli–Shanks):** let `p − 1 = q·2^s` with `q` odd.

1. Find any non-residue `z`.
2. Set `m = s`, `c = z^q`, `t = a^q`, `r = a^((q+1)/2)`.
3. As long as `t ≠ 1`: find the smallest `i` with `t^(2^i) = 1`. Let `b = c^(2^(m−i−1))`. Replace `r` by `r·b`, `c` by `b²`, `t` by `t·b²`, `m` by `i`.

{{code: NT-07/tonelli.teach.cpp region=solve}}

### Why it works

**Euler's test.** Write `a = g^b`. `g^((p−1)/2)` is −1, because its square is 1 and it is not 1. So `a^((p−1)/2) = (−1)^b`. That is 1 exactly for even `b`, and then `g^(b/2)` is a root. For odd `b` there is no root, since each square has an even step count (`p − 1` is even, so going round does not change the parity).

**At the start:** `r² = a^(q+1) = a·t`.

**In each round** two statements stay true: `r² = a·t`, and `c` has the order `2^m`. The error `t` has the order `2^i` with `i < m`, because `a` is a square. The number `b² = c^(2^(m−i))` also has the order `2^i`. Among the powers of `c`, there is exactly one element of order 2, namely −1. Both `t^(2^(i−1))` and `(b²)^(2^(i−1))` are −1. So their product is 1, and `t·b²` has a **smaller** order. So `i` becomes smaller in each round, and after at most `s` rounds `t = 1`.

**In one breath.** Each round halves the order of the error, until it disappears.

**A larger example:** `a = 13`, `p = 17`. `16 = 1·2^4`, so `q = 1`, `s = 4`. The non-residue `z = 3`. Start: `c = 3`, `t = 13`, `r = 13`.

| round | `t` | `i` | `b` | new `r` | new `t` |
|:---:|:---:|:---:|:---:|:---:|:---:|
| 1 | 13 | 2 | `3² = 9` | `13·9 = 15` | `13·13 = 16` |
| 2 | 16 | 1 | 13 | `15·13 = 8` | `16·16 = 1` |

`8² = 64 = 13` modulo 17. ✓ The other root is 9.

### What it costs

The powers cost `O(log p)`. In the loop at most `s` rounds with at most `s` squarings each: `O(s²)`. For most primes `s` is 1 or 2. For `998244353`, `s = 23`. Finding a non-residue: half of all numbers are non-residues, so two attempts on average.

### Example problem E1: the smaller root

> **Problem.** Given `a` and a prime `p`, print the smaller `x` with `x² = a` modulo `p`, or −1.
>
> Limits in the local tests: small primes, among them 257 and 12289 with large `s`.
>
> Example: `a = 2, p = 7` gives 3; `a = 0` gives 0.

**From first reading to a plan.** For `p ≤ 10^6` try all `x`. For large `p` first test whether a root exists at all.

**Testing.** Comparison with trying all `x`. Primes with a large `s` are important. With `p = 3` modulo 4 the loop is never entered, so mistakes stay hidden.

{{code: NT-07/tonelli.contest.cpp region=snippet}}

### Quadratic equations

`a·x² + b·x + c = 0` modulo `p` with `a ≠ 0`: as at school, `x = (−b ± √D)/(2a)` with `D = b² − 4ac`. The division is a multiplication by the inverse. Number of solutions: 2 if `D` is a square, 1 if `D = 0`, otherwise 0. For `p = 2` try both values.

**Counting.** There are `(p − 1)/2` nonzero squares. The number of solutions of `x² = a` is `1 + (a/p)`. With such expressions, one can add up over all `a`, for example to count the points of a curve.

### Reciprocity: is a small number a square modulo a large one?

There is a surprising law by Gauss. For two different odd primes `p` and `q`: `(p/q)` and `(q/p)` are **equal**, except when both have the remainder 3 modulo 4. Then they are opposite.

In addition: `(−1/p) = 1` exactly for `p = 1` modulo 4. `(2/p) = 1` exactly for `p = 1` or `7` modulo 8.

**Example.** Is 5 a square modulo 11? `(5/11) = (11/5) = (1/5) = 1`. Yes: `4² = 16 = 5`. ✓

**What it is good for.** It answers "for which primes `p` is 5 a square?": exactly for `p = 1` or `4` modulo 5. Then `√5` exists modulo `p`, and the closed formula for Fibonacci numbers can be used there. For `10^9 + 7`, `p mod 5 = 2`: it does not work. For `10^9 + 9`, `p mod 5 = 4`: it works.

**The Jacobi symbol** extends this to odd composite numbers below: `(a/n)` is the product of the Legendre symbols over the prime factors of `n`. The same rules hold for it, so it can be computed like a gcd, **without** factoring. For prime `n` this is another way to compute `(a/p)`. For composite `n` note: `(a/n) = −1` proves that `a` is not a square. But `(a/n) = 1` proves nothing: two factors −1 cancel. Example: `(2/15) = (2/3)·(2/5) = (−1)(−1) = 1`, and 2 is not a square modulo 15. Deciding this without the factors is considered hard, and cryptographic methods rely on it.

> [!pause] Quick check
> Is −1 a square modulo 13? If yes, find a root.
>
> <details class="answer">
> <summary>Answer</summary>
>
> `13 = 1` modulo 4, so yes. `5² = 25 = −1`.
>
> </details>

**The Jacobi symbol by hand.** Is 30 a square modulo the prime 97?

1. Take out the 2: `(30/97) = (2/97)·(15/97)`. As `97 = 1` modulo 8, `(2/97) = 1`.
2. Turn round: `97 = 1` modulo 4, so `(15/97) = (97/15) = (7/15)`.
3. Turn round again: 7 and 15 both have the remainder 3 modulo 4, so the sign changes: `(7/15) = −(15/7) = −(1/7) = −1`.

So 30 is not a square modulo 97. The steps are those of Euclid's algorithm plus a few signs, and 15 did not have to be factored.

### Roots modulo prime powers and composite numbers

From a root `r` modulo `p` you get one modulo `p²`: look for `r + k·p` with `(r + kp)² = a` modulo `p²`. The term `k²p²` disappears, and a linear equation for `k` remains. This step (Hensel's lemma) can be repeated. For a composite modulus, solve for each prime power and combine with the Chinese remainder theorem ([[NT-05.01]]). With `k` different odd prime factors there are up to `2^k` roots. That is why finding roots modulo `n` is as hard as factoring `n`: from two roots `r` and `r'` with `r' ≠ ±r`, `gcd(r − r', n)` is a proper factor.

### Where the picture breaks

> [!picture] Where the machine differs
> Modulo a prime there are zero, one or two roots. The word "root" does not mean a positive number here.
>
> | The picture suggests | What is true |
> |---|---|
> | the root is smaller than the number | it can be anywhere: `√2 = 3` or `4` modulo 7 |
> | negative numbers have no roots | −1 is a square for half of all primes |
> | the smaller root is the "positive" one | neither has a sign; statements name the smaller for uniqueness |
> | the method finds the root of anything | for non-residues the loop would not end; test first |

### Mistakes and misconceptions

> [!watch] Leaving out Euler's test
> For a non-residue, `t` has the full order `2^s`. Then `i = m`, and the exponent `m − i − 1` becomes −1. The program computes nonsense or never ends.

> [!watch] The formula `(p+1)/4` for all primes
> For `p = 13` that would be `14/4`, no whole number. With integer division, `3^3 = 27 = 1`, but `1² ≠ 3`.

> [!watch] Comparing with -1
> The power function returns a number from 0 to `p - 1`. For the non-square 3 modulo 7 it gives 6, never -1. The test `== -1` is always false, and every number passes as a square. Compare with `p - 1`.

> [!watch] Forgetting `a = 0` and `p = 2`
> 0 is a square but fails Euler's test (`0 ≠ 1`). For `p = 2`, `(p − 1)/2 = 0`.

> [!watch] Products above 64 bits
> For `p` near 10^18 two remainders have a product near 10^36. In 64 bits it wraps round, the loop for the order never reaches 1, and the program hangs. Compute **all** products with `__int128`, those in the correction as well.

> [!watch] Giving only one root
> Modulo 7, 2 has the roots 4 and 3. If the task asks for the smallest, 4 is wrong. If it asks for all solutions of an equation, half of them are missing. The second root is `p - r`. Only for `a = 0` are the two equal.

> [!watch] Trusting the Jacobi symbol 1
> Modulo 15, the symbol of 2 is `(-1) · (-1) = 1`. Still 2 is no square modulo 15, since it is none modulo 3. Only for a prime below does the value 1 mean "square". For a composite number test each prime factor.

### Check yourself

**1. Compute by hand.** Which numbers are squares modulo 11?

<details class="answer">
<summary>Answer</summary>

0, 1, 3, 4, 5, 9: the squares of 0 to 5, reduced modulo 11.

</details>

**2. Compute by hand.** A root of 3 modulo 11 with the short formula.

<details class="answer">
<summary>Answer</summary>

`3^((11+1)/4) = 3³ = 27 = 5`. `25 = 3` ✓.

</details>

**3. Predict.** How many solutions has `x² + x + 1 = 0` modulo 7?

<details class="answer">
<summary>Answer</summary>

`D = 1 − 4 = −3 = 4`, a square: 2 solutions. `x = (−1 ± 2)/2`: 4 and 2.

</details>

**4. True or false.** The product of two non-residues is a residue.

<details class="answer">
<summary>Answer</summary>

True. Odd plus odd step counts give an even one.

</details>

**5. Find the bug.** The search for a non-residue starts with `z = 1`.

<details class="answer">
<summary>Answer</summary>

That does no harm but costs a step: 1 is always a square. An error would be to take a random `z` without testing it.

</details>

**6. What changes if.** you need cube roots?

<details class="answer">
<summary>Answer</summary>

If 3 does not divide `p − 1`, there is exactly one: `a^(k')` with `3k' = 1` modulo `p − 1`. Otherwise use the discrete root from [[NT-07.03]] or a similar procedure with order `3^s`.

</details>

**7. Explain it back.** What does the variable `t` measure?

<details class="answer">
<summary>Answer</summary>

The error: `r² = a·t`. As soon as `t = 1`, `r` is a root.

</details>

### Change one thing

The modulus is `p = 1,000,000,007` and you need the roots of 10^5 numbers. Predict the fastest way.

`p mod 4 = 3`. So one power per number: `a^((p+1)/4)`, and squaring the result shows whether it is a root at all. About 45 multiplications each: far under a second.

### Quick recap

- `a^((p−1)/2)`: 1 for squares, −1 for non-squares.
- `p = 3` modulo 4: root `a^((p+1)/4)`.
- Otherwise Tonelli–Shanks: keep `r² = a·t` and shrink the order of `t`.
- Quadratic equations: discriminant, root, inverse.
- Reciprocity and the Jacobi symbol answer "is it a square?" without powers.
