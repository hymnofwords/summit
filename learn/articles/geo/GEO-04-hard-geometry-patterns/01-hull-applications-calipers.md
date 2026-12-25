---
id: GEO-04.01
title: "Hull applications and calipers"
level: L8
hard: true
prereqs: [ALG-04]
cues: ["rotating calipers", "diameter of a point set", "antipodal pairs", "minimum area rectangle", "width of a polygon", "farthest pair"]
---

> [!story] The carpenter and the jaws
> A carpenter has to crate an oddly shaped piece of driftwood. They close the two flat jaws of a large sliding gauge on it and read the distance. Then they roll the wood a little and read again. One full roll gives every width the wood has: the largest, the smallest, and the angle at which a crate would be tightest.
>
> The carpenter never compares every knot on the wood with every other knot. Only the places that touch a jaw matter, and as the wood rolls, the touching places move steadily around it. They never jump back.

**Rotating calipers** is that roll, done on a convex hull. After the hull is built, it answers questions about the widest, narrowest and tightest shapes around a point set in **linear time**.

### The picture: two parallel jaws

> [!picture] Two parallel jaws
> One jaw lies on an edge, the other touches the farthest corner. Turn to the next edge and the far corner moves forward.
>
> | In the workshop | In the program |
> |---|---|
> | the driftwood | the convex hull |
> | a flat jaw lying on the wood | a hull edge |
> | the jaw on the other side | the farthest corner from that edge |
> | rolling the wood | moving to the next edge |
> | the touching point creeps along | a pointer that only advances |

![Two parallel jaws turning around a hull](img/calipers.svg)

### The idea in plain words

Only hull corners can be extreme in any direction, so throw the interior points away first. Then walk the edges in order. For each edge, keep a second pointer on the corner farthest from the line of that edge. As the edge turns counter-clockwise, that farthest corner also moves counter-clockwise, so the second pointer goes around the polygon once in total.

### A tiny example by hand

Take the hexagon with corners `(0,0), (4,0), (6,2), (4,4), (0,4), (-2,2)`. The longest distance between two corners is the one we want.

> [!pause] Before the table: predict
> Which pair of corners is farthest apart, and how large is the squared distance?

> [!pause] Predict first: inside points
> If a thousand more points are added inside the hexagon, does the answer change? Does the running time of the walk change?

<details class="answer">
<summary>Then check</summary>

Neither changes. The hull is the same hexagon. Only building the hull costs more, since it must look at all points once.

</details>

{{trace: GEO-04/calipers.trace.md}}

The pair `(-2,2)` and `(6,2)`: squared distance 64. The table shows the pointer passing it twice, once from each end.

### The precise version

Let `h[0..n-1]` be the hull counter-clockwise with no three corners on a line. For edge `i` from `h[i]` to `h[i+1]`, the height of corner `j` above the edge is `cross(h[i+1] - h[i], h[j] - h[i])`. Along the boundary this height rises to a maximum and then falls. So from the previous `j`, step forward while the next corner is strictly higher, which is the test `cross(edge i, edge j) > 0`. The pairs `(h[i], h[j])` and `(h[i+1], h[j])` found this way include every **antipodal pair**, and the diameter is one of them.

{{code: GEO-04/calipers.teach.cpp region=solve}}

Rules to remember:

1. **Build the hull first**, with collinear corners removed.
2. **Handle one and two hull points** before the loop.
3. **Advance the far pointer with a strict test**, so equal heights cannot loop forever.
4. **Keep squared distances in integers.**

### Why it works

**In one breath.** The farthest pair must be two corners that can both be touched by parallel lines, and walking the edges visits all such pairs.

**In more detail.** Take a farthest pair `a, b`. Draw the two lines through `a` and `b` at right angles to the segment `ab`. No point can lie outside these lines, or it would be farther from the other end than `a` is from `b`. So `a` and `b` are touched by parallel supporting lines. Now turn both lines together, keeping them supporting, until one of them lies flat on a hull edge. At that moment one of `a, b` is an end of the edge and the other is the farthest corner from it. That is exactly a pair the walk checks. The pointer moves only forward because the outward normal of the edges turns monotonically, and the farthest corner in the opposite direction turns with it.

**Check on the tiny example.** For the edge from `(4,0)` to `(6,2)` the farthest corner is `(0,4)`, at the far end of the opposite side, and the walk reaches it by advancing from the previous far corner. ✓

### What it costs

Hull `O(n log n)`, the walk `O(h)`, where `h` is the number of corners. The far pointer makes less than `2h` steps in total.

| points | all pairs | hull and calipers |
|:---|:---|:---|
| 1,000 | 500,000 | about 10,000 |
| 100,000 | 5·10^9 | about 1.7·10^6 |

### Example problem E1: the two most distant villages

