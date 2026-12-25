---
id: BITS-02.05
title: "XOR of subarrays"
level: L3
hard: false
prereqs: [BITS-02.02, BITS-01.06]
cues: ["xor of a subarray", "prefix xor", "P[r] xor P[l-1]", "count subarrays with xor equal to K", "subarrays with xor zero", "pairs of prefixes with a given xor", "map of earlier prefix values", "sum of xors of all subarrays", "contribution of each bit", "count prefixes with bit 0 and bit 1", "xor sums bit by bit", "xor is addition without carry", "xor cancels equal pieces", "subarray xor in O(1)"]
---

> [!story] Two photographs of the shelf
> A club keeps eight toggle lamps on a shelf. Every day, some members come in and flip some of the lamps: a lamp that is on goes off, a lamp that is off goes on. The secretary takes a photograph of the shelf each evening. On day 9 the treasurer asks: "Which lamps were flipped an odd number of times between the evening of day 3 and the evening of day 7?" The secretary does not read the log of four days. She puts the two photographs side by side and marks the lamps that look different. A lamp that was flipped twice looks the same in both pictures, and so does a lamp that was never touched. A lamp that looks different was flipped an odd number of times.

The side-by-side comparison is the xor of the two photographs. This is the idea behind the xor of a subarray. Keep one photograph for each position, the prefix xor, and the xor of any block of days is the comparison of two photographs. The earlier article [[BITS-01]] introduced the prefix xor and its use for a single range query. Here the same idea answers questions about all subarrays at once: how many have a given xor, and what do they add up to?

### The picture: two photographs

> [!picture] Compare the shelf on two evenings
> Eight lamps. The first photograph is taken after day 3 and the second after day 7. The comparison marks the lamps that differ.
>
> | On the shelf | In the program |
> |---|---|
> | the state of the lamps after day `i` | the prefix xor `P[i] = a_1 xor ... xor a_i` |
> | the day's flips | the array element `a_i` (a 1 in a place means that lamp was flipped) |
> | comparing two photographs | `P[r] xor P[l-1]` |
> | a lamp that differs | a bit set in the xor of the subarray `a_l ... a_r` |
> | a lamp flipped twice looks unchanged | `x xor x = 0`: equal parts cancel |
> | the shelf before day 1 | `P[0] = 0`, the empty prefix |

![Two rows of eight lamps, one for after day 3 and one for after day 7, and a third row marking with a one the lamps that differ. The note says the prefix at day 7 xor the prefix at day 3 is the xor of days 4 to 7, and that everything before day 4 cancels out.](img/shelf.svg)

The trace below follows the array `1 2 3 0 3` and the target `K = 3`. For each position it shows the prefix xor, the earlier prefix we would need, and how many such prefixes exist.

{{trace: BITS-02/xorsub.trace.md}}

The prefix xors are `0, 1, 3, 0, 0, 3`. Take the row for position 4, where the prefix is 0. We need an earlier prefix equal to `0 xor 3 = 3`. There is one, `P[2] = 3`, so the block of positions 3 and 4, the numbers `3 0`, has xor 3. Read the last column: after the whole array the running total is 6, the number of subarrays whose xor is exactly 3.

### The idea in plain words

**The prefix xor.** Define `P[0] = 0` and `P[i] = P[i-1] xor a[i]`. It is the photograph after day `i`.

**The xor of a subarray.** The subarray `a[l..r]` has xor `P[r] xor P[l-1]`. The elements `a[1..l-1]` appear in both prefixes, so they cancel, and what is left is exactly `a[l..r]`.

**A question about pairs.** Every subarray is a pair of prefix indices `(i, j)` with `i < j`, namely `i = l - 1` and `j = r`. So all questions about subarray xors become questions about pairs of prefix values.

**Subarrays with xor exactly** `K`. We need `P[j] xor P[i] = K`, which is the same as `P[i] = P[j] xor K`. Go through the positions `j` from left to right. At each, look up how many earlier prefixes have the value `P[j] xor K`. The number of such earlier values is the number of subarrays that end at `j` and have xor `K`. Then add `P[j]` to the collection. Use `std::map`, a sorted array with binary search, or a hash table.

**The empty prefix.** The collection must start with the value `P[0] = 0` already in it. Otherwise subarrays that start at position 1 are missed.

**The case** `K = 0`. The condition becomes `P[i] = P[j]`: two equal prefixes mean a subarray whose xor is zero. The same loop handles it, since `P[j] xor 0 = P[j]`.

**Sums of xors.** If you want the sum of the xors of all subarrays, work one bit at a time. The xor of a subarray is a number `Σ bit_b · 2^b`, so the sum over all subarrays is `Σ_b 2^b · (number of subarrays whose xor has bit b set)`. For one bit, the xor of `(i, j]` has the bit set exactly when `P[i]` and `P[j]` differ at that bit. If `z` prefixes have a `0` in that place and `o` have a `1`, there are `z · o` such pairs.

