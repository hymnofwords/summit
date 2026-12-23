---
id: BITS-02.03
title: "Removing the lowest bit"
level: L3
hard: false
prereqs: [BITS-02.01, BITS-02.02]
cues: ["x & (x - 1)", "remove the lowest set bit", "clear the rightmost one bit", "check if a number is a power of two", "at most two bits set", "iterate over the set bits of a mask", "visit only the ones", "Kernighan popcount", "sum over the bits of a mask", "dp over masks with the lowest bit", "peel one element off a set", "loop popcount times", "weights of a subset in O(1) each", "mask without its smallest element"]
---

> [!story] The birthday cake
> Maya's cake has six places for candles and three are lit: the pattern is `101100`. She blows out the candle on the far right, the one that is lit, then the next one, then the last. Three blows for three candles. She never wastes a breath on an empty place. A friend who looks at each of the six places in turn, lit or not, makes six checks to do the same job. On a cake with sixty-four places and one candle, the difference is 64 against 1.

The expression `x & (x - 1)` blows out the rightmost lit candle of `x`. This is the second half of the idea in [[BITS-02.01]]: there you found the lowest set bit, and here you remove it. Together they give a loop that does work only for the bits that are set. This article shows the expression and its proof, then uses it for the power-of-two test, for a "count the ones" loop, and for a loop that visits the elements of a set one by one. The two problems at the end use these: one tests numbers for having at most two ones, the other adds up the weights of the items in a mask.

### The picture: candles on a cake

> [!picture] Blow out the lowest lit candle each time
> A cake with six places, written as a six-bit number. Each blow takes away the lowest lit candle and leaves every other place as it was.
>
> | On the cake | In the program |
> |---|---|
> | six places | the bits of the number `x` |
> | a lit candle | a set bit |
> | one blow at the rightmost lit candle | `x &= x - 1` |
> | the candle that went out | `x & -x` before the blow (the lowest set bit) |
> | all candles out | `x == 0` |
> | the number of blows needed | `popcount(x)` |

![A cake pictured as six places. The pattern 101100 is shown at the start, then 101000 after the first blow, 100000 after the second and 000000 after the third. Each step marks the candle that was blown out.](img/candles.svg)

The trace below shows the same cake with the working: the number, the number minus one, and the result of the `&`.

{{trace: BITS-02/peel.trace.md}}

Look at the first row. `101100 - 1` is `101011`: the lowest `1` became `0` and the two zeros below it became ones. The two numbers agree in the places above the lowest `1`, and disagree in all places at and below it. So the `&` keeps the agreeing part and clears the rest, and the lowest set bit is gone.

### The idea in plain words

**What subtracting 1 does.** Subtracting 1 in binary is like subtracting 1 in decimal from `1000`: the borrow runs through the zeros. The zeros at the right end turn into ones, and the first `1` turns into `0`. Everything to the left of it stays.

**What the** `&` **does.** `x` and `x - 1` agree above the lowest set bit, and below it `x` has zeros while `x - 1` has ones, and at the lowest set bit itself `x` has `1` and `x - 1` has `0`. The bitwise `&` keeps the places where both have `1`. That is exactly the places above the lowest set bit where `x` has a `1`. The result is `x` with its lowest set bit removed.

**Three things you can do with it.**

1. **Test for a power of two.** A positive power of two has one set bit. Removing it leaves 0. So `x > 0 && (x & (x - 1)) == 0`.
2. **Count the ones.** Repeat `x &= x - 1` until `x` is 0 and count the repetitions. The count is `popcount(x)`. This is the loop known as Kernighan's method. The builtin from [[BITS-02.02]] is faster, but the loop is useful when you want to do something with each bit anyway.
3. **Visit the set bits.** In each round, take the index of the lowest set bit with `ctz`, use it, then remove it with `x &= x - 1`. The loop body runs once per set bit, and the bits come in increasing order of index.

**A word on the set view.** If the mask stands for a set of elements, `x & (x - 1)` is "the set without its smallest element", and `ctz(x)` is "the smallest element". The same pair appears in subset dynamic programming ([[BITS-02.06]]) to peel one element off a set.

### A tiny example by hand

Take `x = 44 = 101100`.

1. `x - 1 = 101011`. The `&` is `101000 = 40`. The candle at index 2 is gone.
2. `40 - 1 = 100111`. The `&` is `100000 = 32`. The candle at index 3 is gone.
3. `32 - 1 = 011111`. The `&` is `000000 = 0`. The candle at index 5 is gone and the loop stops.

Three rounds for three ones, visiting the indices 2, 3, 5. The power-of-two test: 32 gives `32 & 31 = 0`, so 32 is a power of two. 40 gives `40 & 39 = 32 != 0`, so it is not.

