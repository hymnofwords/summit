---
id: NT-08.05
title: "Floor sums and lattice points, the Stern–Brocot tree and continued fractions"
level: L8
hard: false
prereqs: [NT-08.04]
cues: ["floor sum", "lattice points", "Stern-Brocot tree", "continued fractions", "simplest fraction", "Pick theorem", "mediant"]
---

> [!story] The orchard fence
> A farmer plants trees on a square grid and then runs a straight fence across one corner. They want the number of trees on the near side.
>
> Counting row by row takes as many steps as there are rows. A second farmer turns the picture on its side, removes whole rectangles, and is left with a smaller triangle of the same kind.

**Lattice points** under a line are counted by the **floor sum**, which shrinks like the Euclidean algorithm. The same algorithm builds **continued fractions** and walks the **Stern-Brocot tree**.

### The picture: mediants between neighbours

> [!picture] Walking down the tree
> Each fraction is the mediant of its two ancestors.
>
> | In the orchard | In the program |
> |---|---|
> | a fence line | a x + b y ≤ c |
> | a tree | a lattice point |
> | turning the picture | swapping slope and axis |
> | whole rectangles | integer part of the slope |
> | the best peg | simplest fraction in a gap |

![The tree of fractions: each new fraction is built from its two neighbours above](img/lattice.svg)

### The idea in plain words

Cut the triangle into columns. In each column the points stand from the ground up to the fence. Counting them is one division, rounded down, plus one for the point on the ground. What remains is a long sum of rounded divisions. There may be 10^9 of them, so adding them one by one is too slow. The trick is to shrink and turn the picture, exactly as Euclid's algorithm shrinks two numbers.

For each `x` from 0 to `c/a` there are `(c - a x)/b + 1` points. Summing those floors is the floor sum, computed in logarithmic time.

### A tiny example by hand

`3x + 5y ≤ 15`.

> [!pause] Before the table: predict
> How many points?

> [!pause] Predict first
> Why count x backwards?

<details class="answer">
<summary>Then check</summary>

So that the offset inside the floor is never negative. From the right end, the first column has the small remainder of `c` as its offset.

</details>

{{trace: NT-08/lattice.trace.md}}

Columns give `4 + 3 + 2 + 2 + 1 + 1 = 13`.

Take the column `x = 1`. The condition says `5y ≤ 12`, so `y` can be 0, 1 or 2: 3 points. In the column `x = 5` nothing is left for `y`, so only the point on the ground remains.

Read the columns from right to left and the amount left for `5y` grows: 0, 3, 6, 9, 12, 15. It starts at 0 and rises by 3 each time. This is the form that the floor sum wants, with no negative slope. That is the reason for counting backwards.

### The precise version

With `n = c/a + 1`, reversing `x` turns `c - a x` into `a i + c - a (n-1)`, so the answer is `floorSum(n, b, a, c - a(n-1)) + n`.

{{code: NT-08/lattice.teach.cpp region=solve}}

Rules to remember:

1. **Keep a and b non-negative** inside the floor.
2. **Reverse or shift** negative slopes.
3. **Watch the size of n squared.**
4. **Count boundary points** as the statement says.

### Why it works

**In one breath.** Removing whole multiples and swapping the axes reduces the numbers exactly as the Euclidean algorithm does.

**In more detail.** If `a ≥ m`, each term contains `(a/m)·i` in full, which sums to a triangle number; the same for `b`. Once `a, b < m`, the sum counts points `(i, j)` with `1 ≤ j ≤ (a i + b)/m`. Counting those by rows `j` instead of columns gives another floor sum with modulus `a` and slope `m`. The pair `(m, a)` shrinks like a gcd computation, so there are `O(log)` rounds.

**Check on the tiny example.** `n = 6, m = 5, a = 3, b = 0`: floors of `0, 3, 6, 9, 12, 15` over 5 sum to `0+0+1+1+2+3 = 7`, plus 6 gives 13. ✓

### What it costs

`O(log min(a, b))`.

Each round replaces the larger number by a remainder, as in the gcd. For numbers up to 10^9 that means at most about 45 rounds, although there may be 10^9 columns.

### Example problem E1: fenced trees

