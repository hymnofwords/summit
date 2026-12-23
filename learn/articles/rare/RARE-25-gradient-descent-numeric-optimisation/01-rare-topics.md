---
id: RARE-25.01
title: "Walking downhill: gradient descent"
level: L8
hard: true
prereqs: [ALG-04, SRC-08]
cues: ["gradient descent", "geometric median", "minimise the sum of distances", "Fermat point", "minimise the largest distance", "best point in the plane", "answer within 1e-6", "local search with shrinking step", "nested ternary search"]
---

> [!story] Where should the well go?
> Three houses stand at (0, 0), (8, 0) and (1, 6). The village will dig one well. Every household walks to it in a straight line, and you want the three walks to add up to as little as possible.
>
> The first guess is the average of the three positions, (3, 2). The walks add up to about 13.463. A second guess takes the middle x and the middle y separately, giving (1, 0). That is worse, at 14.000. The real best is 13.272, at a point near (1.966, 1.837). No formula with the coordinates of the houses in it falls out easily.

You can search for a best number on a line with the ternary search of [[SRC-08.02]]. Here the unknown is a **point**: two numbers at once, and in other problems ten. This lesson is about searching in that larger space when the function has a helpful shape.

You will learn one method that walks downhill (**gradient descent**) and one that nests the searches you know. You will also learn exactly when each of them lets you down.

The task in general: you have a function `f` of a point, such as total walking distance. Print the smallest value of `f`, within a tiny tolerance. The tolerance is the gift that makes this possible, since an exact answer is usually not available.

### The first attempts, and their price

A grid is the honest first try. Suppose the houses lie between 0 and 1,000, and you want the point to within 10⁻⁶. The grid has about 10⁹ values along each side, so 10¹⁸ points. That is hopeless.

A smarter first try is to make the grid coarse, keep the best point, and zoom in around it. It often works. It can also zoom in on the wrong cell when the valley is long and thin, and you cannot tell from inside that it happened. We want a reason, not a hope.

The reason comes from shape. A function is **convex** if the straight line between any two points of its graph never dips below the graph. In symbols, for points `p` and `q` and any `0 ≤ λ ≤ 1`:

$$f(\lambda p + (1-\lambda) q) \le \lambda f(p) + (1-\lambda) f(q)$$

In words: the value at a point between two others is at most the matching mix of their values. A bowl is convex. A bowl with a dent in its side is not.

The distance to one house is convex: it is a cone with its tip on the house. A sum of convex functions, with weights that are not negative, is convex. So total walking distance is convex. The largest of several convex functions is convex too.

Convexity gives the one fact everything rests on. **Any place where no small move helps is a best place.** [[SRC-08.01]] shows why on a line, and the same argument works in the plane: if a better point existed, the straight path towards it would go downhill from the very first step.

### The first picture: a walker in fog

> [!picture] Coming down a hill you cannot see
> You stand on a hillside in thick fog. You want the lowest point of the valley. You cannot see it. You can only feel the ground under your boots.
>
> | On the hill | In the method |
> |---|---|
> | where you stand | the current point |
> | your height | the value `f` |
> | the steepest way down under your feet | minus the gradient |
> | the length of your stride | the step size |
> | ground flat in every direction | the gradient is zero |
> | one single valley with no hollows | `f` is convex |

You feel the slope, step that way, and feel again. The slope changes as you move, so you must not walk too far on one reading.

### The idea in plain words

**Ask which direction goes down fastest, take a step that way, and repeat.** Shorten the step when a step fails to help. Stop when the slope is gone or the step has become too small to matter.

The **gradient** of `f` at a point is the list of its slopes along each axis, written `∇f = (∂f/∂x, ∂f/∂y)`. The symbol `∂f/∂x` means: how fast `f` grows when `x` grows and `y` stays put. The gradient points in the direction of fastest increase, so we move against it.

