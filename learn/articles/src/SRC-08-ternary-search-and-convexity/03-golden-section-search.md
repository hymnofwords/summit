---
id: SRC-08.03
title: "Golden-section search"
level: L4
hard: false
prereqs: [SRC-08.02]
cues: ["golden-section search"]
---

> [!story]
> A lab can evaluate the efficiency of a machine at a proposed temperature, but each evaluation takes thirty seconds. The loss curve is unimodal across the operating range. Ternary search would need two new evaluations each round. Can we arrange the probes so one old measurement is still useful after narrowing the interval? Reusing a single evaluation can save substantial time when evaluating a function is much more expensive than ordinary arithmetic.

### The picture

> [!picture] Two sliding markers on a ruler
> Place two markers symmetrically inside a ruler segment. After throwing away one outer piece, an old interior marker should land at exactly the required interior position of the shorter ruler. Then only the missing marker needs a new measurement.
>
> | In the situation | In the method |
> |---|---|
> | ruler | current interval |
> | two markers | interior evaluation positions |
> | old reading | cached objective value |
> | self-similar placement | golden ratio spacing |

![The golden interior points divide an interval so that one surviving point can be reused after either outer region is discarded.](img/03.svg)

### The idea in plain words

Golden-section search uses the same valley elimination logic as ternary search. Its difference lies in where it places the two probes. It chooses a fixed fraction of the interval so that after throwing away one outer part, one of the old interior points becomes an interior point of the new interval. Its function value can then be reused.

### A tiny example by hand

Start with an interval [0,10], and f(x)=(x-6)^2. Let q=(sqrt(5)-1)/2, approximately 0.618. The two probe locations are x=10-0.618*10=3.820 and y=0+0.618*10=6.180.

| Interval | x | y | approximate f(x) | approximate f(y) |
|---|---:|---:|---:|---:|
| [0,10] | 3.820 | 6.180 | 4.752 | 0.032 |
| [3.820,10] | 6.180 | 7.639 | 0.032 | 2.686 |
| [3.820,7.639] | 5.279 | 6.180 | 0.520 | 0.032 |

> [!pause] Which value can be reused at the second row?
> Compare the two rows' coordinates.

The later sample 6.180 becomes the earlier sample after the first cut. Its cost did not change. Reuse it. When narrowing the other way, 6.180 survives again, now becoming the later sample.

This reuse is the whole idea. Moving the interval endpoints without moving the corresponding cached values correctly would cause the comparisons to refer to the wrong coordinates.

### The precise version

Let L and R be the endpoints and w=R-L be the interval width. Choose x=R-qw and y=L+qw. Since q is between one half and one, x<y. Evaluate f(x) and f(y) once.

If f(x)<=f(y), keep [L,y]. The old x becomes the new y, and its value becomes the new right-probe value. Compute the new x using the shortened interval and evaluate it.

Otherwise keep [x,R]. The old y becomes the new x, together with its cached value. Compute the new y and evaluate it. Repeat enough times to reach the required precision. Return the midpoint of the final interval.

{{code: SRC-08/search.hpp region=golden}}

The ordinary real ternary code provides a useful baseline when you want the same valley invariant without carrying cached evaluations.

{{code: SRC-08/search.hpp region=ternary_real}}

For an exact comparison at equality, keeping [L,y] is safe under the same strong valley assumption as before. A minimum exists in [x,y], which is contained in [L,y]. The choice to retain two golden fractions rather than narrowing to [x,y] preserves the reuse property. It is also safe for a flat minimum: at least one minimum remains.

### Why it works

First derive the spacing fraction rather than memorising it. Suppose we discard the left part and retain [x,R]. Its width is R-x=qw. The required new left interior point is R-q(qw), which equals R-q^2 w. We want it to equal the old right interior point y=L+qw.

Since R=L+w, equality requires

L+w-q^2 w = L+qw.

For positive width w, cancel w to obtain 1-q^2=q, or q^2+q=1. The positive root is q=(sqrt(5)-1)/2. This is the reciprocal of the golden ratio. The symmetric calculation shows reuse when discarding the right part.

