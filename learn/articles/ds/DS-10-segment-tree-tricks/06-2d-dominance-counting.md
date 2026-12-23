---
id: DS-10.06
title: "2D dominance counting"
level: L5
hard: false
prereqs: [DS-07.02, DS-10.03, DS-10.05]
cues: ["count points inside a rectangle", "how many items are at most x and at most y", "count pairs where both coordinates are smaller", "dominance counting", "offline rectangle queries with a Fenwick tree", "sweep line with a tree on the other coordinate"]
---
> [!story] The talent register
> A scout keeps n players, each with a speed score and a skill score. A club asks: "how many players have speed at most 60 **and** skill at most 75?" Then another club asks the same kind of question with other numbers, thousands of times.

A point (x, y) **dominates** a point (a, b) when x ≥ a and y ≥ b. The club's question counts the players dominated by (60, 75). Scanning all n players for each question costs O(n) per question. With n = q = 2·10^5 that is 4·10^10 steps.

One condition is easy: sort by x, and the players with x ≤ X are the first few. Two conditions at once are harder. The trick is to let **time** handle one of them.

### The picture: pouring beads in order

> [!picture] A counting machine fed in x order
> Every player is a bead. Beads are dropped into a row of tubes, one tube per y value. You drop them in increasing order of x. When the next question wants x ≤ X, you first drop every bead with x at most X. Then you count the beads in the tubes up to Y.
>
> | At the machine | In the method |
> |---|---|
> | A bead | A point |
> | Which tube it falls into | Its y coordinate |
> | The dropping order | Increasing x |
> | A question | A corner (X, Y) |
> | "Drop all beads up to X" | Advance the pointer through sorted points |
> | "Count the tubes up to Y" | A Fenwick prefix sum |
>
> The picture has limits. They are listed under "Where the picture breaks".

![Six points on a grid with the quarter below and left of the corner (4, 2) shaded](img/06.svg)

### The idea in plain words

Sort the points by x, and the questions by X. Walk through the questions in that order. Before answering one, add to a tree over y all the points with x up to X. Then the tree holds exactly the points that satisfy the first condition. The second condition is a prefix count. A two-dimensional question has become a one-dimensional one, repeated.

This is the **sweep line**: a vertical line moves from left to right and, as it passes points, records them.

### A tiny example by hand

Six points: (1,3), (2,1), (2,4), (4,2), (5,5), (6,1). Four questions, already sorted by X: (2,3), (4,2), (5,4), (6,5).

{{trace: DS-10/06.trace.md}}

For the first question, only the three points with x ≤ 2 have been poured in, and two of them have y ≤ 3. The later questions reuse everything already poured and add only the new points.

> [!pause] Predict
> Before the question (4, 2) is answered, which new points are poured in?
>
> <details class="answer">
> <summary>Which x values are new?</summary>
>
> Only (4, 2). There is no point with x = 3, and the earlier three are already in.
>
> </details>

### The precise version

**Input.** n points and q corners (X, Y). **Output.** For each corner, the number of points with x ≤ X and y ≤ Y.

1. Collect all y values of the points and sort them. A point's **y slot** is the position of its y in this list. Equal y values share a slot.
2. Sort points by x, and question numbers by X.
3. Keep a Fenwick tree over y slots.
4. For each question in sorted order: add every not-yet-added point with x ≤ X. Then answer with the number of added points whose y ≤ Y, which is the prefix up to the last slot with value at most Y.
5. Print answers in the original order.

```pseudo
sort points by x, question ids by X
for id in sorted order:
    while next point exists and point.x ≤ X:
        add 1 at slot(point.y); advance
    answer[id] ← prefix(number of listed y values ≤ Y)
```

### Why it works

**The reason in one breath:** when question (X, Y) is answered, the tree holds exactly the points with x ≤ X, and the prefix picks out those of them with y ≤ Y.

