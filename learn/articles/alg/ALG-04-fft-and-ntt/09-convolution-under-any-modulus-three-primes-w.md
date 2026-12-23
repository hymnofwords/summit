---
id: ALG-04.09
title: "Convolution under any modulus: three primes, or splitting"
level: L7
hard: false
prereqs: [ALG-04.08]
cues: ["any modulus convolution", "three primes CRT", "Garner algorithm", "10^9+7", "MTT"]
---

> [!story] The three witnesses
> Three witnesses saw a long serial number. The first remembers only its remainder modulo 3, the second modulo 5, the third modulo 7. None of them can name the number. Together they can: exactly one number below 105 fits all three memories.
>
> We are in the same position. A statement asks for a convolution modulo `10^9 + 7`. No transform works for that modulus ([[ALG-04.05]]). But we can find each true coefficient modulo three *other* primes, put the memories together, and then take the remainder that the statement wants.

### The picture: three memories, one number

> [!picture] Remainders that pin a number down
> Each exact calculation is small. Together they carry enough information.
>
> | At the inquiry | In the program |
> |---|---|
> | the serial number | the true coefficient, before any modulus |
> | a witness | a transform modulo one prime |
> | the memory | the coefficient modulo that prime |
> | putting the memories together | the Chinese remainder theorem |
> | "the number has at most 26 digits" | the bound on the true coefficient |
> | the final report | the coefficient modulo `m` |

![Three primes with a product of about 7.4 · 10^26 cover every possible coefficient](img/anymod.svg)

### The idea in plain words

Forget the modulus `m` for a moment. The true coefficients are ordinary integers, and we know how large they can get. Take NTT primes whose product is larger than that. Convolve once modulo each prime, which is exact. The Chinese remainder theorem then gives the true integer, and only at the very end do we reduce it modulo `m`.

### A tiny example by hand

{{trace: ALG-04/anymod.trace.md}}

Rebuild the number step by step, one prime at a time:

1. **Modulo 3.** Start with `x = 2`.
2. **Add the 5.** The candidates `2, 5, 8, 11, 14` all have remainder 2 modulo 3. We need `2 + 3t ≡ 3 (mod 5)`, so `3t ≡ 1`. As `3·2 = 6 ≡ 1`, `t = 2` and `x = 2 + 3·2 = 8`.
3. **Add the 7.** The candidates are now `8 + 15s`. We need `8 + 15s ≡ 2 (mod 7)`. Since `15 ≡ 1` and `8 ≡ 1`, this is `1 + s ≡ 2`, so `s = 1` and `x = 23`.

Check: `23 = 7·3 + 2 = 4·5 + 3 = 3·7 + 2`. ✓

> [!pause] Predict first
> If the true number had been 128, what would this method return?
>
> <details class="answer">
> <summary>Answer</summary>
>
> 23, because `128 = 23 + 105` has the same three remainders. The method is right only when the number is known to be below the product of the moduli.
>
> </details>

This way of building the answer is called **Garner's method**. At every step the number found so far is exact modulo the product of the primes used, and the next step adds a multiple of that product.

### The precise version

Let the inputs have length at most `N` and values from 0 to `m − 1`. Each true coefficient `c` satisfies `0 ≤ c ≤ N·(m − 1)²`.

1. Choose `p1 = 998244353`, `p2 = 985661441` and `p3 = 754974721`, with the roots 3, 3 and 11.
2. Check the bound: `N·(m − 1)² < p1·p2·p3 ≈ 7.43·10^26`.
3. Convolve modulo each prime. This gives `r1`, `r2` and `r3` for each position.
4. `t = (r2 − r1)·p1^(−1) mod p2`, and `x12 = r1 + p1·t`. Now `x12 = c mod p1·p2`.
5. `s = (r3 − x12)·(p1·p2)^(−1) mod p3`, and `c = x12 + p1·p2·s`.
6. Output `c mod m`.

{{code: ALG-04/anymod.teach.cpp region=solve}}

Now look at the sizes in the last lines. `x12` is below `p1·p2 ≈ 9.8·10^17` and fits into `long long`. The product `p1·p2·s` can reach `7.4·10^26` and does **not** fit. That is why the code uses `__int128` there. If your compiler has no 128-bit type, reduce first: `c mod m = (x12 mod m + (p1·p2 mod m)·s mod m) mod m`. With `m ≤ 10^9 + 7`, each of these products stays below `10^18`.

