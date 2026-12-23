---
id: NT-04.07
title: "Grouping equal values of floor(n/i)"
level: L4
hard: false
prereqs: [NT-04.01]
cues: ["sum of floor(n/i)", "O(sqrt n) blocks", "equal quotients", "harmonic blocks", "count pairs i*j <= n", "n up to 10^12 loop over i", "quotient takes few values"]
---

> [!story] The long ledger
> A sum asks for `floor(20/1) + floor(20/2) + ... + floor(20/20)`. The terms are `20, 10, 6, 5, 4, 3, 2, 2, 2, 2, 1, 1, ...`. The last thirteen terms are only the numbers `2` and `1` repeated. For `n = 10^12` there are a trillion terms, yet only about two million different values.
>
> Add each value once, times the length of its run. That takes a few million steps instead of a trillion.

Many counting formulas reduce to a sum of something over `floor(n / i)`: the number of pairs `i*j <= n`, the total number of divisors up to `n`, and sums after Mobius inversion. The quotient changes rarely for large `i`, so those sums can be done in blocks.

### The picture: a train with long carriages

> [!picture] Boarding by carriage, not by passenger
> Passengers with seat numbers `i = 1..n` each hold a ticket with value `floor(n/i)`. Everyone with the same value sits together in one carriage. You ask each carriage once: what value, and how many of you?
>
> | On the train | In the program |
> |---|---|
> | first seat of a carriage | `l` |
> | the value on the ticket | `q = n / l` |
> | last seat of the carriage | `r = n / q` |
> | number of passengers | `r - l + 1` |
> | move to the next carriage | `l = r + 1` |

![Bars of floor(20/i) for i from 1 to 20. Values 20, 10, 6, 5, 4 and 3 stand alone; 2 covers i from 7 to 10 and 1 covers 11 to 20.](img/blocks.svg)

### The idea in plain words

**There are few different quotients.** For `i` up to `sqrt(n)` there are at most `sqrt(n)` values of `i`. For larger `i`, the quotient is below `sqrt(n)`, so there are at most `sqrt(n)` of those too. In total at most about `2 sqrt(n)` blocks.

**The end of a block is found by one division.** If the block starts at `l` with value `q = n / l`, the last `i` with the same value is `n / q`.

### A tiny example by hand

> [!pause] Before the table: predict
> For `n = 20` and `l = 7`, the quotient is `2`. What is the last `i` with quotient `2`?

{{trace: NT-04/floor.trace.md}}

Eight blocks replace twenty terms. The total is `66`, which equals the number of pairs `(i, j)` with `i*j <= 20`.

Follow the row with `l = 7`. The quotient is `20 / 7 = 2`. How long does it stay 2? As long as `2 * i` still fits into 20, so up to `i = 10`. That is where `r = 20 / 2` comes from. The four values 7, 8, 9 and 10 add `4 * 2 = 8` in one step, and the next block begins at 11.

### The precise version

**Lemma.** For `1 <= l <= n` and `q = n / l`, the largest `r` with `n / r = q` is `r = n / q`.

**Block loop.**
1. Set `l = 1`.
2. While `l <= n`: `q = n / l`, `r = n / q`, add `(r - l + 1) * q`, set `l = r + 1`.

**Two numbers at once.** For a sum with both `n / i` and `m / i`, the block ends at `r = min(n / (n/l), m / (m/l))`, and the loop runs to `min(n, m)`.

{{code: NT-04/floor.teach.cpp region=solve}}

Rules to remember:

1. `r` **is the end of the current block,** so the next `l` is `r + 1`, never `l + 1`.
2. **Never call** `n / q` **with** `q = 0`**:** stop at `l <= n`.
3. **With two quotients, take the minimum,** because either may change first.
4. **Multiply the length before adding** and keep it in `long long`, or in modular form.

### Why it works

**In one breath.** `n / i >= q` is the same as `i <= n / q`, so the run of `q` ends at `n / q`.

**Proof.** `floor(n/i) >= q` means `n/i >= q`, which means `i <= n/q`, and since `i` is whole, `i <= floor(n/q)`. So the last `i` whose value is at least `q` is `floor(n/q)`. Because `floor(n/i)` never rises as `i` grows, all `i` from `l` to that `r` have value exactly `q`: they are at least `q` by the bound and at most `q` because `i >= l`.

**Block count.** If `l <= sqrt(n)` there are at most `sqrt(n)` such blocks. If `l > sqrt(n)`, the value `q < sqrt(n)`, so there are fewer than `sqrt(n)` distinct values left. So there are fewer than `2 sqrt(n) + 1` blocks.

