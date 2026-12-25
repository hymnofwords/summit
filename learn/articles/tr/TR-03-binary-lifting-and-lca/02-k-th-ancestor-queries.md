---
id: TR-03.02
title: "k-th ancestor queries"
level: L5
hard: false
prereqs: [TR-03.01]
cues: ["k-th ancestor", "go up k steps", "k levels above", "binary representation of k", "company hierarchy k-th boss", "node at depth d on the path to the root"]
---

> [!story] The chain of command
> A soldier asks: "Who is the officer 13 ranks above me?" The army has a table of jumps of 1, 2, 4 and 8. Thirteen is 8 + 4 + 1, so three lookups answer it, not thirteen.
>
> The binary digits of the number you want **are** the list of jumps to make.

The table of [[TR-03.01]] answers jumps of power-of-two length. Any other length `k` is a sum of powers of two, one for every 1 in the binary form of `k`.

### The picture: paying with coins of 1, 2, 4, 8

> [!picture] Making change for a distance
> Paying 13 with coins worth 8, 4, 2 and 1 uses each coin at most once: 8 + 4 + 1. Climbing 13 floors works the same way, one jump per coin used.
>
> | With coins | With the tree |
> |---|---|
> | the amount | `k` |
> | a coin of value `2^j` | the jump `up[·][j]` |
> | paying it in full | climbing exactly `k` |
> | coins used at most once | each bit of `k` once |
> | the order of coins | any order gives the same ancestor |

![From node 8, one jump of one step to node 7 and one jump of two steps to node 3.](img/kth.svg)

### The idea in plain words

**Read the bits of** `k`**.** For each `j` with bit `j` set, move to `up[v][j]`. After all set bits, `v` is the answer. If `k` exceeds the depth of `v`, there is no such ancestor.

Because all jumps go straight up the same path, the order in which you apply them does not matter.

### A tiny example by hand

The tree of the last section. Find the 3rd ancestor of node 8.

> [!pause] Before the table: predict
> Which two jumps are used, and which node do you pass through?

{{trace: TR-03/kth.trace.md}}

Bit 0 jumps from 8 to 7. Bit 1 jumps two steps from 7 to 3. Bit 2 is not set. The answer is node 3, three edges above 8.

### The precise version

**Query** `kth(v, k)`**.**
1. If `k > depth[v]`, there is no answer.
2. For `j = 0, 1, ..., LOG-1`: if bit `j` of `k` is set, set `v = up[v][j]`.
3. Return `v`.

{{code: TR-03/kth.teach.cpp region=solve}}

Rules to remember:

1. **Check depth first.** It also protects against a `k` far larger than the table can express.
2. `k = 0` **returns** `v` **itself.**
3. **Loop to** `LOG`**,** or while `k > 0`.
4. **The answer** `0` **means "none",** so print `-1` or whatever the statement asks.

### Why it works

**In one breath.** Binary expansion writes `k` as a sum of distinct powers of two, and climbing is additive.

**Proof.** Let `k = 2^a + 2^b + ...` with distinct exponents. Climbing `x` edges and then `y` edges is the same as climbing `x + y` edges along the path to the root. After applying all jumps you have climbed exactly `k`. The check `k <= depth[v]` ensures the path is long enough, so no jump leaves the tree.

**Order independence.** Climbing is movement along one fixed path from `v` to the root, so it commutes.

**Check on the tiny example.** `3 = 1 + 2`: from 8 to 7, then to 3. Going by 2 first: 8 to 6, then 1 step to 3. Same node. ✓

### What it costs

`O(log n)` per query, at most `LOG` jumps. Memory is the table. For `q = 2 * 10^5` queries, about four million lookups.

### Example problem E1: the chain of command

> **Problem.** For a tree rooted at 1, answer `q` queries `(v, k)`: print the `k`-th ancestor of `v`, or `-1`.
>
> Limits: `1 ≤ n, q ≤ 10^5`, `0 ≤ k ≤ 10^9`.
>
> Example: on the chain `1-2-3-4-5`, `(5, 3)` gives `2` and `(5, 5)` gives `-1`.

**Plan.** Depth and table, then one bit loop per query.

**Testing.** The program was compared with repeated parent steps on random trees, with many `k` larger than any depth.

**Contest version,** shifting `k` down:

{{code: TR-03/kth.contest.cpp region=snippet}}

**Why test depth before the loop.** With `k = 10^9` the loop would index level 29, past the end of a 17-level table.

### Uses of the k-th ancestor

