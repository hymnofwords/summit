---
id: DS-17.01
title: "Segment tree beats (chmin/chmax with sums)"
level: L7
hard: true
prereqs: [DS-09]
cues: ["segment tree beats", "chmin update with range sum", "a[i] = min(a[i], v) on a range", "clamp every value in a range", "second maximum in each node"]
---

> [!booknote] No book source
> Segment tree beats is not covered by the books in this library. The idea is usually credited to Ji Ruyi. This lesson was written from first principles and checked against a public guide and against a brute force.

> [!story] The salary cap
> A company lists the pay of 200,000 people in desk order. Head office sends two kinds of memo. "Desks `l` to `r`: nobody earns more than `v` from now on." And "what is the total pay of desks `l` to `r`?"

The first memo sets `a[i] = min(a[i], v)` for every `i` in the range. This operation is called **chmin**, short for "change to the minimum". There are 200,000 memos. Looping over desks costs 4·10^10 steps.

Your lazy tree from [[DS-09.01]] wants one thing from a tag: the new sum of a block, worked out from the block's summary and the tag alone. Try it. A block has sum 30 and four people. Cap them at 8. What is the new sum? It depends on how many earn more than 8, and by how much. A sum does not know that. A sum and a maximum do not know it either.

So the honest answer is to walk down to every desk. Beats keeps that honesty, but only where it has to.

### The picture: capping the top earners

> [!picture] One pay grade moves
> Suppose a team's highest pay is 9, held by two people, and the next highest pay is 8. A cap of 8.5 arrives. Only the two top earners change. The manager knows there are two of them, so the new total is `30 - 2 × (9 - 8.5)`. Nobody else has to be asked.
>
> | In the company | In the tree |
> |---|---|
> | a team | a node |
> | the highest pay | `max1` |
> | how many earn it | `cnt` |
> | the best pay below the highest | `max2` |
> | the team's total | `sum` |
> | a cap between `max2` and `max1` | the tag case |
> | a cap at or below `max2` | go down and ask the sub-teams |

**Where the picture breaks.** Real teams do not merge salaries into one grade. In the tree, values that a cap has flattened stay equal for good, and that is the whole reason the method is fast.

![A node with two copies of its maximum is lowered without touching its children.](img/01.svg)

### The idea in plain words

Each node remembers its largest value, how many times that value appears, and the second largest **different** value. A cap that is at least the largest value does nothing. A cap strictly between the second and the largest moves only the top copies, so the node can be updated on the spot. Any deeper cap sends you to the children.

> [!pause] First sub-idea
> A node has `max1 = 20`, `cnt = 3`, `max2 = 14`, `sum = 90`. A cap of 16 arrives. What are the new values?
>
> <details class="answer">
> <summary>Three people lose four each</summary>
>
> `max1 = 16`, `sum = 90 - 3 × 4 = 78`. The count and `max2` do not change.
>
> </details>

### The second picture: a skyline

> [!picture] Shaving a skyline
> Draw the values as towers. A cap is a horizontal blade. If the blade passes above the second-tallest level, it shaves only the tallest towers, all by the same amount. If it passes lower, towers of different heights get cut by different amounts.
>
> | In the skyline | In the tree |
> |---|---|
> | tallest roof level | `max1` |
> | number of towers at that level | `cnt` |
> | next roof level down | `max2` |
> | the blade | `v` |
> | total brick | `sum` |

**Where the picture breaks.** A skyline has positions that matter to the eye. A node's summary forgets which towers are tall, only how many.

### The rule, step by step

For `chmin(l, r, v)` at a node:

1. **Break.** If the node is outside `[l, r]`, or `max1 <= v`, stop. Nothing changes.
2. **Tag.** If the node is inside `[l, r]` and `max2 < v`, lower the maximum: `sum -= (max1 - v) × cnt`, then `max1 = v`.
3. **Otherwise** push the node's maximum to its children, recurse into both, and pull.

The two tests are often called the **break condition** and the **tag condition**. An ordinary lazy tree has "outside" and "inside". Beats makes the first one more generous and the second one stricter.

The tag needs no extra field. A child whose maximum is above its parent's `max1` must have missed a cap, so push lowers it. If `max2` is missing because all values are equal, store a huge negative number.

```pseudo
chmin(node, l, r, v):
    if node outside [l, r] or node.max1 <= v: return
    if node inside [l, r] and node.max2 < v:
        lower the maximum of node to v
        return
    push(node)
    chmin(left, l, r, v); chmin(right, l, r, v)
    pull(node)
```

### Building the summary from two children

The larger child maximum wins. The count adds the children that reach it. The second maximum is the largest value below the winner. It comes from the winner's own `max2` or from the other child's `max1`.

