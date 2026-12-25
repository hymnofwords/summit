---
id: DP-08.03
title: "Li Chao tree for any order"
level: L6
hard: false
prereqs: [DP-08.02]
cues: ["Li Chao tree", "lines in any order", "online lower envelope", "segment tree of lines", "minimum of lines at integer x"]
---

> [!story] The tournament
> Each village on a long road holds a contest for the cheapest supplier. When a new supplier appears, it challenges the champion at the middle of the road. The winner keeps the middle; the loser can still win on only one side of it, so it walks on to that side.
>
> Nobody is ever thrown away while there is somewhere it could still be best.

The Li Chao tree stores lines over a fixed range of `x`. Lines and queries can arrive in any order, with no sorting at all.

### The picture: a tournament over ranges

> [!picture] Champions of the middle
> Every node of a segment tree on `x` keeps the line that is best at its middle point.
>
> | On the road | In the tree |
> |---|---|
> | a stretch of road | a node's range |
> | its midpoint | `mid` |
> | the champion | the stored line |
> | the loser moving on | recursion into one half |
> | asking at a house | a root-to-leaf walk |

![Each node keeps the line that wins at its middle point.](img/lichao.svg)

### The idea in plain words

**Two lines cross at most once.** So after comparing them at the middle, the loser can only beat the winner on the left of the middle or on the right, never both. Send it that way.

### A tiny example by hand

Range 0 to 7. Insert `y = x`, then `y = 6 - x`.

> [!pause] Before the table: predict
> At the middle point 3, which line wins?

> [!pause] Before reading the table, predict
> Where does a line go that is lower only on the far right?

<details class="answer">
<summary>Then check</summary>

Into the right child. At the middle it loses, so the winner stays in the node. The loser can be better only on the right, and there the same question is asked again.

</details>

{{trace: DP-08/lichao.trace.md}}

`x = 3` against `6 - x = 3`: a tie, so the old line stays. `6 - x` is lower only to the right, and it settles in the node for 4 to 7.

### The precise version

To insert line `f` at node with range `[l, r]`: if `f` is below the stored line at `mid`, swap them. Then `f` is the loser. If `f` is lower at `l`, recurse left; else if `f` is lower at `r`, recurse right; otherwise stop. A query walks from the root to the leaf of `x` and takes the minimum of the lines met.

{{code: DP-08/lichao.teach.cpp region=solve}}

Rules to remember:

1. **Fix the range of** `x` **in advance,** covering every query.
2. **Use a sentinel** meaning no line, and never evaluate it.
3. **Keep** `m·x + b` **within 64 bits** over the whole range.
4. **Compare strictly,** so equal lines do not loop.

### Why it works

**In one breath.** Whatever line is best at a point `x` is stored somewhere on the path to `x`, because a line only leaves that path when something at least as good at `x` remains on it.

**In more detail.** Induction on the depth. At a node, after the swap, the stored line `s` is at most `f` at `mid`. Suppose `f` is lower than `s` at some `x` in the left half. Since the lines cross at most once and `s ≤ f` at `mid`, `f` must also be lower at `l`, so the algorithm sends `f` left, where the claim holds by induction. The same argument applies to the right. If `f` is not lower at either end, it is nowhere lower in the range and can be dropped.

**Check on the tiny example.** At `x = 6` the path goes root (`y = x`, value 6) then node 4..7 (`6 - x`, value 0): minimum 0. ✓

### What it costs

Insert and query are `O(log C)`, where `C` is the size of the range. Memory is `O(C)` with an array, or `O(n log C)` with nodes created on demand.

| structure | insert | query | order |
|:---|:---:|:---:|:---|
| deque hull | amortised 1 | amortised 1 | sorted |
| sorted stack | amortised 1 | `log n` | slopes sorted |
| Li Chao | `log C` | `log C` | any |

### Example problem E1: mixed operations

> **Problem.** Process `1 m b` (add a line) and `2 x` (print the minimum at `x`, or `EMPTY`).
>
> Limits: `q ≤ 30` in the tests, `|x| ≤ 10^6`.
>
> Example: a single query on nothing prints `EMPTY`.

**Plan.** One tree over the whole range.

**Testing.** The output was compared with keeping every line in a list, on random operation sequences with both narrow and wide query ranges.

**Contest version.**

{{code: DP-08/lichao.contest.cpp region=snippet}}

### Coordinate compression

When all query points are known in advance, build the tree over their sorted distinct values rather than over the whole range. The middle of a node is then `xs[mid]`, and the comparisons at `l` and `r` use `xs[l]` and `xs[r]`. Memory drops to `O(q)`.