Why is it the fastest? Move a tiny distance `h` in a direction `u` of length 1. The value changes by about `h · (∇f · u)`, the dot product of slope and direction. A dot product with a unit vector is smallest when `u` points exactly opposite to `∇f`. Then the change is `−h · |∇f|`, where `|∇f|` is the length of the gradient.

One update is therefore

$$p_{k+1} = p_k - t \cdot \nabla f(p_k)$$

In words: the next point is the current one, moved against the slope by `t` times the slope. The number `t` is the **step size**.

### A tiny example by hand: the zigzag

Take `f(x, y) = (x − 3)² + 4(y − 2)²`. You can see the answer, (3, 2), which is the point of practising on it. The slopes are `2(x − 3)` and `8(y − 2)`. Start at (0, 0).

> [!pause] Predict before you read
> The slopes at (0, 0) are −6 and −16. With step size 0.24, where do you land? Is `y` above or below the target 2?

With step 0.10 the walk settles smoothly. With 0.24 it jumps over the valley floor and back. With 0.26 every jump is bigger than the last.

{{trace: RARE-25/zigzag.trace.md}}

![Oval contour lines with two walks: the smooth one for step 0.10 and the zigzag for step 0.24.](img/01.svg)

The arithmetic explains all three. The distance from 2 in `y` is multiplied by `1 − 8t` at every step. For `t = 0.10` that factor is 0.2. For `t = 0.24` it is −0.92, so the sign flips and the error barely shrinks. For `t = 0.26` it is −1.08, so the error grows for ever.

The `x` direction has factor `1 − 2t`, which at 0.10 is a slow 0.8. Here is the dilemma in one line: **the steep direction limits the step, and the gentle direction then crawls.** A long thin valley is the hard case for this method.

### The second picture: strings on a ring

Back to the well. The distance to a house at `h` is `|p − h|`. Its gradient is the unit vector pointing from the house to you: walk directly away and the distance grows at speed 1. So minus the gradient of the total is **the sum of unit vectors from you towards each house**.

> [!picture] A ring pulled by equal strings
> Tie three strings to one small ring. Each string runs to a house and pulls with the same force. A house with weight 5 pulls five times as hard. Let the ring go.
>
> | On the table | In the method |
> |---|---|
> | the ring | the point `p` |
> | one string's pull | weight times the unit vector towards a house |
> | the sum of all pulls | minus the gradient |
> | the ring drifting | one downhill step |
> | the ring at rest | the gradient is zero |
> | the ring caught on a house's peg | the best point is that house |

![A ring pulled along three strings towards three houses, with a thick arrow for the sum of the pulls.](img/02.svg)

At (3, 2) the three unit pulls add up to about (−0.35, −0.03). The ring wants to move left. The strings say nothing about how far, only which way. That is why the step size is our job.

#### The peg: when the best point is a house

At a house the unit vector towards that house does not exist: it would be 0 divided by 0. The distance has a sharp tip there, so there is no gradient. Do not divide. Count that house's weight separately.

Let the other houses pull with total vector `P`, and let the house under you weigh `w`. Step a small distance `t` in a unit direction `u`. The other distances change by about `−t (P · u)`. Your own house's distance grows by `t`, costing `w t`. The total change is about `t (w − P · u)`.

The smallest value over all `u` is `t (w − |P|)`. So no direction helps exactly when `|P| ≤ w`. By convexity, a house with that property is a best point, not only a locally good one. When `|P| > w`, walk along `P`, where the drop per unit length is `|P| − w`.

{{code: RARE-25/descent.teach.cpp region=pull}}

### Staircase step 1: choosing the stride

A fixed step is risky, as the zigzag showed. Instead, **try a step and check that it paid off**. This is called **backtracking**.

1. Stand at `p` with value `f(p)`, unit downhill direction `u` and drop rate `s` per unit length.
2. Try length `t`. If `f(p + t u) ≤ f(p) − 0.5 · t · s`, accept it.
3. Otherwise halve `t` and try again.
4. After a success, double `t`, so a flat stretch is not crawled.