> **Problem.** Count points with `x, y ≥ 0` and `a x + b y ≤ c`.
>
> Limits: `a, b ≤ 30`, `c ≤ 500` in the tests.
>
> Example: `c = 0` gives 1.

**Plan.** Reverse the columns, then floor sum.

**Testing.** Compared with the double loop.

**Contest version.**

{{code: NT-08/lattice.contest.cpp region=snippet}}

### The Stern-Brocot tree

Start with the neighbours `0/1` and `1/0`. Between two neighbours `a/b < c/d` put the mediant `(a+c)/(b+d)`, and repeat. Every positive fraction appears exactly once, in lowest terms, and reading left to right gives them in increasing order. Neighbours satisfy `b c - a d = 1`, which is why no fraction with a smaller denominator can sit between them. To find a fraction, compare with the mediant and go left or right; to go fast, jump many steps in one direction at once, and those jump lengths are the terms of the continued fraction.

### Continued fractions

`649/200 = 3 + 1/(4 + 1/(12 + 1/4))`, written `[3; 4, 12, 4]`. The terms are the quotients of the Euclidean algorithm. Cutting the expansion early gives **convergents** `3, 13/4, 159/49, 649/200`, built by `h = t·h1 + h2` and `k = t·k1 + k2` for each term `t`. A convergent is closer to the value than any fraction with a smaller denominator.

### Simplest fraction in an interval

If an integer fits strictly inside `(a/b, c/d)`, it is the answer. Otherwise both ends share the integer part; subtract it, take reciprocals, which swaps the ends, and recurse.

{{code: NT-08/simplest.teach.cpp region=solve}}

Between `5/7` and `3/4` the recursion visits `(4/3, 7/5)`, then `(5/2, 3)`, then an interval starting at zero, and unwinds to `8/11`.

### Best approximation with a bound

To approximate a number with denominator at most `N`, walk the convergents until the next denominator would exceed `N`. The candidates are the last convergent and the last intermediate fraction `(h2 + t h1)/(k2 + t k1)` with the largest allowed `t`; compare the two exactly with integer cross products.

### Pick theorem

For a polygon with integer corners, `area = inside + boundary/2 - 1`. An edge from `(x1, y1)` to `(x2, y2)` carries `gcd(|dx|, |dy|)` boundary points per traversal. The area comes from the shoelace formula, so the interior count needs no loop at all, however large the coordinates.

### Counting with negative coefficients

If `a` is negative in the floor, add `ceil(-a/m)·m` to it and subtract the triangle number again; the same for `b`. Writing this once as a wrapper removes a whole class of sign mistakes.

### Where floor sums hide

Sums of `i mod m`, counts of `i` with `(a i + b) mod m` below a bound, and the number of fractions in a range with a given denominator limit are all floor sums in disguise, since `x mod m = x - m·floor(x/m)`.

### Worked example: good fractions for π

The continued fraction of π begins `[3; 7, 15, 1, ...]`. The convergents:

| fraction | error |
|:---:|:---|
| 3/1 | 0.14 |
| 22/7 | 0.0013 |
| 333/106 | 0.000083 |
| 355/113 | 0.00000027 |

They lie alternately below and above π. A large next term means that the present fraction is unusually good. After 355/113 comes the term 292, and indeed this fraction is right to six decimals.

Now a limit: the denominator may be at most 100. 333/106 is too large. Is 22/7 the best, then? No. Between the convergents there are intermediate fractions `(3 + 22t) / (1 + 7t)`. The largest permitted `t` is 14, which gives 311/99 with an error of 0.00018. That is seven times better than 22/7, and trying all denominators up to 100 confirms that nothing is better.

So with a bound always compare **two** candidates: the last permitted convergent and the last permitted intermediate fraction.

Compare them with whole numbers, not by their decimals.

### The polynomials behind the convergents

There is a direct formula for numerator and denominator. Define `K() = 1`, `K(a) = a` and

`K(a, b, c, ...) = a · K(b, c, ...) + K(c, ...)`.

