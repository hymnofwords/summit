---
id: SRC-08.02
title: "Ternary search on integers and reals"
level: L4
hard: false
prereqs: [SRC-08.01]
cues: ["ternary search on integers and reals"]
---

> [!story]
> A delivery robot must choose the time it leaves a charging dock. Leaving too early incurs a large storage penalty at the destination. Leaving too late incurs an overtime penalty. The planner can evaluate the combined cost at any proposed time, but cannot easily differentiate it. The penalty is known to fall towards a minimum region and rise afterwards. We can exploit that shape even with a black-box evaluator.

### The picture

> [!picture] Two scouts walking down a valley
> Send one scout one third of the way along the remaining trail and the other two thirds along it. If the later scout is lower, the valley bottom cannot be on the far left. If the earlier scout is lower, the bottom cannot be on the far right. If both have the same height, a bottom lies between them when the function decreases strictly before the bottom and increases strictly afterwards.
>
> | In the situation | In the method |
> |---|---|
> | trail ends | search endpoints |
> | scout positions | m1 and m2 |
> | reported heights | f(m1) and f(m2) |
> | discarded trail | region containing no needed minimiser |

![Two interior probes split a valley interval into three parts; comparing the probe heights allows one outer part to be removed.](img/02.svg)

### The idea in plain words

Ternary search evaluates two interior positions. It uses their relative heights to decide which outer portion of a unimodal interval can be discarded. It repeats this until the interval is small. On an integer domain, check all remaining candidates. On a real domain, stop at a chosen precision or iteration bound.

We will assume strict decrease on the left of the minimum region and strict increase on the right, while allowing a flat minimum region. A convex function on a compact interval has this property apart from possible endpoint or constant cases. A weaker function with shelves above its minimum can defeat the equality rule.

### A tiny example by hand

Minimise f(x)=(x-6)^2 for integer x from 0 through 12.

| l | r | m1 | m2 | f(m1) | f(m2) | Next interval |
|---:|---:|---:|---:|---:|---:|---|
| 0 | 12 | 4 | 8 | 4 | 4 | [4,8] |
| 4 | 8 | 5 | 7 | 1 | 1 | [5,7] |

> [!pause] Why not continue splitting [5,7]?
> It has only three integer positions. Evaluate them directly.

The remaining costs at 5,6,7 are 1,0,1. Return six. Both interior probes had equal heights at each narrowing step. The equality rule preserved the minimum.

Now consider f(x)=(x-10)^2 on the same interval. The first probes are 4 and 8, with costs 36 and 4. Since the later probe is lower, discard positions up to and including 4. The minimum at 10 stays within [5,12].

### The precise version

For the integer version maintain a closed interval. While its width r-l exceeds three, choose m1=l+(r-l)/3 and m2=r-(r-l)/3. These are distinct interior integers. If f(m1)>f(m2), set l=m1+1. If f(m1)<f(m2), set r=m2-1. Otherwise set l=m1 and r=m2.

{{code: SRC-08/search.hpp region=ternary_int}}

Finally enumerate every remaining integer; the code returns a minimising point. It does not promise the leftmost minimiser of a wide flat minimum. If a tie rule requires the leftmost minimiser and the objective is discrete convex, the adjacent binary search in [[SRC-08.01]] provides it. If the interval extremes can approach opposite signed 64-bit limits, r-l may overflow. The shown integer code assumes a representable nonnegative width. Establish this bound from the problem or use arithmetic with a wider range.

For real x, use the same probe fractions with double values. Keep closed intervals including the probes. Perform a fixed number of iterations; the example code uses 120. Repeated narrowing eventually reaches the precision limits of the floating-point representation, at which point new probes can round to existing points. A fixed iteration count ensures termination, although extra iterations cannot recover lost precision.

{{code: SRC-08/search.hpp region=ternary_real}}

To use either version, implement a function or lambda for the objective. It should return a finite value on the entire interval. Undefined expressions, division by zero, NaN and overflow invalidate comparisons. Check the domain before starting.

### Why it works

