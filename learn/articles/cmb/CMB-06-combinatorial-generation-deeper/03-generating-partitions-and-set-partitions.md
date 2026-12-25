---
id: CMB-06.03
title: "Generating partitions and set partitions"
level: L6
hard: false
prereqs: [CMB-06.02]
cues: ["integer partitions", "set partitions", "restricted growth string", "Bell numbers", "Stirling numbers", "Ferrers diagram", "split into groups"]
---

> [!story] Stones and teams
> A child splits four identical stones into heaps: one heap of four, or three and one, or two and two, and so on. Then the child splits three friends into teams. The friends have names, so which friend goes with which matters.
>
> Both are "splitting up", but they are counted and generated quite differently.

An **integer partition** writes `n` as a sum where order does not matter. A **set partition** divides named items into unlabelled blocks. Each has a clean generator once a single canonical form is chosen.

### The picture: heaps of blocks

> [!picture] Parts never grow
> Write the parts from largest to smallest, and every partition has exactly one spelling.
>
> | With stones and friends | In the program |
> |---|---|
> | heaps of stones | parts of `n` |
> | largest heap first | non-increasing list |
> | friends | items `0..m-1` |
> | team names do not matter | blocks are unlabelled |
> | name teams in order of first member | restricted growth string |

![One spelling per object.](img/partitions.svg)

### The idea in plain words

Avoid duplicates by construction. For integers, each part may not exceed the one before. For sets, item `i` may join an existing block or open the next new one.

### A tiny example by hand

Partitions of 4 and set partitions of 3 items. The two columns of the table are separate lists.

> [!pause] Before the table: predict
> How many of each?

> [!pause] Predict first
> Is `0, 2, 1` a valid block labelling?

<details class="answer">
<summary>Then check</summary>

No. Label 2 appears before label 1; the canonical spelling is `0, 1, 2`.

</details>

{{trace: CMB-06/partitions.trace.md}}

Five integer partitions of 4 and five set partitions of 3 items.

### The precise version

`integerParts(left, most)` chooses the next part `x` from `min(left, most)` down to 1. `setParts` chooses a label from 0 to `used` inclusive, where `used` is the number of blocks so far.

{{code: CMB-06/partitions.teach.cpp region=solve}}

Rules to remember:

1. **Parts non-increasing.**
2. **A new block gets the next unused label.**
3. **Undo the choice after recursing.**
4. **Know the counts before you generate.**

### Why it works

**In one breath.** Each object has exactly one canonical spelling, and the recursion produces canonical spellings only.

**In more detail.** Sorting the parts of a sum in non-increasing order gives a unique list, and the recursion builds exactly the non-increasing lists with the right total: the next part is bounded by the previous one and by what is left, and part 1 is always available, so no branch gets stuck. For sets, order the blocks by their smallest item and label them `0, 1, 2, ...` in that order. The label of item `i` is then at most one more than the largest label among earlier items. Conversely every such string describes one set partition. So both recursions are one-to-one with the families they list.

**Check on the tiny example.** For 4: `4; 3 1; 2 2; 2 1 1; 1 1 1 1`. For three items: `000, 001, 010, 011, 012`. ✓

### What it costs

Time proportional to the output: `p(n)` partitions, the Bell number `B(m)` set partitions, each printed in `O(n)` or `O(m)`.

### Example problem E1: two lists

> **Problem.** Print all partitions of `n` with largest parts first, then all set partitions of `m` items as label strings.
>
> Limits: `n ≤ 12`, `m ≤ 6` in the tests.
>
> Example: `1 1` gives one of each.

**Plan.** The two recursions.

**Testing.** Compared with deduplicating all compositions and all labellings.

**Contest version.**

{{code: CMB-06/partitions.contest.cpp region=snippet}}

### How fast the counts grow

| n | partitions of n | set partitions of n items |
|:---:|:---:|:---:|
| 5 | 7 | 52 |
| 10 | 42 | 115975 |
| 12 | 77 | 4213597 |
| 20 | 627 | about 5·10^13 |
| 50 | 204226 | far beyond reach |

Integer partitions grow slowly enough that enumeration works up to about `n = 80`. Set partitions explode: beyond about 13 items, enumerate nothing and use a subset dynamic programme instead. Deciding this from the limits is half of the problem.

### Counting without listing

The number of partitions of `n` into parts of size at most `k` obeys `P(n, k) = P(n, k-1) + P(n-k, k)`: either no part equals `k`, or remove one that does. That is an `O(n^2)` table, the same as unbounded knapsack. Euler's pentagonal number theorem gives `p(n)` in `O(n·√n)`, useful for `n` up to about `10^5` modulo a prime.

