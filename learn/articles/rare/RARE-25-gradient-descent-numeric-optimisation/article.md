## The 60-second version

You must find the best **point**, not the best number: the place that minimises total distance, the centre that minimises the farthest distance, the two or ten parameters that minimise an error. The answer is accepted within a tolerance.

First ask whether the function is **convex**: a bowl with no dents. Distances are convex, and so are sums with non-negative weights and the largest of several convex functions. On a convex function, a point that no small move improves is a best point.

With two or three unknowns, **nest ternary searches**: for each `x`, search for the best `y`, then search over `x`. It needs no slopes, copes with tips and creases, and has nothing to tune. With many unknowns, **walk downhill**: compute the gradient, step against it, keep the step only if the value dropped enough, and shrink it if not.

The classic bugs are a fixed step that is too long, a stride that shrinks too fast, division by a zero distance, and trusting four compass moves on a function with creases.

## Use this when

- The statement asks for a real-valued best position and accepts an error such as 10⁻⁶.
- It mentions the smallest total distance, the smallest largest distance, or the least squared error.
- The unknowns are two or more real numbers, and no formula presents itself.
- Ternary search would work if only there were one unknown. See [[SRC-08.02]].
- The constraints are small on the dimension (2 or 3) and moderate on the data (`n` up to a few thousand).
- You can argue that the function is convex in all unknowns together, not only in each one separately.

Look for something else first when the best point has a formula or an exact algorithm. The squared-distance sum is smallest at the average. The separate medians solve total **axis** distance, `|dx| + |dy|`. The smallest enclosing circle has an exact method in [[GEO-03.05]]. A question whose answer is yes or no as a value grows is binary search, as in [[SRC-03.04]].

Leave the method alone when the function has many separate dips. Downhill walking will find one of them and tell you nothing about the rest.

## When you're stuck on a problem like this

**What are the unknowns?** Write them down and count them. One means ternary search. Two or three mean nesting. More means a gradient walk, or a sign that you have chosen clumsy unknowns.

**What is the value of one candidate, and what does it cost to compute?** Write that function first and test it by hand on two points. Everything else calls it.

**Is it convex?** Build it from pieces you trust: a linear expression, its absolute value, a distance, a maximum of convex pieces, a sum with non-negative weights. A product, a minimum of pieces, or a square root of a distance breaks the chain.

**Where does it have tips or creases?** Distances have tips on their points. Maxima have creases where two terms tie. These decide whether a gradient walk or a compass search is safe.

**Is there a fence?** A convex region is fine. Give it to the nested search as its ranges, or project after each gradient step. Never solve without the fence and clamp afterwards.

**Is the value or the position asked?** The value is far easier to get accurately.

**How will you know you are right?** Compare with a different method on tiny random inputs. A dense grid catches gross errors. An exact method, when one exists, catches subtle ones. If the answers differ, print both points and evaluate the function at each: the lower one is closer to the truth.

## Cheat card

**Convex:** chord never below the graph. Local minimum = global minimum.

**Nested ternary (2 unknowns).** Outer on `x`; `g(x)` = inner ternary over `y`. 80 rounds each. Cost about 25,600 · n.

**Gradient walk.** `u = −∇f / |∇f|`. Accept length `t` if `f(p + t u) ≤ f(p) − 0.5 · t · |∇f|`. Halve on failure, double after success. Stop when slope or stride is tiny.

**Sum of weighted distances.** `−∇f` = sum of `w` times unit vectors towards the points. At a data point of weight `w`: optimal if the other pulls have length at most `w`.

**Largest distance, many dimensions.** At step `k`, move `1/(k+1)` of the way to the farthest point. Keep the best radius. Accuracy about 1% after thousands of steps.

| Symptom | Likely cause |
|---|---|
| answer grows or becomes `inf` | step too long |
| stops far from the answer | stride shrinks too fast |
| `nan` | zero distance used as a divisor |
| stuck beside a crease or a point | only axis moves |
| different answers from different starts | function is not convex, or stopping too early |
| position wrong, value right | flat bottom; usually allowed |

### Book shelf

- [[book:CP4-2:325|CP4 Book 2 §9.33 (p. 589 printed)]] shows the four-direction shrinking search on total distance, and names three practice problems to try yourself. The lesson adds where that search can stall.
- [[book:CLRS:1317|CLRS §33.3, Gradient descent]] gives the fixed-step method, the `R L / √T` theorem, projection onto a convex region, and least-squares fitting.

