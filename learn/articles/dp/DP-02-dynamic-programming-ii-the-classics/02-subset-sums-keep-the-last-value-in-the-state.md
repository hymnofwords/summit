---
id: DP-02.02
title: "Subset sums, and keeping the last value in the state"
level: L4
hard: false
prereqs: [DP-02.01]
cues: ["subset sums", "which totals can be made", "reachable sums", "bitset knapsack", "count subsets with a given sum", "subsets with sum divisible by m", "remainder as the state", "keep the last value in the state", "fill the unknown elements", "adjacent elements differ by at most d", "count fillings of an array", "state is the previous element", "dp over positions and values"]
---

> [!story] Two questions about the same bag of coins
> A cashier has coins of values 1, 3, 3 and 5. A customer asks: "Can you give me exactly 7?" Yes: 1 + 3 + 3. "Exactly 2?" No. "Exactly 10?" No, even though 1 + 3 + 5 = 9 and 3 + 3 + 5 = 11 come close. The cashier wants to know *all* the totals that are possible, so that every future question is one lookup.
>
> A different job: a sensor logs one reading a minute, from 1 to 4. Some readings were lost and are marked 0. The rule of the sensor is that two neighbouring readings never differ by more than 1. How many ways can the lost readings be filled in? You cannot try them all: with 100 lost readings there are `4^100` fillings.

Both questions are solved by the same habit: **decide what the table must remember about the past, and nothing more.** In the first, it is the total so far. In the second, it is the last reading. This section shows both, and a counting version of the first that works with remainders.

### The picture: a ruler with lamps

> [!picture] A ruler of lamps that shifts
> Draw a ruler with marks 0, 1, 2, ... A lamp above a mark means "this total can be made". At the start only the mark 0 is lit: with no coins, the total is 0. When a coin of value `w` arrives, copy the whole row of lamps and slide the copy `w` marks to the right. Now every mark that was lit before is lit, and so is every mark `w` above a lit one. That is the new row.
>
> | In the picture | In the program |
> |---|---|
> | the ruler | the array of sums `0 .. S` |
> | a lamp above a mark | `possible[x] = true` |
> | a new coin of value `w` | the next item |
> | slide a copy by `w` | `possible[x + w] |= possible[x]` |
> | the row of lamps | one `bitset`, shifted by `w` and merged with OR |

![A ruler with marks 0 to 12. The first row shows the lit marks 0, 1, 3, 4 for the coins 1 and 3. The second row shows the same marks shifted by the next coin, 3: marks 3, 4, 6, 7. The third row, for all coins 1, 3, 3, 5, shows every mark lit except 2 and 10.](img/subset.svg)

### The idea in plain words

**Yes or no.** For reachable totals, a total is either reachable or not. That is one bit per total, and adding a coin is the 0/1 knapsack update with `OR` instead of `max`. A `bitset` does the whole row in one shift.

**How many.** To count the subsets with a given total, keep a *count* per total and add. A subset is counted by which coins it contains, not by their values: the two coins of value 3 give two different subsets with total 3.

**Remainders.** Often only the remainder matters, such as "the sum is divisible by `m`". Then the table is indexed by the remainder `0 .. m - 1`, and taking a coin `x` moves the count from remainder `r` to `(r + x) mod m`. The table size is `m`, however large the numbers are.

**The last value.** When a rule involves neighbours, the table at position `i` must remember the value at position `i`. Then the next position can check the rule. The state is `(position, last value)`.

### A tiny example by hand

Coins 1, 3, 3, 5. Start with `{0}`.

- Coin 1: `{0}` plus `{0} + 1` gives `{0, 1}`.
- Coin 3: `{0, 1}` plus `{3, 4}` gives `{0, 1, 3, 4}`.
- Coin 3 again: plus `{3, 4, 6, 7}` gives `{0, 1, 3, 4, 6, 7}`.
- Coin 5: plus `{5, 6, 8, 9, 11, 12}` gives `{0, 1, 3, 4, 5, 6, 7, 8, 9, 11, 12}`.

Every total from 0 to 12 except 2 and 10 can be made, which answers the cashier. The number of *subsets* with total 3 is 2, one for each coin of value 3. The number with total 4 is also 2: the coin 1 with either 3.

