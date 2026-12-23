---
id: RARE-06.01
title: "Min-plus convolution and row minima with SMAWK"
level: L8
hard: true
prereqs: [ALG-04]
cues: ["min-plus convolution", "SMAWK", "totally monotone matrix", "Monge array", "convex convolution", "Minkowski sum of convex sequences"]
---

> [!story]
> A company buys servers from one supplier and storage from another. For every number of servers there is a quoted price, and for every number of storage units there is another. The finance team wants, for each total number of units from zero upwards, the cheapest way to split that total between the two suppliers. Trying every split for every total is easy to write and fine for a few thousand units. For two hundred thousand units it means forty billion additions.

That question is **min-plus convolution**. Given arrays `a` of length `n` and `b` of length `m`, produce the array `c` of length `n + m - 1` with

$$c_k=\min_{i+j=k}\,(a_i+b_j).$$

It looks exactly like ordinary convolution with multiplication replaced by addition and addition replaced by minimum. The resemblance is misleading. Fast Fourier transform works for ordinary convolution because sums can be cancelled and recombined. A minimum cannot be undone: once two candidates are merged into their smaller value, the larger one is gone. No transform of this kind exists for min-plus, and for two arbitrary arrays no algorithm much faster than quadratic is known. Everything fast in this lesson therefore comes from an extra property of the data, and the first job in any problem is to find that property.

This lesson covers the two cases that appear in contests. When **both** arrays are convex, the answer is found by merging their steps in linear time. When only **one** array is convex, the answer is found in linear time with **SMAWK**, an algorithm that finds the minimum of every row of a suitably ordered matrix without reading most of it.

### The picture

> [!picture]
> Picture each price list as a staircase whose step heights are the price of one more unit. A convex list is one whose steps only get taller: the tenth server never costs less extra than the ninth. To buy a total of k units as cheaply as possible from two such lists, you keep taking whichever next step is lower.
>
> | In the shop | In the method |
> |---|---|
> | Price of `i` servers | Value `a[i]` |
> | Extra price of one more | Slope `a[i+1] - a[i]` |
> | Steps only get taller | Convexity |
> | Take the lower next step | Merge the two slope lists |
> | Total bill after `k` steps | Value `c[k]` |
> | A bargain hidden after an expensive step | Non-convexity, where merging fails |

![Two convex lists are combined by taking their steps in increasing order.](img/slopes.svg)

The last line of the table is the whole boundary of the first method. If one supplier charges a lot for the second unit and then offers the third almost free, a shopper who only compares the next step never gets past the expensive one to reach the offer behind it.

### The idea in plain words

Write the candidates for `c` as a table. Let the row be the total `k`, let the column be the number `i` taken from the first array, and put `a[i] + b[k - i]` in the cell. The answer for total `k` is the smallest number in row `k`. Computing the table is the quadratic algorithm.

Now suppose `b` is convex. Compare two ways of splitting, one taking more from `a` than the other. As the total grows, `b` must cover more units in the split that takes less from `a`, so it is further along its staircase where steps are taller. The next unit therefore costs it more. The split that takes more from `a` becomes relatively better, and it never loses that advantage again. So the best column can only move **to the right** as the row number goes up. The minima of the rows form a staircase inside the table.

That single fact already allows divide and conquer: solve the middle row, then solve the rows above only in columns up to its minimum and the rows below only from its minimum onwards. SMAWK goes further. It also throws away whole columns that can no longer win in any row, and it uses both facts together to reach linear time.

### A tiny example by hand

Take `a = [4, 1, 3]` and `b = [0, 2, 6]`. The steps of `a` are `-3` and `+2`. The steps of `b` are `+2` and `+4`. Both lists have steps that only grow, so both are convex.

> [!pause] Before the table: predict
> The answer starts at `a[0] + b[0] = 4`. Sort the four steps yourself and add them one at a time. What are the five values?

{{trace: RARE-06/convex.trace.md}}

The five values are obtained with four additions and three comparisons, instead of nine pairs.

The second method handles an arbitrary first array. Take `a = [5, 1, 4, 0]`, which goes down, up and down again, and the convex `b = [0, 1, 3]`.

