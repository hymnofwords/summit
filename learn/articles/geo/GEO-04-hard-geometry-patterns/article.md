## The 60-second version

**The harder half of contest geometry.** Basic tools decide one thing about one shape. These patterns answer many questions, or one question about a very large shape, fast. Almost all of them work by **putting things in the right order** and then keeping a small structure up to date.

- **Rotating calipers** walk a hull once for the diameter and the tightest box ([[GEO-04.01]]).
- **Half-plane intersection** keeps a deque in angle order, and a **sweep line** processes events ([[GEO-04.02]]).
- **Offline point location** is a sweep with an ordered set, and a disk problem is a sweep over angles ([[GEO-04.03]]).
- **Binary search** turns hard optimisation into an easy check, and finds extreme corners ([[GEO-04.04]]).
- **Exact predicates** decide in integers; **Delaunay** triangles have empty circles ([[GEO-04.05]]).
- **3D hull, k-d tree and the sphere** complete the tour ([[GEO-04.06]]).
- **Union of circles:** sweep along the visible arcs, and get the area covered `k` times too ([[GEO-04.07]]).

## Use this when

**The point set is large** and the question is about extremes: farthest, narrowest, tightest.

**Many linear constraints** in two variables must hold together.

**Many queries** ask which region, which segment or which point is nearest.

**The answer is a length or radius** that is easy to test and hard to compute.

**Not this article:**
- Single orientation, distance or polygon area: [[GEO-01]].
- Closest pair and segment intersection: [[GEO-02]].
- Clipping, Minkowski basics and smallest circle: [[GEO-03]].
- **Many circles overlap** and an area or a border length is asked ([[GEO-04.07]]).

## When you're stuck on a problem like this

Work through these in order and stop at the first that gives a next step.

1. **Do only hull points matter?** Build the hull and stop thinking about the inside.
2. **Is there an order** (by x, by angle, along the hull) in which the answer changes little at each step?
3. **Is the property monotone** in a length or a time? Binary search it.
4. **Can two shapes become one** through a Minkowski difference?
5. **Is there an optimal solution with something tight,** a point on a circle or a side on an edge? Enumerate those.
6. **Can all queries be read first?** Sort them into the sweep.
7. **Is any decision being made with a rounded number?** Rewrite it in integers.

## Cheat card

**Pick the tool.**

| You want | You use | Cost |
|---|---|---|
| Diameter, width, tight box | hull and calipers | n log n |
| Region of many constraints | sorted half-planes and a deque | n log n |
| Area of a union of rectangles | sweep and counting tree | n log n |
| Segment below many points | sweep and ordered set | (n + q) log n |
| Best disk placement | angle sweep per point | n² log n |
| Farthest corner in many directions | binary search on normals | log n per query |
| Nearest neighbour, many queries | k-d tree or Delaunay | about log n |
| 3D hull, small n | incremental faces | n² |

**Integer sizes.** A cross product multiplies two coordinate differences. A squared distance does the same. The circle test multiplies four, so it needs 128 bits. A triple product in space multiplies three.

**Before you submit.** Handle one point, two points and all points on a line. Fix the number of bisection steps. State what happens on equal angles and equal x. Keep squared distances. Print with enough digits.

**The three most common bugs.** Collinear corners left in a hull before calipers. A tie between an insertion and a query at the same x handled in the wrong order. A determinant that overflows 64 bits.

**How to test geometry.** Use tiny coordinate ranges. Large random coordinates almost never produce three points on a line, two equal points or two equal distances, and those are where programs fail. Against each fast method write the slow definition: all pairs for the diameter, all triples for circle tests, one clip per line for half-planes. Compare with a tolerance only for printed real numbers.

**Order of learning.** Take calipers first, since it needs only the hull. Then the two sweeps, which are used far beyond geometry. Treat Delaunay, the 3D hull and the sphere as recognition material: know what they answer and what they cost, and code them when a problem truly needs them.

**Reading a problem.** Underline the limits first. Two thousand points invite a square-times-log method; two hundred thousand demand sorting and a single pass. Then ask whether coordinates are integers, whether general position is promised, and how accurate the printed answer must be. Those three facts choose between exact and floating arithmetic before any algorithm is chosen, and they are cheaper to settle now than to debug later.

