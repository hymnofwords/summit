---
id: GEO-04.07
title: "The area of a union of circles"
level: L8
hard: false
prereqs: [GEO-03.04, GEO-04.03, GEO-01.05]
cues: ["area covered by circles", "union of discs", "Green's theorem", "outline of overlapping circles", "perimeter of a union", "area covered at least k times"]
---

> [!story] The lawn sprinklers
> Several sprinklers stand on a lawn. Each one waters a full circle. How many square metres get wet?
>
> Adding the circle areas counts the overlaps twice. Subtracting the overlap of each pair removes too much where three circles meet. With 50 sprinklers, inclusion and exclusion is hopeless. But walk once around the edge of the wet area. That walk alone tells you the size.

### The picture

> [!picture] Walking around the wet area
> Keep the wet area on your left and walk along its border. The border consists of arcs, and each arc belongs to one circle.
>
> | On the lawn | In the program |
> |---|---|
> | the border of the wet area | arcs that lie in no other disc |
> | a part of a circle that lies in the wet | an interval in `hidden` |
> | the next piece of border | a gap between the hidden intervals |
> | the walked area | the sum of one formula over all arcs |

![Two overlapping discs: only the outer arcs belong to the outline](img/discs.svg)

### The idea in plain words

For a polygon you know the trick: go around the border and add up signed triangles between the origin and each edge ([[GEO-01.05]]). Parts outside the polygon are counted once with plus and once with minus, and disappear.

The same works for curved borders. Each piece of the border contributes the area that the arm from the origin to you sweeps over while you walk along it. So we need two things: **which arcs** belong to the border, and **how much** one arc contributes.

### A tiny example by hand

Two discs with radius 1, with the centres `(0, 0)` and `(1, 0)`. The circles cross at the angles ±60° as seen from the first centre. So the arc from -60° to 60° of the first circle lies in the second disc: hidden. 240° remain visible. By symmetry the same is true for the second one.

- First circle, centre at the origin: the swept area is a sector, `½ · (240° in radians) = 2.0944`.
- Second circle: the same sector, plus a correction because the centre is not at the origin: `2.0944 + 0.8660 = 2.9604`.

Together 5.0548. Check: two full discs minus the overlap is `2π - (2π/3 - √3/2) = 6.2832 - 1.2284 = 5.0548` ✓.

> [!pause] Which arcs of the third circle belong to the border if the third disc lies completely inside the first one?
>
> <details class="answer">
> <summary>Answer</summary>
>
> None. It adds nothing to the wet area, so the program skips it.
>
> </details>

### The precise version

For a circle with centre `(x, y)` and radius `r`, and the arc from the angle `α` to `β`, counter-clockwise, the contribution is

$$\tfrac{1}{2}\, r \,\bigl( r(\beta - \alpha) + x(\sin\beta - \sin\alpha) - y(\cos\beta - \cos\alpha) \bigr).$$

For each circle `i`:

1. Is it inside another disc? Then skip it. Of several equal discs, the first one stays.
2. For each other circle that crosses it, compute the hidden interval: the middle is the direction to the other centre, half the width is `acos((r² + d² - s²) / (2rd))`, with the other radius `s` and the distance `d`.
3. An interval that passes the angle 0 is cut in two.
4. Sort the intervals. Each gap is a visible arc. Add its contribution.

{{code: GEO-04/discs.main.cpp region=union}}

### Why it works

**Where does the formula come from?** While you walk, the arm from the origin to your position `(X, Y)` sweeps the area `½ ∫ (X dY - Y dX)`. This is the cross product of the polygon formula, with infinitely short edges. Put in `X = x + r cos t` and `Y = y + r sin t`. The product is `r² + x r cos t + y r sin t`, and integrating from `α` to `β` gives the formula. In textbooks this is a case of **Green's theorem**.

**Why are the gaps exactly the border?** A point of circle `i` lies on the border of the union if and only if no other disc contains it in its inside. Another disc hides one interval of angles. So the visible part is what is left after removing all the intervals.

