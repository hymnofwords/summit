---
id: GEO-04.02
title: "Half-plane intersection and sweep line"
level: L8
hard: true
prereqs: [GEO-04.01]
cues: ["half-plane intersection with a deque", "sort half-planes by angle", "sweep line", "union of rectangles", "linear constraints in two variables", "kernel of a polygon"]
---

> [!story] The fences and the shadow
> A village council hands a farmer a stack of rules: stay north of the old wall, west of the stream, south of the road, and a hundred more. Each rule is a straight line with one permitted side. The farmer wants the field that obeys all of them.
>
> Cutting the field again for every rule works, and it rereads the whole boundary each time. The farmer does better: they sort the rules by the direction their line runs. Walking round the compass, a new rule can only spoil the most recent corners, or wrap round and spoil the very first ones. So they keep the boundary as a queue with two open ends.

This section builds the `O(n log n)` **half-plane intersection** and pairs it with the other great ordering trick in geometry, the **sweep line**, which processes a picture from left to right.

### The picture: what every line allows

> [!picture] What every line allows
> Sorted by angle, a new line can only cut corners off the two ends of the boundary built so far.
>
> | On the farm | In the program |
> |---|---|
> | one rule | a half-plane, the left side of a directed line |
> | the compass order | sorting by direction angle |
> | the boundary so far | a deque of half-planes |
> | a corner now forbidden | the meet of the two end lines lies outside |
> | no field left | the result is empty |

![Lines around a shaded convex region](img/halfplane.svg)

### The idea in plain words

Give every half-plane a direction, with the allowed side on the left. Sort by angle. Keep a deque whose consecutive lines meet at the corners of the current region. Before adding a line, remove from the back every line whose corner the new line forbids, then do the same at the front. At the end, let the first and last lines trim each other.

### A tiny example by hand

A large square, then three rules: `y ≥ 0`, `x + y ≤ 4` and `x ≥ 0`.

> [!pause] Before the table: predict
> What region remains and what is its area?

> [!pause] Predict first: parallel twins
> Two rules point the same way, `y ≥ 0` and `y ≥ 2`. Which one survives, and when is that decided?

<details class="answer">
<summary>Then check</summary>

The tighter one, `y ≥ 2`. The sort puts the tighter one first among equal angles, and the loop skips the rest of that angle.

</details>

{{trace: GEO-04/halfplane.trace.md}}

The triangle with corners `(0,0), (4,0), (0,4)`, area 8. The box rules become useless and are popped.

### The precise version

A half-plane is a point `a` and a direction `d`; a point `p` is allowed when `cross(d, p - a) ≥ 0`. Order by direction angle, ties by tightness, keeping one per direction. For each line `h`: while the deque has two lines and `h` forbids the corner of the last two, pop the back; the same for the first two at the front; then push. Finally pop from each end against the other. Fewer than three lines left means an empty or flat region. A bounding box is added so the region is always bounded.

{{code: GEO-04/halfplane.teach.cpp region=solve}}

Rules to remember:

1. **Add a bounding box** so every corner exists.
2. **Compare angles exactly** with a half test and a cross product.
3. **Among equal directions keep the tightest.**
4. **Use a tolerance** when testing a computed corner.

### Why it works

**In one breath.** Sorted by angle, the lines that still matter form a chain, and each new one can only damage its two ends.

**In more detail.** The boundary of an intersection of half-planes is convex, and its edges appear in increasing order of direction. So the deque, which holds lines in angle order, is a candidate boundary for the lines seen. The new line has the largest angle so far. The part of the chain it forbids is connected, because a line meets a convex boundary in at most two places. It contains the newest corners, and it may wrap past the start of the chain. Popping from the back and then from the front removes precisely the lines with no edge left. Each line is pushed once and popped at most once, so after sorting the work is linear.

**Check on the tiny example.** In the triangle case the box side `x = -10` has the same direction as `x ≥ 0` and is looser, so it is skipped. The other box sides are popped as tighter lines arrive. ✓

### What it costs

`O(n log n)` for the sort, `O(n)` for the deque. Cutting a polygon once per line, as in [[GEO-03.01]], is `O(n²)` and is the right tool below a few thousand lines.

| lines | clip each | deque |
|:---|:---|:---|
| 1,000 | 10^6 | 10^4 |
| 100,000 | 10^10 | 1.7·10^6 |

### Example problem E1: the permitted field