### The precise version

The helpers below show the removal, the power-of-two test and a loop over the set bits. The loop is written as a template that takes the action to perform on each index.

{{code: BITS-02/snippets.cpp region=remove-low}}

Rules to remember:

1. `x & (x - 1)` is `x` with its lowest set bit removed, and equals `x - (x & -x)`.
2. For `x = 0` the result is 0, so a `while (x)` loop ends on its own.
3. In the power-of-two test, write the parentheses: in C++ the comparison `==` binds more tightly than `&`.
4. In the loop over bits, read the index with `ctz` before you clear the bit. After the clear the information is gone.

### Why it works

**In one breath.** Subtracting 1 flips the lowest set bit and everything below it, so `x` and `x - 1` differ in exactly those places, and the `&` clears the places where they differ.

**The full argument.** Let `x != 0` have `k` zeros at the end, so `x = A · 2^(k+1) + 2^k`, with `A ≥ 0` standing for the bits above the lowest set bit.

*Step 1: compute `x - 1`.* We get `A · 2^(k+1) + 2^k - 1`. The number `2^k - 1` is `k` ones. So `x - 1` has the same high part `A`, a `0` at the index `k`, and `k` ones below it.

*Step 2: take the `&`.* Above index `k` the two numbers are equal, so the `&` equals `A` there. At index `k`, `x` has `1` and `x - 1` has `0`, so the result is `0`. Below index `k`, `x` has `0`, so the result is `0`. So the result is `A · 2^(k+1)`.

*Step 3: compare with `x`.* The value `x - A · 2^(k+1)` is `2^k`, the lowest set bit. So the result is `x` with its lowest set bit taken out.

*Claim: the loop runs `popcount(x)` times.* Each round removes exactly one set bit and leaves the others, so the number of set bits falls by one per round. The loop ends when the number reaches 0.

**Check on the tiny example.** For `x = 44`: `k = 2`, and `44 = 5 · 8 + 4`, so `A = 5 = 101`. The result is `A · 2^(k+1) = 5 · 8 = 40`, which is what the first row of the trace shows.

### What it costs

Each round is a subtraction and an `&`: two instructions. A loop that visits every set bit of a number does `popcount` rounds, which is at most 64 and often far fewer. The measured table below compares this loop with a scan of all 64 places for masks with 1, 3, 8, 32 and 64 ones.

{{code: BITS-02/popcost.run.md}}

For a sparse mask the clearing loop wins by a large factor. For a full mask both do 64 rounds. So use the clearing loop when the set is usually small.

### Example problem E1: at most two bits

> **Problem.** A number is called a pair-sum if it can be written as the sum of one or two different powers of two. You are given `n` numbers. How many of them are pair-sums?
>
> Limits: `1 <= n <= 2 · 10^5`, `1 <= a_i <= 10^18`.
>
> Sample input: `5` then `1 2 3 7 12`. Sample output: `4`.

The number 1 is a power of two. 2 is as well. `3 = 1 + 2`. `12 = 4 + 8`. But `7 = 1 + 2 + 4` needs three powers. So four of the five are pair-sums.

**Plan.**
1. **Restate.** A number is a sum of distinct powers of two exactly when you read off its binary form, so a pair-sum is a number with at most two ones.
2. **Remove twice.** Remove the lowest set bit once. Remove it again. If the number is now 0, it had at most two ones.
3. **Count.** Add one for each number where the test succeeds.

{{code: BITS-02/twobits.teach.cpp region=solve}}

The second `x &= x - 1` is safe even when `x` is already 0 after the first one. In that case `x - 1` is `-1`, which is all ones, and `0 & -1 = 0`. For the first step `x ≥ 1` is guaranteed by the limits.

The program was compared with a brute-force program that counts the ones of each number by testing 63 bit positions. The 1,000 random inputs have 1 to 10 numbers: small ones up to 40, powers of two, sums of two powers of two (where the two may be equal, giving a single power) or random numbers up to `10^18`. The hand-made inputs include a single 1, `1 2 3`, `7 11 13` (three bits each), `2^59` with `2^59 + 1`, the numbers `10^18` and `10^18 - 1`, and `4 5 6 7 8`.

**Cost.** `O(n)` and a few instructions per number.

**Contest version.** The builtin gives the same answer in one line. The test is `popcount(a) <= 2`.

{{code: BITS-02/twobits.contest.cpp region=snippet}}

### Example problem E2: the weight of a mask

