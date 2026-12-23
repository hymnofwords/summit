---
id: RARE-05.01
title: "Counting and walking the faces of a drawing"
level: L8
hard: true
prereqs: [ALG-04]
cues: ["planar graph", "Euler's formula", "count the regions", "no two roads cross", "faces of a drawing", "E at most 3V-6"]
---

> [!hard]
> This lesson has one formula, three things that follow from it, and one program. Read the formula first and make sure you can rebuild it. The rest becomes much easier.

> [!story]
> You are wiring five boards on a single sheet of copper. Every pair of boards needs its own track, and tracks may not cross. You try for an hour. Each attempt gets nine tracks down and then traps the tenth. Are you being clumsy, or is it impossible? Now a second job. A farm plan shows thousands of straight fences. How many closed paddocks does it have? Painting the plan pixel by pixel fails when the coordinates reach a billion.

Both questions have the same answer. In a drawing without crossings, the number of points, lines and regions are tied together by one equation. If you know two of them, you know the third. If a graph has too many lines to satisfy it, no drawing exists.

You need the graph words from [[GR-01.01]] and connected components from [[GR-02.02]].

### The picture: fences and fields

> [!picture]
> Fence posts stand on flat land. Straight or curved fences run between posts and never cross each other. The fences cut the land into fields. One field has no outer edge: it is everything round the farm.
>
> | On the farm | In the graph |
> |---|---|
> | A post | A vertex |
> | A fence from one post to another | An edge |
> | A field, including the endless one | A face |
> | A group of posts you can walk between along fences | A connected component |
> | Walking round a field with one hand on the fence | The boundary walk of a face |

Where the picture breaks: real fences have thickness and a farm has a shape. A graph has neither. The same posts and fences can often be laid out in different ways, with different fields. Also, on a globe no field is "the outside". The endless field is special only because the page is flat.

![Seven posts and eight fences make two fields and the outside.](img/01.svg)

In this drawing `V = 7` posts, `E = 8` fences and `F = 3` faces. The dead-end fence to post 7 cuts nothing off. You still walk it, out along one side and back along the other.

### The words, made exact

A **planar drawing** puts each vertex at its own point and each edge along a curve. Two curves meet only at a shared end. A graph is **planar** if it has such a drawing. A graph drawn with crossings may still be planar, because a different drawing may avoid them.

A **face** is one connected piece of the plane left after removing the drawing. The unbounded one is the **outer face**. It counts. The **length** of a face is the number of steps in the walk round its boundary. A dead-end edge is stepped along twice, so it adds two.

In this lesson a graph is **simple** unless stated otherwise: no edge from a vertex to itself, and no two edges between the same pair.

> [!pause] A single edge between two vertices: how many faces, and what length?

<details class="answer">
<summary>One moment</summary>

One face, the outer one. You walk out along the edge and back, so its length is 2.

</details>

### Euler's formula

> [!why] For a planar drawing with `V` vertices, `E` edges, `F` faces and `C` connected components:
>
> $$V - E + F = 1 + C$$
>
> In words: vertices minus edges plus faces is one more than the number of pieces. For a connected graph it is 2.

#### Watch it being built

Start with the vertices alone, as dots. There is one face, and every dot is its own piece. So `V - E + F - C = V - 0 + 1 - V = 1`. Now add the edges one at a time. Before you read the table, predict: when does `F` grow?

The edges are 1-2, 3-4, 2-3, 4-1, 5-6, 1-3 and 2-4, on six vertices.

{{trace: RARE-05/grow.trace.md}}

Take row 2-4 as a warning. The abstract graph on vertices 1 to 4 then has all six edges. It is planar, but edge 2-4 must be drawn round the outside, not straight across 1-3.

The last column never moves. That is the whole proof, once you know why each new edge does only one of two things.

#### Why it can never go wrong

Claim: `V - E + F - C = 1` after every edge of a planar drawing has been added.

