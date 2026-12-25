---
id: GEO-02.04
title: "Area of a union of rectangles with a segment tree"
level: L6
hard: false
prereqs: [GEO-02.03]
cues: ["area of union of rectangles", "segment tree with cover count", "covered length", "sweep over x", "overlapping rectangles counted once"]
---

> [!story] Painting the wall
> Several rectangular posters are pasted on a wall, overlapping freely. The painter needs the area of wall that is hidden.
>
> Adding the areas counts overlaps twice or more. So the painter walks along the wall from left to right. Between two poster edges, the hidden heights stay exactly the same, so the area of that slice is just width times hidden height.

The area of a **union** of axis-parallel rectangles is a sum of vertical slices. In each slice the covered set of heights is fixed, so we only need to maintain the **total covered length** while rectangles are added and removed. A segment tree does this in logarithmic time per change.

### The picture: slices of the wall

> [!picture] Width times covered height
> Between two consecutive vertical edges the picture does not change.
>
> | On the wall | In the program |
> |---|---|
> | a poster edge on the left | an add event |
> | a poster edge on the right | a remove event |
> | a slice | the gap between two events |
> | hidden height | `length[1]` at the root |
> | how many posters lie here | the cover count of a node |

![Sum width times covered length over all slices.](img/union.svg)

### The idea in plain words

Sweep over `x`. Each rectangle adds its height interval at `x1` and removes it at `x2`. Before applying an event, add `covered length × (x − previous x)` to the area. The covered length is kept in a segment tree over the gaps between consecutive distinct `y` values.

The tree has one special property that makes it simple: every removal is of an interval that was added before, with exactly the same ends. So a node never needs to push its count down to its children.

### A tiny example by hand

Rectangles `[0,4] × [0,2]` and `[2,6] × [1,3]`.

> [!pause] Before the table: predict
> What is covered height between x = 2 and x = 4?

> [!pause] Predict the area
> Areas 8 and 8 with an overlap of 2 by 1. What is the union?

<details class="answer">
<summary>Then check</summary>

8 + 8 − 2 = 14.

</details>

{{trace: GEO-02/union.trace.md}}

The heights 0 to 2 and 1 to 3 together cover 0 to 3, a length of 3.

### The precise version

Sort the distinct `y` values; with `k` values there are `k − 1` elementary strips. A node covers strips `[l, r)`. It stores `cover`, the number of rectangles that contain its whole range and were recorded **at this node**, and `length`, the covered height within its range. After an update: if `cover > 0`, the length is the full height of the node; otherwise it is the sum of the children, or 0 for a leaf.

{{code: GEO-02/union.teach.cpp region=solve}}

Rules to remember:

1. **Leaves are gaps,** not coordinates.
2. **Never push cover down.**
3. **Add the slice before applying the event.**
4. **Check for no rectangles or zero height** before building.

### Why it works

**In one breath.** Each node answers "how much of my range is covered" from its own count and its children, so the root always holds the covered height.

**In more detail.** Claim: after any sequence of matched additions and removals, `length[v]` equals the measure of the part of the range of `v` covered by intervals recorded at `v` or below. If `cover[v] > 0`, some interval contains the whole range, so the length is the full range. Otherwise nothing is recorded at `v` itself, and the covered part is the disjoint union of the covered parts of the two children. Updates only change nodes on the paths to the ends of the interval, and each recomputes from below, so the claim is preserved. A removal decrements exactly the nodes its addition incremented, so counts never go negative. The area is then the integral of the root value over `x`, and the value is constant between events.

**Check on the tiny example.** Slices give 2·2, 2·3 and 2·2, total 14. ✓

### What it costs

`O(n log n)` time, `O(n)` memory. With coordinates up to `10^9` the area can be `4·10^18`, which fits signed 64 bits.

### Example problem E1: hidden wall

> **Problem.** Given `n` rectangles, print the area covered by at least one.
>
> Limits: `n ≤ 7` in the tests; `10^5` in contests.
>
> Example: two identical rectangles count once.

**Plan.** Events in x, segment tree over compressed y gaps.

**Testing.** Compared with summing every cell of the grid formed by all coordinates, including empty rectangles and huge ones.

**Contest version.**

{{code: GEO-02/union.contest.cpp region=snippet}}

