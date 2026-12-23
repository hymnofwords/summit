---
id: NT-04.06
title: "Multiplicative functions and divisor sums"
level: L4
hard: false
prereqs: [NT-04.05]
cues: ["multiplicative function", "f(ab) = f(a)f(b) for coprime", "divisor sum", "sum over divisors", "gcd sum", "number of pairs with given lcm", "function of prime exponents", "Dirichlet convolution", "sieve a function for all n"]
---

> [!story] The gcd tally
> For `n = 12`, add up `gcd(1,12) + gcd(2,12) + ... + gcd(12,12)`. The terms are `1, 2, 3, 4, 1, 6, 1, 4, 3, 2, 1, 12`, and the total is `40`. Now do it for `n = 10^12`. The loop would take hours.
>
> But `40 = 8 x 5`, and `8` and `5` are the answers for `4` and `3`. That is no accident. The function splits across coprime parts, so only prime powers matter.

A function `f` on positive integers is **multiplicative** if `f(1) = 1` and `f(a*b) = f(a)*f(b)` whenever `gcd(a, b) = 1`. Such a function is fixed by its values on prime powers. This section gives you the tool to recognise them, compute them for one huge `n`, and fill a whole table with the linear sieve.

### The picture: two independent dials

> [!picture] A lock with independent dials
> A lock has one dial for each prime of `n`. Each dial's setting is the exponent chosen for that prime. A divisor of `n` is a full setting of all dials. Because the dials do not affect each other, counting or summing over settings splits into a product.
>
> | On the lock | In the maths |
> |---|---|
> | one dial | one prime `p` of `n` |
> | its positions `0..e` | exponents of `p` in a divisor |
> | one full setting | one divisor |
> | value of a setting | the term being summed |
> | total over all settings | product of one total per dial |

![A grid with the divisors of 4 along one side and of 3 along the other. The six products are the six divisors of 12.](img/grid.svg)

### The idea in plain words

**Every divisor of** `a*b` **with** `a, b` **coprime is uniquely a divisor of** `a` **times a divisor of** `b`**.** So a sum of a multiplicative term over divisors of `a*b` factors into a product of two sums. That is why the divisor count, the divisor sum, `phi` and the gcd sum are all multiplicative.

**Therefore:** factorise `n`, find the formula for one prime power, multiply.

### A tiny example by hand

Group the terms of `S(12) = sum of gcd(k, 12)` by the value `d` of the gcd.

> [!pause] Before the table: predict
> How many `k` in `1..12` have `gcd(k, 12) = 2`? Guess the formula before reading the count.

{{trace: NT-04/mult.trace.md}}

For each divisor `d`, the `k` with that gcd are `d` times the numbers coprime to `12/d`, so there are `phi(12/d)` of them. So `S(n)` is the sum of `d * phi(n/d)` over the divisors `d` of `n`. That sum is a **Dirichlet convolution** of the identity with `phi`, and convolutions of multiplicative functions are multiplicative.

### The precise version

**Fact 1.** If `f` is multiplicative, then `g(n) = sum of f(d) over d | n` is multiplicative.

**Fact 2.** If `f, h` are multiplicative, then `(f*h)(n) = sum of f(d)*h(n/d)` is multiplicative.

**The gcd sum on a prime power.** `S(p^k) = sum over j = 0..k of p^j * phi(p^(k-j)) = (k+1)p^k - k p^(k-1)`.

**Pairs with a given lcm.** The ordered pairs `(a, b)` with `lcm(a, b) = n` are chosen exponent by exponent: for each prime `p^k` the maximum of the two exponents must be `k`, giving `2k+1` options. So the count is the product of `2k+1`.

{{code: NT-04/mult.teach.cpp region=solve}}

Rules to remember:

1. **Check coprime split first:** a function that multiplies over all `a, b` is completely multiplicative, which is stronger and rarer.
2. **Prime powers need their own formula,** never `f(p)^k`.
3. **The leftover after trial division is a prime with** `k = 1`**.**
4. **Values grow:** `S(n)` is about `n` times the number of divisors, so use `long long`.

### Why it works

**In one breath.** The divisors of a coprime product are exactly the pairs of divisors.

**Proof of Fact 2.** Let `gcd(a, b) = 1`. Every `d | ab` is `d1*d2` with `d1 | a`, `d2 | b`, uniquely. Then `ab/d = (a/d1)*(b/d2)`, and `gcd(d1, d2) = 1`, `gcd(a/d1, b/d2) = 1`. So `f(d)h(ab/d) = f(d1)h(a/d1) * f(d2)h(b/d2)`. Summing over all pairs factors into `(f*h)(a) * (f*h)(b)`.

