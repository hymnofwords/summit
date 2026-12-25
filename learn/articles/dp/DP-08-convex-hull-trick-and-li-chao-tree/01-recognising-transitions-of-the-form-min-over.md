---
id: DP-08.01
title: "Recognising transitions of the form min over j of (m_j·x + b_j)"
level: L6
hard: false
prereqs: [DS-09]
cues: ["min over j of m_j x + b_j", "quadratic DP transition", "convex hull trick", "split into squares", "dp too slow n squared", "lines and queries"]
---

> [!story] The delivery depots
> A courier can start the final leg from any earlier depot. Each depot charges a fixed fee for using it, plus a rate per kilometre that depends on the depot. Given the distance `x` of today's job, which depot is cheapest?
>
> Each depot is a straight line: fee plus rate times `x`. The question is the lowest line at `x`.

Many dynamic programs have the shape `dp[i] = min over j < i of (something of j) + (something of i) + (something of j) × (something of i)`. That last product is what turns each old state into a line.

### The picture: one line per old state

> [!picture] A rate card for every depot
> Today's distance picks a vertical line; the lowest card at that line wins.
>
> | At the courier's | In the recurrence |
> |---|---|
> | a depot | an earlier index `j` |
> | its rate per km | slope `m_j` |
> | its fixed fee | intercept `b_j` |
> | today's distance | query point `x` from `i` |
> | the cheapest depot | the minimum over `j` |

![For every earlier position, the cost of choosing it is a straight line in the new value.](img/recognise.svg)

### The idea in plain words

**Separate the variables.** Expand the formula. Terms that involve only `j` form the intercept. Terms that involve only `i` come out of the minimum. Terms that multiply a `j` part by an `i` part give the slope and the point.

If every term fits one of those piles, the transition is a **lowest line query**.

### A tiny example by hand

Stones at heights 1, 3, 6. Jumping from `j` to `i` costs `(h[i] - h[j])^2 + 2`.

> [!pause] Before the table: predict
> Which earlier stone is best for the last one?

> [!pause] Before expanding, predict
> Which terms of `(h_i - h_j)^2` depend only on `i`?

<details class="answer">
<summary>Then check</summary>

`h_i^2`: it can leave the minimum.

</details>

{{trace: DP-08/recognise.trace.md}}

For stone 2 the lines give `-11` from stone 0 and `-21` from stone 1. Adding `36 + 2` to the smaller gives 17: go through the middle stone.

### The precise version

`(h_i - h_j)^2 = h_i^2 - 2 h_i h_j + h_j^2`. So `dp[i] = h_i^2 + C + min over j of ( (-2 h_j) · h_i + (dp[j] + h_j^2) )`. The line for `j` has slope `m_j = -2 h_j` and intercept `b_j = dp[j] + h_j^2`, evaluated at `x = h_i`.

The code below still tries every `j`, so it is `O(n^2)`; the next lessons replace the inner loop.

{{code: DP-08/recognise.teach.cpp region=solve}}

Rules to remember:

1. **Write the recurrence first,** slow and correct.
2. **Expand every product.**
3. **Sort terms into three piles:** only `j`, only `i`, mixed.
4. **Exactly one mixed product** is needed; two mixed products mean a plane, not a line.

### Why it works

**In one breath.** Algebra does not change the value; it only shows that the part depending on `j` is a linear function of one number that depends on `i`.

**In more detail.** For fixed `j`, the expression `m_j x + b_j` with `x = h_i` equals `dp[j] + h_j^2 - 2 h_j h_i`. Adding `h_i^2 + C`, which does not depend on `j`, gives `dp[j] + (h_i - h_j)^2 + C`. Because the added part is the same for every `j`, the minimising `j` is unchanged.

**Check on the tiny example.** Stone 1 to 2: `-6·6 + 15 = -21`, plus `36 + 2` is 17, and directly `6 + 9 + 2 = 17`. ✓

### What it costs

