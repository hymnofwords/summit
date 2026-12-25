---
id: NT-05.02
title: "Lucas' theorem"
level: L5
hard: false
prereqs: [NT-05.01]
cues: ["binomial modulo a small prime", "n up to 10^18", "Lucas theorem", "base p digits", "C(n,k) mod 2", "parity of binomial coefficient", "Sierpinski triangle"]
---

> [!story] The committee with a tiny safe
> A clerk must report how many committees of `k` members can be drawn from `n` people, but only the last digit in base 7 fits on the form. The numbers `n` and `k` have eighteen digits. The committee count itself would fill a library.
>
> Factorials do not help: from `7!` onward, every factorial is 0 modulo 7, and dividing by 0 is impossible.

When the modulus is a **small** prime `p`, the usual factorial formula breaks. **Lucas' theorem** replaces one huge binomial by a product of tiny ones, one for each digit in base `p`.

### The picture: a choice made digit by digit

> [!picture] Choosing within boxes of powers
> Think of `n` items packed into boxes whose sizes are powers of `p`. To choose `k` items, modulo `p` the only choices that survive take from each box size a number no larger than the number of boxes of that size.
>
> | In the warehouse | In the maths |
> |---|---|
> | base-`p` digits of `n` | how many boxes of each size |
> | base-`p` digits of `k` | how many to take from each |
> | choosing within one size | `C(n_i, k_i)` |
> | taking more boxes than exist | factor 0 |
> | combining the choices | multiply |

![Ten and three written in base seven, each column giving one small binomial coefficient.](img/lucas.svg)

### The idea in plain words

**Write** `n` **and** `k` **in base** `p`**.** Multiply `C(n_i, k_i)` over the digit positions. If any digit of `k` exceeds the matching digit of `n`, the whole binomial is divisible by `p`.

Each factor has both arguments below `p`, so factorials modulo `p` work, since none of `0!, ..., (p-1)!` is divisible by `p`.

### A tiny example by hand

Compute `C(10, 3)` modulo 7.

> [!pause] Before the table: predict
> What are the base-7 digits of 10 and 3?

{{trace: NT-05/lucas.trace.md}}

`10 = 1 * 7 + 3` and `3 = 0 * 7 + 3`. The product `C(1,0) * C(3,3) = 1`. Direct computation gives `120 = 17 * 7 + 1`.

In base 7, the number 10 is written `13`, and 3 is written `03`. You choose digit by digit: 3 of 3 units, and 0 of 1 seven.

A factor becomes 0 as soon as a lower digit is larger than the upper one. Take `C(10, 4)`: the units give `C(3, 4) = 0`, so the result must be divisible by 7. It is: `C(10, 4) = 210 = 30 * 7`.

### The precise version

**Theorem.** For a prime `p`, with `n = sum n_i p^i` and `k = sum k_i p^i`,
`C(n, k) = product over i of C(n_i, k_i) (mod p)`,
where `C(a, b) = 0` when `b > a`.

**Computing.** Precompute `0! .. (p-1)!` and their inverses once. Then peel digits while `n` or `k` is non-zero.

{{code: NT-05/lucas.teach.cpp region=solve}}

Rules to remember:

1. `p` **must be prime.**
2. **If** `k > n`**, the answer is 0.**
3. **The precomputation is** `O(p)`**,** so `p` up to about `10^6` is fine.
4. **Return 0 as soon as a digit of** `k` **is larger.**

### Why it works

**In one breath.** Modulo `p`, `(1 + x)^p = 1 + x^p`, so `(1+x)^n` factorises along the digits of `n`.

**Proof.** For `0 < j < p`, `p` divides `C(p, j)`, because the numerator of `p! / (j! (p-j)!)` has the factor `p` and the denominator does not. So `(1 + x)^p = 1 + x^p` modulo `p`, and by induction `(1+x)^(p^i) = 1 + x^(p^i)`. Then