> **Problem.** There are `n` items with weights `w_0, ..., w_{n-1}`. A query gives a mask, where bit `i` says that item `i` is chosen. Print the total weight of the chosen items for each query.
>
> Limits: `1 <= n <= 40`, `1 <= w_i <= 10^9`, `1 <= q <= 2 · 10^5`, `0 <= mask < 2^n`.
>
> Sample input: `3`, then `1 10 100`, then `3` and the masks `7`, `5`, `0`. Sample output: `111`, `101` and `0`.

The mask `7 = 111` picks all three items, `5 = 101` picks the first and the third, `0` picks nothing.

**Plan (teaching version).**
1. **Loop over the set bits.** While the mask is not 0, find the lowest set bit with `ctz`, add the weight of that item, and remove the bit.
2. **Cost.** At most 40 rounds per query, so `8 · 10^6` rounds in total. That is fast.

{{code: BITS-02/maskweight.teach.cpp region=solve}}

The program was compared with a brute-force program that checks all `n` bits of the mask for each query. The 1,000 random inputs have `n` from 1 to 6, from 1 to 20 or from 21 to 40, with weights up to `10^9` and 1 to 5 random masks. The hand-made inputs include one item, the masks `7`, `5` and `0` for three items, forty items with one very heavy item and the masks `2^40 - 1`, `2^39` and `0`, twenty-one items with two heavy ends and twenty items with weights `1` to `20`.

**Plan (contest version).** If there are many more queries, build a table so that each query takes `O(1)`. A table of `2^40` entries is too large, so split the mask in two halves of 20 bits. The table `low[m]` is the weight of the items 0 to 19 in the mask `m`, and `high[m]` is the same for the items 20 to 39. Each entry comes from an earlier one with its lowest bit removed: `low[m] = low[m & (m - 1)] + w[ctz(m)]`. One addition per entry, so a million entries per table cost a million steps. A query is then `low[mask & 0xFFFFF] + high[mask >> 20]`.

{{code: BITS-02/maskweight.contest.cpp region=snippet}}

**Cost.** `O(2^20)` to build and `O(1)` per query, with `2 · 2^20 · 8` bytes, about 16 MB, of memory. With 40 items and `2 · 10^5` queries the simple loop is fast enough, but when `n ≤ 20` a single table of all `2^n` sums built in this way is the standard tool, and it reappears in the knapsack example of [[BITS-02.06]].

### Where the picture breaks

> [!picture] A cake is a picture of a number with a few lit places
> The cake makes it easy to see that each blow removes one candle. It does not show how the subtraction works, and it hides what happens at the extremes.
>
> | The cake says | The program must also know |
> |---|---|
> | each blow removes the rightmost lit candle | the removal works by a subtraction and an `&`, not by looking for the candle |
> | an empty cake has nothing to blow out | `0 & (0 - 1) = 0`, but for unsigned types `0 - 1` wraps around; the result is still 0 |
> | the order is from the right | the order is from the lowest index to the highest; to go from the highest, use `clz` and `x ^= 1 << index` |
> | six places | the mask has the width of its type, and shifting by 64 or more is undefined |

### Mistakes and misconceptions

> [!watch] The parentheses in the power-of-two test
> In C++ the operator `==` binds more tightly than `&`. Writing `x & (x - 1) == 0` means `x & ((x - 1) == 0)`, which is not what you want. Write `(x & (x - 1)) == 0`.

> [!watch] Zero passes the test for a power of two
> `0 & (0 - 1)` is `0`, so a bare `(x & (x - 1)) == 0` accepts 0. Add `x > 0` unless the problem says the numbers are positive.

> [!watch] Read the index before you clear the bit
> In the loop over bits, compute `ctz(x)` first and then `x &= x - 1`. If you clear first, the index is of the next bit. It is a natural slip when you copy the two lines in the wrong order.

> [!watch] Do not modify the mask you still need
> The loop empties its variable. If you need the original mask after the loop, for example to print it, copy it into a second variable first.

> [!watch] Use a 64-bit type for 64-bit masks
> With 40 items, the mask needs at least 40 bits. Build each single-item mask with `1ULL << i` for i from 0 through 39. Widening a 32-bit mask after storing it cannot bring back the missing top eight items.

> [!watch] A table indexed by a mask can be too large
> A table of `2^n` entries with 8 bytes each uses `2^n · 8` bytes. For `n = 20` that is 8 MB, and for `n = 25` it is 256 MB. Check the memory limit before you pick the method, and split the mask in halves as in E2 when the whole table does not fit.

> [!watch] Fill the table from small masks to large ones
> `sum[mask]` is computed from the entry without the lowest bit, and that is a **smaller** number. With the weights 5 and 7 and a loop that runs downwards, `sum[2]` is still 0 when mask 3 is computed. You get 5 instead of 12. Let the masks go upwards.

