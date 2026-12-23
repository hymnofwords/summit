---
id: BITS-02.06
title: "Iterating over subsets and over submasks (3^n total)"
level: L3
hard: false
prereqs: [BITS-02.03, BITS-02.04]
cues: ["iterate over all subsets", "iterate over submasks", "sub = (sub - 1) & mask", "3^n total work", "subsets of a subset", "subset dynamic programming", "dp over masks", "partition into groups", "split a set into two parts", "complement of a submask", "choose a group for the lowest element", "knapsack with at most 20 items", "all 2^n subsets in order", "bitmask enumeration", "masks of size k", "sum over subsets of subsets", "each element has three states"]
---

> [!story] The wardrobe
> Imani packs for a trip. Her wardrobe holds four garments: a coat, a scarf, boots and a hat. For each garment she has to decide whether it goes in the suitcase. Four garments give `2 · 2 · 2 · 2 = 16` ways to pack, from an empty suitcase to everything. On the plane she decides which of the packed garments she will wear on the train. For one packing, say coat, scarf and hat, she can wear any subset of those three, so there are 8 choices. A planner who wants to list every packing together with every way of wearing part of it counts `3 · 3 · 3 · 3 = 81` plans in all, because each garment is in one of three states: not packed, packed but left in the bag, packed and worn.

Subsets of a small set are everywhere in problems with `n ≤ 20`: which cities to visit, which items to take, which people to put in a group. A mask holds one subset, and loops over masks visit all of them. This article gives the loop over all subsets, the loop over the subsets of one given set (its submasks), and the counting argument that shows why a double loop over a mask and all its submasks costs `3^n` and not `4^n`. Two problems then use the loops: a knapsack with up to twenty items and a count of ways to split people into groups that get on with each other.

### The picture: a wardrobe with three states

> [!picture] Not packed, packed and left in the bag, packed and worn
> Each garment is in one of three states. A pair (outfit, sub-outfit) is a choice of one state for every garment.
>
> | In the wardrobe | In the program |
> |---|---|
> | a garment | a bit position `i` |
> | the packed garments | a mask `m` (bit `i` is 1 if the garment is packed) |
> | the garments worn on the train | a submask `s` of `m`: every bit of `s` is also in `m` |
> | the garments packed but not worn | `m ^ s`, the rest of the mask |
> | three states per garment | the pair `(m, s)` has `3` choices per bit |
> | the number of plans for `n` garments | `3^n` pairs |

![Four garments, each with its state. The coat is packed and worn, the scarf is packed and left at home, the boots are not in the outfit, the hat is packed and worn. The note says the outfit is 1101, the sub-outfit is 1001 and that the pairs number 3 to the power 4, which is 81.](img/wardrobe.svg)

The trace lists the submasks of `1011`, from the mask itself down to 0, with the arithmetic behind each step.

{{trace: BITS-02/submask.trace.md}}

Take the row for `sub = 1000`. The number `1000 - 1` is `0111`, which has ones in the three lower places. The `&` with the mask `1011` removes the place that the mask does not have, and leaves `0011`. So the next submask is `0011`: the loop jumped over the places `0100` and `0111`, which are not submasks of `1011`.

### The idea in plain words

**All subsets of** `n` **elements.** A subset is a mask. All subsets are the numbers `0, 1, 2, ..., 2^n - 1`. A loop `for (int m = 0; m < (1 << n); ++m)` visits each once.

**All subsets of size** `k`. Loop over all masks and keep those with `popcount(m) == k`. The cost is `2^n` for the loop. For small `k` and large `n` there are faster ways, but for `n ≤ 20` this is enough.

**All submasks of a mask** `m`. The submasks are the numbers whose bits are all in `m`. Start with `s = m`. To go to the next one, compute `s = (s - 1) & m`. The subtraction borrows through the lowest set bit and the zeros below it, which turns the lowest set bit of `s` off and everything below it on. The `&` with `m` then removes the places that are not in `m`. The result is the next smaller submask. Stop after processing `s = 0`.

**Why not stop when** `s` **becomes 0?** The submask 0 (the empty set) is part of the family. A loop of the form `for (s = m; s > 0; s = (s - 1) & m)` visits all but the empty set. To include 0, process it after the loop, or use the form with a `break` after the body, as in the code below.

