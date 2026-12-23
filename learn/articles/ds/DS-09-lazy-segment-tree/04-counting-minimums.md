---
id: DS-09.04
title: "Counting minimums"
level: L5
hard: false
prereqs: [DS-09.02]
cues: ["how many elements equal the minimum", "count uncovered positions", "intervals added and removed, count zeros", "area of union of rectangles sweep", "number of smallest values in a range after additions"]
---

> [!story] The fence with no guard
> A fence is twelve metres long, and each metre may be watched by several guards at once. A guard arrives and takes a stretch, or leaves it. After every change the supervisor asks: "how many metres are unwatched?"
>
> Scanning twelve metres is fine. A real fence of 10^5 metres with 10^5 changes is 10^10 steps. The trouble is that "how many are zero" is not a sum, and removing guards can turn metres back to zero.

The first idea, keeping a count of zeros per node, breaks on range updates. Adding 1 to a block turns its zeros into ones. The new number of zeros is however many of the elements were −1, which the node does not know. The fix is to remember a different pair.

### The picture: the shortest person in the line

> [!picture] A team reporting its smallest and how many
> Each manager keeps two numbers: the smallest value in the team, and how many people hold it. When the whole team gets +1, the smallest rises by 1 and the same people are still the smallest, so the count does not change.
>
> When two teams are merged, compare their smallest values. The lower one wins and keeps its count. If they tie, the counts add.
>
> | In the fence | In the tree |
> |---|---|
> | Guards watching a metre | The element's value |
> | The fewest guards anywhere in a stretch | `low` |
> | How many metres have that fewest number | `count` |
> | A guard takes or leaves a stretch | range add of +1 or −1 |
> | Unwatched metres | `count` if `low` is 0, else none |

**Where the picture breaks.** Team managers can see each other. Two nodes cannot: they only report a pair. Also, "unwatched" works only because guard counts never go negative. If values could go below zero, the zeros would not be the minimum.

### The idea in plain words

Ask for more than you need. The number of zeros is hard to maintain, but the minimum **and** how often it occurs is easy. Both survive a range add in an obvious way. Since guard counts cannot drop below zero, zero is the smallest possible value. So if the minimum is 0, the count of minimums is the count of unwatched metres. If the minimum is larger, nothing is unwatched.

### A tiny example by hand

{{trace: DS-09/04.trace.md}}

![Guard numbers per metre with the zeros highlighted, and the pair each half of the fence reports.](img/04.svg)

At the start all twelve metres are unwatched: minimum 0, count 12. After guards A, B and C, only two metres are unwatched. When guard A leaves, four metres are unwatched again, and the tree had no trouble with the −1. In the last row every metre has a guard. The minimum is now 1, so although 12 metres have that minimum value, none of them is unwatched. The table's last column reports 0.

> [!pause] Recap: the answer is the count only when the minimum is zero
> Guard counts are 1, 2, 1. What is the number of unwatched metres?

<details class="answer">
<summary>Answer</summary>

Zero. The minimum is 1, so no metre has zero guards, even though two metres hold the minimum.

</details>

### The precise version

A node's summary is a pair (low, count), with count ≥ 1 for a real node. Two summaries combine as follows.

- If one low is smaller, take that pair.
- If the lows are equal, take that low and add the counts.

The identity is (huge value, 0). It never wins, and if two identities meet, the count stays 0.

Adding v to every element changes a pair (m, c) into (m + v, c). The tag is a single number, added as in [[DS-09.02]].

{{code: DS-09/min_count.hpp region=merge}}

{{code: DS-09/min_count.hpp region=tree}}

### A second example: gaps of different widths

A fence is not always split into equal metres. Suppose the positions that matter are 0, 4, 9 and 10, so there are three gaps of widths 4, 5 and 1. Give each leaf the pair (0, width) instead of (0, 1). The tree then counts metres, not gaps. The total width is 10.

