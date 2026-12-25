---
id: ALG-01.02
title: "Linear recurrences as matrix powers (Fibonacci in O(log n))"
level: L5
hard: false
prereqs: [ALG-01.01]
cues: ["n up to 10^18", "nth term of a linear recurrence", "Fibonacci modulo", "companion matrix", "fast exponentiation of a matrix", "each term is a combination of previous terms"]
---

> [!story] The staircase with a billion billion steps
> A climber takes one or two stairs at a time. How many ways are there to climb `n` stairs? For `n = 10` it is a short sum. The staircase in this story has `10^18` stairs.
>
> Each answer is the sum of the two before it. Adding one at a time would take longer than the age of the universe. Squaring takes sixty steps.

When each term is a fixed combination of the previous `d` terms, one step of the sequence is one multiplication by a fixed matrix. Then term `n` is a matrix power, which needs `O(log n)` products.

### The picture: a conveyor of recent values

> [!picture] Shift and compute
> Keep a little window with the last `d` values. One turn of the wheel computes a new value from the window and shifts the others down.
>
> | On the conveyor | In the matrix |
> |---|---|
> | the window | a column vector of `d` terms |
> | computing the new value | the top row holds the coefficients |
> | shifting the old ones | ones just below the diagonal |
> | `n` turns | `T^n` |
> | doubling the turns | squaring the matrix |

![Powers one, two, four and eight of a matrix; the second and eighth multiply to the tenth.](img/recurrence.svg)

### The idea in plain words

**State = last** `d` **values.** For Fibonacci the state is `(F(n), F(n-1))`. The next state is `(F(n) + F(n-1), F(n))`, which is a matrix times the state.

**Power by squaring.** Write `n` in binary. Square the matrix repeatedly and multiply in the powers for the set bits.

### A tiny example by hand

The Fibonacci matrix is `[[1,1],[1,0]]`.

> [!pause] Before the table: predict
> Which powers of the matrix multiply together to make the tenth power?

{{trace: ALG-01/recurrence.trace.md}}

`10 = 8 + 2`, so only two of the powers are multiplied into the result. The top-right entry is `F(10) = 55`. The whole computation used four squarings and two multiplications.

### The precise version

For `f(n) = c_1 f(n-1) + ... + c_d f(n-d)` with given `f(0) .. f(d-1)`:

The **companion matrix** `T` has the coefficients in its first row and ones at `T[i][i-1]`. Then

`(f(n), ..., f(n-d+1))^T = T^(n-d+1) (f(d-1), ..., f(0))^T`.

{{code: ALG-01/recurrence.teach.cpp region=solve}}

Rules to remember:

1. **If** `n < d`**, answer directly** from the initial values.
2. **The exponent is** `n - d + 1`**,** not `n`.
3. **Start vector order matches the state:** newest first.
4. **Reduce inputs modulo** `M` before using them.

### Why it works

**In one breath.** One application of `T` advances the window by one term, and matrix powers apply it repeatedly.

**Proof.** Let `s_n = (f(n), ..., f(n-d+1))`. The first row of `T s_{n-1}` is `sum c_j f(n-j) = f(n)`. Row `i > 0` picks entry `i-1` of `s_{n-1}`, which is `f(n-i)`, the required entry of `s_n`. So `T s_{n-1} = s_n`. By induction, `s_n = T^(n-d+1) s_{d-1}`. Exponentiation by squaring computes the power correctly because multiplication is associative.

**Check on the tiny example.** For Fibonacci with `f(0)=0, f(1)=1`: `s_10 = T^9 (1, 0)`, whose top entry is `T^9[0][0] = 55`. ✓

### What it costs

`O(d^3 log n)` time and `O(d^2)` memory. For `d = 2` and `n = 10^18`, about 60 squarings of 8 multiplications: under a thousand operations. For `d = 100`, about `60 * 10^6`, still fine.

