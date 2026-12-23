---
id: RARE-24.01
title: "Guarding a polygon with a third of its corners"
level: L8
hard: true
prereqs: [GEO-01.02, GEO-01.05, GEO-03.01, DP-04.01]
cues: ["art gallery problem", "guards in a polygon", "cameras that see the whole room", "floor of n over 3", "visibility in a polygon", "three-colour a triangulation", "kernel of a polygon", "ear clipping", "can one point see everything"]
---

> [!story]
> A small gallery has six walls, and they meet at awkward angles. The curator puts a camera on corner 2 and another on corner 5. Then they walk the list of corners. Every one of the six is on a screen. They sign off the plan and go home.

A patch of floor near corner 0 is on neither screen. Watching all the corners did not watch the room.

![A spiky six-corner room with cameras at corners 2 and 5. A red patch of floor between corners 0 and 3 is unseen](img/01.svg)

The corners, in order, are (3,2), (4,0), (5,6), (4,1), (1,6), (0,4). An exact test shows that the point (3.5, 1) is hidden from both cameras. A camera on corner 0 would see it.

> [!pause] Before reading on: predict
> The room has six corners. How many cameras, placed well, do you think any six-corner room could ever need?

The answer is two. In general a room with $n$ corners never needs more than $\lfloor n/3 \rfloor$ cameras. The symbols $\lfloor\ \rfloor$ mean "round down". This is **Chvátal's art gallery theorem**. The proof below, due to Fisk, is short enough to rebuild from memory, and it is also a program.

### What "see" means

The room is a **simple polygon**: its walls never cross or touch, except where neighbours meet. A camera is a point of the room. It sees a point when the straight segment between them stays in the room. Touching a wall or grazing a corner is allowed. A camera looks in every direction and has unlimited range.

"The art gallery problem" is really a family of questions. Read the statement for which one you have.

| Question | What it asks | How hard |
|---|---|---|
| A safe number of cameras | Place at most $\lfloor n/3 \rfloor$ on corners | Easy: this lesson |
| One camera enough? | Is there any point that sees everything | Easy: see the variant below |
| Fewest corner cameras, watching corners only | Smallest set on a sight graph | Exponential search |
| Fewest cameras, watching the floor | The true optimum | NP-hard |

Only the first two have fast exact methods. If a task asks for the true minimum with large $n$, look again. The room must have special structure.

### First picture: a floor of triangular tiles

> [!picture]
> Cut the floor into triangular carpet tiles, using only the room's own corners as tile corners. A triangle has no hiding places. Someone at any one of its corners sees every part of that tile. So you do not need to watch the room. You need one camera touching each tile.
>
> | On the floor | In the method |
> |---|---|
> | A carpet tile | A triangle of the triangulation |
> | A tile corner | A corner of the room |
> | Seeing the whole tile | A triangle is convex |
> | A camera touching every tile | A set of corners meeting all triangles |

Cutting a polygon into triangles this way is called **triangulation**. The cuts are **diagonals**: segments joining two corners through the inside of the room.

### Second picture: three paints

> [!picture]
> Give every corner a sticker: red, blue or green. The rule is that each tile shows all three colours. Now pick one colour and hang a camera on each of its stickers. Every tile has that colour somewhere, so every tile is watched. You may pick whichever colour you used least.
>
> | With stickers | In the method |
> |---|---|
> | Three sticker colours | A proper 3-colouring of the corners |
> | A tile with all three | The three corners differ |
> | The rarest colour | The smallest of three groups |
> | $n$ stickers in three piles | One pile holds at most $n/3$ |

You can act this out. Draw any room on paper, rule lines between corners until only triangles remain, and colour the dots.

### The idea in plain words

Cut the room into triangles. Colour the corners so every triangle gets three different colours. Put cameras on the least used colour. Each triangle has one camera at a corner, so the whole floor is seen.

### A tiny example by hand

The **comb** room below has nine corners, listed anticlockwise: (0,0), (10,0), (8,6), (8,1), (6,1), (4,6), (4,1), (2,1), (0,6). The program cuts off one corner at a time. An **ear** is a triangle made of two walls and one cut. Then it glues the ears back in reverse order and paints.

{{trace: RARE-24/guards.trace.md}}

Read the last column from the bottom upwards. The final triangle gets all three colours. Each earlier ear adds one new corner, whose two neighbours already have paint. Only one colour is left for it.

![The comb room cut into seven triangles by six dashed diagonals, with corners painted red, blue and green. Red corners 1, 5 and 8 are cameras](img/02.svg)

