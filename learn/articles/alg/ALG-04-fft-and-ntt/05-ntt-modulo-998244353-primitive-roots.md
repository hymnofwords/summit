---
id: ALG-04.05
title: "NTT modulo 998244353 (primitive roots)"
level: L7
hard: false
prereqs: [ALG-04.04]
cues: ["NTT", "998244353", "primitive root", "number theoretic transform", "exact convolution modulo"]
---

> [!story] The clockmaker
> A clockmaker is tired of a hand that trembles. They replace the smooth dial with a gear wheel. The hand can now stand only on a tooth, and each position is exact. The wheel is chosen so that 8 equal steps bring the hand back to the start, just as eight turns of 45° did on the dial.
>
> Everything that needed "going round in `n` equal steps" still works, and nothing has to be rounded any more.

The **number theoretic transform** (NTT) is the FFT with the points on the circle replaced by whole numbers modulo a prime.

### The picture: a circle made of integers

> [!picture] Gears instead of a dial
> Repeated multiplication by a suitable number modulo a prime runs in a circle.
>
> | In the workshop | In the program |
> |---|---|
> | the teeth of the gear | the remainders `1, …, p − 1` |
> | one step of the hand | multiplying by `w` modulo `p` |
> | back at the start after `n` steps | `w^n = 1` |
> | the opposite position | `w^(n/2) = p − 1`, which acts as −1 |
> | choosing the gear | `w = g^((p−1)/n)` |

![The modulus 998244353 = 119 · 2^23 + 1 has circles of every length 2^k up to 2^23](img/ntt.svg)

### The idea in plain words

Look back at why the FFT worked. It never used that `w` lies in the plane. It used only two facts: `w` returns to 1 after exactly `n` steps, and half way round it equals −1. Modulo a suitable prime, there are integers with both properties. Put them in place of the complex roots, reduce modulo `p` after each operation, and the same butterflies give exact results.

### A tiny example by hand

Work modulo 17, with `w = 4`:

{{trace: ALG-04/ntt.trace.md}}

After four steps the powers repeat: `4^4 = 256 = 15·17 + 1`. Half way round, `4² = 16`, which is −1 modulo 17. So 4 plays the role that `i` played in [[ALG-04.02]].

Now compute `(1 + x)²`. Transform `[1, 1, 0, 0]` by evaluating `1 + x` at `1, 4, 16, 13`:

| point | 1 | 4 | 16 | 13 |
|---|:---:|:---:|:---:|:---:|
| `1 + x` mod 17 | 2 | 5 | 0 | 14 |
| squared mod 17 | 4 | 8 | 0 | 9 |

> [!pause] Predict first
> For the way back we need the inverse of `w = 4` and the inverse of `n = 4` modulo 17. What is it?
>
> <details class="answer">
> <summary>Answer</summary>
>
> 13, because `4 · 13 = 52 = 3·17 + 1`. Here both inverses are the same number, since `w` and `n` are both 4.
>
> </details>

Coefficient 0 is `(4 + 8 + 0 + 9)·13 = 21·13 = 273 = 1 mod 17`. Coefficient 1 uses the powers of 13, which are `1, 13, 16, 4`: `(4·1 + 8·13 + 0·16 + 9·4)·13 = 144·13 = 1872 = 2 mod 17`. The result starts `1, 2`, as `(1 + x)² = 1 + 2x + x²` says it should. ✓

### The precise version

A **primitive root** `g` modulo a prime `p` is a number whose powers `g^0, g^1, …, g^(p−2)` run through all of `1, …, p − 1`. Every prime has one ([[NT-06]] covers the theory).

If `n` divides `p − 1`, put `w = g^((p−1)/n)`. Then `w` returns to 1 after exactly `n` steps.

The FFT needs `n = 2^k`, so `p − 1` must be divisible by a large power of two. The standard choice is

`p = 998244353 = 119·2^23 + 1`, with `g = 3`.

So sizes up to `2^23 = 8,388,608` are possible. The inverse transform uses `w^(−1)` and multiplies by `n^(−1)`, both modulo `p`.

{{code: ALG-04/ntt.teach.cpp region=solve}}

Compare it with the floating-point version line by line:

1. The bit reversal is identical.
2. `power(g, (mod − 1) / len, mod)` replaces `polar`. It gives a root of order `len` for the round that builds blocks of size `len`.
3. The factor `z` is updated by repeated multiplication. With floating point that was dangerous. Here it is exact, so it is fine.
4. `(u − v + mod) % mod` keeps the difference non-negative, because `%` in C++ keeps the sign of the left operand.
5. `(ll)a[i] * b[i]` widens before multiplying. The product of two residues is just under `10^18`.