**Why is the direction right?** The wet area lies inside circle `i`, on the left when you walk counter-clockwise. For holes in the wet area the arcs run around the hole the other way, seen from the hole. So holes are subtracted without any extra code.

**In one breath.** Find the visible arcs, sweep over each, and the signs do the rest.

### What it costs

Each circle looks at `n - 1` others and sorts at most `2n` intervals: `O(n² log n)` altogether. For `n = 1000` that is about 10 million steps. For `n = 5000` it needs a few seconds, and a first filter by distance helps a lot.

### Example problem E1: the wet lawn

> **Problem.** `n` sprinklers at integer points with integer radii are given. Print the watered area with an error of at most `10^-6`.
>
> Limits: `n ≤ 1000`, coordinates and radii up to `10^4`.
>
> Example: centres `(0,0)`, `(6,0)` and `(3,0)` with the radii 5, 5 and 1 give 134.714872. The small disc is completely inside.

**From first reading to a plan.** Only circles, one number, a tolerance: outline and formula. Would Simpson work too ([[GEO-03.09]])? Slices parallel to the `y` axis give the covered length in `O(n log n)` each. But the function has corners and vertical ends at each circle, and small circles are easily missed. The exact way is hardly longer.

**A second method for testing.** Cut the plane into vertical strips at all left and right ends and all crossing points. Inside a strip, no two arcs cross. So sort the arcs by height in the middle of the strip and add up the areas between the outer ones. It is slower, `O(n³ log n)`, but it uses completely different formulas. That makes it a good partner for random tests.

> [!pause] In random tests with small integer coordinates, which special cases occur all the time?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Equal discs, discs that touch from the outside or from the inside, equal centres with different radii, and three circles through one point. These are the cases in which programs fail, so small coordinates are good tests.
>
> </details>

### Example: the length of the border

"How long a fence does one need around the wet area?" Use the same arcs, with a different sum: `r (β - α)` for each visible arc. For the two discs above: two arcs with 240° each, so `2 · 4π/3 = 8.378`.

Holes have borders too. If only the **outer** fence is wanted, you have to walk along the arcs from crossing point to crossing point and keep only the outermost round trip.

### Example: areas covered at least k times

A sensor network needs each place to be seen by at least two sensors. How large is the area covered by at least `k` discs?

Count instead of hide. For each circle, sort the ends of all intervals and keep a counter of how many **other** discs contain the current piece. An arc on which exactly `c` other discs lie separates the region "covered `c` times" from "covered `c + 1` times". So it belongs to the border of the region "at least `c + 1` times".

Add the contribution of each arc to `area[c + 1]`. After the loop, `area[k]` is the area covered at least `k` times, for all `k` at once.

{{code: GEO-04/discs.main.cpp region=levels}}

**Check with the two discs.** The visible arcs have `c = 0`: `area[1] = 5.0548`. The hidden arcs have `c = 1`: `area[2] = 1.2284`. The sum is `6.2832`, the area of both discs ✓. This sum is a good test for any input: the areas "at least `k` times" add up to the sum of all disc areas.

Here a disc inside another one must not be skipped. It counts as a full interval `[0, 2π]` for the counter of the inner circle. For equal discs, let only the one with the smaller number contain the other.

### When something else is asked

| Question | Change |
|---|---|
| area of the **common** part of all discs | arcs on which all other discs lie: `area[n]` |
| circles and polygons mixed | visible pieces of edges too, with the polygon formula |
| union of rectangles | sweep line with a segment tree ([[GEO-02.04]]) |
| only two circles | the lens formula ([[GEO-03.04]]) |
| is a point covered? | compare squared distances, exact |

### Where the picture breaks

> [!picture] Where the walk misleads
>
> | The picture suggests | What is true |
> |---|---|
> | you walk around once, in one go | the program adds the arcs circle by circle, in any order |
> | the border is one closed line | there may be several islands, and holes in them |
> | the origin is somewhere on the lawn | it can lie anywhere; the swept areas outside cancel out |