Each colour appears three times here, so any of them gives three cameras. $\lfloor 9/3 \rfloor = 3$.

### The precise version

Corners are numbered $0$ to $n-1$ anticlockwise, with $n \ge 3$. A corner is **convex** when the walk turns left there. Turn direction is the [[GEO-01.02|orientation test]].

1. Keep the corners not yet removed in a circular list.
2. Find an ear tip $v$ with neighbours $a$ and $c$. It must be convex. No other listed corner may lie inside or on triangle $a v c$.
3. Record the triangle and remove $v$. Only $a$ and $c$ can change their ear status, so test them again.
4. Stop at three corners and record the last triangle.
5. Paint the last triangle $0, 1, 2$.
6. Take the records newest first. Paint each tip with $3$ minus the other two colours.
7. Return the smallest colour group.

{{code: RARE-24/fisk.hpp region=triangulate}}

The three `turn` tests ask whether $w$ is on the inner side of all three sides. Using `>= 0` counts the border as inside. That matters when a corner sits exactly on the proposed cut.

{{code: RARE-24/fisk.hpp region=colour}}

`3 - a - c` picks the missing number from $\{0,1,2\}$. No search is needed, and no graph is stored. The order of the ear records does all the work.

The reading and printing are short.

{{code: RARE-24/guards.cpp region=main}}

On the comb it prints `3`, then `1 5 8`.

### Why it works

> [!why] In one breath
> There is always an ear to cut. Gluing ears back never traps the painter. Every triangle then holds each colour once.

> [!hard] The first claim is the one people skip. Slow down here.

#### Every polygon can be cut

Take the lowest corner $v$, leftmost if tied, with neighbours $u$ and $w$. Both neighbours lie above it or to its right, so the angle at $v$ is below 180 degrees.

Suppose no other corner lies in the closed triangle $uvw$. A wall entering the triangle would have to cross side $uw$. With no corner inside, it must leave again, and only through $uw$. A straight wall cannot cross one line twice. So $uw$ is a diagonal.

Otherwise, choose the corner $x$ in the triangle that is **farthest from line** $uw$. Draw the line through $x$ parallel to $uw$. The small triangle between it and $v$ holds no corner beyond that line. A wall crossing segment $vx$ would have to enter and leave through the parallel line. That is impossible again. So $vx$ is a diagonal.

A diagonal splits the room into two smaller simple polygons. Repeat on each. The process ends at triangles, and there are $n-2$ of them.

#### There is always an ear

Look at any full triangulation with $n \ge 4$. There are $n-2$ triangles and $n$ walls. One triangle can hold at most two walls. If only one triangle held two, the walls counted would be at most $2 + (n-3) = n-1$. So at least two triangles are ears. After cutting one, the rest is a smaller simple polygon, and the argument repeats.

#### The painting never gets stuck

Argue backwards through the cuts. The last triangle is properly painted. Now suppose the polygon left after some cut is properly painted. Glue the ear $a v c$ back. The segment $ac$ is a wall of that smaller polygon, so it is a side of one of its triangles. Hence $a$ and $c$ already differ. The new corner $v$ belongs to no other triangle yet. It takes the third colour, and nothing else is disturbed.

#### The floor is covered

The triangles cover the room. Each has exactly one corner of the chosen colour. A triangle is **convex**: it contains every segment between its own points. So that camera sees the whole triangle. The three groups add to $n$, so the smallest has at most $\lfloor n/3 \rfloor$ corners.

On the comb, $3+3+3=9$, and each of seven triangles shows one red corner.

### Why you cannot promise fewer

The bound is not slack. Look at the three tips of the comb, A, B and C.

![Three shaded regions, one below each tooth tip A, B and C, reaching the floor. The regions do not overlap](img/03.svg)

A sightline from a tip must leave its tooth through the tooth's mouth. So each tip can be seen only from a narrow triangle below it. On the floor, A's region runs from $x=0$ to $2.4$, B's from $4$ to $6.4$, and C's from $8$ to $10$. No point is in two regions. Three tips need three cameras.

With $k$ teeth the room has $3k$ corners and needs $k$ cameras. A search over corner cameras confirmed this for two to five teeth. So $\lfloor n/3 \rfloor$ is sometimes required. It is rarely required for a particular room. A square gets one camera from the method, and one is right. The method promises a safe number, **not the smallest**.

### What it costs

The first ear tests take $O(n^2)$. Each cut repeats two $O(n)$ tests and walks to the next ear. That totals $O(n^2)$ time and $O(n)$ memory. A 3,000-corner comb or convex room took about a tenth of a second on the test machine.