### Why it works

**In one breath.** The proof of the FFT used only "order `n`" and "half way is −1", and both hold modulo `p`.

**The order is exactly `n`.** The powers of `g` first return to 1 at exponent `p − 1`. Now `w^t = g^(t(p−1)/n)`. This is 1 only when `t(p − 1)/n` is a multiple of `p − 1`, which means when `t` is a multiple of `n`.

**Half way is −1.** Let `h = w^(n/2)`. Then `h² = w^n = 1`, so `(h − 1)(h + 1)` is divisible by `p`. As `p` is prime, it divides one of the factors: `h = 1` or `h = −1`. The first is impossible, since the order is `n` and not `n/2`. This gives the butterfly `u + v`, `u − v`.

**Sums round the circle vanish.** For `d` not a multiple of `n`, let `r = w^d ≠ 1`. Then `(r − 1)·Σ r^k = r^n − 1 = 0`. Since `r − 1` is not zero modulo `p`, it can be divided out, and the sum is 0. For `d` a multiple of `n`, the sum is `n`. That is all the inverse formula used in [[ALG-04.02]].

**Where primality matters.** We divided by `r − 1` and by `n`, and used that a product is zero only if a factor is. Modulo a composite number these steps can fail.

**Check on the tiny example.** `1 + 4 + 16 + 13 = 34 = 0 mod 17`. ✓

### What it costs

The number of steps is the same as for the FFT: `(n/2)·log2 n` butterflies per transform, three transforms per product. For size `2^20` that is about 31 million butterflies.

Each butterfly has one or two `%` operations on 64-bit numbers, and these dominate the time. The memory is 4 bytes per element instead of 16. That often makes up for the slower arithmetic.

### Example problem E1: an exact product modulo a prime

> **Problem.** Multiply two polynomials whose coefficients are residues modulo 998244353. Print the product modulo the same prime.
>
> Limits in the local tests: short lists, values from 0 to `p − 1`.
>
> Example: `[1, 2]` and `[3, 1]` give `3 7 2`.

**From first reading to a plan.** The modulus is the NTT prime, which is a strong hint. The values are up to `10^9`, so a floating-point FFT would fail badly ([[ALG-04.04]]). The answer is wanted modulo `p`, so losing the true size is no loss. Use the NTT directly.

**Testing.** The comparison is a double loop with a `%` after each product. The most useful edge case has every value equal to `p − 1`, which is −1. The product of two such lists of length 3 is `1 2 3 2 1`.

{{code: ALG-04/ntt.contest.cpp region=snippet}}

### Choosing and checking other primes

Two other primes are often used beside the first: `985661441 = 235·2^22 + 1` with root 3, and `754974721 = 45·2^24 + 1` with root 11. [[ALG-04.09]] combines all three.

To **check** a claimed root `g` for a prime `p`, factor `p − 1`. Then test that `g^((p−1)/q) ≠ 1` for every prime factor `q`. For `998244353`, `p − 1 = 2^23·7·17`. With `g = 3`, the exponent `(p−1)/2` gives `998244352 = −1`, and `(p−1)/7` gives `779057549`. Neither is 1. The factor 17 passes as well.

> [!pause] Quick check
> Can `10^9 + 7` be used for an NTT of size 8?
>
> <details class="answer">
> <summary>Answer</summary>
>
> No. `10^9 + 6 = 2 · 500000003` contains only one factor 2. Only sizes 1 and 2 have a suitable root.
>
> </details>

### Making it faster

The version above calls `power` once per round and multiplies `z` in the inner loop. Three common improvements are:

- **Store the roots** in a table once, as the floating-point version does. This removes one modular multiplication per butterfly.
- **Use unsigned 32-bit values and one conditional subtraction** in place of `%` for the additions.
- **Use Montgomery multiplication**, which replaces the division inside `%` by multiplications and shifts.

Apply them only when a measured time demands it. The simple version is the reference to test them against.

### Where the picture breaks

> [!picture] Where the gears differ from the dial
> The circle is real, but nearness on it means nothing.
>
> | The picture suggests | What is true |
> |---|---|
> | neighbouring positions are close | consecutive powers jump about: `1, 4, 16, 13` |
> | any prime gives a gear of any size | `n` must divide `p − 1` |
> | the hand shows the true size of a result | only the remainder is known |
> | a slightly wrong step gives a slightly wrong answer | one wrong digit makes every result meaningless |

