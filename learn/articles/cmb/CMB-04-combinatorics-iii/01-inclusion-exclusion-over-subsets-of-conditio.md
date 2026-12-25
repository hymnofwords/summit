---
id: CMB-04.01
title: "Inclusion–exclusion over subsets of conditions"
level: L5
hard: false
prereqs: [GR-03]
cues: ["count numbers divisible by none of", "at least one of these conditions", "inclusion exclusion over bitmasks", "count with forbidden properties", "up to 18 conditions", "surjections", "alternating sum over subsets"]
---

> [!story] The school raffle
> A raffle drum holds tickets numbered 1 to a billion billion. A ticket is **unlucky** if its number is divisible by 2, or by 3, or by 5, or by any of a short list of other numbers. The organiser wants to know how many lucky tickets there are.
>
> Checking tickets one by one would outlast the school. But counting the tickets divisible by 6, say, is a single division.

The question "how many have **none** of these properties" is hard. The question "how many have **all** of this chosen set of properties" is often easy. Inclusion–exclusion turns the second kind of answer into the first.

### The picture: overlapping rugs

> [!picture] Measuring the floor not covered
> Rugs lie on a floor, overlapping. To find the bare floor, start with the whole floor and subtract every rug. Where two rugs overlap you subtracted twice, so add the overlap back. Where three overlap you added back too much, so subtract it again.
>
> | On the floor | In the counting |
> |---|---|
> | the whole floor | all objects |
> | one rug | objects with property `i` |
> | two rugs overlapping | objects with `i` and `j` |
> | the bare floor | objects with no property |
> | alternate adding and subtracting | sign `(-1)^(size of set)` |

![Numbers from 1 to 30, with those divisible by none of 2, 3 and 5 highlighted.](img/exclude.svg)

### The idea in plain words

**Pick a set of properties.** Count the objects that have at least those. Add if the set has an even size, subtract if odd. Do this for every set, including the empty one.

An object with exactly `m` of the properties is counted once for each subset of those `m`: `C(m,0) - C(m,1) + C(m,2) - ...`. That total is `0` unless `m = 0`, when it is `1`. So only the clean objects survive.

### A tiny example by hand

How many numbers from 1 to 30 are divisible by none of 2, 3 and 5?

> [!pause] Before the table: predict
> How many multiples of 6 are there up to 30? Of 30?

{{trace: CMB-04/exclude.trace.md}}

The signed total is `8`. The numbers are `1, 7, 11, 13, 17, 19, 23, 29`.

Follow three numbers through the table to see why the signs work:

- **7** meets no condition. It is counted in the first row and never again, so it stays at 1.
- **12** is divisible by 2 and by 3. It is counted once, taken away twice, and given back once: `1 - 2 + 1 = 0`.
- **30** meets all three conditions: `1 - 3 + 3 - 1 = 0`.

Every unwanted number ends at zero, however many conditions it meets. The rows add up to `30 - 31 + 10 - 1 = 8`.

### The precise version

Let `A_i` be the set of objects with property `i`, for `i = 1..k`. Then the number with none is

`sum over subsets S of {1..k} of (-1)^|S| x |objects with all properties in S|`.

For divisibility, having all of `S` means being divisible by `lcm(S)`, and there are `floor(N / lcm(S))` such numbers up to `N`.

{{code: CMB-04/exclude.teach.cpp region=solve}}

Rules to remember:

1. **Loop over all** `2^k` **masks,** including zero.
2. **The sign is the parity of the number of chosen bits.**
3. **The joint count uses the lcm,** not the product.
4. **Stop growing the lcm** once it exceeds `N`, or it overflows.

### Why it works

**In one breath.** Each object is counted `(1 - 1)^m` times, where `m` is how many properties it has.