### Why no lazy propagation

An ordinary range add with range maximum pushes pending values to children. Here we never ask about a sub-range: only the root is read. And removals mirror additions node for node. Both facts together mean a count can stay where it was placed. If either fails, for example if you must ask how much of an arbitrary height range is covered, you need a different design.

### Perimeter of the union

Run the same sweep and add the absolute change of the root length at each event; that gives the vertical edges. Do it again with `x` and `y` exchanged for the horizontal edges. Events at equal `x` must be ordered with additions first, or shared edges are counted although they are inside the union.

### Covered at least twice

Store two lengths per node: covered at least once, and at least twice. If `cover ≥ 2`, both equal the full length. If `cover = 1`, the first is full and the second is the sum of the children's once-covered lengths. If `cover = 0`, both are sums of the children.

### Maximum overlap

To find a point covered by the most rectangles, replace the lengths by a lazy segment tree of counts with range add and global maximum over the same events.

### Worked example: the tree

Heights 0, 1, 2, 3 give three gaps. Adding `[0,2]` covers gaps 0 and 1: the root length is 2. Adding `[1,3]` covers gaps 1 and 2: the root is 3. Removing `[0,2]` leaves gaps 1 and 2: the root is 2. Removing the last leaves 0. Multiplying each value by the width of its slice gives 4, 6 and 4.

### Complementary counting

The uncovered area inside a bounding box is the box area minus the union. Questions such as "is the square fully covered" are answered this way.

### Worked example: three rectangles, slice by slice

Take `[0,4] × [0,2]`, `[2,6] × [1,3]` and `[5,8] × [0,1]`.

| from x | to x | covered heights | length | area |
|:---:|:---:|:---|:---:|:---:|
| 0 | 2 | 0 to 2 | 2 | 4 |
| 2 | 4 | 0 to 3 | 3 | 6 |
| 4 | 5 | 1 to 3 | 2 | 2 |
| 5 | 6 | 0 to 3 | 3 | 3 |
| 6 | 8 | 0 to 1 | 1 | 2 |

The total is 17. Check with inclusion and exclusion: the areas are 8, 8 and 3, together 19. Only the first two overlap, in a square of area 2. `19 − 2 = 17`. ✓

### The perimeter, and a trap

For the vertical edges add up how much the covered length changes at each event: 2, 1, 1, 1, 2, 1, together 8.

For the horizontal edges sweep upwards in the same way. At `y = 1` two things happen: the second rectangle begins and the third one ends. Measured as one event, the covered length goes from 7 to 6, a change of 1. But the true border at this height has length 3: the piece from 4 to 5 below the second rectangle, and the piece from 6 to 8 above the third.

So handle the events **one at a time**, and at equal height insert before you remove. Inserting takes the length from 7 to 8, removing from 8 to 6. Changes 1 and 2, together 3. ✓ The full horizontal sum is `7 + 1 + 2 + 2 + 4 = 16`, and the perimeter is `8 + 16 = 24`.

Why insert first? If one rectangle ends exactly where the next begins, there is no border between them. Removing first would let the length drop and rise again, and an edge would be counted that nobody can see. For the area the order plays no part, because a slice of width 0 has no area.

### Where the picture breaks

> [!picture] Where the wall differs
> Real posters have soft edges.
>
> | The picture says | What to remember |
> |---|---|
> | posters are seen all at once | the sweep sees them edge by edge |
> | hidden height is measured with a tape | the tree keeps it up to date |
> | posters can be peeled in any order | each removal matches its addition |
> | one poster per place | counts record how many |

### Mistakes and misconceptions

> [!watch] Leaves for coordinates instead of gaps
> The heights 1, 4 and 6 have two strips: 1 to 4 and 4 to 6. With three leaves, one of them has no length, and one strip is lost or counted twice. `k` different heights give `k − 1` leaves.

> [!watch] Applying the event before adding the slice
> Take the rectangle from `x = 0` to 4 with height 2. At `x = 4` you remove it, and only then multiply the covered length, now 0, by 4. The area is 0 instead of 8. The slice behind you belongs to the **old** length: first add, then change.

> [!watch] Pushing the counters down
> Suppose that a node covers `[0, 4)` with count 1, and you push it to the children. When the same rectangle ends, you subtract at the parent, which now holds 0, and get -1. The same intervals are always added and removed, so leave each count on its node.