**Ancestor at a given depth.** The ancestor of `v` at depth `d` is `kth(v, depth[v] - d)`. Many path problems reduce to this.

**The k-th node on a path.** Given `a`, `b` and their lowest common ancestor `c`, the path from `a` to `b` has `depth[a] - depth[c]` edges upward and `depth[b] - depth[c]` downward. The `k`-th node (counting from `a` at `k = 0`) is `kth(a, k)` if `k` is at most the upward part, and otherwise `kth(b, total - k)`.

**Is** `u` **an ancestor of** `v`**?** It is exactly when `depth[u] <= depth[v]` and `kth(v, depth[v] - depth[u]) == u`. With DFS entry and exit times this test is `O(1)`, see [[TR-04]].

**Highest ancestor with a property.** If a property is true for a node and then stays true or false going up in one direction only, jump from the largest power down: take a jump if the landing node still satisfies the property. This is binary search on the path, using the table directly.

### Binary search on the path

Suppose every node holds a price and prices only increase towards the root. Find the highest ancestor of `v` with price at most `x`.

1. For `j` from large to small:
2. If `up[v][j] != 0` and `price[up[v][j]] <= x`, set `v = up[v][j]`.
3. The final `v` is the answer.

The large-to-small order matters here. Each level is tried once, and the distance climbed is built bit by bit, from the top.

On a chain with prices `9, 7, 4, 3, 1` from the root down and `x = 5` from the leaf: try 4 steps, price 9, too big; try 2 steps, price 4, accept; try 1 step from there, price 7, too big. The answer has price 4.

### Worked example: how far does the fuel last?

Every edge towards the root costs fuel. A lorry at node `v` has `F` litres. How far up does it get? Store next to each jump its total cost. Then go from the largest jump down, and take a jump whenever the fuel is enough.

Take the chain `8, 7, 6, 3, 1` with costs `6, 5, 3, 1` and `F = 12`.

- Jump of 4: costs `6 + 5 + 3 + 1 = 15`. Too much.
- Jump of 2: costs 11, enough. Now at 6 with 1 litre left.
- Jump of 1: costs 3. Too much.

It ends at node 6. ✓ This works because costs are never negative, so a longer way never costs less. One lookup per level, no separate binary search.

### Worked example: a tree that keeps growing

New leaves are added while questions arrive. Lifting can cope with that. When `v` is added below `p`, all rows of `p` are already complete. So fill the row of `v` at once: `up[0][v] = p`, then `up[j][v] = up[j-1][up[j-1][v]]`. That costs `O(log n)` per leaf.

Add node 9 below node 8 in the tiny tree. Its row: 1 step leads to 8, 2 steps lead to 7. For 4 steps take the 2-step jump of node 7, which leads to 3. Counting confirms it: `9, 8, 7, 6, 3`. ✓

Methods with an Euler tour cannot do this so easily. A new leaf shifts all positions behind it. If leaves are added and all questions are known in advance, build the final tree first and answer then.

### Where the picture breaks

> [!picture] Where the coins stop helping
> Change-making only climbs.
>
> | The picture says | What to remember |
> |---|---|
> | you know the amount in advance | with a condition instead of a count, try jumps from large to small |
> | coins go one way | the k-th node on a path between two nodes needs both halves |
> | the tree is fixed | adding leaves is easy, since a new node only needs its own row; changing parents is not |
> | each query is separate | offline queries can use the DFS stack in `O(1)` each |

### Mistakes and misconceptions

> [!watch] Testing k > depth with the wrong depth convention
> If the root has depth 1 in your code, the valid range is `k < depth`. Keep the root at depth 0.

> [!watch] Looping up to `k` instead of over its digits
> For `k = 3` a loop `j < 3` also uses level 2, a jump of 4 that is not part of 3. For `k = 10^9` it reads far outside the table. Let `j` run over the levels, about 18, and test the bit with `k >> j & 1`.

> [!watch] Small-to-large in a binary search
> Trying 1, then 2, then 4 climbs as far as the first failure and can stop early. Go from large to small.

> [!watch] Shifting an `int` by 31
> `1 << 31` does not fit in an `int` and becomes negative on most machines. The condition `(1 << j) <= k` then stays true, and the loop runs outside the table. Write `1LL << j`, or stop `j` at the number of levels.

> [!watch] Printing the internal marker
> Ask for the 5th ancestor of node 8, which has depth 4. The table answers 0, your private sign for "none". Many statements want -1. Translate the marker when you print, not inside the table.

