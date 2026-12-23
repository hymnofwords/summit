---
id: SRC-08.01
title: "Unimodal and convex functions"
level: L4
hard: false
prereqs: [LNG-18]
cues: ["unimodal and convex functions"]
---

> [!story]
> A school wants to place a new wireless access point along a straight corridor. The installation cost depends on its position. Moving from the far left towards the best location reduces the cost; moving further right increases it again. The corridor has a billion possible integer positions. Testing every one of them is unrealistic. Before choosing a faster search, you need to establish that the cost curve has the shape your search relies on.

### The picture

> [!picture] A skateboard in a bowl
> On the left side of a smooth bowl, moving right goes downhill. On the right side it goes uphill. A flat bottom is possible. If you can identify which side of the bottom you are on by comparing neighbouring heights, you can throw away an entire side of the corridor.
>
> | In the situation | In the method |
> |---|---|
> | position in the bowl | candidate x |
> | height | objective f(x) |
> | downhill versus uphill | sign of a difference or slope |
> | lowest region | set of minimising positions |

![A descending, flat, then ascending sequence of costs with a minimum interval.](img/01.svg)

### The idea in plain words

Minimisation asks where a function has its smallest value. A global minimum is an answer that is no worse than every other candidate in the allowed domain. A local minimum is no worse than nearby candidates. Local information is enough for a fast search only under an appropriate condition on the whole domain.

A strictly unimodal function decreases until its minimum region and increases afterwards, allowing a flat region of minimum values. We will use this strong form when applying ternary elimination. A weakly nonincreasing then nondecreasing function can have shelves above its minimum. That weaker property needs care. Equal sample values on a shelf do not identify the direction towards the minimum.

A convex function has a stronger geometric property: its graph lies on or below the chord joining any two points on it. A convex function can have multiple minimisers, but all points between minimisers are also minimisers.

### A tiny example by hand

Consider integer positions -3 through 4, with costs given in this table.

| x | -3 | -2 | -1 | 0 | 1 | 2 | 3 | 4 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| f(x) | 16 | 9 | 4 | 1 | 0 | 1 | 4 | 9 |
| f(x+1)-f(x) | -7 | -5 | -3 | -1 | 1 | 3 | 5 | - |

> [!pause] Which sign appears immediately to the right of position zero?
> Use the difference between f(1) and f(0).

It is negative, so position zero cannot be a minimum. The difference from position one to two is positive. Therefore the bottom sits at one. Notice how the differences increase as x increases. They cross from negative to nonnegative once.

Now consider 5,5,4,1,4. This sequence descends then ascends in the weak sense. Its first difference is zero, but the next difference is negative. A rule that treats every equal neighbouring pair as an indication of a minimum on its left would discard the actual minimum. The convexity assumption rules out this kind of difference decrease.

### The precise version

For a real function f defined on an interval, convexity means for any x,y in the interval and any t between zero and one,

f((1-t)x+ty) <= (1-t)f(x)+t f(y).

The point (1-t)x+ty is the weighted average of x and y, and the right side is the chord height at that point. This definition makes sense even when f has corners and no derivative.

For an integer function, we use discrete convexity: the consecutive differences d(x)=f(x+1)-f(x) are nondecreasing. If d(m)<0, the function is still descending at m. If d(m)>=0, a minimum exists at or before m, provided earlier differences are nondecreasing.

Find the first position where the differences become nonnegative using binary search. Maintain a closed interval [l,r] known to contain the leftmost minimiser. While l<r, choose m as the floor of the midpoint. Compare f(m) with f(m+1). If f(m)<=f(m+1), set r=m. Otherwise set l=m+1.

{{code: SRC-08/search.hpp region=slope}}

The code uses midpoint to avoid overflowing l+r. It compares values directly instead of subtracting them. When values are large, calculating f(m+1)-f(m) could overflow despite both function values fitting. In the loop m<r, so m+1 is within the interval.

{{code: SRC-08/search.hpp region=ternary_int}}

The ternary code gives another way to narrow a domain with a suitable valley shape. Its full conditions and treatment of equality appear in [[SRC-08.02]]. For a discrete convex function, binary search on the adjacent comparison is usually especially natural.