### A tiny example by hand

The array is `1 2 3`, and we want the sum of the xors of all six subarrays.

The subarrays and their xors: `[1] = 1`, `[2] = 2`, `[3] = 3`, `[1 2] = 3`, `[2 3] = 1`, `[1 2 3] = 0`. The sum is `1 + 2 + 3 + 3 + 1 + 0 = 10`.

Now the bit method. The prefixes are `P = 0, 1, 3, 0`.

- Bit 0: the values are 0, 1, 1, 0. Two zeros and two ones, so `2 · 2 = 4` subarrays have bit 0 set, each worth 1: total 4.
- Bit 1: the values are 0, 0, 1, 0. Three zeros and one one, so `3 · 1 = 3` subarrays have bit 1 set, each worth 2: total 6.

The sum is `4 + 6 = 10`. It agrees with the direct count, and it took two passes over four numbers instead of a list of six subarrays.

### The precise version

The counting loop for a fixed `K` is below. It keeps a map from a prefix value to the number of times it has appeared.

{{code: BITS-02/snippets.cpp region=xor-count}}

Rules to remember:

1. Start with `seen[0] = 1`.
2. Look up `prefix xor K` before you insert the current prefix. For `K = 0` this order matters: otherwise a prefix would pair with itself.
3. The answer can be about `n²/2`, so use `long long`.
4. The per-bit sum needs the counts of zeros and ones including the empty prefix.

### Why it works

**In one breath.** Equal parts cancel under xor, so the xor of a block is the comparison of two prefixes, and pairs of prefixes with the right difference are the blocks we want.

**The full argument.** Let `a[l..r]` be a block, `1 ≤ l ≤ r ≤ n`.

*Claim 1: `a_l xor ... xor a_r = P[r] xor P[l-1]`.* By the definition, `P[r] = P[l-1] xor a_l xor ... xor a_r`. Xor both sides with `P[l-1]`. Since `x xor x = 0` and `0 xor y = y`, the left side becomes `a_l xor ... xor a_r`.

*Claim 2: counting by pairs is complete.* The map from a block `(l, r)` to the pair `(l - 1, r)` is one to one, and covers all pairs `(i, j)` with `0 ≤ i < j ≤ n`. So each block is counted exactly once.

*Claim 3: the number of blocks ending at `j` with xor `K` equals the number of `i < j` with `P[i] = P[j] xor K`.* By Claim 1, the block `(i + 1, j)` has xor `K` exactly when `P[j] xor P[i] = K`. Xor both sides with `P[j]` and use `x xor x = 0`: this is `P[i] = P[j] xor K`.

*Claim 4 (the sum by bits).* Write each block xor as `v = Σ_b v_b · 2^b` with `v_b ∈ {0, 1}`. Summing over all blocks and swapping the sums gives `Σ_b 2^b · Σ_blocks v_b`. For a fixed bit `b`, the block xor has `v_b = P[i]_b xor P[j]_b`, which is 1 exactly when the two bits differ. The pairs with differing bits are a zero with a one, which number `z · o`.

**Check on the tiny example.** In `1 2 3 0 3` with `K = 3`, the six blocks found by the trace are `[1 2]`, `[3]`, `[3 0]`, `[1 2 3 0 3]`, `[0 3]` and the last `[3]`. Take `[3 0]`: `P[4] xor P[2] = 0 xor 3 = 3`.

### What it costs

The counting loop does `n` map operations, each `O(log n)` for `std::map` and `O(1)` on average for a hash table. The per-bit sum does 30 passes over the array, `30 n` steps, without any map: `6 · 10^6` for `n = 2 · 10^5`. Memory is `O(n)` for the map and `O(1)` for the per-bit sum.

### Example problem E1: subarrays with a given xor

> **Problem.** Count the subarrays whose xor is exactly `K`.
>
> Limits: `1 <= n <= 2 · 10^5`, `0 <= a_i, K < 2^30`.
>
> Sample input: `5 3` then `1 2 3 0 3`. Sample output: `6`.

**Plan.**
1. **Prefixes.** Compute the prefix xor on the fly.
2. **Lookup.** For each position, add the count of earlier prefixes equal to `prefix xor K`.
3. **Record.** Add the current prefix to the counts.

{{code: BITS-02/kxor.teach.cpp region=solve}}

The program was compared with a brute-force program that tries every pair of ends and keeps a running xor. The 1,000 random inputs have 1 to 12 numbers, drawn from the values below 4, below 16 or below `2^30`, and `K` is drawn from the same range, or is 0 in about a quarter of the inputs. The hand-made inputs include a single 0 with `K = 0`, a single 5 with `K = 5`, four ones with `K = 0`, the sample, a case where the blocks `3 4 3 4 3 4` meet `K = 7`, and a case with `2^30 - 1` as both the numbers and `K`.