For sets, the Stirling numbers of the second kind count partitions into exactly `k` blocks: `S(m, k) = k·S(m-1, k) + S(m-1, k-1)`. The new item joins one of the `k` blocks or stands alone. The Bell number is the sum over `k`. These are the same two choices the recursion makes, which is why the generator and the formula agree.

### Pictures that prove things

Draw a partition as rows of squares, longest on top. Reading the columns instead of the rows gives the **conjugate** partition. Conjugation swaps "at most `k` parts" with "every part at most `k`", so the two counts are equal, with no algebra. A second classic identity says that partitions into distinct parts are as many as partitions into odd parts: split each odd part's multiplicity into powers of two.

### Stepping without recursion

To get the next partition in reverse lexicographic order, find the rightmost part larger than 1, reduce it by one, and redistribute the freed unit together with all the trailing ones into parts no larger than the reduced value, as large as possible first. From `4 1 1 1` this gives `3 3 1`: the 4 becomes 3, the freed total is `1 + 3 = 4`, and it is split as `3 1`. The loop uses no stack and is easy to get right if you test it against the recursive version.

For set partitions the next restricted growth string is found by scanning from the right for the first position whose label can still be increased, increasing it, and resetting everything after it to 0, while maintaining the running maximum for each prefix.

### Generating with constraints

Constraints fit naturally into the recursion. Distinct parts: recurse with `x - 1` as the new bound. Exactly `k` parts: stop when the list has `k` entries and require that the rest is zero, pruning when `left` is smaller than the parts still needed. Blocks of bounded size: keep a size per label and skip full blocks. Prune as early as possible, so that every branch of the recursion leads to at least one output; then the running time stays proportional to what is printed.

### When listing is the right tool

Some problems have no good formula for the objective, for instance "split the tasks among identical machines and minimise the longest load" with ten tasks. Set partitions are exactly the distinct assignments, so enumerating them avoids trying each grouping `k!` times over. With labelled machines you would enumerate `k^m` assignments; with identical ones, restricted growth strings cut that by up to a factor of `k!`.

### Worked example: counting partitions quickly

Euler found a recurrence with very few terms:

`p(n) = p(n-1) + p(n-2) - p(n-5) - p(n-7) + p(n-12) + p(n-15) - …`

The distances 1, 2, 5, 7, 12, 15 are the pentagonal numbers `k(3k-1)/2` and `k(3k+1)/2`, and the signs change after every two terms.

With `p(0) = 1`, `p(1) = 1`, `p(2) = 2`, `p(3) = 3`, `p(4) = 5`:

- `p(5) = 5 + 3 - 1 = 7`, where the 1 is `p(0)`,
- `p(6) = 7 + 5 - 1 = 11`, where the 1 is `p(1)`,
- `p(7) = 11 + 7 - 2 - 1 = 15`.

Only about `√n` terms are not zero. So all values up to `n` take `n · √n` steps, against `n²` with the knapsack. For `n = 10^5` that is some 50 million steps.

### Worked example: the k-th partition

The table `P(n, m)`, partitions of `n` with parts up to `m`, also finds a partition by its number. In the order "largest first part first", the partitions of 5 are `5, 41, 32, 311, 221, 2111, 11111`. Which one is number 4?

- First part 5: `P(0, 5) = 1` partition. `4 > 1`, so skip, 3 left.
- First part 4: `P(1, 4) = 1`. Skip, 2 left.
- First part 3: `P(2, 3) = 2`. `2 ≤ 2`, so the first part is 3.
- Rest 2 with parts up to 3, number 2: first part 2 gives 1 partition, skip, 1 left. First part 1: then 1 again.

Result `3 1 1`. ✓ It is the same descent as for brackets, words and permutations: count the completions, skip whole blocks.

A **random** partition comes from the same table: choose the number at random. Choosing the parts at random one after the other would not be fair.

### Where the picture breaks

> [!picture] Where stones and friends differ
> Identical versus named things.
>
> | The picture says | What to remember |
> |---|---|
> | any order of heaps looks the same | the program fixes one order |
> | teams can be given colours | then blocks are labelled and the counts multiply |
> | small numbers feel manageable | Bell numbers explode near 13 |
> | empty heaps are possible | partitions have no zero parts |

### Mistakes and misconceptions

> [!watch] Letting a part exceed the one before
> Then 4 appears as `3+1` and also as `1+3`. You count 8 instead of 5. If each part is at most as large as its predecessor, every partition has exactly one written form.

> [!watch] Allowing any number for a new block
> The labels `0, 2, 1` and `0, 1, 2` both say "three single items". With free labels three items give 27 rows instead of 5. A new block always gets the next unused number.