> [!watch] Forgetting rectangles without height
> If all rectangles have the height 0, there is only one distinct `y` and not a single gap. Building the tree over the range 0 to -1 recurses without end. Return 0 when fewer than two different heights exist.

> [!watch] Area in 32 bits
> A rectangle of 10^5 by 10^5 has the area 10^10. The covered length and the width each fit into an `int`, their product does not. Convert before you multiply.

> [!watch] An array that is too small
> For `m` rectangles there are up to `2m` heights, so up to `2m - 1` gaps, and a recursive tree needs four times that: `8m`. With `4m` the program writes outside, but only when all heights are different. Random large tests show it.

> [!watch] Subtracting only the overlaps of pairs
> Three equal unit squares: the areas give 3, the three pairs give 3, and the result is 0. The union is 1. Where three overlap, you must add again, and so on for each depth. The sweep avoids the whole question.

### Check yourself

**1. Predict.** Union of `[0,3]×[0,3]` and `[1,2]×[1,2]`.

<details class="answer">
<summary>Nested</summary>

9. The small square lies inside the large one and adds nothing.

</details>

**2. True or false.** The covered length can decrease after an add.

<details class="answer">
<summary>Monotone</summary>

False. Another interval can only cover more, never less. It decreases at removals.

</details>

**3. Find the bug.** `length[v] = cover[v] > 0 ? 1 : ...`

<details class="answer">
<summary>Height</summary>

The full length is the height of the node's range in `y`, not 1. With 1 every strip counts the same, and the area is right only if all heights are 1 apart.

</details>

**4. What changes if....** you want area covered exactly once?

<details class="answer">
<summary>Two lengths</summary>

Keep a second length, "covered at least twice". The part covered exactly once is the first length minus the second.

</details>

**5. Compute by hand.** Union of `[0,2]×[0,2]` and `[2,4]×[0,2]`.

<details class="answer">
<summary>Touching</summary>

8. They share only an edge, which has no area.

</details>

**6. Explain it back.** Why is the root enough?

<details class="answer">
<summary>Whole range</summary>

Its range is the entire height, so its length is the covered height.

</details>

**7. Cost.** `n = 10^5`?

<details class="answer">
<summary>Events</summary>

2·10^5 events, each about 4·18 node updates.

</details>

### Following one rectangle through the tree

Take gaps with boundaries 0, 2, 5, 9, so three leaves of heights 2, 3 and 4. A rectangle covering heights 0 to 5 is split by the recursion into the leaf for `[0,2]` and the leaf for `[2,5]`, or into one internal node if the tree groups those two together. Each node it lands on gets `cover = 1` and sets its length to its full height. On the way back up, parents with `cover = 0` add the lengths of their children, so the root ends with 5.

Now add a second rectangle from 2 to 9. The node for `[2,5]` now has count 2, and its length stays 3. The new leaf `[5,9]` adds 4, and the root shows 9. Removing the first rectangle lowers the count of `[2,5]` to 1, so that stretch stays covered, while `[0,2]` drops to 0 and the root shows 7. No step needed to know which rectangle a count belonged to.

### Degenerate rectangles

A rectangle of zero width adds and removes at the same `x`, and contributes nothing because no slice has positive width while only it is present. A rectangle of zero height has `a = b` in the tree, and the update returns at once. Neither needs special code, but a set of rectangles that all share one `y` value leaves no gaps at all, and the early return handles that.

### Change one thing

Rectangles are rotated by arbitrary angles. Predict. Slices no longer have constant covered length; you need polygon clipping or a sweep with all crossing points as events, which is a different problem.

### Variants and extensions

- **Perimeter.** At each event, the change of the covered length is a piece of border. Do it once in each direction.
- **Covered at least `k` times.** Store in each node the length that is covered at least 1, 2, …, `k` times.
- **Deepest place.** Range add and maximum, without any lengths ([[DS-09.02]]).
- **Union of intervals** in one dimension by sorting.

### What to practise next

- Draw three rectangles and their slices.
- Code and compare with the grid brute force.
- Continue with rotating calipers.

### Quick recap

- Sweep x, tree over y gaps.
- Cover count never pushed.
- Area is width times root length.
- `O(n log n)`.
