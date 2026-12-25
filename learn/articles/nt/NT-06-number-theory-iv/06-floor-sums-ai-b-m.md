---
id: NT-06.06
title: "Floor sums Σ⌊(ai+b)/m⌋"
level: L6
hard: false
prereqs: [NT-06.05]
cues: ["floor sum", "sum of floor((a i + b) / m)", "lattice points under a line", "Euclid like recursion", "count multiples along a line"]
---

> [!story] The stair carpet
> A carpenter builds a long ramp of crates. Column number `i` can hold as many whole crates as fit under a straight roof whose height at `i` is `(a·i + b)/m`.
>
> The total number of crates is a sum of rounded-down fractions. With a billion columns, adding them one by one is too slow. But the pile of crates can be counted by **rows** instead of columns, and counting by rows is the same problem again with a smaller, turned-around roof.

The **floor sum** `S = Σ floor((a·i + b)/m)` for `i` from 0 to `n - 1` counts lattice points under a line. It is computed in `O(log)` steps by an algorithm with the same shape as Euclid's.

### The picture: count the dots sideways

> [!picture] Columns become rows
> Swapping the roles of the two axes swaps the slope and the modulus.
>
> | In the loft | In the sum |
> |---|---|
> | a column | an index `i` |
> | crates in the column | `floor((a·i+b)/m)` |
> | whole-step parts of the roof | `a // m` and `b // m` |
> | counting layer by layer | exchanging the two axes |
> | a roof lower than one crate | the stopping condition |

![Remove whole steps first; what is left has slope and height below 1.](img/floor.svg)

### The idea in plain words

Two moves, repeated. **Peel:** if the slope is at least 1 or the start height at least 1, add the whole parts by a formula and keep the remainders. **Flip:** count the remaining points by rows; the new problem has modulus `a` and slope `m`. The pair `(m, a)` shrinks like in Euclid's algorithm.

### A tiny example by hand

Sum `floor((6i + 3)/10)` for `i = 0, 1, 2, 3`.

> [!pause] Before the table: predict
> What are the four terms?

> [!pause] Predict the flip
> How many rows does this pile have?

<details class="answer">
<summary>Then check</summary>

`top = 6·4 + 3 = 27`, and `27 // 10 = 2` rows. So the flipped problem has only two terms.

</details>

{{trace: NT-06/floor.trace.md}}

0, 0, 1 and 2, for a total of 3.

### The precise version

With `n ≥ 0`, `m ≥ 1`, `a, b ≥ 0`: while `n > 0`, if `a ≥ m` add `(a // m)·n(n-1)/2` and reduce `a`; if `b ≥ m` add `(b // m)·n` and reduce `b`. Let `top = a·n + b`. If `top < m`, stop. Otherwise continue with `n = top // m`, `b = top % m`, and `m` and `a` exchanged.

{{code: NT-06/floor.teach.cpp region=solve}}

Rules to remember:

1. **Indices run from 0 to** `n - 1`**.**
2. **Peel before flipping,** so `a < m` and `b < m`.
3. **Compute** `n(n-1)/2` **before multiplying** by the quotient.
4. **Negative** `a` **or** `b` must be shifted to non-negative first.

### Why it works

**In one breath.** Each round either finishes or replaces the pair `(m, a)` by `(a, m mod a)`-style values, so the number of rounds is logarithmic.

**In more detail.** **Peel.** If `a = q·m + r`, then `floor((a·i+b)/m) = q·i + floor((r·i+b)/m)`, and the sum of `q·i` is `q·n(n-1)/2`. The same with `b` gives `q·n`.