**Proof.** Fix an object with exactly the properties in a set `T`, `|T| = m`. It is counted in the term for `S` exactly when `S` is a subset of `T`. Its total weight is the sum over subsets `S` of `T` of `(-1)^|S|`, which groups into `sum_j C(m, j) (-1)^j = (1 - 1)^m`. That is `0` for `m >= 1` and `1` for `m = 0`. So the whole sum counts each clean object once and every other object zero times.

**Check on the tiny example.** The number 30 has all three properties: its weight is `1 - 3 + 3 - 1 = 0`. The number 7 has none: weight `1`. ✓

### What it costs

`O(2^k x k)` time and `O(k)` memory. With `k = 18` that is about 4.7 million gcd steps. With `k = 30` it is over a billion subsets, too many.

| `k` | subsets |
|:---:|:---:|
| 10 | 1,024 |
| 18 | 262,144 |
| 25 | 33 million |

Pruning helps: once the lcm passes `N`, every superset contributes zero, so a depth-first search over subsets can cut off whole branches.

### Example problem E1: the raffle

> **Problem.** Count the integers in `[1, N]` divisible by none of `d_1, ..., d_k`.
>
> Limits: `1 ≤ N ≤ 10^18`, `0 ≤ k ≤ 18`, `1 ≤ d_i ≤ 10^9`.
>
> Example: `N = 30` with `2, 3, 5` gives `8`; `N = 100` with `4, 6, 10` gives the count of numbers missing all three.

**Plan.** Every mask: compute the capped lcm, add or subtract `N / lcm`.

**Testing.** The program was compared with a loop over every number up to 3000, with up to six divisors, including `1`.

**Contest version.**

{{code: CMB-04/exclude.contest.cpp region=snippet}}

**Edge cases.** With `k = 0` the answer is `N`. A divisor `1` makes every number unlucky: the sum is `0`.

### The same shape elsewhere

The template needs only two things: a list of properties, and a fast count of objects having all of a chosen set.

**Surjections.** How many ways to put `n` distinct balls into `k` boxes with none empty? Property `i` is "box `i` is empty". Choosing `j` boxes to be empty leaves `(k - j)^n` placements, so the answer is `sum_j (-1)^j C(k, j) (k - j)^n`. For `n = 3, k = 2`: `8 - 2 + 0 = 6`.

**Derangements.** Property `i` is "position `i` holds value `i`". Fixing `j` positions leaves `(n - j)!` arrangements, so `D_n = sum_j (-1)^j C(n, j) (n - j)!`. For `n = 4`: `24 - 24 + 12 - 4 + 1 = 9`.

**Grid with forbidden cells.** For paths, grouping by the first forbidden cell is faster, see [[DP-06.03]]: the order of cells along a path gives something better than all subsets.

In the last two examples the count depends only on the **size** of the set, so the `2^k` loop collapses into a loop over `j`. Always look for that.

### At least one, and exactly m

"At least one property" is the total minus "none". "Exactly `m` properties" needs one more step: if `S_j` is the sum of joint counts over all sets of size `j`, then the number with exactly `m` is `sum_{j >= m} (-1)^(j-m) C(j, m) S_j`. For the raffle up to 30: `S_0 = 30`, `S_1 = 15 + 10 + 6 = 31`, `S_2 = 5 + 3 + 2 = 10`, `S_3 = 1`. Exactly one: `31 - 2 * 10 + 3 * 1 = 14`. Exactly two: `10 - 3 * 1 = 7`. Exactly three: `1`. Then `8 + 14 + 7 + 1 = 30`. ✓

### Worked example: passwords with required letters

Count strings of length `n` over `{a, b, c, d}` that contain at least one `a` and at least one `b`. Properties are the **failures**: no `a`, no `b`. Total `4^n`, minus strings without `a` (`3^n`), minus without `b` (`3^n`), plus without both (`2^n`). For `n = 2`: `16 - 9 - 9 + 4 = 2`, the strings `ab` and `ba`.

Choosing the properties to be the **bad** events is the habit that makes this method work.

