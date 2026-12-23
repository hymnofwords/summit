---
id: GEO-03.05
title: "Minimum enclosing circle (Welzl)"
level: L7
hard: false
prereqs: [GEO-03.04]
cues: ["minimum enclosing circle", "Welzl", "randomised incremental", "smallest circle containing all points", "facility location"]
---

> [!story] The smallest round table
> A group of people have fixed seats in a garden. A round roof is to cover all of them, and it is paid by its radius. Where do you put the pole, and how large must the roof be?
>
> A first idea: take the two people who sit farthest apart and put the pole in the middle. Often that works. But for three people in a triangle with equal sides, the third one gets wet. So sometimes **three** people decide the roof. Surprisingly, never more than three are needed.

### The picture: the roof hangs on two or three people

> [!picture] Who holds the edge?
> Most people sit somewhere under the roof and have no influence. Only those at the edge matter.
>
> | In the garden | In the program |
> |---|---|
> | the roof | the circle `k` with centre and radius |
> | a person sits dry | `holds(k, p)` |
> | a new person gets wet | this person must sit **at the edge** of the new roof |
> | two people hold the roof | the circle with their distance as the diameter |
> | three people hold it | the circle through three points |

![Three nested loops, rarely deep.](img/enclosing.svg)

### The idea in plain words

Let people come in one by one. If the new person is already covered, nothing changes. If not, we know something valuable: he or she must be at the edge of the new smallest circle. With this knowledge we begin again for the earlier people. After three such people the circle is fixed. In a random order, new people are rarely uncovered. That makes the method fast.

### A tiny example by hand

The points (0, 0), (4, 0), (2, 1):

{{trace: GEO-03/enclosing.trace.md}}

The third point has the distance 1 from the centre (2, 0). It is under the roof of radius 2.

> [!pause] Predict first
> What changes if the third point is (2, 4)?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Its distance from (2, 0) is 4, too far. Now three points hold the circle: the centre is (2, 1.5) and the radius 2.5.
>
> </details>

### The precise version

1. Shuffle the points. Begin with the circle around `p[0]` with the radius 0.
2. For each `i`: if `p[i]` is not covered, find the smallest circle of `p[0 … i−1]` **with `p[i]` at the edge**.
3. For that, start with radius 0 at `p[i]` and go through `j < i`. If `p[j]` is not covered, find the smallest circle of `p[0 … j−1]` with `p[i]` **and** `p[j]` at the edge.
4. For that, start with the circle on the diameter `p[i]p[j]` and go through `m < j`. If `p[m]` is not covered, take the circle through all three.

{{code: GEO-03/enclosing.teach.cpp region=solve}}

### Why it works

**There is only one smallest circle.** Suppose there were two with the same radius `r`. All points would lie in the common area. This lens fits into a smaller circle, whose diameter is the common chord. That is a contradiction.

**The new point is at the edge.** Let `K` be the smallest circle of the earlier points, and let `p` lie outside. Let `K'` be the smallest circle with `p`, and suppose `p` lies strictly inside. Move `K'` slowly towards `K`, always through the common points of both circles. All circles in between contain the common area and so all earlier points. Their radii are smaller than that of `K'`, and shortly after the start `p` is still inside. So `K'` was not the smallest one.

**The same argument** holds with one or two points already fixed at the edge. Three points fix a circle.

**In one breath.** Whoever is uncovered must be at the edge, and after three such points the circle is determined.

**Check on the tiny example.** (4, 0) was uncovered and gave the diameter; (2, 1) was covered. ✓

### What it costs

It looks like `O(n³)`. But with a random order: when is the point `i` uncovered? Only if it is one of the at most three points that hold the circle of the first `i` points. Each of these `i` points is equally likely to be the last one. So the probability is at most `3/i`.

The innermost loop costs `O(j)` and is entered with a probability of at most `2/j`. So the middle loop costs `O(i)` on average. It is entered with a probability of `3/i`. So each `i` costs `O(1)` on average, and altogether the expected time is `O(n)`. This kind of argument is called **backwards analysis** ([[PRB-03.02]]).