> **Problem.** Given `n` directed lines, print the area of the region on the left of all of them inside a square of side 20.
>
> Limits: `n ≤ 8` in the tests; the method handles `10^5`.
>
> Example: no rules gives the whole square, area 400; opposite rules give 0.

**Plan.** Sort by angle and keep a deque.

**Testing.** Compared with clipping the square by one line at a time.

**Contest version.**

{{code: GEO-04/halfplane.contest.cpp region=snippet}}

### The sweep line

The second idea of this section also sorts first and then maintains a small structure. A **sweep line** moves across the plane and stops only at **events**. Between events nothing important changes, so the answer can be added up slab by slab.

The cleanest example is the area covered by many axis-parallel rectangles. Sweep a vertical line from left to right. The events are the left and right sides. Between two events the covered part of the line has a fixed total length, and the area gained is that length times the distance travelled. A segment tree over the distinct `y` values keeps the covered length: each node counts how many rectangles cover it whole, and if the count is zero it takes the sum of its children.

{{code: GEO-04/rectunion.teach.cpp region=solve}}

Notice what the tree never does: it never pushes a count down to the children. Every removal matches an earlier addition exactly, on the same nodes, so the counts stay correct without lazy propagation. This trick works only because updates come in matching pairs.

### Events, state, and order

To design a sweep, answer three questions. **Which points of the line can change something?** Those are the events. **What must be known about the objects the line currently crosses?** That is the state. **In what order do events at the same position apply?** That is where bugs live. For area, order at equal `x` does not matter, since no width passes between them. For the point queries of the next section it matters a great deal.

### Sweeps you have met

Segment intersection and closest pair in [[GEO-02]] are sweeps with an ordered set as state. The union of rectangles uses a counting tree. Half-plane intersection is a sweep over **angles** instead of positions: the event is a new direction, the state is the chain.

### Kernel of a polygon

The set of points from which the whole inside of a polygon can be seen is the intersection of the half-planes of its edges. An empty kernel means no single guard suffices.

### Two-variable optimisation

Maximising `px + qy` under `n` linear constraints: intersect, then check every corner of the result. Binary searching a parameter while testing whether the region is empty solves many "largest value such that all constraints hold" problems, and the fourth section does exactly this.

### Precision

Corners are divisions, so they are approximate. Keep the input integral where possible, compare angles with integer cross products, and apply the tolerance only when testing a computed corner. Lines that pass through one common point are the stress case: several pops happen on values that are zero up to rounding.

### Where the picture breaks

> [!picture] Where the farm differs from the program
> The farmer sees the field; the program only sees the ends of a queue.
>
> | The picture says | What to remember |
> |---|---|
> | any rule order works by hand | the deque needs angle order |
> | an open field is fine | add a box so corners exist |
> | two identical rules are harmless | keep one per direction |
> | a field of zero width is still land | the area is zero either way |

### Mistakes and misconceptions

> [!watch] Sorting by `atan2`
> The directions (10^9, 10^9 - 1) and (10^9 - 1, 10^9 - 2) are different, but `atan2` returns the same `double` for both. They count as parallel, and one of the two rules is thrown away. Compare the half of the plane first, then the sign of the cross product, all in whole numbers.

> [!watch] Popping the front before the back
> Cut the square of side 20 with the single rule `x + y ≤ -6`. When this line arrives, the deque holds two lines and one corner, which it forbids. Seen from the front, you throw away the bottom line, which is still needed; the area 98 is lost. Test the back first.

> [!watch] Leaving out the final trimming
> Cut the same square with `x - y ≥ 3`. The true area is 144.5, but without the last step the program prints 140. The first and last lines were never compared with each other. At the end, let the first line trim the back and the last line trim the front.

> [!watch] Working without a bounding box
> The rules `x ≥ 0` and `x ≤ 4` alone leave an endless strip. The two lines are neighbours in the deque and parallel, so their meeting point divides by zero. Add four lines of a very large square first. If the result touches that square, the region was unbounded.

> [!watch] Keeping two lines of the same direction
> With `y ≥ 0` and `y ≥ 2` both in the deque, the next step computes where they meet. The cross product of the directions is 0, and you get `inf` or `nan` as a corner. Keep only the tighter one, here `y ≥ 2`.

> [!watch] Pushing the counters down like lazy values
> In the rectangle tree each node stores how many rectangles cover it completely. If you push that count to the children, the closing edge later subtracts 1 from the parent, which is already 0. The counts turn negative and the area is wrong. Leave the count where it is; every opening has an equal closing.