The test in step 2 asks for half of the promised drop. Asking only for "any drop" is weaker than it sounds: you could bounce across a valley, gaining almost nothing each time.

{{code: RARE-25/descent.teach.cpp region=descent}}

Read the three guards. The loop over houses answers the peg case first. `slope <= 1e-12` stops when the pulls cancel. `step <= 1e-12` stops when no visible stride helps. The counter is a safety net, so a surprise cannot hang the program.

On the three houses, starting from the average:

{{trace: RARE-25/walk.trace.md}}

The first stride of length 1 does most of the work. The cost falls from 13.4629 to 13.2727. After that the strides shrink by themselves, because longer ones fail the test.

> [!pause] Recap, then one question
> You move along the sum of the pulls, and you keep a stride only if it pays. **Question:** why is the peg test done before the walk, rather than during it?
>
> <details class="answer">
> <summary>Think about what a stride does near a tip</summary>
>
> If a house is the best point, the walk approaches it in ever smaller strides and may stop slightly short. Testing each house directly gives the exact value in O(n²) total. After the test fails for every house, the best point is one where the function is smooth.
>
> </details>

### Staircase step 2: why it works

> [!why] One breath
> A well-chosen step lowers the value by an amount tied to the slope. On a convex function the slope also limits how far above the bottom you can be. Together, the gap to the bottom must close.

Here is the proof for a **smooth** convex `f`. Smooth means the slope does not change too suddenly: there is a number `L` with `|∇f(p) − ∇f(q)| ≤ L |p − q|`. The zigzag function has `L = 8`.

<details>
<summary>The two inequalities and the sum</summary>

Let `p` be the current point, `g = ∇f(p)`, and take `q = p − t g` with `0 < t ≤ 1/L`. Let `p*` be a best point.

**Drop.** Smoothness bounds how far `f` can rise above its tangent plane:

$$f(q) \le f(p) + g \cdot (q - p) + \tfrac{L}{2} |q - p|^2$$

Put in `q − p = −t g`. The right side is `f(p) − t (1 − L t / 2) |g|²`. Since `L t ≤ 1`, this is at most `f(p) − (t/2) |g|²`. So every such step helps, and a halving search finds one.

**Convexity.** The function lies above its tangent plane, so `f(p) ≤ f(p*) + g · (p − p*)`.

**Join them.** Substitute the second into the first and complete the square:

$$f(q) - f(p^*) \le \tfrac{1}{2t} \left( |p - p^*|^2 - |q - p^*|^2 \right)$$

**Sum.** Add this over `k` steps with the same `t`. The right side telescopes: the middle terms cancel, leaving at most `|p₀ − p*|² / (2t)`. Values never increase, so the last one is at most the average. Therefore

$$f(p_k) - f(p^*) \le \frac{|p_0 - p^*|^2}{2 t k}$$

</details>

In words: after `k` steps the gap is at most a constant divided by `k`. Ten times more steps, ten times smaller guarantee. Valleys curved in every direction do far better in practice, shrinking the error by a fixed factor each step.

Check it on the zigzag with `t = 0.10`, which is below `1/8`. The distance to (3, 2) from the start squares to 13. After 5 steps the bound is 13 / (2 · 0.1 · 5) = 13. The real gap is 0.966, well inside.

#### When there is a tip: the bounded-slope version

Total distance is not smooth at the houses. There is a second guarantee that needs only convexity and a bound `L` on the slope's length. It is CLRS Theorem 33.8 ([[book:CLRS:1317|CLRS §33.3, PDF p. 1317]]). For `n` unweighted houses, `L = n`.

Take `T` steps of the fixed size `η = R / (L √T)`, where `R` is the distance from the start to a best point. Then the **average of the visited points** has value within `R L / √T` of the best.

The reason is short. One step changes the squared distance to `p*` by `−2η g · (p − p*) + η² |g|²`. Convexity says `f(p) − f(p*) ≤ g · (p − p*)`. Add over all steps, and the squared distances telescope. The total gap is at most `R²/(2η) + η L² T / 2`. Divide by `T`, and use convexity once more for the average point.