The naive form is `O(n^2)`. With a hull it becomes `O(n)` when slopes and queries are sorted, or `O(n log C)` with a Li Chao tree for any order.

| `n` | `O(n^2)` steps | hull |
|---:|---:|---:|
| 1,000 | 500,000 | about 2,000 |
| 100,000 | 5·10^9 | about 200,000 |
| 1,000,000 | 5·10^11 | about 2,000,000 |

### Example problem E1: stepping stones

> **Problem.** Print the cheapest total to reach the last stone from the first, moving only forwards, where a jump costs the squared height difference plus `c`.
>
> Limits: `n ≤ 12` in the tests; heights up to 20 in absolute value.
>
> Example: `c = 0`, heights `3 3` cost 0.

**Plan.** Keep a slope and intercept per finished stone.

**Testing.** The result was compared with the direct quadratic formula on random small inputs, including negative heights.

**Contest version.**

{{code: DP-08/recognise.contest.cpp region=snippet}}

### Formulas that fit

| recurrence term | slope | intercept | point |
|:---|:---|:---|:---|
| `dp[j] + (p_i - p_j)^2` | `-2 p_j` | `dp[j] + p_j^2` | `p_i` |
| `dp[j] + a_j · b_i` | `a_j` | `dp[j]` | `b_i` |
| `dp[j] + (i - j) · w_j` | `w_j` | `dp[j] - j w_j` | `i` |
| `dp[j] + c_j · (s_i - s_j)` | `c_j` | `dp[j] - c_j s_j` | `s_i` |

### Formulas that do not

`dp[j] + |h_i - h_j|` is not one line, although two passes, one for each sign, give two sets of lines. `dp[j] + (p_i - p_j)^3` has two mixed terms, `p_i^2 p_j` and `p_i p_j^2`, so no single pair of slope and point exists. A cost like `sqrt(p_i - p_j)` cannot be separated at all and needs other ideas, such as the monotonicity used in divide-and-conquer optimisation.

### Maximum instead of minimum

Negate every slope and intercept, ask for the minimum, and negate the answer. This avoids writing a second structure and a second set of bugs.

### Worked example: charging the saw

Squares are only one source of a mixed product. Here is the other common one, a plain multiplication.

A forester must cut down a row of trees with heights `a = 1, 2, 3, 10, 20, 30`. Each cut takes one unit off a tree and uses up the saw's charge. Recharging costs `b_j`, where `j` is the last tree that has been felled completely, with `b = 6, 5, 4, 3, 2, 0`. The first tree is free to cut. Once the last tree is down, charging costs nothing, so only the way to the last tree counts.

Let `dp[i]` be the lowest cost to have tree `i` down. If `j` was the last tree felled before it, all `a_i` cuts of tree `i` are paid at price `b_j`:

`dp[i] = min over j < i of dp[j] + b_j · a_i`.

Nothing needs expanding. The product is already there: slope `b_j`, intercept `dp[j]`, point `a_i`.

| tree | point `a_i` | value of each earlier line | best |
|:---:|:---:|:---|:---:|
| 1 | 2 | 12 | 12 |
| 2 | 3 | 18, 27 | 18 |
| 3 | 10 | 60, 62, 58 | 58 |
| 4 | 20 | 120, 112, 98, 118 | 98 |
| 5 | 30 | 180, 162, 138, 148, 158 | 138 |

Look at tree 2. From tree 0 the cost is `0 + 6·3 = 18`, while going through tree 1 costs `12 + 5·3 = 27`. The cheaper price of tree 1 does not pay back the 12 spent on reaching it. For trees 3, 4 and 5 the line of tree 2, `4x + 18`, is the lowest every time. So the best plan is: fell tree 2, then go straight for the last tree. The answer is 138.

**What the picture shows.** A small slope is worth more the further right you ask. Tree 4 has the lovely price 2, but its intercept is 98. Against `4x + 18` it wins only when `2x > 80`, that is, for `x > 40`. No tree is that high.

### A second worked example: the square in disguise