### Example problem E1: the radius

> **Problem.** Print the radius of the smallest circle that contains all points.
>
> Limits in the local tests: `n ≤ 8`; in contests up to `10^5`.
>
> Example: equal points give the radius 0.

**From first reading to a plan.** "Minimise the largest distance to all points" is this problem. "Minimise the **sum** of the distances" is a different one: see below.

**Testing.** Try each pair as a diameter and each triple as a circle, and take the smallest circle that covers everything.

{{code: GEO-03/enclosing.contest.cpp region=snippet}}

### All three loops at work

The order (0, 0), (4, 0), (2, 1), (2, 4), (1, 3):

| point `i` | covered? | what happens |
|:---:|:---:|---|
| (4, 0) | no | with (0, 0) as the diameter: centre (2, 0), radius 2 |
| (2, 1) | yes | nothing |
| (2, 4) | no | start again at (2, 4), see below |
| (1, 3) | yes | nothing |

For (2, 4), the earlier points are visited once more. (0, 0) is uncovered: the diameter from (2, 4) to (0, 0) gives the centre (1, 2) and the radius 2.24. Next (4, 0) is uncovered: the diameter from (2, 4) to (4, 0) gives the centre (3, 2). But now (0, 0) is outside again. So all three points hold the circle: centre (2, 1.5), radius 2.5. At last (2, 1) is covered.

Note that the radius only ever grows from line to line of the table. That is a good check with `assert` in a test version.

### Which triangles need three points?

For three points there is a simple rule. If the triangle has an obtuse or a right angle, the longest side is the diameter. If all angles are acute, it is the circle through all three corners.

- (0, 0), (6, 0), (0, 8): a right angle. Diameter 10, centre (3, 4), radius 5.
- (0, 0), (4, 0), (2, 1): obtuse at (2, 1). Radius 2.
- (0, 0), (4, 0), (1, 3): the squared sides are 16, 18, 10. The largest is smaller than the sum of the others, so it is acute. Centre (2, 1), radius `√5`.

In general: the smallest circle is the right one exactly when no half of its edge is free of points. If all points at the edge fit on less than a half circle, the roof can be moved and made smaller.

> [!pause] Quick check
> Four corners of a square are given. Which points hold the circle?
>
> <details class="answer">
> <summary>Answer</summary>
>
> All four are at the edge, but two opposite ones are enough.
>
> </details>

### A second method: walk towards the farthest point

If you do not trust yourself to write three loops, there is a method in five lines. Start anywhere. Repeat: find the farthest point and move the centre a little towards it, with a step that shrinks slowly. For example, begin with the step 0.1 of the distance and multiply the factor by 0.999 each time.

The result is accurate to about 4 to 6 digits after 10^4 rounds, and costs `n` per round. The function "largest distance" is **convex** in the position of the centre. So there are no wrong local minima. For the same reason, two nested ternary searches work as well: outside over `x`, inside over `y`.

Both also work in **three dimensions**, for the smallest sphere, where the exact method needs a fourth loop.

### Related questions

| Wanted | Method |
|---|---|
| smallest largest distance | this section |
| smallest **sum** of distances | geometric median: also convex, only numerical |
| smallest sum of **squared** distances | the mean of the points |
| smallest largest distance in Manhattan form | turn by 45°, then a bounding box ([[GEO-01.06]]) |
| circle with radius `r` that covers **most** points | sweep the angle around each point, `O(n² log n)` |
| largest **empty** circle | Voronoi corners ([[GEO-04.05]]) |

For the fifth row: if a best circle exists, it can be moved until some point lies at its edge. So for each point `p`, consider all circles of radius `r` through `p`. Each other point is covered for an interval of angles. Sort the ends of the intervals and count.

### Where the picture breaks

> [!picture] Where the garden differs
> The roof is held by few, but one does not know by whom.
>
> | The picture suggests | What is true |
> |---|---|
> | the two farthest people always decide | only if the third ones happen to be covered |
> | people at the edge are easy to recognise | with rounding errors one needs a tolerance |
> | the order of arrival does not matter | not for the result, but very much for the time |
> | each roof is held by three | often two are enough, for one person none |