> [!pause] Predict the columns
> Before reading the table, decide whether the best column of row 3 can be smaller than the best column of row 2.

{{trace: RARE-06/arbitrary.trace.md}}

Read the last column from top to bottom: it never decreases. It does jump, from 1 to 3, skipping column 2 entirely, because `a[2] = 4` is a bad value that never wins. Monotone does not mean consecutive.

### The precise version

A sequence `b` is **convex** when `b[t+1] - b[t]` is non-decreasing in `t`. It is **concave** when those differences are non-increasing.

A matrix `M` is a **Monge** matrix when for all rows `r < s` and columns `p < q`

$$M_{r,p}+M_{s,q}\le M_{r,q}+M_{s,p}.$$

It is enough to check adjacent rows and adjacent columns, since the general inequality is a sum of adjacent ones. A matrix is **totally monotone**, for leftmost minima, when in every two by two submatrix: if the right entry is strictly smaller than the left entry in the upper row, it is also strictly smaller in the lower row. Every Monge matrix is totally monotone, because `M[r][q] < M[r][p]` together with the inequality forces `M[s][q] < M[s][p]`. The converse is false, so total monotonicity is the weaker and more general requirement.

**SMAWK** computes the leftmost minimum of each row of a totally monotone matrix. It is named after Shor, Moran, Aggarwal, Wilber and Klawe. It has three phases, applied recursively to a list of rows and a list of columns.

1. **Reduce.** Scan the columns from left to right, keeping a stack. The column at stack position `p` is compared in row number `p` of the current row list. While the new column is strictly smaller than the top of the stack in that row, pop the top. Push the new column if the stack holds fewer columns than there are rows.
2. **Recurse.** Solve the problem for every second row, the odd positions, using only the surviving columns.
3. **Interpolate.** Each remaining even row lies between two solved rows. Its minimum is between their minimum columns, so scan only that stretch. The stretches of successive rows do not overlap except at their ends.

{{code: RARE-06/arbitrary.teach.cpp region=solve}}

The function `smawk` takes the matrix as a function `value(row, col)`, so nothing is ever stored. That is essential: the matrix in the convolution has about `(n + m) · n` cells.

Rules to remember:

1. State which array is convex before writing anything, and test that claim on the data.
2. Column means the index into the **arbitrary** array; the convex array is indexed by `row - col`.
3. Cells with an impossible index need values that keep the matrix Monge, not an arbitrary large number.
4. Compare with a strict `>` when popping, so that the leftmost minimum is kept.
5. Use 64-bit values, and check that the padding cannot overflow.

### Why it works

**In one breath.** Convexity of `b` makes the candidate table Monge, a Monge table has minima that move only rightwards, and SMAWK uses that to discard columns that can never be a minimum.

**The table is Monge.** Let `M[k][i] = a[i] + b[k - i]`. For rows `k < l` and columns `p < q`, the values of `a` appear once on each side of the inequality and cancel. What remains is

$$b_{k-p}+b_{l-q}\le b_{k-q}+b_{l-p}.$$

The two arguments on the left, `k - p` and `l - q`, have the same sum as the two on the right, `k - q` and `l - p`, and they lie between them, since `k - q` is the smallest of the four and `l - p` the largest. For a convex function, pulling two arguments towards each other while keeping their sum cannot increase the sum of the values. That is precisely the inequality. The array `a` played no part, which is why it may be anything at all.

**Impossible cells.** When `k - i` is negative or at least `m`, there is no such pair. Filling those cells with one large constant would break convexity of `b` at the boundary and could break the Monge property. The code instead continues `b` in both directions with a slope far steeper than any real one: values rise by `BIG` per step to the left of zero and by `BIG` per step beyond `m - 1`. The continued function is convex everywhere, so the whole matrix is Monge. Every row has at least one real cell, and every padded cell is larger than every real one, so no minimum is ever taken from the padding.

**Reduce keeps every minimum.** Number the current rows from zero. The invariant is that the column at stack position `p` is not the leftmost minimum of any row numbered below `p`.

It holds when a column is pushed. The new column `q` goes on top of column `t`, at position `p` of `t`, only after `q` has failed to be strictly smaller than `t` in row `p`. By total monotonicity it is then not strictly smaller than `t` in any row above either, so `q` is not the leftmost minimum of rows `0` to `p`, and it sits at position `p + 1`.

