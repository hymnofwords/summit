---
id: DP-03.06
title: "Optimal binary search trees"
level: L4
hard: false
prereqs: [DP-03.04]
cues: ["optimal binary search tree", "keys with access frequencies", "minimise expected search cost", "choose the root of an interval", "root removed from both sides", "weighted depth", "knuth optimization", "monotone optimal split", "opt[l][r-1] <= opt[l][r] <= opt[l+1][r]", "quadrangle inequality", "n squared interval dp"]
---

> [!story] The filing cabinet
> A clerk keeps four files in sorted order, labelled 1 to 4. Over a year they are looked up 4, 2, 6 and 3 times. The files are searched like a binary search tree: look at the file at the top, then go left or right depending on whether the one wanted comes before or after. A lookup costs the number of files looked at, so the top file costs 1 and a file two levels down costs 3. Which file should be at the top, and how should the rest be arranged, to make the year's total cost smallest?
>
> A tree with the heaviest file on top costs 26 here, and so does the best tree. Move to the keys with weights 2, 3 and 4 and "heaviest on top" costs 16 while the best costs 15.

This is a table of the same kind as the last three, with two differences. The split point is now a **root that leaves both sides**: it does not belong to either part. And the table has a property that lets you skip most of the splits, called **Knuth's speed-up**.

### The picture: a family tree of searches

> [!picture] A hanging mobile
> A mobile hangs from a ceiling. One bar hangs from the hook, and other bars hang below it. A key's depth is the number of bars between it and the ceiling, counting its own. Heavy keys should hang high, because every lookup pays for the whole path down.
>
> | On the mobile | In the program |
> |---|---|
> | the bar that hangs from the hook (for a group of keys) | the root `root` of the interval |
> | the keys hanging to the left of the root | keys `l..root - 1` |
> | the keys hanging to the right of the root | keys `root + 1..r` |
> | the weight of a key times its depth | the cost of a key |
> | hanging the whole group one level lower | every key's depth grows by 1: add `W(l..r)` |

![The best search tree for keys 1 to 4 with weights 4, 2, 6, 3. Key 3 is the root at depth 1, keys 1 and 4 hang below it at depth 2, and key 2 hangs below key 1 at depth 3. The costs are 6, 8, 6 and 6, a total of 26.](img/bst.svg)

### The idea in plain words

**Choose the root.** Every binary search tree on keys `l..r` has a root `k`, with a tree on `l..k - 1` on its left and a tree on `k + 1..r` on its right. Both subtrees are trees of the same kind on smaller intervals, so the table is again indexed by an interval.

**Hanging the subtrees one level lower.** In the whole tree, every key of the two subtrees is one level deeper than inside its own subtree. So each of their lookups pays 1 extra. Together with the root's own lookup, which pays 1 once for each use, the extra payment is the **total weight** of `l..r`.

**The recurrence.** `cost[l][r] = W(l..r) + min over root of (cost[l][root - 1] + cost[root + 1][r])`, where an empty interval costs 0.

**Compare with merging.** In section 04 the split was between two blocks that together were the whole interval. Here the root is taken *out*, and the two sides are separate subtrees. The sum of weights is added in both.

**Skipping splits.** The best root of `l..r` never lies left of the best root of `l..r - 1` or right of the best root of `l + 1..r`. So when filling `l..r` only the roots between those two need trying. Added up over the table, that makes the whole thing `O(n²)` instead of `O(n³)`.

### A tiny example by hand

Weights 4, 2, 6, 3 for keys 1 to 4.

> [!pause] Before the table: predict
> Keys 1 and 2 have weights 4 and 2. A tree with key 1 on top and key 2 below costs `4 · 1 + 2 · 2`. What is that, and what does the other arrangement cost?

{{trace: DP-03/bst.trace.md}}

With key 1 on top and key 2 below it costs `4 + 4 = 8`. With key 2 on top it costs `2 + 8 = 10`. The cell for keys 1 to 2 is 8, and the best root is 1.