### Mistakes and misconceptions

> [!watch] No shuffling
> The points are (1, 0), (2, 0), (3, 0) and so on. Each new one lies outside the circle found so far, and the outer case starts 100,000 times. In random order it happens only about 35 times. Each start looks at all earlier points again. Shuffle once before the loop.

> [!watch] No tolerance in `holds`
> The third point of a circle can lie 10^(−16) outside because of rounding. The loops then replace good circles by bad ones. With coordinates of 10^6, use a tolerance of about 10^(−7), not 10^(−12).

> [!watch] Three points on a line
> For (0, 0), (1, 0), (3, 0) no circle goes through all three, and the formula divides by 0. The smallest circle is held by the two outer points: centre (1.5, 0), radius 1.5. Take the widest pair in this case, as `three` does.

> [!watch] Starting the inner loop with the old circle
> In step 3 the circle must start anew at `p[i]`. With the old circle, `p[i]` is not at its edge.

> [!watch] The centre of gravity as the centre
> For (0, 0), (0, 0), (0, 0), (4, 0) it is (1, 0). The right centre is (2, 0).

> [!watch] Half the diameter of the point set
> For a triangle with equal sides 2, that gives the radius 1. The right one is `2/√3 ≈ 1.155`.

> [!watch] `shuffle` with a fixed seed in hacking rounds
> With the seed 12345, your "random" order is the same in every run. An opponent who can read your code computes it and builds an input that is bad for exactly this order. Use `chrono::steady_clock::now().time_since_epoch().count()` as the seed. While testing, a fixed seed is useful.

### Check yourself

**1. Compute by hand.** The points (0, 0), (10, 0), (5, 5)?

<details class="answer">
<summary>Answer</summary>

Centre (5, 0), radius 5. The angle at (5, 5) is a right angle, so the longest side is the diameter.

</details>

**2. Predict.** 10^5 random points: about how many times is the outer "not covered" case entered?

<details class="answer">
<summary>Answer</summary>

At most `Σ 3/i ≈ 3·ln(10^5) ≈ 35`.

</details>

**3. True or false.** The smallest circle always passes through the two points with the largest distance.

<details class="answer">
<summary>Answer</summary>

False. In the triangle (0, 0), (4, 0), (1, 3) it does, but in general the farthest pair may even lie inside.

</details>

**4. Compute by hand.** The largest radius for points with a diameter of 2 (the greatest distance)?

<details class="answer">
<summary>Answer</summary>

`2/√3`, for the triangle with equal sides (Jung's theorem).

</details>

**5. Find the bug.** In the innermost loop, a program sets `k = two(p[i], p[m])` for an uncovered `p[m]`.

<details class="answer">
<summary>Answer</summary>

Then `p[j]` is no longer at the edge and may even be uncovered. At this depth, two points are already fixed, so the third one fixes the circle: `three(p[i], p[j], p[m])`.

</details>

**6. What changes if.** a new point is added and the radius is asked after each one?

<details class="answer">
<summary>Answer</summary>

The order is given then. The expected time is no longer guaranteed. Keep only the hull points, and for each new uncovered point run the search anew.

</details>

**7. Explain it back.** Why is the probability at most `3/i`?

<details class="answer">
<summary>Answer</summary>

At most three of the first `i` points hold their circle. The last one in a random order is one of them with a probability of at most `3/i`.

</details>

### Change one thing

The roof is a **square** with sides parallel to the axes. Predict the solution.

Then only the extreme coordinates count: the side is `max(maxX − minX, maxY − minY)`. That needs one pass and no chance at all.

### Quick recap

- The smallest circle is unique and held by two or three points.
- An uncovered new point lies at the edge of the new circle.
- Three nested loops in random order: `O(n)` expected.
- Tolerance in the test, special case for points on a line.
- Numerical alternative: the largest distance is a convex function.
