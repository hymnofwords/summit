## The 60-second version

A room is drawn as a polygon with $n$ corners. Where do the cameras go so that no spot is hidden? At most $\lfloor n/3 \rfloor$ cameras on corners are always enough. The symbols $\lfloor\ \rfloor$ mean "round down".

The method has three moves. Cut the room into triangles using lines between corners. Colour the corners so each triangle shows three colours. Hang the cameras on the colour used least.

This promises a safe number, not the smallest one. Finding the smallest is hard. A second question, whether **one** camera can do it, has a short exact answer.

## Use this when

- A statement mentions guards, cameras or lamps inside a polygon, with straight sightlines.
- It accepts any placement within $\lfloor n/3 \rfloor$.
- It asks whether one point sees the whole room: that is the kernel.
- It asks for the fewest corner positions and $n$ is about 20.
- It gives a polygon cut into triangles and asks for a three-colouring.

It does not apply to limited range, limited viewing angle or rooms with pillars. For the true minimum with large $n$, look for special structure instead.

## When you're stuck on a problem like this

First write down what must be seen. The whole floor, only the corners, or some listed points? The three need different methods.

Next write down where cameras may go. Corners only, walls, or anywhere?

Then look at the number asked for. A budget of one third points to colouring. "Exactly the fewest" with tiny $n$ points to a search over subsets. "Is one enough" points to half-planes.

If your answer is wrong, test in this order. Are the corners anticlockwise? Does a corner on a cut block the ear? Does your sight test check the midpoint between touching corners? Do you compare without rounding?

### A worked reading of two statements

**"A museum floor has up to 2,000 walls. Post at most one guard for every three walls, on corners, so no spot is unwatched. Print any valid posting."** The floor must be watched, guards stand on corners, and the number is a ceiling. That is triangulation and three colours. Cut ears until triangles remain, paint in reverse order, and print the smallest colour group. Nothing about the answer has to be minimal, so there is no search.

**"A hall has up to 1,000 walls. Is there a spot from which one rotating light reaches everything?"** One source, anywhere inside, watching the floor. That is the kernel. Each wall gives one half-plane. Test whether all of them share a point, keeping the boundary, because a single point is a legal answer.

A third kind of statement asks for the exact minimum with about a dozen or two corners and says the guards only need to watch the corners. Build the sight graph and search subsets of corners.

### Testing your program

Try a triangle, a square and a clockwise square first. Then try a comb with three teeth, which needs three corner guards, and a room with three corners in a straight line. For a sight test, check two corners whose connecting segment runs outside the room without crossing any wall. For the kernel, find a room where only one point sees everything and confirm that your comparison does not reject it. Each of these takes under a minute to type and catches a different mistake.

**When two methods disagree.** Print the polygon, the answer of each method and, for the sight test, the pair of corners in question. Draw it on squared paper. Errors in this topic are nearly always visible in a drawing: a cut running outside the room, a corner lying exactly on a line, or a camera that sees a corner but not the floor next to it.

**Keeping numbers exact.** Every test here is the sign of a cross product or a comparison of two fractions, so integers are enough. Introducing floating point brings tolerances, and a tolerance turns a kernel made of a single point, or a sightline grazing a corner, into a coin toss. If coordinates are large, check that the products still fit in 64 bits before you write the comparison.

## Cheat card

| Idea | Rule |
|---|---|
| Safe number | $\lfloor n/3 \rfloor$ corner cameras, any simple polygon |
| Ear test | Left turn, and no other corner inside or on the triangle |
| Clip | $n-2$ triangles; retest only the two neighbours; $O(n^2)$ |
| Paint | Last triangle 0, 1, 2; then newest first, tip gets $3-a-c$ |
| Answer | Smallest colour group |
| One camera | Some point left of or on every wall; $O(n^2)$ or $O(n \log n)$ |
| Sight | No proper crossing, and every midpoint between cuts is inside |
| Fewest, corners only | Minimum dominating set of the sight graph |
| Never | Treat "all corners seen" as "floor seen" |

### Book shelf

[[book:CP4-2:282|Competitive Programming 4, Book 2 (p. 546 printed)]] lists four variants: the one-third bound without proof, the concavity test, the one-camera test by cutting the polygon, and corner cameras on a sight graph. Read its fourth item with care: the graph problem needed is a dominating set, not a vertex cover. [[book:ADM:668|Skiena (p. 660 printed)]] places the problem among polygon covering and notes how hard the true optimum is.

