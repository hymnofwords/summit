## The 60-second version

**Geometry II is about doing more than one orientation test well.** It combines the cross product from [[GEO-01]] with sorting, sweeping and segment trees.

- **Convex hull:** sort, then keep only left turns ([[GEO-02.01]]).
- **Closest pair:** remember only points that can still win ([[GEO-02.02]]).
- **Intersections:** sweep a line and count what is open ([[GEO-02.03]]).
- **Union of rectangles:** width times covered height ([[GEO-02.04]]).
- **Diameter and width:** two pointers turning around the hull ([[GEO-02.05]]).
- **Precision:** decide with integers ([[GEO-02.06]]).
- **Quadratics and circles:** never subtract nearly equal numbers ([[GEO-02.07]]).

## Use this when

**Many points** and a question about the outermost, nearest or farthest ones.

**Segments or rectangles with axis-parallel sides** and counts or areas with large coordinates.

**Constraints near** `10^5`**,** where comparing all pairs is too slow.

**Not this article:**
- A single area, orientation or intersection test: [[GEO-01]].
- Integer lattice counting: Pick's theorem, also in the first geometry article.
- Half-plane intersection, Voronoi diagrams and three dimensions: later geometry.

## When you're stuck on a problem like this

Work through these in order and stop at the first that gives a next step.

1. **Do only boundary points matter?** Take the hull first.
2. **Is it about near pairs?** Sweep and keep a small window.
3. **Are the shapes axis-parallel?** Turn x into time and use a tree over y.
4. **Is it a farthest or narrowest question?** Walk two pointers around the hull.
5. **Is there an angle?** Replace it by a half plane and a cross product.
6. **Is a root involved?** Decide existence with integers first.
7. **Are the limits tiny?** Then check all pairs and skip all of this.

## Cheat card

**Pick the tool.**

| You want | You use | Cost |
|---|---|---|
| Outline of points | monotone chain | n log n |
| Nearest two points | sweep with a set | n log n |
| Count axis crossings | sweep and Fenwick | n log n |
| Union area | sweep and segment tree | n log n |
| Farthest two points | hull and calipers | n log n |
| Sort by direction | half plane and cross | n log n |
| Where circles meet | chord from integers | constant |

**Numbers to remember.** With coordinates up to `10^9` a cross product or squared distance reaches `8·10^18`, just inside signed 64 bits. A double is exact for integers only up to about `9·10^15`. A segment tree over `k` gaps needs about `4k` nodes.

**Before you submit.** Are duplicate points removed where they matter? Is the orientation of the hull what the next step expects? Are events at equal x in the right order? Is any square root or division hiding inside a decision? Do all points on one line still work?

**The three most common bugs.** Collinear points on the hull treated inconsistently. The wrong order of events with equal coordinates. A tolerance where exact integer arithmetic was available.

**How to test geometry.** Random tests on a very small grid, with coordinates from −3 to 3, are far more effective than large random ones. In a tiny grid, collinear triples, repeated points, touching segments, shared edges and equal x coordinates happen in almost every test, and those are the cases that break geometric code. Write the brute force in the most direct way you can: every pair, every cell of the grid, every possible edge with all points checked against it. It may be cubic and that is fine for ten points. Then add one test with coordinates at the largest allowed size, to catch overflow, which small tests can never show.

**Reading a statement.** Look for three things before writing anything: whether touching counts, whether points may coincide, and whether everything can lie on one line. Each of them changes a `<` into `<=` somewhere. If the statement does not say, the sample tests often do, and if they do not either, assume the degenerate cases are present.

**What the pieces share.** Every algorithm here sorts something first and then makes a single forward pass: points by x for the hull and the closest pair, events by x for the two sweeps, directions by angle for calipers and ordering. When a new geometric problem appears, ask which order would make earlier decisions permanent. If popped hull points never return, discarded strip points are never needed again and the far pointer never backs up, the pass is linear and the sort is the whole cost.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded.