> **Problem.** Given village coordinates, print the largest squared straight-line distance between two of them.
>
> Limits: `n ≤ 12` in the tests, `2·10^5` in real problems; coordinates up to `10^9` need 128-bit or careful 64-bit products.
>
> Example: one village gives 0, and all villages on a line give the distance of the two ends.

**Plan.** Hull, then walk antipodal pairs.

**Testing.** Compared with checking every pair on random clouds full of repeats and straight lines.

**Contest version.**

{{code: GEO-04/calipers.contest.cpp region=snippet}}

### Second tool: the tightest rectangle

The smallest rectangle, at any angle, that holds all the points has one side lying on a hull edge. So try each edge as the floor. Three pointers then give the rest of the box: the farthest corner **along** the edge, the farthest corner **above** it, and the farthest corner **backwards**. Each pointer only advances, so the whole sweep is still linear.

{{code: GEO-04/rectangle.teach.cpp region=solve}}

The width is measured with the dot product along the edge and the height with the cross product across it. Both are in units of the edge length, so their product is divided by the squared length once and no square root is needed until printing.

Why does one side lie on an edge? Fix a rectangle that touches the hull at one corner per side. Turn it by a small angle and write its area as a function of the angle. Between events where a side meets an edge, the function is concave, so its minimum is at one of the events. That is a proof you can reuse: **an optimum of a concave piece sits at its ends**.

### The family of questions

The same walk answers several different problems, and it helps to see them as one.

- **Width.** The narrowest slab holding the points is the minimum over edges of the height of the far corner. Divide by the edge length.
- **Minimum perimeter rectangle.** The same three pointers, adding instead of multiplying.
- **Distance between two convex polygons.** Put one jaw on each polygon and turn them in opposite senses, or use the difference polygon of the fourth lesson.
- **Largest triangle with corners among the points.** Fix one corner, walk the second, and advance the third while the area grows. This is `O(h²)` in total.
- **Common tangents and the merge step** of some hull algorithms use the same "advance while it improves" motion.

### When the hull is the whole input

All points on a circle give `h = n`, which is the worst case for the walk and still linear. Random points in a square give a hull of only a few dozen corners even for a million points, so the walk costs almost nothing and the sort dominates.

### A dynamic hull

If points arrive one at a time and the diameter is asked after each, the linear walk is too slow to repeat. Note that the diameter only grows: it can be updated by comparing the new point with the hull corners farthest from it, found by binary search as in the fourth lesson, on a hull kept in two balanced sets.

### Precision notes

The diameter stays in integers throughout: coordinates up to `10^9` give squared distances near `8·10^18`, which still fits in signed 64 bits, and cross products of differences do too. Above that, switch to 128-bit. The rectangle divides at the end, so compare candidates as doubles only after computing the exact dot and cross products.

### Testing

Test with all points equal, two distinct points, three on a line, a square (many equal antipodal pairs), and a random cloud with coordinates in a tiny range so that collinear runs are common. A hull that keeps collinear corners makes the far pointer stall on a flat stretch, and only such inputs reveal it.

### Where the picture breaks

> [!picture] Where the jaws differ from the program
> A real gauge turns smoothly; the program jumps from edge to edge.
>
> | The picture says | What to remember |
> |---|---|
> | the wood rolls continuously | only edge directions need checking |
> | jaws touch knots inside dents | the hull fills every dent |
> | any piece of wood can be rolled | the input must be made convex first |
> | one reading per angle | each step checks two corner pairs |

### Mistakes and misconceptions

> [!watch] Collinear corners left in the hull
> Take the corners `(0,2), (1,1), (2,0), (4,3)`, where the first three lie on one line. For the first edge, the next corner has height 0 as well, so the pointer does not move on. The program prints 13, but the largest squared distance is 17. Remove collinear corners when you build the hull.

> [!watch] Advancing the pointer on equal heights
> Take only two villages, (0,0) and (3,4). The hull is flat, so every corner has the height 0 above every edge. With `>=` the pointer sees "equal, go on" again and again, and the program never ends. Use `> 0`, and treat hulls with fewer than three corners on their own.

> [!watch] Forgetting hulls with one or two corners
> If all villages lie on the same spot, the hull has one corner and its "edge" has length 0. The width then divides 0 by 0 and prints `nan`. With two corners there is no polygon to roll. Return 0 for one corner and the single distance for two.

> [!watch] Pairing the far corner with the wrong end of the edge
> Walk around the hull (0,2), (1,2), (2,4), (1,4) and test only the **end** of each edge. The best you find is 5, but (0,2) and (2,4) have the squared distance 8. The pointer has already moved on when their turn comes. The start of the edge is enough for the diameter; testing both ends costs nothing and is safe.

> [!watch] Squaring distances in `int`
> Two villages at (0,0) and (100000, 100000) have the squared distance 2·10^10, about ten times the limit of `int`. The result wraps and a nearer pair may win. With `long long`, coordinates up to 10^9 in size still fit: 8·10^18.