Popping is safe. Suppose `q` is strictly smaller than the top column `t` in row `p`, where `p` is the position of `t`. Total monotonicity says `q` is strictly smaller than `t` in every later row, so `t` is not the minimum of rows `p` and below. By the invariant it is not the leftmost minimum of the rows above `p`. So `t` is the answer to no row.

Discarding is safe too. A column that arrives when the stack already holds as many columns as there are rows, and does not beat the top in the last row, does not beat it in any earlier row, so it is never a leftmost minimum.

**Interpolation is exact.** The odd rows are a submatrix, which is still totally monotone, so the recursion returns their true minima. Minima move rightwards, so an even row's minimum lies between the minima of its neighbours.

**Check on the tiny example.** In the second table the minima are at columns 0, 1, 1, 3, 3, 3. Rows 1, 3 and 5 are solved by recursion. Row 2 is then searched only from column 1 to column 3, and row 4 only from column 3 to column 3.

### What it costs

Reduce pushes each column at most once and pops it at most once, so it costs `O(rows + cols)` evaluations. After it, at most as many columns remain as there are rows. Interpolation costs `O(rows + cols)` because the pointer only moves forward. The recursion halves the rows each time, giving a geometric series. The total is `O(rows + cols)` evaluations of `value`.

For the convolution there are `n + m - 1` rows and `n` columns, so the time and memory are `O(n + m)`.

| method | requirement | time |
|---|---|---|
| all pairs | none | `O(n·m)` |
| merge of slopes | both convex | `O(n + m)` |
| divide and conquer on the best column | one convex | `O((n + m) log(n + m))` |
| SMAWK | one convex | `O(n + m)` |

For values, assume `|a[i]|` and `|b[j]|` at most `10^9` and lengths at most `2·10^5`. Real sums are at most `2·10^9` in size. A padded cell lies at most `4·10^5` steps from the real range, so it is about `4·10^18` at worst, inside the range of a signed 64-bit integer. With `BIG = 10^13` this leaves a safety factor of two. If the lengths were larger, `BIG` would have to shrink, while staying above every real difference.

### C++20 code

The listing above is the complete solution for one convex array: `smawk` for the row minima and `arbitraryPlusConvex` for the reduction. The convex `b` must be the second argument. If in your problem the first array is the convex one, swap the arguments; min-plus convolution is commutative.

When both arrays are convex there is no need for any matrix.

{{code: RARE-06/convex.teach.cpp region=solve}}

The loop takes exactly `n + m - 2` steps. Each step advances one of the two indices, choosing the smaller next slope. The result is again convex, because its slopes were taken in increasing order, so the operation can be repeated over many arrays.

### Example problem E1: combining two price lists

> **Problem.** `a[i]` is the price of `i` servers and `b[j]` the price of `j` storage units. Both suppliers charge at least as much for each further unit as for the previous one. For every total `k`, print the cheapest bill for `k` units altogether.
>
> Limits: up to `2·10^5` entries each, prices up to `10^9`.
>
> Example: `a = [4, 1, 3]`, `b = [0, 2, 6]` gives `4 1 3 5 9`.

**Plan.** The wording "at least as much for each further unit" is convexity of both lists. Merge the slopes. A supplier with a one-off discount would break the condition for that list, and then the second method is needed with the discounted list playing the role of `a`.

**Testing.** Compare with the double loop on random convex arrays, built by sorting random slopes so that convexity is guaranteed, including arrays of length one and arrays with all slopes equal to zero.

{{code: RARE-06/convex.contest.cpp region=snippet}}

### Example problem E2: one list with arbitrary prices

> **Problem.** The first supplier sells bundles: `a[i]` is the quoted price of exactly `i` units and the quotes follow no pattern. The second supplier's extra price per unit never decreases. For every total `k`, print the cheapest bill.
>
> Limits: up to `2·10^5` entries each, prices between `-10^9` and `10^9`.
>
> Example: `a = [5, 1, 4, 0]`, `b = [0, 1, 3]` gives `5 1 2 0 1 3`.

