---
id: GEO-04.03
title: "Point location at scale, and circles"
level: L8
hard: true
prereqs: [GEO-04.02]
cues: ["offline point location", "vertical ray shooting", "segment below a point", "disk covering the most points", "angular sweep on circles", "trapezoidal decomposition"]
---

> [!story] The library shelves
> A library has long shelves at different heights that never cross, though they need not be level. A visitor drops slips of paper at many spots and asks, for each: which shelf would this slip land on?
>
> Walking past every shelf for every slip is tiring. Instead the librarian walks once from the left wall to the right, holding a list of the shelves beside them in order from floor to ceiling. A shelf joins the list where it starts and leaves where it ends. When a slip appears, a quick search of the list answers it.

**Point location** asks which part of a drawing a point belongs to. Answered **offline**, with all queries known, it is a sweep with an ordered set. The second half of the section sweeps an **angle** to place a circle.

### The picture: a ruler sweeping right

> [!picture] A ruler sweeping right
> The shelves under the ruler keep one order from bottom to top, so a set can hold them and be searched by a point.
>
> | In the library | In the program |
> |---|---|
> | a shelf | a segment |
> | the librarian walking | the sweep line |
> | the list beside them | an ordered set of active segments |
> | a falling slip | a query point |
> | the shelf it lands on | the last segment below the point |

![A vertical line crosses two segments; the question point lies between them](img/below.svg)

### The idea in plain words

Segments that never touch cannot swap places. So while two of them are both under the sweep line, one stays below the other, and a balanced set can store them with a comparison that asks "which is lower where both exist". A query is then a search in that set with a point as the key.

### A tiny example by hand

Segment `s0` from `(0,0)` to `(10,0)`, segment `s1` from `(2,3)` to `(8,3)`, and the query `(5,2)`.

> [!pause] Before the table: predict
> Which segment is directly below the query, and what is in the set at that moment?

> [!pause] Predict first: same x
> A segment starts exactly at the x of a query. Should the query see it?

<details class="answer">
<summary>Then check</summary>

Yes, if segments are closed. That is why adding comes before asking, and asking comes before removing, at equal x.

</details>

{{trace: GEO-04/below.trace.md}}

Both are in the set, `s0` under `s1`. The point lies between them, so the answer is `s0`.

### The precise version

Each segment is stored with its left end first. For two active segments, take the later left end and test on which side of the other segment it lies, with an integer cross product. For a segment `s` and a point `q`, `q` is above `s` when `cross(s.r - s.l, q - s.l) > 0`. The set uses a transparent comparator, so `lower_bound(q)` returns the first segment that is not below `q`, and its predecessor is the answer.

{{code: GEO-04/below.teach.cpp region=solve}}

Rules to remember:

1. **Segments may not cross or touch**, or the order breaks.
2. **Compare exactly**, with cross products, never with computed heights.
3. **At equal x: add, then ask, then remove.**
4. **Vertical segments need separate handling.**

### Why it works

**In one breath.** Non-crossing segments keep their vertical order, so one set serves the whole sweep.

**In more detail.** Over the common range of two disjoint segments, the difference of their heights is continuous and never zero, so its sign is constant. The left end of the one that starts later lies in that common range, so testing it decides the sign for the whole range. The relation is therefore consistent for all segments present together, which is what a balanced tree needs: every pair it compares is present at the same time. For a point `q` on the sweep line, the active segments below it form a prefix of the set, so a binary search finds the boundary.

**Check on the tiny example.** With `s0` and `s1` active, the search for `(5,2)` passes `s0` and stops at `s1`; the predecessor is `s0`. ✓

### What it costs

`O((n + q) log n)` offline. Testing every segment per query is `O(nq)`.

| segments and queries | brute force | sweep |
|:---|:---|:---|
| 1,000 each | 10^6 | about 3·10^4 |
| 100,000 each | 10^10 | about 5·10^6 |

### Example problem E1: which shelf

> **Problem.** For each query point print the number of the segment directly below it, or -1.
>
> Limits: `n ≤ 7`, `m ≤ 8` in the tests; segments neither vertical nor touching.
>
> Example: a point below everything gives -1.

**Plan.** Sweep by x with an ordered set.

**Testing.** Compared with computing the height of every segment at the query.

**Contest version.**

