---
id: GEO-03.06
title: "Sorting by polar angle"
level: L7
hard: false
prereqs: [GEO-03.05]
cues: ["polar angle sort", "sort by angle without atan2", "half plane then cross product", "angular sweep", "exact angle comparison"]
---

> [!story] The lighthouse beam
> A lighthouse beam turns once round. Which ship is lit first, which one next? A sailor would measure angles with an instrument. A program could use `atan2`. But two ships that are far away and nearly in the same direction may get the same rounded angle.
>
> The order can be found without any angle. It takes a simple question, "upper or lower half?", and one cross product. All of it runs in whole numbers, so it is exact.

### The picture: two halves of a dial

> [!picture] Beam and half-planes
> Within a half turn, the cross product says which of two directions comes first. So divide the circle into two halves.
>
> | At the lighthouse | In the program |
> |---|---|
> | the start of the beam | the positive x-axis |
> | the first half turn | angles from 0° up to, but without, 180° |
> | the second half turn | `lower(a)` is true: 180° up to 360° |
> | "which ship comes first?" | the sign of `a.x·b.y − a.y·b.x` |
> | two ships in one line | cross product 0: the nearer one first |

![Exact with integers.](img/polar.svg)

### The idea in plain words

If `b` can be reached from `a` by a left turn of less than 180°, the cross product `a × b` is positive. For two directions in the **same half**, the turn is always less than 180°. So the sign decides. For directions in different halves, the half decides.

### A tiny example by hand

{{trace: GEO-03/polar.trace.md}}

(1, 0) belongs to the first half (angle 0°), and (−1, 0) to the second one (180°).

> [!pause] Predict first
> Where does (−3, 1) stand: before or after (−1, 0)?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Before. `y > 0`, so it is in the first half, at about 162°.
>
> </details>

### The precise version

For points other than the origin:

`lower(a)`: `a.y < 0`, or `a.y = 0` and `a.x < 0`.

Compare `a` and `b`:
1. If `lower(a)` and `lower(b)` differ, the one in the first half comes first.
2. Otherwise let `c = a × b`. If `c ≠ 0`, `a` comes first exactly when `c > 0`.
3. Otherwise they lie on the same ray. The nearer one comes first.

{{code: GEO-03/polar.teach.cpp region=solve}}

**A longer example.** (1, 2), (−3, 1), (2, −1), (−1, −1), (2, 4), (0, −5), (3, 0). First half: (3, 0), (1, 2), (2, 4), (−3, 1). Second half: (−1, −1), (0, −5), (2, −1). The points (1, 2) and (2, 4) are on one ray, the nearer one first.

### Why it works

**The cross product.** `a × b = |a|·|b|·sin(angle from a to b)`. For angles strictly between 0° and 180°, the sine is positive.

**The same half.** Each half contains the angles of an interval of the length 180° **without** its end. So two directions in it differ by less than 180°.

**A valid order for `sort`.** The rules compare first the half, then the angle, then the length. That is a comparison of three keys one after another, so it is consistent: no cycles, and nothing is smaller than itself. The third rule is needed so that "equal" means "same point".

**Why not four quarters?** Four quarters also work, but they need more cases and give nothing in return. Within a quarter the sine is positive as well. So the only gain would be a few cross products saved.

**In one breath.** First the half, then the turning direction, then the distance.

**Check on the tiny example.** (1,0) × (0,1) = 1 > 0 ✓, and (−1,0) × (0,−1) = 1 > 0 ✓.

### What it costs

Sorting costs `O(n log n)` comparisons with 2 multiplications each. For coordinates up to `2·10^9`, the products reach `4·10^18` and their difference `8·10^18`: it just fits into 64 bits.

### Example problem E1: the order of the ships

> **Problem.** Sort points other than the origin counter-clockwise, starting at the positive x-axis; on the same ray the nearer one first.
>
> Limits in the local tests: `n ≤ 10`.
>
> Example: coordinates up to `10^9` are still compared exactly.

**From first reading to a plan.** Fix the start, the direction and the rule for equal angles. The statement says all of this, sometimes in a half-sentence.

