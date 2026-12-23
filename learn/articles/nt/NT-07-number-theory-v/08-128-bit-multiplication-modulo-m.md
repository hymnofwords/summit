---
id: NT-07.08
title: "128-bit multiplication modulo m"
level: L7
hard: false
prereqs: [NT-07.07]
cues: ["mulmod", "64-bit overflow", "__int128", "Russian peasant multiplication", "long double trick"]
---

> [!story] The narrow notepad
> A shop assistant multiplies two numbers with 18 digits. The result has 36 digits, but the notepad has room for only 19. Whatever goes over the edge is lost, and with it the remainder that was wanted in the end.
>
> This happens in every program that computes modulo a large number. The input fits, the result fits, but the product **in between** does not. And C++ says nothing. This short lesson collects the ways out.

### The picture: a wide pad or small steps

> [!picture] Two ways to avoid the edge
> Either take a pad that is twice as wide, or never write anything down that is larger than twice the modulus.
>
> | In the shop | In the program |
> |---|---|
> | the narrow pad | `unsigned long long`, 64 bits |
> | the wide pad | `unsigned __int128`, 128 bits |
> | the digits over the edge | lost: only the remainder modulo `2^64` stays |
> | doubling step by step | the loop over the bits of `b` |
> | always under the edge | `2m` must fit |

![Prefer the wide pad when it exists](img/mulmod.svg)

### The idea in plain words

`a·b` is the sum of some of the numbers `a, 2a, 4a, 8a, …`: those for which `b` has a one in binary. Each doubling and each addition can be reduced at once. So no intermediate value is larger than `2m`. That is the same idea as in fast powers, with addition in place of multiplication.

### A tiny example by hand

`5·6` modulo 7. `6 = 110` in binary, read from the right: 0, 1, 1.

{{trace: NT-07/mulmod.trace.md}}

The bits 1 and 2 are set: `3 + 6 = 9 = 2`. Check: `30 = 2` modulo 7. ✓

> [!pause] Predict first
> How many rounds does this loop need for `b ≈ 10^18`?
>
> <details class="answer">
> <summary>Answer</summary>
>
> 60, one per binary digit of `b`.
>
> </details>

### The precise version

**Way 1:** `(u128)a * b % m`. The conversion must stand **before** the multiplication.

**Way 2:** doubling, without a wide type, for `m < 2^63`.

{{code: NT-07/mulmod.teach.cpp region=solve}}

Why must the conversion come first? In `(u128)(a * b)` the product is computed in 64 bits, and the upper part is lost before the conversion happens. A wide box does not bring it back.

The second way works like a fast power, with additions instead of multiplications. Every sum stays below `2m`, so below `2^64`, and an unsigned 64-bit integer can hold it.

### Why it works

**Way 1.** A product of two numbers below `2^64` is below `2^128`. In `(u128)a * b`, the first factor is converted, and so the whole multiplication runs in 128 bits. In `(u128)(a * b)`, the damage has been done before.

**Way 2.** The invariant: `r + a·b` (with the present values) has the same remainder as the wanted product at any time. If `b` is odd, one `a` is moved into `r`. Then `a` is doubled and `b` is halved, so `a·b` stays the same. At the end `b = 0`, and `r` is the result.

**The limit.** `r` and `a` are below `m`. Their sum is below `2m`. It fits into 64 bits only if `m ≤ 2^63`.

**In one breath.** Whatever would not fit is replaced by many small steps that do.

**Check on the tiny example.** `(5, 6, 0)`, `(3, 3, 0)`, `(6, 1, 3)`, `(5, 0, 2)` for `(a, b, r)`: the result is 2. ✓

### What it costs

Way 1: one wide multiplication and one wide division, together about 9 ns in a local measurement with an 18-digit modulus that is only known at run time. Way 2: up to 64 rounds with two remainders each, 308 ns in the same test, so more than 30 times slower. For a primality test with way 2, that means some 10^5 rounds per number: acceptable for single numbers, too slow for rho.

### Example problem E1: the product

> **Problem.** Print `a·b mod m`, computed in both ways.
>
> Limits in the local tests: any 64-bit `a` and `b`, `m < 2^63`.
>
> Example: `5 6 7` gives `2 2`; `m = 1` gives `0 0`.