### One coefficient in real numbers

Take the coefficient `c = 123456789012345678901`, which is about `1.2·10^20`. A program computed:

| quantity | value |
|---|---:|
| `r1 = c mod p1` | 271,333,092 |
| `r2 = c mod p2` | 219,243,791 |
| `r3 = c mod p3` | 493,229,274 |
| `t` | 466,236,628 |
| `x12` | 465,418,081,334,094,776 |
| `s` | 125 |
| `c mod (10^9 + 7)` | 148,161,865 |

If we stopped after two primes and reduced `x12`, we would get 76,168,230. That is wrong, because this `c` is larger than `p1·p2`. The value `s = 125` counts how many times `p1·p2` was missing.

### Why it works

**In one breath.** Two numbers with the same three remainders differ by a multiple of the product, and the range has no room for two such numbers.

**In more detail.** Suppose `c` and `c'` agree modulo `p1`, `p2` and `p3`. Then `c − c'` is divisible by each prime, and so by their product `P`, because the primes are different. If both lie between 0 and `P − 1`, their difference is smaller than `P` in absolute value. The only multiple of `P` in that range is 0, so `c = c'`.

Garner's method constructs a number in this range with the right remainders. After step 4, `x12 ≡ r1 (mod p1)`, since `p1·t` vanishes, and `x12 ≡ r1 + (r2 − r1) = r2 (mod p2)`. Step 5 works in the same way and changes nothing modulo `p1` or `p2`. Since `s ≤ p3 − 1`, the result is at most `P − 1`. So it is `c`.

**Check on the tiny example.** `s ≤ 6` and `x12 = 8 ≤ 14`, so the result is at most `14 + 15·6 = 104`. ✓

### How many primes do you need?

Compute the bound before you write code:

| largest possible coefficient | what is enough |
|---|---|
| below `9.9·10^8` | one prime |
| below `9.8·10^17` | two primes |
| below `7.4·10^26` | three primes |

For `N = 10^5` and `m = 10^9 + 7` the bound is `10^23`: three primes are needed. If the modulus is 1,000 and `N = 10^5`, the bound is `10^11`, and two suffice. If all values are 0 or 1 and `N = 10^6`, one prime gives the exact count.

> [!pause] Quick check
> Values up to `10^6` with `N = 2·10^5`. How many primes?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The bound is `2·10^5 · 10^12 = 2·10^17`, below `9.8·10^17`. Two primes are enough.
>
> </details>

### The other way: splitting for a floating-point FFT

Write each value as `a = a1·2^15 + a0`, with both parts below `2^15`. The product becomes

`a1b1·2^30 + (a1b0 + a0b1)·2^15 + a0b0`.

Each of these sums is at most `2·N·2^30`. For `N = 10^5` that is `2.1·10^14`, which a `double` FFT with accurate roots can handle ([[ALG-04.04]]). Round each sum, reduce it modulo `m`, and combine.

Transform `a0, a1, b0, b1` once each, form the three sums in transformed form, and transform back three times. That makes seven transforms, and packing two real lists into one complex list reduces it further ([[ALG-04.10]]).

**Which one should you choose?** Three primes are exact and need no error estimate: nine transforms on integers. Splitting is often faster but relies on rounding. If time allows, choose the exact one.

### What it costs

Nine NTTs of size at least `2N`, and `O(N)` for the reconstruction. That is about three times one NTT product. Compute the inverses once, before the loop: calling `power` for each coefficient would add about 60 multiplications each time.

### Example problem E1: any modulus

> **Problem.** Given two polynomials and a modulus `m`, print their product modulo `m`.
>
> Limits in the local tests: up to 20 coefficients, `m` up to `10^9 + 7`.
>
> Example: `[1, 2]` and `[3, 1]` modulo 5 give `3 2 2`.

**From first reading to a plan.** The modulus is part of the input, so it may be composite or anything else. That rules out one NTT. The method above uses `m` only in the last line, so it does not care.

**Testing.** The comparison is a double loop modulo `m`. The important case has all values equal to `m − 1` with the largest `m`, because it produces the largest coefficients. Small random values would never need the third prime.