**Testing.** For small coordinates, sorting by `atan2` is exact enough for a comparison.

{{code: GEO-03/polar.contest.cpp region=snippet}}

### Two pointers around the circle

Let the directions be sorted in a list of length `n`. For each `i`, let `j` run on as long as the direction `j` is less than 180° to the left of `i`. When `i` moves on by one, `j` never has to go back. So both together go round at most twice.

An example with (3, 1), (1, 2), (−2, 1), (−1, −2), (2, −3), already in order:

| `i` | to the left within 180° | `k` | triangles that begin here |
|:---:|---|:---:|:---:|
| (3, 1) | (1, 2), (−2, 1) | 2 | 1 |
| (1, 2) | (−2, 1) | 1 | 0 |
| (−2, 1) | (−1, −2), (2, −3) | 2 | 1 |
| (−1, −2) | (2, −3), (3, 1) | 2 | 1 |
| (2, −3) | (3, 1), (1, 2) | 2 | 1 |

(1, 2) and (−1, −2) are exactly opposite, so neither counts for the other. The sum of the last column is 4. There are 10 triangles in all, so 6 contain the origin, with contact counted as "contains".

Two details decide about right and wrong. First, `j` must not run past `i` itself: stop after `n − 1` steps. Second, for `i = j` move `j` on by one first, or `k` becomes negative.

### What the order is used for

**Count triangles that contain the origin.** Count the others: a triangle does **not** contain it if its three corners fit in an open half turn. For each point `i`, let `k` be the number of points at less than 180° to its left. Then `k(k − 1)/2` triangles have `i` as their first corner. Subtract the sum from `n(n − 1)(n − 2)/6`. The numbers `k` come from two pointers: `O(n log n)`.

**By hand:** four points at 0°, 90°, 180°, 270° (with no contact allowed to count as outside). For the first: only 90° is at **less** than 180°, `k = 1`, so there are 0 triangles. The same for all. So all 4 triangles contain the origin, at least on their edge ✓.

**Lines through many points.** For each point `p`, sort all others by their direction from `p`. Equal directions stand side by side. So one finds the largest number of points on a line, right angles and the like in `O(n² log n)`.

**Visibility.** What does somebody at the origin see? The ends of the walls are events, sorted by angle. A set contains the walls that the beam meets at present, sorted by distance. The nearest one is seen. That is a sweep line that turns ([[GEO-02.03]]).

**Half-planes and Minkowski sums** need the same order for edges ([[GEO-03.01]], [[GEO-03.03]]).

> [!pause] Quick check
> How do you go on with two pointers after the last point?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Go round: use the index modulo `n`, or append the list once more. The cross product decides whether the difference is still under 180°.
>
> </details>

### Sorting without a common origin

**Around a point p:** subtract `p` first. The differences can be twice as large. Watch the limits.

**All points in a half-plane:** if the pivot is the lowest point (for ties the leftmost), all others lie in the first half. Then the cross product alone is enough. That is the first step of Graham's scan ([[GEO-02.01]]).

**With the index kept.** Often you need to know afterwards which ship was which. Sort pairs of point and index, or sort a list of indices with a comparison that looks into the array of points. The second way moves less memory.

**Directions without a sign:** if the lines matter and not the rays, turn each vector so that `lower` is false. Then opposite directions become equal.

**As a key for a map:** divide `(x, y)` by `gcd(|x|, |y|)`. Equal directions give equal pairs. That makes it possible to count them with a hash map, without sorting.

**Several beams at once.** For a sweep with intervals of angles, for example "between 350° and 20°", split the interval at 0° into two. Then every interval begins before it ends, and the usual counting with +1 and −1 works.

**A different start angle.** If the beam begins at the direction `s`, replace `lower(a)` by: `s × a < 0`, or `s × a = 0` and `s·a < 0`.

### Where the picture breaks