Now the sensor. The array is `2 0 0 3 0`, values 1 to 4, neighbours differing by at most 1. Here is the table: `ways[v]` is the number of fillings of the readings so far when the last reading is `v`.

> [!pause] Before the table: predict
> Position 1 is fixed to 2, so only `ways[2] = 1`. At position 2 (free), which values `v` can follow a last value of 2? Then predict how many fillings there are after position 3.

{{trace: DP-02/wiggle.trace.md}}

After position 2 the last value can be 1, 2 or 3, each in one way. At position 4 the reading is fixed to 3. Only values 2, 3 and 4 can come before it, with counts 3, 2 and 1 from the row above (`ways[2] + ways[3] + ways[4] = 3 + 2 + 1 = 6`). The last free position then allows 2, 3 or 4 after the 3, six ways each, so the total is 18.

### The precise version

**Reachable totals.** Let `possible[x]` be true when some subset of the coins so far has total `x`. Start with `possible[0] = true`. For each coin `w`: `possible[x + w] |= possible[x]`. With a bitset, the whole step is `reach |= reach << w`.

{{code: DP-02/snippets.cpp region=subset-bitset}}

**Counting subsets by remainder.** `ways[r]` is the number of subsets of the coins so far with sum `r` modulo `m`. Start with `ways[0] = 1`, the empty subset. For each coin `x`, make a *copy* of the row: not taking the coin keeps all counts, and taking it adds `ways[r]` to the new `ways[(r + x) mod m]`.

**Keeping the last value.** `ways[v]` is the number of ways to fill the prefix so far with last value `v`. At the next position, `v` is allowed if the position is free or fixed to `v`, and then `next[v] = sum of ways[u]` over the values `u` with `|u - v| <= d`. The answer is the sum over `v` of `ways[v]` at the end.

Rules to remember:

1. **A copy for counting, in place for yes or no.** A bitset step reads and writes the same row safely because `OR` is harmless to repeat. A counting step needs the old row intact.
2. **The empty subset counts.** Its sum is 0, which is divisible by every `m`.
3. **Reduce modulo the prime after every addition.** Counts grow like `2^n`.
4. **Use the remainder of the coin.** Coin values can be up to `10^9`; reduce them modulo `m` first.
5. **Check fixed values before you add.** A fixed position allows only one value.
6. **Clamp the window.** The range `v - d .. v + d` must stay inside `1 .. m`.

### Why it works

**In one breath.** The table remembers exactly the information that the future needs. For sums, the future needs the total so far. For neighbours, it needs the last value. Everything else about the past makes no difference.

**Reachable totals.** By induction on the coins: after coin `i`, `possible[x]` is true exactly when some subset of the first `i` coins sums to `x`. A subset either leaves coin `i` out, giving `possible[x]` from before, or takes it, so the rest sums to `x - w`, giving `possible[x - w]` from before. The OR of the two is the update. With a bitset shift, the "from before" row is the one before the shift, which is why `reach |= reach << w` is correct: the right-hand side is evaluated first.

**Counting by remainder.** The same argument with sums in place of OR: the subsets of the first `i` coins split into those without coin `i` and those with it, and the second group's remainders are shifted by `x`. Splitting by "with or without" never counts a subset twice, so the sum is exact.

**The last value.** Take a valid filling of the first `i` positions, with last value `v`. Removing the last position leaves a valid filling of the first `i - 1` positions whose last value `u` satisfies `|u - v| <= d`, and every such pair can be extended. So the number of fillings ending in `v` is the sum over allowed `u`. Because the rule looks only at neighbours, nothing earlier than `u` matters.

**Check on the tiny example.** In the trace, position 2 gives `ways = 1, 1, 1, 0` for the values 1 to 4. For position 3, the value 2 can follow a 1, a 2 or a 3, so `ways[2] = 1 + 1 + 1 = 3`, and the value 4 can follow a 3 or a 4, so `ways[4] = 1 + 0 = 1`. The whole row `2 3 2 1` sums to 8 fillings of the first three positions. ✓

### What it costs

Reachable totals: `O(n S / 64)` with a bitset, `O(n S)` without. Counting by remainder: `O(n m)`. The last-value table: `O(n m d)`, or `O(n m)` with a running sum (a later section). The sizes are what matter: the total `S` must be small enough to be a bit array, and the remainder `m` small enough to be an index.