### Check yourself

**1. Evaluate by hand.** Apply `x &= x - 1` to `x = 76` until it reaches 0. List the values after each round.

<details class="answer">
<summary>Show answer</summary>

`76 = 1001100`. Round 1: `76 & 75 = 72 = 1001000`. Round 2: `72 & 71 = 64 = 1000000`. Round 3: `64 & 63 = 0`. So the values are 72, 64 and 0, and there are three rounds, since 76 has three ones.

</details>

**2. Power of two?** For `x` equal to 1, 6, 64 and 96, say which are powers of two according to the test, and check the answer.

<details class="answer">
<summary>Show answer</summary>

`1 & 0 = 0` and 1 is `2^0`: yes. `6 & 5 = 4`: no. `64 & 63 = 0`: yes. `96 & 95 = 64`: no.

Note that 1 passes: the test treats `2^0 = 1` as a power of two, which is the usual convention.

</details>

**3. Find the flaw.** A student writes `if (x & (x - 1) == 0) ...` for the power-of-two test. The code compiles. For `x = 8` the test says "not a power of two". Why?

<details class="answer">
<summary>Show answer</summary>

The comparison `==` is evaluated before `&`. So the code computes `(x - 1) == 0` first. For `x = 8` that is `7 == 0`, which is `0`. Then `8 & 0` is 0, and `if (0)` is false. The test only succeeds for `x = 1`, because then `(0 == 0)` is `1` and `1 & 1` is `1`.

With the parentheses, `(x & (x - 1)) == 0` computes `8 & 7 = 0` first, and the test is correct for all positive `x`.

</details>

**4. Count the rounds.** How many rounds does the clearing loop do for `x = 2^40 - 1`? And for `x = 2^40`?

<details class="answer">
<summary>Show answer</summary>

`2^40 - 1` has 40 ones, so 40 rounds. `2^40` has one one, so one round. The loop depends on the number of ones, not on the size of the number.

</details>

**5. Predict.** What does `x & (x - 1)` do to an odd number?

<details class="answer">
<summary>Show answer</summary>

An odd number has its lowest set bit at index 0, so the expression clears bit 0 and gives `x - 1`, an even number. For example `13 & 12 = 12`.

</details>

**6. Design.** You have `n ≤ 22` items and need the weight of every subset (all `2^n` masks). How can each be computed from an earlier one with one addition?

<details class="answer">
<summary>Show answer</summary>

Fill the table in increasing order of the mask. For a mask `m > 0`, take `rest = m & (m - 1)`, which is smaller than `m` and already filled, and `item = ctz(m)`. Then `weight[m] = weight[rest] + w[item]`. Each entry costs one addition, so the table costs `2^n` steps, which is about 4 million for `n = 22`.

</details>

### Variants and extensions

- **Removing the highest bit.** There is no single expression. Use `x ^= 1ULL << (63 - clzll(x))`, or `x &= ~std::bit_floor(x)` with C++20.
- **Isolating and removing together.** `x & -x` and `x & (x - 1)` always add up to `x`. Often you need both: take the lowest bit as a value and keep the rest.
- **Lowest-bit dynamic programming.** Many subset tables, such as the weight table of E2, use `dp[m] = f(dp[m & (m - 1)], ctz(m))`. The same recurrence gives the sum, the product, the xor or the maximum of a subset.
- **Iterating over bits in descending order.** Use `while (x) { int i = 63 - __builtin_clzll(x); ...; x ^= 1ULL << i; }`.
- **Meeting in the middle.** The split of a 40-bit mask into two 20-bit halves is the starting point of meet-in-the-middle methods, which trade `2^40` work for two tables of `2^20`.

### What to practise next

- Read [[BITS-02.04]], which uses the highest bit instead of the lowest.
- Write the weight table for `n = 20` with the one-addition recurrence, and check a few entries by hand.
- Write the loop that visits set bits from the highest to the lowest, and test it on `x = 0`, `x = 1` and `x = 2^63`.

### Quick recap

- `x & (x - 1)` is `x` with its lowest set bit removed, because subtracting 1 flips the lowest `1` and the zeros below it.
- A positive number is a power of two when removing its lowest bit leaves 0.
- Repeat the removal to visit the set bits one by one: the loop runs `popcount(x)` times, and `ctz(x)` before each removal gives the index.
- In tables over masks, `m & (m - 1)` is the same subset with its smallest element left out, so each entry comes from an earlier one with one step of work.
- Parenthesise the comparison, add `x > 0` where it matters, and use 64-bit masks.