### Why it works

First prove that the adjacent predicate P(x) = [f(x)<=f(x+1)] is monotone on positions where x+1 exists. It says precisely that the difference d(x) is nonnegative. Nondecreasing differences cannot become negative again after reaching zero or a positive value. Therefore the predicate is false for a prefix and true for a suffix. Either part can be empty.

If P(m) is true, all differences at or after m are nonnegative. For any y>m, summing those differences gives f(y)-f(m)>=0. In particular, no strict improvement occurs to the right of m. Even if the minimum region extends right, the leftmost minimiser is at or before m. Thus setting r=m preserves the desired answer.

If P(m) is false, every earlier difference is at most d(m), which is negative. Starting anywhere x<=m and moving towards m+1 strictly decreases the cost. Such an x cannot be a minimiser on the allowed interval. Hence l=m+1 keeps the target.

Each iteration shrinks the interval because m is strictly less than r when l<r. Eventually l=r. The invariant says the leftmost minimiser is inside this single-position interval, so returning l is correct.

For real convex functions, the chord definition implies ordered secant slopes. Given x<y<z, write y as the weighted average of x and z. Rearranging the convexity inequality gives

(f(y)-f(x))/(y-x) <= (f(z)-f(y))/(z-y).

A negative slope is therefore evidence of descent, and slopes cannot change from positive to negative later. This explains the bowl shape. A local minimum of a convex function on an interval is global. If another point had a lower value, points on the segment towards it would have lower values arbitrarily close to the supposed local minimum, contradicting local minimality.

### What it costs

Binary search uses O(log(r-l+1)) iterations, with two evaluations per iteration. If evaluating f costs O(T), the whole search costs O(T log(r-l+1)). For a billion candidate integer positions, about thirty iterations suffice. If evaluating f itself scans a million items, the search still needs tens of millions of operations. Look at the evaluation cost as well as the domain size.

Linear functions are convex. A strictly increasing function reaches its minimum at the left endpoint, and a strictly decreasing one reaches its minimum at the right endpoint. The binary search naturally covers both cases. A constant function is also convex and the comparison always returns true, so the algorithm returns the left endpoint. That is the leftmost minimiser.

For a sum of convex functions, adding their chord inequalities proves convexity. For a maximum of several convex functions, each function at an intermediate point is bounded by its endpoint chord, which itself is bounded by the chord of the maximum's endpoint values. Taking the maximum of those inequalities proves convexity. This is useful when combining costs from many participants.

Multiplying a convex function by a nonnegative constant preserves convexity. Multiplying it by a negative constant instead reverses the inequality and makes it concave. A concave function has a hill shape, and its maximum can be located using the corresponding reversed comparison.

### Example problem E1: Allocating a printing budget

A printer's daily penalty for printing x pages is (x-8)^2 + 3(x-2)^2. It may print between zero and twenty pages. Each squared term is convex. Their nonnegative weighted sum is convex too, so adjacent comparisons are monotone.

Expand the expression. It equals 4x^2-28x+76. Its consecutive difference is 8x-24. This is negative for x<3, zero at 3, and positive for x>3. The minimum occurs at both three and four. The leftmost answer is three. At x=3 the original expression gives 25+3=28. At x=4 it gives 16+12=28.

You did not need to expand the expression to run binary search. However, expanding it makes the guarantee visible. The search would also work when the objective is a sum of many such terms and expansion is inconvenient.

### Example problem E2: A misleading local valley

A cost table is 8,3,5,9,1,4. A search that inspects the middle positions may see a rise from five to nine and incorrectly eliminate the right interval. But the true global minimum is one, near the end. There are two valleys.

This is not a failure of binary or ternary search under their stated conditions. The shape condition is false. When a problem supplies arbitrary costs rather than a proven valley property, you may need to scan every value. For an arbitrary black-box table, an unseen value could always be smaller than all inspected values, so a deterministic algorithm cannot guarantee a global minimum without inspecting it.