### Example problem E1: even shares

> **Problem.** You have `n` numbers. Count the subsets (including the empty one) whose sum is divisible by `m`, modulo 998244353.
>
> Limits: `1 ≤ n ≤ 1000`, `1 ≤ m ≤ 1000`, numbers up to `10^9`.
>
> Example: the numbers `1 2 3 4` with `m = 3` give 6. The subsets are `{}`, `{3}`, `{1, 2}`, `{2, 4}`, `{1, 2, 3}` and `{2, 3, 4}`, with sums 0, 3, 3, 6, 6 and 9.

**Plan.** `ways[r]` as above. For each number take a copy, add `ways[r]` to `next[(r + x) mod m]`, and keep `next` as the new row. The answer is `ways[0]`.

{{code: DP-02/modsets.teach.cpp region=solve}}

The program was compared with a brute force over all subsets. The random inputs have 1 to 12 numbers, `m` from 1 to 7 and numbers up to `10^9`. The hand-made inputs include one number with `m = 1` (2, every subset works), one odd number with `m = 2` (1, only the empty set), three equal numbers with `m = 3` (8), four ones with `m = 2` (8), the numbers 1 to 5 with `m = 5` (8), numbers near `10^9` with `m = 1000` (2), and six twos with `m = 4` (32).

**Cost.** `O(n m)`.

**Contest version.**

{{code: DP-02/modsets.contest.cpp region=snippet}}

### Example problem E2: the gentle array

> **Problem.** An array of `n` numbers has some positions fixed and the others marked 0 (free). Fill every free position with a value from 1 to `m` so that neighbouring numbers differ by at most `d`. Print the number of fillings modulo 998244353.
>
> Limits: `1 ≤ n ≤ 1000`, `1 ≤ m ≤ 100`, `0 ≤ d ≤ m`.
>
> Example: `2 0 0 3 0` with `m = 4` and `d = 1` gives 18. With `d = 0` it is 0, with `d = 2` it is 56, with `d = 3` it is 64.

**Plan.** `ways[v]` as in the trace. At position `i`, for every allowed `v`, add `ways[u]` for the window `u` in `v - d .. v + d` clamped to `1 .. m`.

{{code: DP-02/wiggle.teach.cpp region=solve}}

The program was compared with a brute force that tries every filling. The random inputs have 1 to 7 positions, `m` from 1 to 5, `d` from 0 to 3, and each position fixed or free. The hand-made inputs include one free position (3 for `m = 3`), one fixed position (1), three free positions with `d = 0` (3) and with `d = 1` (17), a fixed pair too far apart (0), four free positions with `d = 3` (256), and a fixed start and end with three free positions between (17).

**Cost.** `O(n m d)`.

**Contest version.**

