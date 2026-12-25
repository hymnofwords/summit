---
id: DS-11.05
title: "Block size"
level: L5
hard: false
prereqs: [DS-11.04]
cues: ["choose block size", "n over sqrt q", "balance two costs", "tuning constants", "Mo block size", "sqrt decomposition constant factor"]
---

> [!story] The postwoman's rounds
> A postwoman delivers letters along a long street and decides how to group the day's addresses. Tiny groups mean she crosses the whole street for each one. One huge group means she runs back and forth inside it all morning.
>
> Somewhere between lies a group size that wastes the least shoe leather, and it depends on how long the street is and on how many letters there are.

The **block size** is the one free number in these methods. It does not change the answers, only the time. A little algebra gives a good value, and a short measurement confirms it.

### The picture: two costs pulling opposite ways

> [!picture] A seesaw
> One cost grows with the block, the other shrinks. The total is lowest where they are level.
>
> | On the seesaw | In the algorithm |
> |---|---|
> | longer blocks | more left-pointer movement per query |
> | shorter blocks | more right-pointer sweeps |
> | level point | the best block size |
> | wide flat bottom | many sizes are nearly as good |

![Pointer moves against block size, lowest in between.](img/blocksize.svg)

### The idea in plain words

**Write both costs as formulas in** `B`**.** For Mo, the left pointer costs about `q x B`; the right pointer costs about `n x (n / B)`.

**Set them equal.** `qB = n^2 / B` gives `B = n / √q`.

**Total** is then about `2 n √q`. When `q` is much smaller than `n`, this beats `B = √n` by a wide margin on paper and in practice.

### A tiny example by hand

The program below counts real pointer moves for 2,000 random queries on 2,000 elements, using several block sizes.

> [!pause] Before the table: predict
> Which size gives the fewest moves, and how much worse are the two extremes?

{{trace: DS-11/blocksize.trace.md}}

With `n = q = 2000` the formula says `B = 2000 / √2000`, about 45. Read the table: that row is at or near the bottom, and both ends are many times worse. The neighbouring sizes, three times smaller or larger, cost less than twice as much, so a rough choice is enough.

### The precise version

For Mo with `q` queries on `n` elements:

- left pointer: at most `q x B` moves,
- right pointer: at most `(n / B) x 2n` moves, or about half that with snaking,
- best `B` is near `n / √q`.

The task below asks for the number of **equal pairs** in each range: pairs `i < j` with `a_i = a_j`. Adding a value that already occurs `k` times creates `k` new pairs.

{{code: DS-11/blocksize.teach.cpp region=solve}}

Rules to remember:

1. `B = max(1, n / √q)` for Mo.
2. **Use** `q` **as well as** `n`**,** not `√n` by habit.
3. **For other sqrt methods, redo the sum:** write the two costs and balance them.
4. **Measure before micro-tuning.**

### Why it works

**In one breath.** A sum of an increasing and a decreasing term is smallest where their product structure makes them equal.

**Proof.** Let `f(B) = qB + n^2 / B`. For positive numbers, `qB + n^2/B ≥ 2 √(q B x n^2 / B) = 2n √q`, with equality exactly when `qB = n^2 / B`. So no block size does better than `2n √q`, and `B = n / √q` achieves it.

**How flat is it?** At `B = 2B*` or `B*/2`, `f` is `2.5 n √q`, only a quarter more than the minimum. At `10 B*`, it is about five times the minimum.

**Check on the tiny example.** Adding the values `1, 1, 1` in turn contributes `0 + 1 + 2 = 3` pairs, which is `3 x 2 / 2`. ✓

### What it costs

| `n` | `q` | `B = √n` | `B = n / √q` | moves with `n / √q` |
|:---:|:---:|:---:|:---:|:---|
| `10^5` | `10^5` | 316 | 316 | about `6 * 10^7` |
| `10^5` | `10^3` | 316 | 3,162 | about `6 * 10^6` |
| `10^3` | `10^5` | 31 | 3 | about `6 * 10^5` |

Sorting costs `O(q log q)` on top.

### Example problem E1: equal pairs

> **Problem.** For each query `(l, r)`, count the pairs `l ≤ i < j ≤ r` with `a_i = a_j`.
>
> Limits: `1 ≤ n, q ≤ 10^5`.
>
> Example: `1 1 1 1 1`, query `(1,5)` gives `10`.

**Plan.** Mo with block `n / √q`, updating a pair total.

