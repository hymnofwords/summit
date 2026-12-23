---
id: GEO-03.07
title: "Cutting a polygon by a line"
level: L7
hard: false
prereqs: [GEO-03.06]
cues: ["cut polygon by a line", "split area", "clip convex polygon", "area on each side", "bisecting line"]
---

> [!story] A straight fence through the field
> Two siblings inherit a field. A straight fence is to divide it. How large are the two parts? And where must the fence stand so that both are equally large?
>
> The first question is a single walk round the field. The second one becomes easy with the first: move the fence and watch the area.

### The picture: walk along the border and cross the fence

> [!picture] Two lists while walking
> You walk along the border with two notebooks, one for each sibling. Each corner goes into the notebook of its side. When you cross the fence, the crossing goes into **both**.
>
> | In the field | In the program |
> |---|---|
> | the border | the list of corners `poly` |
> | the fence | the line from `a` to `b` |
> | "which side am I on?" | the sign of `cross(a, b, p)` |
> | a crossing | the point at `t = sp/(sp − sq)` |
> | the two notebooks | the runs with `sign = 1` and `sign = −1` |

![Areas of the pieces add to the whole.](img/cut.svg)

### The idea in plain words

It is the same step as in [[GEO-03.01]], but nothing is thrown away. One run keeps the left part. A second run with reversed signs keeps the right part. Corners on the fence belong to both.

### A tiny example by hand

The square from 0 to 2, cut by the line `x = 1` in the upward direction:

{{trace: GEO-03/cut.trace.md}}

The left part has the corners (0, 0), (1, 0), (1, 2), (0, 2) and the area 2. The right part also has the area 2.

> [!pause] Predict first
> Cut the same square by the line from (0, 0) to (2, 2). How many crossings are computed?
>
> <details class="answer">
> <summary>Answer</summary>
>
> None. The line passes through two corners, and these go into both lists. Two triangles with the area 2 each.
>
> </details>

### The precise version

For each edge from `p` to `q`, with `sp` and `sq` as the signed sides:

- `sp ≥ 0`: `p` goes into the list.
- `sp > 0 > sq` or `sp < 0 < sq`: the point `p + sp/(sp − sq)·(q − p)` goes into the list.

The area comes from the shoelace formula ([[GEO-01.05]]).

{{code: GEO-03/cut.teach.cpp region=solve}}

Look closely: the **signs** are computed in whole numbers. Only the crossings are rounded. So the program never decides wrongly on which side a corner lies.

### Why it works

**Every point belongs to one side.** The line divides the plane into left, right and itself. The left part of the polygon is the intersection with the closed left half-plane.

**The border of the part** consists of pieces of the old border and of a piece of the fence. For a convex polygon, the line crosses the border at most twice, so there is one piece of fence. In the list, the two crossings stand one after another. Their connection is the fence, without any extra work.

**The boundary case.** A corner with `sp = 0` lies on the fence. It belongs to both closed half-planes, so both runs keep it. No crossing is added on its two edges, because neither of them has strictly opposite signs. So it appears exactly once in each list.

**The sum.** Both parts share only the fence, which has no area. So the areas add up to the whole. That is an excellent test.

**In one breath.** Walk once round, sort the corners by side, put crossings into both lists.

**Check on the tiny example.** `2 + 2 = 4` ✓.

### What it costs

`O(n)` per cut. For many cuts of the same convex polygon there is something better: find the two crossed edges by binary search, and get the area from prefix sums of the shoelace terms. Then a cut costs `O(log n)`.

### Example problem E1: the two parts

> **Problem.** Cut the hull of given points by a line. Print the areas on the left and on the right.
>
> Limits in the local tests: `n ≤ 9`.
>
> Example: a line along an edge leaves 0 on one side.

**From first reading to a plan.** Is the polygon convex? Then one walk is enough. Is the direction of the line given? It decides what "left" means.

**Testing.** Collect corners and crossings of each side, sort them by angle around their centre and measure the area. The sum must be the area of the whole.

{{code: GEO-03/cut.contest.cpp region=snippet}}

### Halving the area

**With a fixed direction.** Push the fence from left to right. The left area grows steadily from 0 to the whole. So use binary search on the position. After 50 steps with `O(n)` each, it is exact enough.

Between two corners the area is even a quadratic function of the position. So the exact position can be found by solving a quadratic equation in the right strip.

**Through a given point.** Turn the fence around the point. After half a turn, left and right have changed places. So the difference "left minus right" has changed its sign, and in between it was 0. A solution always exists, and binary search over the angle finds it. The same thought shows that **two** fields can always be halved by **one** fence.

> [!pause] Quick check
> A triangle with the base 4 on the ground and the height 4: at which height does a horizontal cut halve the area?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The upper triangle has half the area if its height is `4/√2 ≈ 2.83`. So the cut is at the height 1.17.
>
> </details>

### A halving by hand

The trapezium (0, 0), (6, 0), (4, 4), (0, 4) has the area `(6 + 4)/2·4 = 20`. A vertical fence at `x` is to leave 10 on each side.

- For `x ≤ 4`, the left part is a rectangle with the area `4x`. At `x = 4` it is 16, already too much.
- So the solution is in the first strip: `4x = 10`, `x = 2.5`.

Now a horizontal fence at the height `y`. The width at height `y` is `6 − y/2`. The lower area is `6y − y²/4`. From `6y − y²/4 = 10` follows `y² − 24y + 40 = 0`, so `y = 12 − √104 ≈ 1.80`. The other root, about 22.2, is outside the field. This is the quadratic equation mentioned above: within a strip, the width changes evenly, and so the area is quadratic.

