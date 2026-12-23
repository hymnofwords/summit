---
id: NT-07.07
title: "Montgomery and Barrett reduction"
level: L7
hard: false
prereqs: [NT-07.06]
cues: ["Montgomery multiplication", "Barrett reduction", "fast modmul", "avoid division", "odd modulus"]
---

> [!story] The exchange booth
> In a small country, a sum is paid in "seventh money": after each purchase, one must subtract multiples of 7 until less than 7 is left. That division is a nuisance. A clever merchant notices: **tens** are easy to divide by, just cut off a zero. So he changes all amounts into another currency, in which every step needs only divisions by ten.
>
> A computer has the same problem. The remainder modulo `m` needs a division, one of the slowest basic operations. Dividing by 2^64, on the other hand, costs nothing: just take the upper half of the number.

### The picture: change once, calculate long, change back

> [!picture] The booth at the entrance
> Changing money costs something. It pays only if you make many purchases inside.
>
> | In the country | In the program |
> |---|---|
> | an amount `a` in the new currency | `a·R mod m`, the **Montgomery form** |
> | dividing by ten | taking the upper 64 bits, `R = 2^64` |
> | the trick that makes the last digit 0 | subtracting a suitable multiple of `m` |
> | the booth | `to` and `from` |
> | purchases inside | many calls of `mul` |

![Worth it only for many operations](img/montgomery.svg)

### The idea in plain words

Subtracting a multiple of `m` does not change a remainder. So choose the multiple in such a way that the last digits become **0**. Then the number can be divided by `R` exactly, by cutting off digits. The result is not `x mod m` but `x/R mod m`. If all numbers carry a factor `R`, this fits: `(aR)(bR)/R = (ab)R`.

### A tiny example by hand

`m = 7` and, as a model, `R = 10` in place of 2^64:

{{trace: NT-07/montgomery.trace.md}}

Multiply 2 by 3 in the new form: `6·2 = 12`. Now divide by 10 modulo 7. We look for a multiple of 7 with the last digit 2: `6·7 = 42`. `12 − 42 = −30`, divided by 10 that is −3, plus 7 gives **4**. According to the table, 4 is the form of 6. ✓

> [!pause] Predict first
> What is `2·2` in this form? Compute with `6·6 = 36`.
>
> <details class="answer">
> <summary>Answer</summary>
>
> A multiple of 7 with the last digit 6: `8·7 = 56`. `(36 − 56)/10 = −2`, plus 7 is 5. The form of 4 is `40 mod 7 = 5`. ✓
>
> </details>

### The precise version

Let `m` be odd, `R = 2^64`, and `inv` the number with `m·inv = 1` modulo `R`. For `x < m·R`:

`reduce(x)`: `q = (x mod R)·inv mod R`, the result is `⌊x/R⌋ − ⌊q·m/R⌋`, plus `m` if it is negative.

- `to(a) = reduce(a·R²  mod …)`: multiply by the stored `R² mod m` and reduce.
- `mul(a, b) = reduce(a·b)`.
- `from(a) = reduce(a)`.

{{code: NT-07/montgomery.teach.cpp region=solve}}

**The inverse modulo 2^64** comes from Newton's method: if `m·v = 1` is correct in the last `k` bits, then `v·(2 − m·v)` is correct in `2k` bits. Beginning with `v = 1` (correct in 1 bit, since `m` is odd), six steps give 64 bits.

### Why it works

**The lower halves are equal.** `q·m = x·inv·m = x` modulo `R`. So `x − q·m` is divisible by `R`. The lower halves of `x` and `q·m` are the same and cancel. Only the upper halves have to be subtracted.

**The remainder is right.** `(x − q·m)/R` is a number `y` with `y·R = x` modulo `m`. So `y = x·R^(−1)`.

**The range is right.** `x/R < m` and `q·m/R < m`. So the difference lies between `−m` and `m`, and a single addition is enough.

**In one breath.** Choose the multiple of `m` that agrees with `x` in the lower half, and nothing but a subtraction of the upper halves remains.

**Why must m be odd?** Only then does the inverse modulo `2^64` exist. For even `m`, split off the power of two.

### What it costs

One `mul` costs three multiplications of 64-bit numbers and one subtraction. A 128-bit remainder needs a function with a real division. In a local measurement with an 18-digit modulus and a chain of 30 million dependent steps, `u128 % m` took 9.1 ns per step and `mul` took 3.3 ns. That is a factor of nearly 3.