**Order of update.** On adding, first add the old count, then increase it. On removing, first decrease it, then subtract the new count. The two are exact inverses.

**Testing.** The program was compared with a map per query.

**Contest version.**

{{code: DS-11/blocksize.contest.cpp region=snippet}}

**Overflow.** A range of `10^5` equal values holds about `5 * 10^9` pairs: use `long long`.

### Balancing in other places

**Updates and queries.** In a block structure with `O(1)` updates and `O(B + n/B)` queries, take `B = √n`. If updates cost `O(B)` and queries `O(n/B)`, with `u` updates and `q` queries, then `B = √(n q / u)`.

**Rebuilding.** With rebuild cost `R` and per-item scan cost 1, the total is `(q / B) R + q B`, smallest at `B = √R`.

**Thresholds.** The same with preparation `n^2 / B` and query `qB`.

The recipe never changes: write the total as a function of `B`, find where the two terms are equal.

### Worked example: unequal constants

Suppose a single element step costs 1 unit but reading a block label costs 4, because labels are spread in memory. A query costs `2B + 4n/B`. Balance: `2B = 4n / B`, so `B = √(2n)`, somewhat larger than `√n`. In general, the side with the more expensive unit should be done fewer times.

### Mo with updates

Three pointers: left, right and time. With block `B` for both ends, the costs are about `qB` for each end and `n^2 t / B^2` for time, where `t` is the number of updates. When all are about `n`, balancing gives `B = n^{2/3}` and a total of `n^{5/3}`.

### Measuring in practice

The formula counts moves, and a move is not always the same price. When `add` touches a large table at random places, each move may cost a memory miss. When it touches a few bytes, it costs almost nothing. So treat the formula as the starting point and try two or three values around it on the largest input you can build.

A good test input has `n` and `q` at the limits, values spread to make the count table large, and query ends chosen at random. Time the whole program, not only the loop, since sorting `10^5` queries also costs something. If doubling and halving the block change the time little, stop tuning and spend the effort on `add` instead.

### Worked example: twelve elements, four choices

A block structure over the indices 0 to 11 answers range sums. A query reads single elements at the two ends and whole blocks between them. Ask for 1 to 10:

| block size | single elements | whole blocks | steps |
|:---:|:---:|:---:|:---:|
| 2 | 2 | 4 | 6 |
| 3 | 4 | 2 | 6 |
| 4 | 6 | 1 | 7 |
| 6 | 10 | 0 | 10 |

Small blocks cost many block steps, large ones many single steps. The minimum lies near `√12 ≈ 3.5`, and the two best sizes cost the same. This is the flat bottom of the curve, visible in twelve numbers.

At worst a query costs `2(B - 1)` single steps and about `n / B` block steps. The factor 2 moves the ideal size to `√(n / 2)`. So it is no accident that the smaller sizes do a little better here.

### Where the picture breaks

> [!picture] Where the formula misleads
> The formula counts moves, not time.
>
> | The picture says | What to remember |
> |---|---|
> | costs are equal units | real operations differ, especially cache misses |
> | queries are spread out | clustered queries can be far cheaper |
> | `q` is known | in online methods estimate it from the limits |
> | minimise moves | a cheaper `add` often matters more than `B` |

### Mistakes and misconceptions

> [!watch] Always using √n
> For `n = 10^5` and only 400 queries, `B = 316` moves the right pointer about `n · n / B`, 3·10^7 steps. With `B = n / √q = 5,000` both parts cost 2·10^6. That is a factor of 8 for one changed line.

> [!watch] Letting the formula give 0
> For `n = 100` and `q = 10^6`, `n / √q` is 0.1 and becomes 0 as an integer. The comparator then divides by zero and the program crashes. Write `max(1, …)`.

> [!watch] Calling `sqrt` in the comparator
> Sorting 10^5 queries calls the comparator about 2·10^6 times, and each call computes the same root twice. It also invites rounding trouble. Compute `B` once before the sort, and store the block number in the query if you like.

> [!watch] Counting pairs in an `int`
> 100,000 equal values form about 5·10^9 pairs. An `int` ends at about 2.1·10^9 and shows a negative number. Use `long long` for the running answer and for the stored results.

> [!watch] Raising the count before using it
> The first copy of a value forms no pair. The code `count[v]++; pairs += count[v];` adds 1, the pair of the element with itself. Add the **old** count first, then raise it. For removal: lower the count first, then subtract it.