Assume the minimum region is the interval [a,b]; to its left the function is strictly decreasing and to its right strictly increasing. If f(m1)>f(m2), consider what would happen if the minimum were entirely at or before m1. Both sample points would be on or to the right of that region. The value could stay constant through the minimum region, then increase strictly. It could not decrease from m1 to m2. This contradicts f(m1)>f(m2). Hence there is a minimiser to the right of m1. In fact m1 cannot be a minimising point. Removing the left through m1 preserves an optimum in the integer version.

The symmetric argument covers f(m1)<f(m2): a minimiser lies strictly before m2, so dropping the right through m2 is safe.

For equality, either the two points lie on opposite sides of the minimum, or they are both inside the flat minimum region. Under the strong valley condition, they cannot be two distinct points on the same strictly monotone side. Thus the interval between them contains at least one minimising point. Narrowing to that interval preserves an optimum.

This proof explains a caveat. On a weakly decreasing sequence with an equal-height shelf above the minimum, two equal probe values may both be on the same side. For example the values 5,5,5,5,5,2,0 over positions zero through six have a minimum at six. Probes at two and four both return 5. Narrowing to [2,4] would lose the answer. A monotone predicate derived from stronger convexity or a different search argument is needed.

In our integer loop every retained interval is strictly shorter, since both probes lie inside the old interval and are distinct. The invariant preserves at least one optimum. The final direct scan considers all remaining points and returns the minimum among them, which is therefore a global minimum.

### What it costs

Each non-equality iteration keeps roughly two thirds of the interval. An equality iteration keeps at most that much and sometimes only one third. Rounding affects only a constant number of positions. With initial integer width W, after O(log W) iterations the width is small enough for a direct scan. Two evaluations occur each iteration, so total evaluation work is O(T log W) if a call costs O(T).

For a real interval of initial width R and desired width epsilon, after k iterations its width is at most R(2/3)^k in exact arithmetic. To make this at most epsilon, take k >= log(R/epsilon)/log(3/2). Starting from R=1,000,000 and targeting epsilon=10^-6, the ratio is 10^12. About 69 iterations suffice in exact arithmetic. Using 120 gives extra margin for ordinary-sized finite inputs, though floating-point precision imposes its own floor.

Distinguish position error from objective error. If the problem accepts the minimum objective value with tolerance, evaluating at a position close to a minimiser may be sufficient. A steep objective can magnify even a small position error. Conversely a flat objective can make position poorly determined while many objective values are nearly equal. Read the judge's actual tolerance rule.

### Example problem E1: Integer production size

A factory chooses an integer batch size from 0 through 15. Its cost is f(x)=|x-9| + |x-11|. This is convex as a sum of absolute values. The interval from nine through eleven gives the minimum cost two.

At the first step, probes five and ten have costs ten and two, respectively. Since the later one is lower, retain [6,15]. Next probes nine and twelve have costs two and four. Retain [6,11]. Probes seven and ten have costs six and two, so retain [8,11]. The width is three. Directly check costs at 8,9,10,11 to obtain 4,2,2,2. The sample code returns nine from this particular search.

Could it always promise the smallest integer with minimum cost? No. If an equality step narrows to a subinterval strictly inside a large flat bottom, earlier minimisers can be removed. The algorithm is correct for the contract of finding any minimiser. For the leftmost minimiser use the monotone adjacent comparison.

### Example problem E2: Position along a track

Two delivery points lie at (0,3) and (8,3). A service depot must sit at (x,0) for 0<=x<=8. Minimise the sum of straight-line distances. The cost is sqrt(x^2+9)+sqrt((8-x)^2+9). Each term is convex because Euclidean distance is a norm and the argument depends affinely on x. Symmetry gives a minimum at x=4, and direct evaluation yields 5+5=10.

The symmetry proof already solves this particular case. With unequal delivery heights or additional points you may have no such easy formula. The convexity proof survives, so ternary search is still available. Evaluate the distances with hypot if large coordinates make manual squaring risky. Use double or long double following the prescribed numeric range.

