---
id: DS-17.04
title: "Li Chao on a segment tree"
level: L7
hard: true
prereqs: [DS-17.03]
cues: ["Li Chao tree with segments", "add line segment, query minimum", "lines that exist only on a range", "dynamic Li Chao", "envelope of segments"]
---

> [!story] The market stalls
> A night market is one long street, numbered metre by metre. A stall opens between metre `l` and metre `r` and charges `a·x + b` to deliver to metre `x`. Shoppers ask for the cheapest price at their spot.

[[DP-08.03]] built the Li Chao tree for **whole lines**. There, every line competes everywhere. A stall is different. Outside `[l, r]` it does not exist.

Why not add it anyway with a huge price outside its range? It is no longer a straight line, so the one-crossing argument dies. Walking over every metre of `[l, r]` costs up to 10^9 steps per stall.

### The picture: a tournament with tickets

> [!picture] Stalls enter only their own heats
> A street is split into halves, quarters and so on. A stall covering `[l, r]` is entered in the heats of the few whole blocks that make up `[l, r]`. In each heat it competes as an ordinary line.
>
> | At the market | In the program |
> |---|---|
> | a block of the street | a node |
> | the champion of a block | `best` |
> | a stall covering a whole block | a full-cover node |
> | the stall's heats | the covering nodes of `[l, r]` |
> | asking at metre `x` | walk root to leaf, take the minimum |

**Where the picture breaks.** A real tournament has one winner per heat. Here a heat can keep a champion at the top while the loser still wins somewhere lower down.

![A segment placed at four covering nodes.](img/04.svg)

### The idea in plain words

First cover the segment with whole nodes, as any segment tree range does. At each of those nodes the line exists over the whole block. So run the ordinary Li Chao insert there, downwards. A query walks one path and takes the best value on it.

> [!pause] First sub-idea
> Over positions 0 to 7, which nodes cover `[1, 6]`?
>
> <details class="answer">
> <summary>Four pieces</summary>
>
> `[1]`, `[2,3]`, `[4,5]` and `[6]`.
>
> </details>

### The second picture: posters on a corridor

> [!picture] Posters pinned on wall sections
> A corridor is split into sections. A poster for doors 3 to 9 is pinned on the few sections that exactly fill that span. Someone at door 5 reads every board on the walk from the entrance to door 5.
>
> | In the corridor | In the program |
> |---|---|
> | a wall section | a node |
> | pinning on exact sections | `segment` |
> | a comparison on one board | `down` |
> | reading along the walk | `query` |

**Where the picture breaks.** A board keeps only one poster. The loser is carried further down, not stacked.

### The two layers

`segment` is the range descent. `down` is the Li Chao insert inside one block. Create children only when you step into them, so that a range of 2·10^9 integers costs almost nothing to set up.

{{code: DS-17/lichao.hpp region=segment}}

{{code: DS-17/lichao.hpp region=down}}

{{code: DS-17/lichao.hpp region=query}}

The inside of `down` is the loop from [[DP-08.03]]. At the middle point, keep whichever line is lower. The loser can beat the keeper on only one side, so follow that side. The `used` flag replaces a sentinel line. A sentinel would need an intercept larger than every real value, and it can overflow when evaluated.

### A worked example by hand

Positions 0 to 7. Add `y = 6` everywhere, then `y = x + 1` on `[2, 7]`, then `y = 12 - 2x` on `[1, 4]`.

{{trace: DS-17/04.trace.md}}

The second line enters two blocks, `[2,3]` and `[4,7]`. The third covers `[1]`, `[2,3]` and `[4]`. At `[2,3]` it loses at both ends, so it is dropped there. At `x = 0` only the flat line exists, so the answer is 6.

> [!pause] Second sub-idea
> Why was `y = 12 - 2x` not stored at `[2,3]`?
>
> <details class="answer">
> <summary>Never lower there</summary>
>
> At 2 it gives 8 and at 3 it gives 6, while `x + 1` gives 3 and 4.
>
> </details>

### Why it works

> [!why] One sentence
> For every `x`, the best segment covering `x` is stored on the path to `x`.

**Cover.** Take a segment that contains `x`. The range descent splits `[l, r]` into disjoint nodes whose union is `[l, r]`. Exactly one of them lies on the path to `x`.

**Inside that node.** The line exists on the whole block. By the Li Chao argument from [[DP-08.03]], after `down` some line on the path from that node to the leaf of `x` is at least as low at `x`. Later insertions only ever replace a stored line by a lower one at that node's middle, and pass the loser down. The minimum over the path never gets worse.

**No false lines.** A line is stored only inside nodes that its segment covers. So every line met on the path to `x` covers `x`. The query can safely take them all.

**Empty answer.** If no line was met, no segment covers `x`. The function returns nothing.

### What it costs

`segment` reaches `O(log C)` covering nodes. Each runs a `down` of depth `O(log C)`. So an insert is `O(log² C)` and a query `O(log C)`, where `C` is the number of positions. A range of 2·10^9 gives `log C` of about 31.

Memory is better than the time suggests. Each `down` creates at most one node that ends up holding a line, since an empty node stores the newcomer and stops. So one insert adds `O(log C)` nodes.

Values: `|a·x + b|` must fit in 64 bits for every `x` in the range. With `|a| <= 10^9` and `|x| <= 10^9` it does.

### Variants

**Maximum instead of minimum.** Negate `a` and `b` on insert and negate the answer. Do not rewrite the comparisons.

**Whole lines.** Pass the full range. The segment layer then returns at the root.

**Known query positions.** If all `x` are given first, sort them, build over their indices and compare lines at the actual `x` values. The tree is smaller and needs no dynamic nodes.