### Mistakes and misconceptions

> [!watch] Letting a difference go negative
> With `u = 2` and `v = 5` modulo 17, `(u − v) % mod` is −3 in C++, not 14. The next product keeps the minus sign, and negative numbers appear in the output. Add `mod` before taking the remainder.

> [!watch] Asking for a size above `2^23`
> `(mod − 1)/len` is then rounded down and `w` does not have order `len`. The program runs and returns nonsense. Check the size, or use the exact splitting of a larger problem into smaller products.

> [!watch] Using the root 3 with another prime
> Modulo `754974721` the powers of 3 do not run through all remainders, and the usual root is 11. A wrong root can still work for some small sizes. Verify `w^(n/2) = p − 1` when you set up a new prime.

> [!watch] Forgetting the factor `n^(−1)`
> For the tiny example the output would be `[4, 8, 4, 0]`, which is `4·[1, 2, 1, 0]`. A constant factor equal to the size points to this step.

> [!watch] Dividing by `n` with `/`
> Values modulo `p` cannot be divided as integers: `21 / 4 = 5`, but `21·4^(−1) = 21·13 = 1 mod 17`. Multiply by the modular inverse.

> [!watch] Expecting the true value back
> The product of `[40000]` and `[40000]` is `1,600,000,000`. The program prints `601755647`, which is that number minus `p`. If the statement asks for the real value and it can exceed `p`, one prime is not enough.

> [!watch] Multiplying two `int` residues without a cast
> `a[i] * b[i]` overflows 32 bits long before the `%` is applied, and signed overflow is undefined behaviour. Convert one factor to `long long` first.

### Check yourself

**1. Compute by hand.** What is the order of 2 modulo 17?

<details class="answer">
<summary>Answer</summary>

8. The powers are `2, 4, 8, 16, 15, 13, 9, 1`. So 2 could serve for a transform of size 8, and its square, 4, for size 4.

</details>

**2. True or false.** The NTT has a small rounding error that can be ignored.

<details class="answer">
<summary>Answer</summary>

False. There is no rounding at all. Every value is an integer modulo `p`.

</details>

**3. Find the bug.** `ll w = power(g, len, mod);` is used for blocks of size `len`.

<details class="answer">
<summary>Answer</summary>

The exponent must be `(mod − 1)/len`. Taking `g^len` gives a number whose order has nothing to do with `len`.

</details>

**4. Predict.** What does a size-1 transform do?

<details class="answer">
<summary>Answer</summary>

Nothing. The loops do not run, and the inverse multiplies by `1^(−1) = 1`. Products of two single numbers use this case.

</details>

**5. What changes if.** the coefficients may be negative?

<details class="answer">
<summary>Answer</summary>

Add `p` to each negative input first. If the true answer lies between `−p/2` and `p/2`, results above `p/2` stand for negative numbers: subtract `p` from them.

</details>

**6. Explain it back.** Why is `998244353` a good modulus and `10^9 + 7` a bad one here?

<details class="answer">
<summary>Answer</summary>

The transform needs an element of order `2^k`, and orders divide `p − 1`. The first has `2^23` in `p − 1`, the second only a single factor 2.

</details>

**7. Estimate the cost.** How many modular multiplications does one product of size `2^19` need in the simple version?

<details class="answer">
<summary>Answer</summary>

Three transforms with `2^18·19 ≈ 5·10^6` butterflies each, and two multiplications per butterfly: about `3·10^7`. That is a fraction of a second.

</details>

### Change one thing

You must count pairs **exactly**, and a count can reach `10^12`. The NTT gives it only modulo `998244353`. Predict two ways to repair this.

Compute it modulo two primes and combine them: their product is about `9.8·10^17`, above `10^12`. Or use a floating-point FFT. The counts are sums of ones and small numbers, so `10^12` is below `2^53` and the rounding is safe.

### Quick recap

- The butterfly needs a `w` of order `n` with `w^(n/2) = −1`, nothing else.
- Modulo `998244353 = 119·2^23 + 1`, `w = 3^((p−1)/n)` works for every `n = 2^k ≤ 2^23`.
- Results are exact, but only modulo `p`.
- Add `mod` before `%` when subtracting, and widen before multiplying.
- Seeing `998244353` in a statement is a hint that a convolution may be intended.

Arndt lists suitable primes and explains how to find more [[book:ARN:547|(p. 535 printed)]].