**But:** if `m` is a **constant** known to the compiler, such as `const int MOD = 998244353`, the compiler already replaces `% MOD` by multiplications. Then you gain little. The method pays if `m` is only known at run time, or if `m` has more than 32 bits, and if there are many millions of operations: Miller–Rabin, Pollard's rho, NTT.

### Example problem E1: a long product

> **Problem.** Multiply a list of numbers modulo an odd `m`.
>
> Limits in the local tests: `n ≤ 8`.
>
> Example: `2 3` modulo 7 gives 6; `m = 1` gives 0.

**From first reading to a plan.** For so few numbers the ordinary remainder is enough. The problem trains the framework: change, calculate, change back.

**Testing.** Comparison with the plain 128-bit remainder. Large `m` close to `2^62` are included.

{{code: NT-07/montgomery.contest.cpp region=snippet}}

### A second model, closer to the computer

Take `m = 11` and `R = 16`, so "cut off the last four binary digits". The inverse: `11·3 = 33 = 1` modulo 16, so `inv = 3`.

Multiply 7 by 5. First change them: `7·16 = 112 = 2` and `5·16 = 80 = 3` modulo 11. The product of the changed numbers is 6. Now `reduce(6)`:

1. `q = 6·3 mod 16 = 2`.
2. `q·m = 22`. In binary, 6 is `0000 0110` and 22 is `0001 0110`. The lower halves agree.
3. Upper halves: `0 − 1 = −1`. Negative, so add 11: 10.

Change back: `reduce(10)`: `q = 30 mod 16 = 14`, `q·m = 154 = 1001 1010`. The upper half is 9, and `0 − 9 + 11 = 2`. And `7·5 = 35 = 2` modulo 11. ✓

Notice that in the whole calculation only products, a cut and a subtraction occurred.

### A power in Montgomery form

For `a^e mod m` with a large `e`, change `a` once, run the usual loop of squaring and multiplying with `mul`, and change the result back once. For `e ≈ 10^18` these are about 90 multiplications, and the two changes hardly count. In a primality test, `n − 1` is needed for the comparison. Do not change each result back: compute the forms of 1 and of `n − 1` once and compare in the changed form. The form of `n − 1` is `n` minus the form of 1.

### Barrett: estimate the quotient

Barrett's method keeps the ordinary numbers and avoids the division in another way. Compute once `f = ⌊2^k/m⌋` for a suitable `k`. Then `q = ⌊x·f/2^k⌋` is almost the quotient `⌊x/m⌋`: it is either right or a little too small. So `x − q·m` is the remainder, or the remainder plus `m`, and one comparison corrects it.

**The model in decimal:** `m = 7`, `f = ⌊100/7⌋ = 14`. For `x = 45`: `45·14 = 630`, so `q = 6` and `45 − 42 = 3` ✓. For `x = 49`: `49·14 = 686`, `q = 6`, `49 − 42 = 7`: one more subtraction gives 0.

**Comparison:**

| | Montgomery | Barrett |
|---|---|---|
| numbers in memory | changed form | normal |
| modulus | odd | any |
| for 64-bit moduli | very good | needs more than 128 bits in places |
| for 32-bit moduli | good | good and simple |
| comparison of two values | possible in the changed form | direct |

> [!pause] Quick check
> Can you **add** two numbers in Montgomery form without changing them back?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Yes. `aR + bR = (a + b)R`. Subtract `m` if the sum is too large. Tests for equality work as well.
>
> </details>

### Moduli with a special shape

For some moduli, reduction is a matter of a few shifts. For `m = 2^61 − 1`, `2^61 = 1` modulo `m`. So `x = (upper part)·2^61 + (lower part)` has the same remainder as (upper part) + (lower part). One addition and perhaps one subtraction. As this number is prime and large, it is popular for string hashing ([[STR-02]]). In general, for `m = 2^k − c` with a small `c`, replace the upper part by `c` times the upper part.

The same trick in decimal is the test for divisibility by 9: `10 = 1` modulo 9, so add the digits.

### Do I need this?

Go through these points before you write 30 lines:

1. **Is the modulus constant?** Then declare it as `const` or `constexpr`. Finished.
2. **Is the number of remainders the bottleneck?** Measure. Often it is memory access.
3. **Can you save remainders?** Sums of products with `m < 2^30` can take up 16 products before a 64-bit number overflows. For a matrix product this saves most divisions.
4. **Only then** Montgomery or Barrett. Test the new version against the slow one with 10^6 random triples, and with `a` and `b` equal to 0, 1 and `m − 1`.