**Plan.** Rows are totals, columns are the bundle size `i`. The second list is convex, so the table is Monge and SMAWK applies.

**Testing.** The same double loop, with the first array drawn freely and the second built from sorted slopes. Small value ranges give many ties, which exercise the leftmost rule; large ranges exercise the 64-bit padding.

{{code: RARE-06/arbitrary.contest.cpp region=snippet}}

### Example problem E3: two departments

> **Problem.** Department A can finish `i` projects at total cost `a[i]`, and department B can finish `j` projects at total cost `b[j]`. Each further project in a department costs more than the one before, because easier work is done first. A manager must deliver exactly `k` projects, for many values of `k`.

**Plan.** Cost that rises faster with every project is convexity, so the merge of slopes answers every `k` at once. It also tells how to split the work: record how many slopes were taken from each list at step `k`. If a department later receives a fixed start-up fee for doing anything at all, its list is no longer convex, because the first step becomes larger than the second. Handle that by treating the department's list as the arbitrary one and the other as the convex one.

**Recovering the split.** For the linear merge, keep the pair of indices beside each output value. For SMAWK, the argument minimum of row `k` is the number taken from the arbitrary list, and `k` minus it is the number from the convex one. No extra table is needed in either case, which is a practical advantage over the knapsack-style tables these problems are often first modelled with.

### A shorter alternative: divide and conquer

If SMAWK is not in your notebook, the monotone best column alone gives a short and reliable solution. Solve the middle total by scanning its allowed columns, then recurse on both halves with narrowed column ranges. The extra logarithm rarely matters for limits around `2·10^5`.

{{code: RARE-06/dc.teach.cpp region=solve}}

Here only real cells are scanned, so no padding is needed. The range of allowed `i` for total `k` is from `max(from, k - m + 1)` to `min(to, k, n - 1)`, and the monotonicity guarantees it is never empty.

### Row minima on their own

SMAWK is useful beyond convolution. Any time a problem asks for the best predecessor of every state, where the cost matrix is Monge and does not depend on the answers being computed, the same function applies.

{{trace: RARE-06/monge.trace.md}}

The leftmost rule matters in the last row, where columns 2 and 3 tie at 5 and column 2 is reported.

![The leftmost minimum of each row moves to the right from one row to the next.](img/staircase.svg)

When the value of a row depends on the minima of earlier rows, as in `dp[k] = min over i < k of dp[i] + w(i, k)`, the matrix is not available in advance and plain SMAWK cannot be used. Divide and conquer on the index, or a stack of candidate intervals, handles that online case.

### Where the picture breaks

> [!picture] The staircase image covers only the case of convex lists.
> Steps that only grow let a shopper decide using the next step alone.
>
> | The picture says | What to remember |
> |---|---|
> | Always take the lower next step | Only if both lists are convex |
> | Both suppliers matter equally | SMAWK needs just one convex list, and it must be the one indexed by row minus column |
> | A cheaper price is better | For maximum, the convenient shape is concave |
> | Prices grow without limit | Real arrays end, and the padding must preserve convexity |

For maximisation, negate both arrays and solve the minimisation: a concave array becomes convex. Do not merely flip the comparisons while keeping the shape requirement the same.

If neither array is convex, none of this applies. Look for another structure: values bounded by a small number, which allows counting with ordinary convolution; a convex array split into a few convex pieces, each handled separately with the minimum taken at the end; or limits small enough for the quadratic loop.

### Mistakes and misconceptions

> [!watch] Merging slopes when only one array is convex
> With `a = [0, 10, 0]` and `b = [0, 1]` the merge reports 11 for total 2, while taking two from the first list costs 0.

> [!watch] Using a concave array where a convex one is needed
> With `a = [0, 0]` and `b = [0, 5, 0]` the leftmost best columns of totals 0, 1, 2 are 0, 1, 0. The column moves back, so every method here may return wrong values.

> [!watch] One constant for all impossible cells
> Each forbidden cell gets 10^18. After steep real values comes a flat piece, and the rows are no longer convex. The method then throws out a column that contains a minimum. Let the filling grow by a **large slope** from cell to cell.

> [!watch] A filling that overflows
> Slope 10^15 times distance 10^5 is 10^20, too much for 64 bits. The value becomes negative and is the smallest of its row. Choose the slope just large enough: larger than every real difference, and check the largest product.