### Mistakes and misconceptions

> [!watch] Equal discs
> Two discs with radius 1 lie at the same place. Each one says "I am completely inside the other", and both are skipped. The area is 0 instead of `π = 3.1416`. For equal discs, use the index as a tie rule: only the one with the smaller number survives.

> [!watch] The interval over the angle 0
> `atan2` returns angles from -π to π. An interval may start before 0 and end after it. Shift it by 2π and cut it in two.

> [!watch] `acos` of 1.0000000001
> For circles that touch, rounding can push the argument over 1. Then `acos` returns `nan`. Use `clamp`.

> [!watch] Forgetting the last gap
> After the last hidden interval there may be a visible arc up to 2π. The guard `{2π, 2π}` takes care of it.

> [!watch] Leaving out the correction by the centre
> In the small example, the second disc has its centre at `(1, 0)`. With `½ r² (β - α)` alone it adds 2.0944, and the total is 4.1888. The right values are 2.9604 and 5.0548. The formula measures a sector seen from the **origin**, so each other centre needs its extra term.

> [!watch] Large coordinates
> With centres near `10^9` and small radii, large numbers cancel each other, and digits are lost. Move the origin to the first centre, or handle each connected group on its own.

> [!watch] Testing with random real numbers only
> Random decimals almost never give two circles that touch, or that are equal. All your tests pass, and the judge's grid of unit circles fails. Use whole centres from 0 to 5 and radii from 1 to 3, where touching, equal and nested circles occur all the time.

### Check yourself

**1. Compute by hand.** One disc with radius 3 at `(10, 20)`. What do the correction terms contribute over the full circle?

<details class="answer">
<summary>Answer</summary>

Zero: sine and cosine have the same values at 0 and at 2π. The result is `½ · 9 · 2π = 9π`.

</details>

**2. Predict.** Two discs with radius 1 at the distance 2. What is hidden?

<details class="answer">
<summary>Answer</summary>

They touch in one point. Nothing is hidden, and the area is `2π = 6.283185`.

</details>

**3. True or false.** For each pair of circles, one hides an arc of the other.

<details class="answer">
<summary>Answer</summary>

False. They can be separate, touch from outside, or lie one inside the other.

</details>

**4. Find the bug.** The result is too small by exactly one disc whenever the input contains a sprinkler twice.

<details class="answer">
<summary>Answer</summary>

Both copies are skipped as "inside another disc". Only the later one may be skipped.

</details>

**5. Explain it back.** Why do holes need no special treatment?

<details class="answer">
<summary>Answer</summary>

The arcs around a hole belong to circles outside the hole. Walking counter-clockwise on these circles, you go clockwise around the hole. So its area is counted with a minus.

</details>

**6. What changes if.** the area between two given heights is wanted?

<details class="answer">
<summary>Answer</summary>

The border gets straight pieces along the two horizontal lines. Clip the arcs to the strip and add the straight pieces between them with the polygon formula.

</details>

**7. Estimate.** `n = 2000`. Is `O(n² log n)` fast enough for two seconds?

<details class="answer">
<summary>Answer</summary>

4 million pairs, each with an `atan2` and an `acos` at most, plus sorting: well below a second in most cases.

</details>

### Change one thing

The sprinklers are switched on one after the other, and after each step the wet area is asked. Predict whether the program has to start from zero.

No. A new circle only changes the arcs that it hides, plus its own arcs. Keep the hidden intervals of each circle in an ordered set and update the affected sums. For `n` up to about 300, starting anew each time is simpler: `O(n³ log n)`.

### Quick recap

- The area is the sum of one formula over the visible arcs.
- Per circle: collect the hidden intervals, cut at the angle 0, sort, and add up the gaps.
- Skip discs inside others, but keep one of several equal discs.
- Clamp the argument of `acos`.
- With a counter instead of "hidden", you get the areas covered at least `k` times.