### Worked example: exactly one, exactly two

From 1 to 30 with the conditions "divisible by 2, 3, 5". The sums are `S_1 = 15 + 10 + 6 = 31`, `S_2 = 5 + 3 + 2 = 10`, `S_3 = 1`.

- Exactly one: `S_1 - 2·S_2 + 3·S_3 = 31 - 20 + 3 = 14`.
- Exactly two: `S_2 - 3·S_3 = 10 - 3 = 7`.
- All three: 1. None: 8.

Together `14 + 7 + 1 + 8 = 30`. ✓ This sum over all cases is a free test for every formula of this kind.

If you stop the alternating sum early, you get bounds: `S_1` is too large for "at least one" (31), `S_1 - S_2` is too small (21), and the exact value 22 lies between them.

### Where the picture breaks

> [!picture] Where the rugs stop helping
> The method assumes joint counts are cheap.
>
> | The picture says | What to remember |
> |---|---|
> | few rugs | with 40 properties, `2^40` subsets is too many; find structure |
> | overlaps are easy to measure | if the joint count is itself hard, the method does not help |
> | signs alternate | large positive and negative terms cancel; use exact integers or a modulus, not floating point |
> | properties are fixed | dependent properties may need a DP over them instead |

### Mistakes and misconceptions

> [!watch] Multiplying instead of taking the lcm
> "Divisible by neither 4 nor 6" up to 30 is `30 - 7 - 5 + 2 = 20`. The numbers divisible by both are the multiples of 12: 12 and 24. If you use `4 · 6 = 24`, you count only one of them and get 19.

> [!watch] Forgetting the empty set
> For 2, 3 and 5 up to 30, the total is then `8 - 30 = -22`. The empty choice asks for no property at all, so all 30 numbers have it. Start the loop at `mask = 0`.

> [!watch] Overflow in the lcm
> Ten different primes near 10^9 have a product of 90 digits. The wrapped number may be small, and suddenly you subtract multiples that do not exist. Before multiplying test `step > N / l`. If true, there is no multiple up to `N`, and the term is 0.

> [!watch] Taking the sign from the mask itself
> Mask 3 stands for "2 and 3", two properties, so its sign is plus. But 3 is odd, and `mask % 2` gives minus. Then the 5 multiples of 6 are subtracted instead of added. Count the bits: `popcount(mask) % 2`.

> [!watch] Answering "none" when "at least one" is asked
> Up to 30, 8 numbers are divisible by none of 2, 3, 5 and 22 by at least one. The formula with the empty set gives 8. For "at least one" subtract this from the total, or leave the empty set out and turn all signs round.

> [!watch] Using `double` for large sums
> The terms can have 30 digits and nearly cancel, so that the result has five. A `double` keeps about 16 digits, and what remains is only rounding error. Compute with whole numbers, modulo a prime or with big integers.

> [!watch] Using the same signs for "exactly one"
> Exactly one of 2, 3, 5 divides 14 of the numbers up to 30. The usual signs give 22, "at least one". A number with two properties must now disappear completely, so the pairs count twice and the triple three times: `31 - 2 · 10 + 3 · 1 = 14`.

### Check yourself

**1. Predict.** Numbers up to 10 divisible by neither 2 nor 5?

<details class="answer">
<summary>10 - 5 - 2 + 1</summary>

`4`: 1, 3, 7, 9.

</details>

**2. True or false.** Repeating a divisor changes the answer.

<details class="answer">
<summary>Same property</summary>

False. Each term with the first copy has a partner with the second one or with both, and the signs cancel.

</details>

**3. Find the bug.** `long here = n / (l * step);` with `l * step` unchecked.

<details class="answer">
<summary>Overflow</summary>

The product `l * step` can overflow and become small or negative. Test before multiplying: if `step > n / l`, no multiple fits, and the term is 0.

</details>