> [!watch] Compressing heights with duplicates
> For the heights 0, 5, 5, 9 the tree gets a cell from 5 to 5 with length 0. The search for "5" may find either copy, so opening and closing may touch different leaves. Sort, then remove equal values with `unique`.

### Check yourself

**1. Predict.** Area of the box cut by `x ≥ 0` alone.

<details class="answer">
<summary>Half</summary>

200: half of the square with side 20, whose area is 400.

</details>

**2. True or false.** Each line can be popped many times.

<details class="answer">
<summary>Once</summary>

False. A line that is popped never returns. Each line enters once and leaves at most once, so all pops together are linear.

</details>

**3. Find the bug.** The angle tie keeps the looser line.

<details class="answer">
<summary>Tighter</summary>

The tighter line must win a tie. Sort it first and skip the later ones, or replace the looser one when a tighter one arrives.

</details>

**4. What changes if....** you only need to know whether the region is empty?

<details class="answer">
<summary>Same</summary>

Run the same routine and look at the number of lines left. Fewer than three means that the region is empty.

</details>

**5. Compute by hand.** Union of two unit squares sharing half.

<details class="answer">
<summary>Overlap</summary>

1.5. The two areas add up to 2, and the shared half counts only once.

</details>

**6. Explain it back.** Why only the two ends?

<details class="answer">
<summary>Convexity</summary>

The chain is convex, so the new line cuts off one connected piece. That piece touches the newest or the oldest line, and never lies only in the middle.

</details>

**7. Cost.** Union of `10^5` rectangles?

<details class="answer">
<summary>Events</summary>

`O(n log n)`: `2·10^5` events, each with one update of the tree in about 18 levels.

</details>

### From statement to method

**A problem to read.** "Each of many sensors reports that a hidden beacon lies on one side of a line. After all reports, is any position still possible, and how large is the possible area?" Every report is a half-plane, and the order of reports does not matter. That is a direct intersection.

Now change it: "After how many reports does the area first fall below a threshold?" The area only shrinks as reports are added, so binary search the number of reports and run the intersection on each prefix, `O(n log² n)` in all. Sorting all lines by angle once and filtering by index removes one logarithm.

**A second problem to read.** "Billboards are pasted on a wall over one another. How much wall is hidden?" The shapes are upright rectangles and only the union matters, so sweep. Ask the three questions. Events: left and right sides. State: how much of the vertical line is covered. Order at equal position: irrelevant, since no width lies between.

**Sizing the tree.** With `n` rectangles there are at most `2n` distinct heights and therefore `2n - 1` elementary intervals. The leaves of the tree are intervals, not points. Confusing the two is the most common mistake here: a node from index `l` to index `r` stands for the stretch from `ys[l]` to `ys[r]`, and splits at `mid` into two children that share the boundary `mid`.

**Checking the deque by hand.** Draw three lines forming a triangle and a fourth that cuts one corner off. Write the deque after each step. Then add a fifth that makes the region empty, and see which test notices. Empty regions are where implementations differ most: some detect it only through the final size, some through opposite directions meeting in the middle. Whatever yours does, test it against clipping on thousands of small random inputs, since the emptiness cases are frequent when coordinates are tiny.

**When not to use it.** With a few hundred lines, clipping a large square is ten lines of code, has no ordering subtleties, and runs instantly. The deque earns its length only when `n` is large or the intersection is repeated inside a search.

### Change one thing

Ask for the area covered at least twice. Predict the change. Each tree node keeps two lengths, covered once and covered twice, combined from its own count and its children.

### Variants and extensions

- **Kernel of a polygon.** The places from which one sees the whole inside. It is the intersection of the half-planes of all edges.
- **Border of a union of rectangles.** Sweep twice and add how the covered length changes ([[GEO-02.04]]).
- **Best point under linear rules.** With two variables, the rules are half-planes and the best point is a corner of their intersection ([[RARE-18.01]]).
- **Few lines.** Start with a big square and cut it with each half-plane. That is `n²` and easy to write ([[GEO-03.07]]).

### What to practise next

- Intersect three lines by hand.
- Code the rectangle sweep.
- Continue with point location.

### Quick recap

- Sort by angle.
- Pop both ends.
- Sweep: events, state, order.
- Matching updates need no push-down.
