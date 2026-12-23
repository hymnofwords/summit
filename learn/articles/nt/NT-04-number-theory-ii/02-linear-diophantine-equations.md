---
id: NT-04.02
title: "Linear Diophantine equations"
level: L4
hard: false
prereqs: [NT-04.01]
cues: ["ax + by = c", "non-negative integer solutions", "exact change with two coins", "how many ways to pay", "count solutions", "linear Diophantine", "lattice points on a line", "buy exactly c"]
---

> [!story] The fruit stall
> A basket of apples at 25 pence each and oranges at 18 pence each costs exactly 839 pence. How many of each were bought? There is one equation and two unknowns, so school algebra says there are endless answers. But you cannot buy a third of an orange, or minus two apples.
>
> With whole numbers that are not negative, there is exactly one answer: 17 apples and 23 oranges. This section finds it, and counts the answers in cases with millions of them, without trying any one by one.

An equation whose unknowns must be integers is called **Diophantine**. The linear kind, `a*x + b*y = c`, has a tidy theory. It has a solution exactly when `gcd(a, b)` divides `c`. All solutions come from one solution by a fixed step. Counting the ones with `x, y >= 0` is then a question about how many steps fit.

### The picture: stepping stones on a path

> [!picture] A path of stepping stones across a garden
> The solutions are stones laid at equal gaps along one straight path. Some stones lie on the lawn, where both counts are non-negative. Others are in the flower bed, where one count is negative. You find one stone, learn the gap, and count how many stones are on the lawn.
>
> | In the garden | In the program |
> |---|---|
> | the straight path | the line `a*x + b*y = c` |
> | one stone you can reach | the particular solution from extended Euclid |
> | the gap between stones | `b/g` in `x` and `a/g` in `y` |
> | the lawn | the region `x >= 0` and `y >= 0` |
> | the first stone on the lawn | the smallest valid `x` |
> | counting stones on the lawn | `yMax / (a/g) + 1` |

![Five whole-number points on the line 3x + 5y = 41, three of them in the quadrant where both coordinates are at least zero. Each step adds 5 to x and takes 3 from y.](img/line.svg)

### The idea in plain words

**Divide by the gcd first.** If `g = gcd(a, b)` does not divide `c`, there is no solution, because the left side is always a multiple of `g`. Otherwise one solution comes from scaling the Bezout pair by `c/g`.

**Walk along the line.** Raising `x` by `b/g` and lowering `y` by `a/g` changes `a*x + b*y` by `a*b/g - b*a/g = 0`. So it keeps the total. These are the only moves that keep it. Among all solutions, the smallest non-negative `x` comes from reducing `x` modulo `b/g`.

**Count.** Starting at that smallest `x`, the matching `y` is as large as it can be. Each further stone costs `a/g` of `y`. The number of stones on the lawn is `yMax / (a/g)` rounded down, plus one.

### A tiny example by hand

Solve `25x + 18y = 839`. The extended algorithm gives `25 x (-5) + 18 x 7 = 1`. Multiply by `839`.

> [!pause] Before the table: predict
> One solution is `x = -4195, y = 5873`. The steps are `+18` in `x` and `-25` in `y`. Which `t` puts both counts above zero?

{{trace: NT-04/coins.trace.md}}

Only `t = 234` puts both counts at or above zero, giving `x = 17, y = 23`. Check: `25 x 17 + 18 x 23 = 425 + 414 = 839`.

### The precise version

**Theorem.** Let `g = gcd(a, b)` with `a, b >= 1`. The equation `a*x + b*y = c` has integer solutions exactly when `g` divides `c`. If `(x0, y0)` is one, then all of them are `x = x0 + t*(b/g)`, `y = y0 - t*(a/g)` for integers `t`.

**To count solutions with** `x, y >= 0` **when** `c >= 0`**:**
1. If `c % g != 0`, the count is `0`.
2. Find the smallest `x0 >= 0` with `a*x0 = c (mod b)`.
3. If `a*x0 > c`, the count is `0`.
4. Otherwise `yMax = (c - a*x0) / b` and the count is `yMax / (a/g) + 1`.

{{code: NT-04/coins.teach.cpp region=solve}}

Rules to remember:

1. **Reduce before multiplying.** The Bezout coefficient times `c/g` can pass `10^18`. Reduce both modulo `b/g`, then multiply in 128-bit.
2. **Compare** `a*x0` **with** `c` **in 128-bit too.** `x0` can be near `10^9` and `a` near `10^9`.
3. `c = 0` **has one solution,** `x = y = 0`. The formula gives it.
4. **Divide by the gcd for the steps.** Stepping by `b` instead of `b/g` misses solutions.

### Why it works

**In one breath.** The gcd controls whether the line has any lattice points, and the lattice points on it are equally spaced.