The pointer only moves forward because the questions come in increasing X, so no added point ever needs removing. Every point with x ≤ X has been added by the loop condition, and no other point has, because the loop stops at the first larger x and the points are sorted. Among added points, those with y ≤ Y are exactly those whose slot lies in the prefix, since slots are ordered like y values.

Points with x equal to X must be added **before** answering, since "at most" includes equality. If a question wants x < X, change the loop test to a strict one.

### From corners to rectangles

To count points in x1 ≤ x ≤ x2 and y1 ≤ y ≤ y2, use four corners. Let F(X, Y) be the corner count. Then

$$\text{count} = F(x_2, y_2) - F(x_1-1, y_2) - F(x_2, y_1-1) + F(x_1-1, y_1-1)$$

In words: take everything up to the far corner, remove the strip left of the rectangle, remove the strip below it, and add back the corner removed twice. It is the same idea as for two-dimensional prefix sums in [[DS-02]].

The x1 − 1 works for integer coordinates. With real coordinates, use a strict "less than" instead.

### What it costs

Sorting is O((n + q) log(n + q)). Each point is added once, O(log n). Each question is one prefix, O(log n). Total O((n + q) log n) time and O(n + q) memory. For rectangles, q is multiplied by 4.

The answer is at most n, but a count of dominating **pairs** can be n(n − 1)/2, about 2·10^10 for n = 2·10^5. Use `long long`.

### The code

It reuses the Fenwick tree from [[DS-10.03]].

{{code: DS-10/dom.hpp region=sweep}}

{{code: DS-10/06.cpp region=main}}

It was compared with checking every point against every rectangle on 1,000 random inputs, plus 3 hand-made ones with repeated points, empty rectangles and coordinates of size 10^9.

`upTo(y)` uses `upper_bound`, so it returns the number of listed y values that are at most y. That number is also the length of the prefix to sum, so the same function serves both adding and asking.

### Example problem E1: who is outranked

**The statement.** For each of n players, count how many **other** players have both scores less than or equal to theirs.

**Idea.** Each player is both a point and a question. Ask for the corner at their own scores. The corner includes the player themselves, so subtract 1.

**Ties.** Two identical players each count the other. The formula handles this, because both points are added before either corner is answered. If the statement meant "strictly less in both", change the point test to x < X, and count y < Y by summing only slots below y.

**A small case.** Players (2,2), (2,2), (3,3): the answers are 1, 1 and 2.

### A diamond becomes a rectangle

A question that does not look like dominance: "how many points are within distance d of (a, b), where distance means |x − a| + |y − b|?" The region is a diamond, and the four-corner formula needs a rectangle.

Turn the picture by 45 degrees. Give every point new coordinates u = x + y and v = x − y. For two points, the larger of the changes in u and in v equals the change in x plus the change in y. So "within distance d" becomes: u is within d of a + b, **and** v is within d of a − b. That is a rectangle, and the sweep above answers it.

Check it on three points (0,0), (2,1) and (3,3), with centre (1,1) and d = 2. The distances are 2, 1 and 4, so two points count. In the new coordinates the points are (0,0), (3,1) and (6,0). The rectangle is u from 0 to 4 and v from −2 to 2. The first two points are inside and the third is not.

The lesson is to look for a change of coordinates that turns the region into independent conditions. Sums of two values up to 10^9 still fit in `int` only barely, so use `long long` if coordinates can be that large. The code above takes `int` points and would need widening.

### Offline or online?

The sweep needs all questions in advance. When each question must be answered before the next is known, use a merge sort tree over points sorted by x, holding y lists. Find the range of ranks with x ≤ X by binary search, then count y ≤ Y in that range with [[DS-10.04]]. That costs O(log² n) per question instead of O(log n).

Three conditions, x ≤ X, y ≤ Y and z ≤ Z, need one more layer, typically divide and conquer over time (CDQ) or a tree of trees. That is beyond this article. The pattern to remember: each extra condition costs either an extra logarithm or an extra trick.

