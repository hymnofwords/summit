## The 60-second version

With cross products, hulls and polygons in your hands ([[GEO-01]], [[GEO-02]]), this topic adds the tools of the second row. They fall into three families.

**Convex shapes and straight cuts**

- What do many conditions leave? [[GEO-03.01]]
- Is a point inside, in `O(log n)`? [[GEO-03.02]]
- Add two shapes, or test whether they touch: [[GEO-03.03]]
- Divide a polygon by a line: [[GEO-03.07]]

**Circles**

- Where do lines and circles meet? [[GEO-03.04]]
- The smallest circle around points: [[GEO-03.05]]

**Order and space**

- Sorting by direction without angles: [[GEO-03.06]]
- The first steps in three dimensions: [[GEO-03.08]]

The common thread: **decide with whole numbers, compute with floating-point numbers.** A decision such as "left or right", "touches or not" should come from an exact sign. Rounding is allowed only for the output.

- Areas and volumes without a formula: [[GEO-03.09]]

- When any three conditions agree, all agree: [[GEO-03.10]]

## Use this when

- **A shape is convex** and there are many questions about it.
- **Conditions are linear** in two unknowns, even if the problem does not mention geometry.
- **Distances are fixed:** circles.
- **"Seen from a point"** or "in the order of the directions": sort by angle.
- **Four points in space** and a question about sides, planes or volumes.
- **An area or volume has no formula**, and an error of `10^-6` is allowed ([[GEO-03.09]]).
- **One point or line must suit all of many convex conditions** ([[GEO-03.10]]).

**Not this article:**

- Area, point in any polygon, segments: [[GEO-01]].
- Hull, closest pair, sweep line, precision: [[GEO-02]].
- Voronoi diagrams, hulls in space, point location at scale: [[GEO-04]].

## When you're stuck on a problem like this

1. **Draw it.** A sketch with 4 or 5 points, not in special positions. Then a second one with the nastiest case: three points on a line, contact, equal points.
2. **Can the shape be replaced by its hull?** For farthest points, coverings and separating lines, inner points do not matter.
3. **What is an optimal solution held by?** Push or turn it until it touches something. Then it is fixed by two or three points. That gives finitely many candidates.
4. **Fix one thing.** One point, one direction or one radius. What remains is often a problem on a line or on a circle of angles.
5. **Is something monotonic or convex?** Then binary or ternary search ([[SRC-05]]).
6. **Turn unknowns into coordinates.** Two free numbers with linear conditions are a half-plane problem.
7. **Look at the limits of the coordinates.** Up to 10^9: cross products fit in 64 bits. Volumes in space: up to about 5·10^5.

## Cheat card

| Question | Tool | Cost |
|---|---|---|
| region of `m` half-planes | cut a box | `O(m²)` |
| the same for large `m` | sort by angle, deque | `O(m log m)` |
| point in a convex polygon | fan and binary search | `O(log n)` |
| sum of two convex polygons | merge the edges | `O(n + m)` |
| do two convex shapes touch? | `A + (−B)` and the origin | `O(n + m)` |
| circle and line | foot, then half the chord | `O(1)` |
| two circles | subtract, then circle and line | `O(1)` |
| smallest circle around points | random order, three loops | `O(n)` expected |
| order by direction | half, then cross product | `O(n log n)` |
| cut a polygon | one walk, two lists | `O(n)` |
| volume, side of a plane | `(u × v)·w` | `O(1)` |

**The formulas**

| Quantity | Formula |
|---|---|
| crossing on an edge | `t = sp/(sp − sq)` |
| foot on `ax + by = c` | `(ac, bc)/(a² + b²)` |
| length of a tangent | `√(d² − r²)` |
| triangle | `F = √(s(s−a)(s−b)(s−c))`, `R = abc/(4F)`, `r = F/s` |
| polygon plus circle | `F + U·r + π·r²` |
| distance from a plane | `|n·(d − a)|/|n|` |
| polyhedron | `V − E + F = 2` |

**The mistakes that cost the most time**

1. Clockwise and counter-clockwise order mixed up. Compute the signed area at the start.
2. Three corners on a line, points given twice, circles inside each other.
3. A tolerance where a whole number would decide exactly.
4. `sqrt` or `acos` of a value that is slightly outside the allowed range.
5. Overflow in products of differences.

