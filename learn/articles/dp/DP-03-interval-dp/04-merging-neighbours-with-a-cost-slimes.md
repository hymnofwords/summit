---
id: DP-03.04
title: "Merging neighbours with a cost (Slimes)"
level: L4
hard: false
prereqs: [DP-03.03]
cues: ["merge adjacent piles", "cost of a merge is the sum", "merge neighbours until one remains", "slimes", "stones merging", "circular merging", "double the array for a circle", "prefix sums inside an interval dp", "huffman but only neighbours", "last merge splits the interval"]
---

> [!story] The coin piles on the shelf
> Five piles of coins stand in a ring on a round table, with 8, 1, 1, 2 and 6 coins, and the last pile is next to the first. A clerk may push two neighbouring piles together, and doing so costs as many seconds as there are coins in the new pile. The clerk repeats until one pile is left. How few seconds can it take?
>
> A natural plan is "always merge the two smallest piles". That is the right plan when *any* two piles may be merged. It fails when only neighbours may.

This section has two parts. First, the straight-line version, which is the cutting table of section 03 turned upside down. Then the ring, which adds one trick: **write the row twice**.

### The picture: a tournament bracket

> [!picture] A bracket of merges
> A merge process, run to the end, looks like a tournament bracket on the row: every match joins two adjacent blocks, and the last match joins two big blocks. The cost of a match is the number of coins in the joined block.
>
> | In the bracket | In the program |
> |---|---|
> | the final match | the **last merge**, joining `l..k` and `k + 1..r` |
> | the two sides of the final match | `cost[l][k]` and `cost[k + 1][r]` |
> | the coins in the joined block | `pre[r + 1] - pre[l]` (prefix sums) |
> | a pile of the row | a leaf, with `cost[i][i] = 0` |
> | a coin's share of the bill | it pays once for each match its block takes part in, so its depth in the bracket |

![The ring of piles 8, 1, 1, 2, 6 written twice in a row, ten cells. Five windows of five piles start at positions 0 to 4 with costs 34, 34, 39, 38 and 36. The window starting at 0 is highlighted as the best.](img/ring.svg)

### The idea in plain words

**Choose the last merge.** Whatever the order of merges, the final merge joins a block `l..k` with a block `k + 1..r`. Each side was built by merges of its own, which never touch the other side. So the cost of the best plan for `l..r` is the best cost of the left side, plus the best cost of the right side, plus the cost of the final merge, which is the total number of coins in `l..r`.

**Try every split.** The last merge can be at any `k` from `l` to `r - 1`. The table takes the minimum.

**Prefix sums make the final merge free to compute.** `pre[i]` is the sum of the first `i` piles. The coins in `l..r` are `pre[r + 1] - pre[l]`.

**The same table as the sticks.** Cutting a plank into pieces of lengths 2, 2, 3 and 3 and gluing them back have the same cost, 20. Section 03 chose the *first* cut; here we choose the *last* merge, and the table is the same.

**A ring has no end.** Cut the ring open at one place and you have a row, but which place? Instead write the row twice, `8 1 1 2 6 8 1 1 2 6`, and look at every window of five piles. Each window is one way to open the ring. The answer is the best window.

### A tiny example by hand

The ring 8, 1, 1, 2, 6, with the last pile next to the first.

> [!pause] Before the table: predict
> Every plan ends with one merge that joins all the coins. How many coins is that, and how much of the answer is already fixed before any choice is made?

{{trace: DP-03/ring.trace.md}}

The final merge always costs 18, all the coins on the table, so 18 of the answer is fixed. The other three merges cost 16 together in the best plan: `10 + 4 + 2`. Opening the ring at different places gives 34, 34, 39, 38 and 36. The answer, 34, is the smallest.

### The precise version

**Cheapest merging of a row (and of a ring).**
1. Compute `pre`, the prefix sums.
2. For a row of `n` piles set `cost[i][i] = 0`.
3. For `len = 2, ..., n`, for every `l` with `r = l + len - 1`:
   `cost[l][r] = min over k in [l, r) of (cost[l][k] + cost[k + 1][r]) + pre[r + 1] - pre[l]`.
4. A row's answer is `cost[0][n - 1]`.
5. For a **ring**: build the doubled row `b[0..2n - 1] = a[i mod n]`, fill the table for it with lengths up to `n`, and the answer is the minimum of `cost[s][s + n - 1]` over `s = 0..n - 1`.

{{code: DP-03/ring.teach.cpp region=solve}}

Rules to remember:

1. **The last merge is the split.** It is the only thing the two sides share.
2. **Prefix sums, not loops.** The cost of the last merge is a difference of two prefix sums.
3. **Never merge across the edge of a row.** On a ring the doubled row stands for the edge, and only windows of length at most `n` are used.
4. **The doubled table has twice as many starts.** For each length there are about `2n` windows instead of `n`, so the ring costs about twice the work of a row. Fill only lengths up to `n`.

### Why it works

**In one breath.** Any order of merges ends with one merge that joins a left block and a right block of the original row, and the order inside the two blocks is free.

**Proof.** We show `cost[l][r]` is the least total cost of merging piles `l..r` into one, by induction on `r - l`.

- *Base case.* One pile needs no merge: cost 0.
- *Step.* Take any complete merge plan for `l..r`. Its last merge joins two blocks. Because every merge is of neighbours, those blocks are `l..k` and `k + 1..r` for some `k`. The merges that built each block are a complete plan for that block and use only its piles. So the total is a plan for `l..k` plus a plan for `k + 1..r` plus the last merge, which costs `pre[r + 1] - pre[l]` whatever the plans were. The best total over plans and over `k` is the cell. ∎

**Why the doubled row covers the ring.** A merge plan on the ring also ends with a last merge, which joins two arcs `A` and `B` that together make the whole ring. Every earlier merge happens inside `A` or inside `B`, so none of them crosses the two points where `A` and `B` meet. Open the ring at one of those points and the plan is a plan on a straight row `A` then `B`, with the same cost. Conversely, a plan on any window of the doubled row is a plan on the ring. So the best over all windows is the best over all plans.

**Check on the tiny example.** The window starting at 0 costs 34, and the table's other windows cost 34, 39, 38 and 36, so the minimum is 34. ✓

### What it costs

For a row: `O(n²)` cells, `O(n)` splits each, so `O(n³)` time and `O(n²)` memory. For a ring: the doubled table has `(2n)²` cells but only lengths up to `n` are used, so there are about `2n` windows of each length: still `O(n³)`, with a constant about twice that of a row. `n = 400` is comfortable; `n = 2000` needs the speed-up of section 06, which applies to this cost (it satisfies the quadrangle inequality). Values: the total is at most `n` times the sum of piles, so use `long long`.

### Example problem E1: the ring of piles

> **Problem.** `n` piles stand in a ring; pile `i` has `a_i` coins. Merging two neighbouring piles costs the coins in the new pile. Merge until one pile remains. Print the least total cost.
>
> Limits: `1 ≤ n ≤ 400`, `1 ≤ a_i ≤ 10^6`.
>
> Example: `8 1 1 2 6` gives 34. `5 1 1 5` gives 21. `1 100 1` gives 104.

**Plan.** The doubled row and the table of lengths up to `n`.

The program was compared with a brute force that merges any two neighbouring piles on the actual circle, in every possible order. The random inputs have 1 to 7 piles of 1 to 30 coins. The hand-made inputs include a single pile (0), two piles `3 4` (7), three equal piles (5), `1 100 1` (104), `5 1 1 5` (21), `1 2 3 4 5` (33) and `9 1 9 1 9 1` (80).

**Cost.** `O(n³)` time, `O(n²)` memory (for the doubled table, `O(4n²)`).

**Contest version.**