Some costs do not look like a square of a difference at first. Suppose joining the items `j + 1` to `i` into one group costs the sum of all **pairwise products** inside the group. That looks like a double loop. But for any numbers, "square of the sum" is "sum of the squares" plus twice the pairwise products. So the cost is

`((P_i - P_j)^2 - (Q_i - Q_j)) / 2`,

where `P` are the prefix sums of the values and `Q` the prefix sums of their squares.

Check it on a group with values 2, 3, 4. Directly: `2·3 + 2·4 + 3·4 = 26`. By the formula: `(81 - 29) / 2 = 26`. ✓

To avoid the half, work with `2·dp`. Then `2·dp[i] = P_i^2 - Q_i + min over j of ( -2 P_j · P_i + 2·dp[j] + P_j^2 + Q_j )`. One mixed product again. Slope `-2 P_j`, point `P_i`, and everything else that knows only `j` goes into the intercept, `Q_j` included.

This is the usual way such tasks hide the trick. The story speaks of pairs, of waiting times, or of a sum over all items of position times weight. Your first step is always the same: use prefix sums to write the cost of a block with a **fixed number of terms**. Only then can you sort the terms into piles.

### How to find the piles without mistakes

1. Write `dp[i]` with the cost of the last step, in prefix sums.
2. Expand completely. Do not simplify in your head.
3. Underline every factor that contains `j` once and every factor that contains `i` twice.
4. Terms with one line under them go into the intercept. Terms with two lines go outside the minimum.
5. Terms with both kinds of marking are the mixed ones. Bring them into the form (something of `j`) times (something of `i`).
6. Put numbers in. Take one small `j` and `i`, compute the cost directly, and compare it with line plus outer terms.

Step 6 takes half a minute and finds nearly every sign error. In the saw example, `j = 2` and `i = 3` give `4·10 + 18 = 58`, and the direct cost is `18 + 10·4 = 58`. ✓

### Where the picture breaks

> [!picture] Where the depots are not enough
> A rate card is exactly linear.
>
> | The picture says | What to remember |
> |---|---|
> | every depot is a line | only if the cost separates |
> | fees are fixed once known | a state must be finished before its line is added |
> | any distance | the structure may require sorted queries |
> | cheapest means lowest | for maximum, negate |

### Mistakes and misconceptions

> [!watch] Leaving something with `i` in the intercept
> If the line of stone `j` contains `h_i²` for the `i` you are just computing, it is right for this `i` and wrong for all later ones. The first few answers fit, then they drift away. The intercept may use only what belongs to `j`: `dp[j] + h_j²`.

> [!watch] Adding the line before `dp[j]` is known
> An entry that is not computed yet is 0. Its line has the intercept `h_j²`, looks very cheap, and every later stone chooses it. Order: query, compute `dp[i]`, then insert the line of `i`.

> [!watch] Forgetting the terms outside
> For the stones 1, 3, 6 the best line gives -21 at `x = 6`. The answer is `-21 + 36 + 2 = 17`. If you store -21, all further lines are built on a wrong value. Add `h_i²` and the fee after the query.

> [!watch] Overflow in the intercept
> Heights of 100,000 have the square 10^10, and `dp` adds more. In `int` the intercept becomes negative and wins every comparison. Use `long long`, and check the products `m · x` too.

> [!watch] A hull for `n = 1000`
> The double loop needs about 500,000 steps, less than a millisecond. The hull is 30 lines long and can go wrong in five places. Use the simple loop when it fits. It is also the best test for the fast version.

> [!watch] Assuming that the slopes are sorted
> The slope is `-2 h_j`, so it follows the heights of the input. For 5, 1, 4 it goes down and up, and the deque throws away lines that are still needed. Check the statement. Without sorted heights use a Li Chao tree.

> [!watch] Asking the lines at the wrong place
> The mixed term is `h[i] · h[j]`. So the slope comes from `j`, and the place is `h[i]`, not `i`. With `i` the values are plausible and wrong. Write the term as `m_j · x_i`, and read off `x_i`.