**Check on the tiny example.** Eight blocks, and `2 sqrt(20)` is about `8.9`. ✓

### What it costs

`O(sqrt(n))` time and `O(1)` memory: about two million steps for `n = 10^12`. With two quotients, at most twice as many blocks.

### Example problem E1: twin ledgers

> **Problem.** Given `n` and `m`, compute the sum over `i = 1..min(n, m)` of `floor(n/i) * floor(m/i)`.
>
> Limits: `1 ≤ n, m ≤ 10^9`.
>
> Example: `10 7` gives `97`.

**Why it appears.** The answer counts triples `(i, a, b)` with `i*a <= n` and `i*b <= m`: a common step `i` with `a` multiples below `n` and `b` below `m`.

**Plan.** Use blocks with `r = min(n / (n/l), m / (m/l))`. In each block both quotients are constant.

**Check the range.** The largest result is about `1.65 * n * m`, around `1.7 x 10^18` for the limits, which fits in `long long`.

**Testing.** The program was compared with the direct loop on values up to `3000`, plus hand cases including equal values and `100000 100000`.

**Contest version.**

{{code: NT-04/floor.contest.cpp region=snippet}}

### Worked example: the sum of all divisor sums

Add up `sigma(v)` for `v = 1..10`. Turn it round: the divisor `i` occurs in `floor(10/i)` numbers. So the sum is `i * floor(10/i)` over all `i`.

| block | quotient | sum of the `i` | contribution |
|:---:|:---:|:---:|:---:|
| 1 | 10 | 1 | 10 |
| 2 | 5 | 2 | 10 |
| 3 | 3 | 3 | 9 |
| 4 to 5 | 2 | 9 | 18 |
| 6 to 10 | 1 | 40 | 40 |

Together 87. Within a block the quotient is constant, so only the sum of the `i` is needed: `(l + r)(r - l + 1) / 2`. For `n = 10^9` this product reaches `10^18`, and the total is larger. So reduce modulo in time, or use 128 bits.

### Worked example: sums of remainders

The sum of `n mod i` for `i = 1..n` looks like a different problem. But `n mod i = n - i * floor(n/i)`. So for `n = 10` it is `100 - 87 = 13`. Check: the remainders are 0, 0, 1, 2, 0, 4, 3, 2, 1, 0, with sum 13. ✓

If `i` runs beyond `n`, the quotient is 0 and each remainder is `n` itself. For `i` up to 15 you add `5 · 10`. This part is often forgotten, or the program divides by the quotient 0.

So whenever a statement contains `mod i` with a running `i`, write it as a floor. After that the blocks do the work.

Test the finished function against a plain double loop for all `n` up to 200, with the upper limit once below `n`, once equal to it and once above. Nearly every mistake with block ends shows up in one of the three cases.

### Where the picture breaks

> [!picture] Where the carriages stop
> A carriage holds equal tickets only. Other sums need more.
>
> | The picture says | What to remember |
> |---|---|
> | the value is constant in a block | if the term also depends on `i`, sum `i` over the block with `(l + r)(r - l + 1)/2` |
> | tickets are values of `n / i` | `floor((n + k) / i)` has different blocks, so recompute the ends |
> | the sum goes to `n` | with an upper bound `U < n`, clamp `r` to `U` |
> | the answer fits | counts grow like `n ln n`; use the modulus if asked |

### Mistakes and misconceptions

> [!watch] Stepping l by one
> Writing `l++` instead of `l = r + 1` makes the loop linear, and counts each block many times.

> [!watch] Dividing by zero
> If `l` passes `n`, then `q = 0` and `n / q` crashes. The condition `l <= n` prevents it.

> [!watch] Using n / q with only one of two numbers
> With two ledgers, taking `r = n / (n/l)` skips over changes of `m / l`. The sum is wrong on `n = 10, m = 7`.

> [!watch] Overflow in the sum of i over a block
> `(l + r) * (r - l + 1)` reaches `10^24` for `n = 10^12`. Halve one factor first and use the modulus or 128-bit.

> [!watch] Testing with tiny n only
> Blocks of length one dominate small `n`, so bugs in `r` hide. Test `n` around `1000` against the direct loop.

> [!watch] Not cutting off the last block
> You want the sum only for `i` up to 60, with `n = 100`. The block that starts at 51 has the quotient 1 and ends at 100. So 40 terms too many are added. Use `r = min(n / (n / l), m)`, where `m` is the last index you want.