These are called **continuants**. The value of `[a; b, c, d]` is `K(a, b, c, d) / K(b, c, d)`. For `[3; 4, 12, 4]`: `K(12, 4) = 49`, `K(4, 12, 4) = 4 · 49 + 4 = 200`, and `K(3, 4, 12, 4) = 3 · 200 + 49 = 649`. So `649/200`. ✓

Euler found how to read them without a recurrence: take the product of all terms, and add all products in which pairs of **neighbours** have been struck out. `K(a, b, c) = abc + c + a`. Since this rule looks the same from both ends, `K(a, b, c) = K(c, b, a)`. So if you reverse the terms, the numerator stays the same. With all terms equal to 1, the number of ways to strike out neighbours remains: Fibonacci numbers. That is why they are the slowest case for Euclid's algorithm.

### Where the picture breaks

> [!picture] Where the orchard differs
> Real fences are not integral.
>
> | The picture says | What to remember |
> |---|---|
> | trees on the fence | decide if they count |
> | one fence | polygons need Pick or several sums |
> | turning the picture | negative slopes need a shift |
> | nearest peg | simplest is not the same as nearest |

### Mistakes and misconceptions

> [!watch] A negative offset inside the floor
> The recursion is proved for `a, b >= 0`. With the offset -3 the first quotient is rounded the wrong way, and the whole sum is off by a multiple of `n`. Count the columns from the other side, so that the offset is the remainder of `c`, or add a multiple of `m` and correct afterwards.

> [!watch] Trusting `/` for negative numbers
> The floor of `-1/2` is -1, but C++ gives 0. For points to the left of the axis, one point per column is then counted too many. Write a helper: `q = a / b; if (a % b != 0 && (a < 0) != (b < 0)) --q;`

> [!watch] Overflow of the triangle number
> `n(n-1)/2 · (a/m)` with `n = a = 10^9` and `m = 1` is about 5·10^26. Even when the final result is asked modulo something, this product comes first. Reduce each factor, or use `__int128`.

> [!watch] Comparing fractions as decimals
> `333333333/1000000000` and `333333334/1000000000` are still different as `double`. With 18-digit numbers they are not. Compare `a · d < b · c` in whole numbers, with 128 bits if needed.

> [!watch] Open or closed ends
> "Strictly between 1/3 and 1/2" does not allow 1/2, the simplest candidate. If your test uses `<=`, you print 1/2 instead of 2/5. Write down for each end whether it belongs, and test exactly this case.

> [!watch] Walking the tree step by step
> The fraction `1/1000000000` lies 10^9 - 1 steps to the left of the root. One mediant per step takes seconds. Compute with a division how many equal turns follow, and make them in one jump. Then about 60 jumps are enough.

> [!watch] Rejecting the fraction 1/0
> The tree starts between `0/1` and `1/0`. The second one is no number, only the upper fence. A helper that divides, or reduces by a gcd and rejects zero, breaks the first mediant `1/1`. Keep fractions as pairs, and never divide them.

### Check yourself

**1. Predict.** Mediant of 1/2 and 2/3.

<details class="answer">
<summary>Add</summary>

3/5.

</details>

**2. True or false.** Every positive fraction occurs once in the tree.

<details class="answer">
<summary>Lowest terms</summary>

True, and in lowest terms. The path to it is given by Euclid's algorithm on numerator and denominator.

</details>

**3. Find the bug.** floorSum(c/a, b, a, c).

<details class="answer">
<summary>Count and offset</summary>

There are `c/a + 1` columns, because `x = 0` counts too. And `c` alone is not the offset: read from the right end, it is `c − a(n − 1)`, which is never negative.

</details>

**4. What changes if....** x and y must be positive?

<details class="answer">
<summary>Shift</summary>

Replace `c` by `c − a − b`. With `x = x' + 1` and `y = y' + 1`, `x'` and `y'` may be 0 again, and the extra `a + b` moves to the other side.

</details>

**5. Compute by hand.** Expansion of 13/4.

<details class="answer">
<summary>Euclid</summary>

`[3; 4]`, since `13/4 = 3 + 1/4`.

</details>

**6. Explain it back.** Why is it logarithmic?

<details class="answer">
<summary>Gcd</summary>

