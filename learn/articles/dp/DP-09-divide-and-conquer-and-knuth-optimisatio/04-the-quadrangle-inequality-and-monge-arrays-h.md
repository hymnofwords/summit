---
id: DP-09.04
title: "The quadrangle inequality and Monge arrays (how to tell which applies)"
level: L6
hard: true
prereqs: [DP-09.03]
cues: ["quadrangle inequality", "Monge array", "which DP optimisation applies", "row minima of Monge matrix", "totally monotone", "prove opt is monotone"]
---

> [!story] The two couriers
> Four towns lie in order along a road. Two couriers must each cover a stretch. In one plan the stretches overlap: one courier goes from the first town to the third, the other from the second to the fourth. In the other plan they are nested: one goes all the way, the other only between the two middle towns.
>
> For some ways of charging, the overlapping plan is never more expensive than the nested one. That single fact decides which speed-ups are safe.

The quadrangle inequality is the condition behind everything in this article. It is easy to check on a computer, and once it holds you know that best cuts move one way.

### The picture: near and near against far and short

> [!picture] Overlapping against nested
> Two overlapping pieces cost no more than one long piece and one short piece inside it.
>
> | On the road | In the algebra |
> |---|---|
> | four towns in order | `a <= b <= c <= d` |
> | the overlapping plan | `w(a,c) + w(b,d)` |
> | the nested plan | `w(a,d) + w(b,c)` |
> | overlapping never dearer | the quadrangle inequality |
> | a grid of charges | a Monge array |

![Overlapping pieces cost no more than a long piece and a short piece inside it.](img/quadrangle.svg)

### The idea in plain words

**The inequality:** `w(a,c) + w(b,d) <= w(a,d) + w(b,c)`.

**It is enough to check neighbouring squares,** `b = a+1` and `d = c+1`. All larger cases follow by adding small ones together. That turns a test over four indices into a test over two, which you can run while experimenting with a new cost.

A table satisfying the same condition on rows and columns is a **Monge array**, and the positions of its row minima move only to the right.

### A tiny example by hand

Prefix sums `0, 2, 3, 6` and `w(j, i) = (p_i - p_j)^2`.

> [!pause] Before the table: predict
> For the first square, which side is smaller?

{{trace: DP-09/quadrangle.trace.md}}

Every small square satisfies the inequality, so all larger quadruples do as well.

Work out the first line yourself. With `j = 0` and `i = 1`, the two near terms are `w(0,1) = (2 - 0)^2 = 4` and `w(1,2) = (3 - 2)^2 = 1`, together 5. The far term is `w(0,2) = (3 - 0)^2 = 9`, and the short one is `w(1,1) = 0`. So `5 <= 9`.

The reason behind it: squaring punishes one long piece more than two medium ones. That is the feeling to look for when you meet a new cost function.

### The precise version

For `w(j, i)` defined for `j <= i`, check `w[j][i] + w[j+1][i+1] <= w[j][i+1] + w[j+1][i]` for all `j+1 <= i < n-1`. The code returns `false` at the first square that violates it.

Which optimisation applies:

| recurrence | condition on `w` | method |
|:---|:---|:---|
| layered partition | quadrangle inequality | divide and conquer |
| interval split | inequality and monotone on nesting | Knuth |
| one-dimensional, self referring | inequality | a stack of candidates |
| cost is a product of parts | not needed | convex hull trick |

{{code: DP-09/quadrangle.teach.cpp region=solve}}

Rules to remember:

1. **Check neighbouring squares only,** never all quadruples.
2. **Note the direction:** `<=` is for minimisation; maximisation needs `>=`.
3. **Adding a function of** `j` **alone or** `i` **alone** keeps the property.
4. **Sums of Monge costs** are Monge; a minimum of them need not be.
5. **A convex function of a segment sum** of non-negative values satisfies it.

### Why it works

**In one breath.** A large quadrangle is a sum of small squares, so if every small square points the right way, the large one does too.

**In more detail.** **Local to global.** Write `D(j, i) = w(j, i+1) + w(j+1, i) - w(j, i) - w(j+1, i+1)`, which the check requires to be non-negative. For `a < b <= c < d`, adding `D(j, i)` over `a <= j < b` and `c <= i < d` telescopes in both directions to `w(a,d) + w(b,c) - w(a,c) - w(b,d)`. A sum of non-negative terms is non-negative.

**Why it moves the best cut.** Put `a = x`, `b = y`, `c = i`, `d = i+1`, where `x < y` are two cuts. The inequality reads `w(x,i) + w(y,i+1) <= w(x,i+1) + w(y,i)`, which rearranges to: moving the end from `i` to `i+1` raises the cost of the later cut by no more than that of the earlier cut. So a later cut that wins keeps winning.

**Check on the tiny example.** The three squares of the trace give `5 <= 9`, `25 <= 37` and `10 <= 16`. ✓

### What it costs

The check is `O(n^2)` on a table of side `n`. Divide and conquer on a Monge array of `n` rows and `m` columns finds every row minimum in `O((n + m) log n)` lookups instead of `n * m`.