**Removing a line.** Li Chao cannot delete. Use rollback over a tree of time intervals, as in [[DS-14.03]]: a line alive from one moment to another is inserted on those nodes and undone on the way back.

### Example problem E1: the cheapest supplier with contracts

**Statement.** Contracts arrive: for days `l` to `r`, a supplier charges `a·d + b` on day `d`. Queries ask the cheapest price on day `d`, or report none. Days go up to 10^9.

**First thought.** Keep all contracts and scan them. That is `O(n)` per query.

**Key observation.** Each contract is a line segment. The query is a point minimum over segments.

**Solution.** One `SegmentLiChao` over `[1, 10^9]`. Insert with `addSegment`, answer with `query`. Print "none" when the result is empty.

### A second example: DP with a window on the previous index

A recurrence `dp[i] = min over j of (slope_j · x_i + icpt_j)` often restricts which `x_i` a transition `j` may serve. Add it as a segment over exactly those `x` values. Then ask at `x_i`. When the restriction is on `j` instead, such as a sliding window, a different tool is needed: a segment tree over `j` with a hull in each node, or rollback over time.

### A third example: rising prices

A stall may open at metre `l` and run to the end of the street. That is a segment `[l, C]`. When every segment is such a suffix, sorting by `l` and querying offline turns the problem into whole-line Li Chao, which is shorter to code.

### More than lines

The insertion never used that the graphs are straight. It used only one thing: **two of them cross at most once**. So the tree works for every family with this property.

Take parabolas of the same width, such as `x²` and `(x - 4)² + 8`. Their difference is `8x - 24`, a straight line, so they cross exactly once, at `x = 3`. Both have the value 9 there. ✓

Shifted roots `c + √(x - j)` also cross at most once in their common range. They occur in DPs where a long step costs little more than a short one. Then `j` may only be used for `x ≥ j`, so the segment version of this lesson is just right: insert the curve on `[j, C]`.

Store in the node not two numbers but whatever is needed to evaluate the curve. The code of `down` stays the same. For parabolas with **different** widths it fails: two of them can cross twice, and the loser at the middle may win on both sides.

### Where the picture breaks

- **The champions are not ranked.** A node holds one line, not the best at every point of its block.
- **Lines, not curves.** Two parabolas can cross twice, and then the loser may win on both sides.
- **Real** `x`**.** The tree answers at integer points only. Crossings between integers do not matter.

### Mistakes and misconceptions

> [!watch] Competing on a partial overlap
> Over `[-10^9, 10^9]`, add `y = 1` on `[-1, 1]` and ask at 5. A node that only overlaps must not compete. The wrong program prints 1 instead of none.

> [!watch] Not swapping at the middle
> Add `y = 5`, then `y = 3`, and ask at 10^9. The wrong program prints 5.

> [!watch] Returning at a leaf before comparing
> Add `y = 5` then `y = 3`, both on the single point 4. The answer is 3, and the wrong program prints 5.

> [!watch] Keeping the first line found
> A segment `y = 3` on point 7 lands deep. A query that stops at the root's `y = 5` prints 5.

> [!watch] Following only the left side
> Add `y = 0`, then `y = -x`, and ask at 10^9. The answer is -10^9, and the wrong program prints 0.

> [!watch] Splitting the query with `<` instead of `<=`
> Over 0 to 7, a stall exists only at metre 3 and costs 5. The query for 3 has `mid = 3`. With `x < mid` it turns to the right half [4, 7] and reports "none". The insert put the stall into the left half, because the middle belongs there. Use `x <= mid`.

> [!watch] Using an unused node as the line `y = 0`
> A fresh node contains `a = 0, b = 0`, and that is also a real line. If one stall costs 5, the minimum of 5 and 0 is 0, a price that nobody offers. An empty tree answers 0 too. Read a node only if its `used` flag is set.

### Check yourself

**1. Compute.** How many covering nodes can `[l, r]` have at most in a tree of depth 30?

<details class="answer">
<summary>Two per level</summary>

About 60: at most two on each of the 30 levels.

</details>

**2. Predict.** Insert two identical segments. Does anything break?

<details class="answer">
<summary>Ties stay put</summary>

No. The newcomer is not strictly lower, so it is dropped.

</details>

**3. True or false.** A query takes `O(log² C)`.

<details class="answer">
<summary>One path</summary>

False. It walks a single root-to-leaf path: `O(log C)`.

</details>

**4. Find the bug.** A solver evaluates the line at `r + 1` instead of `r`.

<details class="answer">
<summary>Outside the block</summary>

The line may be lower only at `r + 1`, so it walks right forever towards a point it does not own.

</details>

**5. What changes if** slopes can be 10^18?

<details class="answer">
<summary>Products overflow</summary>

`a·x` no longer fits in 64 bits, because `x` alone can be 10^9. Use `__int128` for the comparisons.

</details>

**6. Which technique?** Lines added and removed in a fixed order, all known ahead.

<details class="answer">
<summary>Tree over time</summary>

Insert each line into the time intervals where it lives, then DFS with rollback ([[DS-14.03]]).

</details>

**7. Explain it back.** Why is a line never wrongly reported outside its segment?

<details class="answer">
<summary>Storage stays inside</summary>

It is only stored in nodes within its covering set, and a query meets only nodes that contain `x`.

</details>

**Change one thing.** Answer the maximum of the segments instead. Negate on insert and output, then check against brute force with negative values.

### Book shelf for this lesson

Li Chao trees are not in the library's books. The line version and its proof are in [[DP-08.03]]. The segment version here is checked against a direct scan over all segments.