### Dynamic nodes

For a range like `-10^9` to `10^9` with no advance knowledge, allocate a child only when a line is pushed into it. Each insertion creates at most one new node per level, about 31 of them.

### Segments instead of lines

A line that exists only for `x` in `[lo, hi]` is inserted into the `O(log C)` nodes covering that interval, and pushed down from each as usual, for `O(log^2 C)` per insertion. This handles piecewise-linear pieces and time-limited offers.

### Other functions

The argument used only that two functions cross at most once. Any family with that property works, for example `a sqrt(x) + b` or squared differences with a common leading coefficient.

### Worked example: five insertions on a road of sixteen

The road is `x = 0` to `15`. The root's middle is 7. Five lines arrive in no particular order.

**1. `2x + 3`.** The root is empty, so the line moves in.

**2. `-x + 20`.** At 7 it gives 13, the champion gives 17. The new line wins the root. The loser `2x + 3` is lower at the left end (3 against 20), so it goes to the node for 0 to 7, which is empty.

**3. `9`, a flat line.** At 7 it gives 9 against 13 and wins. The loser `-x + 20` is not lower at 0, but at 15 it gives 5 against 9. It goes right, to the node for 8 to 15.

**4. `x + 4`.** At 7 it gives 11 against 9 and loses. At 0 it is lower (4 against 9), so it goes left. In the node 0 to 7 the middle is 3: it gives 7, the stored `2x + 3` gives 9. The new line wins there. The loser `2x + 3` is lower at 0 (3 against 4) and moves on to the node 0 to 3.

**5. `3x`.** It loses at 7 (21 against 9) and goes left. It loses at 3 (9 against 7) and goes left again. In the node 0 to 3 the middle is 1: 3 against 5, it wins. The loser `2x + 3` is now not lower at 0 (3 against 0), nor at 3 (9 against 9). It is dropped for good.

| node | stored line |
|:---|:---|
| 0 to 15 | `9` |
| 0 to 7 | `x + 4` |
| 0 to 3 | `3x` |
| 8 to 15 | `-x + 20` |

**Was it right to drop** `2x + 3`**?** Its values at 0, 1, 2, 3 are 3, 5, 7, 9. The best of the others there is 0, 3, 6, 7. From 3 on, `x + 4` or `9` is lower. So it is nowhere the lowest.

**Two queries.** For `x = 2` the path is root, 0 to 7, 0 to 3, then an empty node: values 9, 6, 6. The answer is 6. For `x = 13`: root 9, then node 8 to 15 with 7. The answer is 7.

Notice that the best line for a point is not always at the bottom of the path, nor at the top. A query must look at **every** node on the way.

### Compared with the sorted hull

The hull keeps only useful lines and knows where each begins and ends. The Li Chao tree keeps lines that win at **some midpoint**, and it does not know their borders. That is less information, and that is exactly why insertion is so easy: no neighbours, no meeting points, no divisions, no products of two differences. The largest number that appears is a line's value.

The price is the factor `log C`. With `x` up to `10^9` a path has about 30 nodes, against 17 steps of a binary search over 100,000 lines. In practice both are quick enough for a million operations.

A good habit for a contest: learn the Li Chao tree by heart and use it whenever the order is in doubt. Take the deque only when `n` is above about `10^6`, or when you can see at a glance that slopes and queries are both sorted.

### How to test it

Use a road of 16 and lines with slopes from -5 to 5 and intercepts from -20 to 20. After each insertion compare all 16 queries with the plain minimum over a list. A thousand random runs finish in a blink. If a value is **too large**, a line got lost on the way down: check which half the loser was sent to. If a value is **too small**, the query evaluated a sentinel or read outside its path.

### Where the picture breaks

> [!picture] Where the tournament needs care
> The road must have a known length.
>
> | The picture says | What to remember |
> |---|---|
> | any house can be asked about | only within the fixed range |
> | champions are never removed | true, so deletion needs rollback |
> | cheap comparisons | values must not overflow |
> | ties are harmless | use strict comparisons to stop |

### Mistakes and misconceptions

> [!watch] A range that is too small
> The tree is built for `x` from 0 to 1000, and somebody asks at 5000. The path ends at the leaf 1000, where another line may be the best. The value is a real line's value, only not the smallest. Take the range from the limits of the statement.

> [!watch] Computing with the placeholder
> An empty node holds the line `0 · x + 9·10^18`. If you add the fee or the slope to it, it passes the limit and becomes negative, and suddenly "no line" wins. Mark empty nodes with a flag, or choose a placeholder such as 4·10^18.