| table | scan all | divide and conquer | SMAWK |
|:---|---:|---:|---:|
| 1000 x 1000 | 10^6 | about 2·10^4 | about 4·10^3 |
| 10^5 x 10^5 | 10^10 | about 3.4·10^6 | about 4·10^5 |

SMAWK is a cleverer algorithm that removes the logarithm; contests seldom need it.

### Example problem E1: does the cost qualify

> **Problem.** Given `w(j, i)` for `0 <= j <= i < n`, print `YES` if the quadrangle inequality holds for all quadruples, else `NO`.
>
> Limits: `n <= 6` in the tests.
>
> Example: a one by one table is `YES`.

**Plan.** Check the small squares only.

**Testing.** The program was compared with checking all quadruples, on squared prefix sums, on slightly damaged copies of them and on random tables.

**Contest version.**

{{code: DP-09/quadrangle.contest.cpp region=snippet}}

### Row minima of a Monge array

{{trace: DP-09/monge.trace.md}}

The minimum moves two columns to the right for each row, never left. That is what allows the same halving idea: solve the middle row, then search the upper rows only to the left of its minimum and the lower rows only to the right.

{{code: DP-09/monge.teach.cpp region=solve}}

The code was tested against scanning every row, on random Monge arrays built by subtracting a growing two-dimensional sum from separate row and column values, with many ties.

> [!pause] Predict before reading on
> If you add 100 to every entry of one row, do the positions of the minima change?

<details class="answer">
<summary>Then check</summary>

No. A constant added to a whole row changes neither its minimum position nor the inequality, since it appears once on each side.

</details>

### Proving it on paper

For `w(j, i) = f(P_i - P_j)` with `f` convex and `P` non-decreasing, the inequality is the statement that two values of `f` closer together sum to no more than two further apart with the same total. The squared cost is the case `f(x) = x^2`. For `f` concave, such as a square root, the inequality reverses: with segment sums 1, 1, 1 the left side is `2 * 1.414` and the right side `1.732 + 1`, so it fails.

**Counting costs.** The number of equal pairs in a segment satisfies the inequality: the difference between the two sides is the number of equal pairs with one element in the first piece and one in the last, which is never negative.

**A sum over a square of a matrix** with non-negative entries satisfies it for the same reason.

**Number of distinct values** satisfies the reverse inequality, so it suits maximisation and not minimisation.

### A decision routine

1. Write the recurrence and identify its shape from the table above.
2. Fill `w` for a few random small inputs and run the check.
3. Test the best cuts in the quadratic program for monotonicity.
4. Only then write the fast version, and compare it with the slow one.

### When the check fails only rarely

A cost that fails on one input in a thousand is not usable. The search windows would then be wrong exactly on the tests a setter builds on purpose. Either find a change of variables that restores the property, or use a different method.

### Worked example: a candidate list for one layer

So far a layer was complete before the next began. But in `dp[i] = min over j < i of dp[j] + w(j, i)` the values depend on the same row. The halving method would need values that do not exist yet. With the quadrangle inequality there is another way: keep, for every future `i`, the **best cut known so far**. This list is always made of blocks with rising cuts.

Take `w(j, i) = 5 + (i - j)²`, positions 0 to 8.

| after inserting cut | best cut for the later positions |
|:---:|:---|
| 0 | `1..8`: 0 |
| 1 | `2..3`: 0, `4..8`: 1 |
| 2 | `3`: 0, `4..8`: 2 |
| 3 | `4..5`: 2, `6..8`: 3 |
| 4 | `5`: 2, `6..8`: 4 |

When a new cut arrives, it wins at the **end** of the list if it wins anywhere. So compare it with the last block. If it is already better at the start of that block, remove the whole block and look at the one before. Otherwise find the change inside the block by binary search. That costs `O(log n)` per cut on average.

The values come out as `dp = 0, 6, 9, 14, 18, 23, 27, 32, 36`. For example `dp[4]` uses cut 2: `9 + 5 + 4 = 18`. ✓

This method is known as "1D/1D with a stack". It needs only a function that evaluates `w` in constant time.

### Worked example: Monge without any DP

Two rows of points on a line: houses at 1 and 4, wells at 2 and 7. Each house gets its own well. With `w(i, j) = |x_i - y_j|`:

- in order: `|1 - 2| + |4 - 7| = 1 + 3 = 4`,
- crossed: `|1 - 7| + |4 - 2| = 6 + 2 = 8`.

"In order is never worse than crossed" is precisely the quadrangle inequality. And from it follows at once that for **any** number of points the sorted order is best: as long as two pairs cross, uncross them, and the cost does not rise. So every Monge cost turns an assignment problem into sorting. Many exchange arguments from the greedy chapters are nothing else.

### Worked example: a cost that fails

Let `w` be the square root of the length. Take positions 0, 1, 2, 3. The inequality asks for `w(0,2) + w(1,3) ≤ w(0,3) + w(1,2)`. Left: `1.41 + 1.41 = 2.83`. Right: `1.73 + 1 = 2.73`. It fails.