1. **Start.** With no edges, the value is 1, as shown above.
2. **An edge joining two different pieces.** `E` rises by 1 and `C` falls by 1. No loop is formed, so no region is cut in two: you can still walk round the free end of either piece. `F` does not change. The value does not change.
3. **An edge inside one piece.** Its ends already had a route between them. The new curve closes that route into a loop. It runs through one old face, because it crosses nothing. It splits that face into two. `E` and `F` rise by 1, and `C` does not change. The value does not change.
4. **End.** Every edge of the finished drawing was added by step 2 or 3. So `V - E + F = 1 + C`.

Steps 2 and 3 rest on one fact about the flat plane: a closed loop that does not cross itself has an inside and an outside, and you cannot get from one to the other without crossing it. This is the Jordan curve theorem. It looks plain and is surprisingly long to prove. We take it as given.

On a connected graph the two cases have names in the book *Mathematics for Computer Science*. Splitting a face is step 3. "Adding a bridge" joins two drawings and merges their two outer faces. Its induction proves the same equation with `C = 1`.

> [!booknote]
> That book's problem 13.4 writes $v - e + f - 2c = 0$ for several pieces. It counts each piece's outer face separately. On one sheet of paper the pieces share one outer face, which removes `C - 1` faces and gives $V - E + F = 1 + C$. Contest statements mean the shared version.

The number of faces does not depend on how you draw the graph. It is always `E - V + C + 1`. Different drawings can have faces of different lengths, but never a different count.

### A second view: two trees

Here is another picture of the same fact. Keep only enough fences to join all the posts. In a connected graph that is a spanning tree with `V - 1` fences. Now stand outside. Every remaining fence has a field on each side. Cut a gate in each one.

> [!picture] Gates and a walking farmer.
>
> | On the farm | In the graph |
> |---|---|
> | Fences kept solid | Spanning tree of the graph |
> | A gate cut in another fence | An edge of the dual graph |
> | A field | A vertex of the dual graph |
> | Reaching every field through gates | The gates form a spanning tree of the fields |

The farmer can reach every field, because the solid fences contain no loop to seal one off. There is no loop of gates either: such a loop would separate some posts from the others, yet the solid fences join them all. So the gates form a tree on the `F` fields, with `F - 1` gates. Every fence is solid or gated: `E = (V - 1) + (F - 1)`.

![The solid fences form one tree and the gates form another.](img/02.svg)

Where the picture breaks: a real farmer cares how far the gates are apart. Here only which fields they join matters.

The graph with one vertex per face and one edge per original edge is the **dual**. A dead-end edge has the same face on both sides, so its dual edge is a loop. Two faces that share three edges get three parallel dual edges.

### Planar graphs cannot have many edges

Walk round every face and count the steps. Each edge is stepped along exactly twice: once from each side, or twice within one face. So

$$\sum_{\text{faces } f} \text{length}(f) = 2E.$$

In a simple connected graph with at least 3 vertices, every face has length at least 3. A walk of length 2 would need the whole graph to be one edge, or a doubled edge. So `3F ≤ 2E`. Put `F = 2 - V + E` into it:

$$3(2 - V + E) \le 2E \quad\text{so}\quad E \le 3V - 6.$$

In words: a planar graph has fewer than three edges per vertex. If the graph is in several pieces, join them with extra edges first. That keeps it planar, so the bound still holds.

| What you know | Shortest face | Bound, for `V ≥ 3` |
|---|---:|---|
| Simple | 3 | `E ≤ 3V - 6` |
| No triangles (every bipartite graph) | 4 | `E ≤ 2V - 4` |
| Connected, has a cycle, shortest cycle `g` | `g` | `E ≤ g(V - 2) / (g - 2)` |

The triangle-free row follows the same way from `4F ≤ 2E`. Equality in the first row means every face, the outer one too, is a triangle. Such a drawing is a **triangulation**: no edge can be added.