**4. What changes if...** you need numbers in `[L, R]`?

<details class="answer">
<summary>Difference</summary>

Compute `f(R) - f(L - 1)`, where `f(N)` is the count from 1 to `N`.

</details>

**5. Compute by hand.** Surjections of 4 balls into 2 boxes.

<details class="answer">
<summary>16 - 2</summary>

`14`: `2^4 = 16` ways in all, minus the 2 that leave one box empty.

</details>

**6. Explain it back.** Why does an object with two properties count zero times?

<details class="answer">
<summary>1 - 2 + 1</summary>

It is counted in the empty set (+1), in two single sets (−2) and in one pair (+1). Together that is 0. In general the signs of all subsets of its properties cancel.

</details>

### Worked example: three divisors up to 100

Take `N = 100` and the divisors `4, 6, 10`, and write every term.

| chosen set | lcm | count up to 100 | sign |
|:---|:---:|:---:|:---:|
| none | 1 | 100 | + |
| 4 | 4 | 25 | - |
| 6 | 6 | 16 | - |
| 10 | 10 | 10 | - |
| 4, 6 | 12 | 8 | + |
| 4, 10 | 20 | 5 | + |
| 6, 10 | 30 | 3 | + |
| 4, 6, 10 | 60 | 1 | - |

The total is `100 - 51 + 16 - 1 = 64`. Two lcms here differ from the product: `12` rather than `24`, and `60` rather than `240`. A program that multiplies would get a different number, and nothing would crash to warn you.

### A depth-first version with pruning

The mask loop recomputes each lcm from scratch. A recursive search builds them incrementally:

1. Start with `lcm = 1`, `sign = +1`, index 0.
2. At each index, either skip the divisor, or include it, which gives a new lcm and flips the sign.
3. If the new lcm exceeds `N`, do not recurse on the include branch: every superset also counts zero.

The work drops from `2^k x k` to the number of subsets whose lcm stays within `N`. With large divisors that is a tiny part of all subsets, and `k = 30` becomes possible.

### Using a gcd of 1 as a shortcut

If the divisors are pairwise coprime, the lcm is the product, and the count for a huge complete period is `product (d_i - 1)`. For `2, 3, 5` the period is 30 and `1 * 2 * 4 = 8` numbers survive per period. So up to `30 q + r` there are `8 q` plus the survivors among the first `r`. That gives a constant-time answer after one small table, and it is the same fact as the formula for `phi(30)`.

### How to tell this is the method

Read the statement for the words "none of", "at least one of", "every letter appears", "no box empty", "nobody gets their own". Check the number of conditions: a limit such as 15 or 20 is a strong hint. Then ask whether the joint count for a chosen set is a formula.

### Change one thing

Count numbers divisible by **exactly one** of the divisors. Predict the formula. Use `sum_j (-1)^(j-1) j S_j`, where `S_j` is the sum of the joint counts of size `j`.

### Variants and extensions

- **Möbius function** as the signs for primes, [[NT-05.04]].
- **All bit sets at once.** If you need "how many numbers contain mask `S`" for every `S`, sum over subsets does it in `n·2ⁿ` ([[ALG-03.06]]).
- **Cut early.** With conditions "divisible by `aᵢ`", stop a branch as soon as the lcm exceeds the limit. Most of the `2ⁿ` subsets then never appear.
- **Forbidden squares in a permutation.** Count placements of `k` rooks on the forbidden squares and sum `(−1)ᵏ rₖ (n − k)!`.
- To count objects with **exactly** `k` of the conditions, see [[CMB-04.07]].

### What to practise next

- Run the raffle for `4, 6, 10` up to 100 by hand.
- Code surjections and check against brute force.
- Continue with Burnside.

### Quick recap

- None = alternating sum of "all of S".
- `2^k` subsets; `k` up to about 20.
- Use the lcm and cap it.
- If only the size matters, loop over sizes.