The distinct-values count of [[DS-10.03]] is also a dominance count. Each index i becomes a point (i, prev(i)), and the question asks for l ≤ i ≤ r with prev(i) < l.

### Where the picture breaks

- **Beads cannot be taken out here.** The sweep only adds. Questions that need removal must be written as differences, as with rectangles.
- **Tubes are numbered by rank, not by height.** Two neighbouring tubes can differ hugely in y.
- **The beads arrive in a fixed order.** If points are added or deleted between questions, the order of x no longer matches the order of events. You then need the event order and the coordinates together, a harder problem.

### Mistakes and misconceptions

> [!watch] Strict where the statement says "at most"
> `point.x < X` drops points on the line. Smallest breaking case: one point (0, 0) and the corner (0, 0), which counts 0.

> [!watch] Subtracting x1 instead of x1 − 1
> Then points on the left edge are lost. Smallest breaking case: point (1, 1) in the rectangle [1, 1] × [1, 1], which counts 0.

> [!watch] Forgetting the fourth corner
> From everything up to (5, 4) you subtract the left strip and the lower strip. The points that lie in both have been subtracted twice. With three points in this corner the count is 3 too small, perhaps negative. Add the corner again.

> [!watch] Asking before the points are in
> The point (2, 1) and the question `X = 2`: if the question is answered first, the tree is still empty, and the result is 0 instead of 1. For equal `x`, insert the points first, and then answer.

> [!watch] Raw coordinates as indices
> A point with `y = -3` reads in front of the array, one with `y = 10^9` far behind it. Only the order of the values matters. Sort all `y` once, and use the position in this list. For a question use `upper_bound`, since its value need not occur.

> [!watch] Counting the asker as well
> "How many players are at most as good in both values?" The corner (3, 2) contains the player (3, 2) too. For three equal players each count is one too large. Subtract 1, but only if the asker itself is one of the points.

> [!watch] Printing in the order of `X`
> The questions were sorted for the sweep. If you print directly, the answer for the smallest `X` comes first. Carry the original number along with each question, as in [[DS-10.03]].

### Check yourself

**1. Count by hand.**
Points (1,1), (3,2), (2,5). How many satisfy x ≤ 2 and y ≤ 5?

<details class="answer">
<summary>Test both conditions</summary>

Two: (1,1) and (2,5). The point (3,2) has a larger `x`.

</details>

**2. Which points are poured for the question X = 0 when all x are positive?**

<details class="answer">
<summary>Read the loop test</summary>

None, because every point has `x > 0`. So the answer is 0.

</details>

**3. Why can we add points but never remove them?**

<details class="answer">
<summary>Look at the order of the questions</summary>

Questions are sorted by X, so each one needs everything the previous one needed, plus possibly more.

</details>

**4. True or false, with a reason.**
The sweep works if you sort by y and keep a tree over x.

<details class="answer">
<summary>Are the two coordinates treated specially?</summary>

True. The roles are symmetric: one coordinate gives the order of insertion, the other indexes the tree.

</details>

**5. Write the four corners for the rectangle [2, 4] × [1, 3].**

<details class="answer">
<summary>Remember the minus ones</summary>

F(4,3) − F(1,3) − F(4,0) + F(1,0).

</details>

**6. Explain it back.**
Why does a two-dimensional question become one-dimensional?

<details class="answer">
<summary>Which condition does time handle?</summary>

The sweep order makes the set of added points equal to those with x ≤ X, so only the y condition remains for the tree.

</details>

### Change one thing

Give every player a price, and ask for the **total price** of the players dominated by a corner. Add the price at slot(y) instead of 1. The sweep, the four-corner formula and the proof stay as they are. Sums, not maxima: a corner formula subtracts, so it cannot be used for "the best price in a rectangle". That needs the two-dimensional tree of [[DS-10.08]] or another technique.