**Proof of the general form.** Suppose `(x, y)` and `(x0, y0)` both solve the equation. Subtracting gives `a*(x - x0) = b*(y0 - y)`. Divide by `g`: `A*(x - x0) = B*(y0 - y)` with `A = a/g`, `B = b/g` coprime. Then `B` divides `A*(x - x0)`, and since it shares no factor with `A`, it divides `x - x0`. So `x = x0 + t*B`, and putting that back gives `y = y0 - t*A`. The other direction is the substitution you already saw.

**Why the smallest** `x` **is right for counting.** `y` falls as `x` rises. So the smallest non-negative `x` gives the largest `y`. All valid solutions are `x0 + t*B` for `t = 0, 1, ..., yMax / A`, and there are `yMax / A + 1` of them.

**Why** `x0` **is found by an inverse.** `a*x = c (mod b)` is the same as `A*x = C (mod B)` after dividing by `g`. `A` and `B` are coprime, so `A` has an inverse modulo `B`, found by extended Euclid. Section [[NT-04.03]] treats the inverse on its own.

**Check on the tiny example.** `g = 1`, so `C = 839`, and `x0 = 17`. Then `yMax = 23` and `23 / 25 = 0`, so the count is `1`. ✓

### What it costs

One extended Euclid, about `O(log min(a, b))`, then a few divisions. For `c = 10^18` the answer can be around `10^18 / (a*b)` solutions, far too many to list, but counting them takes the same short time.

### Example problem E1: the stall's ledger

> **Problem.** Prices are `a` and `b`, and a sale totals exactly `c`. How many baskets are possible, and what is the smallest number of items of the first kind?
>
> Limits: `1 ≤ a, b ≤ 10^9`, `0 ≤ c ≤ 10^18`.
>
> Example: `6 10 7` gives `0 -1`. `3 5 7` gives `0 -1`. `25 18 839` gives `1 17`.

**Plan.** Apply the four steps. Print `0 -1` when there is nothing.

**Testing.** The program was compared with a brute force that tries every `x` with `a*x <= c`, on small values where the answer is easy to count. Random inputs share a common factor so that both solvable and unsolvable cases appear.

**Contest version.** The same steps with an iterative inverse.

{{code: NT-04/coins.contest.cpp region=snippet}}

**Cost.** `O(log min(a, b))` time and `O(1)` memory.

### Where the picture breaks

> [!picture] Where stepping stones stop
> A garden has one lawn. Variants of the problem reshape it.
>
> | The picture says | What to remember |
> |---|---|
> | the lawn is the corner `x, y >= 0` | other bounds, such as `x <= X`, cut a segment; intersect the two ranges of `t` |
> | the path slopes downwards | with `a` or `b` negative the path rises, and infinitely many stones can lie on the lawn |
> | one path, two unknowns | with three unknowns, loop over one and solve the other two |
> | the gap is fixed | with `b = 0` or `a = 0` the formula divides by zero; treat that case apart |

### Mistakes and misconceptions

> [!watch] Stepping by b instead of b/g
> For `6x + 10y = 40`, the solutions have `x = 0, 5`. Stepping `x` by `10` finds only `x = 0` and reports one solution. The step is `10/2 = 5`.

> [!watch] Forgetting the divisibility test
> For `6x + 10y = 7`, scaling the Bezout pair by `7/2 = 3` in integer division solves `6x + 10y = 6`. The program prints a solution to a different equation.

> [!watch] Multiplying the Bezout coefficient by c/g directly
> With `c` near `10^18`, the product passes `9 x 10^18` and wraps around. Reduce modulo `b/g` first.

> [!watch] Counting with a negative remainder
> If `x` is left negative after `%`, the count starts at a stone in the flower bed. Add the step once.

> [!watch] Off by one in the count
> The stones are `t = 0 .. yMax / A`, so there is one more than the quotient. Printing the quotient gives `0` for `25 18 839`.

> [!watch] A coefficient that is 0
> For `0x + 5y = 10`, `y` must be 2, and `x` may be anything. The formula steps `x` by `b/g = 1` and `y` by `a/g = 0`, and a division by the step of `y` crashes. With `a = b = 0` even the gcd is 0. Treat zero coefficients before the general case.

> [!watch] Rounding the limits of `t` the wrong way
> `x = -7 + 3t` must be at least 0, so `t ≥ 7/3`, that is, `t = 3`. In C++ `7 / 3` is 2, and `x = -1` slips in. A lower limit is rounded up, an upper limit down, and for negative numbers `/` cuts towards 0. Write two small functions, `floor_div` and `ceil_div`, and use only those.

### Check yourself

**1. Predict.** How many non-negative solutions has `2x + 3y = 12`?

<details class="answer">
<summary>Find the smallest x and count steps</summary>

`g = 1`. The smallest `x` is `0`, with `y = 4`. Steps cost `2` of `y`, so `4/2 + 1 = 3` solutions: `(0,4), (3,2), (6,0)`.

</details>

