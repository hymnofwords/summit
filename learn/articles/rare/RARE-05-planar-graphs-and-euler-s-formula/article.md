## The 60-second version

Draw a graph with no two edges crossing. The drawing cuts the plane into **faces**, and one of them is the unbounded outside. With `V` vertices, `E` edges, `F` faces and `C` connected components,

$$V - E + F = 1 + C.$$

So the number of faces is `E - V + C + 1`, whatever the drawing looks like. A simple planar graph with `V ≥ 3` has `E ≤ 3V - 6`, and `E ≤ 2V - 4` if it has no triangle. So it is sparse, and it always has a vertex with at most 5 neighbours. Passing those counts does not prove a graph planar. Breaking them proves it is not.

## Use this when

- The statement says roads, wires or fences **do not cross**, or that the graph is planar.
- You must count enclosed regions and the coordinates are too large to paint.
- A question about regions is really a question about neighbouring faces: the fewest walls to break, or which regions touch.
- A planar promise lets you do something that would be too slow on a general graph, such as counting triangles.

Leave it alone when edges may cross and the crossings cannot all be listed, or when the surface is not a plane or a sphere.

### One-minute example

A cube has 8 corners and 12 edges. Press it flat, so that one face becomes the outside. The formula gives `F = 1 + 1 - 8 + 12 = 6` faces, as it should.

Now five towns, each to be joined to every other by a road without crossings. That is 10 roads. But five vertices allow at most `3 · 5 - 6 = 9`. So it cannot be done, and no drawing has to be tried.

Three houses and three wells give 9 roads on 6 vertices. The first limit, 12, says nothing. But there are no triangles here, since a house never joins a house. So the limit is `2 · 6 - 4 = 8`, and 9 is too many.

## When you're stuck on a problem like this

First ask what the question really needs. If it needs only **how many** regions, do no geometry: count vertices, edges and components. Draw a tiny case and check `V - E + F = 1 + C` on it by eye.

Then check what the vertices are. Crossing points and places where one line ends on another are vertices too. Missing them is the usual wrong answer. Often the vertex count cancels out, as it did for the fences.

If the question asks about **particular** regions, you need the faces themselves. Sort the edges round each vertex by angle and walk. Is the drawing connected? If not, you must also work out which face holds each piece.

If the question is about moving between regions, build the dual: a vertex for each face, an edge across each wall. Then use ordinary graph methods.

A quick example of the first step. "A park has 12 gates joined by 19 paths that never cross, and you can walk from any gate to any other. How many lawns are enclosed?" No drawing is needed. The count is `E - V + C = 19 - 12 + 1 = 8`. Had the park been two separate halves, it would be 9, because the same paths then have one more piece.

If the question offers coordinates, check their size before painting anything. Coordinates up to 100 can be painted on a grid and flooded, which is also a fine way to test your faster solution. Coordinates up to a billion cannot.

If your face count is off by one, look at the outside. If it is off by several, look at the number of components.

## Cheat card

| Fact | Formula |
|---|---|
| Euler, plane drawing | `V - E + F = 1 + C` |
| Enclosed regions | `E - V + C` |
| Sum of face lengths | `2E` |
| Simple planar, `V ≥ 3` | `E ≤ 3V - 6` |
| No triangles, `V ≥ 3` | `E ≤ 2V - 4` |
| Always | a vertex of degree ≤ 5, so 6 colours |
| Not planar | `K5`, `K3,3` |

**Face walk.** Sort darts round each vertex by exact angle. Arriving by dart `h`, leave on the first dart clockwise from `h ^ 1`. Area `> 0` is a bounded face. Exactly one walk per component is not.

**Dual.** `face_of[h]` and `face_of[h ^ 1]` are neighbours.

**Cost.** Counting O(V + E). Tracing O(E log V). Products of coordinates need `long long`, long area sums `__int128`.

**Three bugs.** Forgetting `C`. Counting or forgetting the outer face by mistake. Sorting angles with `atan2`.

### Book shelf

[[book:MCS:583|Mathematics for Computer Science, chapter 13]] (p. 575 printed): face walks, Euler's formula by structural induction, edge bounds, five colours, regular solids. [[book:ADM:590|The Algorithm Design Manual, 18.12]] (p. 581 printed): planarity testing and embedding, and when to use a library.