| Event | Guards in the three gaps | Pair at the root | Watched metres |
|---|---|---|---:|
| start | 0 0 0 | (0, 10) | 0 |
| guard on 0..9 (gaps 0 and 1) | 1 1 0 | (0, 1) | 9 |
| guard on 4..10 (gaps 1 and 2) | 1 2 1 | (1, 5) | 10 |
| first guard leaves | 0 1 1 | (0, 4) | 6 |

Work through the third row. The smallest guard count is 1, held by gaps 0 and 2 with widths 4 and 1, while gap 1 holds 2. So the root says (1, 5): five metres have the fewest guards. That number is not zero, so no metre is unwatched and all 10 are watched. The last row then has only gap 0 at zero guards, width 4, so 10 − 4 = 6 metres are watched.

The only code change is in `build`: a leaf stores {0, width} with the width of its gap. The merge and apply rules already treat the count as a weight.

### Why it works

**The reason in one breath:** adding the same v to every element keeps their order, so the set of positions that hold the minimum does not change.

Here is the careful version. Suppose a block has minimum m, held by exactly c positions. After adding v, each of those positions holds m + v. Every other position held more than m, so now holds more than m + v. So the new minimum is m + v, held by the same c positions.

For combining, the minimum of the union is the smaller of the two minimums. The positions holding it are those in whichever half achieves it, or in both halves if both do. Since the halves do not overlap, their counts add.

Both facts show that a pair can be updated from its own contents. The lazy invariant from earlier lessons then applies without change. A query combines disjoint pairs, so it reports the true minimum and count for the asked stretch.

### What it costs

Time is **O(log n)** per add or query. A node has a pair (16 bytes) and a tag (8 bytes); for n = 200,000 and 4n nodes that is about 19 MB.

### Example problem E1 · The covered total

A road is divided into n metres. Repairs open and close: "start repairing metres l..r" or "finish repairing metres l..r", with every finish matching an earlier start. After each message report how many metres are under repair.

**Restate.** Each metre has a number of active repairs. We want the metres with a number above zero: n minus the count of zeros.

**Tree.** Keep (minimum, count) over n metres, all starting at 0. A start is add +1, a finish is add −1. After each message, query the whole fence. If the minimum is 0, report n − count. Otherwise report n.

**Worked values.** n = 8. Start 1..4: covered 4. Start 3..6: covered 6. Finish 1..4: covered 4, namely metres 3 to 6. The pair after the last step is (0, 4), so 8 − 4 = 4.

**Why it matters.** This is the core of a classic geometry method. To find the area covered by many axis-parallel rectangles, sweep a vertical line from left to right. Each rectangle's left side adds an interval of y-values and its right side removes it. The covered length, times the step in x, gives area. When y-values are large and uneven, store one leaf per gap between sorted coordinates, with a weight equal to the gap length. Then the count becomes a total length. That changes only the leaf: (0, gap length).

### A third example: blocks without gaps

A list contains each of the numbers 1 to n once. In how many blocks do the values form a row without gaps? Take 3 1 2 4.

A block from l to r is good exactly when `max − min = r − l`. The difference `max − min − (r − l)` is never negative, because the values are different. So good blocks are those where the difference reaches its **minimum, 0**. And how often a minimum occurs is just what this tree counts.

Move r from left to right. Leaf l holds the difference for the block from l to r.

| r | leaves 1 to r | zeros |
|---|---|---|
| 1 | 0 | 1 |
| 2 | 1, 0 | 1 |
| 3 | 0, 0, 0 | 3 |
| 4 | 0, 1, 1, 0 | 2 |

Altogether 7 good blocks. When r moves on, all differences fall by 1. Where the new value is a new maximum or minimum, a whole stretch of leaves rises by the same amount. Two stacks deliver those stretches, and each value enters and leaves a stack once. So there are about 2n range additions, and the total cost is O(n log n).