> [!watch] Passing on the old limit
> From 4 you choose 2. If the next call still allows parts up to 4, `2 + 2` is fine, but for 7 you also get `2 + 5`. The new limit is the part you have just chosen, or the rest if that is smaller.

> [!watch] Not taking the part back
> After the branch `3 + 1` the list still holds 3 and 1. The next branch adds 2 and 2 and prints `3 1 2 2`. For each `push_back` before the call there must be a `pop_back` after it.

> [!watch] Mixing up partitions and compositions
> 4 has five partitions, but eight ordered sums, `2^3`. "In how many ways can you climb 4 steps?" counts the order, "how can you split 4 equal coins into heaps?" does not. Look whether `3+1` and `1+3` are two answers.

> [!watch] Listing all set partitions of twenty items
> There are about 5.2 · 10^13 of them. At 10^8 per second that takes six days. Up to 12 or 13 items it works. For more, count with the triangle, or use DP over subsets.

> [!watch] Using the binomial recurrence for blocks
> A new item may join any of the `k` existing blocks. So `S(4, 2) = 2 · S(3, 2) + S(3, 1) = 7`. Without the factor 2 you get 4. The factor says **which** block it joins.

### Check yourself

**1. Predict.** How many partitions does 5 have?

<details class="answer">
<summary>List them</summary>

Seven: `5, 4+1, 3+2, 3+1+1, 2+2+1, 2+1+1+1, 1+1+1+1+1`.

</details>

**2. True or false.** The partitions of n into at most 2 parts number n/2 rounded down, plus 1.

<details class="answer">
<summary>Count the smaller part</summary>

True. The smaller part can be 0, 1, 2, … up to `⌊n/2⌋`, and the larger one is then fixed. For 5 these are 5, 4+1 and 3+2.

</details>

**3. Find the bug.** `for (int b = 0; b < used; ++b)`.

<details class="answer">
<summary>New block</summary>

The case `b == used`, a new block, is missing. Then all items land in one block or none. Use `b <= used`.

</details>

**4. What changes if....** blocks are labelled and may be empty?

<details class="answer">
<summary>Assignments</summary>

Each item chooses one of `k` boxes freely, so there are `k^m` ways.

</details>

**5. Compute by hand.** `S(3, 2)`.

<details class="answer">
<summary>Recurrence</summary>

3: one of the three items stands alone, the other two are together.

</details>

**6. Explain it back.** Why is conjugation a proof?

<details class="answer">
<summary>Rows and columns</summary>

It assigns to each diagram of one kind exactly one of the other, and applied twice it leads back. So both families are equally large, without counting either.

</details>

**7. Cost.** Enumerating partitions of 40?

<details class="answer">
<summary>Table</summary>

About 37 thousand lists (exactly 37,338), a matter of milliseconds. For 100 it would already be 190 million.

</details>

### A second worked example: dividing tasks

Three tasks of length 3, 3 and 4 are to be split between identical machines, minimising the longest load. The set partitions into at most two blocks are `000`, `001`, `010` and `011`. Their longest loads are 10, 6, 7 and 7. The best is `001`: the two short tasks together and the long one alone. With labelled machines there would be eight assignments, each of these appearing twice.

To enforce at most `k` blocks, change the loop bound to `b <= min(used, k - 1)`. To require exactly `k`, keep only strings that reach `used = k`, and cut a branch as soon as the items left are fewer than the blocks still missing.

### Testing a partition generator

Compare the number of outputs with the table of counts above, then check that every output sums to `n` and is non-increasing, and that no output repeats. For set partitions, check that each label is at most one more than the largest earlier label. These checks need no second generator and catch the usual mistakes of a wrong bound or a missing pop.

### Change one thing

Count partitions into distinct parts instead. Predict. It becomes a 0/1 knapsack: loop the totals downward for each part.

### Variants and extensions

- **Exactly `k` parts.** Take 1 from each part: `p(n, k) = p(n − 1, k − 1) + p(n − k, k)`. Either a part 1 vanishes or all parts shrink.
- **Different parts or odd parts.** There are equally many partitions of both kinds. For 5: `5, 4+1, 3+2` and `5, 3+1+1, 1+1+1+1+1`.
- **Pentagonal numbers.** Euler's recurrence finds `p(n)` with about `√n` terms per value ([[CMB-07.06]]).
- **Small changes for set partitions.** Restricted growth strings can be listed so that each step moves only one element to another block.

### What to practise next

- List partitions of 6 by hand.
- Implement the next-partition step.
- Continue with necklaces.

### Quick recap

- Canonical spelling.
- Non-increasing parts.
- Restricted growth labels.
- Check the count first.