**Flip.** Now `a < m` and `b < m`. The sum counts pairs `(i, k)` with `0 ≤ i < n`, `k ≥ 1` and `k·m ≤ a·i + b`. Let `K = top // m`, an upper bound on `k`. Number the rows from the top: `k = K - t` with `t` from 0 to `K - 1`. The condition becomes `i ≥ (k·m - b)/a`, so the number of valid `i` in the row is `n` minus the ceiling of `(k·m - b)/a`. With `k = K - t` and `K·m = top - (top % m)`, that count equals `floor((m·t + top % m)/a)`. So the new sum has `K` terms, slope `m`, offset `top % m` and modulus `a`.

**Termination.** After a flip the next peel replaces the slope `m` by `m mod a`, so the pair follows Euclid's algorithm.

**Check on the tiny example.** `n=4, m=10, a=6, b=3`: flip to `n=2, m=6, a=10, b=7`; peel adds `1 + 2`; the rest contributes 0. Total 3. ✓

### What it costs

`O(log(min(a, m)))` rounds, each a few divisions; `O(1)` memory.

| `n` | direct loop | floor sum |
|---:|---:|---:|
| 1,000 | 1,000 steps | under 20 rounds |
| `10^9` | `10^9` steps | about 45 rounds |
| `10^12` | impossible | about 60 rounds |

The answer is about `a·n²/(2m)`. With `n, m ≤ 10^9` and `a < m` it fits in 64 bits; larger inputs need 128-bit arithmetic.

### Example problem E1: crates under the roof

> **Problem.** Answer `q` queries `n m a b`: the sum of `floor((a·i+b)/m)` for `0 ≤ i < n`.
>
> Limits: `n ≤ 50`, `m ≤ 40`, `a, b ≤ 90` in the tests; up to about `10^9` for the program.
>
> Example: `n = 4, m = 10, a = 6, b = 3` gives 3.

**Plan.** Peel whole parts, flip the axes, repeat.

**Testing.** Every query was compared with adding the terms one at a time, including zero slope and zero terms.

**Contest version.**

{{code: NT-06/floor.contest.cpp region=snippet}}

### Sum of remainders

Since `x mod m = x - m·floor(x/m)`, the sum of `(a·i+b) mod m` equals `a·n(n-1)/2 + b·n - m·floorSum(n, m, a, b)`. Many problems that ask about remainders along an arithmetic progression reduce to this.

### Counting residues in a window

The number of `i < n` with `(a·i+b) mod m ≥ L` equals `floorSum(n, m, a, b + m - L) - floorSum(n, m, a, b)`, for `0 ≤ L ≤ m`. Each term of the difference is 1 exactly when adding `m - L` pushes the value past the next multiple of `m`. With it, a binary search over `n` finds the first index whose remainder falls in a window.

### Negative coefficients

If `a < 0`, replace it by `a2 = a mod m` in `[0, m)` and subtract `n(n-1)/2·(a2 - a)/m`. Handle `b < 0` the same way, subtracting `n·(b2 - b)/m`. After that the loop applies unchanged. The library function `atcoder::floor_sum` performs exactly these shifts; it was not compiled in this topic.

### Lattice points under a segment

The number of integer points strictly above the x-axis and on or below the line from `(0, b/m)` with slope `a/m`, for columns `0 .. n-1`, is the floor sum itself. Counting points inside a triangle with rational corners is a difference of such sums, which connects this lesson to Pick's theorem in geometry.

### Worked example of a peel

`n = 5, m = 3, a = 7, b = 4`. The terms are `floor((7i+4)/3)` for `i = 0..4`: 1, 3, 6, 8, 10, total 28. Peel: `a // m = 2` adds `2·10 = 20` and leaves `a = 1`; `b // m = 1` adds `5` and leaves `b = 1`. The rest is `floor((i+1)/3)`: 0, 0, 1, 1, 1, total 3. And `20 + 5 + 3 = 28`. ✓

### Higher powers

Sums such as `Σ floor(..)²` or `Σ i·floor(..)` follow the same peel and flip with three quantities carried together. This general form is often called the universal Euclidean algorithm; it is mentioned here and not coded.

### Worked example: a complete run