The pattern is worth remembering: **if a condition can be written as "a quantity that is never negative equals 0", count minimums.**

### Where the picture breaks

The team picture suggests you can count any value. You cannot. The tree only counts the **minimum** (or the maximum). If the question is "how many elements equal 5", range add destroys the information, unless 5 is the smallest possible value.

### Mistakes and misconceptions

> [!watch] Counting zeros directly
> The number of zeros after adding 1 depends on how many elements were −1. The node does not know this. Keep the minimum instead.

> [!watch] Adding the value to the count as well
> The pair (0, 4) says "four places have the value 0". After +3 these four places have the value 3: (3, 4). If you also raise the count, seven of four places have the minimum. The count changes only when two halves are combined.

> [!watch] Forgetting ties
> The halves report (0, 3) and (0, 5). There are eight zeros in all. A plain `min` of the pairs returns one of them and loses the other places. If the minima are equal, add the counts. If not, take the pair with the smaller one.

> [!watch] A count of 1 for the neutral element
> A part outside the range returns (infinite, 1). If all real parts are infinite too, or if two such parts are combined, a place is counted that does not exist. The neutral element has the count 0.

> [!watch] Reporting the count without looking at the minimum
> Every metre has at least one guard: the root says (1, 12). You print 12 "unwatched" metres, but the right answer is 0. The count belongs to the minimum. Print it only if the minimum is 0.

> [!watch] Counts below zero
> A guard is taken away who was never there. The minimum becomes −1, and the zeros are no longer the smallest values, so they are not counted. Check whether the statement excludes this. If not, the method does not fit.

> [!watch] Leaves without their length
> When a position stands for a gap of 7 metres, the leaf must begin with (0, 7). With a count of 1 the tree counts gaps, not metres, and the free length comes out too small. Set the counts while building.

### Check yourself

Halves report (2, 3) and (2, 5). What is the parent's pair?

<details class="answer">
<summary>Tie</summary>

(2, 8). The minima are equal, so the counts are added.

</details>

Halves report (1, 3) and (2, 5). What is the parent's pair?

<details class="answer">
<summary>Smaller wins</summary>

(1, 3). The other half holds no position with value 1.

</details>

A node with (0, 4) receives +3. What is its new pair?

<details class="answer">
<summary>Shift</summary>

`(3, 4)`. All elements rise by 3, so the smallest value does too. Which positions hold it does not change, so the count stays 4.

</details>

Can the tree count elements equal to the maximum?

<details class="answer">
<summary>Mirror</summary>

Yes, by keeping (maximum, count) and reversing the comparison.

</details>

When is count of zeros equal to count of minimum?

<details class="answer">
<summary>Zero is smallest</summary>

When all values are non-negative and the minimum is 0. If the minimum is positive, there are no zeros.

</details>

What should a leaf store if its position stands for a gap of length 7?

<details class="answer">
<summary>Weight</summary>

`(0, 7)`: the smallest value is 0 and it occurs over a length of 7. The count then adds up lengths instead of positions, and a zero minimum gives the uncovered length directly.

</details>

Why does the pair survive being pushed to the children?

<details class="answer">
<summary>Same shift</summary>

The children shift their minimum by the same v and keep their counts, so combining them still gives the parent's pair.

</details>

**Change one thing.** In `merge`, return `a` on a tie instead of adding the counts. Predict the output of the first row of the trace, then run it.

### Variants

**Weighted positions.** Replace the count 1 at each leaf with the length or weight the position stands for. Everything else stays.

**Maximum with count.** Mirror the comparisons, for questions such as "how many seats have the most bookings".

**Count of minimum plus second minimum.** Some harder tasks keep the two smallest values and their counts, which allows range "chmin" updates. That is a much later technique, outside this lesson.

### Quick recap

Keep (minimum, count). Range add shifts the minimum only. Combine by taking the smaller, adding counts on ties. Zeros are unwatched only if nothing is below zero.
