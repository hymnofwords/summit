## The 60-second version

Geometry in programs has little to do with drawing, and much with one single question: **is the turn from `a` over `b` to `c` a left turn or a right turn?** It is answered by one multiplication crosswise, exactly, in whole numbers. Nearly everything else is built from it.

- **Points and movements**, turning without sines: [[GEO-01.01]].
- **The two products**, dot and cross: [[GEO-01.02]].
- **Lines** as equations, sides, intersections: [[GEO-01.03]].
- **Segments**: do they meet, and how far away is a point: [[GEO-01.04]].
- **Polygons**: area, inside or outside: [[GEO-01.05]].
- **Lattice points** and taxi distances: [[GEO-01.06]].

## Use this when

- **Coordinates are given**, and the question is about sides, turns, crossings, areas or containment.
- **All coordinates are whole numbers**: then calculate exactly, and avoid `double` as long as possible.
- **Grid points** inside a polygon are to be counted.
- **`|x1 − x2| + |y1 − y2|`** appears together with "largest" or "within a distance of".

**Not this article:**

- Hulls, closest pairs, sweep lines, rounding rules: [[GEO-02]].
- Circles, half-planes, space: [[GEO-03]].
- Hard mixed problems: [[GEO-04]].

## When you're stuck on a problem like this

1. **Draw it.** With real coordinates, on squared paper, and with a second drawing for an ugly case.
2. **Translate each word into a sign.** "To the left of", "inside", "crosses", "between": cross or dot product?
3. **Can you do without angles and roots?** Compare squares, compare crosswise.
4. **List the special cases:** three points on one line, equal points, touching, a vertical edge, clockwise order.
5. **Calculate the size of the numbers.** Differences double, products square. Is `long long` enough?
6. **Shift the origin** to a point of the drawing if this makes the formulas shorter.
7. **Is only one direction or one coordinate really important?** Then sort by it.

## Cheat card

| Question | Formula |
|---|---|
| from A to B | `B − A` |
| quarter turn to the left | `(−y, x)` |
| turn at `b` from `a` to `c` | sign of `(b − a) × (c − a)` |
| right angle? | dot product = 0 |
| angle from `u` to `v` | `atan2(u × v, u·v)` |
| area of a triangle | `|(b − a) × (c − a)|/2` |
| on the segment? | cross product 0 and in the box |
| height above the line | `|cross|/|b − a|` |
| line through two points | `a = y1 − y2`, `b = x2 − x1`, `c = −(a·x1 + b·y1)` |
| twice the area of a polygon | `Σ v_i × v_{i+1}` |
| inside? | odd number of crossings to the right |
| inner lattice points | `(2A − B + 2)/2` |
| taxi distance | `max(|Δ(x + y)|, |Δ(x − y)|)` |

**How large may the coordinates be?** (with `long long`)

| Quantity | limit |
|---|---|
| orientation of three points | 10^9 |
| squared distance | 10^9 |
| `c` in the equation of a line | 10^9 |
| area of a polygon | 10^9, if the origin is shifted and the result fits |
| product of two cross products | never: use signs |

**Mistakes that cost the most time**

1. `int` in a product.
2. Three points on one line not considered.
3. The last edge of a polygon forgotten.
4. Comparing `double` values with `==`.
5. A line treated as a segment, or the other way round.

**A base for your notebook.** Prepare a small file: a point type with whole coordinates, `+`, `−`, `cross`, `dot`, `orient`, `onSegment`, `intersect`, `area2`, `locate`. That is about 40 lines. Test each function with the tables of this article. From then on, a geometry problem begins with your 40 lines and not with an empty page.

**An example of the whole process.** "Given is a polygon with up to 1000 corners and two points `P` and `Q` inside it. Can one see `Q` from `P`?" Step 2: "see" means that the segment `PQ` does not cross the border. So test it against each edge: 1000 intersection tests. Step 4: touching. If the view only grazes a corner, is it free? If yes, count only proper crossings. But then a new case appears: the view could pass exactly through two corners and run outside between them. So cut the segment at all points where it touches the border, and test the middle of each piece with "inside or on the border". Step 5: the middle has halves, so double all coordinates before. In this way, the drawing of an ugly case (step 1) decides about the solution, and not a new formula.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded.

**Run your code locally.** Open `learn/work/GEO-01/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · The robot postman

A robot starts at `(0,0)` facing north. It reads `q ≤ 2·10^5` commands: `L` turns left, `R` turns right, `F d` walks `d ≤ 10^9` forward. Print its final position.

The first line holds `q`, then one command per line.

**Sample input**

```input
5
F 3
R
F 2
L
F 1

```

**Sample output**

```output
2 4
```

<details class="spoiler">
<summary>Hint for 01</summary>

Store the heading as a vector and turn it with the quarter-turn rule.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
4
L
F 5
L
F 5

```

```output
-5 -5
```

**Test 2** — An edge case

```input
1
R

```

```output
0 0
```

**Test 3** — A small random case

```input
8
F 705955724
R
R
R
L
R
L
L

```

```output
0 705955724
```

**Test 4** — A larger case

```input
2
F 1000000000
F 1000000000

```

```output
0 2000000000
```

**Test 5** — Another large case

```input
2
R
L

```

```output
0 0
```

</details>

<details class="spoiler">
<summary>Task 02 · Reading the race track</summary>

#### 02 · Reading the race track

A track visits `n ≤ 10^5` points in order. At every middle point, classify the path as a left turn, a right turn or a straight continuation, and print the three counts (coordinates up to `10^9`).

The first line holds `n`, then `n` points.

**Sample input**

```input
5
0 0
2 0
2 2
4 2
6 2

```

**Sample output**

```output
1 1 1
```