**2. True or false.** If `c >= a*b` and `gcd(a, b) = 1`, there is always a non-negative solution.

<details class="answer">
<summary>How big is the smallest x?</summary>

True. The smallest non-negative `x0` is below `b`, so `a*x0 <= a*(b-1) < c`, and `c - a*x0` is a non-negative multiple of `b`. The sharper bound is that only totals up to `a*b - a - b` can fail.

</details>

**3. Find the bug.** A solver prints `count = yMax / a + 1`. Test on `6x + 10y = 40`.

<details class="answer">
<summary>What is the cost of one step in y?</summary>

The cost is `a/g = 3`. With `x0 = 0`, `yMax = 4`, the correct count is `4/3 + 1 = 2`, namely `(0,4)` and `(5,1)`. Dividing by `a = 6` gives `1`.

</details>

**4. What changes if...** `x` must also be at most `X`?

<details class="answer">
<summary>Turn the bound into a bound on t</summary>

`x0 + t*B <= X` gives `t <= (X - x0) / B`. The count is `min(yMax/A, (X - x0)/B) + 1`, provided `x0 <= X`.

</details>

**5. Compute by hand.** Solve `3x + 5y = 41` for non-negative pairs.

<details class="answer">
<summary>Smallest x first</summary>

`3x = 41 (mod 5)` gives `3x = 1 (mod 5)`, so `x0 = 2`, `y = 7`. Then `(7, 4)` and `(12, 1)`: three solutions.

</details>

**6. Explain it back.** Why is the smallest `x` enough to count everything?

<details class="answer">
<summary>Which way does y move?</summary>

As `x` rises `y` falls by a fixed amount. The smallest `x` has the largest `y`, and the number of further steps is how many times that amount fits into it.

</details>

### Worked example: counting when there are many

Take `4x + 6y = 1000`. Here `g = 2` divides `1000`, so divide it out: `2x + 3y = 500`. The smallest non-negative `x` satisfies `2x = 500 (mod 3)`, that is `2x = 2 (mod 3)`, so `x0 = 1` and `y = 166`. Each step raises `x` by `3` and lowers `y` by `2`. There are `166 / 2 + 1 = 84` solutions, from `(1, 166)` to `(250, 0)`.

Compare this with a loop over `x`: it would try `251` values here and about `10^18 / 4` values for large totals. The formula does not care about the size of `c`.

### Bounds on both unknowns

Many statements add limits: at most `X` items of the first kind and at most `Y` of the second. Solutions are `x = x0 + t*B` and `y = y0 - t*A`. The bounds become bounds on `t`:

| condition | bound on t |
|:---|:---|
| `x >= 0` | `t >= ceil(-x0 / B)` |
| `x <= X` | `t <= floor((X - x0) / B)` |
| `y >= 0` | `t <= floor(y0 / A)` |
| `y <= Y` | `t >= ceil((y0 - Y) / A)` |

The count is the largest upper bound minus the smallest lower bound, plus one, or zero when that is negative. Write `floor` and `ceil` for negative numbers yourself, because C++ division rounds towards zero. A safe pair is `floorDiv(a, b) = a / b - ((a % b != 0) && ((a < 0) != (b < 0)))`, with `ceilDiv` the mirror image.

This table is worth memorising as a method and not as four formulas: write each condition as an inequality in `t`, solve it, and intersect. Sign mistakes show up when you test one solvable and one empty case by hand.

### When a coefficient is negative

With `a*x - b*y = c`, the line rises. Both `x` and `y` can grow together, so there are infinitely many non-negative solutions whenever one exists. The usual question is then "what is the smallest `x`?" Reduce `x` modulo `b/g`, and check that the matching `y` is not negative; if it is, add `b/g` until it is not.

### Change one thing

Ask for the solution with the smallest total `x + y` instead of the smallest `x`. Predict which end of the segment wins. The total changes by `b/g - a/g` per step, so take the first stone when `b >= a`, and the last stone otherwise.

### Variants and extensions

- **Smallest total items.** Choose an end of the segment by the sign of `B - A`.
- **Three coin types.** Loop over the count of the largest, then solve the other two.
- **Many queries with the same** `a, b`**.** Compute the inverse of `A` once.
- **The Frobenius number.** For coprime `a, b`, the largest impossible total is `a*b - a - b`.
- With three or more coins and a huge target, look at remainders and run Dijkstra: [[GR-12.08]].

### What to practise next

- Draw the line for `4x + 7y = 100` and mark its lattice points.
- Change the problem so that `x <= X` and `y <= Y`, and derive the range of `t`.
- Continue with inverses under moduli that are not prime.

### Quick recap

- Solutions exist exactly when `gcd(a, b)` divides `c`.
- One solution comes from extended Euclid; the rest step by `(b/g, -a/g)`.
- Smallest `x >= 0` gives the biggest `y`; count is `yMax / (a/g) + 1`.
- Reduce before multiplying.