**After the article.** Pick one sweep and rewrite it from a blank file a few days later. The event order is the part that fades.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded.

**Run your code locally.** Open `learn/work/GEO-04/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · The two farthest beacons

Beacons stand at `n` points with integer coordinates. Print the **square** of the largest straight-line distance between two of them (0 if there is only one). `1 ≤ n ≤ 2·10^5`, `|x|, |y| ≤ 10^6`.

First line `n`, then `n` lines `x y`.

**Sample input**

```input
6
0 0
4 0
6 2
4 4
0 4
-2 2

```

**Sample output**

```output
64
```

<details class="spoiler">
<summary>Hint for 01</summary>

Only hull corners matter, and the far corner only moves forward.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
1
3 3

```

```output
0
```

**Test 2** — An edge case

```input
3
0 0
2 2
5 5

```

```output
50
```

**Test 3** — A small case

```input
4
0 0
3 0
3 3
0 3

```

```output
18
```

**Test 4** — A random case

```input
6
1 5
-5 -4
3 -4
0 4
-5 3
-2 -5

```

```output
117
```

**Test 5** — Another random case

```input
2
-1 -12
-7 -12

```

```output
36
```

</details>

<details class="spoiler">
<summary>Task 02 · Painted posters</summary>

#### 02 · Painted posters

A wall gets `n` rectangular posters with sides parallel to the axes, given by lower-left and upper-right corners. Print the area of wall that is covered. `1 ≤ n ≤ 10^5`, coordinates between 0 and `10^6`.

First line `n`, then `n` lines `x1 y1 x2 y2`.

**Sample input**

```input
2
0 0 2 2
1 1 3 3

```

**Sample output**

```output
7
```

<details class="spoiler">
<summary>Hint for 02</summary>

Sweep left to right and keep the covered height in a tree.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
1
3 3 3 3

```

```output
0
```

**Test 2** — An edge case

```input
2
0 0 2 2
2 0 4 2

```

```output
8
```

**Test 3** — A small case

```input
3
0 0 9 9
1 1 2 2
0 0 9 9

```

```output
81
```

**Test 4** — A random case

```input
7
0 9 1 12
10 10 10 16
0 3 0 11
2 4 8 6
8 1 12 9
10 2 11 5
5 1 13 2

```

```output
51
```

**Test 5** — Another random case

```input
1
9 3 16 11

```

```output
56
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · Which shelf catches it</summary>

#### 03 · Which shelf catches it

There are `n` shelves, straight segments that are not vertical and never touch each other. For each of `m` points (none on a shelf) print the number (from 0) of the shelf directly below it, or `-1`. `1 ≤ n, m ≤ 10^5`, `|x|, |y| ≤ 10^6`.

First line `n m`, then `n` lines `x1 y1 x2 y2` with `x1 < x2`, then `m` lines `x y`. Print `m` numbers on one line.

**Sample input**

```input
2 2
0 0 10 0
2 3 8 3
5 2
5 4

```

**Sample output**

```output
0 1
```

<details class="spoiler">
<summary>Hint for 03</summary>

Answer all points in one sweep, with the shelves in an ordered set.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
1 2
0 0 4 0
2 -1
5 1

```

```output
-1 -1
```

**Test 2** — An edge case

```input
1 1
0 0 4 4
2 1

```

```output
-1
```

**Test 3** — A small case

```input
4 8
5 7 9 14
4 3 7 5
11 12 12 2
3 1 9 4
8 15
14 10
11 14
4 2
1 13
2 10
2 15
6 1

```

```output
0 -1 2 3 -1 -1 -1 -1
```

**Test 4** — A random case

```input
6 2
9 12 12 8
9 7 11 5
4 7 13 1
9 10 13 7
4 11 6 14
5 2 9 1
7 1
3 9

```

```output
-1 -1
```

**Test 5** — Another random case

```input
2 7
3 6 6 14
1 2 13 7
7 12
8 8
14 4
13 13
13 8
11 13
5 12

```

```output
1 1 -1 1 1 1 0
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · The best floodlight</summary>

#### 04 · The best floodlight

