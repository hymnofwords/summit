---
id: NT-06.04
title: "Dirichlet convolution"
level: L6
hard: false
prereqs: [NT-06.03]
cues: ["Dirichlet convolution", "sum over d dividing n of f(d) g(n/d)", "convolution inverse", "multiplicative functions", "harmonic series loop"]
---

> [!story] The workshop of pairs
> A factory makes boxed sets. A set of size `n` is made of `d` trays holding `n/d` pieces each, and the two parts come from different workshops: trays of type `d` come in `f(d)` styles, pieces of count `n/d` in `g(n/d)` styles.
>
> The number of different sets of size `n` adds one product for every way of splitting `n` into two factors. The manager wants the whole catalogue for all sizes up to a million, and also the reverse question: given the catalogue and one workshop, what did the other one offer?

**Dirichlet convolution** combines two functions on positive integers by summing over factor pairs. It is the language in which the previous three lessons become single lines, and it has an inverse, which is inversion again.

### The picture: every split of n

> [!picture] Pair each divisor with its partner
> The value at `n` multiplies `f` at one factor by `g` at the other.
>
> | In the factory | In the definition |
> |---|---|
> | a set of size `n` | an argument `n` |
> | trays and pieces | divisor `d` and partner `n/d` |
> | the catalogue | `h = f * g` |
> | the set with one option | the identity `eps` |
> | working out the other workshop | the convolution inverse |

![Twelve has six splits, so h(12) is a sum of six products.](img/dirichlet.svg)

### The idea in plain words

Loop over the first factor `d`, then over the multiples of `d`. That visits every factor pair with product at most `n` exactly once, about `n ln n` pairs in total, and never tests divisibility.

### A tiny example by hand

Convolve the constant function 1 with itself.

> [!pause] Before the table: predict
> What does the value at `n` count?

> [!pause] Predict the identity
> Which function leaves `f` unchanged under convolution?

<details class="answer">
<summary>Then check</summary>

`eps`, with `eps(1) = 1` and `eps(n) = 0` otherwise. Only the pair `(n, 1)` survives.

</details>

{{trace: NT-06/dirichlet.trace.md}}

The divisors of `n`: each factor pair contributes 1.

### The precise version

`(f * g)(n)` is the sum of `f(d)·g(n/d)` over `d` dividing `n`. The operation is commutative and associative with identity `eps`. If `f(1) ≠ 0` there is a unique `g` with `f * g = eps`. The code takes `f(1) = 1`, so the inverse stays in integers: `g(1) = 1`, and each later `g(n)` is minus the sum of the contributions of smaller `g`.

{{code: NT-06/dirichlet.teach.cpp region=solve}}

Rules to remember:

1. **Arrays are 1-indexed;** index 0 is unused.
2. **Loop divisor then multiple,** never test `n % d`.
3. **The inverse needs** `f(1)` **invertible.**
4. **In the inverse, finalise** `g(i)` **before pushing it forward.**

### Why it works

**In one breath.** Each pair of factors with product at most `n` is visited once, and there are about `n ln n` of them.

**In more detail.** **Cost.** For a fixed `d` the inner loop runs `n/d` times; the sum of `n/d` is `n` times the harmonic number, about `n ln n`.

**Inverse.** We need `g(1)·f(1) = 1` and, for `n > 1`, the sum of `g(d)·f(n/d)` over divisors to be 0. The term `d = n` is `g(n)·f(1) = g(n)`, and all other terms involve `d < n`. So `g(n)` is forced to be minus their sum. When the loop reaches `i`, every proper divisor of `i` has already pushed its term into `pending[i]`, so `g(i)` is final. Existence and uniqueness follow together.

**Associativity.** Both `(f*g)*h` and `f*(g*h)` at `n` are the sum of `f(a)·g(b)·h(c)` over all triples with `a·b·c = n`.

**Check on the tiny example.** At `n = 6` the pairs are `(1,6), (2,3), (3,2), (6,1)`, so the value is 4, the number of divisors. ✓

### What it costs

Both the convolution and the inverse are `O(n log n)` time and `O(n)` memory. At `n = 10^6` that is about 14 million inner steps.

| name | definition | equals |
|:---|:---|:---|
| divisor count | 1 * 1 | tau |
| divisor sum | id * 1 | sigma |
| Mobius key fact | mu * 1 | eps |
| totient sum | phi * 1 | id |
| totient | mu * id | phi |

Values may grow quickly for general inputs; reduce modulo a prime when the statement asks.

### Example problem E1: two workshops

> **Problem.** Given `f(1..n)` and `g(1..n)`, print `f * g`. Then set `f(1) = 1` and print the convolution inverse of `f`.
>
> Limits: `n ≤ 16` and values between -4 and 4 in the tests.
>
> Example: `f = (1,1)`, `g = (1,1)` gives `1 2`, and the inverse of `(1,1)` is `1 -1`.

**Plan.** Loop over divisors and multiples; for the inverse, push finished values forward.

**Testing.** Both outputs were compared with loops that test divisibility.

**Contest version.**

{{code: NT-06/dirichlet.contest.cpp region=snippet}}