Each round replaces the pair `(a, m)` by `(m, a mod m)`, just like Euclid. After two rounds the numbers are at most half as large.

</details>

**7. Cost.** c = 10^18?

<details class="answer">
<summary>Log</summary>

Under a hundred rounds, because the numbers shrink as in Euclid's algorithm. But the products need 128 bits, and the result may be larger than 64 bits.

</details>

### A contest walk-through

Count pairs `(x, y)` with `1 ≤ x ≤ N` and `1 ≤ y ≤ x·p/q`. That is the sum of `floor(x p / q)` for `x` from 1 to `N`, which is the floor sum with `n = N + 1`, `m = q`, `a = p`, `b = 0`, because the term for `x = 0` is zero. If the condition is strict, `y < x p / q`, use `floor((x p - 1)/q)` and start at `x = 1` by shifting: `floor((p i + p - 1)/q)` for `i` below `N`. Writing the off-by-one choices down as a shift of `b` is the reliable way; adjusting the final total by hand is where errors come from.

### A trace of the floor sum

For `3x + 5y <= 15` the call is `floorSum(6, 5, 3, 0)`. Here `a < m` and `b < m`, so nothing is removed. The top value is `3·6 + 0 = 18`, at least 5, so the new problem has `n = 18/5 = 3`, offset `18 % 5 = 3`, and the slope and modulus swapped: `floorSum(3, 3, 5, 3)`. Now `a >= m`: add `3·2/2·1 = 3` and reduce `a` to 2. Also `b >= m`: add `3·1 = 3` and reduce `b` to 0. The top is `6`, so `n = 2`, offset 0, modulus 2, slope 3. Remove the whole part of the slope: add `1`. Then top is `2`, so `n = 1`, offset 0, modulus 1, slope 2: the whole part adds 0 and the loop ends. The total is `3 + 3 + 1 = 7`, and adding the 6 points on the lower row of each column gives 13.

### Why the convergents are neighbours

Consecutive convergents satisfy `h·k1 - h1·k = ±1`. So they are adjacent in the tree sense, and their mediants are exactly the intermediate fractions. This also gives a quick inverse: the convergent before `a/b` solves `a x - b y = ±1`, which is the extended Euclidean algorithm seen from another side.

### Precision

Comparing `p/q` with `r/s` must be done as `p·s` against `r·q`. With values near `10^18` those products need 128 bits. Doubles lose the difference between neighbouring fractions once denominators pass about `10^8`, and the wrong branch is then taken without any warning.

### Writing the recursion safely

The routine keeps four numbers and changes all of them each round, so write the order of updates once and do not rearrange it. First strip the whole multiples from the slope and offset, because the later division assumes both are below the modulus. Then compute the top value, stop if nothing reaches the modulus, and only then swap. With `n` and `m` near `10^9` the intermediate `a·n + b` is about `10^18` and still fits; beyond that use a 128-bit type.

### A second use of the tree

To recover a fraction from its decimal or modular image, walk the tree and stop when the residue matches with a small numerator and denominator. The same Euclidean loop, stopped halfway, rebuilds `p/q` from `p·q^-1 mod M` when both are below the square root of half of `M`. This is how printed remainders are turned back into readable fractions while debugging probability problems.

### Change one thing

Count points under the line with `x` limited to at most `X`. Predict. Take the smaller of `X + 1` and `c/a + 1` columns.

### Variants and extensions

- **Pick's theorem.** Area = inside points + border points/2 − 1. A floor sum counts points under a slanted line, Pick counts them in a whole polygon ([[GEO-01.06]]).
- **Best approximation.** The fraction with the smallest denominator between two bounds is the first node of the Stern–Brocot tree that lies between them.
- **Sums of remainders.** `Σ (a·i mod m)` is `Σ a·i` minus `m` times a floor sum.
- **Farey neighbours.** Neighbours `a/b < c/d` in the list of all fractions with denominators up to `n` satisfy `bc − ad = 1`. The next one follows from the last two.

### What to practise next

- Draw three levels of the tree.
- Trace a floor sum.
- Continue with Pell equations.

### Quick recap

- Columns become a floor sum.
- Euclid shrinks it.
- Mediants build all fractions.
- Convergents are best.