Everything is integer arithmetic. With coordinates up to $10^8$ in size, each product stays below $10^{17}$, well inside `long long`. There are no tolerances to tune.

Faster triangulations exist. You will not need them at contest sizes.

The checking program did not trust the colours. For 3,000 random rooms it confirmed $n-2$ triangles with matching total area, and the bound. It also tested every half-step grid point of each floor for a camera that sees it. A grid test is a sample, not a proof. The proof is above.

### Example problem E1: lamps for a hall

> **Problem.** A hall's floor plan has up to 3,000 walls. Lamps may be hung only on corners. Light travels in straight lines. Light the whole floor using at most one third as many lamps as there are walls. Any valid choice is accepted.

**Read the clues.** "At most one third" is $\lfloor n/3 \rfloor$ in disguise. "Any valid choice" means nobody wants the optimum.

**What was tried.** Hanging lamps greedily, on the corner seeing most new corners, fails twice. It measures corners, not floor. And it gives no bound.

**Key observation.** Light every triangle of a triangulation. Fisk's colouring does that within the budget.

**Care points.** Check the order of the corners. If the signed area is negative, reverse the list and convert the answer's indices back.

The program above is the whole solution. On the six-corner room it picks corners 0 and 2, which do cover the dark patch.

### The sight test

Harder variants need to know whether two points see each other. This is where most wrong programs hide.

![A U-shaped room with three sightlines: one crossing walls, one running outside between two corners, one grazing a corner](img/04.svg)

A wall that **crosses** the sightline, with ends strictly on both sides, blocks it. That is the [[GEO-01.02|segment intersection test]]. It is not enough. The dashed line crosses no wall, yet its middle is outside.

So also cut the sightline at every corner lying on it. Between two cuts the line cannot change from inside to outside. Test the midpoint of each piece with [[GEO-01.05|point in polygon]]. Doubling all coordinates keeps midpoints whole.

{{code: RARE-24/geom.hpp region=visible}}

`contains` treats a wall point as inside. One call costs $O(n \log n)$ because of the sort.

### Variant: is one camera enough?

The set of points that see the whole room is called the **kernel**. A wall, walking anticlockwise, has the room on its left. The kernel is exactly the set of points on the left of, or on, **every** wall's line.

**Why.** Suppose $p$ is left of every line, and take any $q$ in the room. If the segment from $p$ to $q$ left the room, it would later come back through some wall. Coming back means going from the right of that wall's line to its left. A straight segment changes its side value steadily. So a rising value means $p$ was even further right, which is false. A path that only grazes corners is the limit of nearby ones. Conversely, let $p$ be strictly right of one wall. A point just inside that wall is then reached only through the wall from outside. So $p$ cannot see it.

So the question is whether some [[GEO-03.01|half-planes intersect]]. You need only yes or no. The kernel is bounded, so if it is not empty, its border lies on some wall line. Walk along each wall's line as $a + t d$. Every other wall gives one limit on $t$. If the limits leave a gap, or a single value, answer yes.

{{code: RARE-24/kernel.hpp region=kernel}}

Fractions are compared by cross multiplication, so a kernel made of one point is not lost. The cost is $O(n^2)$. Half-plane intersection does it in $O(n \log n)$ if you need that. This version matched a second method, which tries every crossing of two wall lines, on 5,000 random rooms.

![A six-corner room with a small shaded kernel that contains none of the corners](img/05.svg)

Notice this room, with corners (0,0), (1,2), (6,4), (2,3), (5,5), (0,5). One camera in the shaded region sees everything. No **corner** is in it. With corner cameras only, this room needs two.

<details class="answer">
<summary>Check: what is the kernel of a convex room?</summary>

The whole room. Every point of a convex polygon is left of or on every wall.

</details>

<details class="answer">
<summary>Check: the program says NO. Can two cameras still work?</summary>

Yes. NO only rules out one. Up to $\lfloor n/3 \rfloor$ may be needed.

</details>

### Variant: the fewest corner cameras, for corners only

Now the targets are just the $n$ corners. Build the **visibility graph**: join two corners when they see each other. You need the smallest set of corners such that every corner is in it or joined to it. That is a **minimum dominating set**, a form of set cover. With $n \le 20$, run [[DP-04.01|a DP over bitmasks]].

{{code: RARE-24/fewest.hpp region=fewest}}

