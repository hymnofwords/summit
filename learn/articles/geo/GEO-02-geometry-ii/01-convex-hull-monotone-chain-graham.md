---
id: GEO-02.01
title: "Convex hull (monotone chain, Graham)"
level: L6
hard: false
prereqs: [DS-09]
cues: ["convex hull", "monotone chain", "Graham scan", "outer boundary of points", "rubber band around nails", "collinear points on the hull"]
---

> [!story] The fence around the orchard
> A farmer has a field with a few hundred young trees and one roll of expensive fencing. The fence must enclose every tree and use as little wire as possible.
>
> Walking the field, the farmer notices that the wire only ever touches the outermost trees, and that walking along the finished fence one always turns the same way. A tree where the walk would turn the other way is a tree the wire can skip.

The **convex hull** of a set of points is the smallest convex polygon that contains them all. It is the shape a rubber band takes when released around nails. Many geometric questions, such as the farthest pair, the smallest enclosing strip or the best point in some direction, only ever need the hull, which is often far smaller than the input.

### The picture: a band around nails

> [!picture] Always turn the same way
> Going counter-clockwise round the hull, every corner is a left turn.
>
> | In the orchard | In the program |
> |---|---|
> | a tree | a point with integer coordinates |
> | the wire | the hull edges |
> | a corner post | a hull vertex |
> | a wrong turn | cross product zero or negative |
> | pulling the wire tight | popping from a stack |

![Keep a stack of corners and remove the last one while it fails to turn left.](img/hull.svg)

### The idea in plain words

Sort the points from left to right. Build the bottom of the fence by adding points one at a time, and each time the newest three points do not make a left turn, throw away the middle one. Then do the same from right to left to build the top. Gluing the two chains gives the whole hull.

The only geometric test needed is the **cross product**, which is positive for a left turn, negative for a right turn and zero when the three points lie on one line. With integer coordinates it is computed exactly, so there is no rounding anywhere in this algorithm.

### A tiny example by hand

Points `(0,0)`, `(1,1)`, `(2,0)`, `(3,2)`, `(4,0)`, already sorted. Build the lower chain only.

> [!pause] Before the table: predict
> Which of the points `(1,1)` and `(3,2)` survive on the lower chain?

> [!pause] Predict the stack work
> With `n` points, can the inner loop pop more than `n` times in total during one chain?

<details class="answer">
<summary>Then check</summary>

No. Each point is pushed once per chain, so it can be popped at most once. The total work of the loop is linear even though a single step may pop many points.

</details>

{{trace: GEO-02/hull.trace.md}}

Neither. Both lie above the straight line along the bottom, so each is popped when a later point shows that the chain turned the wrong way at it. The point `(2,0)` lies on the line from `(0,0)` to `(4,0)`, so it is popped too.

### The precise version

Sort by `x`, then by `y`, and remove duplicates. If fewer than three distinct points remain, return them. Lower chain: for each point in order, while the chain has at least two points and the last two together with the new one do not turn strictly left, pop; then push. Upper chain: walk the points in reverse order with the same loop, but never pop into the lower chain, which the variable `lower` protects. The starting point is pushed a second time at the end and must be removed.

The result lists the vertices **counter-clockwise**, starting at the leftmost point (lowest among ties), with no three consecutive vertices on one line.

{{code: GEO-02/hull.teach.cpp region=solve}}

Rules to remember:

1. **Remove duplicate points first,** or the chain may keep a zero-length edge.
2. **Pop on** `<= 0` to drop collinear points; pop on `< 0` to keep them.
3. **Protect the lower chain** while building the upper one.
4. **Drop the repeated start** at the end.

### Why it works

**In one breath.** A chain that only turns left is convex, and a point that gets popped lies on or above a straight segment between two other points, so it cannot be a corner.

**In more detail.** Consider the lower chain. The invariant is: after processing a point, the stack is the lower boundary of the hull of the points seen so far. When a new point `p` arrives, it is the rightmost so far, so it belongs to the new boundary. Suppose the last two stack points `a`, `b` and `p` make no left turn. Then `b` lies on or above the segment from `a` to `p`, and `a` is left of `b` while `p` is right of it, so `b` cannot be a strict corner of the lower boundary and is removed for good. When the loop stops, the last turn is left. The earlier turns were already left, so the whole chain is convex and lies below every point seen. The upper chain is the same argument turned upside down. Both chains share their end points, and their union is the hull.