The one-third theorem is due to Chvátal. The colouring proof used here is due to Fisk. O'Rourke's book *Art Gallery Theorems and Algorithms* is the standard long account.

### Practice assignment

Three short programs, one for each decision in the lesson.

#### Task 01: Three tins of paint

A room has $n$ corners, numbered $0$ to $n-1$ around the wall. Someone has already cut it into triangles with $n-3$ straight cuts that do not cross. Paint every corner with one of three colours so that each triangle shows all three. Report the colour used least. If two colours tie for least, report the one painted on the lowest-numbered corner among them.

**Constraints.** $3 \le n \le 100000$. Each cut joins two corners that are not neighbours.

**Input.** $n$, then $n-3$ lines `a b`.

**Output.** The group's size, then its corners in increasing order.

**Sample input**

```input
6
0 2
2 4
4 0
```

**Sample output**

```output
2
0 3
```

The cuts make the triangle 0, 2, 4 and three ears. Each colour appears twice. The colour of corner 0 wins the tie, and its other corner is 3.

<details class="spoiler">
<summary>A hint for task 01</summary>

A corner with only two neighbours is the tip of an ear.

</details>

<details class="spoiler">
<summary>More cases for task 01</summary>

```input
3
```

```output
1
0
```

```input
4
1 3
```

```output
1
1
```

```input
7
0 2
0 3
0 4
0 5
```

```output
1
0
```

</details>

<details class="spoiler">
<summary>Task 02: One sprinkler</summary>

A garden is a simple polygon. One sprinkler can be put anywhere in it, walls included. Its water flies in straight lines and cannot leave the garden on the way. Can it reach every point?

**Constraints.** $3 \le n \le 1000$. Coordinates are integers with absolute value at most $10^6$. Corners are given anticlockwise. Three corners in a row may lie on one line.

**Input.** $n$, then $n$ lines `x y`.

**Output.** `YES` or `NO`.

**Sample input**

```input
6
0 0
6 0
6 2
2 2
2 6
0 6
```

**Sample output**

```output
YES
```

The garden is L-shaped. A sprinkler in the corner square near (0,0) reaches both arms.

<details class="spoiler">
<summary>A hint for task 02</summary>

Each wall forbids a half of the plane. Ask whether anything survives. A single point counts.

</details>

<details class="spoiler">
<summary>More cases for task 02</summary>

```input
9
0 0
10 0
8 6
8 1
6 1
4 6
4 1
2 1
0 6
```

```output
NO
```

```input
7
3 4
2 3
2 4
0 3
6 0
5 5
4 4
```

```output
YES
```

```input
6
0 0
1 2
6 4
2 3
5 5
0 5
```

```output
YES
```

</details>

</details>

<details class="spoiler">
<summary>Task 03: Fewest lamps for the pillars</summary>

A hall is a simple polygon with a pillar lamp socket at every corner. A lamp lights everything it can see in a straight line inside the hall. Light every **corner** using as few lamps as possible. The floor between corners does not matter.

**Constraints.** $3 \le n \le 16$. Coordinates are integers with absolute value at most $1000$. Corners are given anticlockwise.

**Input.** $n$, then $n$ lines `x y`.

**Output.** The number of lamps.

**Sample input**

```input
9
0 0
10 0
8 6
8 1
6 1
4 6
4 1
2 1
0 6
```

**Sample output**

```output
3
```

This is the comb from the lesson. Each tooth tip needs its own lamp.

<details class="spoiler">
<summary>A hint for task 03</summary>

First find which corners each corner sees. Then it is a covering problem on at most 16 items.

</details>

<details class="spoiler">
<summary>More cases for task 03</summary>

```input
4
0 0
4 0
4 4
0 4
```

```output
1
```

```input
6
3 2
4 0
5 6
4 1
1 6
0 4
```

```output
2
```

```input
6
0 0
1 2
6 4
2 3
5 5
0 5
```

```output
2
```

</details>

</details>

### Where to return if you get stuck

For task 01, return to [[RARE-24.01|the lesson]], at "The precise version". For task 02, reread the one-camera variant. For task 03, reread "The sight test" and the corner-camera variant.