**How the sections build on each other.** Read [[GEO-03.06]] first: the order of directions is used in half-planes and Minkowski sums. Then [[GEO-03.07]] and [[GEO-03.01]], which share the same cutting step. The sections about circles and about space stand on their own.

**Before you submit.** Test one configuration with contact and one in which everything lies on a line. Then turn the whole input by 90°, that is, replace `(x, y)` by `(−y, x)`. Areas, radii and numbers must stay the same. This test costs two lines and finds many wrong signs.

**An example of the whole process.** "Choose a point inside a convex polygon so that its smallest distance to the sides is as large as possible." Push: the best circle touches at least three sides. So trying all triples would be possible, but slow. Fix one thing: the radius `r`. Then the allowed centres are those at a distance of at least `r` from each side, and that is an intersection of half-planes. Monotonic: a larger `r` leaves less. So use binary search over `r` and cut in each step. For `n = 100` and 50 steps that is about `5·10^5` operations. No formula for circles was needed.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded.

**Run your code locally.** Open `learn/work/GEO-03/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Crumbs on the cake

Build the convex hull of `n` points and say for each of `q` points whether it is inside or on it.

The first line holds `n`, then the points, then `q` and the query points.

**Sample input**

```input
4
0 0
2 0
2 2
0 2
4
1 1
3 1
0 0
2 1

```

**Sample output**

```output
YES
NO
YES
YES
```

<details class="spoiler">
<summary>Hint for 01</summary>

Fan from one corner and binary search.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
3
0 0
4 0
0 4
3
-1 0
2 2
3 2

```

```output
NO
YES
NO
```

**Test 2** — An edge case

```input
5
0 0
4 0
4 4
0 4
2 2
4
-1 -1
4 2
5 2
0 5

```

```output
NO
YES
NO
NO
```

**Test 3** — A small random case

```input
5
2 -1
1 0
2 0
2 -1
2 0
7
-3 -1
0 -1
-1 3
-3 3
-1 -1
-3 1
1 -2

```

```output
NO
NO
NO
NO
NO
NO
NO
```

**Test 4** — A larger case

```input
6
1 0
3 0
4 2
3 4
1 4
0 2
3
2 2
0 0
4 4

```

```output
YES
NO
NO
```

**Test 5** — Another large case

```input
5
2 1
1 -2
-2 1
-2 -2
2 1
4
3 3
0 0
2 -1
1 1

```

```output
NO
YES
NO
YES
```

</details>

<details class="spoiler">
<summary>Task 02 · The lighthouse</summary>

#### 02 · The lighthouse

Sort non-zero integer points counter-clockwise from the positive x-axis; on the same ray, nearer first.

The first line holds `n`, then the points.

**Sample input**

```input
4
0 -1
-1 0
0 1
1 0

```

**Sample output**

```output
1 0
0 1
-1 0
0 -1
```

<details class="spoiler">
<summary>Hint for 02</summary>

Compare halves, then the cross product.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
3
2 2
1 1
3 3

```

```output
1 1
2 2
3 3
```

**Test 2** — An edge case

```input
2
-1 0
1 0

```

```output
1 0
-1 0
```

**Test 3** — A small random case

```input
6
-1 4
-3 -1
2 -1
-2 -2
3 -3
4 3

```

```output
4 3
-1 4
-3 -1
-2 -2
3 -3
2 -1
```

**Test 4** — A larger case

```input
4
-1 0
-1 -1
1 -1
-2 0

```

```output
-1 0
-2 0
-1 -1
1 -1
```

**Test 5** — Another large case

```input
4
3 -3
4 3
4 3
1 2

```

```output
4 3
4 3
1 2
3 -3
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · Flat or not</summary>

#### 03 · Flat or not

Given four points in space, print six times the signed volume of the tetrahedron.

Four lines of three integers.

**Sample input**

```input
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
<summary>Hint for 03</summary>

The scalar triple product.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
0 0 0
1 0 0
0 1 0
1 1 0

```

```output
0
```

**Test 2** — An edge case

```input
0 0 0
0 1 0
1 0 0
0 0 1

```

```output
-1
```

**Test 3** — A small random case

```input
-3 -2 -3
-3 0 0
0 -3 2
2 2 -1

```

```output
89
```

**Test 4** — A larger case