A floodlight lights every point within distance `r` of where it stands, the edge included, and may stand anywhere. Print the largest number of the `n` points it can light. `1 ≤ n ≤ 2000`, `1 ≤ r ≤ 1000`, `|x|, |y| ≤ 1000`.

First line `r n`, then `n` lines `x y`.

**Sample input**

```input
1 4
1 0
-1 0
0 1
0 -1

```

**Sample output**

```output
4
```

<details class="spoiler">
<summary>Hint for 04</summary>

Some best position has a point exactly on the edge of the light.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A second small case

```input
1 2
0 0
2 0

```

```output
2
```

**Test 2** — An edge case

```input
5 3
1 1
1 1
1 1

```

```output
3
```

**Test 3** — A small case

```input
1 3
0 0
3 0
6 0

```

```output
1
```

**Test 4** — A random case

```input
2 3
-1 -1
-1 1
-1 -1

```

```output
3
```

**Test 5** — Another random case

```input
4 14
-3 -1
-1 -5
-3 1
3 0
4 4
0 -3
3 4
5 5
-5 2
5 3
1 1
1 1
-4 2
5 1

```

```output
8
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · The leading runner</summary>

#### 05 · The leading runner

There are `n` runners; runner `i` is at the point `(x, y)`. For each of `q` directions `(u, v)` print the largest value of `x·u + y·v`. `1 ≤ n, q ≤ 2·10^5`, all numbers at most `10^6` in size.

First `n`, then `n` lines `x y`, then `q`, then `q` lines `u v`. Print `q` numbers on one line.

**Sample input**

```input
4
0 0
2 0
2 2
0 2
4
1 0
0 1
-1 0
0 -1

```

**Sample output**

```output
2 2 0 0
```

<details class="spoiler">
<summary>Hint for 05</summary>

Edge normals of the hull are sorted by angle.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — A second small case

```input
1
3 4
2
1 1
-1 -1

```

```output
7 -7
```

**Test 2** — An edge case

```input
3
0 0
2 2
4 4
2
1 0
-1 0

```

```output
4 0
```

**Test 3** — A small case

```input
3
0 0
5 1
1 5
3
2 1
-1 -3
-2 3

```

```output
11 0 13
```

**Test 4** — A random case

```input
1
-1 3
2
-4 -5
-1 3

```

```output
-11 10
```

**Test 5** — Another random case

```input
1
2 -1
2
2 -5
-1 3

```

```output
9 -5
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · The wrapped parcel</summary>

#### 06 · The wrapped parcel

Film is stretched tight over `n` points in space, no four of them on one plane. Print six times the volume enclosed. `4 ≤ n ≤ 500`, `|x|, |y|, |z| ≤ 10^4`.

First line `n`, then `n` lines `x y z`.

**Sample input**

```input
4
0 0 0
1 0 0
0 1 0
0 0 1

```

**Sample output**

```output
1
```

<details class="spoiler">
<summary>Hint for 06</summary>

Add points one by one and replace the faces each one can see.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — A second small case

```input
5
0 0 0
2 0 0
0 2 0
0 0 2
5 5 5

```

```output
60
```

**Test 2** — An edge case

```input
5
0 0 0
4 0 0
0 4 0
0 0 4
1 1 1

```

```output
64
```

**Test 3** — A small case

```input
4
-10 -6 7
0 -8 8
-4 -1 7
-1 3 -9

```

```output
983
```

**Test 4** — A random case

```input
4
3 2 3
3 -3 -10
-8 -9 11
-2 11 -4

```

```output
2587
```

**Test 5** — Another random case

```input
7
10 -7 4
-12 -6 4
-1 -8 10
5 -12 12
4 -3 8
-10 10 -4
4 -1 -7

```

```output
6825
```

</details>

</details>

### Where to return if you get stuck

- Task 01: calipers in [[GEO-04.01]].
- Task 02: the sweep in [[GEO-04.02]].
- Task 03: point location in [[GEO-04.03]].
- Task 04: the angle sweep in [[GEO-04.03]].
- Task 05: extreme corners in [[GEO-04.04]].
- Task 06: the incremental hull in [[GEO-04.06]].