How many pairs `x, y ≥ 0` satisfy `3x + 5y ≤ 20`? For each `y` from 0 to 4 there are `floor((20 - 5y)/3) + 1` values of `x`. The slope is negative, so count `y` from the other end: with `y = 4 - i` the term becomes `floor(5i/3) + 1`.

So the answer is 5 plus the floor sum with `n = 5, m = 3, a = 5, b = 0`.

- **Peel.** `5 = 1·3 + 2`. The whole part gives `1 · (0+1+2+3+4) = 10`. Remaining: `a = 2`.
- **Flip.** The line `(2i + 0)/3` reaches `2·5 / 3 = 10/3` at `i = 5`: 3 full rows, remainder 1. The new question is `n = 3, m = 2, a = 3, b = 1`.
- **Peel.** `3 = 1·2 + 1` gives `1 · (0+1+2) = 3`. Remaining: `a = 1, b = 1`, terms `floor((i+1)/2)`.
- **Flip.** The line reaches `(1·3 + 1)/2 = 2` full rows, remainder 0. New: `n = 2, m = 1, a = 2, b = 0`. The peel gives `2 · (0+1) = 2`, and nothing remains.

Total `10 + 3 + 2 = 15`. Directly: `0 + 1 + 3 + 5 + 6 = 15`. ✓ With the 5 that makes 20 pairs.

The pairs `(a, m)` ran through `(5, 3), (3, 2), (2, 1)`. That is Euclid's algorithm on 5 and 3. So the number of rounds is logarithmic, even for `n = 10^9`.

### Worked example: the first hit in a window

Which is the smallest `i` with `7i mod 10` equal to 1 or 2? The remainders run `0, 7, 4, 1, 8, 5, 2, 9, 6, 3`, so `i = 3`. For numbers near `10^9` you cannot list them.

But you can **count** how many `i < n` hit the window, with two floor sums: the number of `i < n` with `(a·i + b) mod m ≥ L`, minus that with `≥ R + 1`. This count never falls as `n` grows. So search by halving for the smallest `n` with count 1. That is 30 halvings with 30 rounds each, about 2,000 steps.

Counting plus halving is a pattern worth keeping. Whenever "how many before `n`?" is easy, "which is the first?" is easy too.

### Where it appears without being named

- Lattice points in a triangle or below a line.
- "How often does a clock with step `a` stand in the marked part?"
- Sums of remainders such as `(a·i) mod m`.
- Two-colour patterns like `floor(i·a/m)` odd or even: since `x mod 2 = x - 2·floor(x/2)`, take one floor sum with `m` and one with `2m`.

### Where the picture breaks

> [!picture] Where the loft differs
> The roof is exact, not physical.
>
> | The picture says | What to remember |
> |---|---|
> | crates are counted by hand | whole parts are added by formula |
> | turn the pile on its side | the new offset is the leftover `top % m` |
> | the roof rises | a negative slope must be shifted first |
> | the pile ends at column `n` | columns are `0 .. n-1` |

### Mistakes and misconceptions

> [!watch] Adding the term for `n` as well
> The function sums `i = 0, …, n - 1`. For "from 0 to `n`" you must call it with `n + 1`. For `Σ floor(i / 2)` with `i ≤ 6` the call with 6 gives 6, but the answer is 9.

> [!watch] Arguments in another order
> Here the order is `n, m, a, b`: number, modulus, slope, start. In other libraries `a` comes before `m`. With swapped values the program still prints a number. Test with a sum you know: `n = 4, m = 10, a = 6, b = 3` gives 3.

> [!watch] Overflow of `(n - 1) · n`
> For `n = 4·10^9` the product is 1.6·10^19, more than a signed 64-bit number holds. Halving afterwards comes too late. Use `__int128`, or halve the even factor first.