### Check yourself

**1. Predict.** Slope for `dp[j] - 3 j i`?

<details class="answer">
<summary>Mixed term</summary>

`−3j`, asked at the point `i`. Everything with `j` alone belongs to the line, and the factor with `i` is the point.

</details>

**2. True or false.** `(a_i + a_j)^2` gives a line per `j`.

<details class="answer">
<summary>Expand</summary>

True: slope `2 a_j`, intercept `dp[j] + a_j^2`.

</details>

**3. Find the bug.** `b[j] = dp[j] + h[i]*h[i];`

<details class="answer">
<summary>Which index</summary>

The intercept may use only `j`. It must be `dp[j] + h[j]*h[j]`, and `h[i]*h[i]` is added after the query.

</details>

**4. What changes if....** the cost is divided by `i`?

<details class="answer">
<summary>Positive factor</summary>

Nothing in the choice of the line: for a fixed `i`, dividing by a positive number does not change which `j` is smallest. Divide after the query.

</details>

**5. Compute by hand.** The line for a stone with `h = 4`, `dp = 10`.

<details class="answer">
<summary>Formula</summary>

`m = −8` and `b = 26`. From `(x − h)² = x² − 2hx + h²` the slope is `−2 · 4`, and the constant is `dp + h² = 10 + 16`.

</details>

**6. Explain it back.** Why is only one mixed product allowed?

<details class="answer">
<summary>Line</summary>

A line `m · x + b` has one slope and one point. A second mixed product would need a second variable, and the lines would become planes.

</details>

### Worked example: the whole table

Heights `1, 3, 6, 2` with fee 2.

| stone | candidates from earlier stones | best | dp |
|:---:|:---|:---:|:---:|
| 0 | none | - | 0 |
| 1 | from 0: `0 + 4 + 2` | 6 | 6 |
| 2 | from 0: `0 + 25 + 2 = 27`; from 1: `6 + 9 + 2 = 17` | 17 | 17 |
| 3 | from 0: `0 + 1 + 2 = 3`; from 1: `6 + 1 + 2 = 9`; from 2: `17 + 16 + 2 = 35` | 3 | 3 |

For the last stone the direct jump wins, so the middle stones are not used at all. This is why all earlier positions must stay as candidates: the best one is not necessarily the latest, and it changes with the query point.

### Which part is slow

Only the minimum is slow. Everything else is constant work per index. That is the sign that a query structure can help: replace a scan over all earlier states by one question of the form "what is the smallest value among these functions at this point". The same view leads to prefix minima when the functions are constants, to a hull when they are lines, and to a Li Chao tree when they are lines in no particular order.

**7. Predict.** Which part of `dp[j] + 2 i j` is the slope?

<details class="answer">
<summary>Mixed term</summary>

`2j`, with the point `i`. `dp[j]` is the height at 0. The names do not matter: what depends on the question is `x`, the rest belongs to the line.

</details>

### Change one thing

Make the jump cost `(h_i - h_j)^2 + c_j` with a fee depending on the start. Predict. The fee joins the intercept: `b_j = dp[j] + h_j^2 + c_j`.

### Variants and extensions

- **Exactly `k` groups.** Build one hull per layer: layer `j` reads only values of layer `j − 1`.
- **Maximum.** Change the sign of all slopes and intercepts, or build the upper hull.
- **Costs from prefix sums.** `(P[i] − P[j])²` contains the product `P[i]·P[j]`. So `P[j]` gives the slope and `P[i]` is the place where you ask ([[DP-08.04]]).
- **Many groups.** If the best cost is convex in `k`, charge a fee per group and search for the right fee ([[DP-10.01]]).

### What to practise next

- Expand three recurrences from old contests into lines.
- Write the slow version first.
- Continue with the monotone hull.

### Quick recap

- Expand and separate.
- Intercept from `j`, outer terms from `i`.
- One mixed product gives a line.
- Then answer lowest-line queries.