> [!watch] Exchanging the two lists
> In the cell (k, j) stands `a[j] + b[k − j]`, and `b` must be the convex one. If the convex list is read with `j` instead, the terms do not cancel in the proof, and the method may miss minima. Test against the double loop.

> [!watch] Popping on equality in the reduce step
> Using a greater-or-equal test keeps the rightmost minimum in one phase and the leftmost in another, which can leave a row unsolved.

> [!watch] Using it although values arise only on the way
> In the DP, column 5 needs the result of row 4. The method, however, asks for cells in an order of its own, before row 4 is known. It reads values that do not exist yet. For this case there are other forms, for example divide and conquer over time.

### Check yourself

**1. Predict.** What are the slopes of the sum of two convex arrays with slopes `1, 5` and `2, 3`?

<details class="answer">
<summary>Merge the two lists.</summary>

`1, 2, 3, 5`.

</details>

**2. True or false.** SMAWK needs both arrays to be convex.

<details class="answer">
<summary>Look at which terms cancel in the proof.</summary>

False. Only the array indexed by row minus column must be convex.

</details>

**3. Find the bug.** The reduce step pushes every column without checking the stack size.

<details class="answer">
<summary>Think about the recursion's size.</summary>

The stack may keep far more columns than rows, so the recursion no longer shrinks in columns and the linear bound is lost. A column beyond the last row can be the leftmost minimum of no row.

</details>

**4. What changes if** you need the maximum and `b` is concave?

<details class="answer">
<summary>Change signs.</summary>

Change the sign of both arrays. A concave array becomes convex, and the largest sum becomes the smallest. After the run, change the sign of the result.

</details>

**5. Compute by hand.** Convolve `a = [0, 3]` with `b = [0, 1, 4]`.

<details class="answer">
<summary>Merge the steps 3 and 1, 3.</summary>

`0, 1, 4, 7`. For example, place 2 is the smaller one of `0 + 4` and `3 + 1`, both 4. Place 3 is `3 + 4`.

</details>

**6. Explain it back.** Why does the best column never move left?

<details class="answer">
<summary>Compare two splits as the total grows.</summary>

The split taking less from `a` pushes more units onto `b`, where each further unit is at least as expensive, so the split taking more from `a` can only gain ground.

</details>

**7. Cost.** How much memory does the SMAWK convolution need?

<details class="answer">
<summary>The matrix is never stored.</summary>

`O(n + m)` for the answer, the argument minima and the column lists.

</details>

### Change one thing

Suppose you must combine a thousand convex arrays instead of two. Predict the cost. Each merge is linear in the total length, so merging one after another can cost the number of arrays times the total length. Collect all slopes into one list and sort them once instead, which costs `O(N log N)` for total length `N`. The starting value is the sum of the first entries.

### Variants and extensions

- **Knapsack with many items of equal weight.** Group items by weight, sort each group by value in decreasing order, and the prefix sums form a concave array. Each group is then one convolution with an arbitrary array, which is solved by the method of E2 applied to each remainder class.
- **Tree merging.** When the table of every subtree is convex, merging children is a merge of slope lists, often kept in a priority queue or a mergeable heap.
- **Geometry.** Adding two convex sequences is the Minkowski sum of two convex polygons restricted to their lower sides.
- **Divide and conquer optimisation.** The same monotone best column powers layered dynamic programs of the form `dp[t][k] = min over i of dp[t-1][i] + w(i, k)` with a Monge `w`.
- **Lagrangian relaxation.** When the combined answer is convex in the number of items, a penalty per item and a binary search replace one dimension of the table.

### What to practise next

- Write the merge of slopes from memory and test it against the double loop.
- Trace the reduce step on the three by four example on paper.
- Implement the divide and conquer version, then replace it with SMAWK and compare outputs.

### Quick recap

- Min-plus convolution has no general fast transform; speed comes from structure.
- Both convex: merge the slopes.
- One convex: the candidate table is Monge, so row minima move rightwards.
- SMAWK finds all row minima in linear time through reduce, recurse and interpolate.
- Pad convexly, keep leftmost ties and use 64-bit integers.