The cost is $O(n^3 \log n)$ to build the sight sets and $O(2^n n)$ for the DP. On the comb it prints 3. On the six-corner room it prints 2, although one of its optimal pairs left the floor dark. That is the difference between watching corners and watching the floor.

> [!booknote] Which graph problem?
> [[book:CP4-2:282|Competitive Programming 4, Book 2 (p. 546 printed)]] lists this variant as minimum **vertex cover** of the visibility graph. That asks for a set touching every edge, which is a different thing. In a square all corners see each other. A vertex cover needs 3 of them, while 1 camera sees all. Use a dominating set.

<details class="answer">
<summary>Check: why does this not solve the floor version?</summary>

A set can see all corners and miss an area, as in the opening story. The floor version needs the regions each camera sees.

</details>

<details class="answer">
<summary>Check: n is 200. Now what?</summary>

The bitmask DP is impossible. Look for special structure, or read whether $\lfloor n/3 \rfloor$ cameras are accepted.

</details>

### Other shapes

These are published theorems, stated here without proof. If every wall is horizontal or vertical, $\lfloor n/4 \rfloor$ cameras always suffice (Kahn, Klawe and Kleitman). Finding the true minimum for general rooms is NP-hard. [[book:ADM:668|Skiena (p. 660 printed)]] points to work showing it may not even lie in NP.

### Where the picture breaks

The tiles suggest each camera looks after its own tile. Three things go wrong if you believe that.

- A camera sees beyond its triangles, so the colouring often uses more cameras than needed.
- The stickers need triangles to form a tree. A room with a pillar inside has a hole, and three colours may not suffice. The bound changes.
- A camera with limited range or a narrow view does not see its whole tile. The argument is then gone.

The sticker picture also suggests any painting order works. It does not. Only the reverse of the cutting order guarantees one free colour.

### Seven small failures, and two more

Each came from a deliberately damaged copy.

> [!watch] No "other corner" test
> On (5,0), (6,1), (4,1), (3,1) it recorded a triangle with zero or negative area. Convex is not enough for an ear.

> [!watch] Overlooking corners on the border
> A corner lies exactly on the line along which you want to cut. With `> 0` it does not count as inside, and the cut goes through it. The triangles then do not fit together. Include the border: `>= 0`.

> [!watch] Taking the largest colour group
> Room (0,4), (5,0), (6,6), (3,5) got 2 cameras, above $\lfloor 4/3 \rfloor = 1$.

> [!watch] Painting in cutting order
> Room (5,0), (5,1), (1,6), (1,5), (3,2) crashed. Neighbours had no paint yet, so the "missing colour" was not 0, 1 or 2.

> [!watch] No midpoint test
> In (5,4), (4,4), (4,5), (2,2) every corner was reported to see every other. Corners 0 and 2 do not.

> [!watch] Letting a touch block the view
> In the triangle (6,0), (6,6), (1,4) no corner saw anything. Only a proper crossing blocks.

> [!watch] Demanding a kernel with width
> Room (3,4), (2,3), (2,4), (0,3), (6,0), (5,5), (4,4) has one good point, (2,2). Using a strict comparison printed NO.

> [!watch] Corners listed clockwise
> The search for an ear asks "is this corner convex?", which means "a turn to the left". In a clockwise square every turn is to the right. No ear is found, and the loop never ends. Compute the signed area first, and reverse the list if it is negative.

> [!watch] Asking for the wrong kind of guard
> Join two corners if they see each other. "Every line has a guard at one end" is a harder demand than "every corner is a guard or sees one". In a square all corners see each other: the first demand needs 3 guards, the second only 1. Search for the smallest set that **reaches** all corners.

### A second pass by hand: the kernel

Take the L-shaped room with corners (0,0), (6,0), (6,2), (2,2), (2,6), (0,6). Walk its walls anticlockwise and write one condition for each: the room is on your left.

| Wall | You walk | Condition |
|---|---|---|
| (0,0) to (6,0) | east | $y \ge 0$ |
| (6,0) to (6,2) | north | $x \le 6$ |
| (6,2) to (2,2) | west | $y \le 2$ |
| (2,2) to (2,6) | north | $x \le 2$ |
| (2,6) to (0,6) | west | $y \le 6$ |
| (0,6) to (0,0) | south | $x \ge 0$ |

All six hold exactly on the square $0 \le x \le 2$, $0 \le y \le 2$. That square is the kernel. One camera anywhere in it sees both arms. Corner 0 lies in it, so here a single **corner** camera is enough too.