{{trace: RARE-25/rate.trace.md}}

The promise holds with plenty of room. But look at the sizes. After 10,000 steps the error is still 0.0013. This method is rarely how you reach 10⁻⁶. It is how you know you can get **close**.

### Staircase step 3: nesting the search you already know

For two or three dimensions there is a method with no step size to tune. Fix `x`. Search over `y` for the best value, and call the result `g(x)`. Then search over `x` for the smallest `g(x)`.

Is `g` still a shape ternary search can handle? Take `x₁` and `x₂` with their best partners `y₁` and `y₂`. The point halfway between `(x₁, y₁)` and `(x₂, y₂)` has value at most the average of the two values, by convexity. The best `y` at the halfway `x` can only be lower. The same holds for any mix, so `g` is **convex**.

On a convex function, both outcomes of the comparison are safe. If the two probe values are equal, the minimum lies between the probes, or the floor there is flat. Keeping either side keeps a best point.

{{code: RARE-25/nested.teach.cpp region=nested}}

No gradient appears. The function may have tips and creases. This is why, in a contest with two unknowns, the nested search is usually the safer choice.

### What it costs

Each ternary round calls the function twice and keeps two thirds of the width. After 80 rounds the width has shrunk by a factor near 10¹⁴. Two levels make 160 × 160 = 25,600 evaluations. Each costs `n` distances. For `n = 1,000` that is 2.6 · 10⁷, which is comfortable.

Three levels make 160³ ≈ 4 · 10⁶ evaluations, fine only for tiny `n`. Ten levels are impossible. In many dimensions you descend.

Gradient descent costs `n` per evaluation in any dimension, times the dimension. Its step count depends on the shape of the valley, not only on `n`. Memory is O(n) for both.

Use `double`. Compare values rather than positions. Near a smooth minimum, moving by `d` changes the value by about `d²`. With about 16 digits of precision, the position is only reliable to around 8 digits. The value is reliable to many more. Judges that ask for the value are kind, and judges that ask for the position are hard.

### Three examples

#### Example problem E1: the substation

> Sites have positions and weights. Cable to a site costs its weight per metre, in a straight line. A trench from the substation down to the road `y = 0` costs `k` per metre. Where should the substation go, and what is the total cost?

**First reading.** This looks like the well, plus something new: `k · |y|`. **Is it still convex?** The absolute value of a coordinate is convex, and `k ≥ 0`. So the sum is convex, and nothing in the method changes.

**Which tool?** Two unknowns, and a crease along the road. A gradient walk would need special care on that line, on top of the pegs. The nested search needs none.

{{code: RARE-25/e1.cpp region=cost}}

Take sites (0, 4) weight 1, (6, 8) weight 1 and (10, 3) weight 2. For `k = 0` the best point is the heavy site (10, 3), at cost 16.453: it sits on a peg. For `k = 2` it is still there, at cost 22.453. A trench price of 3 finally pulls it off, to about (8.073, 0.333) at cost 24.389. At `k = 8` it is on the road, at (7.947, 0), and no trench is dug.

#### Example problem E2: a centre in ten dimensions

> 200 points, each with 10 measurements. Find a centre whose largest distance to any point is within 1% of the smallest possible.

Nested search would need 160¹⁰ evaluations. We descend. The function is the largest of the distances, which is convex with many creases. At a point where one distance is the largest, its slope points directly away from that farthest point. So **walk towards the farthest point**.

How far? Move a fraction `1/(k+1)` of the way at step `k`. The strides shrink, but their total is unlimited, so you can still travel any distance.

{{code: RARE-25/farthest.cpp region=walk}}

The line with `best` matters. The value does not fall at every step, so keep the best one seen. Every centre gives a real enclosing ball, so the printed radius is never too small.