**Complement within the mask.** For a submask `s` of `m`, the other part of the split is `m ^ s`, which is the same as `m & ~s`. Loops that split a set into two parts use this.

**The cost of the double loop.** Take every mask `m` from 0 to `2^n - 1` and all its submasks. How many pairs `(m, s)` are there? Each bit position is in one of three states: not in `m`; in `m` but not in `s`; in `m` and in `s`. Positions are independent, so there are `3^n` pairs. That is the total work, not `4^n`, which a pair of nested loops over all masks would suggest. For `n = 15` the number is 14 million, and for `n = 18` it is 387 million.

### A tiny example by hand

Take the mask `1011` (the elements 0, 1 and 3).

- The submasks, from the top: `1011`, `1010`, `1001`, `1000`, `0011`, `0010`, `0001`, `0000`. That is `2^3 = 8`, because the mask has three ones.
- The complement of `1001` inside the mask is `1011 ^ 1001 = 0010`. So `1001` and `0010` are a split of the set `{0, 1, 3}` into `{0, 3}` and `{1}`.

For the count of pairs, take `n = 2`. The masks `00, 01, 10, 11` have 1, 2, 2 and 4 submasks, in all `1 + 2 + 2 + 4 = 9 = 3^2`.

### The precise version

The code below has the three loops: all subsets of an `n`-element set, the submasks of a mask, and the masks of a given size.

{{code: BITS-02/snippets.cpp region=submasks}}

Rules to remember:

1. The loop over submasks must process 0 as well. The reliable shape is `for (sub = mask;; sub = (sub - 1) & mask) { body; if (sub == 0) break; }`.
2. If `mask = 0` the loop body runs once, with `sub = 0`.
3. The submasks come in decreasing order. A table that is filled in this order has the larger submasks first.
4. A double loop over a mask and its submasks costs `3^n`; a double loop over all pairs of masks costs `4^n`.
5. A table indexed by mask has `2^n` entries. Check the memory.

The measured table below counts the pairs. The second column is the number of subsets, the third the number of (mask, submask) pairs and the fourth the number of pairs of arbitrary masks. The last line was checked by running the loops.

{{code: BITS-02/pairs.run.md}}

### Why it works

**In one breath.** Subtracting 1 and masking jumps from one submask to the next smaller one, with no submask skipped, and each position independently has three states in a (mask, submask) pair.

**The full argument.**

*Claim 1: the loop visits each submask exactly once, in decreasing order.* Let `s > 0` be a submask of `m`, with `k` zeros at the end, so `s = A · 2^(k+1) + 2^k` where the bits of `A` and the bit at index `k` all belong to `m`. Then `s - 1 = A · 2^(k+1) + (2^k - 1)`, and the next value is `t = (s - 1) & m = A · 2^(k+1) + (m mod 2^k)`: the same high part `A`, a `0` at index `k`, and the bits of `m` below `k`. This `t` is a submask of `m`, and `t < s`.

No submask lies strictly between `t` and `s`. Let `u` be a submask of `m` with `u < s`. If `u` has the same high part `A`, its bit at index `k` must be 0 (otherwise `u ≥ s`), and its lower bits are a submask of `m mod 2^k`, so `u ≤ t`. If `u` has a different high part, then at the highest place where it differs from `s` it has a `0` where `s` has a `1`, so `u < A · 2^(k+1) ≤ t`. Either way `u ≤ t`. So the loop goes from each submask to the next smaller one without skipping any. It starts at `m`, the largest submask, and ends at 0.

*Claim 2: the number of submasks of `m` is `2^popcount(m)`.* Each of the `popcount(m)` places in `m` can be in `s` or not, and the places outside `m` must be 0.

*Claim 3: the total number of pairs `(m, s)` is `3^n`.* Count the pairs by the state of each place. The place is in `s` (and so in `m`), or in `m` but not `s`, or not in `m` (and so not in `s`). That makes three choices per place, independent of each other, so `3^n`. Equivalently, `Σ_m 2^popcount(m) = Σ_k C(n, k) 2^k = (1 + 2)^n = 3^n` by the binomial theorem.

**Check on the tiny example.** For `m = 1011` the loop gives 8 submasks, which is `2^3`. For `n = 2` the sum is `1 + 2 + 2 + 4 = 9 = 3^2`.

### What it costs