<details class="spoiler">
<summary>Hint for 02</summary>

The sign of one cross product per triple; use 64-bit arithmetic.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
3
0 0
1 1
2 2

```

```output
0 0 1
```

**Test 2** — An edge case

```input
3
-1000000000 -1000000000
1000000000 1000000000
1000000000 999999999

```

```output
0 1 0
```

**Test 3** — A small random case

```input
9
-2 1
1 -2
1 -1
2 0
2 2
-1 -2
2 -1
2 -2
1 2

```

```output
4 3 0
```

**Test 4** — A larger case

```input
4
0 0
100000 0
100000 100000
0 100000

```

```output
2 0 0
```

**Test 5** — Another large case

```input
6
23852013 308454055
-174117757 162108979
-934513809 375952774
559776274 -822480722
-587970034 690725615
425061651 -438296145

```

```output
2 2 0
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · The longest row of lamps</summary>

#### 03 · The longest row of lamps

Given `n ≤ 300` lamp positions, possibly repeated, print the largest number of lamps lying on one straight line.

The first line holds `n`, then `n` points.

**Sample input**

```input
5
0 0
1 1
2 2
0 1
3 3

```

**Sample output**

```output
4
```

<details class="spoiler">
<summary>Hint for 03</summary>

For each anchor, group the other lamps by reduced direction, counting exact copies separately.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
4
1 1
1 1
1 1
2 3

```

```output
4
```

**Test 2** — An edge case

```input
1
5 5

```

```output
1
```

**Test 3** — A small random case

```input
6
1 0
-2 0
-1 0
0 0
2 2
2 -1

```

```output
4
```

**Test 4** — A larger case

```input
5
0 0
1 0
-1 0
2 0
-2 0

```

```output
5
```

**Test 5** — Another large case

```input
4
0 0
0 0
1 1
2 2

```

```output
4
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · Tangled cables</summary>

#### 04 · Tangled cables

Given `n ≤ 500` cables as segments, count the pairs that share at least one point. Touching counts, and a cable may have zero length.

The first line holds `n`, then `x1 y1 x2 y2` per line.

**Sample input**

```input
3
0 0 4 4
0 4 4 0
5 5 6 6

```

**Sample output**

```output
1
```

<details class="spoiler">
<summary>Hint for 04</summary>

Proper crossing, or a collinear endpoint inside the bounding box.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A second small case

```input
2
0 0 2 0
2 0 4 0

```

```output
1
```

**Test 2** — An edge case

```input
2
0 0 1 1
2 2 3 3

```

```output
0
```

**Test 3** — A small random case

```input
2
3 3 0 -3
1 -3 -2 2

```

```output
1
```

**Test 4** — A larger case

```input
2
0 0 4 0
2 0 2 3

```

```output
1
```

**Test 5** — Another large case

```input
3
2 2 2 2
0 0 4 4
2 3 2 3

```

```output
1
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · Trees inside the fence</summary>

#### 05 · Trees inside the fence

A fence is a simple polygon with `n ≤ 10^5` lattice corners (coordinates up to `10^6`). Print the number of lattice points strictly inside and the number on the fence.

The first line holds `n`, then the corners in order.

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
9 16
```

<details class="spoiler">
<summary>Hint for 05</summary>

Shoelace for twice the area, one gcd per edge, then Pick.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — A second small case

```input
3
0 0
6 0
0 3

```

```output
4 12
```

**Test 2** — An edge case

```input
3
0 0
0 3
6 0

```

```output
4 12
```

**Test 3** — A small random case

```input
6
-2 -3
0 -2
1 -2
2 -1
3 1
-3 3

```

```output
18 7
```

**Test 4** — A larger case

```input
4
0 0
1000000 0
1000000 1000000
0 1000000

```

```output
999998000001 4000000
```

**Test 5** — Another large case

```input
6
-3 -4
-1 -4
5 1
1 1
1 2
-3 6

```

```output
27 22
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · The farthest depot</summary>

#### 06 · The farthest depot

There are `n ≤ 10^5` depots and `q ≤ 10^5` query points. For each query print the Manhattan distance to the **farthest** depot (coordinates up to `10^9`).

The first line holds `n q`, then `n` depots, then `q` queries.

**Sample input**

```input
2 2
0 0
3 4
0 0
3 4

```

**Sample output**

```output
7
7
```

<details class="spoiler">
<summary>Hint for 06</summary>

Keep the extremes of `x+y` and `x-y`.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — A second small case

```input
1 1
5 5
5 5

```

```output
0
```

**Test 2** — An edge case

```input
2 1
1000000000 1000000000
1000000000 1000000000
-1000000000 -1000000000

```

```output
4000000000
```

**Test 3** — A small random case

```input
1 3
-28 -20
-49 14
-45 -19
29 -36

```

```output
55
18
73
```

**Test 4** — A larger case

```input
4 1
1 0
0 1
-1 0
0 -1
0 0

```

```output
1
```

**Test 5** — Another large case

```input
6 5
-667555254 -948654608
991806301 -307530112
894007075 690933211
435780764 786608216
-399906231 373124807
-746366314 -507121960
684002936 132233002
78470054 25183994
51724956 346481589
-240355944 -435903122
470019125 -44732789

```

```output
2432445800
1719863910
2014416407
2261199352
2041496198
```

</details>

</details>

### Where to return if you get stuck

- Task 01: quarter turns in [[GEO-01.01]].
- Task 02: orientation in [[GEO-01.02]].
- Task 03: reduced directions in [[GEO-01.03]].
- Task 04: segment tests in [[GEO-01.04]].
- Task 05: shoelace in [[GEO-01.05]] and Pick in [[GEO-01.06]].
- Task 06: the rotation in [[GEO-01.06]].
