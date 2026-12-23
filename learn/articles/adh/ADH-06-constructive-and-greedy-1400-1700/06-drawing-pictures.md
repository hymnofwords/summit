---
id: ADH-06.06
title: "Drawing pictures"
level: L4
hard: false
prereqs: [ADH-06.05]
cues: ["drawing pictures"]
---

> [!story]
> A sign painter must paint a skyline of columns with heights h1, h2, and so on. One brush stroke raises a stretch of **neighbouring** columns by exactly one unit. All columns start at height 0. What is the fewest number of strokes, and which strokes?
>
> Trying every set of strokes is hopeless: there are about n^2/2 possible stretches and the number of strokes can be large. The painter's trouble is that the numbers hide the shape.

Write 2, 4, 1, 3, 3 on paper and you see digits. Draw five bars and you see something else: a layered shape. Each horizontal layer of the shape is made of separate pieces, and each piece is one stroke.

### The picture

> [!picture] A layered cake seen from the side
> Slice the skyline into thin horizontal layers, one unit thick. A layer may break into several pieces where the skyline dips. Every piece needs its own stroke, and no stroke can cover two pieces, because a stroke is one unbroken stretch.
>
> | In the drawing | In the problem |
> |---|---|
> | a horizontal layer | height level |
> | one unbroken piece of a layer | one stroke |
> | a piece starting at column i | the skyline rising at i |
> | a piece ending at column i | the skyline falling after i |
> | the number of pieces | the answer |
>
> **Where the picture breaks:** a cake's pieces are cut after baking. Strokes are applied in any order, and a stroke may be painted before the one beneath it. The drawing shows the final result only.

![Columns of heights 2, 4, 1, 3, 3 cut into six horizontal strokes.](img/06.svg)

### The idea in plain words

Count the pieces. A new piece begins at column i exactly when the skyline rises: if column i is three units higher than column i − 1, three new pieces start there. Falls only end pieces. So the answer is the sum of all the rises, starting from height 0 on the left.

To list the strokes, keep the list of pieces that are still open. When the skyline rises, open new pieces at this column. When it falls, close that many, ending them just before this column.

### A tiny example by hand

Heights 2, 4, 1, 3, 3. Rises are +2, +2, then 0 for the fall, +2 and 0. So six strokes are expected. Which strokes finish at column 3, where the skyline drops from 4 to 1?

{{trace: ADH-06/06.trace.md}}

Three pieces finish there. The most recently opened close first, which is the same as cutting the top layers away. The pieces that stay open are the lowest ones.

### The precise method

1. Add a pretend column of height 0 at the end.
2. Walk left to right. Keep a stack of starting columns, one per open piece.
3. If the current height is larger than the stack size, push the current column that many times.
4. If smaller, pop until the sizes match; each popped start s gives the stroke from s to the previous column.

A **stack** is a list where you add and remove only at the same end, explained in [[DS-03.01]].

### Why it works

> [!why] A lower bound that the construction meets
> Show that no plan can do better than the sum of rises, then build a plan using exactly that many.

**Lower bound.** Each stroke starts somewhere. Look at columns i − 1 and i. The height at i minus the height at i − 1 equals the number of strokes starting at i minus the number ending at i − 1. So at least h[i] − h[i−1] strokes must start at i, if that is positive. Summing over all columns, the number of strokes is at least the sum of rises.

**Construction.** Our method starts exactly that many strokes at each column, never more. After processing column i the stack holds h[i] open pieces, so column i gets h[i] units of paint. Hence the built plan is correct and meets the lower bound, so it is optimal.

This two-part pattern, a bound and a matching construction, is how you prove minimality without searching.

### What it costs

Listing takes O(n + A) where A is the answer. With heights up to 10^9, A is far too large to list, but the **count** still costs only O(n). If a statement asks only for the count, do not build the strokes, and keep the sum in `long long`.

### The code

{{code: ADH-06/06.teach.cpp region=solve}}

{{code: ADH-06/06.teach.cpp region=main}}

The compact version uses `std::stack`.

{{code: ADH-06/06.contest.cpp region=solve}}

A checker replays every list on an empty wall. A breadth-first search over all reachable skylines on small inputs finds the true minimum, and both agree.

### Example problem E1: the hiker who goes up and comes down

A hiker leaves the foot of a hill at 8 in the morning and reaches the top at 6 in the evening. The next day they leave the top at 8 and reach the foot at 6. They walk at varying speeds and stop as they like. Is there a time of day when they were at the same spot on both days?

**Draw it.** Put time of day across the page and height up the page. Day one is a line rising from bottom left to top right. Day two is a line falling from top left to bottom right. Both span the same times. Two such lines must cross. The crossing is the time and place you asked about.

No equations, speeds or distances were needed. The same trick appears in contests: put time on one axis and position on the other, and meetings turn into crossings. It is the key to [[ADH-06.08]].

### Example problem E2: tiling a board with one hole

A board of side 2^k has one square missing. Cover the rest with L-shaped pieces of three squares.

**Draw the split.** Cut the board into four quarters. The hole lies in one of them. Place one L-piece at the centre so that it covers one square in each of the other three quarters. Now every quarter has exactly one square "missing", and each is a board of side 2^(k−1). Repeat.

The picture is the whole proof: it is induction you can see. The base case is a 2 × 2 board with one hole, which is exactly one L-piece. The number of pieces is (4^k − 1)/3, so an 8 × 8 board needs 21. The code is a short recursive function on a grid.

### A second check on the area idea