Bădoiu and Clarkson showed that about `1/ε²` such steps reach a factor `1 + ε`. That is a single-source claim here. The tests compare 20,000 steps with the exact circle in the plane, within 1%. For two dimensions and full precision, use the exact circle method of [[GEO-03.05]] instead.

#### Example 3: the line that would not move

> Fit `y = a x + b` to (1000, 2001), (1001, 2004), (1002, 2005), (1003, 2006), (1004, 2009), making the sum of squared errors smallest.

The error is convex in `(a, b)`, so descend. The first attempt uses one fixed step small enough to be stable. After **a million** steps it holds `a ≈ 2.001`, `b ≈ 0.002`. The true answer is `a = 1.8`, `b = 201.4`.

The valley is absurdly thin. Because every `x` is near 1,000, a tiny change in `a` moves all predictions a lot, while `b` hardly matters in comparison. The two unknowns are tangled.

**Change the question.** Measure `x` from its average, 1002, and fit `y = a (x − 1002) + c`. Now the two directions do not interfere. Give each its own step size, matched to its own curvature.

{{code: RARE-25/line.cpp region=centred}}

Each step now multiplies each error by 0.2. After five steps the squared error has fallen from about 2 · 10⁷ to 3.7, against a best of 1.6. **Rescaling the variables is often worth more than a cleverer walk.** A formula solves this particular fit, which is how the program is checked.

### Where the picture breaks

**The fog walker** can feel a slope anywhere. A function with a tip or a crease has places with no single slope. The walker also cannot tell a small dip from the true valley bottom. Only convexity rules that out.

**The ring on strings** matches total distance exactly, peg included. It does not match "largest distance", where only the farthest houses pull. It also ignores momentum: a real ring would overshoot and swing, while our ring moves one chosen stride and forgets.

### Where the walk goes wrong

The programs below produced every number in this section.

{{code: RARE-25/mistakes.cpp region=compass}}

This short search needs no gradient: try four compass moves, keep any that helps, shrink. CP4 offers it for total distance ([[book:CP4-2:325|CP4 Book 2 §9.33, p. 589 printed]]) and it solves many tasks. Know its limits.

> [!watch] A crease between the compass points
> Take `f = |x + y − 4| + 3 |x − y|` from (0, 0), where `f = 4`. Moves of 0.1 east, west, north and south give 4.20, 4.40, 4.20 and 4.40. All four are uphill, so the search stays for ever. The minimum is 0 at (2, 2), along the diagonal. The function is convex, so convexity alone does not save axis moves. They are safe on smooth convex functions.

![Stretched diamond contours along a diagonal, with four uphill compass arrows and one downhill diagonal arrow.](img/03.svg)

> [!watch] Stuck on a house
> Houses (0, 0), (1000, 0) and (0, 1000) weigh 100, 85 and 85. The pull at the first is 1.2 times its own weight, so it is not optimal. Yet all four axis moves are uphill there, and a search starting on that house never leaves it. Diagonal moves get out. More directions only shrink the blind angle.

> [!watch] A stride that shrinks too fast
> Start at (0, 0) with the goal at (10, 0), stride 1, halved after every round. The total distance ever walked is below 2, and the search ends at (2, 0). A factor such as 0.99 helps, but check that the strides still add up to more than the trip.

> [!watch] A numerical slope with a tiny h
> Without a formula, estimate a slope by `(f(x+h) − f(x−h)) / (2h)`. For `(x−3)²` at 1 the true slope is −4. With `h = 10⁻⁶` you get −4.000000. With `10⁻¹²`, −4.000356. With `10⁻¹⁸`, exactly 0, because `1 + h` is stored as 1. Around `10⁻⁶` is a sensible start when values are near 1.

> [!watch] Many dips
> `f(x) = √|x| + √|x−4| + √|x−5|` is not convex. Walking downhill from 0.5 ends at 0 with cost 4.236. From 4.5 it ends at 4 with cost 3. Each walk honestly found a local bottom. With several dips, try several starts and accept that nothing is promised.

