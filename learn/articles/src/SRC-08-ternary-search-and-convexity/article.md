## The 60-second version

**Search for a minimum only after proving a useful shape of the objective.** Discrete convexity makes adjacent differences nondecreasing. Binary search for the first nonnegative difference gives the leftmost integer minimiser. A function that decreases strictly towards a minimum region and increases strictly afterwards admits ternary search, with equality handled by retaining the middle interval. For expensive real objective evaluations, golden-section search keeps one old probe and evaluates only one new point per round.

Sometimes you can determine the optimum directly. The median minimises total absolute distance on a line. The mean minimises total squared distance. Use these results to avoid repeatedly evaluating a cost that has an explicit solution.

## Use this when

A problem asks for the best integer or real parameter and you can establish that the objective has a single valley. A monotone true-or-false predicate leads to ordinary binary search. A monotone adjacent-difference predicate gives binary search for a discrete convex minimum. If you have a suitable unimodal objective but no easy adjacent predicate, compare two interior points.

For an expensive simulation with a deterministic unimodal score, golden-section search can reduce the number of objective calls. The algebraic placement of the two probes permits reuse. It does not require derivatives. Estimate the numeric tolerance and the size of the interval before choosing an iteration count.

For sums of distances or squared errors, inspect the mathematical expression. The absolute-distance sum is convex and minimised by a median. The squared-error sum is convex and minimised by a mean. The maximum of convex objectives is convex, and nonnegative weighted sums preserve convexity. These facts frequently reveal a valid shape without needing a graph of the function.

## When you're stuck on a problem like this

1. Write the domain. Are choices integers or real numbers? Are endpoints included? Could the function be undefined at some candidate? Are there restrictions that create gaps in the domain?
2. Write the objective explicitly and check its type. Are you minimising total distance, largest distance, squared distance, or a different function? A change in the objective changes its optimal centre.
3. Prove the search condition. For discrete convexity, show differences do not decrease. For real convexity, use the chord property or a valid derivative argument. For a single valley, establish what happens on both sides of the minimum. A sequence of sample values is not a substitute for a proof.
4. Specify whether any minimum is acceptable. A flat bottom may contain several positions. Binary search on the nonnegative adjacent difference returns the leftmost integer minimiser. Ternary search can discard an earlier equal optimum while retaining another one.
5. Decide what each comparison allows you to discard. Draw two probes and imagine where a valley bottom could still lie given their heights. Equal values need special attention if the objective has shelves.
6. Estimate the cost of evaluating the objective. A logarithmic search with a costly evaluator can still exceed the limit. Look for a direct expression, a prefix-sum optimisation, or a method that reuses a previous evaluation.
7. Choose an ending rule. For integer intervals, stop splitting when only a few positions remain and scan all of them. For real intervals, derive the number of rounds from the initial width and required accuracy; a fixed iteration count also prevents stalling after rounding.
8. Bound arithmetic. The midpoint, interval difference, sum of positions and squared distances can overflow even when input values fit ordinary integers. Use representable arithmetic and compare values directly when a difference could overflow.

Before you implement, try proving your elimination rule on paper. If you cannot explain why an entire discarded interval is safe, there is a gap in the algorithm. Then construct a tiny example with a known minimum. Try a strictly increasing cost, a strictly decreasing one, and a flat minimum region. If the code loops at a domain containing only one or two integers, fix its termination rule before testing large domains.

When debugging real search, log probe coordinates and their corresponding values. Make sure the coordinates remain inside the interval and cached values remain attached to the correct samples. Watch for nonfinite evaluation results. Check the desired output tolerance rather than assuming that a large number of iterations provides unlimited precision.

## Cheat card

| Condition | Method | Key rule |
|---|---|---|
| discrete convex | adjacent binary search | f(m)<=f(m+1) moves r to m |
| strict sides around minimum region | ternary search | compare two interior values |
| costly real function | golden section | reuse one sample with q=(sqrt(5)-1)/2 |
| absolute distances | median | at most half the points strictly on either side |
| squared distances | mean | expansion leaves n(x-mean)^2 plus constant |

For ternary search, if the later sample is better, remove the left part. If the earlier is better, remove the right part. For equality under the strong valley rule, keep the central interval. Weak unimodality with a nonminimum shelf does not guarantee that equality rule. For real search, interval width decreases geometrically in exact arithmetic; representation and evaluation error still matter.