| method | time | limit on `n` |
|:---|:---|:---|
| loop | `O(n d)` | about `10^8` |
| matrix power | `O(d^3 log n)` | `10^18` and beyond |
| Kitamasa | `O(d^2 log n)` | large `d` |

### Example problem E1: the recurrence

> **Problem.** Given `d`, `n`, the coefficients and the first `d` terms, print `f(n)` modulo `10^9 + 7`.
>
> Limits: `1 ≤ d ≤ 10`, `0 ≤ n ≤ 10^18`.
>
> Example: Fibonacci, `d = 2`, coefficients `1 1`, start `0 1`, `n = 90`.

**Plan.** Build the companion matrix, raise it to `n - d + 1`.

**Testing.** The program was compared with the simple loop for `n` up to 300 and random coefficients.

**Contest version.**

{{code: ALG-01/recurrence.contest.cpp region=snippet}}

### Recurrences with extra terms

**A constant.** `f(n) = a f(n-1) + b`. Add a state entry that is always 1: the matrix is `[[a, b], [0, 1]]`.

**A term in** `n`**.** `f(n) = f(n-1) + n`. Add `n` and `1` to the state: `n` increases by adding the constant entry.

**A running sum.** `S(n) = f(0) + ... + f(n)`. Add a row `S(n) = S(n-1) + f(n)`, using the same coefficients as `f(n)` to express it in old values.

**Two sequences** that feed each other go in one larger state.

The rule is: put in the state everything the next step needs, so that the next state is a **linear** function of it. Products of two state entries are not linear and do not fit.

### Worked example: tiling with a constant

`f(n) = 2 f(n-1) + 3`, `f(0) = 1`. The matrix is `[[2,3],[0,1]]` and the state `(f, 1)`. Stepping: `1, 5, 13, 29`. The square of the matrix is `[[4, 9], [0, 1]]`, and applied to `(1, 1)` gives `13 = f(2)`. ✓

### Fast doubling for Fibonacci

There is a neat identity: `F(2k) = F(k) (2 F(k+1) - F(k))` and `F(2k+1) = F(k)^2 + F(k+1)^2`. Recursing on `n/2` gives `F(n)` with a handful of multiplications per level. It is the matrix method with the redundant entries removed. With `k = 5`: `F(5) = 5`, `F(6) = 8`, so `F(10) = 5 * (16 - 5) = 55`. ✓

### Sum of powers as a recurrence

`S(n) = 1 + x + x^2 + ... + x^n` satisfies `S(n) = x S(n-1) + 1`, so it is a two-state matrix power even when `x - 1` has no inverse modulo `M`. That is the safe way to sum a geometric series under any modulus, and the same idea sums powers of a matrix.

### Worked example: a recurrence with a growing term

`f(n) = f(n-1) + 2 f(n-2) + 3n`, with `f(0) = 0` and `f(1) = 1`. The term `3n` changes at every step, so it must live in the state. Take the state `(f(n), f(n-1), n, 1)` and ask for each entry of the next state how to make it from the old ones.

- `f(n+1) = f(n) + 2 f(n-1) + 3(n+1)`, so the row is `1, 2, 3, 3`. The last 3 comes from `3 · 1`.
- `f(n)` is the old first entry: `1, 0, 0, 0`.
- `n + 1`: `0, 0, 1, 1`.
- `1`: `0, 0, 0, 1`.

Start with `n = 1`: the state is `(1, 0, 1, 1)`.

| step | state | first entry by the matrix | by the formula |
|:---:|:---|:---|:---|
| to `n = 2` | `(1, 0, 1, 1)` | `1 + 0 + 3 + 3 = 7` | `1 + 0 + 6 = 7` |
| to `n = 3` | `(7, 1, 2, 1)` | `7 + 2 + 6 + 3 = 18` | `7 + 2 + 9 = 18` |
| to `n = 4` | `(18, 7, 3, 1)` | `18 + 14 + 9 + 3 = 44` | `18 + 14 + 12 = 44` |