**Proof of the prime-power formula.** The term for `j = k` is `p^k * phi(1) = p^k`. For `j < k`, `p^j * phi(p^(k-j)) = p^j * (p^(k-j) - p^(k-j-1)) = p^k - p^(k-1)`. There are `k` such terms, so `S = p^k + k(p^k - p^(k-1)) = (k+1)p^k - k p^(k-1)`.

**Check on the tiny example.** `S(4) = 3*4 - 2*2 = 8`, `S(3) = 2*3 - 1 = 5`, product `40`. ✓

### What it costs

One `n`: `O(sqrt(n))` to factorise, then `O(number of primes)`. All `n` up to `N`: `O(N)` with a sieve.

### Example problem E1: the tally and the pairs

> **Problem.** Given `n`, print `gcd(1,n) + ... + gcd(n,n)`, then the number of ordered pairs `(a, b)` of positive integers with `lcm(a, b) = n`.
>
> Limits: `1 ≤ n ≤ 10^12`.
>
> Example: `12` gives `40 15`.

**Plan.** Both functions are multiplicative. Handle each prime power and multiply. For `12 = 2^2 * 3`, the pair count is `5 * 3 = 15`.

**Testing.** The program was compared with a brute force that loops over all `k` and all divisor pairs, for `n` up to `400`.

**Contest version,** which fills a whole table by the linear sieve:

{{code: NT-04/mult.contest.cpp region=snippet}}

**The trick.** `low[v]` is the full power of `v`'s smallest prime. If `v == low[v]`, it is a prime power and you use the formula. Otherwise `v` is a product of two coprime parts, `low[v]` and `v/low[v]`, and you multiply their values.

### Worked example: two unit fractions

In how many ways is `1/x + 1/y = 1/6` with positive whole numbers?

Multiply by `6xy`: `6y + 6x = xy`. Move everything to one side and add 36: `(x - 6)(y - 6) = 36`. Both brackets are positive, since `x` and `y` must be above 6. So each divisor of 36 gives exactly one solution. `36 = 2^2 · 3^2` has `3 · 3 = 9` divisors, and so there are 9 ordered solutions. Unordered there are 5, because only `x = y = 12` is its own mirror image.

In general the answer is `d(n^2)`. You do not need to factorise `n^2`: double the exponents of `n` and multiply `2k + 1`. That is the same number as the pairs with `lcm(a, b) = n` in E1. No accident, since both count for each prime who gets the full exponent.

### Worked example: the product of all divisors

The divisors of 12 are 1, 2, 3, 4, 6 and 12. They form pairs with product 12: `1 · 12`, `2 · 6`, `3 · 4`. So the product is `12^3 = 1728`. In general it is `n^(d(n)/2)`.

If `d(n)` is odd, then `n` is a square, and `n^(d/2)` means `(√n)^d`. For 36 that is `6^9`. For a program with huge `n`, given by its prime powers, compute the exponent carefully: exponents live modulo `p - 1`, and there you may not divide by 2 without thinking. Take the half out of a factor that is even **before** reducing.

### Where the picture breaks

> [!picture] Where the independent dials stop
> Not everything splits.
>
> | The picture says | What to remember |
> |---|---|
> | the dials never interact | the sum `a + b` is not multiplicative; `gcd(a+b, n)` does not factor |
> | each dial gives one factor | functions such as the number of pairs with `a + b = n` depend on `n` as a whole |
> | a divisor is any setting | "divisors larger than sqrt(n)" is a cut that mixes the dials |
> | values are independent | for non-coprime `a, b` the rule fails: `d(2*2) = 3`, not `d(2)^2 = 4` |

### Mistakes and misconceptions

> [!watch] Using f(p)^k for p^k
> `phi(9) = 6`, but `phi(3)^2 = 4`. The value on a prime power needs its own formula.

> [!watch] Splitting into non-coprime parts
> `d(12) = d(2) * d(6)` gives `2 * 4 = 8`; the real count is `6`. The parts must share no factor.

> [!watch] Forgetting `f(1) = 1`
> In the sieve, `f[p]` is computed from `f[1]` by a multiplication. If `f[1]` is still 0, every later product is 0 as well, and the whole table is empty. Set `f[1] = 1` first. An all-zero output points to this mistake.

> [!watch] Confusing ordered and unordered pairs
> For `n = 12` there are `15` ordered pairs, but `(15 + 1)/2 = 8` unordered ones, since `(12,12)` counts once.

> [!watch] Recomputing the factorisation per prime power
> In the sieve version, searching for the smallest prime of a prime power by scanning primes each time is fine for `10^6`, but keep the prime in an array for `10^7`.

> [!watch] Believing that every sum is multiplicative
> The number of divisors is multiplicative: `d(2) · d(3) = 2 · 2 = 4 = d(6)`. "The number of divisors minus 1" is not: `1 · 1 = 1`, but for 6 it is 3. Test the pair 2 and 3 by hand before you build a sieve on it.