**Run your code locally.** Open `learn/work/GEO-02/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · The orchard fence

Given `n` points, print the number of vertices of their convex hull and then the vertices counter-clockwise, starting from the leftmost one (lowest among ties). No three printed vertices lie on one line (`n ≤ 2·10^5`, coordinates up to `10^9`).

The first line holds `n`, then one point per line.

**Sample input**

```input
5
0 0
4 0
4 4
0 4
2 2

```

**Sample output**

```output
4
0 0
4 0
4 4
0 4
```

<details class="spoiler">
<summary>Hint for 01</summary>

Sort, build the lower chain, then the upper chain.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
1
0 0

```

```output
1
0 0
```

**Test 2** — An edge case

```input
4
0 0
1 1
2 2
3 3

```

```output
2
0 0
3 3
```

**Test 3** — A small random case

```input
10
1 0
-1 -1
1 1
-1 1
0 1
0 -1
0 -2
0 2
-1 -1
-1 -1

```

```output
6
-1 -1
0 -2
1 0
1 1
0 2
-1 1
```

**Test 4** — A larger case

```input
7
0 0
2 0
4 0
4 4
0 4
0 2
1 1

```

```output
4
0 0
4 0
4 4
0 4
```

**Test 5** — Another large case

```input
11
-2 2
1 -4
5 3
7 6
5 6
0 -4
4 -3
-3 -7
-2 -1
-4 5
4 -1

```

```output
5
-4 5
-3 -7
4 -3
7 6
5 6
```

</details>

<details class="spoiler">
<summary>Task 02 · Too close on the screen</summary>

#### 02 · Too close on the screen

Given `n ≥ 2` points, print the smallest squared distance between two of them. Points may repeat.

The first line holds `n`, then the points.

**Sample input**

```input
4
0 0
3 4
4 0
5 1

```

**Sample output**

```output
2
```

<details class="spoiler">
<summary>Hint for 02</summary>

Sweep by x and keep a set ordered by y.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
2
7 7
7 7

```

```output
0
```

**Test 2** — An edge case

```input
4
0 0
0 10
0 3
0 7

```

```output
9
```

**Test 3** — A small random case

```input
37
7 6
3 -13
22 -13
8 15
-11 5
-23 -12
0 6
29 2
-21 1
13 20
10 20
-20 -18
-17 11
13 21
-3 -22
-4 2
0 6
-24 28
15 -18
7 -14
4 24
-9 20
21 23
22 12
4 0
-25 1
-21 0
-21 1
-25 -15
11 -25
4 -8
-17 29
28 20
10 -5
20 7
22 4
13 18

```

```output
0
```

**Test 4** — A larger case

```input
5
0 0
2 7
3 3
4 9
5 4

```

```output
5
```

**Test 5** — Another large case

```input
36
-3 -4
2 1
1 -3
1 1
-3 -1
1 5
0 -3
0 0
4 -1
-3 1
3 -5
4 1
-3 -3
4 5
1 -5
3 3
3 2
3 -4
-5 4
-1 1
1 2
4 3
2 1
-3 -2
-3 -3
0 5
-1 2
-5 -4
0 3
-3 3
-3 -2
-1 -4
-3 4
-2 -3
-1 -4
4 0

```

```output
0
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · Cable crossings</summary>

#### 03 · Cable crossings

There are `n` horizontal segments `y x1 x2` and `m` vertical segments `x y1 y2`, end points included. Count the pairs that share a point.

The first line holds `n m`, then the horizontal and then the vertical segments.

**Sample input**

```input
2 1
2 1 5
4 3 7
4 0 5

```

**Sample output**

```output
2
```

<details class="spoiler">
<summary>Hint for 03</summary>

Open, ask, close; a Fenwick tree over heights.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
1 1
0 0 0
0 0 0

```

```output
1
```

**Test 2** — An edge case

```input
1 1
0 0 3
3 -1 1

```

```output
1
```

**Test 3** — A small random case

```input
2 4
1 -3 0
2 -2 2
4 2 4
2 -4 0
2 -4 0
-1 -3 0

```

```output
0
```

**Test 4** — A larger case

```input
2 2
0 -5 5
0 -5 5
0 0 0
0 0 0