Ideas you may want to revisit: convex shapes in [[SRC-08.01]], golden-section search in [[SRC-08.03]] and binary search on real numbers in [[SRC-03.04]].

### Practice assignment

Three tasks. Each asks only for the smallest **value**, so any best point will do. Answers within a relative or absolute error of 10⁻⁶ are accepted.

#### Task 01 · The hall inside the field

A hall must be built inside a rectangular field with corners `(x1, y1)` and `(x2, y2)`, edges included. There are `n` households, each with a position and a number of people. Choose the site so that the total straight-line distance walked, counted once per person, is as small as possible. Households may lie outside the field.

**Input.** `n x1 y1 x2 y2`, then `n` lines `x y w`. All values are integers.

**Output.** The smallest total, with at least 6 decimals.

**Constraints.** 1 ≤ n ≤ 1,000, −1,000 ≤ coordinates ≤ 1,000, x1 ≤ x2, y1 ≤ y2, 1 ≤ w ≤ 100.

**Sample input**

```input
3 0 0 10 10
2 2 1
8 2 1
5 9 1
```

**Sample output**

```output
12.196152
```

The free best point for these three houses already lies inside the field, so the fence changes nothing here.

<details class="spoiler">
<summary>A hint for task 01</summary>

The fence gives you the two search ranges.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

A field that keeps the hall away from both households:

```input
2 5 5 9 9
0 0 1
10 0 1
```

```output
14.142136
```

A far-away household and a tiny field:

```input
1 0 0 1 1
100 50 3
```

```output
331.387990
```

A field that is only a line segment:

```input
3 -5 3 5 3
-4 0 1
4 0 5
0 8 2
```

```output
35.048713
```

</details>

<details class="spoiler">
<summary>Task 02 · The mast and the slowest village</summary>

One radio mast serves `n` villages. A signal reaches village `i` after travelling the straight distance from the mast, and then needs `e_i` more units inside the village. Place the mast anywhere so that the **last** village to receive the signal receives it as early as possible.

**Input.** `n`, then `n` lines `x y e`.

**Output.** The smallest possible value of the largest `distance + e`, with at least 6 decimals.

**Constraints.** 1 ≤ n ≤ 1,000, −1,000 ≤ x, y ≤ 1,000, 0 ≤ e ≤ 1,000.

**Sample input**

```input
3
0 0 0
10 0 0
5 2 1
```

**Sample output**

```output
5.000000
```

Villages at (0, 0) and (10, 0) force at least 5. The point (5, 0) gives 5 to both, and only 3 to the third village.

<details class="spoiler">
<summary>A hint for task 02</summary>

The largest of several convex functions is still convex, but it is full of creases.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

A single village:

```input
1
3 4 7
```

```output
7.000000
```

One village so slow that the mast moves onto it:

```input
3
0 0 20
1 1 0
-5 2 0
```

```output
20.000000
```

Two villages with different delays:

```input
2
0 0 0
8 0 4
```

```output
6.000000
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · Free walking circles</summary>

A bus stop serves `n` estates. Estate `i` has a centre, a radius `r_i` and `w_i` residents. Its residents need no bus pass if the stop is within distance `r_i` of the centre. Otherwise each of them pays for the distance beyond `r_i`. Place the stop to make the total payment smallest.

**Input.** `n`, then `n` lines `x y r w`.

**Output.** The smallest total of `w · max(0, distance − r)`, with at least 6 decimals.

**Constraints.** 1 ≤ n ≤ 1,000, −1,000 ≤ x, y ≤ 1,000, 0 ≤ r ≤ 100, 1 ≤ w ≤ 100.

**Sample input**

```input
3
0 0 2 1
10 0 2 3
5 8 1 1
```

**Sample output**

```output
13.053075
```

<details class="spoiler">
<summary>A hint for task 03</summary>

Check that `max(0, distance − r)` is convex before choosing a method. The bottom may be a whole region.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

Circles that overlap, so nobody pays:

```input
2
0 0 5 2
6 0 5 2
```

```output
0.000000
```

Three estates with radius 0 on a line:

```input
3
0 0 0 1
4 0 0 1
9 0 0 1
```

```output
9.000000
```

Two small circles far apart:

```input
2
0 0 1 1
20 0 3 1
```

```output
16.000000
```

</details>

</details>

### Where to return if you get stuck

- Task 01: "Staircase step 3" for nesting, and "Change one thing" for the fence.
- Task 02: "The idea in plain words", then the crease in "Where the walk goes wrong".
- Task 03: "The first attempts, and their price" for convexity, then "Staircase step 3".