#### Settling the wiring puzzle

Five boards with every pair joined is the graph called `K5`. It has `V = 5`, `E = 10`, and `3V - 6 = 9`. Ten is too many, so no drawing exists. You were not being clumsy.

Three sources each joined to three sinks is `K3,3`. It has `E = 9` and `3V - 6 = 12`, so the first bound says nothing. But it is bipartite, so it has no triangle, and `2V - 4 = 8`. Nine is too many.

Here is the test as code, with five graphs run through it.

{{code: RARE-05/snips.cpp region=bound}}

{{trace: RARE-05/snips.run.md}}

Read the fourth line carefully. Five vertices joined in all pairs, plus a long tail, has few edges overall and is still not planar. **Passing the count proves nothing.** It can only say no.

> [!booknote]
> The full test is **Kuratowski's theorem**: a graph is planar exactly when it contains no `K5` or `K3,3` hidden inside it. Wagner's form says "as a minor": you may delete vertices, delete edges, and merge the two ends of an edge. The proof is long and belongs to a graph theory course. Linear-time planarity testers exist, and Skiena advises using a library rather than writing one. See [[book:ADM:590|(p. 581 printed)]]. Contest statements normally promise planarity instead of asking you to test it.

#### A vertex of small degree always exists

The degrees add up to `2E ≤ 6V - 12`, so the average degree is below 6. **Every simple planar graph has a vertex of degree at most 5.** Removing vertices keeps it planar, so the remaining graph has one too. You can peel the whole graph away, never removing a vertex that has more than 5 neighbours left.

That largest "neighbours left" value is the **degeneracy**. A planar graph has degeneracy at most 5.

{{code: RARE-05/peel.hpp region=peel}}

The buckets hold vertices by current degree. A vertex may sit in several buckets. The check `degree[v] != low` skips the old notes. After a removal, a neighbour's degree drops by one, so `low` steps back by one.

Now put the vertices back in the reverse order. Each one sees at most 5 already coloured neighbours, so one of 6 colours is free.

{{code: RARE-05/colour.cpp region=colour}}

Five colours also suffice, with more care. Take a vertex `g` of degree at most 5. If its degree is 4 or less, colour the rest and give `g` a spare colour. If it is 5, two of its neighbours `a` and `b` are not joined, or else they would form a `K5`. Merge `a`, `g` and `b` into one vertex, which keeps the graph planar. Colour the smaller graph, then give `a` and `b` that one colour. The five neighbours now use at most four colours, so `g` gets the fifth. Four colours suffice too, but that proof needed a computer and is not something you would write in a contest.

### Walking the faces in code