**Cost.** `O(n log n)` with a map, and about the same with sorting.

**Contest version.** Avoid a map by sorting the prefix values. Equal values form groups. For `K = 0` the groups of size `c` give `c(c - 1) / 2` pairs. For `K != 0`, pair the group of value `v` with the group of value `v xor K`, and count each pair of groups once by requiring `v < v xor K`.

{{code: BITS-02/kxor.contest.cpp region=snippet}}

### Example problem E2: the sum of all subarray xors

> **Problem.** Find the sum, over all subarrays, of the xor of the subarray. Print it modulo `1 000 000 007`.
>
> Limits: `1 <= n <= 2 · 10^5`, `0 <= a_i < 2^30`.
>
> Sample input: `3` then `1 2 3`. Sample output: `10`.

There are about `2 · 10^10` subarrays, so each one cannot be visited. The bit-by-bit sum of the last section solves it.

**Plan.**
1. **Fix a bit.** For each bit `b` from 0 to 29, scan the prefixes and count those with the bit `0` (start the count at 1 for the empty prefix) and those with the bit `1`.
2. **Count the blocks.** The number of subarrays whose xor has the bit set is `zeros · ones`.
3. **Add up.** Multiply by `2^b` and add to the answer, reducing modulo `10^9 + 7`. The product `zeros · ones` is at most about `10^10`, which fits in 64 bits, but it is reduced before it is multiplied by `2^b % MOD`.

{{code: BITS-02/sumxors.teach.cpp region=solve}}

The program was compared with a brute-force program that adds up the xors of all `n(n + 1)/2` subarrays in 128 bits before the remainder. The 1,000 random inputs have 1 to 12 numbers drawn from below 4, below 100 or below `2^30`. The hand-made inputs include a single 0, a single `2^30 - 1`, the sample `1 2 3`, `5 5 5 5`, five copies of `2^30 - 1` and `1 0 1`.

**Cost.** `O(30 n)` time and `O(1)` extra memory.

**Contest version.** The same sum can be taken in a different order. For each bit, keep the number of subarrays ending at the current position whose xor has that bit. A new element with the bit set flips the status of all subarrays that end before it, and adds one new subarray. Add the count to the total in each step.

