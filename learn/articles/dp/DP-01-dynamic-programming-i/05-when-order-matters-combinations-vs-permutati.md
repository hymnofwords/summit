---
id: DP-01.05
title: "When the order matters"
level: L3
hard: false
prereqs: [DP-01.03, DP-01.04]
cues: ["when order matters", "ordered versus unordered counting", "combinations versus permutations", "compositions", "partitions of a number", "ordered sums", "sequences with a sum", "sum of distinct parts", "0/1 choice per item", "loop order decides what is counted", "choose the last part", "choose parts one at a time", "no two equal neighbours in a sequence", "subtract the bad case", "inclusion of the previous part", "counting sets versus counting sequences", "backwards loop to use each part once"]
---

> [!story] The hiker's diary
> A hiker climbs a hill with `n` metres of height by taking strides of 1, 2 or 3 metres, and writes every stride in a diary. One day she takes 1, then 3. Another day 3, then 1. The two days have the same strides but she calls them different climbs, because the diary is a list and a list has an order. Her cousin keeps a different diary: for each climb he ticks which stride sizes were used, and the two days give the same ticks. Both are counting "ways to climb", and both are right, but they give different numbers. The first counts **sequences**, the second counts **sets**. Dynamic programming handles both, but the table has to be built in a different way, and the difference is usually a single loop.

The first three sections counted objects that were built from left to right, so the order was part of the object. Many problems ask for sums or combinations of parts where the order may or may not count. If you get this wrong, the answer is too large or too small by a factor that changes with the input, and a sample with small numbers can hide it. This section shows both kinds side by side: ordered sums with a restriction on neighbours, and unordered sums of different parts.

### The picture: a row of tiles and a bag of tiles

> [!picture] A row against a bag
> The same tiles can be counted in two ways.
>
> | With the tiles | In the program |
> |---|---|
> | laying tiles in a row, left to right | an ordered object: a **sequence** of parts |
> | `1 3` and `3 1` look different in the row | they are two objects, counted twice |
> | dropping the tiles into a bag | an unordered object: a **set** (or multiset) of parts |
> | `1 3` and `3 1` are the same bag | they are one object, counted once |
> | the last tile you put in the row | the **last part**: for sequences we decide it first |
> | going through the tile sizes one by one and deciding "in the bag or not" | for sets we decide **one part at a time** |
> | a tile size that may go into the bag only once | the **0/1 choice**; the sum is updated backwards so a size is not reused |

![Two panels. On the left, rows of tiles labelled way 1 (one, three), way 2 (three, one), way 3 (one, two, one): ordered counting. On the right a bag holding one and three, counted as one way. A note says that for ordered counts we decide the last part and for unordered counts we decide part sizes one at a time.](img/order.svg)

The trace lists the objects for the small case `n = 4` with parts 1 to 3 in the ordered problem with the rule "no two neighbouring parts are equal", and for `n = 6` in the unordered problem with different parts. The tables show how the numbers are built.

{{trace: DP-01/order.trace.md}}

In the table for the ordered problem, the cell for sum 4 and last part 1 has the value 2: the sequences `1 2 1` and `3 1`. The sequence `1 1 2` and the sequence `2 1 1` do not appear because they have two equal neighbours. Below it, the three sequences of sum 4 are listed. For the unordered problem with sum 6, the four sets are `{1, 2, 3}`, `{1, 5}`, `{2, 4}` and `{6}`.

### The idea in plain words

**Ordered counting: decide the last part.** A sequence of parts with sum `s` ends in some part `p`. Remove it and what is left is a sequence with sum `s - p`. So `ways[s]` is the sum of `ways[s - p]` over all allowed `p`. The sum goes over the last part, and the different last parts give different sequences, so nothing is counted twice.

**A rule about neighbours needs the last part in the state.** If the rule says "no two equal neighbours", then the sequences that can be extended by `p` are the ones that do not end in `p`. So we keep two tables: `total[s]`, the number of valid sequences with sum `s`, and `ends[s][p]`, the number of those that end in the part `p`. The number of valid sequences with sum `s` and last part `p` is then `total[s - p] - ends[s - p][p]`: take all sequences of sum `s - p` and throw away the ones that already end in `p`. The subtraction replaces a loop over all the other last parts, which would be slower.