> [!watch] Two numbers, one block end
> In `floor(20/i) · floor(13/i)` both quotients must stay the same within a block. At `l = 7` the first one is 2 until 10, the second one is 1 until 13. If you go on to 13, the terms for 11 to 13 use the quotient 2, although `20 / 11` is 1. Compute both ends, and take the **smaller** one.

### Check yourself

**1. Predict.** What are the blocks of `n = 10`?

<details class="answer">
<summary>Compute q then r</summary>

`[1,1] q=10`, `[2,2] q=5`, `[3,3] q=3`, `[4,5] q=2`, `[6,10] q=1`.

</details>

**2. True or false.** The number of distinct values of `floor(n/i)` is at most `2 sqrt(n)`.

<details class="answer">
<summary>Split at sqrt(n)</summary>

True: at most `sqrt(n)` small divisors, and at most `sqrt(n)` small quotients.

</details>

**3. Find the bug.** A loop uses `r = n / (n / l) + 1`.

<details class="answer">
<summary>Which i ends the block?</summary>

It includes one term from the next block with the wrong value. For `n = 20, l = 7` it gives `r = 11`, but `20/11 = 1`, not `2`.

</details>

**4. What changes if...** the term is `i * floor(n/i)`?

<details class="answer">
<summary>Sum the i inside a block</summary>

Add `q * (l + r) * (r - l + 1) / 2`, with care for overflow. This is the familiar way to total divisors over a range.

</details>

**5. Compute by hand.** Total number of divisors of the numbers `1..10`.

<details class="answer">
<summary>Sum floor(10/i)</summary>

`10+5+3+2+2+1+1+1+1+1 = 27`.

</details>

**6. Explain it back.** Why does `n/q` give the end of the block?

<details class="answer">
<summary>Turn the inequality round</summary>

`n/i >= q` exactly when `i <= n/q`. So the last `i` with value at least `q` is `floor(n/q)`, and the values never rise.

</details>

### Worked example: counting lattice points

How many pairs `(x, y)` of positive integers have `x*y <= n`? For fixed `x` there are `floor(n/x)` choices of `y`, so the answer is the block sum. There is a faster shortcut using symmetry. Pairs with `x <= s` or `y <= s`, where `s = floor(sqrt(n))`, cover everything, and the pairs with both at most `s` were counted twice:

`total = 2 x (floor(n/1) + ... + floor(n/s)) - s x s`.

For `n = 20`, `s = 4`: `2 x (20 + 10 + 6 + 5) - 16 = 66`. It matches the table.

This is also the total number of divisors of all numbers up to `n`, since each pair `(x, y)` records that `x` divides the number `x*y`.

### Floors with a square root inside

The same idea of swapping the order works for other floor sums. For the sum of `floor(sqrt(k))` over `0 <= k < n`, let `m` be the value and count the `k` with `m^2 <= k < (m+1)^2`: there are `2m + 1` of them. With `a = floor(sqrt(n))` the full blocks give `sum of m(2m+1)` for `m < a`, and the last block holds `n - a^2` terms of value `a`. The technique is the same as here: give the floor its own name, then count how long each value lasts.

### Choosing the range of the loop

When the sum is over `i <= k` with `k < n`, clamp `r = min(r, k)`. When `k > n`, the quotient becomes `0` and `n / q` would divide by zero, so stop at `min(n, k)` and add the zero terms by hand. These two clamps cover almost every variation seen in problems.

### Change one thing

Ask for `ceil(n/i)` instead. Predict how the blocks move. `ceil(n/i) = floor((n-1)/i) + 1`, so run the same loop on `n - 1` and add `1` per term, handling `i >= n` separately.

### Variants and extensions

- **Three quotients** work the same way with the minimum of three ends.
- **Sums of** `mu` **or** `phi` **over blocks** need their prefix sums, a later technique for very large `n`.
- **Counting lattice points under a hyperbola** `x*y <= n` is `2 * sum_{i <= sqrt n} floor(n/i) - floor(sqrt n)^2`.
- **Floor sums with** `(a*i+b)/c` have their own Euclid-like recursion.

### What to practise next

- Code the loop and count blocks for `n = 10^6`.
- Derive the hyperbola formula for `n = 20`.
- Continue with exponent towers.

### Quick recap

- `floor(n/i)` takes at most about `2 sqrt(n)` values.
- A block starting at `l` ends at `n / (n/l)`.
- With two numbers take the minimum end.
- `O(sqrt n)` time.