Ideas to revisit: union-find in [[DS-06.01]], orientation in [[GEO-01.02]], polygon area in [[GEO-01.05]] and breadth-first search in [[GR-02.04]].

### Practice assignment

Three tasks. The first only counts. The second needs the faces themselves. The third uses the planar promise to make a search fast.

#### Task 01 · Regions of a road map

A road map has `n` junctions and `m` roads, and it can be drawn with no two roads crossing. It need not be connected. Print the number of regions the drawing cuts the plane into, **the outside included**. The number is the same for every such drawing.

**Input.** `n m`, then `m` lines `u v`.

**Output.** One number.

**Constraints.** 1 ≤ n ≤ 100,000, 0 ≤ m ≤ 300,000. No loops and no repeated roads.

**Sample input**

```input
7 8
1 2
2 3
3 4
4 1
2 5
5 6
6 3
4 7
```

**Sample output**

```output
3
```

There are two enclosed fields and the outside. The dead-end road to junction 7 encloses nothing.

<details class="spoiler">
<summary>A hint for task 01</summary>

You need three counts. Two are in the first line of the input.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

One junction:

```input
1 0
```

```output
1
```

Two separate triangles:

```input
6 6
1 2
2 3
3 1
4 5
5 6
6 4
```

```output
3
```

Trees only:

```input
5 3
1 2
2 3
4 5
```

```output
1
```

</details>

<details class="spoiler">
<summary>Task 02 · Fields and dead fences</summary>

A connected farm plan has `n` posts at integer points and `m` straight fences that meet only at posts. Print three numbers: the number of closed fields, twice the area of the largest one (0 if there is none), and the number of fences that have the same region on both sides.

**Input.** `n m`, then `n` lines `x y`, then `m` lines `u v`.

**Output.** Three numbers on one line.

**Constraints.** 1 ≤ n ≤ 100,000, 0 ≤ m ≤ 300,000, |x|, |y| ≤ 10^9. Posts are at different points.

**Sample input**

```input
7 8
0 0
2 0
2 2
0 2
4 0
4 2
1 1
1 2
2 3
3 4
4 1
2 5
5 6
6 3
4 7
```

**Sample output**

```output
2 8 1
```

There are two fields of area 4. Only the dead-end fence has one region on both sides.

<details class="spoiler">
<summary>A hint for task 02</summary>

Each fence is two darts. Compare the faces the two belong to.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

A lone post:

```input
1 0
5 5
```

```output
0 0 0
```

One fence:

```input
2 1
0 0
1 0
1 2
```

```output
0 0 1
```

The largest possible square:

```input
4 4
-1000000000 -1000000000
1000000000 -1000000000
1000000000 1000000000
-1000000000 1000000000
1 2
2 3
3 4
4 1
```

```output
1 8000000000000000000 0
```

Two triangles joined by one fence:

```input
6 7
0 0
1 0
0 1
3 0
4 0
3 1
1 2
2 3
3 1
4 5
5 6
6 4
2 4
```

```output
2 1 1
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · Fully linked foursomes</summary>

A planar network has `n` stations and `m` links. Count the groups of four stations in which every pair is linked.

**Input.** `n m`, then `m` lines `u v`.

**Output.** One number.

**Constraints.** 1 ≤ n ≤ 100,000, 0 ≤ m ≤ 300,000. No loops and no repeated links. The network is planar.

**Sample input**

```input
4 6
1 2
1 3
1 4
2 3
2 4
3 4
```

**Sample output**

```output
1
```

All six pairs among the four stations are linked, so there is one group.

<details class="spoiler">
<summary>A hint for task 03</summary>

Peel off a vertex of smallest degree again and again. Each vertex has few neighbours left when it goes.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

One station:

```input
1 0
```

```output
0
```

Two foursomes that share a triangle:

```input
5 9
1 2
1 3
1 4
1 5
2 3
2 4
2 5
3 4
3 5
```

```output
2
```

One link missing:

```input
4 5
1 3
1 4
2 3
2 4
3 4
```

```output
0
```

Every station has four links, and there is no group:

```input
6 12
1 3
1 4
1 5
1 6
2 3
2 4
2 5
2 6
3 5
3 6
4 5
4 6
```

```output
0
```

</details>

</details>

### Where to return if you get stuck

- Task 01: "Euler's formula" and the first mistake in the lesson.
- Task 02: "Walking the faces in code".
- Task 03: "A vertex of small degree always exists", then "Triangles and cliques" under the variants.