{{code: BITS-02/sumxors.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Photographs only show whether a lamp changed
> The pair of photographs answers "which lamps differ", and that is all they show. They do not tell how often a lamp was flipped, and a block of days has no extra structure that the photographs could show.
>
> | The photographs say | The program must also know |
> |---|---|
> | the comparison marks changed lamps | xor keeps only the parity of the flips, not their number |
> | the order of the days does not matter for one lamp | xor is commutative, but the subarray must still be contiguous: the photographs are taken on a fixed sequence of days |
> | two equal photographs mean nothing changed | equal prefixes mean the block between them has xor 0, which is a result, not an error |
> | the comparison is an exact answer | it answers xor questions only: it does not give the sum, the minimum or the maximum of the block |

### Mistakes and misconceptions

> [!watch] Forgetting the empty prefix
> The array is `5`, and you count subarrays with the XOR 5. The answer is 1, but the program says 0. At the end of the array it looks for an earlier prefix with the value `5 ^ 5 = 0`, and the map is empty. Put `count[0] = 1` into the map before the loop.

> [!watch] Inserting before looking up
> At each step, look up first and insert after. If you insert the current prefix first and then look up `prefix xor K`, then for `K = 0` the current prefix matches itself, and a block of length zero is counted.

> [!watch] `n(n+1)/2` does not fit in 32 bits
> For `n = 200,000` there are `20,000,100,000` nonempty subarrays. All of them match when every element and the target are zero. A single prefix frequency is at most `n + 1`, but the answer and any products of frequencies need 64-bit arithmetic.

> [!watch] The XOR sum is not the xor of the sums
> `(a xor b) + (c xor d)` is not equal to `(a + c) xor (b + d)`. The sum over blocks has to be split by bits, not by numbers, because only the bits are independent.

> [!watch] Reduce each term before adding it up
> Consider 200,000 copies of `2^30 − 1`. The prefix XOR alternates between zero and that value. Each of the 30 bits contributes on `100,001 · 100,000` pairs. Their total is `10,000,100,000 · (2^30 − 1)`, above the signed 64-bit maximum. Reduce the pair count modulo `10^9 + 7` before weighting each bit, then reduce the running sum after each addition.

> [!watch] A hash table can be attacked
> On some judges, test data is made to produce many collisions in `unordered_map`. Use `std::map`, sort the prefix values, or a hash with a random seed when the time limit is tight.

> [!watch] A set of prefixes does not count
> In `3 3 3 3` there are 4 blocks with XOR 0. If you store only **whether** a prefix value has been seen, each position adds at most 1, and you get 3. The prefixes are 0, 3, 0, 3, 0, and the last 0 has two partners. Store how **often** each value was seen.

### Check yourself

**1. Evaluate by hand.** For `a = 5 1 4`, compute the prefix xors and the xor of the subarray `1 4`.

<details class="answer">
<summary>Show answer</summary>

`P = 0, 5, 4, 0` (since `5 xor 1 = 4` and `4 xor 4 = 0`). The subarray `1 4` is positions 2 to 3, so its xor is `P[3] xor P[1] = 0 xor 5 = 5`. Check directly: `1 xor 4 = 5`.

</details>

**2. Count.** In the array `3 3 3 3`, how many subarrays have xor 0? And how many have xor 3?

<details class="answer">
<summary>Show answer</summary>

The prefixes are `0, 3, 0, 3, 0`. Equal prefixes pair up for xor 0: the three zeros give 3 pairs and the two threes give 1 pair, so 4 subarrays have xor 0. They are the three blocks `3 3` and the whole array.

A zero paired with a three gives xor 3: `3 · 2 = 6` pairs. These are the subarrays of odd length: four of length 1 and two of length 3.

</details>

**3. Find the flaw.** A solution for "count subarrays with xor `K`" prints too large a number when `K = 0`. The code first does `++seen[prefix]` and then looks up `seen[prefix ^ K]`. What goes wrong?

<details class="answer">
<summary>Show answer</summary>

For `K = 0` the lookup value is `prefix` itself. After the insertion the map already contains the current prefix, so the lookup finds it and counts a pair of the prefix with itself. That pair is an empty subarray. The answer is too large by one at every step.

The fix is to look up before inserting. Then only earlier prefixes are counted.

</details>

**4. Predict.** For the array `1 1 1`, what is the sum of the xors of all subarrays?

<details class="answer">
<summary>Show answer</summary>

The subarrays are `[1]` three times, `[1 1]` twice with xor 0, and `[1 1 1]` once with xor 1. The sum is `3 + 0 + 1 = 4`.

By bits: prefixes `0, 1, 0, 1` have zeros = 2 and ones = 2 for bit 0, so `2 · 2 = 4` blocks have the bit set, each worth 1. Total 4.

</details>

**5. Design.** You want the number of subarrays whose xor has exactly the bit `b` set (and any other bits). What do you count?

<details class="answer">
<summary>Show answer</summary>

Look only at bit `b` of the prefixes. Count the prefixes (including the empty one) with the bit equal to 0 and with it equal to 1. The answer is `zeros · ones`, because a block has the bit exactly when its two end prefixes differ there.

</details>

**6. Design.** The numbers are as large as `10^18` and `K` too. Does the counting loop still work? What changes?

<details class="answer">
<summary>Show answer</summary>

Yes, the map stores `long long` keys, and the xor of two 60-bit numbers is a 60-bit number. Use `unsigned long long` or `long long` for the prefix values. Nothing else changes: the idea of looking up `prefix xor K` is independent of the size of the numbers. A hash table needs a good hash function for 64-bit keys.

</details>

### Variants and extensions

- **A range of** `K`. For subarrays whose xor is at most `K`, a trie of the prefix values answers "how many earlier prefixes have `xor` with the current one at most `K`" bit by bit, using the same top-down idea as [[BITS-02.04]].
- **Blocks of a fixed length.** For blocks of exactly `m` elements, the xor of the block ending at `j` is `P[j] xor P[j-m]`, so a sliding comparison of two prefixes does the job.
- **Sums of products of bits.** The method of E2 works for any quantity that splits into a sum over bits, such as the sum of the AND of all pairs.
- **Updates.** If elements change, the prefix xors change for every later position. A Fenwick tree over xor handles point updates and range queries in `O(log n)`.
- **Two-dimensional prefix xor.** On a grid, a rectangle's xor is the xor of four prefix rectangles, and the same cancellation argument applies.

### What to practise next

- Continue with [[BITS-02.06]], the last section, which turns the subset view into loops.
- Solve E1 with a sorted array instead of a map, and check that both agree on random inputs.
- Compute the sum of the xors of all subarrays for a small array by hand and by the bit method, and check that the numbers match.

### Quick recap

- The xor of `a[l..r]` is `P[r] xor P[l-1]`, because the shared prefix cancels.
- Counting subarrays with a given xor `K` means counting pairs of prefixes with `P[i] = P[j] xor K`: use a map of earlier prefixes, start it with the empty prefix, and look up before inserting.
- For `K = 0`, count pairs of equal prefixes.
- Sums of block xors split by bit: a block's xor has bit `b` set exactly when its two end prefixes differ there, so the count is `zeros · ones`.
- Counts reach `n²/2`, so use `long long`, and reduce modulo carefully.