### Inversion in one line

Write `1` for the constant function. The key fact of lesson 1 says `mu * 1 = eps`, so `mu` is the inverse of `1`. If `F = f * 1`, then `F * mu = f * (1 * mu) = f * eps = f`. That is Mobius inversion, proved by associativity. The inverse routine applied to the constant function reproduces `mu`, a good unit test.

### Multiplicative functions

If `f` and `g` are multiplicative, so is `f * g`, because a divisor of `a·b` with `a, b` coprime splits uniquely into a divisor of each. Their inverses are multiplicative too. So a convolution of multiplicative functions can be computed by the linear sieve from its values at prime powers, in `O(n)`.

### Prefix sums of a convolution

The sum of `(f*g)(k)` for `k ≤ n` is the sum over `d` of `f(d)·G(n/d)`, where `G` is the prefix sum of `g`. Equal quotients group into blocks, as before. Solving this identity for the term `d = 1` gives a recursion for the prefix sum of one unknown function when the prefix sums of `g` and of `f * g` are easy. With `g = 1` and `f * g = id` that is the sublinear totient sum of the previous lesson; with `f * g = eps` it gives the Mertens function. This method is often called the Du sieve; it is described here, not coded.

### Worked example of the inverse

Take `f = (1, 2, 0, 3)`. Then `g(1) = 1`. `g(2) = -g(1)·f(2) = -2`. `g(3) = -g(1)·f(3) = 0`. `g(4) = -(g(1)·f(4) + g(2)·f(2)) = -(3 - 4) = 1`. Check at 4: `1·3 + (-2)·2 + 1·1 = 0`. ✓

### A related transform

Computing `F(n)` from `f` by looping primes and then multiples (adding `F(n/p)` into `F(n)` in increasing order) costs `O(n log log n)`, because each prime acts like one coordinate of a prefix sum. It only works when one side is the constant function or `mu`, but then it is much faster than the general loop.

### Worked example: proving an identity in one line

Claim: `sum of phi(d) · tau(n/d)` over the divisors of `n` is the sum of the divisors of `n`. Here `tau` counts divisors. A direct proof would be work. With convolutions:

- `tau = 1 * 1`, since every divisor pair counts once.
- `phi * 1 = id`.
- So `phi * tau = phi * 1 * 1 = id * 1`, and that is the sum of divisors.

Test with `n = 6`: `phi(1)·tau(6) + phi(2)·tau(3) + phi(3)·tau(2) + phi(6)·tau(1) = 4 + 2 + 4 + 2 = 12`, and `1 + 2 + 3 + 6 = 12`. ✓

Order and brackets do not matter, as with numbers. So write every function as a product of a few basic ones, `1`, `id`, `mu`, and cancel. `mu * 1` is the neutral element, so a `mu` removes a `1`. A small table is enough for nearly all tasks:

| function | as a product |
|:---|:---|
| number of divisors | `1 * 1` |
| sum of divisors | `id * 1` |
| `phi` | `id * mu` |
| neutral element `eps` | `mu * 1` |

### Worked example: adding up all divisor counts

How large is `tau(1) + tau(2) + … + tau(n)`? It is the number of pairs `(a, b)` with `a·b ≤ n`. Since `tau = 1 * 1`, for each `a` there are `n/a` values `b`. That takes `n` steps, or `2√n` with blocks.

There is an even shorter way, **the hyperbola method**. Every pair has at least one side up to `r = √n`. Count the pairs with `a ≤ r`, count those with `b ≤ r`, and subtract those with both.

For `n = 10`, `r = 3`: `2 · (10 + 5 + 3) - 3 · 3 = 36 - 9 = 27`. The list `1, 2, 2, 3, 2, 4, 2, 4, 3, 4` also adds up to 27. ✓

In general, for `h = f * g` with prefix sums `F` and `G`:

`H(n) = sum over a ≤ r of f(a)·G(n/a) + sum over b ≤ s of g(b)·F(n/b) - F(r)·G(s)`, with `r·s ≤ n < (r+1)(s+1)`.

With this you can get the prefix sums of a convolution at `n = 10^12` from those of the two parts.

### Worked example: convolution with 1, prime by prime

To compute `F = f * 1` for all numbers up to `N`, go through the primes. For each prime `p`, in increasing order of `i`: `F(i·p) += F(i)`.

Follow the number 12 with `f = 1` everywhere. At `p = 2`: `F(3) = 1`, then `F(6) = 1 + 1 = 2`, then `F(12) = 1 + F(6) = 3`. That counts the divisors 12, 6 and 3. At `p = 3`: `F(4)` stands at 3 (divisors 4, 2, 1), and `F(12) = 3 + 3 = 6`. These are all six divisors. ✓

**Why increasing order?** So that `F(6)` already contains the contribution of 3 when 12 is reached. That covers all powers of 2 in one pass. For the way back, `f = F * mu`, subtract, in **decreasing** order.

This is a prefix sum in many dimensions at once: each prime is one axis, and the exponent is the coordinate. The cost is the sum of `N/p` over all primes, about `N log log N`. For `N = 10^7` that is some 28 million additions, against more than 160 million with the loop over all multiples.