> [!watch] Overflow in the formula for the divisor sum
> For a prime `p` the divisor sum is `p + 1`. The formula `(p² - 1) / (p - 1)` gives the same, but for `p = 10^10 + 19` the square has 21 digits and does not fit into 64 bits. Add up `1 + p + p² + …` only as far as the exponent goes: the largest term is then never larger than `n`.

### Check yourself

**1. Predict.** `S(18)`?

<details class="answer">
<summary>18 = 2 x 9</summary>

`S(2) = 2*2 - 1 = 3`, `S(9) = 3*9 - 2*3 = 21`, product `63`.

</details>

**2. True or false.** The number of divisors is multiplicative.

<details class="answer">
<summary>It is a sum of the constant 1</summary>

True: `d(n) = sum of 1 over d | n`, and the constant `1` is multiplicative.

</details>

**3. Find the bug.** A program multiplies `k + 1` for the pair count.

<details class="answer">
<summary>What options does an exponent pair have?</summary>

The pair `(x, y)` with `max(x, y) = k` has `2k + 1` options, not `k + 1`. For `12` it prints `6` instead of `15`.

</details>

**4. What changes if...** you want the number of ordered pairs `(a, b)` with `gcd(a, b) = 1` and `a*b = n`?

<details class="answer">
<summary>Where does each prime go?</summary>

Each prime power goes wholly to `a` or to `b`, so the answer is `2^(number of distinct primes)`.

</details>

**5. Compute by hand.** `(phi * 1)(12)`, the sum of `phi(d)`.

<details class="answer">
<summary>Gauss</summary>

12. The sum of `phi(d)` over all divisors `d` of `n` is always `n`: `1 + 1 + 2 + 2 + 2 + 4 = 12`.

</details>

**6. Explain it back.** Why is a divisor sum multiplicative?

<details class="answer">
<summary>How do divisors of ab look?</summary>

Each divisor of a coprime product splits uniquely into a part dividing `a` and a part dividing `b`, so the double sum factors.

</details>

### Worked example: all divisor sums for one number

Take `n = 360 = 2^3 x 3^2 x 5`. Three standard multiplicative functions, built from the prime powers:

| function | value at `p^k` | on 360 |
|:---|:---|:---:|
| number of divisors | `k + 1` | `4 x 3 x 2 = 24` |
| sum of divisors | `1 + p + ... + p^k` | `15 x 13 x 6 = 1170` |
| totient | `p^k - p^(k-1)` | `4 x 6 x 4 = 96` |

Each line factorises `360` once and multiplies three small numbers. The same recipe works for a number near `10^12`, which has at most about eleven distinct primes.

### Convolutions you will meet

| identity | meaning |
|:---|:---|
| `1 * 1 = d` | counting divisors |
| `id * 1 = sigma` | summing divisors |
| `phi * 1 = id` | Gauss's identity |
| `id * phi = S` | the gcd sum of this section |

Read `id` as the function `n`. When a sum looks like `sum over d | n of f(d) g(n/d)`, check whether `f` and `g` are multiplicative; if so, the whole sum is, and prime powers finish the job. When it is not obvious, compute the first few values by brute force and test `f(6) = f(2) f(3)`.

### Sums over every number up to N

To fill `g(v) = sum of f(d) over d | v` for all `v <= N` with any `f`, loop `d` from `1` to `N` and add `f(d)` to every multiple of `d`. That is `N/1 + N/2 + ...`, about `N ln N` steps. For `N = 10^6` this is 14 million, comfortably fast, and needs no multiplicativity at all. Use it as the brute force to test a clever linear version.

### Change one thing

Replace "lcm equals `n`" with "lcm divides `n`". Predict the count. Each prime exponent can be any pair in `0..k`, so there are `(k+1)^2` choices and the answer is the product of those, which equals `d(n)^2`.

### Variants and extensions

- **Divisor power sums** `sigma_t(n)` use `1 + p^t + ... + p^(tk)` on each prime power.
- **Mobius function** `mu` is multiplicative with `mu(p) = -1`, `mu(p^k) = 0` for `k >= 2`, used in a later article.
- **Mobius inversion** undoes a divisor sum.
- **Divisor sums for all** `n` by a harmonic loop, `O(N ln N)`, when no multiplicative form is at hand.

### What to practise next

- Derive `S(p^k)` again without looking.
- Write the sieve for `d(n)` and compare with trial division.
- Continue with grouping equal quotients.

### Quick recap

- Multiplicative: `f(ab) = f(a)f(b)` for coprime `a, b`.
- Divisor sums and convolutions keep the property.
- Compute prime powers, then multiply.
- The linear sieve fills a table in `O(N)`.