{{code: DP-03/ring.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the bracket stops helping
> A bracket assumes that only neighbours play each other.
>
> | The picture says | What to remember |
> |---|---|
> | only neighbours merge | if *any* two piles may merge, the greedy "merge the two smallest" (Huffman coding) is optimal and no table is needed |
> | the cost is the coins in the new pile | with a cost such as the product of the two sizes, or a fee depending on both sides, the same split works but the final merge's cost is not a prefix-sum difference |
> | the table has a quadratic number of cells | the number of cells is quadratic, but the work for each is linear: cubic overall |
> | a ring is a doubled row | only for costs that do not depend on where the ring is opened except through the window |
> | every merge costs the new pile | some versions charge only for the smaller side; the split is the same, the cost term differs |

### Mistakes and misconceptions

> [!watch] Always merging the smallest neighbouring pair
> On the row `7 9 2 9` this greedy rule costs 56, while the best plan costs 54. The smallest pair is not always on the best side of the final merge.

> [!watch] Using Huffman when only neighbours may merge
> Merging the two smallest piles anywhere gives a lower bound that may not be reachable. On the ring `4 1 3 2` the unrestricted cost is 19 and the neighbours-only cost is 20.

> [!watch] Treating a ring as a row
> The ring `8 1 1 2 6` read from a different place, `1 2 6 8 1`, costs 39 as a row but only 34 as a ring. On 3000 random rows of 2 to 6 piles, the row cost from a fixed start differs from the ring cost in 643 of them.

> [!watch] Looping over all lengths up to 2n
> A window of length `n + 1` merges a pile with itself. Fill the doubled table only for lengths up to `n`.

> [!watch] Adding up the stretch inside the loop
> Adding the piles from `l` to `r` for every cell makes the program `O(n⁴)`. One prefix-sum difference is `O(1)`.

> [!watch] Overflow
> The total is at most `n` times the sum of all piles. With `n = 400` and piles of `10^6` that is `1.6 * 10^11`.

> [!watch] Paying for a single pile
> A pile that is alone needs no merge, so `cost[i][i] = 0`. If you fill the diagonal with the pile sizes, the row `3 4` costs `3 + 4 + 7 = 14` instead of 7. The size of a pile is paid only when it takes part in a merge.

### Check yourself

**1. Predict.** Row `3 4`. What is the cost?

<details class="answer">
<summary>How many merges are there?</summary>

7. One merge, of the two piles, with 7 coins in the result.

</details>

**2. True or false.** On the ring `1 100 1`, the cheapest plan merges the two piles of 1 coin first.

<details class="answer">
<summary>Which piles are neighbours on a ring?</summary>

True. On the ring the two 1's are neighbours (the last pile is next to the first), so the plan costs `2 + 102 = 104`. Any plan that merges the 100 first costs `101 + 102 = 203`. As a row, the two 1's are not neighbours and the best cost is 203.

</details>

**3. Find the bug.** A ring program fills the doubled table for all lengths up to `2n`. What goes wrong?

<details class="answer">
<summary>What is a window of length n + 1?</summary>

Windows longer than `n` contain some pile twice, so the program would be merging a pile with its own copy. Only windows of length at most `n` mean something.

</details>

**4. What changes if...** the cost of a merge is the *larger* of the two sizes?

<details class="answer">
<summary>Which part of the table changes?</summary>

The final merge's cost is no longer a prefix-sum difference; it is `max(pre[k + 1] - pre[l], pre[r + 1] - pre[k + 1])`, depending on the split. The structure of the table is the same.

</details>

**5. Compute by hand.** The ring `5 1 1 5`. The cheapest plan?

<details class="answer">
<summary>Which merge first?</summary>

21. Merge the two 1's: cost 2. Merge a 5 with that pile of 2: cost 7. Merge the last 5: cost 12. The total is `2 + 7 + 12 = 21`.

</details>

**6. Explain it back.** In three sentences, say why the last merge is a good choice of split.

<details class="answer">
<summary>What do the two sides share?</summary>

The two sides of the last merge share nothing but the cost of the merge itself, which is the same for any plans of the sides. So the best plan for the whole is the best plan for each side plus that cost.

</details>

### Change one thing

Merge the piles 4, 1, 3, 2 with any two allowed (Huffman) and with neighbours only. Predict first: which is cheaper?

Any two: 19. Neighbours only: 20 (and 20 on the ring too). Output of `learn/work/DP-03/demos/v04.py`:

```text
ring 34 line from 0 34 line starts [34, 34, 39, 38, 36]
[4, 1, 3, 2] line 20 greedy adjacent 20 ring 20 huffman 19
greedy adjacent differs 319 of 3000; example [7, 9, 2, 9] 54 56
```

### Variants and extensions

- **Row version.** The table without the doubling: a plain row of piles.
- **Cost depends on the pair.** The final merge's cost may be a function of `l`, `k` and `r`.
- **Knuth's speed-up.** For this cost the best split is monotone, so the table takes `O(n²)` time (section 06).
- **Merging with a limit on group size.** Add the number of piles in the block to the state.
- **Reconstructing the plan.** Store the best `k` for each cell and print the tree, as in the trace.

### What to practise next

- Fill the table for `1 100 1` as a row and as a ring by hand.
- Change the cost to the larger of the two sizes and see which plan wins on `4 1 3 2`.
- Continue with the next section: matrix-chain multiplication.

### Quick recap

- Choose the last merge: it splits the row into two independent blocks.
- `cost[l][r] = min over k (cost[l][k] + cost[k + 1][r]) + pre[r + 1] - pre[l]`.
- A ring is a doubled row; take windows of length `n` and the best start.
- `O(n³)` time; Knuth's speed-up can bring it to `O(n²)`.
- Merging only neighbours costs more than merging any two; greedy fails.