When checking a program for this problem, include a case where the minimum lies at the left or right endpoint, a symmetric case with known answer, and cases where distances are nearly equal. Compare against an independent dense scan for small ranges or a mathematically justified solution for special cases. Do not label a dense floating-point scan a proof of the optimum.

### Where the picture breaks

Scouts can compare exact heights without numerical noise. A real evaluator may round values so that distinguishable positions appear tied. Choosing a reasonable tolerance and sufficient numeric precision is part of the algorithm. Also, two equal scout heights only imply a central optimum under the stated valley condition.

### Mistakes and misconceptions

> [!watch] Asking only one position
> `f(5) = 1` does not tell you whether the bottom is to the left or to the right. You need two values to see a slope: two inner positions, or `m` and its neighbour `m + 1`.

> [!watch] Discarding the wrong side
> For (x-10)^2 on [0,12], f(4)>f(8). Keeping the left would remove 10.

> [!watch] Equal values on a step
> `5 5 5 1 5`: both probes see 5 and say nothing about the direction. If you cut the right part, the 1 is gone. Equal values may be cut only if they cannot occur outside the bottom. Otherwise the method is not allowed.

> [!watch] Going on when two positions are left
> For `l = 3`, `r = 4` a third of the width is 0, so both probes may fall on the ends, and the interval stays the same: an endless loop. Stop when three or fewer positions are left, and test them all.

> [!watch] Expecting the leftmost of several best positions
> On a flat bottom 0, 0, 0 both probes are equal, and either side may be cut. The value is right, but the position may be any of the three. If the leftmost one is wanted, use `f(m) <= f(m + 1)` with binary search.

> [!watch] Overflow of the width
> From -2·10^9 to 2·10^9 the width is 4 · 10^9, too large for `int`, although both ends fit into it. The thirds then lie outside the interval. Use `long long`.

> [!watch] Mixing up error in position and error in value
> Near a flat bottom a position error of 10^-4 changes the value by only 10^-8. On a steep slope of 10^6 it changes it by 100. Read which of the two the judge measures, and choose the number of steps for that.

### Check yourself

When f(m1)>f(m2), which side is discarded?

<details class="answer">
<summary>Follow the lower scout</summary>

The left part, `m1` included: the bottom lies to the right of `m1`.

</details>

Why do we keep both probes in the equality interval?

<details class="answer">
<summary>The optimum may be a probe</summary>

If one or both probes are minimum, excluding them could remove valid answers.

</details>

Why scan the final small integer interval?

<details class="answer">
<summary>Rounding stops progress</summary>

With 3 or fewer places the two probes fall on the same place or do not shrink the range any more: an endless loop. Comparing the last few directly is short and always ends.

</details>

What happens to the ideal real width after k steps?

<details class="answer">
<summary>Geometric shrink</summary>

At most the first width times `(2/3)^k`, since each step removes a third. For a factor of 10^9 you need about 51 steps.

</details>

Is uniform rounding error harmless?

<details class="answer">
<summary>Compare the difference</summary>

Not always. If evaluation errors change the comparison sign, elimination may be wrong.

</details>

What shape condition makes equal-height elimination valid?

<details class="answer">
<summary>Strict sides</summary>

The function must fall strictly on the left, may be flat only at the bottom, and must rise strictly on the right. Then equal values lie on both sides of the bottom, or on it.

</details>

### Change one thing

For f(x)=(x-6)^2 on [0,12], change the interval to [8,12]. The valley bottom is outside the domain. The function increases throughout the permitted interval, so the search retains the left side and returns eight.

### Variants and extensions

For maximisation, apply the same search to the negative of the objective or reverse the comparisons, with a corresponding single hill shape. Golden-section search reuses one evaluation per iteration, which is valuable for expensive real-valued objectives.

### Verified program outputs

Here is what the finished program printed on some small cases. The input column shows the values in the order the program reads them.

{{trace: SRC-08/02.trace.md}}

### Quick recap

Compare two interior values under a proved valley condition. Discard only a region that cannot contain the needed optimum. Scan small integer intervals and choose real stopping precision from the actual constraints.