> [!watch] Tuning on small tests
> With 100 elements all block sizes finish in 0 ms, and you learn nothing. Build a random test with the largest `n` and `q` of the statement, and try `B/3`, `B` and `3B`. The curve is flat near the best size, so three runs are enough.

> [!watch] Sorting the right ends upwards in every block
> At the start of each block, the right pointer runs back from the far end, without answering anything. Sort upwards in even blocks and downwards in odd ones. The way back is then used too, and up to half of the right moves disappear.

### Check yourself

**1. Predict.** `n = 10^5`, `q = 400`: the best block?

<details class="answer">
<summary>n over root q</summary>

`5,000`.

</details>

**2. True or false.** Any block size gives correct answers.

<details class="answer">
<summary>Time only</summary>

True. The block size changes only the order of the queries and the number of moves. Each window is still built exactly.

</details>

**3. Find the bug.** `int block = n / sqrt(q);` when `q > n^2`.

<details class="answer">
<summary>Zero</summary>

The block is 0 and the division `l / block` crashes.

</details>

**4. What changes if...** adding costs `O(log n)` and reading the answer `O(1)`?

<details class="answer">
<summary>Same balance</summary>

Both movements become slower by the same factor `log n`. The best block size balances them against each other, so it stays the same. Only the total grows by the factor.

</details>

**5. Compute by hand.** New pairs when adding a value already present 4 times.

<details class="answer">
<summary>Old count</summary>

`4`. The new copy forms one pair with each copy that is already in the window.

</details>

**6. Explain it back.** Why is the minimum flat?

<details class="answer">
<summary>Average of two ratios</summary>

A block `k` times too large costs only the factor `(k + 1/k)/2`. For `k = 2` that is 1.25, for `k = 1.2` less than 1.02. So you need not find the best value exactly.

</details>

### Reading the measured table

Look again at the counts for 2,000 queries on 2,000 elements. Block 1 makes 776,254 moves and block 2,000 makes 874,161. Block 45 makes 74,902, about ten times fewer.

The two bad ends fail for opposite reasons. With blocks of one, the queries are sorted by exact left end, so the left pointer barely moves while the right pointer jumps freely. With one block, the queries are sorted by right end only, so the right pointer creeps while the left pointer jumps. The formula `qB + n^2/B` describes both.

The measured values are smaller than the bound, because random queries do not cost the worst case. A bound tells you the shape; a measurement gives the constant.

### A balance with three terms

Sometimes there are three costs. A structure has `u` updates at cost `O(1)` and `q` questions that scan `B` items plus `n/B` blocks, while every `R` operations a rebuild costs `n`. Do not solve it all at once. Balance the two terms that depend on the same choice first, here `B` against `n/B`. Then treat the query cost as fixed and balance it against the rebuild to find `R`.

### When memory chooses for you

Some methods store a table of size `blocks x values`, or an answer for every pair of blocks. Then the block size is limited from below by memory, whatever the time formula says. With `n = 10^5` and blocks of 316, a table for every pair of blocks has about `10^5` entries, which is fine. With blocks of 30 it has about `10^7`, and with a list in each entry it no longer fits.

Work out the memory in the same breath as the time. If the two disagree, take the larger block and accept a little more scanning.

### Writing the choice in code

Compute the block once, before sorting, and give it a name. Clamp it to at least one. Leave a comment with the formula, so that a later change to the limits does not silently keep an old constant. A magic number such as 450 is correct for one set of limits and wrong for the next.

### Change one thing

`add` is `O(1)` but reading the answer is `O(√V)` over values, for example the `k`-th smallest in a range. Predict the best structure for counts. You have `n√n` updates and only `q` reads, so use blocks over values: `O(1)` update, `O(√V)` read. A Fenwick tree, with `O(log)` updates, would be slower here.

### Variants and extensions

- **With changes.** There are three pointers. Blocks of size `n^(2/3)` balance them, and the total is about `n^(5/3)` ([[DS-16.01]]).
- **Value blocks** for cheap updates and slower reads.
- **Three costs.** If three terms compete, set two of them equal first and then check the third. Cube roots appear instead of square roots.
- **Measure.** Time the program with half and with double the block size on a large random input, and keep the best.

### What to practise next

- Run your own count of moves.
- Derive `B` for a method with three costs.
- Continue with add and remove functions.

### Quick recap

- Write both costs in `B`, balance them.
- Mo: `B = n / √q`.
- The bottom is flat.
- Cheap operations matter more than exact `B`.