### Where the picture breaks

> [!picture] Where the booth differs
> The new currency is a different way of writing the same remainders.
>
> | The picture suggests | What is true |
> |---|---|
> | the changed amount shows the size | 6 stands for 2, and 2 for 3; no order is visible |
> | changing back is optional | the output must be changed back, otherwise it is wrong |
> | it always pays | for a few operations the change costs more than it saves |
> | any country has such a booth | for even `m` there is no inverse modulo `2^64` |

### Mistakes and misconceptions

> [!watch] An even modulus
> The method needs a number `inv` with `m · inv = 1` modulo `2^64`. For an even `m` the product is always even, so there is none. Newton's steps still return something, and all results are wrong without any warning. Use `__int128` for even moduli.

> [!watch] Forgetting to change a constant
> `mul(x, 2)` with an unchanged 2 computes `x·2/R`. Constants such as 1 and 2 must go through `to`. The start value of a product is `to(1)`, not 1.

> [!watch] Reducing a number that is too large
> `reduce` requires `x < m·R`. For products of two reduced numbers that holds. For sums of several products it may not.

> [!watch] Wrong sign convention
> Some texts use `−m^(−1)` and **add** `q·m`. If you mix both versions, the lower halves do not cancel.

> [!watch] Too few Newton steps
> Each step doubles the number of correct bits. If you stop one step early, only the lower 32 of 64 bits of `inv` are right. Products of small numbers may still come out right, and the samples pass. Check once at the start that `m * inv` is 1 in 64 bits.

> [!watch] Printing numbers in the changed form
> In the model, 2 times 3 modulo 7 is 6. In the changed form it stands as `6 · 10 mod 7 = 4`. If you print it as it is, the output reads 4. Change it back before each output, and before each comparison with an ordinary number.

> [!watch] Expecting a gain with a fixed modulus
> `% 1000000007` with a constant is already turned into a multiplication by the compiler. With Montgomery on top, you only add conversions, and the program may get slower. The method pays off when the modulus is read from the input. Measure both.

### Check yourself

**1. Compute by hand.** In the model `m = 7, R = 10`: the form of 5?

<details class="answer">
<summary>Answer</summary>

`5 · 10 mod 7 = 50 mod 7 = 1`: the number times `R`, reduced.

</details>

**2. Compute by hand.** Which number has the form 3 in the model?

<details class="answer">
<summary>Answer</summary>

`3·10^(−1) = 3·5 = 15 = 1` modulo 7. Indeed `1·10 mod 7 = 3`.

</details>

**3. Predict.** What is `inv` for `m = 7` in the model, with `7·inv = 1` modulo 10?

<details class="answer">
<summary>Answer</summary>

3, since `7 · 3 = 21`, which ends in 1.

</details>

**4. True or false.** In Montgomery form, 0 is still 0.

<details class="answer">
<summary>Answer</summary>

True. `0·R = 0`. So tests for 0 need no change.

</details>

**5. Find the bug.** A program for powers starts with `r = 1` and uses `mul` in the changed form.

<details class="answer">
<summary>Answer</summary>

It must start with `to(1)`. Otherwise the result contains an extra factor `R^(−1)`.

</details>

**6. What changes if.** you need the result of only three multiplications?

<details class="answer">
<summary>Answer</summary>

Use the normal remainder. Changing and changing back alone costs three reductions, plus the calculation of `R²` with a real division.

</details>

**7. Explain it back.** Why may the lower halves be ignored?

<details class="answer">
<summary>Answer</summary>

They are equal by the choice of `q`. Their difference is 0, so no carry comes from there.

</details>

### Change one thing

Modulus and numbers have only 32 bits. Predict the change.

`R = 2^32`, products in 64 bits, and the inverse in 5 Newton steps. No 128-bit type is needed, and the compiler can process several numbers at once with vector instructions. Fast NTT programs work like this.

### Quick recap

- A division by `m` becomes a division by `2^64`, that is, taking the upper half.
- Numbers carry a factor `R`; products are reduced by `reduce`.
- `m` must be odd; `inv` comes from Newton's method.
- Barrett estimates the quotient and leaves the numbers as they are.
- Constant moduli: leave it to the compiler. First measure.