**Unordered counting: decide one part at a time.** Take the part sizes in a fixed order, `1, 2, 3, ...`, and for each size choose whether it is in the bag. After the sizes up to `part` have been decided, `ways[s]` is the number of bags of those sizes that add up to `s`. Adding the size `part` can either leave a bag as it was or put `part` into it, so `ways[s] += ways[s - part]`. Because the sizes are decided in a fixed order, each bag is built in exactly one way, whatever order you imagine its parts in. That is what makes the count a count of bags.

**Each part once, or many times.** If a size can be used only once (distinct parts), the update for a size must not see its own effect. Running the sum `s` downwards from `n` to `part` makes sure that `ways[s - part]` still belongs to the bags that were built before this size was considered. If a size may be used any number of times, running `s` upwards lets a bag use it again.

**The loop order decides what is counted.** For a problem with a fixed set of part sizes that may be reused, an outer loop over the sums with an inner loop over the sizes counts sequences (each sum is built by its last part), and an outer loop over the sizes with an inner loop over the sums counts bags (each size is decided once, in a fixed order). The two programs differ only in which loop is outside. For parts `{1, 2}` and sum 3, the first counts three sequences (`1 1 1`, `1 2`, `2 1`) and the second counts two bags (`1 1 1` and `1 2`).

### A tiny example by hand

**Ordered with no equal neighbours.** `n = 5`, parts `1, 2, 3`. We fill `ends[s][p]` and `total[s]`, with `total[0] = 1`.
- `s = 1`: part 1 only: `total[0] - ends[0][1] = 1 - 0 = 1`. So `ends[1][1] = 1`, `total[1] = 1`.
- `s = 2`: part 1: `total[1] - ends[1][1] = 1 - 1 = 0` (the only sequence of sum 1 is `1`, and `1 1` is forbidden). Part 2: `total[0] - ends[0][2] = 1`. So `total[2] = 1` (the sequence `2`).
- `s = 3`: part 1: `total[2] - ends[2][1] = 1 - 0 = 1` (`2 1`); part 2: `total[1] - ends[1][2] = 1 - 0 = 1` (`1 2`); part 3: `1` (`3`). `total[3] = 3`.
- `s = 4`: part 1: `total[3] - ends[3][1] = 3 - 1 = 2` (`1 2 1` and `3 1`); part 2: `total[2] - ends[2][2] = 1 - 1 = 0`; part 3: `total[1] - ends[1][3] = 1`. `total[4] = 3`.
- `s = 5`: part 1: `total[4] - ends[4][1] = 3 - 2 = 1` (`1 3 1`); part 2: `total[3] - ends[3][2] = 3 - 1 = 2` (`3 2`, `2 1 2`); part 3: `total[2] - ends[2][3] = 1` (`2 3`). `total[5] = 4`.

The four sequences are `2 3`, `3 2`, `1 3 1`, `2 1 2`.

**Unordered with different parts.** `n = 6`. `ways = [1, 0, 0, 0, 0, 0, 0]`.
- Size 1, `s` from 6 down to 1: `ways[1] += ways[0]`. Now `ways[1] = 1`.
- Size 2: `ways[3] += ways[1]` (1), `ways[2] += ways[0]` (1). Now `ways = [1, 1, 1, 1, 0, 0, 0]`.
- Size 3: `ways[6] += ways[3]` (1), `ways[5] += ways[2]` (1), `ways[4] += ways[1]` (1), `ways[3] += ways[0]` (becomes 2). Now `ways = [1, 1, 1, 2, 1, 1, 1]`.
- Size 4: `ways[6] += ways[2]` (2), `ways[5] += ways[1]` (2), `ways[4] += ways[0]` (2).
- Size 5: `ways[6] += ways[1]` (3), `ways[5] += ways[0]` (3).
- Size 6: `ways[6] += ways[0]` (4).

The answer is 4, the four bags of the trace.

### The precise version

Ordered sums with no equal neighbours. The table `ends[s][p]` and the totals are modulo `10^9 + 7`.

{{code: DP-01/snippets.cpp region=sequences}}

Unordered sums of different parts. The loop over the sums runs downwards.

{{code: DP-01/snippets.cpp region=distinct-parts}}

Rules to remember:

1. **Ask first: does the order count?** Read the statement for the words "different order", "arrangements", "sequences" or "sets", "combinations". Test your reading on a tiny case.
2. **For sequences, decide the last part.** Sum over its possible values.
3. **For sets, decide one size at a time in a fixed order.** The outer loop is over the sizes.
4. **For one use of each size, run the sums downwards.** For unlimited use, run them upwards.
5. **For a rule on neighbours, remember the last part** (or the information about it that the rule needs), or subtract the sequences that would break the rule.
6. **Check the answer on a small case by listing the objects**, as the trace does.

### Why it works

**In one breath.** Sequences are sorted by their last part and sets by the largest part they contain, so every object is counted in exactly one group, and each group is counted by the smaller table.

**The full argument.** We prove the two recurrences.

*Ordered with no equal neighbours.* Let `E(s, p)` be the number of valid sequences with sum `s` and last part `p`, and `T(s)` the sum of `E(s, p)` over all `p`, with `T(0) = 1` for the empty sequence. A valid sequence with sum `s` and last part `p` is a valid sequence with sum `s - p`, followed by `p`, where the sequence before `p` must not end in `p`. Conversely, take any valid sequence with sum `s - p` that does not end in `p` and append `p`: the result is valid, has sum `s`, and ends in `p`. These two maps are inverse to each other, so `E(s, p)` equals the number of valid sequences of sum `s - p` not ending in `p`, which is `T(s - p) - E(s - p, p)`. For `s = p` the sequence before `p` is the empty one, which does not end in `p`, so the formula gives `T(0) - E(0, p) = 1 - 0 = 1`.

*Unordered with different parts.* Let `W_j(s)` be the number of sets of different parts, all from `1..j`, with sum `s`. A set whose parts are all at most `j` either does not contain `j` (there are `W_{j-1}(s)` such sets) or contains it, and then removing `j` gives a set of different parts at most `j - 1` with sum `s - j` (there are `W_{j-1}(s - j)` such sets). The two cases do not overlap, and every set falls in one of them. So `W_j(s) = W_{j-1}(s) + W_{j-1}(s - j)`. The in-place loop computes this correctly if every `ways[s - j]` that it reads still holds `W_{j-1}`, that is, has not been updated for `j` yet. Going from `s = n` down to `j` updates large sums first, and the value `ways[s - j]` is at a smaller index, so it is updated later. If the loop ran upwards, `ways[s - j]` would already hold `W_j`, which allows `j` to be used twice.

*Why the loop order decides.* For parts that may be reused, the ordered count is `T(s) = Σ_p T(s - p)` (outer loop over `s`), and the unordered count is `W_j(s) = W_{j-1}(s) + W_j(s - j)` (outer loop over the sizes, `s` upwards).

**Check on the tiny example.** The ordered table for `n = 5` gave the sequences `2 3`, `3 2`, `1 3 1`, `2 1 2`, and the trace lists the three sequences of sum 4 in full. The unordered table for 6 gave 4 bags, and the trace lists them.

### What it costs

The ordered table has `n · k` entries and each takes constant time, so the time and memory are `O(n · k)`. The unordered table has `n` cells updated for each of the `n` sizes: `O(n²)` time and `O(n)` memory.

The run compares the two counts for the same `n`: the number of ordered sequences, with parts from 1 to `n` and no equal neighbours, and the number of unordered sets of different parts.

{{code: DP-01/orders.run.md}}

Ordered counts explode (two and a half billion at `n = 40`) while the counts of bags grow slowly (1 113 at `n = 40`). This is why the problem statement must say which one is wanted, and why the answer for the ordered kind is asked modulo a prime. The two counts agree for `n` up to 2 and then separate quickly.

### Example problem E1: ordered sums with no equal neighbours

> **Problem.** Count the sequences of whole numbers, each between 1 and `k`, that add up to `n` and in which no two neighbouring numbers are equal. The order counts: `1 3` and `3 1` are different. Print the count modulo `10^9 + 7`.
>
> Limits: `1 <= n <= 2000`, `1 <= k <= 2000`.
>
> Sample input: `5 3`. Sample output: `4`.

In the sample the sequences are `2 3`, `3 2`, `1 3 1` and `2 1 2`, as in the example above. The sequences `1 1 3`, `1 2 2` and `5` are not allowed (equal neighbours or a part larger than 3).

**Plan.**
1. **State.** `ends[s][p]` is the number of valid sequences with sum `s` that end in `p`; `total[s]` is their sum over `p`.
2. **Transition.** `ends[s][p] = total[s - p] - ends[s - p][p]`, taken modulo `10^9 + 7` with the modulus added before the remainder.
3. **Base.** `total[0] = 1`. **Answer.** `total[n]`.