> [!watch] Stopping because progress is small
> For `0.0001 x² + y²`, a walk that stops when one step gains less than 0.01 quits after 2,938 steps at `x = 790.5`. The value there is 62.494 and the minimum is 0. Small progress is not small error. Stop on the slope, on the stride, or on a step count you can justify.

> [!watch] Dividing by a zero distance
> At a house, `(h − p) / |h − p|` is 0/0. The program prints `nan`. Every later comparison with `nan` is false, so the walk freezes or wanders without any crash. Test for zero distance first.

### Check yourself

**1. Predict.** For the zigzag function, which step sizes make the `y` error shrink?

<details class="answer">
<summary>Look at the factor that multiplies the error</summary>

The factor is `1 − 8t`. It has size below 1 exactly when `0 < t < 0.25`. The `x` direction only needs `t < 1`, so `y` decides.

</details>

**2. By hand.** Two houses with weights 5 and 1 are 10 apart. Where is the well?

<details class="answer">
<summary>Compare one pull with the weight underfoot</summary>

On the heavy house. The other pulls with strength 1, and the house holds with 5. The cost is 1 · 10 = 10.

</details>

**3. True or false.** If four compass moves of every length fail, the point is a minimum of a convex function.

<details class="answer">
<summary>Remember the diagonal</summary>

False in general, as the crease shows. It is true when the function is smooth: both slopes are then zero, so the whole gradient is zero.

</details>

**4. Find the bug.** Inside the nested search, someone runs the inner search only 10 rounds to save time.

<details class="answer">
<summary>The outer search trusts what it is told</summary>

The inner range shrinks by only about 58 times, so `g(x)` carries a large error. The outer comparisons then follow noise and can discard the true minimum. Both levels need enough rounds.

</details>

**5. Explain.** Why does walking towards the farthest point go downhill for the largest distance?

<details class="answer">
<summary>Only one term is the maximum right now</summary>

A small move towards the farthest point shrinks that distance at full speed. The others are smaller, so they cannot overtake it at once. With several equally far points this can fail, which is why the method uses shrinking strides and keeps the best.

</details>

**6. Which tool?** Minimise total distance for 5 houses in 3 dimensions.

<details class="answer">
<summary>Count the levels</summary>

Three nested searches give about 4 · 10⁶ evaluations of 5 distances, which is fine. A gradient walk with the peg test also works and is faster. Either is defensible.

</details>

**7. What changes** if you must find the **largest** total distance over a rectangle?

<details class="answer">
<summary>Where does a bowl reach highest inside a fence?</summary>

A convex function takes its largest value over a rectangle at a corner. Check the four corners. Neither descent nor ternary search is needed, and both would mislead.

</details>

### Change one thing

The well must lie inside a fenced field. Downhill steps may leave it. The repair is **projection**: after each step, move to the nearest point of the field. For a rectangle that means clamping `x` and `y` separately. CLRS shows that the bounded-slope guarantee survives for any convex region.

The nested search needs no repair at all: give it the fence as its ranges. What does **not** work is finding the best point without the fence and clamping it once. In a slanted valley, the best point on the fence can be far from the clamped one. Practice task 1 lets you test that claim yourself.

### Variants and extensions

**Stochastic gradient descent** uses the slope of one randomly chosen term instead of the whole sum. Each step is `n` times cheaper and noisier. It is central in machine learning and rare in contests.

**Newton's method** also uses how the slope changes, and converges much faster near a smooth minimum. It needs second derivatives and a good start.

**Weiszfeld's iteration** replaces the point by a weighted average of the houses, with weights `w / distance`. It suits total distance, but needs the peg case handled separately.

**Heuristic search** for functions with many dips belongs to the simulated annealing article (RARE-13).

### Quick recap

Check convexity first. With two or three unknowns, nest ternary searches. With many unknowns, walk against the gradient, keep a step only if it pays, and treat tips separately. Without convexity, nothing here promises the best answer.