**From first reading to a plan.** Look at the limit for `m`. Up to about `3·10^9`, 64 bits without a sign are enough for the product. Above that you need this lesson.

**Testing.** The comparison goes bit by bit and avoids each overflow by comparing before adding. The largest values, `2^64 − 1`, are included.

{{code: NT-07/mulmod.contest.cpp region=snippet}}

### What really happens at the edge

Let `a = b = 10^18` and `m = 10^18 + 9`. The true product is `10^36`. As `a = −9` modulo `m`, the right remainder is `(−9)² = 81`.

In 64 bits, only `10^36 mod 2^64 = 12,919,594,847,110,692,864` remains. Its remainder modulo `m` is `919,594,847,110,692,756`. This number looks as reasonable as any other. It has the right size, and no error is reported. That is what makes this mistake so dangerous: you search the whole program for a wrong idea, but only one conversion is missing.

**How to find it.** Write a second function `safeMul` with the wide type, and compare both in the suspicious place with an `assert`. Or compile your test version with `-fsanitize=undefined`: it reports overflow of **signed** numbers with the line. Unsigned ones wrap round legally, so nothing is reported for them.

**How to see it in advance.** Write the largest possible value next to each product when you plan the program: "`10^18·10^18`, too large", "`10^9·10^9 = 10^18`, fits". Do it for sums, too: `10^5` values of `10^14` give `10^19`, which is above the signed limit of `9.2·10^18`.

### Which way for which modulus?

| Modulus | Product of two remainders | Use |
|---|---|---|
| up to `2^31` | below `2^62` | `long long` |
| up to `2^32` | below `2^64` | `unsigned long long` |
| up to `2^63` | below `2^126` | `unsigned __int128` |
| the same, without a wide type | — | doubling, or `long double` |
| the same, many millions of steps | — | [[NT-07.07]] |

### A third way: estimate the quotient with a floating-point number

If no 128-bit type is available: compute `q = ⌊(long double)a·b/m⌋`. The quotient has at most 63 bits, and a `long double` with 64 bits of precision (as on x86 with GCC) gets it right up to an error of 1. Then compute `r = a·b − q·m` **with overflow** in 64-bit numbers. Both products are wrong, but wrong by multiples of `2^64`. The difference is small, between `−m` and `2m`, so its remainder is right. One correction, and the remainder is found.

This trick depends on the compiler. With Microsoft's compiler, `long double` has only 53 bits of precision, so it fails for large `m`. There you can use the function `_umul128`.

> [!pause] Quick check
> Why may two overflowed products be subtracted here?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Unsigned numbers are computed modulo `2^64`. The true difference is smaller than `2^64`, so its remainder is the true value.
>
> </details>

### Living with `__int128`

- **Input and output:** `cin` and `cout` do not know the type. Split the number into parts: print `x / 10^18` and then the remainder with leading zeros, or write a small loop that collects the digits.
- **Constants:** a literal with more than 20 digits is an error. Write `(u128)1 << 100` or `(i128)1e18 * 1000000`.
- **Functions:** `abs`, `min` with mixed types, `sqrt` and `hash` may not accept it. In the GNU dialect `-std=gnu++20` more works than with `-std=c++20`.
- **Memory:** 16 bytes per number, so arrays need twice the room.
- **Judges:** 32-bit compilers do not have the type. On Codeforces choose a 64-bit version of the compiler.

### Do I need the full product at all?

Often a small change avoids the problem:

**Compare instead of multiplying.** "Is `a·b > limit`?" becomes `a > limit / b` for `b > 0`.

**Divide first.** `lcm(a, b) = a / gcd(a, b) * b`. With `a * b / gcd` even small least common multiples overflow. And `n(n − 1)/2`: halve the even factor first.

**Cross products of fractions.** `a/b < c/d` with numbers up to 10^18 needs 128 bits, or a comparison step by step as in Euclid's algorithm: compare the whole parts, then the reciprocals of the rests.

**Reduce both factors first.** If `m` is small, `(a % m) * (b % m) % m` fits. The mistake is to forget one of the first two.

### Where the picture breaks