`(1+x)^n = product of (1+x)^(n_i p^i) = product of (1 + x^(p^i))^(n_i)`.

The coefficient of `x^k` on the left is `C(n, k)`. On the right, each factor contributes `x^(j p^i)` with coefficient `C(n_i, j)` and `0 <= j <= n_i < p`. Because base-`p` representations are unique, the only way to reach exponent `k` is `j = k_i` for every `i`. So the coefficient is the product.

**Check on the tiny example.** `(1+x)^10 = (1+x^7)(1+x)^3` modulo 7, and `x^3` comes only from `(1+x)^3` with coefficient 1. ✓

### What it costs

`O(p)` preparation and `O(log_p n)` per query. For `p = 7` and `n = 10^18` that is about 22 digits.

| method | condition | cost per query |
|:---|:---|:---|
| Pascal triangle | `n <= 5000` | `O(1)` after `O(n^2)` |
| factorials mod `p` | `n < p` | `O(1)` |
| Lucas | small prime `p` | `O(log_p n)` |

### Example problem E1: the clerk

> **Problem.** Print `C(n, k) mod p`.
>
> Limits: `0 ≤ k, n ≤ 10^18`, prime `p ≤ 10^5`.
>
> Example: `n = 10, k = 3, p = 7` gives `1`; `n = 5, k = 6` gives `0`.

**Plan.** Factorials once, then one factor per digit.

**Testing.** The program was compared with Pascal's triangle modulo several primes for `n` up to 200.

**Contest version.**

{{code: NT-05/lucas.contest.cpp region=snippet}}

**Many queries** share the factorial tables; move them out of the function and build them once.

### The case p = 2

`C(n, k)` is odd exactly when every bit of `k` is also a bit of `n`, that is `(n & k) == k`. Each factor is `C(1,0) = C(1,1) = C(0,0) = 1` or `C(0,1) = 0`. Colouring the odd entries of Pascal's triangle draws the Sierpinski gasket.

The number of odd entries in row `n` is `2^(number of one bits of n)`. Row 5, `1 5 10 10 5 1`, has four odd entries, and `5 = 101` has two ones.

### Worked example: counting zeros in a row

How many entries of row `n` are **not** divisible by `p`? By Lucas, `k` must have each digit at most the digit of `n`, giving `product (n_i + 1)` choices. For `n = 10, p = 7`: digits `(1, 3)`, so `2 * 4 = 8` entries survive out of 11. The other three, `C(10,4), C(10,5), C(10,6)`, are `210, 252, 210`, all divisible by 7.

### Composite and prime-power moduli

For a squarefree modulus `p q r`, compute modulo each prime with Lucas and combine with [[NT-05.01]]. For a prime power `p^e`, Lucas does not apply directly: the product of digit binomials is wrong modulo `p^2`. There is a generalisation by Granville, which factors the powers of `p` out of factorials.

Example: `C(10,3) = 120` modulo `6 = 2 * 3`. Modulo 2: `10 = 1010`, `3 = 0011`, the low bit of `k` is not in `n`, so 0. Modulo 3: `10 = 101` in base 3, `3 = 010`, the middle digit 1 exceeds 0, so 0. Combined: `0 mod 6`, and indeed `120 = 20 * 6`.

### Worked example: how often does p divide a binomial?

Lucas tells you **whether** `p` divides `C(n, k)`. **Kummer's theorem** tells you how often: add `k` and `n - k` in base `p` and count the carries.

`C(10, 3) = 120 = 2³ · 3 · 5`. Add 3 and 7.

- Base 2: `011 + 111 = 1010`. There is a carry at each of the three places. So `2³`. ✓
- Base 3: `10 + 21`. The last place gives 1, no carry. The next gives `1 + 2 = 3`, a carry. So `3¹`. ✓
- Base 5: `3 + 12`. The last place gives `3 + 2 = 5`, a carry. The next gives 2. So `5¹`. ✓
- Base 7: `3 + 10`: no carry. 7 does not divide 120. ✓

