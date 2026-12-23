---
id: REF-15.003
title: "Skiena beyond contests: drawing, shapes, robots, many processors, quantum bits"
level: L8
book: ADM
pages: [1, 1]
---

> [!pause] Not needed for contests
> These problems come from practice: programs that draw, compare shapes or steer machines. There is often no single right answer, only a good one.

*The Algorithm Design Manual* asks what to do when a real person stands before you with a vague wish: "Draw this network so that one can read it." The first step is always the same: turn the wish into something that can be counted.

> [!picture] Tidying a room
> "Tidy" means nothing until you say what you count.
>
> | Room | Problem from practice |
> |---|---|
> | "Make it tidy" | "Draw it nicely" |
> | Number of things on the floor | Number of crossings |
> | One goal hurts another: few boxes or quick to find | Few crossings or equal lengths |
> | Good enough before the guests come | Good enough within the time allowed |

### Drawing graphs and trees

What makes a drawing readable? Few crossings, edges of similar length, room between vertices, visible symmetry. You cannot have all at once, so you choose weights.

**Springs.** Each edge is a spring that wants length 1. Every pair of vertices pushes apart. Start at random and let the forces move the vertices a little, again and again. One step costs `O(n² + m)`. With three vertices in a path, the outer two push each other away until the path is straight. That matches what a person would draw.

**Trees in layers.** Depth becomes the height on the page. Go through the tree in DFS order. A leaf takes the next free column. A parent stands in the middle above its first and last child.

**Worked example.** Root `r` with children `a` and `b`; `a` has leaves `c`, `d`, `e`; `b` has one leaf `f`. Columns: `c = 0`, `d = 1`, `e = 2`, `f = 3`. Then `a = (0 + 2)/2 = 1`, `b = 3`, `r = (1 + 3)/2 = 2`. No edges cross, because each subtree owns its own block of columns. That is the same fact that turns a subtree into one range in [[TR-04.02]].

### Cutting polygons

Many methods work only on convex shapes. So you cut a polygon into convex pieces.

1. Cut it into triangles. `n` corners give `n − 2` triangles with `n − 3` cuts.
2. Go through the cuts. Remove a cut if both of its ends stay convex afterwards.

The result has less than four times as many pieces as the best. Reason: let `R` corners bend inwards. Each of them keeps at most two cuts, so at most `2R + 1` pieces remain. One cut can help at most two such corners, so every solution has at least `R/2 + 1` pieces. An L-shape has 6 corners and `R = 1`: 4 triangles, 3 cuts, and after step 2 two or three pieces. Two is the best possible.

### How alike are two shapes?

First decide what must not matter: position, size, rotation? Remove that before comparing: move the centre to 0, scale to area 1, and try several rotations.

- **Common area.** Area of both divided by the area of at least one. Two unit squares shifted by half a side share 0.5 and cover 1.5 together: similarity ⅓.
- **Hausdorff distance.** The point of one shape that is furthest from the other shape decides. A single speck of dust changes it completely.
- **Turning.** Walk along the border and note the direction. The two curves of directions are compared. Position and size drop out by themselves.

Each measure answers a different question, so look at your data before you choose.

### Steering a robot

A round robot with radius `r` shall pass between obstacles. Instead of moving a disc, move its centre and make each obstacle fatter by `r`. For a robot with corners that does not turn, the fat obstacle is the Minkowski sum ([[GEO-03.03]]).

Then the shortest path runs in straight lines from corner to corner. Join every pair of corners that see each other and run Dijkstra on this **visibility graph**.

If the robot has joints or may turn, each joint adds a dimension. An arm with six joints lives in six dimensions, and a grid with 100 steps per joint has `10¹²` cells. So one draws random positions, keeps those without collision, joins near ones, and searches in this graph. It may miss a narrow gap, but it works in time.

**Worked example.** Two walls with a gap of 3 between them, robot of radius 1. Grown walls leave a gap of `3 − 2 = 1`: it passes. With radius 1.5 the gap is 0: it only touches. With 1.6 it does not fit. No simulation is needed.

### Many processors in practice

Skiena's advice is sober. First ask whether many processors are needed at all: a better algorithm often brings more. The best case is work that falls into independent parts, such as "test each number from 1 to `10⁹`".

**Fair shares.** Testing whether a number is prime takes longer for large numbers. If ten processors get equal **ranges**, the last one works longest. If each takes numbers with the same last digit, some get only even numbers. Better: a common queue from which each takes the next small package.

**Map and reduce.** For very large data on many machines: each machine turns its part into pairs (key, value). Pairs with the same key are sent to the same machine, and there they are combined. Counting words: "the cat the dog" becomes (the, 1), (cat, 1), (the, 1), (dog, 1), and then (the, 2), (cat, 1), (dog, 1). Sending is the expensive part, so each machine adds up its own part first.

**What parallel work can bring at most.** If one tenth of the work must stay in sequence, even endless processors give at most a factor of 10. This is Amdahl's law: `1 / (s + (1 − s)/P)`. With `s = 0.1` and `P = 10`: `1 / (0.1 + 0.09) ≈ 5.3`.

### When the best is too expensive

The book's four ways: a rule with a **guarantee** (see [[REF-15.002]]), **random samples**, **local search**, and **simulated annealing** ([[RARE-13]]). For each of them you need the same three things: a description of a solution, a way to change it a little, and a quick way to compute how the cost changes. For a round trip: the order of cities, reversing one section, and the four edges involved. The last one matters most. With `O(1)` per change you can try millions; with `O(n)` only thousands.

### Quantum computers in one page

A normal bit is 0 or 1. A quantum bit carries two numbers, called amplitudes, one for 0 and one for 1. With `n` quantum bits there are `2ⁿ` amplitudes. When you look, you see just **one** state, with probability (amplitude)². The art is to make wrong answers cancel before you look.

**Searching (Grover).** One of `N` places is right. Start with equal amplitudes. Repeat: flip the sign of the right place, then mirror all amplitudes at their average.

Take `N = 4`: amplitudes ½, ½, ½, ½. Flip the third: ½, ½, −½, ½. The average is ¼. Mirroring means `2 · ¼ − a`: 0, 0, 1, 0. After one step the right place is certain. For `N = 8` the probability after 1, 2, 3 steps is 78, 95 and 33 percent. So one must stop at the right moment, after about `0.785 · √N` steps. For a million places that is 785 steps instead of half a million looks on average.

**Factoring (Shor).** To factor `n`, find the period of `aᵏ mod n`. For `n = 15`, `a = 7`: 1, 7, 4, 13, 1: period 4. Then `gcd(7² − 1, 15) = 3` and `gcd(7² + 1, 15) = 5`. The second half is ordinary number theory, as in [[NT-07.02]]. Only finding the period needs the quantum computer, and for that it uses a Fourier transform.

What they do **not** do: try all solutions at once and hand you the best. Nobody has shown that they solve NP-hard problems quickly.

**1. Understanding.** Why does Grover's search get worse if you go on too long?

<details class="answer">
<summary>Answer</summary>

Each step turns the state by the same small angle towards the right place. After about `0.785·√N` steps it points there. Further steps turn it past.

</details>

**2. Transfer.** A program needs 100 s, of which 20 s are reading a file in sequence. How fast can it get with 8 processors?

<details class="answer">
<summary>Answer</summary>

`20 + 80/8 = 30` s. Faster reading may now bring more than more processors.

</details>

> [!watch] Taking the first drawing or the first measure as "the" solution
> With vague problems it is normal that the first version answers the wrong question. Show a small example early and ask: "Is this what you meant?"