**Check on the tiny example.** For the tiny example the lower chain ends as `(0,0)`, `(4,0)`. ✓

### What it costs

Sorting costs `O(n log n)`; both chains together cost `O(n)`. Memory is `O(n)`.

The cross product multiplies two coordinate differences. With coordinates up to `10^9` in absolute value, a difference is at most `2·10^9` and a product `4·10^18`; the two products are then subtracted, giving at most `8·10^18` in absolute value. That is just inside the signed 64-bit limit of about `9.2·10^18`, so coordinates up to `10^9` are safe with `long long`. Anything larger needs `__int128`.

### Example problem E1: the fence itself

> **Problem.** Given `n` points with integer coordinates, print the number of hull vertices and then the vertices counter-clockwise from the leftmost-lowest one.
>
> Limits: `n ≤ 12` in the tests; `2·10^5` in contests.
>
> Example: four corners and one inner point give the four corners.

**Plan.** Sort, build the lower chain, build the upper chain, remove the repeated start.

**Testing.** The brute force calls a directed edge a hull edge when no point is to its right and every point on its line lies between its ends, then follows the edges. Both the chain method and the Graham scan were compared with it, with many duplicate and collinear points.

**Contest version.**

{{code: GEO-02/hull.contest.cpp region=snippet}}

### The Graham scan

The older method picks one point certain to be a corner, the leftmost-lowest, and sorts all other points by angle around it. It then makes one pass with the same stack rule. The angle sort needs no trigonometry: `a` comes before `b` when the cross product from the start to `a` to `b` is positive, and on equal angles the nearer point comes first.

{{code: GEO-02/graham.teach.cpp region=solve}}

The last few points in angle order may lie on the line back to the start; the final loop removes them. The scan is as fast as the chain method, but has more places to go wrong: ties in angle, and the closing edge. Prefer the monotone chain unless you already need the points sorted by angle.

### Keeping collinear points

Some problems ask for every point **on** the boundary, for example to count trees touched by the fence. Change `<= 0` to `< 0`. Then handle one special case: if all points lie on one line, the lower and upper chains both contain every point, so the output lists interior points twice. Test for that case first and return the sorted points.

### What the hull is good for

**Largest value of** `a·x + b·y` **over the points:** the maximum is always at a hull vertex, and for many directions one can binary search along the hull. **Farthest pair:** two hull vertices, found with rotating calipers in the fifth section. **Area of the hull:** the shoelace formula from [[GEO-01]]. **Is a point inside all of them:** a binary search over triangles fanned from the first vertex, `O(log h)` per query.

### Worked example: both chains

Points `(0,0)`, `(0,3)`, `(1,1)`, `(2,4)`, `(3,0)`, `(3,3)`, sorted by `x` then `y`. Lower chain: push `(0,0)`, `(0,3)`; then `(1,1)` makes `(0,3)` a right turn, so pop it and push `(1,1)`. Point `(2,4)` turns left, push. Point `(3,0)` pops `(2,4)` and then `(1,1)`, leaving `(0,0)`, `(3,0)`. Point `(3,3)` turns left, push: the lower chain is `(0,0)`, `(3,0)`, `(3,3)`. Upper chain, going back: from `(3,3)` take `(3,0)`, which is popped by the next step; `(2,4)` is kept, `(1,1)` is popped when `(0,3)` arrives, and `(0,3)` is kept. The final point `(0,0)` closes the loop and is removed. The hull is `(0,0)`, `(3,0)`, `(3,3)`, `(2,4)`, `(0,3)`.

### When the hull is small and when it is not

For points chosen at random in a square, the hull has only a few dozen vertices even when there are a million points, so later steps that loop over the hull are very cheap. For points on a circle every point is a vertex. Do not rely on a small hull unless the statement says the points are random.

### Where the picture breaks

> [!picture] Where the fence differs
> A real wire has no exact collinearity.
>
> | The picture says | What to remember |
> |---|---|
> | the wire touches a tree or not | a point exactly on an edge needs a stated rule |
> | the fence exists at once | it is built in two halves |
> | any starting tree will do | the start must be an extreme point |
> | two trees in one hole | duplicates must be removed |