For `f(n)` you need the power `T^(n-1)`, since the start state already stands at 1.

The recipe for other extra terms is the same. For `n²` keep `n²`, `n` and `1`, because `(n+1)² = n² + 2n + 1`. For `5^n` keep `5^n`, whose next value is five times the old one. For `n · 5^n` keep `n · 5^n` and `5^n`. Each extra term brings along everything that is needed to move it on.

### Remainders repeat

Look at the last digits of the Fibonacci numbers: `0, 1, 1, 2, 3, 5, 8, 3, 1, 4, 5, 9, 4, 3, 7, 0, …`. After 60 steps the pair `0, 1` returns, and from there everything repeats. So the last digit of `F(10^18)` is the last digit of `F(10^18 mod 60)`.

**Why must it repeat?** The next value depends only on the last two. Modulo `m` there are only `m²` different pairs. After at most `m²` steps some pair appears for the second time, and from there on the sequence runs as before. And since you can also calculate **backwards**, `F(n-2) = F(n) - F(n-1)`, the first pair to return is the very first one.

| modulus | 2 | 3 | 5 | 7 | 10 | 100 |
|:---|:---:|:---:|:---:|:---:|:---:|:---:|
| period | 3 | 8 | 20 | 16 | 60 | 300 |

For a small modulus, finding the period by a loop is the shortest solution of all. For `10^9 + 7` the period may be huge, and the matrix is the right tool. The period helps in one more place: in towers such as "`F(F(n))` modulo `m`". The inner value must be known modulo the **period** of `m`, not modulo `m`.

**A question to test yourself.** The last digit of `F(100)`? The period for 10 is 60, and `100 mod 60 = 40`. For the last digit of `F(40)` you can use that `F(40)` is `102334155`. So the last digit of `F(100)` is 5. The full number is `354224848179261915075`. ✓

### Where the picture breaks

> [!picture] Where the conveyor stops working
> The rule must be the same at every turn, and linear.
>
> | The picture says | What to remember |
> |---|---|
> | the same machine each turn | coefficients that depend on `n` in a complicated way do not fit |
> | linear mixing | `f(n-1) * f(n-2)` is not allowed; exponents may be, by taking logs |
> | a short window | if `d` is thousands, `d^3` is too slow |
> | exact numbers | answers are given modulo something |

### Mistakes and misconceptions

> [!watch] Using the exponent `n`
> The start vector already holds F(1) and F(0). For `n = 10`, ten further steps lead to F(11) = 89 instead of 55. With `d` start values you need `n - d + 1` steps. Test with `n = d`, where exactly one step is right.

> [!watch] Start values in the wrong order
> The top row of the matrix to the power 9 is `55 34`. Together with (F(1), F(0)) = (1, 0) it gives 55. With (0, 1) you get 34. The state has the **newest** value first, because the top row computes the next one from it.

> [!watch] Not treating `n < d` separately
> For F(0) the exponent is -1. The loop `for (; e; e >>= 1)` never ends, because -1 shifted to the right stays -1. Return the given start value for `n < d`.

> [!watch] Starting the result with zeros
> Zero times any matrix is zero, so each answer is 0. The result must start with the matrix that changes nothing: 1 on the diagonal. It plays the role of the 1 in ordinary fast powers.

> [!watch] A recursion that does not halve
> `power(T, e) = power(T, e - 1) * T` is correct and takes `e` multiplications. For 10^18 it never ends. Also bad: calling `power(T, e / 2)` twice instead of storing it once. Square one stored result.

> [!watch] Negative coefficients
> For `f(n) = f(n-1) - f(n-2)` with 1, 1 the values go on 0, -1, -1, 0. C++ keeps the remainder of -1 negative, and the judge expects `MOD - 1`. Add `MOD` to each negative coefficient before you build the matrix.