A drawing can also count. Add 1 + 3 + 5 + ... + (2n − 1) and you get n^2, because each odd number is an L-shaped border added around a square. Draw it once on squared paper and you will remember it without algebra.

### Worked example: arrows for a repeated number

Five cells, numbered 0 to 4, hold the values 1, 3, 4, 2, 2. All values lie between 1 and 4, so one is repeated. Find it without extra memory.

Draw an arrow from each cell to the cell whose number it contains: 0 to 1, 1 to 3, 3 to 2, 2 to 4, 4 to 2. The picture is a tail that runs into a ring. Two arrows arrive at the entrance of the ring, from 3 and from 4. So its number, 2, is the repeated value.

In the list you see nothing. In the drawing you see it at once, and two walkers of different speed find the entrance.

### Where the picture can mislead

A drawing is one example. Your sketch might have the dip at column 3, but a proof must cover any shape. Draw, form the idea, then say it in words that do not depend on your particular sketch. A sketch drawn with equal spacing can also suggest a symmetry that the numbers do not have.

### Pictures you can draw quickly

A problem rarely tells you which drawing to use. These four cover most cases, and each one takes under a minute.

- **Bars** for an array of heights or amounts. Look at the outline: where it rises, falls, has a peak.
- **A number line** for intervals. Draw each as a segment on its own row, and look for overlaps and gaps.
- **Time against position** for moving things, as in the hiker problem. A constant speed is a straight line, and a stop is a flat piece.
- **Dots and lines** for pairs that are related. Once drawn, you may see that it is a ring, a star or a tree.

Draw the smallest interesting case, not the sample if the sample is long. Mark what changes under one operation. In the skyline, one stroke adds a flat strip over neighbouring columns, so the drawing told us that the strokes are horizontal pieces. In the hiker problem, the two days became two lines, and a question about time became one about crossing.

### Why the L-tromino count is right

A board of side 2^k has 4^k squares. One is missing, so 4^k − 1 remain, and each piece covers 3. The number of pieces must therefore be (4^k − 1)/3. That is a whole number because 4 leaves remainder 1 on division by 3, so every power of 4 does too. For k = 1 it is 1, for k = 2 it is 5, and for k = 3 it is 21. The recursive construction uses 1 + 4 × (pieces for k − 1), which gives the same values: 5 = 1 + 4 × 1 and 21 = 1 + 4 × 5. Counting agreed with the picture, and each checked the other.

### Mistakes and misconceptions

> [!watch] Using the sum of the heights
> For heights 5, 5, 5 the sum is 15. Five horizontal strokes are enough, since each covers three squares. The sum counts squares; the question asks for strokes. Count only where a new stroke **begins**.

> [!watch] Forgetting the pretend column at the end
> For 2, 2 two pieces are open when the loop ends. Pieces are written down only when the skyline falls, so the output is empty although the count says 2. Add a column of height 0 behind the last one.

> [!watch] Starting at the first height instead of 0
> For 5, 5, 5 the differences inside are 0 and 0, and you print 0 strokes. The first column needs all its five. Set the height before column 1 to 0.

> [!watch] Counting the falls as well
> For 2, 4, 1, 3, 3 the rises are 2 + 2 + 2 = 6. With the pretend end the falls are 3 + 3 = 6 too, and you print 12. What rises must fall again, so you have counted every stroke at both ends.

> [!watch] Listing strokes when the heights are huge
> A single column of height 10^9 needs 10^9 strokes. The number is computed at once, the list never ends. Read what the output asks for. If only the count is wanted, never store pieces.

> [!watch] Showing only that your plan works
> A plan with six strokes proves "at most six". Someone may still find five. The other half: each rise needs its own new stroke, because one stroke starts in one column only. Both halves together prove "exactly six".

> [!watch] Letting a stroke run through a gap
> For 3, 0, 3 you may hope that the pieces continue behind the gap and answer 3. A stroke would have to paint squares above the skyline. At height 0 every piece ends, and three new ones begin: 6.

### Check yourself

**1. Fewest strokes for heights 5, 5, 5?**

<details class="answer">
<summary>Rises only</summary>

Five: the first column rises by 5, and after that nothing rises.

</details>

**2. For 3, 0, 3?**

<details class="answer">
<summary>Two separate blocks</summary>

Six: three rise from the start, and three more after the gap.

</details>

**3. What changes if strokes may also lower columns?**

<details class="answer">
<summary>Count the rises again</summary>

Nothing changes from a bare wall. Every stroke, up or down, shifts the step between columns at its two ends by one, so the rises still need one stroke each.

</details>

**4. Why does the L-piece go at the centre?**

<details class="answer">
<summary>Make four similar problems</summary>

It gives each empty quarter one filled square.

</details>

**5. In the hiker problem, what if the second day lasts from 9 to 5?**

<details class="answer">
<summary>Look at the drawing</summary>

The lines still cross, because the second day's times lie inside the first's, and the hiker's height goes from top to bottom.

</details>

**6. What picture helps with meetings of two movers?**

<details class="answer">
<summary>Two axes</summary>

Draw time to the right and the position upwards. Each mover becomes a line, and a meeting is a crossing: same time, same place. Speeds are slopes.

</details>

### Change one thing

Suppose a stroke may raise a stretch by any amount but no more than 2. A layer picture still works, but each piece now absorbs two layers. A rise of d now needs at least half of d strokes, rounded up. Add those up for a lower bound, then check whether any plan meets it. Draw the case 3, 3 first.

Next: change the question itself, in [[ADH-06.07]].