{{code: DP-01/nodouble.teach.cpp region=solve}}

The modulus is added before the remainder because the subtraction can give a negative number, and `%` on a negative number in C++ gives a negative result.

The program was compared with a slow one that builds every sequence by recursion, trying each next part that differs from the last, and counts the ones that reach the sum exactly. The random inputs have `n` from 1 to 16 and `k` from 1 to 6. The hand-made inputs include `1 1`, `2 1` and `3 1` (where `k = 1` allows only the single sequence `1`, and only for `n = 1`), `1 5`, `4 2`, `5 3` (the sample), `6 6`, `10 4`, `7 1`, `12 3`, `16 6` and `2 2`.

**Cost.** `O(n · k)` time and memory. For `n = k = 2000` that is 4 million cells.

**Contest version.** The same two tables.

{{code: DP-01/nodouble.contest.cpp region=snippet}}

### Example problem E2: sums of different parts

> **Problem.** In how many ways can `n` be written as a sum of different positive whole numbers? The order does not matter: `1 + 3` and `3 + 1` are the same way. Print the count modulo `10^9 + 7`.
>
> Limits: `1 <= n <= 5000`.
>
> Sample input: `10`. Sample output: `10`.

For `n = 10` the ten ways are `10`, `1+9`, `2+8`, `3+7`, `4+6`, `1+2+7`, `1+3+6`, `1+4+5`, `2+3+5` and `1+2+3+4`.

**Plan.**
1. **State.** After considering the sizes `1..part`, `ways[s]` is the number of bags of those sizes with sum `s`.
2. **Transition.** For each size `part`, for `s` from `n` down to `part`, `ways[s] += ways[s - part]`.
3. **Base.** `ways[0] = 1`. **Answer.** `ways[n]`.

{{code: DP-01/distinct.teach.cpp region=solve}}

Parts larger than `n` cannot be used, so the outer loop stops at `n`.

The program was compared with a slow one that builds the sets in increasing order by recursion, choosing each next part larger than the one before, and counting the ones that reach the sum. The random inputs have `n` from 1 to 40. The hand-made inputs are `n` = 1, 2, 3, 4, 5, 6, 9, 10, 15, 20, 30 and 36.

**Cost.** `O(n²)` time and `O(n)` memory: about 12.5 million additions for `n = 5000`.

**Contest version.** The same two loops.