Why? The exponent of `p` in `m!` is `(m - s(m)) / (p - 1)`, where `s(m)` is the digit sum of `m`. For the binomial that leaves `(s(k) + s(n-k) - s(n)) / (p - 1)`. Each carry replaces `p` at one place by 1 at the next, so it lowers the digit sum by exactly `p - 1`.

### Worked example: a binomial modulo 9

For a prime **power** the theorem of Lucas is not valid. The way round: take all factors `p` out of the factorials, calculate with the rest, and put them back at the end.

`C(6, 2)` modulo 9:

- `6! = 720 = 3² · 80`
- `2! = 2 = 3⁰ · 2`
- `4! = 24 = 3¹ · 8`

The exponent of 3 is `2 - 0 - 1 = 1`. The remaining parts have no factor 3, so they have inverses modulo 9: `80 / (2 · 8) = 5`. Together `3 · 5 = 15`, and modulo 9 that is 6. Directly, `C(6, 2) = 15`. ✓

For large `n`, the product of all numbers up to `n` that are not divisible by `p` repeats after each block of `p^e` numbers. So prepare one block, raise it to the power `n / p^e`, multiply the remaining part, and go on with `n / p`, because the multiples of `p` form a factorial again. That costs `O(p^e)` once and `O(log² n)` per question. For a composite modulus like 1,000,000 do it for `2⁶` and `5⁶`, and join the results with [[NT-05.01]].

### Where the picture breaks

> [!picture] Where the boxes stop working
> The boxes come from prime-sized packing.
>
> | The picture says | What to remember |
> |---|---|
> | each digit chooses independently | only modulo a prime |
> | boxes of size `p^i` | for composite modulus, split first |
> | small factorials exist | if `p` is near `10^9`, Lucas gives nothing new, since `n < p` usually |
> | zero digits mean zero | a carry in `k + (n-k)` is what creates the factor `p` |

### Mistakes and misconceptions

> [!watch] Dividing by `n!` when `n` is at least `p`
> `C(8, 1) = 8`, which is 1 modulo 7. The formula `8! / (1! · 7!)` uses `7! = 0` modulo 7 and "divides" 0 by 0; the program prints 0. Work digit by digit, where all factorials belong to numbers below `p`.

> [!watch] Applying it to a composite modulus
> `C(4, 2) = 6 = 2 mod 4`, but the digits in base 4 give `C(1,0) · C(0,2) = 0`. For a product of different primes, use the theorem for each prime and merge. For prime powers you need another method.

> [!watch] Forgetting `k > n`
> `C(2, 3)` is 0. The digit rule finds that, if the small binomial returns 0 for `b > a`. If it reads `fact[a - b]` first, it accesses `fact[-1]`. Put the test in front.

> [!watch] Tables up to `n`
> For `n = 10^18` such a table is impossible, and it is not needed: every digit is below `p`. Factorials from 0 to `p - 1` are enough. This also tells you the limit: `p` up to about 10^7.

> [!watch] Multiplying three values before reducing
> `fact[a] * inv[b] * inv[a - b]` with values near 10^6 reaches 10^18 and just fits. With `p` near 10^7 it is 10^21 and overflows. Reduce after each multiplication.

> [!watch] Ending the loop when only `n` is 0
> For `n = 3`, `k = 10`, `p = 7`: the last digits give `C(3, 3) = 1`, then `n` is 0 and the loop stops with the answer 1. The next digit of `k` is 1, and `C(0, 1) = 0`. Continue while `n` **or** `k` is positive.

> [!watch] Using it when `p` is larger than `n`
> For `p = 10^9 + 7` and `n = 10^6` both numbers have a single digit. Lucas changes nothing, but a table up to `p` would need 8 GB. Use ordinary factorials up to `n`. The theorem is for small primes.