For all four keys the best root is 3: the left side is the best tree on keys 1 to 2, worth 8, the right side is key 4 alone, worth 3, and the total weight 15 is added, giving `8 + 3 + 15 = 26`. The other roots give 31, 31 and 35.

### The precise version

**Optimal binary search tree with lookup weights.**
1. Compute prefix sums `pre` of the weights.
2. For every empty interval, `cost = 0`.
3. For `len = 1, ..., n`, for every `l` with `r = l + len - 1`:
   `cost[l][r] = (pre[r + 1] - pre[l]) + min over root in [l, r] of (cost[l][root - 1] + cost[root + 1][r])`.
4. The answer is `cost[1][n]`.

{{code: DP-03/bst.teach.cpp region=solve}}

**With Knuth's bounds.** Store `opt[l][r]`, the root that gave the minimum (the smallest one on ties). For `len ≥ 2` try only roots from `opt[l][r - 1]` to `opt[l + 1][r]`.

Rules to remember:

1. **The root is removed.** Neither side contains it, so the two sides are `l..root - 1` and `root + 1..r`.
2. **The total weight is added once per interval.** It is the price for hanging both subtrees one level lower and for the root's own lookup.
3. **Empty intervals are legal.** A root at an end has an empty side, worth 0.
4. **Knuth's bounds need intervals of length 1 filled first.** The bound for length 2 reads the roots of two intervals of length 1.

### Why it works

**In one breath.** A tree is a root with two subtrees; the subtrees are trees on smaller intervals, and hanging them one level lower adds each key's weight once.

**Proof.** We show `cost[l][r]` is the least total of `weight × depth` over all binary search trees on keys `l..r`, with the root at depth 1, by induction on the number of keys.

- *Base case.* With no keys the cost is 0.
- *Step.* A search tree on `l..r` has a root `k`, and its left subtree is a search tree on `l..k - 1`, its right subtree one on `k + 1..r`. A key in a subtree is one level deeper in the whole tree than in the subtree. So the cost of the whole tree is `w_k` (the root, at depth 1) plus the costs of the two subtrees plus the weight of every key in them (one extra level each), which is `W(l..r)` plus the costs of the two subtrees. The two subtrees can be chosen independently, so their best costs are `cost[l][k - 1]` and `cost[k + 1][r]`. Minimising over `k` gives the cell. ∎

**Why Knuth's bounds hold.** The proof is longer than the rest of the section and relies on a property of the weights, the quadrangle inequality, which holds because the cost added at each interval is a sum of weights. It was proved by Knuth in 1971 for this problem, and is stated here without proof. The program of this section checks the bounds on random inputs: over 3,000 random weight lists of 2 to 9 keys the bounds were never violated, and the plain table and the bounded table gave the same answer in every stress test.

**Check on the tiny example.** The table gives 26 and the best root 3. The other roots give 31, 31 and 35. ✓

### What it costs

Plain: `O(n²)` cells with `O(n)` roots each, so `O(n³)` time and `O(n²)` memory. With Knuth's bounds, the roots tried for the cells on one diagonal telescope: the total over a diagonal is at most `n`, so all `n` diagonals cost `O(n²)` altogether. In a run on random weights, the plain table tried 171,700 roots for `n = 100` and the bounded table 10,089; at `n = 2000` it was 1,335,334,000 against 4,017,137.

{{code: DP-03/knuth.run.md}}

The memory of both versions is `O(n²)`; the answer fits in `long long` when weights times `n` do.

### Example problem E1: the cabinet

> **Problem.** `n` keys in sorted order have lookup counts `w_1, ..., w_n`. They are placed in a binary search tree, and a lookup of a key at depth `d` (the root has depth 1) costs `d`. Print the least possible total cost.
>
> Limits: `1 ≤ n ≤ 2000`, `0 ≤ w_i ≤ 10^6`.
>
> Example: `4 2 6 3` gives 26. `1 100 1` gives 104. `1 2 3 4 5` gives 30.