With it, a convolution "by gcd" or "by lcm" is easy too. For the lcm: transform both sequences with sums over divisors, multiply place by place, transform back. For the gcd use sums over multiples.

### Where the picture breaks

> [!picture] Where the factory differs
> The sum is over factors, not parts.
>
> | The picture says | What to remember |
> |---|---|
> | a set of trays and pieces | order of the pair matters in the sum |
> | sizes add up | sizes multiply: `d` times `n/d` |
> | styles are counts | values can be negative |
> | the other workshop can always be found | only if `f(1)` is invertible |

### Mistakes and misconceptions

> [!watch] Mixing it up with ordinary convolution
> At 6, the Dirichlet version takes the pairs with **product** 6: (1,6), (2,3), (3,2), (6,1). Polynomial multiplication takes the pairs with **sum** 6. An FFT computes the second kind, so it does not give divisor sums.

> [!watch] Letting the inner loop run to `n`
> For each `d`, `k` runs from 1 to `n`, and `h[d * k]` lies far behind the end. With a test `if (d * k <= n)` it is right, but quadratic. End the loop as soon as `d * k > n`: about `n ln n` steps.

> [!watch] Pushing a value before it is final
> When you invert a function, `g(i)` depends on all smaller divisors. If you pass it on to `2i, 3i, …` and divide by `f(1)` afterwards, the multiples got the unfinished value. First finish `g(i)`, then subtract its share.

> [!watch] Inverting with `f(1) = 0`
> At 1 the equation says `f(1) · g(1) = 1`. With `f(1) = 0` no `g(1)` can satisfy it, so there is no inverse. The program divides by zero, or prints something meaningless. Test it first.

> [!watch] Dividing by `f(1)` in whole numbers
> With `f(1) = 2`, `g(1)` is one half. Integer division gives 0, and then everything is 0. Modulo a prime you multiply by the inverse of 2 instead. Only for `f(1) = 1` or `-1` do the values stay whole.

> [!watch] Including the index 0
> Every number divides 0, so `h(0)` would be an endless sum. In the loop, `d = 0` leads to the multiples `0, 0, 0, …`, and it never ends. Start all loops at 1.

> [!watch] Writing into the input
> If `f` is replaced by `f * 1` on the spot from left to right, `f(2)` is already changed when it is used for `f(4)`. For `f = 1` you get at 4 the value 4 instead of 3. Use a new array, or go from large to small.

### Check yourself

**1. Compute by hand.** `(id * 1)(6)`.

<details class="answer">
<summary>Divisor sum</summary>

12: `1 + 2 + 3 + 6`, the sum of the divisors.

</details>

**2. True or false.** `f * g = g * f`.

<details class="answer">
<summary>Swap the partners</summary>

True. Swapping the roles of `d` and `n / d` only changes the order of the same terms.

</details>

**3. Predict.** Inverse of the constant 1.

<details class="answer">
<summary>Key fact</summary>

`mu`, because the sum of `mu` over the divisors of `n` is 1 for `n = 1` and otherwise 0.

</details>

**4. Find the bug.** `for k <= n: h[d*k] += f[d]*g[k]`

<details class="answer">
<summary>Range</summary>

`d * k` runs past `n` and writes outside. The condition must be `d * k <= n`.

</details>

**5. What changes if....** you want `f * f * f`?

<details class="answer">
<summary>Associativity</summary>

Convolve twice: first `f * f`, then the result with `f`. The order does not matter.

</details>

**6. Explain it back.** Why is the loop `n log n`?

<details class="answer">
<summary>Harmonic series</summary>

For each `d` the inner loop takes `n/d` steps. `n/1 + n/2 + … + n/n` is about `n ln n`, for `n = 10^6` some 14 million steps.

</details>

**7. Another by hand.** `(phi * 1)(12)`.

<details class="answer">
<summary>Totient sum</summary>

12. The sum of `phi` over the divisors of `n` is always `n`: `1 + 1 + 2 + 2 + 2 + 4`.

</details>

### Change one thing

Given `h` and `f`, find `g` with `f * g = h`. Predict. Run the inverse loop with `h(i)` in place of the identity: `g(i) = h(i) - pending(i)`.

### Variants and extensions

- **Solve `f * g = h` for `g`.** Go from small to large `n`: `g(n) = (h(n) − Σ f(d)·g(n/d)) / f(1)`, with the sum over `d > 1`.
- **Modulo a prime.** This needs only that `f(1)` has an inverse.
- **Joining with 1 or `μ`.** Do it prime by prime, like a prefix sum in many dimensions. That takes `n log log n` steps.
- **Prefix sums.** If `f * g` and `g` are easy to sum, the sum of `f` follows by recursion ([[NT-07.05]]).

### What to practise next

- Verify `phi * 1 = id` up to 20 by hand or code.
- Recover `mu` with the inverse routine.
- Continue with discrete logarithms.

### Quick recap

- Sum over factor pairs.
- Loop divisors then multiples.
- `eps` is the identity.
- Inversion is the inverse of 1.