A useful contest habit is to write the reason for the shape before implementing the search. For sums of absolute differences or squared distances, there is a mathematical proof. For arbitrary simulation scores, visually plausible samples are insufficient.

### Where the picture breaks

Real bowls often look smooth, but the discrete comparison works with corners and flat minima. Conversely a curve can look bowl-shaped over a few sampled points while hiding another valley. The invariant uses global convexity or strict unimodality, not the appearance of a picture.

### Mistakes and misconceptions

> [!watch] Assuming any function has one bottom
> The table 8,3,5,9,1,4 has two valleys. A local search can miss the global minimum.

> [!watch] Treating weak monotonicity as convexity
> The differences of 5,5,4,1,4 decrease after an initial zero. Adjacent binary search may discard the minimum.

> [!watch] Reading behind the last position
> At `m = r = 4` you ask for `f(5)`, which does not exist or belongs to another task. With the loop `while (l < r)` and a middle rounded down, `m` is always smaller than `r`, and `m + 1` stays inside.

> [!watch] Subtracting two large costs
> One cost is 8 · 10^18, the other -8 · 10^18. Both fit into 64 bits, their difference does not, and the sign flips. The search then goes to the wrong side. Compare directly: `f(m) <= f(m + 1)`.

> [!watch] Forgetting that the bottom may lie at the edge
> For `f(x) = 3x` on 0 to 10, the smallest value is at 0. A search that expects a neighbour on each side never tests the ends. Use a closed interval, and let `l` and `r` themselves stay candidates.

> [!watch] Expecting a single best place
> `f` has the values 3, 1, 1, 1, 4. Three places are best. Your search returns one of them, the sample shows another. If the place is asked, read the rule for ties: with `f(m) <= f(m + 1)` you get the leftmost.

> [!watch] Counting only the number of questions
> Twenty calls sound cheap. But if each call walks through 10^6 numbers, that is 2 · 10^7 steps, and for 1,000 test cases 2 · 10^10. Multiply calls by cost per call before you decide.

### Check yourself

Are all convex functions strictly convex?

<details class="answer">
<summary>Flat bottom</summary>

No. A straight line is convex but not strictly: between two points it lies **on** the chord, not below it. Constant functions have many smallest places.

</details>

What sign predicate is monotone for discrete convex costs?

<details class="answer">
<summary>Adjacent differences</summary>

Whether `f(x) <= f(x + 1)`. For a convex function the steps never get smaller, so once this is true, it stays true. That is just what binary search needs.

</details>

What does f(m)>f(m+1) imply?

<details class="answer">
<summary>Descending at m</summary>

The function still falls from `m` to `m + 1`. As the steps only grow, it fell before too. So every place up to `m` is worse than `m + 1`, and the minimum lies to the right.

</details>

What does a constant objective return in the binary code?

<details class="answer">
<summary>Tie direction</summary>

The left endpoint, since every adjacent comparison is true.

</details>

Why is the maximum of convex functions convex?

<details class="answer">
<summary>Bound every function</summary>

Each function lies below the chord of the maximum's endpoint values; their maximum does too.

</details>

What is the cost of 30 full scans of n values?

<details class="answer">
<summary>Evaluation multiplies search</summary>

`30n` steps, for `n = 10^5` about three million. In general it is `n log R` for a search range of size `R`.

</details>

### Change one thing

Change the printing objective to (x-8)^2 + (x-2)^2. Expanding gives 2x^2-20x+68, with consecutive difference 4x-18. It first becomes nonnegative at x=5, so the unique integer minimiser is five.

### Variants and extensions

For differentiable convex functions, a monotone derivative can sometimes be used instead of neighbouring values. For integer functions supplied by a simulation, prove the differences or strong unimodal property before choosing a search. In high-dimensional optimisation, one-dimensional convex search alone does not settle all coordinates without additional structure.

### Verified program outputs

Here is what the finished program printed on some small cases. The input column shows the values in the order the program reads them.

{{trace: SRC-08/01.trace.md}}

### Quick recap

Prove a shape condition for the objective before searching. Convexity controls slopes; discrete convexity gives a monotone adjacent comparison. Binary search can then locate the leftmost integer minimiser efficiently.