{{code: GEO-04/below.contest.cpp region=snippet}}

### From segments to regions

If the segments are the edges of a map, the segment below a point identifies the region: store on each edge the face just above it. That turns "which country is this city in" into the query you already solved.

When queries must be answered **online**, keep every version of the set with a persistent tree, one version per event, and binary search the x-coordinate first. Memory becomes `O(n log n)` and each query `O(log n)`. For one convex region, the fan search of [[GEO-03.02]] is far simpler.

### Placing a circle to cover the most points

Now a different sweep. Given points and a disk of radius `r`, how many points can one placement cover? A best disk can always be slid until some point sits on its boundary. So fix that point `a`. The centre then lies on a circle of radius `r` around `a`, and it is described by one angle. Another point `b` is covered exactly while the angle lies in an interval centred on the direction from `a` to `b`, with half-width `acos(d / 2r)` where `d` is the distance. Count the largest number of overlapping intervals.

{{code: GEO-04/cover.teach.cpp region=solve}}

This is `O(n² log n)`: `n` anchors, each sorting `2n` events. An interval that wraps past the full turn has its start after its end; counting it as already active at angle zero handles it with no splitting. The interval ends are widened by a tiny tolerance, because two points exactly `2r` apart can be covered only at a single angle, and rounding must not erase it.

At equal angles, entries are processed before departures. The code encodes an entry as -1 so that sorting pairs does this without a custom comparator.

### Why anchoring works

Take any placement covering a set of points. Move the disk in any direction until the first covered point reaches the boundary. Nothing has been lost. This argument, **move until something becomes tight**, is the standard way to turn an infinite family of placements into a finite list, and it appears again for circles through two or three points.

### Circle queries with arrangements

The area of a union of circles, or the region covered by at least `k` of them, can be computed with the same per-circle angular intervals: for each circle find the arcs not inside others, then integrate along those arcs. The structure of the loop is identical; only what you accumulate changes. [[GEO-04.07]] does the whole computation.

### Precision

The covering code uses doubles for angles but integers for squared distances, so the decision "can these two ever be covered together" is exact. Keep every yes-or-no decision that can be integral in integers, and let floating point decide only the angular order.

### Testing

Use tiny coordinate ranges so that many points are exactly `2r` apart, exactly on a common circle, or equal to each other. These are the cases where a missing tolerance or a wrong tie order changes the count by one, and random large coordinates never produce them.

### Where the picture breaks

> [!picture] Where the library differs from the program
> A librarian tolerates a shelf that touches another; the set does not.
>
> | The picture says | What to remember |
> |---|---|
> | shelves may meet at corners | shared ends need a careful comparator |
> | a vertical ladder is a shelf | vertical segments are handled apart |
> | slips come one by one | the sweep needs all queries in advance |
> | the librarian remembers past lists | only persistence keeps old versions |

### Mistakes and misconceptions

> [!watch] Comparing computed heights
> At heights near 10^9 a `double` distinguishes steps of about 10^-7. Two shelves that are closer than that may seem equal or swapped, and the set is out of order without any warning. Later searches then go the wrong way. Ask with a cross product on which side of the other segment a point lies.

> [!watch] Removing segments before asking
> A shelf ends at x = 8, and a slip falls at x = 8. If the end event comes first, the shelf is gone, and the slip falls through. At equal x the order is: add segments, answer queries, remove segments.

> [!watch] Allowing segments that cross
> The segments from (0,0) to (10,10) and from (0,10) to (10,0) change places at x = 5. The set still holds the old order, so a query at x = 8 gets the wrong neighbour. Split crossing segments at their meeting point first, or treat crossings as events of their own.

> [!watch] Forgetting `is_transparent`
> The set stores segments, but you search with a point. Without the line `using is_transparent = void;` in the comparator, `lower_bound(point)` does not compile, and the message is long. Building a fake segment of length 0 also works, but it needs an extra case in the comparison.

> [!watch] Two points on the same spot
> For the distance 0 the direction is `atan2(0, 0)`, which returns 0, and the half-width becomes 90 degrees. So the twin is covered only for half of the angles. In truth it is always covered together with the centre point. Count such points separately and add them everywhere.