The reason is the shape. A square bends upwards, and long blocks are punished more and more. A root bends downwards, and long blocks get cheaper. Then it is better to have one very long and one very short block than two middle ones. The best cuts jump, and none of the methods in this topic applies. But the **reversed** inequality holds everywhere. For a maximum in place of a minimum that is exactly what you need.

So remember it by the shape: minimum needs a cost that bends upwards, maximum one that bends downwards.

### Where the picture breaks

> [!picture] Where the couriers disagree
> Some charging rules favour the nested plan.
>
> | The picture says | What to remember |
> |---|---|
> | overlap is never dearer | false for concave charges |
> | small squares decide | only on a full grid without gaps |
> | minima move right | for minimisation with this direction |
> | the condition is necessary | best cuts can be monotone without it, but then you must prove that directly |

### Mistakes and misconceptions

> [!watch] Turning the inequality around
> For a minimum you need "crossing is at most nesting". For squared sums `25 <= 37` holds. If you test `>=`, you reject this good cost and accept others, such as the square root, where the best cuts jump. Fix the sign with one example that you know.

> [!watch] Testing only a few squares
> A cost can satisfy 99 of 100 squares and fail at one, and exactly there the search goes wrong. Neighbouring squares are only about `n²/2`, so for `n = 50` you can test them **all**, on hundreds of random arrays.

> [!watch] Believing that the maximum of two good costs is good
> Take `A = [[0,1],[0,1]]` and `B = [[1,1],[0,0]]`. Both satisfy the condition with equality. Their maximum is `[[1,1],[0,1]]`, and there `1 + 1 <= 1 + 0` fails. Sums and positive multiples keep the property; maximum and minimum need not.

> [!watch] Forgetting the second condition for Knuth
> The fences for intervals also need that a longer interval never weighs less than one inside it. With negative piles the inequality still holds with equality, and yet the shortened search gave -16 instead of -18. Test both conditions.

> [!watch] Infinity for forbidden blocks
> If only one block of a square is forbidden, "infinite" may land on the smaller side, and the inequality fails. And two infinities added overflow. Allow a forbidden entry only if the pattern keeps the property, and use a value that can be doubled.

> [!watch] Costs in floating point
> Two sides that are equal in truth may differ by 10^-16 after rounding. The test then reports a failure, and ties are broken at random. Multiply to whole numbers if you can. If not, compare with a small tolerance and use one tie rule.

> [!watch] Mixing up two kinds of "convex"
> The inequality is about the cost of one block. The trick with a fee per block needs something else: that the best total, as a function of the **number** of blocks, falls more and more slowly. The first often implies the second for such problems, but you must say which one you use.

### Check yourself

**1. Predict.** Does `w(j,i) = i - j` satisfy it?

<details class="answer">
<summary>Equality</summary>

Yes. Both sides are always equal: each end is added once and each start subtracted once.

</details>

**2. True or false.** A square root of the segment sum satisfies it.

<details class="answer">
<summary>Concave</summary>

False. For the prefix sums 0, 2, 3, 6 the crossing pair gives about 3.73, and the nested pair 3.45.

</details>

**3. Find the bug.** The check compares `w[j][i] + w[j+1][i+1] >= w[j][i+1] + w[j+1][i]` for a minimisation.

<details class="answer">
<summary>Direction</summary>

For a minimum it must be `<=`, because the crossing pair on the left may never cost more. With `>=`, good costs are rejected.

</details>

**4. What changes if....** we maximise instead?

<details class="answer">
<summary>Flip</summary>

The inequality must hold in the other direction. You can also change the sign of the cost and minimise as before.

</details>

**5. Compute by hand.** `w(0,2) + w(1,3)` for prefix sums `0, 2, 3, 6`.

<details class="answer">
<summary>Squares</summary>

`9 + 16 = 25`, from `(3 - 0)²` and `(6 - 2)²`.

</details>

**6. Explain it back.** Why are neighbouring squares enough?

<details class="answer">
<summary>Telescope</summary>

Any larger quadruple is tiled by neighbouring squares. When you add their inequalities, all inner terms cancel.

</details>

**7. Spot the method.** Interval merging with cost equal to the sum.

<details class="answer">
<summary>Table</summary>

Knuth, since the sum is monotone and meets the inequality.

</details>

### Change one thing

Add a penalty `c_j` that depends only on the start of a block. Predict whether the property survives. It does, since `c_a + c_b` appears on both sides.

### Variants and extensions

- **SMAWK.** It finds all row minima of an `n × m` table of this kind in `n + m` steps, without the logarithm ([[RARE-06.01]]).
- **When row `i` needs earlier answers.** Keep a stack or queue of candidates, each with the first index where it wins. Every step costs `log n`.
- **Penalty search** when the number of parts is fixed.
- **Three indices.** The idea extends to tables with three indices, such as `dp[k][i]` with a split `j`. In contests, two are enough.

### What to practise next

- Run the square check on a cost you invented.
- Prove the pair-count property by drawing the pieces.
- Then take the practice pack.

### Quick recap

- Check small squares.
- Overlap no dearer than nesting.
- Then best cuts move one way.
- Pick the method from the recurrence shape.