Next prove the search invariant. Assume the current interval contains at least one global minimiser and the function obeys the valley condition. If f(x)<=f(y), a minimiser must exist no later than y. When the inequality is strict, the strictly smaller left probe rules out a minimum entirely beyond the right probe. With equality, a minimum exists between the probes, as proved in [[SRC-08.02]]. So [L,y] preserves a minimiser. If f(x)>f(y), the symmetric elimination preserves one in [x,R].

The algebraic spacing ensures that the old interior point reused by the next iteration is exactly the desired coordinate in exact arithmetic. Its value remains valid because f is a fixed function. Therefore no additional evaluation of it is needed. The newly computed point supplies the only missing value.

Each retained interval has width qw. Since q<1, the widths form a decreasing geometric sequence and tend to zero. Under exact arithmetic, if we stop after enough iterations, any point in the final interval is within its width of at least one minimiser. Returning the midpoint improves that distance bound to at most half the width. A fixed number of iterations gives a finite termination argument even when numeric rounding stops progress.

The proof requires evaluations of the same deterministic objective. If f depends on time, random sampling or mutable state, a cached value may no longer represent the current function. The search could then be invalid whether it caches or reevaluates. Noisy optimisation needs a separate approach.

### What it costs

The method begins with two function evaluations. Each of k iterations adds one. Thus it costs k+2 objective calls, plus O(k) arithmetic. In exact arithmetic the interval width becomes R q^k. To make that width at most epsilon, choose k >= log(R/epsilon)/log(1/q).

For initial width 1000 and target width 10^-6, the ratio is 10^9. Since log(1/q) is approximately 0.4812, about 44 iterations suffice. Golden-section needs roughly 46 evaluations. Ordinary ternary search with shrink factor 2/3 needs about 52 iterations and 104 evaluations in the worst case. The comparison is based on exact arithmetic and the stated worst-case shrink factors. Equality cuts may improve ordinary ternary search in particular cases.

The benefit is largest when evaluating f is costly. If f is one or two arithmetic operations, the difference may matter less than code simplicity or floating-point behaviour. If f is itself a simulation, a shortest-path computation or a full scan of a dataset, reducing evaluations can save more.

The golden search fraction is a real number. On integer domains, rounding its probe locations can cause reuse to fail or produce duplicate probes. For integer discrete convex minimisation, adjacent binary search is often preferable. The Fibonacci search method uses integer lengths related to consecutive Fibonacci numbers to achieve a related reuse idea under a fixed comparison budget, but needs careful endpoint handling.

Floating-point evaluation introduces another bound. For very large coordinates with tiny desired absolute precision, neighbouring representable double values may be farther apart than the requested accuracy. Rescale the variable if possible, or choose a type and error model appropriate to the task. The loop may keep running after no new distinct probes can be represented. It still terminates at its fixed iteration count.

### Example problem E1: Calibration with expensive readings

A machine calibration objective is f(t)=(t-2.5)^2+7 over the interval [0,10]. The laboratory will pay for only a limited number of measurements. Its optimum is known mathematically at 2.5, which gives cost seven. Use that fact as an independent test of the numerical procedure.

The first two probes are about 3.820 and 6.180. Their relative squared deviations are about 1.742 and 13.542. The earlier probe is better, so retain [0,6.180]. The old x=3.820 becomes the new y. Only the new x around 2.361 needs evaluation. Its squared deviation is about 0.019, so the next comparison favours the new x. The interval keeps shrinking around 2.5.

If a measurement requires thirty seconds, fifty calls cost twenty-five minutes. A hundred calls cost fifty minutes. In a contest, the cost may be CPU time rather than physical measurement, but the arithmetic is the same. Count actual calls when the budget matters.

### Example problem E2: The minimiser at an endpoint

Suppose a function f(x)=x over [2,12] is evaluated by golden-section search. It is strictly increasing, with minimum at x=2. Every comparison favours the left probe. The right boundary moves inward while the left endpoint remains two. The final midpoint approaches two from above. For a question requesting an approximate coordinate, that may meet the tolerance.

If the problem demands an exact endpoint choice from a finite list, a real-coordinate approximation may be insufficient. Consider evaluating the final candidate and both original endpoints if the objective comparison can distinguish them. When the problem is over actual integer choices, use an integer algorithm instead.