{{code: DP-01/distinct.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where tiles and bags stop helping
> The row and the bag are the two extremes, and problems are not always so clean.
>
> | The tiles say | What the program must also handle |
> |---|---|
> | a row and a bag are the only two kinds | some problems count arrangements of a multiset (a row with repeated tiles), where the answer needs a division by the repeat counts, or a state that tracks how many of each kind are left |
> | the bag does not care about order | the program does: the loop order over sizes is a fixed order that makes each bag appear once, and a different loop order can count the bag several times |
> | tiles can be taken out of the bag again | a table update in place cannot be undone; if a part must be removed (counting with a minus sign), a different method is needed |
> | the sizes are a short list | for large `n` the number of sizes and the number of sums together set the cost; `n²` is fine for 5000, not for `10^6` |

### Mistakes and misconceptions

> [!watch] Swapping the loops without noticing
> With coins 1 and 2 there are three sequences for the total 3: `1+1+1`, `1+2` and `2+1`. If the loop over the **coins** is outside, the result is 2, because `1+2` and `2+1` count as one set. Both programs look right. Decide which one is asked for, and test with this case.

> [!watch] Running the sums upwards for a use-once problem
> If each size may be used at most once, an upward loop lets the same size be used again within the same pass and gives a larger count. Run `s` downwards.

> [!watch] Forgetting that the empty sequence is not allowed to end in `p`
> In the subtraction `total[s - p] - ends[s - p][p]`, for `s = p` the second term is 0 because the empty sequence has no last part. If you initialise `ends[0][p]` to 1 by mistake, the sequence of a single part is lost.

> [!watch] Negative remainders
> A running sum modulo 5 is 1, and you subtract an old value 4. The right remainder is 2, but `(1 - 4) % 5` is −3 in C++. Each later sum takes the wrong sign with it. Add the modulus before the remainder: `(1 - 4 + 5) % 5`.

> [!watch] Dividing an ordered count to get an unordered count
> Dividing by the number of orderings works only when all the parts are different. When the same part can appear twice, the number of orderings varies from set to set, and there is no single divisor.

> [!watch] Believing a restriction on neighbours needs the whole history
> Only the last part matters here, so a table of last parts is enough. Look for the smallest piece of the past that the rule reads.

> [!watch] Reading below zero
> For the part 3 and the total 1, `ways[s - p]` is `ways[-2]`. In C++ that is some other memory, and the count becomes random. Start the loop at `s = p`, or test `s >= p` first. Below that, the part does not fit.

### Check yourself

**1. Two diaries.** Strides of 1 and 2, height 4. How many sequences? How many bags? (Strides may be reused.)

<details class="answer">
<summary>Show answer</summary>

Sequences: 5 (`1111`, `112`, `121`, `211`, `22`). Bags: 3 (`1111`, `112`, `22`).

</details>

**2. The subtraction.** In `ends[s][p] = total[s-p] - ends[s-p][p]`, what does the subtracted term count?

<details class="answer">
<summary>Show answer</summary>

The valid sequences with sum `s - p` that already end in `p`. Appending `p` to them would create two equal neighbours, so they must be removed.

</details>

**3. Hand run.** For `k = 2`, what are `total[1]`, `total[2]`, `total[3]` and `total[4]`?

<details class="answer">
<summary>Show answer</summary>

`total[1] = 1` (`1`), `total[2] = 1` (`2`; `1 1` has equal neighbours), `total[3] = 2` (`1 2`, `2 1`), `total[4] = 1` (`1 2 1`; `2 2` and `1 1 2` are not allowed and `2 1 1` neither).

</details>

**4. Direction.** Why does the unordered loop for different parts run `s` downwards?

<details class="answer">
<summary>Show answer</summary>

So that `ways[s - part]` has not yet been updated for this part. Otherwise the part could be used again, and the count would be of bags where parts may repeat.

</details>

**5. Counting equal parts.** Which direction would count the bags in which each part may be used many times, and what does the answer for `n = 4` become?

<details class="answer">
<summary>Show answer</summary>

Running `s` upwards. The count for `n = 4` becomes 5: `4`, `3+1`, `2+2`, `2+1+1`, `1+1+1+1`. With different parts only it is 2: `4` and `3+1`.

</details>

**6. Spot the bug.** A student fills `ends[s][p]` with `total[s - p]` and no subtraction. For which input does the answer first differ from the correct one?

<details class="answer">
<summary>Show answer</summary>

For `n = 2`. With `k = 2` the program counts `1 1` as well as `2`, so it prints 2 and not 1. Equal neighbours first appear in a sequence of two equal parts, and the smallest sum that allows them is 2.

</details>

### Variants and extensions

- **Bounded copies.** If a size may be used at most `c` times, the update becomes a sum over `0..c` copies, which a prefix sum or a sliding window can do fast.
- **A limit on the number of parts.** Add the number of parts to the state: `ways[parts][s]`. This gives the partitions of `n` into exactly `m` parts.
- **Other rules on neighbours.** "No two neighbours that add up to more than `k`" needs the last part in the state and a sum over compatible last parts.
- **Counting subsets with a given sum.** This is the unordered problem with each item once, the 0/1 choice. The items are numbers from the input and not `1, 2, 3, ...`.
- **Large** `n`. For `n` up to `10^9` with a few part sizes and ordered counting, the recurrence is linear and a matrix power gives the answer in `O(log n)`.

### What to practise next

- Go on to [[DP-01.06]], where the state is a number and the steps are operations.
- Work out by hand how many bags of parts from `{1, 2, 3}` (reuse allowed) add up to 6, and check with an upward loop.
- Change E1 so that neighbours may not differ by exactly 1 and decide what changes in the transition.

### Quick recap

- Sequences are counted by deciding the last part; sets are counted by deciding one size at a time in a fixed order.
- A rule on neighbours is handled by keeping the last part in the state, or by subtracting the sequences that would break it.
- For use-once sizes the loop over sums runs downwards; for unlimited use it runs upwards.
- The loop order alone can change a count of sequences into a count of sets.
- The ordered count grows much faster than the unordered count, so the statement must be read for which one is wanted.
- Always test the reading of the statement on a tiny case by listing the objects.