**Plan.** The table of intervals with the root bounded by Knuth's rule. The plain table is `O(n³)` and would be about `10^9` steps for `n = 2000`.

The teaching version is the plain table; the contest version uses Knuth's bounds. The two were compared with a brute force that tries every tree shape by recursion, and with each other. The random inputs have 1 to 9 keys with weights in 0 to 39, or in 0 to 2 one time in three. The hand-made inputs include a single key `5` (5) and weight 0 (0), `1 100` and `100 1` (102 each), three equal weights (5), `1 100 1` (104), four zeros (0), `1 2 3 4 5` (30) and `34 8 50 21 16 5` (252).

**Cost.** Plain `O(n³)`; Knuth `O(n²)`.

**Contest version.**

{{code: DP-03/bst.contest.cpp region=snippet}}

### Worked example: when only the leaves carry weight

Three neighbouring files of sizes 1, 5, 1 are to be merged in pairs, and a merge costs the total size. The order of the files must be kept.

Huffman's method would merge the two small ones first: `2 + 7 = 9`. But they are not neighbours. With neighbours only, `1 + 5 = 6`, then 7, together 13.

This is a search tree whose data lie **only in the leaves**, in a fixed order. The interval DP of this lesson solves it, with the total of the interval as the cost of the root. With Knuth's bound it takes O(n²).

There is even a method in O(n log n), by Hu and Tucker, and a simpler one by Garsia and Wachs. The first phase merges as Huffman does, but only pairs between which no **unmerged** leaf stands. From it one takes only the **depths** of the leaves. The second phase builds a tree with these depths in the right order, and the theorem says that this always works. For contests it is enough to know that it exists: if `n` is 10^5 and the order is fixed, that is the name to look for.

### Where the picture breaks

> [!picture] Where the mobile stops helping
> A mobile is an arrangement of keys, and the keys are searched with equal care.
>
> | The picture says | What to remember |
> |---|---|
> | the cost of a lookup is its depth | with unsuccessful searches too (searches for keys not in the tree), the book version has extra weights for the gaps between keys |
> | only the shape matters | the keys must stay in sorted order: an in-order walk of the tree gives the sorted list, which is why the table is on intervals |
> | the root is cheap to change | a real tree on a changing key set needs rebalancing; this table assumes fixed counts known in advance |
> | the table is always cubic | with the monotone-root property, quadratic |
> | the same bounds work everywhere | Knuth's speed-up needs a property of the cost (the quadrangle inequality); it does not apply to every interval table |

### Mistakes and misconceptions

> [!watch] Putting the heaviest key on top
> It sounds right: the heaviest key should be found fastest. For the weights `2 3 4` the heaviest-on-top rule costs 16 and the best cost is 15. Over 3,000 random lists of 2 to 7 weights, the rule failed in 1,237.

> [!watch] Always using the middle key
> A perfectly balanced tree is not optimal for uneven weights. For the weights `2 26` the middle rule puts the light key on top and costs 54, while the best tree costs 30. It disagreed with the table on 2,189 of the 3,000 lists.

> [!watch] Leaving the root inside a side
> If the sides are `l..root` and `root + 1..r` the root is counted twice. The sides are `l..root - 1` and `root + 1..r`.

> [!watch] Forgetting the total weight
> Without the added `W(l..r)` every cell is 0, because a tree with no weights added costs nothing. The weight is what makes deeper keys expensive.

> [!watch] Using Knuth's bounds on a table that does not satisfy the property
> The monotone-root property comes from the cost, not from the shape of the loops. Applying the bounds to a cost for which it fails gives answers that are too large and no error.

> [!watch] Reading best roots that are not filled yet
> The bound for a length-2 interval reads the roots of two length-1 intervals. Set those roots first.