### Check yourself

**1. Predict.** Is `C(6, 2)` odd?

<details class="answer">
<summary>Bits</summary>

`6 = 110`, `2 = 010`, contained, so odd: `15`.

</details>

**2. True or false.** `C(p, k)` is 0 modulo `p` for `0 < k < p`.

<details class="answer">
<summary>Digits</summary>

True: `p` has digits `1, 0`.

</details>

**3. Find the bug.** `if (b >= a) return 0;`

<details class="answer">
<summary>Equality</summary>

`C(a, a)` is 1, not 0. Only `b > a` means "impossible". With this bug `C(10, 3)` modulo 7 gives 0 instead of 1.

</details>

**4. What changes if...** `p = 1000003` and `n = 10^6`?

<details class="answer">
<summary>Single digit</summary>

`n < p`, so ordinary factorials suffice.

</details>

**5. Compute by hand.** `C(8, 3) mod 5`.

<details class="answer">
<summary>Digits (1,3) and (0,3)</summary>

`C(1,0) C(3,3) = 1`; indeed `56 = 1 (mod 5)`.

</details>

**6. Explain it back.** Why is `(1+x)^p = 1 + x^p` modulo `p`?

<details class="answer">
<summary>Middle terms</summary>

Every middle binomial `C(p, k)` has the factor `p` on top and none below, so it is 0 modulo `p`. Only the first and the last term remain.

</details>

### Worked example: a three-digit case

Compute `C(100, 37) mod 5`. In base 5, `100 = 400` (that is `4*25 + 0*5 + 0`) and `37 = 122` (that is `1*25 + 2*5 + 2`). The units digit of `k` is `2`, larger than the units digit `0` of `n`, so the answer is `0` immediately.

Now `C(124, 37) mod 5`: `124 = 444`, `37 = 122`. Factors: `C(4,1) = 4`, `C(4,2) = 6`, `C(4,2) = 6`. Product `144 = 4 (mod 5)`.

### When the factor p appears

The theorem tells you when a binomial vanishes: some digit of `k` exceeds the digit of `n`. That is the same as saying the subtraction `n - k` in base `p` needs a borrow, or that adding `k` and `n - k` produces a carry. One carry means at least one factor of `p`.

### Building the tables safely

`f[i] = f[i-1] * i mod p` for `i < p`, then one inverse of `f[p-1]` by fast exponentiation and a backward loop. Since `(p-1)! = -1` modulo `p`, by Wilson's theorem, `inv[p-1]` is `p - 1` itself, a neat check.

### A short proof-free check

Pick `p = 2` and `n = 4`: row 4 is `1 4 6 4 1`, and only the ends are odd, since `4 = 100` allows `k` with digit set inside, namely `0` and `4`. Pick `p = 3` and `n = 4 = 11`: allowed digits give `2 * 2 = 4` entries not divisible by 3, namely `1, 4, 4, 1`; the middle entry `6` is divisible by 3.

### Change one thing

You want the exact power of `p` that divides `C(n, k)`. Predict a method. By Kummer's theorem it is the number of carries when adding `k` and `n - k` in base `p`.

### Variants and extensions

- **Several groups.** Split each number into digits in base `p`. The multinomial is the product over the digits, and 0 if the digits of the parts do not add up without a carry.
- **Prime powers.** Granville's method counts the factor `p` separately and multiplies the rest in blocks ([[NT-08.04]]).
- **Digit DP** over base `p` digits to count entries.
- **Products of different primes.** Compute the binomial modulo each prime and join the results ([[NT-05.01]]).

### What to practise next

- Write rows 0 to 7 of Pascal's triangle modulo 2.
- Compute three values by digits.
- Continue with multiplicative functions.

### Quick recap

- Base-`p` digits, one small binomial each.
- A larger digit of `k` gives 0.
- Modulo 2 it is a bit test.
- Composite moduli need splitting.