The endpoint case is a useful test because it catches code that assumes a derivative sign change inside the interval or that always returns an interior point far from a boundary.

### Where the picture breaks

A physical ruler can be cut at exactly the mathematical position. Floating-point positions and cached coordinates have rounding error. The implementation reuses the original stored coordinate and cost rather than asserting exact bitwise equality with a recomputed position. This makes the stored relationship between sample and score explicit.

### Mistakes and misconceptions

> [!watch] The wrong ratio
> With thirds the probes on 0 to 9 stand at 3 and 6. After the cut to 0 to 6, 2 and 4 are needed, and the old one stands at 3. So nothing can be reused. Only the ratio 0.618… puts the old probe in a right place.

> [!watch] Computing the old probe again
> With two new values in each step you pay twice as much and lose the point of the method. One of the old probes lies exactly where a new one is needed. Carry its **value** over, and compute only the other.

> [!watch] Moving the position without its value
> The left part is cut, and the old `y` becomes the new `x`. If `fx` still holds the old value, you compare a position with a foreign height, and the next cut goes to the wrong side. Always move both: `x = y; fx = fy;`

> [!watch] Relying on equality on a step
> Both probes give 5, because the function has a flat piece above the bottom. The method cuts one side, perhaps the one with the bottom. Show first that equal values occur only on **both sides** of the bottom.

> [!watch] Expecting more precision than the type has
> Near 10^9 neighbouring `double` numbers are about 10^-7 apart. After 90 steps both probes are the same number, and nothing improves any more. In addition, the values near the bottom differ by less than their rounding error. A fixed number of steps is enough.

> [!watch] Using it with rounded whole numbers
> The trick works because the old probe stands exactly at the golden place. After rounding it does not, and the distances drift until both probes meet. For whole numbers use binary search on neighbouring values, or Fibonacci lengths.

> [!watch] Storing values of something that changes
> If the function measures time, or uses random numbers, a stored value no longer fits the next question. The comparison mixes old and new, and the search may cut off the bottom. The method needs a function that always gives the same answer.

### Check yourself

What equation characterises the spacing q?

<details class="answer">
<summary>Reuse the old probe</summary>

`q² + q = 1`. The remaining piece `q` is divided in the same ratio again, and the old probe stands at `q²`, which must be `1 − q`. The solution is about 0.618.

</details>

How many calls after k iterations?

<details class="answer">
<summary>Count initial readings</summary>

k+2, for a nontrivial interval with two initial evaluations.

</details>

When f(x)>f(y), which old point survives?

<details class="answer">
<summary>Keep the right interval</summary>

For a minimum, the part left of `x` is cut. The old `y` then stands exactly at the place of the new `x`, so its value is used again, and only the new `y` is computed.

</details>

What shrink factor does one iteration guarantee?

<details class="answer">
<summary>Compute the new width</summary>

The factor `q`, about 0.618, for each step, as long as rounding plays no role.

</details>

Why is a deterministic objective important?

<details class="answer">
<summary>Same coordinate, same value</summary>

The method stores a value and uses it later. If the function returned something else for the same place each time, the stored value would not fit the new comparison.

</details>

Can you guarantee absolute position accuracy below one representable spacing?

<details class="answer">
<summary>Representation bound</summary>

No. Near 10^9 neighbouring `double` numbers are about 10^-7 apart, so nothing finer exists. In addition, near the bottom the function values become equal even earlier.

</details>

### Change one thing

Change the calibration optimum from 2.5 to 8. The first right probe is now closer to the minimum, so retain the interval beginning at the left probe. Reuse the old right-probe coordinate as the new left probe. The proof and shrink factor are unchanged.

### Variants and extensions

For smooth functions with derivatives, a derivative-based method may find a minimiser with different evaluation costs. Golden-section search is a derivative-free method for a one-dimensional valley. It is especially useful when reliable objective evaluation is expensive.

### Verified program outputs

Here is what the finished program printed on some small cases. The input column shows the values in the order the program reads them.

{{trace: SRC-08/03.trace.md}}

### Quick recap

Golden-section search places two probes with ratio q=(sqrt(5)-1)/2. The spacing lets a surviving probe move into its new role, preserving one objective result per round.