> [!picture] Where the beam differs
> A real beam has a width, and it turns for ever.
>
> | The picture suggests | What is true |
> |---|---|
> | one goes on turning | the list has a beginning; the last and the first are neighbours too |
> | the lighthouse is also on the chart | the origin has no direction; it must be removed or treated separately |
> | opposite ships can be compared | the cross product is 0 for 180° as well; only the half separates them |
> | nearly equal means equal | with whole numbers, the smallest differences are exact |

### Mistakes and misconceptions

> [!watch] Only the cross product
> With (1, 0), (−1, 1), (−1, −1): `a < b`, `b < c`, but `c < a`. This is a circle, not an order. `std::sort` may then read outside the array and crash.

> [!watch] `y >= 0` as the first half
> Then (−1, 0) counts as the first half together with (1, 0). Their cross product is 0, and they are treated as equal directions.

> [!watch] The origin in the list
> (0, 0) has no direction. Its cross product with every vector is 0, so it counts as "equal" to all, while the others differ among each other. The sort may then give any order, or crash. Take such points out first and count them separately.

> [!watch] Comparing by the slope `y/x`
> (1, 1) and (−1, −1) have the same slope 1, but opposite directions. And (0, 5) divides by 0. In whole numbers it is worse: 1/2 and 1/3 are both 0. Use the half first and then the cross product.

> [!watch] `<=` in the comparison
> `std::sort` requires that nothing comes before itself. With `<=` the behaviour is undefined, and often it crashes for many equal elements.

> [!watch] `atan2` for large numbers
> (10^9, 10^9 − 1) and (10^9 − 1, 10^9 − 2) differ by about 5·10^(−19). As `double` values, both angles are the same.

> [!watch] Forgetting the ties
> Seen from the pivot, (1, 1) and (3, 3) lie on one ray. If the farther one comes first, a hull that removes points in a straight line throws (3, 3) out when (1, 1) arrives. A real corner is lost. Sort equal directions by distance, the nearer one first, and check the last ray separately.

### Check yourself

**1. Compute by hand.** Sort (0, 1), (−1, 0), (1, −1), (1, 1).

<details class="answer">
<summary>Answer</summary>

(1, 1) 45°, (0, 1) 90°, (−1, 0) 180°, (1, −1) 315°.

</details>

**2. Predict.** What does the comparison give for (2, 2) and (1, 1)?

<details class="answer">
<summary>Answer</summary>

The same half, cross product 0, lengths 8 and 2 (squared): (1, 1) first.

</details>

**3. True or false.** Two vectors with the cross product 0 have the same direction.

<details class="answer">
<summary>Answer</summary>

False. They may be opposite, or one may be the zero vector.

</details>

**4. Find the bug.** A program sorts clockwise by reversing the finished list.

<details class="answer">
<summary>Answer</summary>

The angles are right, but on each ray the farther point now comes first, and the start is no longer the positive x-axis.

</details>

**5. What changes if.** you need the smallest angle between any two of the vectors?

<details class="answer">
<summary>Answer</summary>

Sort, then compare only neighbours, including the last with the first.

</details>

**6. Compute by hand.** The key of (−6, 9) in a map of directions?

<details class="answer">
<summary>Answer</summary>

(−2, 3). Divide both numbers by their gcd, 3, and keep the signs.

</details>

**7. Explain it back.** Why are two halves enough, not four quarters?

<details class="answer">
<summary>Answer</summary>

The cross product decides correctly for all differences under 180°. Two halves guarantee exactly that.

</details>

### Change one thing

You want to know how many points are at most 90° to the left of each point. Predict the test in the two-pointer loop.

`a × b ≥ 0` and `a·b ≥ 0`, with the scalar product as the second condition. Both together mean an angle from 0° to 90°.

### Quick recap

- First the half, then the cross product, then the distance.
- Exact in whole numbers, no `atan2`.
- 180° belongs to the second half; the origin does not belong in the list.
- After sorting: two pointers around the circle.
- For equal directions as keys: divide by the gcd.
- For a pivot at the lowest point, all directions lie in the first half, and the cross product alone sorts them.
- Test with opposite points, with several points on one ray, and with points on both axes.