> [!watch] Rearranging the keys by weight
> It is tempting to sort the keys by weight and to build the tree from the rarest ones upwards, as for a Huffman code. But a search tree needs the **order of the keys**: smaller ones on the left. After rearranging, the search goes the wrong way. The intervals `l..r` run over the keys in sorted order.

### Check yourself

**1. Predict.** Two keys with weights 1 and 100. What is the cheapest tree?

<details class="answer">
<summary>Which key goes on top?</summary>

102. Put the key of weight 100 on top: `100 · 1 + 1 · 2`. The other way costs `1 + 200 = 201`.

</details>

**2. True or false.** The best root of an interval is always its heaviest key.

<details class="answer">
<summary>Look at 2, 3, 4</summary>

False. For the weights `2 3 4` the heaviest on top costs 16 and the best tree costs 15, with the key of weight 3 on top.

</details>

**3. Find the bug.** A program has the two sides as `cost[l][root]` and `cost[root + 1][r]` with `cost[l][r]` meaning the interval `l..r` inclusive. What goes wrong?

<details class="answer">
<summary>Which keys are in the left side?</summary>

The left side `l..root` still contains the root, so the root is counted twice and the answer is too large (or, with an infinite sentinel, infinite). The left side must be `l..root - 1`.

</details>

**4. What changes if...** searches for keys that are *not* in the tree also happen, with known counts?

<details class="answer">
<summary>Where do those searches end?</summary>

Each failed search ends at a gap between two neighbouring keys, so add gap weights to the intervals. The recurrence has the same shape, with the weight of the interval including the gaps it contains. This is the version in the book.

</details>

**5. Compute by hand.** Three keys with weights 1, 1, 1. The cheapest cost?

<details class="answer">
<summary>What shape of tree?</summary>

5. A balanced tree has the middle key at depth 1 and the two others at depth 2: `1 + 2 + 2 = 5`. A path would cost `1 + 2 + 3 = 6`.

</details>

**6. Explain it back.** In three sentences, say why the total weight is added in each cell.

<details class="answer">
<summary>What happens to depth?</summary>

Hanging two subtrees below a new root makes every key in them one level deeper, so every key pays for one more comparison. The root's own lookup is one comparison too. Adding the weight of all the keys in the interval counts both.

</details>

### Change one thing

Make the table plain, then bounded. Predict first: how many root choices does the bounded table save at `n = 1000`?

At `n = 1000` the plain table tries 167,167,000 roots and the bounded one 1,000,151, so it saves 99.4 percent, and both give the same answer. Output of `learn/code/DP-03/knuth.run.cpp`, shown above, and of `learn/work/DP-03/demos/v06.py`:

```text
optimal 26 heaviest root 26 middle root 31
Knuth bound violations with first-best roots: 0
```

### Variants and extensions

- **With failed searches.** The book version has weights for the gaps between keys.
- **The same bounds for other tables.** Merging neighbours (section 04) and cutting planks (section 03) have the same quadratic speed-up. The general method, with divide and conquer as its sibling, is the subject of [[DP-09]].
- **Huffman-like trees that keep an order.** When the leaves must stay in order, the tree is an alphabetic code; the table is nearly the same.
- **Printing the tree.** Store the best root for each interval and build the tree by recursion.

### What to practise next

- Fill the table for weights 3, 1, 4 by hand and compare with a brute force over the five trees.
- Check Knuth's bounds on the table of section 03 on a small example.
- Continue with the next section: folding a sequence.

### Quick recap

- A tree on keys `l..r` is a root plus two subtrees on `l..root - 1` and `root + 1..r`.
- `cost[l][r] = W(l..r) + min over root (cost[l][root - 1] + cost[root + 1][r])`.
- The root is taken out of both sides; empty sides cost 0.
- Plain: `O(n³)`. With Knuth's bounds on the root: `O(n²)`.
- Greedy rules (heaviest on top, balanced) fail.