{{code: DS-17/chmin.hpp region=node}}

{{code: DS-17/chmin.hpp region=pull}}

{{code: DS-17/chmin.hpp region=apply}}

{{code: DS-17/chmin.hpp region=chmin}}

> [!pause] Second sub-idea
> Two children report `(max1, cnt, max2)` as `(9, 2, 4)` and `(7, 5, 6)`. What does the parent hold?
>
> <details class="answer">
> <summary>The second place is the loser's best</summary>
>
> `(9, 2, 7)`. The candidates for second are 4, the winner's own, and 7, the other child's maximum.
>
> </details>

### A worked example by hand

The array is 9 9 4 8, sum 30. Cap everything at 8, then at 5. Predict which nodes get visited before reading.

{{trace: DS-17/01.trace.md}}

The first cap goes down once, because 8 is not strictly above the second maximum 8. Below the root, one child takes a tag and the other breaks. The first cap also merged the 9s with the 8. The root now holds three copies of 8 and second maximum 4. So the second cap, 5, stops at the root at once.

### Why it works

> [!why] One sentence
> A tag is applied only when the new sum is exactly known, and every other case is handled by real recursion.

**Correctness.** Claim: after each operation, every node's four fields describe its segment, ignoring caps still waiting above it. In the break case no value in the segment exceeds `v`, so nothing should change. In the tag case every value is either `max1` or at most `max2 < v`. So exactly the `cnt` copies change, each by `max1 - v`. The values below stay, so `max2` stays. The new maximum `v` is still strictly above it. In the last case both children are correct by induction, and pull rebuilds the parent.

**Why it is fast.** Count, for every node, the number of **different** values in its segment. Call the total over all nodes `P`. At the start a node of length `len` has at most `len` different values, so `P` is at most about `n log n`.

Look at an **extra visit**: the node lies fully inside the range, but `max2 >= v`, so we must recurse. Every value here is capped at `v`. Both the old `max1` and the old `max2` become `v`. So this node loses at least one different value, and `P` drops by at least 1.

Where can `P` rise? A node fully inside the range applies the same function `min(x, v)` to every value, which cannot create new differences. A node that only partly overlaps can gain at most one value, namely `v`. There are `O(log n)` such nodes per operation.

`P` never goes below zero. So the extra visits over `q` operations are at most `n log n` plus `q` times `O(log n)`. The total work is `O((n + q) log n)`. This is an **amortised** bound: one memo may be expensive, but all memos together are cheap.

**On the trace.** The first cap visited the root as an extra visit. The root had values 9, 8 and 4, and afterwards 8 and 4. It lost one, as promised.

> [!hard] Slow down here
> The bound belongs to the whole sequence. Nothing promises that one operation is fast. A single cap on a fresh array of different values can visit every node.

### What it costs

On 200,000 random values with 200,000 random caps, the program visited 9.5 nodes per cap. With 200,000 caps on the whole array, each a little lower than the last, it visited 26.2 nodes per cap. Both are far below 200,000. The memory is `4n` nodes. Sums reach 2·10^5 × 10^9, so use 64 bits.

### Adding chmax and range add

**chmax** is the mirror image. Keep `min1`, `min2` and `minc` too. One trap appears: in a node with only one or two different values, the minimum fields overlap the maximum fields. Lowering the maximum must then fix `min1` or `min2` as well.

**Range add** shifts every value equally, so it shifts all four extremes and needs an ordinary tag. When pushing, apply the add to a child **first**, then clamp the child to the parent's maximum and minimum. The parent's extremes already include the add.

{{code: DS-17/beats.hpp region=applies}}

{{code: DS-17/beats.hpp region=update}}

With range add mixed in, the argument above fails. Adding to half of a node can nearly double its different values. The known bound is then `O(log² n)` amortised per operation. A public guide (USACO Guide, "Segtree Beats") states it as a tentative upper bound and points to Ji's write-up. This lesson does not prove it, and treats it as a single-source claim.

### Example problem E1: the dam

**Statement.** Posts stand along a river, each with a height. Repair crews send "raise every post in `[l, r]` to at least `v`" and engineers ask for the total height in `[l, r]`.

**First thought.** Range assign. That is wrong, because tall posts must keep their height.

**Key observation.** This is chmax, the mirror of the cap. Keep the minimum, its count and the second minimum. The tag case is `min1 < v < min2`.

**Solution.** Use the full `Beats` with operations 2 and 4. Or negate every number and use the small chmin tree with `-v`, since `max(x, v) = -min(-x, -v)`. The negation trick is shorter and reuses tested code.

### A second example: how many are at the cap

Ask "how many values in `[l, r]` equal the range maximum?" The fields `max1` and `cnt` already hold it. Combine two query results with the same rule pull uses: the larger maximum wins, and equal maxima add their counts. No new update code is needed.