**In a program**, both ways lead to the same place. The binary search needs no strips and no formula, only the function for the area on one side. The exact way needs the corners sorted by height and the areas of all strips. Choose the first one, unless the statement asks for more digits than `double` can give.

### Prefix sums for many cuts

Let `S_i = Σ for k < i of (p_k × p_(k+1))`. For a cut that crosses the edges `i` and `j` at `U` and `V`, the part with the corners `i + 1 … j` has the doubled area

`U × p_(i+1) + (S_j − S_(i+1)) + p_j × V + V × U`.

So after the search only four terms remain. The sums are whole numbers, and large parts of the calculation stay exact.

### Polygons with dents

For a polygon in the form of a U, a horizontal cut through the arms gives **three** parts: two tips above and the rest below. What does the program do? It walks round and collects all upper corners in one list. The two tips are connected by a line along the fence, once forwards and once backwards. This connection has no area. So the **area** is still right, but the list is not a proper polygon.

If the separate parts are wanted:

1. Collect all crossings and sort them along the fence.
2. Inside the polygon are the pieces between crossing 1 and 2, 3 and 4, and so on.
3. Follow the border from crossing to crossing, and use these pieces as bridges.

Corners that lie exactly on the fence need care: they count as a crossing only if the border really changes sides there.

**Length of the fence.** The sum of the pieces between crossings 1–2, 3–4, … is the length inside the polygon. For a convex polygon that is one piece.

### Where the picture breaks

> [!picture] Where the field differs
> The two notebooks contain only corners, not shapes.
>
> | The picture suggests | What is true |
> |---|---|
> | two parts come out | for polygons with dents, there may be many |
> | the crossing lies on the border | it is rounded and may lie 10^(−16) beside it |
> | a fence along the edge has no effect | the result is correct, but one list may have only two corners, with the area 0 |
> | a fence ends somewhere | here it is an infinite line; for a segment, test the ends as well |

### Mistakes and misconceptions

> [!watch] Counting contact as a crossing
> If the line passes through a corner, `sp = 0`. The corner is added because of `≥`. With `sp·sq ≤ 0` as the condition for a crossing it would appear up to three times.

> [!watch] Multiplying `sp·sq` in whole numbers
> Each one can be 8·10^18. Compare the signs, as in the code.

> [!watch] Whole-number division in `t`
> For `sp = 2` and `sq = −4` the fraction is `2/6`, and in whole numbers that is 0. The crossing then lands on the start of the edge. Convert one of the two to `double` before dividing.

> [!watch] Wrong order in the fraction
> `sq/(sp − sq)` or `sp/(sq − sp)` lead to points outside the edge. Test: for `sp = 1`, `sq = −1`, it must be `t = 1/2`.

> [!watch] Swapping left and right
> "Left" depends on the direction from `a` to `b`. If the results are exchanged, look here first.

> [!watch] The line given by two equal points
> Then every `cross` is 0, and each corner is on both sides. Check whether the statement excludes it.

> [!watch] Repeated cuts with rounded corners
> After the first cut, the corners are no longer whole numbers. Then the signs are no longer exact. For long chains of cuts, use a tolerance or exact fractions.

### Check yourself

**1. Compute by hand.** The triangle (0, 0), (4, 0), (0, 4), cut by `x = 2`. The area on the right?

<details class="answer">
<summary>Answer</summary>

The small triangle (2, 0), (4, 0), (2, 2): 2. On the left 6.

</details>

**2. Compute by hand.** The edge from (1, 1) to (4, 7), cut by `y = 3`.

<details class="answer">
<summary>Answer</summary>

The point (2, 3). `y` rises from 1 to 7 and reaches 3 after `t = 2/6 = 1/3` of the way; `x = 1 + 3/3`.

</details>

**3. Predict.** The line misses the polygon. What do the lists contain?

<details class="answer">
<summary>Answer</summary>

One the whole polygon, the other nothing. The area 0 comes out if the program can handle an empty list.

</details>

**4. True or false.** For a convex polygon, both parts are convex.

<details class="answer">
<summary>Answer</summary>

True. Each one is the intersection of two convex sets.

</details>

**5. Find the bug.** `out.push_back(p)` stands **after** the crossing in the loop.

<details class="answer">
<summary>Answer</summary>

Then the crossing on the edge from `p` to `q` comes before `p`. The order is wrong, and so is the area.

</details>

**6. What changes if.** the polygon is given clockwise?

<details class="answer">
<summary>Answer</summary>

The shoelace sum becomes negative, because each corner is visited in the other direction. The absolute value corrects this.

</details>

**7. Explain it back.** Why must the areas add up to the whole, and what is that good for?

<details class="answer">
<summary>Answer</summary>

The parts overlap only on the fence. As a test, it finds missing and doubled corners at once.

</details>

### Change one thing

A convex polygon is cut by **one** straight line through a given corner so that both parts have the same area. Predict an algorithm without binary search over the angle.

Prefix sums of the triangle areas in the fan around this corner. Find the triangle in which half of the whole area is exceeded. Within this triangle, the area grows evenly with the position on the opposite edge. So one division gives the point.

### Quick recap

- One walk, two lists, crossings into both.
- Decide signs in whole numbers, compute crossings with `double`.
- The two areas must add up to the whole.
- Halving: the area changes steadily, so use binary search.
- For polygons with dents, the area is right but the shape is not.