> [!picture] Where the notepad differs
> The computer does not show that something has fallen off.
>
> | The picture suggests | What is true |
> |---|---|
> | one notices the overflow | unsigned numbers wrap round silently; for signed ones it is even undefined behaviour |
> | the wide pad is always wide enough | products of three numbers with 18 digits need 180 bits |
> | small steps are only slower | they also have a limit: `m ≤ 2^63` |
> | the remainder of the overflowed product is a good approximation | it has nothing to do with the right one |

### Mistakes and misconceptions

> [!watch] Converting too late
> `(u128)(a * b) % m`: the multiplication runs in 64 bits. For `a = b = 10^18` and `m = 10^18 + 9`, the result is wrong, and small tests all pass.

> [!watch] Signed and unsigned numbers mixed
> A negative `a` converted to `u64` becomes `2^64 − |a|`. Bring it into the range 0 to `m − 1` first.

> [!watch] Way 2 with m above 2^63
> `a + a` overflows. For such `m` compare before adding: if `a ≥ m − a`, then `a − (m − a)`, otherwise `a + a`.

> [!watch] Calculating with `double`
> `fmod((double)a * b, m)` has only 53 bits. For numbers with 18 digits, the last digits are pure chance.

> [!watch] Trusting that tests show the mistake
> With random numbers up to 10^6 everything is right. Always test with values at the upper limit.

> [!watch] Using way 2 in a hot loop
> In Pollard's rho with 10^5 multiplications per number, 64 rounds each make `6·10^6` steps with two remainders. With hundreds of numbers this is too slow.

> [!watch] Assuming `m ≤ 10^9 + 7` is harmless for `int`
> Two factors below `10^9 + 7` give up to `10^18`. That fits in `long long`, not in `int`. `int * int` is computed in `int`, even if the result is stored in `long long`.

### Check yourself

**1. Compute by hand.** `6·5` modulo 7 with the loop (`b = 5 = 101`).

<details class="answer">
<summary>Answer</summary>

`a` runs through `6, 5, 3`. The bits 0 and 2: `6 + 3 = 9 = 2`.

</details>

**2. Predict.** Up to which `m` is `a·b` safe in `unsigned long long` for `a, b < m`?

<details class="answer">
<summary>Answer</summary>

Up to `2^32 ≈ 4.29·10^9`.

</details>

**3. True or false.** `a * b % m` with `unsigned long long` gives the right remainder if `m` is a power of two.

<details class="answer">
<summary>Answer</summary>

True. The remainder modulo `2^64` that is left still contains the correct lower bits.

</details>

**4. Find the bug.** `ll x = 1000000 * 1000000;`

<details class="answer">
<summary>Answer</summary>

Both literals are `int`, and their product overflows before it is stored. Write `1000000LL * 1000000`.

</details>

**5. What changes if.** you must test `a·b ≤ c` for numbers up to 10^18?

<details class="answer">
<summary>Answer</summary>

`(i128)a * b <= c`, or for `b > 0`: `a <= c / b`. The division is exact enough because `a` is a whole number.

</details>

**6. Compute by hand.** How large is `lcm` for 10^9 and `10^9 + 1` at most, and does it fit?

<details class="answer">
<summary>Answer</summary>

About `10^18`: it fits in `long long`. The product of three such numbers would not.

</details>

**7. Explain it back.** Why is the loop called "Russian peasant multiplication" and also "fast power with plus"?

<details class="answer">
<summary>Answer</summary>

It halves one factor and doubles the other. In the fast power, squaring stands in place of doubling, and multiplying in place of adding.

</details>

### Change one thing

You need `a·b·c mod m` for 18-digit numbers. Predict the simplest correct line.

`mulmod(mulmod(a, b, m), c, m)`. After the first step the intermediate result is below `m`, and the second product again fits in 128 bits.

### Quick recap

- Two 64-bit numbers need 128 bits for their product: `(u128)a * b % m`.
- Without this type: doubling with up to 64 rounds, for `m ≤ 2^63`.
- With `long double`, estimate the quotient and use harmless overflow.
- Avoid large products: divide first, compare with a quotient, reduce both factors before you multiply.
- Write the largest possible value beside every product and every sum.
- Test at the upper limit; small numbers hide the mistake, and the wrong result looks quite normal at first sight.