> [!watch] Calling it with a negative `b`
> For `i = 0`, `b = -1` and `m = 5` the floor is -1, but C++ computes `-1 / 5 = 0`. Raise `b` by a multiple of `m`, here to 4, and subtract that multiple's share from the result: `n · 1`.

> [!watch] Swapping only `a` and `m`
> After the flip you count rows instead of columns. There are `(a·n + b) / m` rows, and the new start height is the remainder of `a·n + b`. If `n` and `b` stay as they were, you sum a different pile. Work through the example with 4 terms and 2 rows.

> [!watch] Computing the terms as decimals
> `floor((double)x / m)` is wrong when `x` is above 2^53 and the quotient lies just below a whole number: it is rounded up. The error is only 1, and therefore hard to see. Stay with whole numbers.

> [!watch] Flipping when the slope is already 0
> When `a = 0`, a flip would make 0 the new modulus, and the next step divides by it. After peeling, a pile with less than one row is empty: stop as soon as `(a·n + b) / m` is 0. Also check that the statement promises `m ≥ 1`.

### Check yourself

**1. Predict.** Floor sum with `a = 0, b = 0`.

<details class="answer">
<summary>All terms</summary>

0. Every term is `floor(0 / m)`.

</details>

**2. Compute by hand.** `Σ floor(i/2)` for `i < 6`.

<details class="answer">
<summary>List them</summary>

0+0+1+1+2+2 = 6.

</details>

**3. True or false.** The number of rounds grows with `n` linearly.

<details class="answer">
<summary>Euclid</summary>

False. The coefficients `a` and `m` change as in Euclid's algorithm, so the number of rounds grows with their logarithm. `n` may be huge.

</details>

**4. Find the bug.** `total += n*(n+1)/2*(a/m);`

<details class="answer">
<summary>Range of i</summary>

The sum runs over `i = 0` to `n − 1`, so the sum of all `i` is `(n − 1) · n / 2`. The version with `n + 1` counts one column too many.

</details>

**5. What changes if....** you need the sum of remainders?

<details class="answer">
<summary>Identity</summary>

A remainder is `x − m · ⌊x/m⌋`. Add up both parts: `a · n(n−1)/2 + b · n − m · S`, where `S` is the floor sum.

</details>

**6. Explain it back.** Why peel first?

<details class="answer">
<summary>Condition for flipping</summary>

The exchange of rows and columns counts the points under a flat line. That is proved for `a < m` and `b < m`. The whole parts are removed first and counted with a formula.

</details>

**7. Shift.** Replace `b = -1` with `m = 5`.

<details class="answer">
<summary>Modulo</summary>

Use `b = 4` and subtract `n` at the end. `⌊(x − 1)/5⌋ = ⌊(x + 4)/5⌋ − 1` for every `x`, so each of the `n` terms is 1 too large.

</details>

### Change one thing

Count pairs `x, y ≥ 0` with `3x + 5y ≤ 10^12`. Predict. For each `y` there are `floor((10^12 - 5y)/3) + 1` values of `x`; reverse the order of `y` to make the slope positive, then call the floor sum.

### Variants and extensions

- **Sum of remainders.** `(ai + b) mod m = ai + b − m·⌊(ai + b)/m⌋`. So one floor sum is enough.
- **Remainders in a window.** The number of `i` with `(ai + b) mod m < c` is a difference of two floor sums: with `b + m` and with `b + m − c`.
- **Points in a triangle.** `⌊(ai + b)/m⌋` counts points above place `i` and up to the line. The sum counts the whole triangle.
- **With factors.** Sums such as `Σ i·⌊(ai + b)/m⌋` use the same Euclid steps with more values per step ([[NT-08.05]]).

### What to practise next

- Peel and flip `n=5, m=7, a=3, b=1` by hand.
- Add the negative-coefficient wrapper and test it.
- Then take the practice pack.

### Quick recap

- Peel whole parts.
- Flip axes when `a` and `b` are below `m`.
- Logarithmic rounds.
- Watch the 64-bit range.