{{code: ALG-04/anymod.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the witnesses differ
> Real witnesses make small mistakes. These do not, but they have a blind spot.
>
> | The picture suggests | What is true |
> |---|---|
> | a third witness only confirms the first two | it adds information; without it large numbers come out wrong |
> | any three numbers will do | the moduli must have no common factor |
> | a wrong total would look odd | a wrong result looks like any other remainder |
> | one conversation settles everything | the reconstruction runs once for every coefficient |

### Mistakes and misconceptions

> [!watch] Convolving modulo the prime after reducing modulo `m` twice
> The method needs the **integer** product of the reduced inputs. Reduce the inputs modulo `m` once, at the start. Do not reduce `r1`, `r2` or `r3` modulo `m`: they are remainders for a different modulus.

> [!watch] Using two primes because the final answer is small
> The final answer is below `m`, but the coefficient before the reduction is up to `10^23`. In the example above two primes gave 76,168,230 instead of 148,161,865.

> [!watch] Overflow in `p1 * p2 * s`
> In 64 bits the product wraps, and the output is wrong only for coefficients above `p1·p2`. All small tests have `s = 0` and pass. Test with values near `m − 1`.

> [!watch] A negative difference in Garner's method
> `r2 − r1` can be negative. In C++, `(r2 − r1) % p2` keeps the minus sign, and `t` becomes negative. Note that `r1` can also be larger than `p2`, since `p1 > p2`. Adding `p2` once is enough here, because `p1 < 2·p2`. After reordering the primes, check this again.

> [!watch] Using the root 3 for all three primes
> 3 is not a primitive root modulo `754974721`: `3^((p−1)/2) = 1`. Its transforms are wrong for the largest sizes. The root is 11.

> [!watch] Leaving inputs larger than the prime
> Values up to `10^9 + 6` are larger than all three primes. Without `% p` first, `u + v` inside the butterfly can overflow 32 bits.

> [!watch] Choosing moduli with a common factor
> With the moduli 4 and 6, the numbers 1 and 13 have the same remainders. The guarantee ends at the least common multiple, 12, and not at 24.

### Check yourself

**1. Compute by hand.** Find the number below 35 with remainder 4 modulo 5 and 1 modulo 7.

<details class="answer">
<summary>Answer</summary>

29. Start with 4 and solve `4 + 5t ≡ 1 (mod 7)`, so `5t ≡ −3 ≡ 4`. The inverse of 5 is 3, so `t = 12 mod 7 = 5` and `x = 4 + 25 = 29`.

</details>

**2. Predict.** For small inputs, what is `s`?

<details class="answer">
<summary>Answer</summary>

0. If `c` is below `p1·p2`, then `x12 = c` already, and nothing has to be added.

</details>

**3. True or false.** The method works only if `m` is prime.

<details class="answer">
<summary>Answer</summary>

False. The modulus `m` is used only in the final reduction, so any `m` works if the bound holds.

</details>

**4. Find the bug.** The program is right for `N = 10` and wrong for `N = 10^5`, with the same range of values. It uses two primes.

<details class="answer">
<summary>Answer</summary>

The bound grows with `N`: values up to `10^9` need about `10^19` for `N = 10`, which already fails for large values. With random values the small case passes by luck of small sums. Compute the bound and use three primes.

</details>

**5. What changes if.** `m = 2^32`?

<details class="answer">
<summary>Answer</summary>

The bound is `N·2^64 ≈ 1.8·10^24` for `N = 10^5`, below `7.4·10^26`. The same code works, but `m` no longer fits into `int`. The inputs and the outputs need unsigned or 64-bit types.

</details>

**6. Explain it back.** Why is it allowed to reduce modulo `m` at the end and not before?

<details class="answer">
<summary>Answer</summary>

Because `c` is found as a true integer first. The remainders modulo `p1` and `m` have no connection, so reducing in between would destroy the information that the reconstruction uses.

</details>

### Change one thing

You need the exact product of two **integers** with 100,000 decimal digits each. Predict how to use a convolution.

Treat the digits as coefficients. With one digit per entry, a coefficient is at most `10^5 · 81 = 8.1·10^6`, and one prime is enough. Then propagate carries from the lowest digit. Skiena describes the same reduction [[book:ADM:179|(p. 163 printed)]], and Arndt shows the carry step on `82 · 34` [[book:ARN:570|(p. 558 printed)]].

### Quick recap

- Bound the true coefficient: `N·(m − 1)²`.
- Pick enough NTT primes that their product exceeds it.
- Garner adds one prime at a time; the last sum needs 128 bits.
- Reduce modulo `m` only at the end.
- Splitting with a floating-point FFT is the faster, less exact alternative.
