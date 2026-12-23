---
id: SRC-08.04
title: "Convex functions and minimising sums (median, mean)"
level: L4
hard: false
prereqs: [SRC-08.03]
cues: ["convex functions and minimising sums (median, mean)"]
---

> [!story]
> A repair van must park somewhere on a straight street. Customers are at positions 1, 2, 3, 10 and 14. The company pays the sum of walking distances to the van. The average position is six, but would parking at six minimise the distance? Choosing the wrong centre may substantially increase the total cost.
> We will derive the best position from the kind of cost, rather than applying search to every possible coordinate.

### The picture

> [!picture] Customers pulling a rope
> Imagine a rope attached to the van. Each customer to its left pulls with force one to the left; each customer to its right pulls with force one to the right. Moving the van a little toward the side with more customers reduces the sum of distances. At a median, neither side has a majority.
>
> | In the situation | In the method |
> |---|---|
> | a customer | one absolute-distance term |
> | a pull of one | slope magnitude |
> | balance of left and right pulls | median condition |
> | heavier customer | positive weight in a weighted median |

![Five positions on a line; the median splits at most two customers strictly to each side and minimises total absolute distance.](img/04.svg)

### The idea in plain words

For the sum of absolute distances to a collection of points on a line, a median minimises the sum. For the sum of squared distances, the arithmetic mean minimises it. These statements concern the objective itself. They follow from different mathematical arguments and should not be interchanged.

### A tiny example by hand

Take positions 1,2,3,10,14. Their sum is 30, so the mean is six. The middle sorted position is three, so the median is three.

| Candidate x | Absolute distances | Absolute sum |
|---|---|---:|
| 2 | 1,0,1,8,12 | 22 |
| 3 | 2,1,0,7,11 | 21 |
| 4 | 3,2,1,6,10 | 22 |
| 6 | 5,4,3,4,8 | 24 |

> [!pause] Which point gives the smallest absolute sum?
> Moving right from three to four increases the sum by one. Count which terms increase and which decrease.

Three positions are at or left of three, and two are right of three. Moving one unit right makes the first three distances each increase by one and the other two each decrease by one. The net change is an increase of one.

Now square the distances. At x=3 the squared sum is 4+1+0+49+121=175. At x=6 it is 25+16+9+16+64=130. The mean has the smaller squared cost.

### The precise version

Sort the positions a[0] through a[n-1]. If n is odd, its median is a[n/2]. If n is even, every point between a[n/2-1] and a[n/2] minimises the absolute-distance sum. The upper median a[n/2] is an easy valid choice.

You need not fully sort for one median. Use nth_element from [[SRT-03.02]], then compute the sum of absolute differences in one scan.

{{code: SRC-08/search.hpp region=median}}

The function assumes at least one input position and a sum representable in signed 64 bits. It takes the vector by value because selection rearranges it. If the input positions are within plus or minus 10^9 and n<=200,000, each distance is at most two billion and the sum at most 4*10^14. The subtraction and sum are safe with I64. For wider coordinates, even subtracting before taking the absolute value may overflow; use a suitable wider representation and prove the bound.

The arithmetic mean for squared distance is the sum divided by n. For a real answer, accumulate in a type that can represent the needed precision.

{{code: SRC-08/search.hpp region=mean}}

If the answer must be an integer, test the two integers surrounding the mean. If the feasible interval is bounded, clamp the candidate to that interval. When comparing huge squared costs, calculating them may overflow even if the positions fit. Use the mathematical reduction to the closest integer to the mean or an adequately wide numeric type.

### Why it works

First prove the median result using paired points. Consider the smallest and largest positions p and q, with p<=q. The sum |x-p|+|x-q| is at least q-p, by the triangle inequality. Equality holds for every x between p and q, inclusive.

Pair the next smallest with the next largest, and continue. Each pair supplies a lower bound independent of x. All pair intervals are nested. If n is even, the intersection of the intervals is exactly the interval between the two central positions. Every x in that intersection achieves equality for every pair simultaneously, so it minimises their total. Any x outside the central interval fails equality for at least the central pair and gives a larger total.

If n is odd, a central unpaired position remains. Choosing x equal to it minimises the remaining term to zero while also satisfying every paired interval. This achieves the sum of all lower bounds, proving global optimality.