> [!watch] `(l + r) / 2` with negative bounds
> For `l = -3` and `r = -2`, `-5 / 2` is -2 in C++, the same as `r`. The left child is again -3 to -2, and the recursion never ends. Use `l + (r - l) / 2`, which gives -3.

> [!watch] Going down on both sides
> The loser of the comparison at the middle can still win on one side only. If you send it both ways "to be safe", an insertion touches every node, 2·10^6 for a range of a million, instead of 20. Compare the slopes or one end, and choose one side.

> [!watch] An array of size `2C`
> The recursive tree halves ranges that are not powers of two. For `C = 5` the largest index is already 9, and for other sizes it goes beyond `2C`. Reserve `4C`, or create the nodes when they are needed.

> [!watch] Trying to delete a line
> When a line was inserted, others moved down or were dropped at a leaf. Removing it later does not bring them back. If lines only live for a while, put them into a segment tree over **time**, or undo insertions in reverse order.

> [!watch] Using the tree of the last test again
> A line from test 1 with a small value wins in test 2 as well. The sample has one test, so nobody notices. Build a fresh tree for each test, but only as large as that test needs.

### Check yourself

**1. Predict.** How many children does the loser visit at each node?

<details class="answer">
<summary>One crossing</summary>

At most one: at the middle it has lost, and it can be lower on one side only.

</details>

**2. True or false.** Lines must be sorted by slope.

<details class="answer">
<summary>Any order</summary>

False. That is its advantage over the deque: any order of insertions and queries works.

</details>

**3. Find the bug.** `if (value(f, mid) <= value(t[node], mid)) swap(...)` and recurse when `<=`.

<details class="answer">
<summary>Ties</summary>

Equal lines are exchanged and pushed down, although they can never win strictly. The result stays right and the walk ends at a leaf, but steps are wasted. Use `<`.

</details>

**4. What changes if....** queries are real numbers?

<details class="answer">
<summary>Discretise</summary>

The tree stores one node for each half of a list of whole numbers. If all points are known in advance, build it over the sorted points. Otherwise use a hull with binary search.

</details>

**5. Compute by hand.** Minimum of `x` and `6 - x` at 2.

<details class="answer">
<summary>Values</summary>

2, since `min(2, 6 - 2) = min(2, 4)`.

</details>

**6. Explain it back.** Why can the loser go only one way?

<details class="answer">
<summary>One crossing</summary>

Two different straight lines cross at most once. If one is better at the middle and at the left end, it is better on the whole left side, so the other can win only on the right.

</details>

### Worked example: three insertions

Range 0 to 7. Insert `y = x`: the root keeps it. Insert `y = 6 - x`: at the middle 3 both give 3, so nothing is swapped; at the left end 6 is not below 0, and at the right end `-1` is below 7, so it goes to the node for 4 to 7, which is empty and takes it. Insert `y = 2`: at the root middle, `2 < 3`, so it takes the root and `y = x` becomes the loser. `y = x` is lower than 2 at the left end, so it walks left to the node for 0 to 3 and stays there.

Query `x = 1`: root gives 2, node 0..3 gives 1, so the answer is 1. Query `x = 7`: root gives 2, node 4..7 gives `-1`, answer `-1`. Both agree with taking the minimum of all three lines.

### Choosing the range

Take the range from the query points, not from the slopes. If queries are prefix sums, the range is from the smallest to the largest prefix sum. Check the value at the extremes: with `|m| = 10^6` and `|x| = 10^12`, the product overflows, and the problem needs a different scaling or `__int128`.

**7. Predict.** What does a query return in an empty tree here?

<details class="answer">
<summary>Sentinel</summary>

The largest 64-bit value, so test for emptiness.

</details>

### Change one thing

Queries ask for the maximum. Predict the smallest change. Insert `(-m, -b)` and negate the query result.

### Variants and extensions

- **Old versions.** Insertion changes one node per level, so copying the path keeps every version ([[DS-13.01]]).
- **Trees.** Each vertex owns a Li Chao tree. Merge the smaller one into the larger one, or merge node by node ([[DS-17.05]]).
- **Line segments.** A line that holds only for `x` from `l` to `r` goes into the `log n` nodes that cover this range. Cost `log² n` ([[DS-17.04]]).
- **Two directions.** For functions over a grid, put one tree inside another. This is rare, and needs `log²` per step.

### What to practise next

- Insert three lines by hand into a range of eight.
- Implement dynamic nodes.
- Continue with spotting the trick.

### Quick recap

- Segment tree on `x`.
- Keep the winner at the middle.
- Loser goes to one side.
- Any order, `O(log C)`.