Counting faces needs no geometry. Listing them does. Suppose each vertex has integer coordinates and the edges are straight and do not cross. (Every planar graph can be drawn this way. That is Fáry's theorem.)

Each edge becomes two **darts**, one in each direction. Every dart borders one face: the one on its left.

![At a vertex, leave on the first edge clockwise from the way you came.](img/03.svg)

The rule has one line. Arriving at `v` from `u`, look back towards `u`. Turn clockwise and leave along the first edge you meet. At a dead end the first edge met is the one you came by, so you turn back, which is correct.

So sort the darts leaving each vertex by angle. Do not use `atan2`: two different integer directions can round to the same number. Compare the half of the plane first, then the cross product. Both are exact ([[GEO-01.02]]).

{{code: RARE-05/faces.hpp region=angle}}

Dart `i*2` and dart `i*2 + 1` are partners, so `h ^ 1` flips a dart. For each dart, the next one is found once.

{{code: RARE-05/faces.hpp region=rotation}}

Following `next` from an unused dart traces one face. The shoelace sum from [[GEO-01.05]] gives twice its signed area along the way.

{{code: RARE-05/faces.hpp region=walk}}

#### Why each walk closes and no dart is missed

`next` sends different darts to different darts: from `next[h]` you can turn anticlockwise at the same vertex and recover `h`. A rule like that on a finite set splits it into separate cycles. So each walk returns to its starting dart, and every dart lies on exactly one walk. With the turning rule, each walk keeps one face on its left.

The sign tells the faces apart. Walking a bounded face with the field on your left means going anticlockwise, so its area is positive. Going round the outer boundary with the outer face on your left means going clockwise, so its area is negative. A tree has one walk with area exactly zero. So the test is `area > 0`, not `area != 0` and not `area >= 0`.

#### The farm from the figure

{{trace: RARE-05/faces.trace.md}}

Field one visits post 4 twice and post 7 once: that is the dead end, walked out and back. Its two steps add nothing to the area. The step counts add up to `6 + 6 + 4 = 16 = 2E`.

This needs a **connected** drawing. A separate fence loop floating inside a field would be traced on its own, and the field would not know about it. Then you must also find which face each piece lies in, with point location ([[GEO-01.05]] for one query).

> [!pause] In one line each: what does `h ^ 1` do, and which walk is the outside?

<details class="answer">
<summary>Recall before you open</summary>

It gives the dart running the other way along the same edge. The outside is the walk whose area is not positive.

</details>

### Example problem E1: closed paddocks

> A farm plan has `s ≤ 3,000` fences. Each is level or upright, with integer ends up to $10^9$. Two fences going the same way never touch. A level and an upright fence may cross, or meet at an end. How many closed paddocks are there?

**First try.** Paint the grid and flood it. The grid has up to $10^{18}$ cells. Compressing coordinates still leaves millions of cells and fiddly walls.

**Key observation.** We only need a count, so Euler's formula is enough. Closed paddocks are all faces but one:

$$F - 1 = E - V + C.$$

The vertices are the fence ends and the meeting points. Now comes the neat part. A fence with `p` points on it is cut into `p - 1` edges. So `E` is the total of all `p`, minus `s`. A point where a level and an upright fence meet is counted twice in that total, once per fence. Every other point is counted once. So the total of all `p` is `V + I`, where `I` is the number of meeting pairs. Therefore

$$\text{paddocks} = E - V + C = (V + I - s) - V + C = I - s + C.$$

In words: meetings, minus fences, plus separate groups. The vertices have cancelled. You never build them.

Check it on a noughts-and-crosses frame: 2 level and 2 upright fences. `I = 4`, `s = 4`, `C = 1`, so one paddock, the centre square. That is right: the outer cells are open. Add a square frame round them and the count becomes 9.

{{code: RARE-05/fences.cpp region=solve}}

Each level fence is tested against each upright one, at most 2.25 million pairs. A union-find ([[DS-06.01]]) counts the groups. The answer can reach about 2.25 million, and `meetings` is a `long long` to keep it safe at larger limits. The program was checked against painting a doubled grid.

### Example problem E2: climbing out

> A connected plan of straight fences is given. From each field, how many fences must you climb, at least, to get outside?

**Key observation.** Climbing one fence moves you to the face on its other side. That is one step along a dual edge. So this is breadth-first search on the dual, started from the outer face.

The tracer already gives what you need: `face_of[h]` is the face on the left of dart `h`, and `face_of[h ^ 1]` is the face across the fence.

{{code: RARE-05/exit.cpp region=dual}}

Each dart is examined once, so the search is O(E). Sorting by angle dominates the whole program at O(E log V).

The same move solves other tasks. "Fewest walls to break to join two rooms" is a shortest path in the dual. Cutting a planar graph into two sides is the same as drawing a loop in the dual, so a minimum cut between two boundary points becomes a shortest path. That second fact is advanced, and you meet it in harder flow problems.

### Worked example: chords of a circle

Put `n` points on a circle and join every pair. Into how many regions is the disc cut?

Guess from small cases: 1, 2, 4, 8, 16 for `n` from 1 to 5. The pattern suggests 32 next. Predict before reading on.

Count with Euler instead. Include the circle as part of the drawing. Every chord adds one region, and every point where `k` chords cross adds `k - 1` more:

$$\text{regions} = 1 + \binom{n}{2} + \sum_{\text{crossings}} (k - 1).$$

When no three chords meet at a point, every crossing has `k = 2`. A crossing is picked by 4 of the `n` points, so there are $\binom{n}{4}$ of them, and the total is $1 + \binom{n}{2} + \binom{n}{4}$. For `n = 6` that is 31, not 32.

With a regular hexagon it is 30, because the three long diagonals pass through one centre. The program keeps each crossing as an exact fraction, so it can tell. On a skewed lattice hexagon, which has the same crossings as a regular one, it printed 30. On a lopsided hexagon it printed 31.

{{code: RARE-05/chords.cpp region=count}}

### Regular solids, in passing

Inflate a solid with flat faces into a ball and it becomes a planar drawing. So a cube has `8 - 12 + 6 = 2`. Suppose every face has `n` sides and every corner has `m` faces. Then `mV = 2E` and `nF = 2E`. Euler's formula turns into

$$\frac{1}{m} + \frac{1}{n} = \frac{1}{E} + \frac{1}{2}.$$

With `m, n ≥ 3` the left side must beat one half. Only (3,3), (3,4), (4,3), (3,5) and (5,3) do. That is why there are exactly five regular solids.

### What it costs

| Job | Time | Memory |
|---|---|---|
| Count faces | near O(V + E) | O(V) |
| Trace faces | O(E log V) | O(E) |
| Dual breadth-first search | O(E) after tracing | O(E) |
| Peel and colour | O(V + E) | O(V + E) |

A planar graph has `E < 3V`, so every `O(V + E)` above is `O(V)`. With coordinates up to $10^9$, differences reach $2 \cdot 10^9$ and a cross product reaches $8 \cdot 10^{18}$, which fits in `long long`. The sum over a long walk can pass that on the way, so the tracer adds in `__int128`. A bounded face's final doubled area fits.

### Where the whole idea stops

Change one condition: draw on a torus, the surface of a ring. The five boards can now be wired without crossings, and Euler's equation has 0 on the right instead of 2. So `E ≤ 3V - 6` is a fact about the plane and sphere, not about graphs.

If the input edges cross, nothing here applies. The crossing points must become vertices first, which changes `V` and `E`. Finding all crossings of slanted segments is a sweep job ([[GEO-02]]).

### Mistakes that cost points

> [!watch] **Using** `E - V + 2` **on a graph in pieces.** Two separate triangles have 3 regions
> The formula gives 2. Count the pieces: `E - V + C + 1`.

> [!watch] **Forgetting which regions are wanted.** `F` includes the outside
> For a single triangle, `F = 2`, but a farmer sees one enclosed area. "Enclosed areas" means `F - 1`, and "regions of the plane" means `F`. The formula is right in both cases, only the question differs. Compare with the sample before choosing.

> [!watch]
> **Treating a passed edge count as planar.** `K3,3` has 9 edges against a bound of 12, and `K5` with a five-vertex tail has 15 against 24. Neither is planar.

> [!watch] **Using the bound on tiny or non-simple graphs.** One edge has `3V - 6 = 0` and is planar
> Two vertices with several parallel edges are planar with as many edges as you like. The bound needs `V ≥ 3` and a simple graph.

> [!watch]
> **Keeping the outer walk as a field.** On a single dead-end fence, testing `area >= 0` reports one field of area 0. There are none. Use `> 0`.

> [!watch] **Turning the wrong way.** Taking the next dart anticlockwise traces every face backwards, so the signs flip
> On two squares side by side the wrong program printed one field of doubled area 4 instead of two fields of 2. A single square hides the bug.

> [!watch]
> **Sorting directions with** `atan2`**.** The directions (1000000000, 999999999) and (999999999, 999999998) get the same `atan2` value, though they differ. The exact comparison still orders them. A wrong order at one vertex corrupts several faces.

### Check yourself

**1. A connected planar graph has 10 vertices and every face, the outer one too, is a triangle. How many edges and faces?**

<details class="answer">
<summary>Use both equations</summary>

`3F = 2E` and `10 - E + F = 2`. So `E = 24` and `F = 16`. This is the bound `3V - 6` reached exactly.

</details>

**2. True or false: a drawing with crossings proves a graph is not planar.**

<details class="answer">
<summary>Think of the square</summary>

False. Draw four vertices as a square with both diagonals: they cross. Move one diagonal outside the square and they no longer do. Planarity asks whether **some** drawing works.

</details>

**3. A forest has** `V` **vertices and** `C` **trees. What does the formula say about** `F`**?**

<details class="answer">
<summary>Count its edges</summary>

A forest has `E = V - C`. Then `F = E - V + C + 1 = 1`. There is only the outer face, as it should be with no cycles.

</details>

**4. Where does the proof of** `E ≤ 3V - 6` **use that the graph is simple?**

<details class="answer">
<summary>Look at the shortest face</summary>

In `3F ≤ 2E`. A doubled edge makes a face of length 2, and a self-loop makes one of length 1.

</details>

**5. A ball is stitched from 12 pentagons and 20 hexagons. How many corners has it?**

<details class="answer">
<summary>Each seam is shared by two patches</summary>

`E = (12·5 + 20·6) / 2 = 90`. `F = 32`. So `V = 2 - F + E = 60`.

</details>

**6. In E1, two level fences are allowed to overlap. What breaks?**

<details class="answer">
<summary>Ask what the count of points assumed</summary>

The step "each meeting point lies on one level and one upright fence", and also "a fence with `p` points has `p - 1` edges". Overlapping parts would be counted as two edges. Merge same-line fences first.

</details>

**7. Why can every planar graph be coloured with 6 colours?**

<details class="answer">
<summary>Explain it back in three sentences</summary>

Some vertex has degree at most 5, and removing it leaves a planar graph. By induction the rest can be coloured with 6 colours. The removed vertex then has at most 5 colours around it, so one is left.

</details>

> [!watch]
> **Greedy colouring in input order is not the 6-colouring.** A forest is planar, yet a 64-vertex tree numbered badly forced greedy-in-order to use 7 colours. Its degeneracy is 1, so the peeling order uses 2.

### Change one thing

In the fences problem, ask for the number of closed paddocks **after adding one outer square frame** round everything that touches nothing. Predict first. The frame is 4 fences with 4 meetings and forms one new group. So `I` rises by 4, `s` by 4 and `C` by 1: exactly one more paddock, the ring between the frame and the old plan.

### Variants and extensions

- **Faces as a graph.** Tasks about "regions" are often ordinary graph tasks on the dual.
- **Triangles and cliques.** Point every edge forwards in the peeling order. Each vertex keeps at most 5 out-edges, so counting triangles or groups of four takes linear time. Task 03 asks for this.
- **Drawing itself.** Every planar graph on `n ≥ 3` vertices has a straight-line drawing on a grid of size `(2n - 4) × (n - 2)`. Building it is library work.
- **Crossing number.** The fewest crossings needed to draw a general graph is NP-hard to find.
- **Outside contests.** Kuratowski's proof, planarity testing and embedding algorithms belong to the beyond-contests shelf.

### Book shelf

[[book:MCS:583|Mathematics for Computer Science, chapter 13]] (p. 575 printed) defines embeddings as sets of face walks, then proves Euler's formula, the edge bounds, the five-colour theorem and the five solids. [[book:ADM:590|The Algorithm Design Manual, "Planarity Detection and Embedding"]] (p. 581 printed) says what planarity is used for and where to find implementations. Good exercises to try: MCS problems 13.5 and 13.8.