> [!watch] Recomputing depth per query
> In a chain with `10^5` nodes, you walk up to `10^5` steps to find the depth of the last node. For `10^5` questions this is `10^10` steps, although the jumps themselves need only 17. Store the depth of each node once, during the first walk.

> [!watch] Trusting the table for huge `k`
> With 18 levels, the bits of `k` above 2^17 are never looked at. For `k = 2^20` no jump is made, and the program returns the node itself instead of "none". Compare `k` with the depth first; after that all remaining bits are covered.

### Check yourself

**1. Predict.** Which jumps make `k = 10`?

<details class="answer">
<summary>Binary</summary>

`10 = 8 + 2`, so levels 3 and 1.

</details>

**2. True or false.** The order of jumps can change the result.

<details class="answer">
<summary>One path only</summary>

False, as long as `k` is at most the depth. All jumps go up the same path, and their lengths add up in any order.

</details>

**3. Find the bug.** `for (j = 0; j < LOG; j++) if (k & j) v = up[v][j];`

<details class="answer">
<summary>Which bit is tested?</summary>

`k & j` compares `k` with the **number** of the level, not with its bit. Write `k >> j & 1`.

</details>

**4. What changes if...** you need the ancestor at depth `d`?

<details class="answer">
<summary>Subtract</summary>

Climb the difference: `kth(v, depth[v] - d)`, if `d` is not larger than the depth.

</details>

**5. Compute by hand.** The 4th ancestor of node 8 in the tiny tree.

<details class="answer">
<summary>One jump</summary>

The root, node 1. The depth of 8 is 4, so four steps end exactly there.

</details>

**6. Explain it back.** Why check depth before jumping?

<details class="answer">
<summary>Two reasons</summary>

To answer "none" when `k` is larger than the depth. Without the test, a large `k` may also ask for a level that the table does not have.

</details>

### Worked example: the k-th node on a path

Take the path from node 8 to node 5 in the tiny tree. The LCA is node 1. The upward part has `depth[8] - depth[1] = 4` edges and the downward part `2` edges, so the path is `8, 7, 6, 3, 1, 2, 5`, six edges long.

To find position `k` counting from 8 at position 0:

| k | rule used | jump | node |
|:---:|:---|:---|:---:|
| 0 | upward, k <= 4 | kth(8, 0) | 8 |
| 2 | upward | kth(8, 2) | 6 |
| 4 | upward, the LCA | kth(8, 4) | 1 |
| 5 | downward, 6 - 5 = 1 | kth(5, 1) | 2 |
| 6 | downward, 6 - 6 = 0 | kth(5, 0) | 5 |

The downward half is measured from the **other end**, because the table only climbs. That small change of viewpoint solves every "walk down" question.

The middle of a path, needed for "which node is equally far from `a` and `b`", is position `length / 2`. If the length is odd there is no exact middle node, only a middle edge.

### Worked example: a company ladder

In a company, each worker has one manager, and the boss has none. A query asks for the manager `k` levels up, or `-1`. That is exactly this section, with the boss as root. If the question becomes "the highest manager whose salary is below `x`", and salaries rise towards the boss, use the large-to-small search above. If salaries do not rise monotonically, the search is wrong, and you need the maximum on the jump instead: take a jump only if its largest salary is below `x`. That variant finds the highest manager such that **everyone** on the way is below `x`, which is often what the question means.

### Cost in numbers

With `2 * 10^5` queries and 18 levels, the worst case is 3.6 million table lookups. Each lookup may miss the cache, because the rows are far apart. Storing the table as `up[j][v]` and answering queries in batches by level, as in the functional-graph section, keeps reads close together and can be several times faster.

### Change one thing

The queries become "the k-th ancestor that is coloured red". Predict a solution. Build the parent of each node as its nearest red proper ancestor, then run the same table on that smaller forest.

### Variants and extensions

- **k-th node on a path** via the LCA.
- **The highest ancestor with a property.** If the property holds up to some height and then never again, try the jumps from large to small.
- **Constant time.** Cut the tree into long paths and store for each path as many vertices above it as it is long. One jump and one look-up are enough ([[TR-06.06]]).
- **Persistent stacks** give the same answers while the tree grows.

### What to practise next

- Trace `kth` for `k = 0..4` on node 8.
- Code the price search and test it on a chain.
- Continue with the lowest common ancestor.

### Quick recap

- Bits of `k` are the jumps.
- Check `k <= depth[v]`.
- `O(log n)` per query.
- Monotone searches go from large jumps to small.