The slope argument gives another useful view. Between input positions, moving right by a small distance increases each distance to points on the left by that distance and decreases each distance to points on the right. The slope is count(left)-count(right). It increases as you pass positions. That is why the absolute-distance objective is convex. Its minimum occurs when at most half the points lie strictly on either side.

For squared distances, let mu be the arithmetic mean and write each x-a_i as (x-mu)+(mu-a_i). Expanding squares and summing yields

sum (x-a_i)^2 = n(x-mu)^2 + 2(x-mu) sum(mu-a_i) + sum(mu-a_i)^2.

The middle sum is zero by definition of mu, leaving n(x-mu)^2 plus a constant independent of x. Because n is positive, the minimum occurs at x=mu. For integer x, the closest integer to mu minimises the first term. If two integers are equally close, both attain the same minimum.

This derivation explains why an outlier shifts the mean more than the median. In the squared objective, moving away from an outlier costs quadratically more. In the absolute objective, the contribution of each customer to the local slope has the same magnitude regardless of its distance.

### What it costs

Selecting the median with nth_element has average linear comparison complexity. A subsequent scan calculates the sum in O(n). Sorting first costs O(n log n) and may be worthwhile when you also need multiple rank queries. Computing the mean takes O(n) additions and one division.

For a weighted median with positive weights, sort item positions and accumulate weights until the running total reaches at least half the full weight. The weighted absolute objective has slope total left weight minus total right weight, so its optimum occurs where neither strict side has more than half the weight. If a particular prefix sum equals half of the total, the entire gap to the next position is an optimal interval. You can use integer comparisons against half of the total with a carefully chosen representation rather than float rounding.

Consider a problem with n=10^6 and coordinates at most 10^9. The maximal absolute difference is two billion, and a sum of one million such differences is at most 2*10^15, within signed 64-bit range. The squared difference may reach 4*10^18. A sum of one million such squares is far beyond 64-bit range. Choosing the minimising coordinate by the mean can avoid calculating that large squared sum when the output only needs the position.

### Example problem E1: Weighted clinic visits

A clinic chooses a one-dimensional pickup location. Groups at 0,4,10 have daily passenger counts 1,5,2. The total weight is eight. At x=0, one passenger group is reached; the cumulative weight is one. At x=4 the cumulative weight becomes six, the first time it reaches half the total. The weighted median is four.

The weighted total cost at four is 1*4 + 5*0 + 2*6 = 16. At five it is 1*5 + 5*1 + 2*5 = 20. Moving right of four increases the cost from the six customers at or left of four and decreases the cost from the two customers at ten. The net change per unit is four.

If the weights were 4,1,3, the total would still be eight. The cumulative weight at zero would be exactly four, meaning every point from zero to four is optimal. At zero the cost is 4*0+1*4+3*10=34. At four it is 4*4+1*0+3*6=34. Your tie rule determines which minimising point to print.

### Example problem E2: Two-dimensional meeting point

Three participants are at (0,10), (4,2) and (8,8). A meeting location minimises the total Manhattan distance, which is the sum of absolute horizontal and vertical distances.

For each candidate (x,y), the objective splits into sum |x-a_i| plus sum |y-b_i|. The x-coordinate can be chosen independently to minimise the first term, and y independently minimises the second. The x median is four; the y median of 2,8,10 is eight. The point (4,8) gives horizontal total 4+0+4=8 and vertical total 2+6+0=8, for total sixteen.

Do not apply the same coordinatewise median formula to Euclidean distance. The square root of a sum of squares does not separate into independent horizontal and vertical sums. For a different distance metric, prove its structure from the actual formula.

### Example problem E3: When the centre is constrained

Suppose the repair van from the opening story can only park between positions 5 and 8. The unconstrained absolute-distance median is three, outside the permitted interval. Convexity says the cost cannot decrease as we move right beyond the minimum region. Therefore the constrained optimum is five. Its cost is 4+3+2+5+9=23.

If the allowed positions form an arbitrary finite set rather than an interval, consider the nearest allowed positions on either side of a minimising interval, if they exist. Compare their costs. Convexity orders values on each side, but the best candidate might be on either side depending on the slope. A simple nearest-coordinate rule is not automatically valid for asymmetric absolute-distance objectives.