{{code: DP-02/wiggle.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the ruler of lamps stops helping
> The ruler explains reachable totals. It leaves out some details.
>
> | The picture says | What to remember |
> |---|---|
> | a lamp is on or off | for counting you need a number, not a bit |
> | the ruler is long enough | the largest total must be a manageable array size |
> | a shifted copy is merged | for counting, the merge is an *addition* of a copy, not of the row itself |
> | the lamps say which coins | they only say that *some* subset exists |
> | the last value is all you need | only when the rule looks at neighbours; a rule on the last *two* values needs both in the state |

### Mistakes and misconceptions

> [!watch] Updating the counting row in place
> For counting, `ways[(r + x) % m] += ways[r]` in the same row lets a coin be used again whenever the new remainder is visited later. On the numbers `1 2 3 4` with `m = 3` it gives 26 where the right answer is 6. Use a copy.

> [!watch] Using the bitset to count
> The bitset says that total 3 can be made. It does not say that it can be made in two ways, once for each coin of value 3. For counting you need numbers.

> [!watch] Forgetting the empty subset
> With `n = 1`, number 3 and `m = 2` the answer is 1 (only the empty set), not 0. Start with `ways[0] = 1`.

> [!watch] Not reducing the coin
> A coin of `10^9` with `m = 3`: `r + x` indexes far outside the table. Use `x % m` first.

> [!watch] Ignoring a fixed first value
> If the first position is fixed to 2, only `ways[2]` starts at 1. A program that starts every `ways[v]` at 1 prints 3 for the one-element array `[2]` with `m = 3` and 63 instead of 18 for the sample.

> [!watch] A window that leaves the range
> For `v = 1` and `d = 1` the window `v - d .. v + d` starts at 0. Clamp to `max(1, v - d)`, or the program reads `ways[0]` or beyond.

> [!watch] Forgetting the modulus
> Neighbours differ by at most 1, so each free reading can multiply the number of fillings by up to 3. After 40 free positions this is about `3^40 ≈ 1.2·10^19`, more than a `long long` holds. The small sample never shows it. Reduce after **every** addition, not only at the end.

### Check yourself

**1. Predict.** Coins 2 and 4. Which totals are reachable?

<details class="answer">
<summary>List all four subsets</summary>

0, 2, 4 and 6. The subsets are `{}`, `{2}`, `{4}` and `{2, 4}`.

</details>

**2. True or false.** The number of subsets of `1, 3, 3, 5` with sum 3 is 1, because only the value 3 gives it.

<details class="answer">
<summary>Are the two 3s different coins?</summary>

False. There are two coins of value 3, so two different subsets. The count is 2, as the demo prints.

</details>

**3. Find the bug.** A program computes the number of subsets with sum divisible by `m`, but updates the row in place. Why is the answer too large?

<details class="answer">
<summary>Which row does the update read?</summary>

The update for remainder `r` reads `ways[r]`, which may already include the current number if `r` was reached earlier in the same pass. The number is then used twice. For `1 2 3 4` and `m = 3` the program prints 26 instead of 6.

</details>

**4. What changes if...** the rule is that neighbours must differ by *at least* 2?

<details class="answer">
<summary>What does the next position check?</summary>

The table is the same, `ways[v]`. Only the allowed set changes: `next[v]` sums `ways[u]` over the values with `|u - v| >= 2`.

</details>

**5. Compute by hand.** For `m = 3`, `d = 1` and the array `[0, 0]`, how many fillings?

<details class="answer">
<summary>Pairs that differ by at most 1</summary>

Pairs `(a, b)` in `1..3` with `|a - b| <= 1`: 7 (the nine pairs minus `(1, 3)` and `(3, 1)`).

</details>

**6. Explain it back.** In three sentences, say what the state of the gentle-array table is and why it is enough.

<details class="answer">
<summary>What does the next position need to know?</summary>

The state is the last value. The next position only needs it to check the neighbour rule. Nothing earlier matters for the rule, so two fillings with the same last value can be treated alike and their counts added.

</details>

### Change one thing

Run the gentle array `2 0 0 3 0` with `m = 4` for `d = 0, 1, 2, 3`. Predict first: how fast does the count grow?

The counts are 0, 18, 56 and 64. With `d = 0` all readings would have to equal 2 and 3 at once, so nothing is possible. The count grows quickly and then stops at 64, because with `d = 3` every pair is allowed and the only limit is `4 * 4 * 4 = 64` fillings of the three free positions. Output of `learn/work/DP-02/demos/variations.py`:

```text
wiggle 2 0 0 3 0 m4 for d=0,1,2,3: [0, 18, 56, 64]
```

### Variants and extensions

- **Larger windows.** A window of width `d` makes the update `O(m d)`. A running sum makes it `O(m)` (see the section on prefix sums).
- **Two previous values.** If the rule involves the last two values, the state has two values.
- **Sum equals a target, exactly.** Index by the sum instead of the remainder; this is the counting knapsack.
- **Meet in the middle.** For large `n` and huge numbers, split the coins in two halves.
- **Bitset for reachability in grids.** The same shift-and-OR idea marks reachable cells in other problems.
- **Minimum number of coins for each total.** Keep a number, not a bit.

### What to practise next

- Write the reachable-sums bitset for coins of your own and list the totals that are impossible.
- Change E2 so that the neighbour rule is "differ by exactly 1". Which line changes?
- Continue with the next section: edit distance, common subsequences and increasing subsequences.

### Quick recap

- Reachable totals: one bit per total, and each coin shifts the row and ORs it in.
- Counting subsets: a number per total, with a copy of the row, so a coin is used at most once.
- When only a remainder matters, index by the remainder.
- When a rule involves neighbours, keep the last value in the state.
- The empty subset counts, and counts are reduced modulo the prime after every addition.