Only two of the six conditions did real work: the two walls meeting at the inner corner (2,2). A wall of a convex part never removes anything that the others keep. When you check an answer by hand, look at the corners where the walk turns right first.

> [!pause] Before reading on: predict
> A U-shaped room has two upright arms, joined along the bottom. Look only at the two walls that face each other across the gap, at $x = 3$ and $x = 6$. Can one camera see the whole room?

The left arm's inner wall goes north, so it demands $x \le 3$. The right arm's inner wall goes south, so it demands $x \ge 6$. No number does both. The kernel is empty and the answer is NO, after reading only two walls.

### Choosing the right question

Three statements can use almost the same words and need three different programs.

**A ceiling on the count.** "Place at most $\lfloor n/3 \rfloor$ cameras." You are being asked to build something, not to be optimal. Triangulate, colour and print the smallest group. In a fan, where every cut starts at corner 0, that corner gets a colour of its own, so the group has size 1. In the comb every group has size 3. The same code serves both.

**One watcher.** "Can a single camera watch the room?" This is a yes or no question about half-planes. No triangulation is needed. Do not test only the corners: the six-corner room with a small shaded kernel answers YES although every corner fails.

**An exact minimum.** "What is the fewest number of guards?" Read where guards may stand and what they must see. With corner guards, corner targets and very small $n$, search subsets. With the whole floor as the target, a corner-only check can accept a set that leaves a patch dark, so it answers a different question. With large $n$ and no special shape, expect that the intended solution is something else, such as walls that are only horizontal and vertical, or rooms built as a chain of rectangles.

A short checklist before coding saves the most time here. What is watched: floor, corners or listed points? Where may a camera go: corners, walls or anywhere? Is the number a ceiling or a minimum? Are the corners promised to be anticlockwise? Are three corners in a row allowed to lie on one line? Each answer changes a comparison or a whole method.

### Check yourself

**1. Explain.** Why is one camera per triangle enough to see that triangle?

<details class="answer">
<summary>Think about segments inside it</summary>

A triangle is convex. The segment from its corner to any of its points stays inside it, so inside the room.

</details>

**2. Predict.** A room has 14 corners. What number of cameras is always enough?

<details class="answer">
<summary>Divide and round down</summary>

$\lfloor 14/3 \rfloor = 4$. A particular room may need only one.

</details>

**3. True or false.** The method's answer is the minimum.

<details class="answer">
<summary>Try a square</summary>

False. It only promises the bound. Cut a convex hexagon along 0–2, 2–4 and 4–0. Every colour then appears twice, giving 2 cameras where 1 is enough.

</details>

**4. Compute.** A triangulated room has 11 corners. How many triangles and diagonals?

<details class="answer">
<summary>Count cuts</summary>

9 triangles and 8 diagonals: $n-2$ and $n-3$.

</details>

**5. Debug.** Your triangulation loops forever on one input. Name two causes.

<details class="answer">
<summary>Ask why no ear is found</summary>

The corners run clockwise, or the polygon is not simple, for instance with a repeated point.

</details>

**6. Justify.** Why is testing only $a$ and $c$ after a cut enough?

<details class="answer">
<summary>Which triangles changed?</summary>

Only their triangles have new corners. Another candidate could only be affected by losing $v$ as a blocker. A blocked triangle always contains a reflex or straight corner too. The convex $v$ is never the only one.

</details>

**7. Model.** "Can one sprinkler, placed anywhere in a fenced garden, reach all of it in straight lines?" What do you compute?

<details class="answer">
<summary>Name the region</summary>

Whether the kernel of the polygon is not empty: the set of all points from which every corner is seen. It is the intersection of the inner half-planes of all sides.

</details>

**8. Transfer.** Cameras may sit only on walls' midpoints. Does $\lfloor n/3 \rfloor$ still follow from this proof?

<details class="answer">
<summary>Look for the step that used corners</summary>

No. The colouring chooses corners. A new argument would be needed.

</details>

### Change one thing

Lower the comb's floor from $y=0$ to $y=-6$. The tooth tips stay where they were. Now the point (4.4, -6) sees **both** tip A and tip B. The three viewing regions overlap, so the lower-bound argument is gone. Corner cameras still need 3, by the exact search. A camera in the middle of the floor is no longer a corner camera, and that restriction now matters.

### What to remember

- Three colours on a triangulation give $\lfloor n/3 \rfloor$ cameras.
- Paint in the reverse order of cutting.
- Seeing all corners is not seeing the floor.
- One camera: every point left of every wall.
- The true minimum is hard. Read which question you were asked.