Visiting all subsets takes `2^n` steps. Visiting all submasks of one mask takes `2^popcount(m)`. A loop over every mask and all its submasks takes `3^n`: about `5 · 10^5` for `n = 12`, `1.4 · 10^7` for `n = 15` and `3.9 · 10^8` for `n = 18`. That is the largest `n` that fits in a typical time limit, and it often limits subset-splitting methods to `n ≤ 15` or so. Memory is `2^n` times the size of a table entry.

### Example problem E1: a knapsack with few items

> **Problem.** There are `n` items with weights `w_i` and values `v_i`. Choose a set of items whose total weight is at most `W` so that the total value is as large as possible. Print that value.
>
> Limits: `1 <= n <= 20`, `1 <= w_i, v_i <= 10^9`, `0 <= W <= 2 · 10^10`.
>
> Sample input: `3 10`, then the items `5 6`, `4 5` and `6 10`. Sample output: `15`.

For the sample: the items 2 and 3 together weigh 10 and are worth 15. The items 1 and 2 weigh 9 and are worth 11. The items 1 and 3 weigh 11, over the limit. The best is 15.

**Plan.**
1. **One entry per mask.** The weight and the value of a set come from the set with its lowest item removed, plus that item: `weight[m] = weight[m & (m - 1)] + w[ctz(m)]`, and the same for the value.
2. **Check the limit.** If the weight is at most `W`, update the best value.
3. **Fill in increasing order of** `m`. Since `m & (m - 1) < m`, the smaller mask is ready.

This is the table of [[BITS-02.03]] with one more column.

{{code: BITS-02/knap20.teach.cpp region=solve}}

The program was compared with a brute-force program that recomputes the weight and value of every subset by looping over all items. The 1,000 random inputs have 1 to 12 items with weights and values up to 10, up to 100 or up to `10^9`, and a limit `W` between 0 and the total weight plus one. The hand-made inputs include one item that does not fit (limit 0), one item that fits exactly, the sample, four items that all weigh more than `W = 1`, four items of weight `10^9` with `W = 2 · 10^10` (everything fits) and a five-item case with a `W` of 11 where the best choice is the items of weights 5 and 6.

**Cost.** `O(2^n)` time and `O(2^n)` memory: about a million entries for `n = 20`, two tables of 8 MB.

**Contest version.** The tables can be avoided with a depth-first search that adds items as it goes, and abandons a branch as soon as it is too heavy. It needs only `O(n)` memory.

{{code: BITS-02/knap20.contest.cpp region=snippet}}

### Example problem E2: peaceful groups

> **Problem.** There are `n` people, and `m` pairs of them who cannot be in the same group. Count the ways to split all the people into groups so that no group contains a quarrelling pair. The groups are not ordered, and no group is empty.
>
> Limits: `1 <= n <= 15`.
>
> Sample input: `4 2`, then the pairs `1 2` and `3 4`. Sample output: `7`.

For the sample, call the people A, B, C and D, with A and B quarrelling and C and D quarrelling. One way: everyone alone. Four ways with one pair together and two alone: `{A, C}`, `{A, D}`, `{B, C}`, `{B, D}`. Two ways with two pairs: `{A, C}, {B, D}` and `{A, D}, {B, C}`. Total `1 + 4 + 2 = 7`.

**Plan.**
1. **Which sets are peaceful.** `valid[m]` is true when nobody in `m` quarrels with anybody else in `m`. It follows from the set without its lowest person: `valid[m] = valid[rest] and person is not in conflict with rest`, where the person is `ctz(m)` and `rest = m & (m - 1)`. The conflicts of each person are kept as a mask.
2. **Count the splits.** `dp[m]` is the number of ways to split the set `m` into peaceful groups. `dp[0] = 1`.
3. **Avoid counting an order twice.** To list the groups in a fixed order, always choose the group that contains the lowest person of `m` first. That group is a peaceful submask of `m` that contains the lowest person. Then `dp[m] = Σ dp[m ^ sub]` over those submasks.

The double loop over a mask and its submasks costs `3^n`. For `n = 15` that is about 14 million steps.

{{code: BITS-02/teams.teach.cpp region=solve}}