### Where the picture breaks

The rope picture describes absolute distance where every customer has a constant slope magnitude away from its position. For squared distance, the pull grows with distance. Weighted absolute costs also assign different pull strengths. The proof must use the actual cost rather than a single image of balance.

### Mistakes and misconceptions

> [!watch] Choosing the mean for absolute distance
> The positions 1,2,3,10,14 have median three with cost 21, smaller than mean six with cost 24.

> [!watch] Using the median for squared distances
> For 1, 2, 3, 10, 14 the median 3 costs `4 + 1 + 0 + 49 + 121 = 175`. The mean 6 costs `25 + 16 + 9 + 16 + 64 = 130`. Squares punish the far points more, and pull the best place towards them.

> [!watch] Expecting only one best place for an even number
> For the points 2 and 8, every place from 2 to 8 costs 6. A judge may ask for the smallest one, or accept any. If you print `(2 + 8) / 2 = 5` and it expects 2, you are wrong. Read the tie rule.

> [!watch] Forgetting the weights
> One person at 0, one at 1, five at 10. Without weights the median is 1, with the cost `1 + 0 + 45 = 46`. In fact five of seven people are at 10, and there the cost is 19. Count each place as often as it has people.

> [!watch] Overflow before `abs`
> From -2·10^9 to 2·10^9 the difference is 4 · 10^9. In `int` it wraps round first, and `abs` gets a wrong number. Convert before you subtract: `abs((long long)a - b)`.

> [!watch] Taking the median of each coordinate for straight-line distance
> For (0,0), (4,0), (2,3) the medians give the place (2, 0) with the total distance 7. The place (2, 1.15) costs only about 6.46. The two coordinates can be separated for `|dx| + |dy|`, not for the root of the squares.

> [!watch] Forgetting the allowed region
> The mean is 6, but only places from 0 to 5 are allowed. Then 5 is the best: the cost has a single valley, so the nearest allowed place wins. Without that shape, moving to the border would not be justified.

### Check yourself

What minimises absolute distance for 1,4,9?

<details class="answer">
<summary>Middle sorted value</summary>

4, the middle value. A step away from it brings you closer to one point, but farther from the two others or from itself.

</details>

What is the interval of minimisers for 1,5,7,10?

<details class="answer">
<summary>Two middle values</summary>

Every place from 5 to 7. In between, two points lie on each side, so each step gains twice and loses twice: the sum stays the same.

</details>

What minimises squared distance for 0,0,9?

<details class="answer">
<summary>Arithmetic balance</summary>

The mean, 3. For squares the pull grows with the distance, and at the mean all pulls add up to 0: `3 + 3 − 6`. The median would be 0.

</details>

Why does pairing extremes prove the median result?

<details class="answer">
<summary>Achieve all lower bounds</summary>

Each pair contributes at least its endpoint distance. A median lies in all pair intervals and achieves equality.

</details>

How do you select a weighted median?

<details class="answer">
<summary>Half the total</summary>

Sort by position, then find the first cumulative weight reaching at least half.

</details>

When can two coordinate medians solve a plane problem?

<details class="answer">
<summary>Separable Manhattan cost</summary>

When the cost is the sum of the horizontal and the vertical distance. Then it falls into two separate sums, one for `x` and one for `y`. For straight-line distance this is not possible.

</details>

### Change one thing

Move the final customer from 14 to 100. The median of 1,2,3,10,100 stays three, while the mean becomes 23.2. Absolute distance still prefers the median; squared distance changes its minimiser substantially.

### Variants and extensions

Other losses lead to other optimal centres. A maximum distance on a line is minimised at the midpoint of the extreme positions. Nonnegative weighted squared distances are minimised at the weighted mean. Prove convexity and the appropriate objective identity before choosing a generic search.

### Verified program outputs

Here is what the finished program printed on some small cases. The input column shows the values in the order the program reads them.

{{trace: SRC-08/04.trace.md}}

### Quick recap

Absolute-distance costs minimise at a median, squared-distance costs at a mean. Pairing and square expansion establish these facts independently of numerical search. Use direct formulas when available.