### Mistakes and misconceptions

> [!watch] Keeping equal points
> The input contains (1, 1) three times. The cross product with two equal points is 0, and the chain contains the point several times. If all are equal, the hull has two corners instead of one. Sort, and remove repeats with `unique`.

> [!watch] Testing the turn with decimals
> Three points lie exactly on a line. In `double` the cross product may be `1e-10` instead of 0, and the middle point stays in the hull. With whole-number coordinates compute in `long long`: then 0 is really 0.

> [!watch] Letting the second chain eat the first
> In the second pass you test `size() >= 2` as in the first. If many points are removed, points of the lower chain go as well. Note the size after the first pass, and never go below it.

> [!watch] Printing the first corner twice
> The upper chain ends where the lower one began. The hull of a square then has five entries. The area stays right, because the extra edge has length 0, but "number of corners" is wrong, and calipers meet an edge without a direction. Remove the last point of each chain before joining them.

> [!watch] Overflow in the cross product
> Coordinates near 10^18 or even 10^10 overflow 64-bit products. Use a 128-bit type.

> [!watch] Assuming three corners
> All points lie on a line, and the hull has two corners. `h[2]` then reads outside, and the area formula has nothing to add. Treat hulls with 1 and 2 points separately, in every program that goes on with the hull.

> [!watch] Mixing up the direction of travel
> Two square hulls, one clockwise and one counter-clockwise, look the same when printed as a set. But "inside means left of every edge" says for the clockwise one that no point is inside. Decide on counter-clockwise, and check it: the signed area must be positive.

### Check yourself

**1. Predict.** Hull size of `(0,0), (1,0), (2,0), (3,0)`.

<details class="answer">
<summary>One line</summary>

Two vertices: the two ends. The interior points are collinear and are popped.

</details>

**2. True or false.** The point with the largest `x + y` is always a hull vertex.

<details class="answer">
<summary>Extreme</summary>

True, if it is unique. With ties, the extreme set is an edge and at least its ends are vertices.

</details>

**3. Find the bug.** `while (h.size() > 2 && cross(...) <= 0)` in the lower chain.

<details class="answer">
<summary>Boundary</summary>

With exactly two points on the stack no test is made, so a collinear or wrong second point stays. The condition is `> 1`.

</details>

**4. What changes if....** you need the hull clockwise?

<details class="answer">
<summary>Reverse</summary>

Reverse the list, but keep the first corner in front. Or remove corners at `>= 0` instead of `<= 0`; then the walk turns to the other side.

</details>

**5. Compute by hand.** Cross product from `(0,0)` to `(2,1)` to `(1,2)`.

<details class="answer">
<summary>Determinant</summary>

2·2 − 1·1 = 3, a left turn.

</details>

**6. Explain it back.** Why is popping final?

<details class="answer">
<summary>Geometry</summary>

The popped point lies on or above a segment between two input points, so it is never a corner of the lower boundary.

</details>

**7. Cost.** Points already sorted: what remains?

<details class="answer">
<summary>Linear</summary>

`O(n)` for the two chains, because each point is pushed once and removed at most once. Only the sorting costs `n log n`.

</details>

### Change one thing

Points arrive one at a time and you must report the hull area after each. Predict what breaks. Sorting cannot be redone each time; instead keep the upper and lower chains in two ordered sets keyed by `x`, and on insertion remove neighbours that stop turning the right way. Each point is removed at most once, so the total is still `O(n log n)`.

### Variants and extensions

- **Graham's scan.** Sort by angle around the lowest point and keep only left turns ([[GEO-03.06]]).
- **Gift wrapping** in `O(nh)`, simple when the hull is tiny.
- **Points that arrive one by one.** Keep the upper and lower hull in two ordered sets. A new point removes the neighbours it covers.
- **Largest value of a linear function.** The best point for a direction always lies on the hull, and it can be found by binary search ([[DP-08.02]]).
- **Minkowski sum** of two convex polygons by merging edges.

### What to practise next

- Run both chains by hand on eight points of your own.
- Code the chain method and compare with the brute edge test.
- Continue with the closest pair.

### Quick recap

- Sort, then two chains.
- Pop while not turning left.
- Integers only.
- `O(n log n)`, dominated by sorting.