The program was compared with a brute-force program that places each person in turn into an existing group or a new one, and rejects a placement next to a quarrelling person. The 1,000 random inputs have 1 to 8 people and a random list of quarrelling pairs of any density. The hand-made inputs include one person, two people with no quarrels (answer 2), two who quarrel (answer 1), three people with no quarrels (answer 5), three who all quarrel with each other (answer 1), the sample, six and eight people with no quarrels at all (the Bell numbers 203 and 4140) and a person who quarrels with all four others.

**Cost.** `O(3^n)`.

**Contest version.** Instead of testing all submasks for the lowest person, loop over the submasks of the others, `others = mask ^ low`, and add `low` to each. This cuts the work by a half and avoids the test.

{{code: BITS-02/teams.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] The wardrobe has only a few garments
> The suitcase picture makes the count of three states easy to see. It does not show that the loop is a number trick, or that an order matters.
>
> | The wardrobe says | The program must also know |
> |---|---|
> | each garment is packed or not | a mask is only a compact way to write the choice; the loop over masks does not know about garments |
> | the plans are all different | the plans `(m, s)` are different pairs, but for splitting a set into two parts, `(m, s)` and `(m, m ^ s)` are the same split seen from two sides |
> | `3^n` plans for four garments is 81 | for `n = 20` it is about 3.5 billion, which is too slow; the method only fits `n` up to about 15 to 18 |
> | the order of packing does not matter | in a dynamic programme the order of choosing groups does matter, and without a rule such as "the lowest person's group first" the same split is counted many times |

### Mistakes and misconceptions

> [!watch] The loop `for (s = m; s > 0; ...)` skips the empty set
> The condition `s > 0` stops before 0 is processed. If the empty submask matters, handle it separately or use the form with the `break` after the body.

> [!watch] Without the `& m`, the loop is not about submasks
> `s - 1` alone visits every number below `m`. The `& m` is what keeps only the submasks. A loop `for (s = m; s; --s)` visits all numbers up to `m` and wastes time.

> [!watch] Using `0` as the start for "decreasing from the mask"
> The loop must start at `m`. If it starts at 0 and counts up, it needs a different formula: `s = (s - m) & m`. Mixing the two forms gives an endless loop.

> [!watch] Counting the same split many times
> If a dynamic programme chooses any group of a set first, a split into `k` groups is counted `k!` times. Fix the order by always choosing the group that holds the lowest element.

> [!watch] A table of `2^n` entries can be too large
> `2^25` entries of 8 bytes is 256 MB. Check the limit. When `n` is too large for a table, search with a depth-first search and prune instead.

> [!watch] A 32-bit mask for 40 items
> If `n` goes above 30, a mask of type `int` does not fit, and `1 << n` overflows. Use `long long` and `1LL << n` for masks of up to 62 bits, and remember that a table of `2^n` still needs `n` about 25 at most.

> [!watch] The rest is `m ^ s`, not `~s`
> For the second group you need the people of `m` who are not in `s`. `~s` also switches on all bits outside `m`, and as an `int` it is negative. `dp[~s]` then reads outside the table. Use `m ^ s`, or `m & ~s`.

### Check yourself

**The step after zero** For mask 1010 in binary, list the submasks in descending order. If zero belongs in the answer, why can changing the loop test to “always true” hang the program?

<details class="answer">
<summary>Show the reasoning</summary>

The list is 1010, 1000, 0010, 0000. With an unsigned mask, subtracting one from zero gives all ones, so applying the original mask brings back 1010. Process the current value, break if it is zero, then take the next step. Starting from mask zero should run the body exactly once.

</details>

**1. Evaluate by hand.** List the submasks of `m = 1101` in the order of the loop.

<details class="answer">
<summary>Show answer</summary>

`1101`, then `(1101 - 1) & 1101 = 1100 & 1101 = 1100`, then `1011 & 1101 = 1001`, then `1000 & 1101 = 1000`, then `0111 & 1101 = 0101`, then `0100 & 1101 = 0100`, then `0011 & 1101 = 0001`, then `0000`.

That gives eight submasks: `1101, 1100, 1001, 1000, 0101, 0100, 0001, 0000`, which is `2^3` for the three ones of the mask.

</details>

**2. Count the work.** A programme loops over all masks of `n = 16` bits and, for each, over all its submasks. How many steps is that, roughly?

<details class="answer">
<summary>Show answer</summary>

`3^16 = 43,046,721`, about 43 million steps. That is fine for a one-second limit. For `n = 20` it would be `3^20 ≈ 3.5 · 10^9`, which is too slow.

</details>

**3. Find the flaw.** A student writes `for (int s = m; s > 0; s = (s - 1) & m) f(s);` to process all submasks of `m`, including the empty one. The empty submask is never processed. Give two fixes.

<details class="answer">
<summary>Show answer</summary>

The condition `s > 0` ends the loop when `s` reaches 0, before the body runs for 0.

Fix 1: call `f(0)` once after the loop. Fix 2: write the loop as `for (int s = m;; s = (s - 1) & m) { f(s); if (s == 0) break; }`. Both process the empty set once.

</details>

**4. Predict.** In E2 with three people and no quarrels, what is `dp` for each mask, and what is the final answer?

<details class="answer">
<summary>Show answer</summary>

With people 0, 1, 2 and no quarrels, every set is peaceful. `dp[001] = 1`, `dp[010] = 1`, `dp[100] = 1`. For two people, `dp[011] = 2` (together or apart), and the same for the other pairs. For all three, `dp[111] = 5`: all together (1), one pair and one alone (3), all alone (1).

</details>

**5. Design.** You need the number of ways to split a set of `n ≤ 15` people into exactly two non-empty groups that both are peaceful. How do you count it?

<details class="answer">
<summary>Show answer</summary>

Fix the lowest person in the first group. Loop over submasks `s` of the other people, put `low | s` in the first group and the rest `others ^ s` in the second. Count the split if both groups are non-empty and both are peaceful. Fixing the lowest person ensures that a split `{A, B}, {C}` is not counted a second time as `{C}, {A, B}`.

</details>

**6. Spot the cost.** A solution to a 20-person problem loops over all masks and, for each, over all submasks, doing a 20-step check inside. What is its cost, and how can it be cut?

<details class="answer">
<summary>Show answer</summary>

The loop is `3^20 ≈ 3.5 · 10^9` steps, and the check multiplies it by 20. It is too slow. Cut the cost by precomputing the answer of the check for each mask in a table of `2^20` entries, using the lowest-bit recurrence of [[BITS-02.03]]. Then the inner step is a lookup. Even so `3^20` is too many for most limits, so another method, for example a dynamic programme over single elements, may be needed.

</details>

### Variants and extensions

- **Two halves.** For `n` around 40, split the items in two halves of 20 and build the table of subset sums for each half. Combine the two tables with a sort and two pointers. The work is `2^20` per half instead of `2^40`.
- **Splits into two parts.** For a submask `s` of `m`, the pair `s` and `m ^ s` is a split of `m` into two parts. Each unordered split appears twice in the loop, once from each side. Fix the lowest element in the first part to list each split once.
- **Subsets in order of size.** Gosper's loop enumerates the masks with exactly `k` ones in increasing order without testing the others. It uses `x & -x` and a few more operations.
- **Dynamic programming over subsets.** Many problems define `dp[m]` as the best value for the set `m` and fill it from smaller sets. The transitions are either one element (a loop over bits, `O(n 2^n)`) or a whole group (a loop over submasks, `O(3^n)`).
- **Assigning tasks.** The classic assignment of `n` tasks to `n` workers with costs is `dp[m]` where `m` is the set of finished tasks and the next worker takes one more task: `O(n 2^n)`.

### What to practise next

- Return to [[BITS-02.01]] and read it again with the whole article in mind: the lowest bit, the popcount and the removal of a bit are the pieces that these loops are built from.
- Write the submask loop from memory, including the break for 0, and check it on a mask with no bits and on a mask with all bits.
- Count the splits of a set of 6 people with no quarrels by the dynamic programme, and check that the answer is 203.

### Quick recap

- All subsets of `n` elements are the masks `0` to `2^n - 1`; the submasks of `m` come from `s = (s - 1) & m`, from `m` down to 0, with 0 processed too.
- A mask has `2^popcount(m)` submasks, and the pairs (mask, submask) number `3^n` because each place has three states.
- Fill tables over masks from smaller masks: `m & (m - 1)` is the set without its lowest element.
- To count splits into groups, always choose the group of the lowest element first, so each split is counted once.
- Subset loops fit `n` up to about 20 for `2^n` and about 15 for `3^n`.