> [!watch] Rolling along unsorted points
> You may think that the hull corners are enough, in any order. But the pointer goes forward only because the edges turn steadily in one direction. In a random order the heights go up and down, the pointer stops at the first dip, and pairs are missed. Keep the counter-clockwise order of the hull.

> [!watch] Using it for the closest pair
> For the points (0,0), (10,0), (5,8), (5,2), (5,3), the closest two are (5,2) and (5,3), deep inside. The hull has thrown them away. Farthest pairs sit on the hull, closest ones need not. Use the sweep or divide and conquer for them.

> [!watch] Starting the far pointer on the first edge itself
> With `j = i` the first test compares the edge with itself. The cross product is 0, so the pointer does not move. For the hull (2,1), (3,0), (5,1), (4,3) the result is then 9 instead of 10. Start one corner ahead, with `j = 1`.

### Check yourself

**1. Predict.** Diameter squared of the unit square.

<details class="answer">
<summary>Diagonal</summary>

2. The diagonal goes one step right and one up: `1² + 1²`.

</details>

**2. True or false.** The farthest pair of points is always two hull corners.

<details class="answer">
<summary>Convexity</summary>

True: distance from a fixed point is maximised at a corner.

</details>

**3. Find the bug.** The far pointer is reset to the next corner for every edge.

<details class="answer">
<summary>Cost</summary>

The answers stay right, but each edge walks round the whole hull again, so the time is `O(h²)`. Keep the pointer between edges, because it only moves forwards.

</details>

**4. What changes if....** the hull has collinear points kept?

<details class="answer">
<summary>Ties</summary>

Several corners can have the same height, and the pointer may stop at the first one. Use a test that goes on at equal height, or remove these points.

</details>

**5. Compute by hand.** Width of the square of side 3.

<details class="answer">
<summary>Parallel sides</summary>

3. Every pair of parallel supporting lines is at least one side apart, and two opposite sides reach that.

</details>

**6. Explain it back.** Why does the far pointer never go back?

<details class="answer">
<summary>Turning normals</summary>

Edge directions turn one way, so the opposite extreme does too.

</details>

**7. Which tool.** Largest distance between two of `10^5` points?

<details class="answer">
<summary>Hull</summary>

Hull and calipers. Comparing all pairs would take 5·10^9 steps; the hull needs a sort, and the walk is linear.

</details>

### From statement to method

**A problem to read.** "A company places relay towers at given coordinates. Two teams must be stationed at towers so that they are as far apart as possible, and later a single straight corridor of the smallest width must contain every tower. Report both numbers." Nothing in the story says convex hull, so translate it first.

**As far apart as possible** between chosen input points is the diameter. **A corridor containing everything** is a slab between two parallel lines, and its smallest width is the width of the set. Both are extreme questions: they care only about points that can touch a line with all others on one side. That is the signal for a hull, and the pair of parallel lines is the signal for calipers.

**Check the limits.** With a few thousand towers, all pairs solve the first part in milliseconds, and the width can be found by testing every hull edge against every point. With two hundred thousand, both must be linear after sorting. Decide this before writing, because the simple version is much harder to get wrong.

**Check the output form.** A squared distance can be printed exactly. A width is a height over an edge, `cross / length`, and needs a square root. Keep the best candidate as the pair of numbers and compare two candidates by cross-multiplying squares in 128 bits, or accept a double if the required precision is `1e-6` and coordinates are moderate.

**A walk on paper.** Draw the hexagon of the tiny example. Put one finger on the edge from `(0,0)` to `(4,0)` and another on the top corner. Now move the first finger to the next edge, and move the second only while the height above the new edge grows. You will feel why the second finger never needs to go back: the direction "away from the edge" rotates the same way the edges do. Doing this once by hand removes most doubts about the loop condition.

**Where people lose points.** The inner loop is short and looks harmless, so errors hide in the setup: a hull built clockwise, duplicated first and last corners, or a hull that keeps three corners on a line. Print the hull for a tiny square with midpoints on its sides and confirm it has four corners before testing anything else.

### Change one thing

Ask for the farthest pair under Manhattan distance instead. Predict the method. No hull walk is needed: the answer is the larger spread of `x+y` or of `x-y`, found by one pass.

### Variants and extensions

- **Width.** The smallest distance between two parallel lines that hold the polygon. One of them lies on an edge ([[GEO-02.05]]).
- **Smallest rectangle.** Area and perimeter can have different winners, but for both one side lies on a hull edge.
- **Largest triangle.** Its corners are hull corners. With a fixed first corner, the third only moves forward while the second does.
- **Two convex shapes.** The shortest distance runs between two corners or from a corner to an edge.

### What to practise next

- Walk the hexagon by hand.
- Code the diameter, then add the width.
- Continue with half-plane intersection.

### Quick recap

- Hull first.
- Pointers only advance.
- Antipodal pairs hold the diameter.
- One side of the best box lies on an edge.