### Book shelf

[[book:GCP:136|Guide to Competitive Programming, PDF pages 136-138]] presents ternary search and convex functions, including sums of convex costs. [[book:CP4-1:182|Competitive Programming 4 Book 1, PDF page 182]] discusses the two-probe technique. [[book:ZTZ:345|The Art and Craft of Problem Solving, PDF pages 345-351]] explores functions and inequalities through their shapes and derivatives. Use these alongside the proof of the exact discrete procedure in lesson one.

### Before practice

The exercises separate binary convex minimisation, ternary minimisation with duplicate optima, cached real search and direct median selection. For each one, explain why the objective has the required shape before you write the search. In the absolute-distance task, compare the direct median result against a brute-force sum for small coordinates. In the numerical tasks, include boundary optima and single-point intervals. Correct samples cannot establish a shape condition; they only check particular evaluations. Retain a proof of the invariant and a separate numeric error estimate where applicable.


### Practice assignment

#### Task 01: Minimum penalty

Read integers L,R,c. Find the smallest integer x in [L,R] minimising (x-c)^2.

**Constraints.** -1000000000 <= L <= R <= 1000000000; |c| <= 1000000000.

**Output.** Print x.

**Sample input**

```input
0 12 6

```

**Sample output**

```output
6
```

On [0,12], c=6 gives x=6.

<details class="spoiler">
<summary>A hint for task 01</summary>

Use the monotone adjacent comparison.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
4 4 0

```

```output
4
```

```input
-4 1 -100

```

```output
-4
```

```input
2 10 99

```

```output
10
```

```input
-10 10 0

```

```output
0
```

</details>

<details class="spoiler">
<summary>Task 02: Flat repair window</summary>

Read L,R,a,b. Print the minimum value of |x-a|+|x-b| over integer x in [L,R].

**Constraints.** -1000000000 <= L <= R <= 1000000000; -1000000000 <= a <= b <= 1000000000.

**Output.** Print the minimum cost.

**Sample input**

```input
0 15 9 11

```

**Sample output**

```output
2
```

For [0,15] and targets 9,11 the minimum is two.

<details class="spoiler">
<summary>A hint for task 02</summary>

Use ternary search then evaluate the selected point.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
0 0 0 5

```

```output
5
```

```input
0 5 10 20

```

```output
20
```

```input
-5 5 -3 3

```

```output
6
```

```input
3 7 -9 -2

```

```output
17
```

</details>

</details>

<details class="spoiler">
<summary>Task 03: Calibration reading</summary>

Read integers L,R,c. Use golden-section search to approximate the minimum of (x-c)^2 over real x in [L,R]. Print the minimising x rounded to the nearest integer.

**Constraints.** -1000000 <= L <= R <= 1000000; |c| <= 1000000. The exact minimiser is an integer.

**Output.** Print the rounded integer coordinate.

**Sample input**

```input
0 10 8

```

**Sample output**

```output
8
```

For [0,10] and c=8 the minimising coordinate is eight.

<details class="spoiler">
<summary>A hint for task 03</summary>

Cache the surviving interior evaluation.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
3 3 4

```

```output
3
```

```input
-10 2 -15

```

```output
-10
```

```input
-5 6 0

```

```output
0
```

```input
5 20 99

```

```output
20
```

</details>

</details>

<details class="spoiler">
<summary>Task 04: Service van</summary>

Read n followed by n integer customer positions. Print the minimum sum of absolute distances to an integer parking position.

**Constraints.** 1 <= n <= 200000; |position| <= 1000000000.

**Output.** Print the minimum total.

**Sample input**

```input
5
1 2 3 10 14

```

**Sample output**

```output
21
```

For positions 1 2 3 10 14, the van parks at three and pays 21.

<details class="spoiler">
<summary>A hint for task 04</summary>

Pair extremes or find a median.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1
0

```

```output
0
```

```input
2
0 10

```

```output
10
```

```input
3
5 5 5

```

```output
0
```

```input
3
-10 -1 7

```

```output
17
```

</details>

</details>

### Where to return if you get stuck

Task 01: see [[SRC-08.01]].

Task 02: see the equality case in [[SRC-08.02]].

Task 03: see the spacing derivation in [[SRC-08.03]].

Task 04: see [[SRC-08.04]].