```

```output
4
```

**Test 5** — Another large case

```input
4 3
-3 -2 3
0 -3 1
4 3 4
-3 -3 -1
-2 1 3
1 -3 -1
4 3 4

```

```output
2
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · Posters on the wall</summary>

#### 04 · Posters on the wall

Given `n` rectangles `x1 y1 x2 y2`, print the area covered by at least one of them.

The first line holds `n`, then the rectangles.

**Sample input**

```input
2
0 0 4 2
2 1 6 3

```

**Sample output**

```output
14
```

<details class="spoiler">
<summary>Hint for 04</summary>

Sweep x with a segment tree over the y gaps.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A second small case

```input
1
0 0 0 0

```

```output
0
```

**Test 2** — An edge case

```input
2
0 0 2 2
0 0 2 2

```

```output
4
```

**Test 3** — A small random case

```input
8
0 -9 3 5
-3 -9 7 -3
-7 -7 3 2
-9 -3 9 -1
-2 -5 8 1
-9 -2 -5 5
-9 4 -1 7
-4 -1 7 4

```

```output
221
```

**Test 4** — A larger case

```input
3
0 0 10 10
2 2 3 3
5 -5 6 15

```

```output
110
```

**Test 5** — Another large case

```input
3
-3 -2 9 9
-9 6 5 9
1 -9 6 9

```

```output
185
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · The longest span</summary>

#### 05 · The longest span

Given `n` points, print the largest squared distance between two of them.

The first line holds `n`, then the points.

**Sample input**

```input
4
0 0
4 0
4 4
0 4

```

**Sample output**

```output
32
```

<details class="spoiler">
<summary>Hint for 05</summary>

Hull first, then move the far pointer around it.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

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
2
0 0
3 4

```

```output
25
```

**Test 3** — A small random case

```input
17
-2 19
-20 -8
20 13
16 -7
-19 -10
-1 -5
-8 6
-16 15
-9 -19
9 14
20 -5
9 -15
11 10
-7 -8
8 0
20 -4
7 -1

```

```output
2050
```

**Test 4** — A larger case

```input
5
0 0
10 0
5 1
5 -1
5 0

```

```output
100
```

**Test 5** — Another large case

```input
7
-2 12
6 -4
9 8
7 3
3 -6
14 -3
-8 -13

```

```output
730
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · Order by bearing</summary>

#### 06 · Order by bearing

Given `n` non-zero integer vectors, print them in order of angle from the positive x axis, counter-clockwise; vectors pointing the same way are ordered shorter first.

The first line holds `n`, then the vectors.

**Sample input**

```input
4
1 1
0 -1
-1 0
1 0

```

**Sample output**

```output
1 0
1 1
-1 0
0 -1
```

<details class="spoiler">
<summary>Hint for 06</summary>

Half plane first, then the cross product.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — A second small case

```input
1
0 5

```

```output
0 5
```

**Test 2** — An edge case

```input
4
2 2
1 1
3 3
-1 -1

```

```output
1 1
2 2
3 3
-1 -1
```

**Test 3** — A small random case

```input
14
1 -1
0 -1
-1 0
-1 0
-1 -1
0 -1
-1 0
0 -1
-1 0
-1 -1
-1 1
-1 0
1 -1
-1 1

```

```output
-1 1
-1 1
-1 0
-1 0
-1 0
-1 0
-1 0
-1 -1
-1 -1
0 -1
0 -1
0 -1
1 -1
1 -1
```

**Test 4** — A larger case

```input
6
1 0
-1 0
2 0
-2 0
0 1
0 -1

```

```output
1 0
2 0
0 1
-1 0
-2 0
0 -1
```

**Test 5** — Another large case

```input
4
2 0
-1 -2
-1 -1
2 0

```

```output
2 0
2 0
-1 -1
-1 -2
```

</details>

</details>

### Where to return if you get stuck

- Task 01: the two chains in [[GEO-02.01]].
- Task 02: the strip in [[GEO-02.02]].
- Task 03: event order in [[GEO-02.03]].
- Task 04: the cover count in [[GEO-02.04]].
- Task 05: the far pointer in [[GEO-02.05]].
- Task 06: half planes in [[GEO-02.06]].