### A third example: values that only fall

A queue of tanks drains: "each tank in `[l, r]` now holds at most `v` litres", then "what is the fullest tank, and the total?" Both answers live in the node already. The maximum query walks the usual cover and takes the larger value. It must push on the way down, or it reads a child that missed a cap.

### Where the picture breaks

- **The caps are not salaries.** Nobody can be raised back to the old pay by undoing a memo. History is lost when values merge.
- **A manager needs the second-best pay.** A real manager would not track it. Without it the tree cannot tell whether a shortcut is legal.
- **Only extremes are cheap.** "Subtract 1 from every value in range" is fine, but "take every value modulo `m`" or "square root of every value" needs a different break rule.

### Mistakes and misconceptions

Each failure below was produced by running the wrong line against a brute force.

> [!watch] Tagging without the second-maximum test
> On 7 4, cap at 3 and ask the sum. The wrong program lowers only the 7 and prints 7 instead of 6.

> [!watch] Forgetting push before going down
> On 5 5, cap both at 3, then cap the first at 1, then ask the maximum. The answer is 3. Without push it prints 5, because a child never heard of the first cap.

> [!watch] Adding both children's counts
> On 5 3, cap at 4 and ask the sum. It prints 6 instead of 7: the parent believes two values sit at 5.

> [!watch] Second maximum from the two second maxima
> On 7 4, `max2` of the root must be 4, a child's maximum. Taking only the children's `max2` gives 7 instead of 6 after capping at 3.

> [!watch] Forgetting the minimum fields when both trees share one node
> A single value 5, capped at 2: the minimum must become 2 too. The wrong program still reports 5.

> [!watch] Clamping a child before adding
> On 5 1, cap at 3, add 10 to both and read the first value. The right answer is 13. Clamping first gives 21.

> [!watch] Replacing the add tag instead of summing it
> On 1 5 5 9, add 5 twice and read the second value. The answer is 15, and the wrong program prints 11.

A change that looks like a bug but is not one: writing `max2 <= v` in the tag test. The node may then hold `max2 == max1`, but every later smaller cap fails the strict test there and repairs it. The answers stayed right in 2,000 random runs. It is fragile, so keep the strict test.

For updates such as square roots, remainders and divisions, a simpler walk without extra fields is enough: [[DS-17.08]].

### Check yourself

**1. Compute.** A node has `sum = 50`, `max1 = 12`, `cnt = 2`, `max2 = 9`. Apply a cap of 10.

<details class="answer">
<summary>Two copies move</summary>

`sum = 46`, `max1 = 10`. The cap is between 9 and 12, so the tag case applies.

</details>

**2. Predict.** The same node gets a cap of 9.

<details class="answer">
<summary>Not strictly above</summary>

The program goes down, since `max2 < v` is false. The two copies of 12 and every 9 will end equal.

</details>

**3. True or false, with a reason.** Every chmin costs `O(log n)`.

<details class="answer">
<summary>Amortised, not worst case</summary>

False. One cap can touch many nodes. The sum over all operations is `O((n + q) log n)`.

</details>

**4. Find the bug.** A solver keeps the sum and the maximum only, and tags when `v < max1`.

<details class="answer">
<summary>How many are at the top</summary>

Without `cnt` and `max2` the new sum is unknown. Values between `v` and `max1` would be missed.

</details>

**5. What changes if** the query is the maximum instead of the sum?

<details class="answer">
<summary>Much less is needed</summary>

A plain lazy tree with chmin tags handles range maximum: the new maximum is `min(max, v)`. Beats is needed for sums.

</details>

**6. Which technique?** Updates are "add `x` to a range" and queries are sums.

<details class="answer">
<summary>Ordinary lazy</summary>

A plain lazy tree, [[DS-09.02]], because "add `x`" changes a sum by `x` times the length. It costs `O(log n)`, and beats bring nothing here.

</details>

**7. Explain it back.** Why can the number of different values only rise at partly covered nodes?

<details class="answer">
<summary>One function for all</summary>

A fully covered node applies the same `min` to every value, so equal values stay equal. A partly covered node treats its two parts differently.

</details>

**Change one thing.** Remove the break test `max1 <= v` and keep the rest. Answers stay right, since the tag test still refuses illegal tags. What happens to the running time, and why does the proof no longer count those visits? Write it and measure the visits.

### Book shelf for this lesson

No book in the library covers this method. The public guide at usaco.guide, "Segment Tree Beats", states the node fields and the bounds. [[book:GCP:281|GCP §15.2.1 (p. 273)]] shows lazy tags that are not plain numbers, which is a useful warm-up.