```input
1 2 3
4 6 3
2 2 9
7 1 5

```

```output
154
```

**Test 5** — Another large case

```input
0 -1 0
0 -1 2
-2 0 0
-1 -1 2

```

```output
2
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · The sprinkler</summary>

#### 04 · The sprinkler

Print the radius (four decimals) of the smallest circle containing all the points.

The first line holds `n`, then the points.

**Sample input**

```input
3
0 0
6 0
3 5

```

**Sample output**

```output
3.4000
```

<details class="spoiler">
<summary>Hint for 04</summary>

Add points in random order and pin the violators.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A second small case

```input
1
3 3

```

```output
0.0000
```

**Test 2** — An edge case

```input
4
5 5
5 5
5 5
5 5

```

```output
0.0000
```

**Test 3** — A small random case

```input
9
-2 -1
0 1
-2 1
-2 1
2 1
-2 -1
1 0
-2 -2
-1 -1

```

```output
2.5000
```

**Test 4** — A larger case

```input
5
0 0
1 0
0 1
5 5
1 1

```

```output
3.5355
```

**Test 5** — Another large case

```input
6
1 -5
-3 3
1 4
6 -5
0 4
4 -4

```

```output
6.0208
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · The sandwich</summary>

#### 05 · The sandwich

Cut the convex hull of the points by the line through two points and print the areas to the left and right.

The first line holds `n`, then the points, then the two line points.

**Sample input**

```input
4
0 0
2 0
2 2
0 2
1 0 1 1

```

**Sample output**

```output
2.000 2.000
```

<details class="spoiler">
<summary>Hint for 05</summary>

Clip once for each side.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — A second small case

```input
4
0 0
2 0
2 2
0 2
0 0 1 0

```

```output
4.000 0.000
```

**Test 2** — An edge case

```input
3
0 0
1 0
0 1
5 5 6 5

```

```output
0.000 0.500
```

**Test 3** — A small random case

```input
8
2 2
0 0
-1 0
2 0
-2 -2
0 -1
-2 -1
0 2
1 2 0 -2

```

```output
3.143 5.857
```

**Test 4** — A larger case

```input
3
0 0
4 0
0 4
0 0 1 1

```

```output
4.000 4.000
```

**Test 5** — Another large case

```input
6
3 -1
5 5
3 -1
5 3
4 1
2 -5
3 -3 0 3

```

```output
0.381 3.619
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · Shape plus shape</summary>

#### 06 · Shape plus shape

Print the corners of the Minkowski sum of the hulls of two point sets, counter-clockwise from the leftmost.

Two point lists, each preceded by its size.

**Sample input**

```input
3
0 0
1 0
0 1
3
0 0
1 0
0 1

```

**Sample output**

```output
0 0
2 0
0 2
```

<details class="spoiler">
<summary>Hint for 06</summary>

Merge the edges by angle.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — A second small case

```input
4
0 0
2 0
2 2
0 2
4
0 0
1 0
1 1
0 1

```

```output
0 0
3 0
3 3
0 3
```

**Test 2** — An edge case

```input
3
0 0
2 0
1 2
3
0 0
1 2
-1 2

```

```output
-1 2
0 0
2 0
3 2
2 4
0 4
```

**Test 3** — A small random case

```input
4
-2 1
-2 2
2 -2
0 1
5
1 1
-2 3
1 -3
4 3
2 -4

```

```output
-4 4
-1 -2
0 -3
4 -6
6 1
4 4
2 5
-4 5
```

**Test 4** — A larger case

```input
3
5 5
0 5
5 0
3
0 0
1 1
0 1

```

```output
0 5
5 0
6 1
6 6
0 6
```

**Test 5** — Another large case

```input
5
-3 -1
-1 -1
-3 -2
0 -3
-2 -2
3
4 -3
-4 2
-4 -2

```

```output
-7 -4
-4 -5
4 -6
3 -4
-5 1
-7 1
```

</details>

</details>

### Where to return if you get stuck

- Task 01: the fan in [[GEO-03.02]].
- Task 02: halves in [[GEO-03.06]].
- Task 03: the triple product in [[GEO-03.08]].
- Task 04: pinning points in [[GEO-03.05]].
- Task 05: clipping in [[GEO-03.07]].
- Task 06: the merge in [[GEO-03.03]].