> [!watch] Losing intervals that cross the angle 0
> A point is covered from 350° to 10°. After sorting, its end at 10° comes first and its start at 350° last. The counter begins at 0 and drops to -1. Split the interval in two, or begin the counter with the number of intervals that contain the angle 0.

> [!watch] Handling departures before arrivals
> Three points on a line at 0, 2 and 4 with radius 2: the disk around 2 covers all of them, 0 and 4 only just. If intervals meet at a single angle and the departure is processed first, the count is one too small. At equal angles, arrivals come first.

### Check yourself

**1. Predict.** A query below all segments.

<details class="answer">
<summary>Nothing below</summary>

-1: the slip lies below all shelves, so there is nothing under it.

</details>

**2. True or false.** The comparator may compare segments that never coexist.

<details class="answer">
<summary>Set only</summary>

False. The set holds only active segments, so both reach the sweep line at the moment of the comparison.

</details>

**3. Find the bug.** The answer is the lower bound itself.

<details class="answer">
<summary>Predecessor</summary>

`lower_bound` returns the first segment that is **not** below the point. The one you want stands directly before it, if there is one.

</details>

**4. What changes if....** the segment above is wanted?

<details class="answer">
<summary>Lower bound</summary>

Return the result of `lower_bound` itself, because it points to the first segment that is not below the point. Check first that it is not `end()`.

</details>

**5. Compute by hand.** Half-width for `d = 2r`.

<details class="answer">
<summary>acos(1)</summary>

0. The two circles touch at one point, so only a single angle covers both. `acos(d / 2r) = acos(1) = 0`.

</details>

**6. Explain it back.** Why anchor a point on the boundary?

<details class="answer">
<summary>Slide</summary>

A best disk can be moved until one of its points lies on the rim, without losing any. So you only need to test disks that touch a point.

</details>

**7. Cost.** Disk problem for 2,000 points?

<details class="answer">
<summary>Square log</summary>

About `4·10^7`: for each of 2,000 points, up to 4,000 events with a sort of some 12 steps each make even `10^8`. Still well below a second.

</details>

### From statement to method

**A problem to read.** "Power lines cross a valley and never touch. A thousand balloons are released at known positions and fall straight down. Which line does each hit first?" Falling straight down is a vertical ray, the lines are disjoint segments, and all positions are known in advance. That is the sweep of this section, with no change.

If the statement said the lines **may** cross, the set order would no longer be fixed. The crossing points would have to be events too, swapping neighbours, as in the intersection sweep. If balloons were released one at a time with answers needed immediately, you would need the persistent version.

**Why the set is not sorted by height.** A sorted array by `y` at the insertion moment looks tempting. It fails because heights change along the sweep: a steep segment may start below a flat one in value of `y` at its own left end while being above it in the only sense that matters. The comparator asks about relative position, which stays fixed, and never stores a number that goes stale.

**A second problem to read.** "A drone camera sees a circle of fixed radius on the ground. Photograph as many of the flags as possible in one shot." This is the disk problem. With a few thousand flags the `n² log n` sweep fits. With a hundred thousand it does not, and the problem must promise something more, such as flags on integer points with a tiny radius, which allows counting over a grid of candidate offsets.

**Walking the angle sweep.** Put two flags at `(0,0)` and `(2,0)` with radius 1. Anchoring at the first, the second is at distance exactly `2r`, so the half-width is zero: only one centre, `(1,0)`, holds both. The tolerance turns that single angle into a tiny interval, and the count reaches two. Remove the tolerance and rounding decides the answer. Test this exact input in every implementation.

### Change one thing

Each point has a weight and the disk should collect the most weight. Predict the change. Events add and subtract weights instead of one; everything else stays.

### Variants and extensions

- **Answers at once.** Keep all versions of the sweep's ordered set in a persistent tree. A query picks the version for its `x` ([[DS-13.01]]).
- **Faces.** Sort the edges around each vertex by angle and always turn the same way. Each walk goes round one face ([[RARE-05.01]]).
- **Area of many circles.** Add up the visible arcs of each circle ([[GEO-04.07]]).
- **Rectangle placement** by sweeping and a max tree.

### What to practise next

- Trace the sweep on paper.
- Code the disk problem.
- Continue with binary search on geometry.

### Quick recap

- Disjoint segments keep their order.
- Search the set with a point.
- Slide until tight.
- Exact tests where possible.