> [!watch] Dropping a constant term
> `f(n) = f(n-1) + 2` with `f(0) = 1` gives 1, 3, 5. A state with only `f(n-1)` has no place for the 2, and the values stay at 1. Add a component that is always 1: the state is `(f(n), 1)` and the matrix `[[1,2],[0,1]]`.

### Check yourself

**1. Predict.** `f(n) = f(n-1) + f(n-2)` with `f(0) = 2, f(1) = 1`: `f(4)`?

<details class="answer">
<summary>Lucas numbers</summary>

`7`. Each value is the sum of the two before it: 2, 1, 3, 4, 7.

</details>

**2. True or false.** The matrix for a recurrence of order 3 is `3 x 3`.

<details class="answer">
<summary>Window size</summary>

True. The state holds the last three values, and each new one is a sum over these three.

</details>

**3. Find the bug.** `while (e) { if (e & 1) r = r * b; b = b * b; e >>= 2; }`

<details class="answer">
<summary>Shift</summary>

`e >>= 2` skips every second binary digit. Shift by 1, so that each digit meets its own square.

</details>

**4. What changes if...** the recurrence adds `n^2`?

<details class="answer">
<summary>More state</summary>

Carry `n^2`, `n` and `1` in the state. Each of them follows from the old three by additions, for example `(n+1)^2 = n^2 + 2n + 1`.

</details>

**5. Compute by hand.** `T^2` for the Fibonacci matrix.

<details class="answer">
<summary>Row by column</summary>

`[[2,1],[1,1]]`. With `T = [[1,1],[1,0]]`, the first entry is `1·1 + 1·1 = 2`.

</details>

**6. Explain it back.** Why is the work logarithmic?

<details class="answer">
<summary>Binary</summary>

One squaring for each binary digit of the exponent, and at most one more multiplication. For `10^18` that is about 60 digits.

</details>

### Worked example: order three by hand

Take `f(n) = f(n-1) + f(n-3)` with `f(0) = f(1) = f(2) = 1`. The matrix is

`[[1, 0, 1], [1, 0, 0], [0, 1, 0]]`.

The state at `n = 2` is `(1, 1, 1)`. One step gives `(1+0+1, 1, 1) = (2, 1, 1)`, so `f(3) = 2`. The next gives `(3, 2, 1)`, so `f(4) = 3`; then `(4, 3, 2)`, `f(5) = 4`; then `(6, 4, 3)`, `f(6) = 6`.

Each step used the matrix once. A power does the same steps in bulk.

### How to check a matrix before powering

Multiply it once by the state by hand and confirm that you get the next state. If the first step is right, all are right. Most errors are a coefficient in the wrong column.

### Where the sizes come from

The order of the recurrence is the reach back, not the number of terms. `f(n) = f(n-5)` has one term and order five, so its matrix is `5 x 5`, mostly zeros. When a recurrence has gaps, the zeros must still be there.

### Change one thing

You want `f(n)` for many different `n`. Predict a saving. Precompute `T^(2^i)` once, then for each query apply the powers to the start **vector**, at `d^2` per bit.

### Variants and extensions

- **Kitamasa and Bostan–Mori.** For a recurrence with thousands of terms the matrix is too big. These methods work with polynomials instead ([[ALG-05.05]]).
- **Periods modulo m.** A state modulo `m` has finitely many values, so the sequence must repeat in the end. For small `m`, find the period and reduce `n`.
- **Affine maps.** `x ↦ a·x + b` is a 2 × 2 matrix. Stored in a segment tree, a range of such maps can be combined ([[DS-09.03]]).
- **Fast doubling.** `F(2k) = F(k)·(2F(k+1) − F(k))` and `F(2k+1) = F(k)² + F(k+1)²`. Two numbers replace the whole matrix.

### What to practise next

- Write the matrix for `f(n) = f(n-1) + f(n-3)`.
- Implement fast doubling.
- Continue with counting walks.

### Quick recap

- State = last `d` terms.
- Companion matrix: coefficients on top, ones below.
- Exponent `n - d + 1`.
- `O(d^3 log n)`.
