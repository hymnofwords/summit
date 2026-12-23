---
id: RARE-18.01
title: "Linear programming and duality"
level: L8
hard: true
prereqs: [ALG-04]
cues: ["linear programming", "simplex", "two-phase simplex", "duality", "weak duality", "shadow prices", "complementary slackness", "matrix game", "difference constraints"]
---

> [!story] The bakery on Saturday night
> A small bakery sells two kinds of loaf. A plain loaf earns 4 coins and a seed loaf earns 3. A plain loaf needs two quarter-hours of oven time and one bag of flour mix, and there are only so many baking tins that fit it. A seed loaf needs one quarter-hour and one bag. There are 10 quarter-hours, 7 bags and 4 plain-loaf tins.
>
> The owner asks what to bake. Her neighbour, who wants to buy the whole evening from her, asks a different question: what is the lowest offer she cannot reasonably refuse? He names a price for a quarter-hour of oven, a price for a bag and a price for the use of a tin. The two questions look unrelated. They have the same answer.

A **linear program** asks for the largest or smallest value of a linear expression over all points that satisfy a list of linear inequalities. The **simplex method** finds it by walking from corner to corner of the allowed region. **Duality** says that every such problem has a partner, built from the same numbers, whose best value is the same. The partner supplies a proof that the answer is optimal, and in contests it often turns an impossible-looking problem into a familiar one such as a flow, a cut or a shortest path.

### The picture: a fenced field

> [!picture] The plans that are allowed
> Each limit is a straight fence. What remains inside all fences is a field with straight sides and sharp corners.
>
> | In the bakery | In the program |
> |---|---|
> | how many of each loaf | a point (x, y) |
> | oven, flour, tins | three inequalities |
> | no negative loaves | x at least 0, y at least 0 |
> | the evening's earnings | the objective 4x + 3y |
> | a plan she can carry out | a feasible point |
> | unused oven time | a slack variable |

![The allowed plans and the profit at each corner](img/region.svg)

### The idea in plain words

All the plans that respect every limit form a region with flat sides. The profit grows steadily in one direction across it. So if you stand anywhere inside and keep moving uphill, you end up against a fence, and then you can slide along the fence until you reach a corner. The best plan is therefore at a corner, and there are only finitely many corners.

Trying every corner works for tiny cases and is what the brute-force checker for this lesson does. The simplex method is smarter: it starts at one corner and repeatedly steps to a neighbouring corner with a higher profit. When no neighbour is higher, it stops. Because the region is convex, with no dents, a corner that beats its neighbours beats everything.

### A tiny example by hand

Maximise `4x + 3y` subject to `2x + y ≤ 10` (oven), `x + y ≤ 7` (flour), `x ≤ 4` (tins), and both at least 0. The origin is allowed, so we start there.

> [!pause] Before the table: predict
> Which loaf would you increase first, and which limit would stop you?

Plain loaves earn more, so raise `x` while `y` stays 0. The oven allows 5, flour allows 7, tins allow 4. The tins stop us first, so the next corner is (4, 0) with profit 16.

> [!pause] After the first step
> From (4, 0), is it still worth baking a seed loaf?

<details class="answer">
<summary>Then check</summary>

Yes. With `x` held at 4, each seed loaf adds 3 coins. The oven has 2 quarter-hours left and flour has 3 bags left, so the oven stops us at `y = 2`, profit 22. The next step is less obvious: along the oven fence, giving up one plain loaf frees two quarter-hours, which buys two seed loaves, a gain of 2 coins, until flour runs out at (3, 4).

</details>

{{trace: RARE-18/workshop.trace.md}}

The variables named in the middle column are the ones that are currently positive; every other variable is 0. A name such as `oven` means the unused oven time. At the end both oven and flour are fully used, one tin is spare, and the profit is 24.

### The precise version

Write the problem in **standard form**: maximise `c · x` subject to `A x ≤ b` and `x ≥ 0`, with `n` variables and `m` rows. Add one **slack** variable per row, so that row `i` becomes `A_i · x + s_i = b_i` with `s_i ≥ 0`. There are now `n + m` variables and `m` equations.

A **basis** picks `m` of the variables, one per row, and sets the other `n` to zero. The equations then fix the basic ones. If all come out non-negative the point is a corner of the region. A **pivot** swaps one variable into the basis and one out:

1. Look at the objective row, which stores the negated gain of raising each non-basic variable. A negative entry means raising that variable helps. Take the smallest such index. If there is none, stop: the corner is optimal.
2. For each row whose entry in that column is positive, divide the right side by the entry. The smallest ratio says how far the entering variable can rise. If no row has a positive entry, the profit is unlimited.
3. Divide that row by the entry, then subtract multiples of it from every other row, the objective included, so the column becomes zero elsewhere.

That is Gaussian elimination, with the pivot positions chosen to stay inside the region and to increase the objective.

{{code: RARE-18/workshop.teach.cpp region=solve}}

Reading the code: `t` holds the rows with the objective last, and `basis[i]` records which variable row `i` defines. The solution is read from the basic rows; every variable not in the basis is zero. The vector `y` is read from the objective row under the slack columns, and it is the answer to the neighbour's question.

Rules to remember:

1. Entering column: smallest index with a negative objective entry.
2. Leaving row: smallest ratio over positive entries only, ties by smallest basic index.
3. Every comparison with zero uses a tolerance.
4. The one-phase code needs every right side to be non-negative.

### Why it works

**In one breath.** Each pivot moves to a corner that is at least as good, there are finitely many bases, Bland's rule never repeats one, and a corner with no improving direction is the best point of the whole region.

**In more detail.** The equations after any number of pivots are equivalent to the original ones, because each step is a reversible row operation. The ratio test keeps every right side non-negative, so the current point stays feasible. The objective row says `profit = value - sum of r_j x_j`, where `r_j` are its entries for the non-basic variables. When every `r_j` is non-negative and every variable must be non-negative, no feasible point can exceed `value`, and the current corner attains it. That is a complete optimality proof. Termination needs care only when a step has length zero, which happens at a corner where more fences meet than necessary; Bland's smallest-index rule is proved never to return to an earlier basis.

**Check on the tiny example.** At the end the objective row reads `profit = 24 - 1·oven - 2·flour`. Any plan has non-negative unused oven and flour, so no plan earns more than 24, and (3, 4) earns exactly that.

### What it costs

One pivot updates `(m + 1) × (n + m + 1)` numbers. The number of pivots is usually a small multiple of `m` in practice, although there are specially built inputs that force exponentially many. Memory is one dense table.

Values are stored as `double`. With small integer data the results are accurate to many places; with coefficients spread over many powers of ten the errors grow, and a tolerance that suits one scale fails on another. Answers in such problems are usually accepted within `1e-6`. If the data must be exact, the same code runs on a fraction type, at the price of numbers that can grow quickly.

### Duality: the neighbour's question

The neighbour offers `u` coins per quarter-hour, `v` per bag and `w` per tin. For the owner to have no reason to bake a plain loaf instead of selling, what goes into it must fetch at least 4: `2u + v + w ≥ 4`. For a seed loaf, `u + v ≥ 3`. He pays `10u + 7v + 4w` and wants this as small as possible. This is the **dual** program:

| Primal | Dual |
|:---|:---|
| maximise profit c · x | minimise cost b · y |
| one row per resource | one price per resource |
| one variable per product | one row per product |
| A x at most b, x at least 0 | A transposed times y at least c, y at least 0 |

**Weak duality** is one line of algebra. For any allowed plan and any fair price list, `c · x ≤ (A^T y) · x = y · (A x) ≤ y · b`. The first step holds because each product costs at least its profit and quantities are non-negative; the last holds because no resource is overused and prices are non-negative. So every price list is a ceiling on every plan.

**Strong duality** says that if one side has an optimum, so does the other, and the two values are equal. The simplex method proves it: when it stops, the objective entries under the slack columns are non-negative, they satisfy the product rows because the entries under the original columns are non-negative too, and their total cost equals the current profit. The final tableau contains both answers.

![Profits of plans lie to the left of costs of price lists](img/dual.svg)

For the bakery the prices are oven 1, flour 2, tins 0, with cost `10 + 14 + 0 = 24`.

**Complementary slackness** describes how the two solutions fit together. A resource with something left over has price 0: the spare tin is worth nothing at the margin. A product that is actually made has its ingredients priced at exactly its profit. These two conditions, checked on a proposed pair, confirm optimality without any solving. They are also how one reconstructs a primal answer after solving the easier side.

The prices are also **shadow prices**: one more bag of flour raises the best profit by 2, as long as the same fences remain the tight ones. A large enough change makes another limit binding and the price changes.

### When the origin is not allowed

A demand such as "at least 4 units altogether" reads `-x - y ≤ -4`. The right side is negative, so the starting corner `x = y = 0` is illegal. The **two-phase** method repairs this. Subtract one artificial variable `z` from the left side of every row; a large enough `z` satisfies everything. Pivot `z` into the most violated row, which makes all right sides non-negative, and maximise `-z`. If the best value is below zero, no choice with `z = 0` exists and the program is **infeasible**. Otherwise remove `z`, restore the real objective rewritten in terms of the current basis, and continue as before.

{{trace: RARE-18/twophase.trace.md}}

The cheapest legal point in this small table is (3, 1) with cost 9. Its certificate consists of prices 3 on the demand and 1 on the limit for `x`: three times the demand row is worth 12, one unit of the limit on `x` gives back 3, and 9 remains.

{{code: RARE-18/twophase.teach.cpp region=solve}}

A minimisation is handled by negating the objective and negating the printed value. An at-least row is negated into an at-most row. An equality becomes one of each.

### Example problem E1: the workshop

> **Problem.** A workshop makes `n` products from `m` materials. Product `j` earns `c_j` per unit and uses `A_ij` of material `i`, of which `b_i` is available. Fractions of a unit may be made. Print the largest earnings.
>
> Limits: every product uses at least one material, all numbers are non-negative and at most 100, `n, m ≤ 100`.
>
> Example: the bakery data gives 24.

**Plan.** This is standard form with non-negative right sides, so one phase suffices. Because every product consumes something, the value is bounded.

**Testing.** Compare with the corner enumeration on two or three variables, and also check that `b · y` equals the printed value. The second test needs no brute force and catches a wrong pivot at once.

**Contest version.**

{{code: RARE-18/workshop.contest.cpp region=snippet}}

### Example problem E2: the matrix game

Two players choose at once. If the row player picks row `i` and the column player picks column `j`, the column player pays `P_ij`. The row player may choose at random with fixed probabilities, known to the opponent, and wants the largest guaranteed average.

With rows `3 0 5` and `1 4 2`, let `p` be the chance of the first row. The opponent answers with the worst column.

{{trace: RARE-18/game.trace.md}}

The guaranteed value is largest at `p = 0.5`, where it is 2. The column player, mixing the first two columns in proportion 2 to 1, can hold the row player to 2 as well. That equality is the **minimax theorem**, and it is strong duality in other words.

To compute it for any size, first add a constant so that all entries are positive; this shifts the value by the same constant. Then solve: maximise the total of `q_j` subject to every row satisfying `sum of P_ij q_j ≤ 1`. If the best total is `T`, the value is `1 / T`, the column strategy is `q / T` and the row strategy is the price vector divided by `T`. One run gives both players' strategies.

{{code: RARE-18/game.contest.cpp region=snippet}}

### Recognising duals in graph problems

Many well-known theorems are this one statement applied to a matrix of zeros and ones.

| Problem | Its partner |
|:---|:---|
| maximum flow | minimum cut |
| maximum bipartite matching | minimum vertex cover |
| shortest path | largest potential difference under edge limits |
| minimum cost flow | potentials with reduced costs |
| largest fractional packing | smallest fractional covering |

For flows, paths and bipartite graphs the matrix is **totally unimodular**: every square piece has determinant -1, 0 or 1. Then every corner has whole-number coordinates when the limits are whole numbers, so the fractional answer is also the integer answer. For general graphs this fails: on a triangle, giving each edge weight one half yields a fractional matching of size 1.5, while a real matching has one edge.

**Difference constraints** are the most frequent contest use. Conditions of the form `t_v - t_u ≤ w` describe potentials. Put an edge from `u` to `v` of length `w`, add a source joined to everything with length 0, and run Bellman-Ford. A negative cycle means the conditions contradict each other; otherwise the distances satisfy them all. When a problem asks to maximise a weighted sum of such potentials, its dual is a minimum-cost flow.

### A second worked dual

A clinic needs at least 8 units of one vitamin and 6 of another. A tablet of the first brand costs 5 and holds 2 and 1 units. A tablet of the second costs 4 and holds 1 and 2. The problem is: minimise `5a + 4b` with `2a + b ≥ 8` and `a + 2b ≥ 6`.

A seller of pure vitamins asks prices `p` and `q` per unit. To compete, a tablet's contents must not cost more than the tablet: `2p + q ≤ 5` and `p + 2q ≤ 4`. He maximises `8p + 6q`. At `p = 2, q = 1` both rows are tight and he earns 22. On the buying side, both demands tight give `a = 10/3, b = 4/3`, costing `50/3 + 16/3 = 22`. The two numbers meet, so both are optimal, and neither search needed to be exhaustive. Note that the tablets come out fractional; buying whole tablets costs at least 22 and in fact more.

### Building the model

Most of the difficulty in a contest is not the pivoting but writing the problem down.

1. **Name the unknowns.** One variable for each independent choice: an amount produced, a fraction of time, a probability, a flow along a route.
2. **Write every restriction** as a row, and turn each one into at-most form.
3. **Deal with a maximum of minima** by adding a variable `z` with `z ≤` each of the candidates, and maximising `z`. The matrix game is exactly this.
4. **Deal with absolute values** in a minimised cost by writing `d ≥ e` and `d ≥ -e` and minimising `d`.
5. **Deal with free variables** by splitting into a difference of two non-negative ones.
6. **Count rows and columns.** If one of them is tiny, solving the dual may be far cheaper.

A problem with two variables needs no simplex at all: intersect half-planes, or ternary search on one variable while computing the best other. A problem with three variables and many rows is often solved by a binary or ternary search plus a geometric check.

### How to test it

Generate small random programs with two or three variables. Add one row bounding the sum of all variables so that the value is always finite. The brute force chooses every set of `n` tight constraints, solves the small linear system, discards points that break another row and keeps the best. When no set yields a legal point, the program is infeasible. Run both on thousands of seeds and compare with a relative tolerance. Include rows with negative right sides, repeated rows, a corner where many fences meet and an objective of all zeros.

### Where the picture breaks

> [!picture] Limits of the fenced field
> The field has two dimensions; real programs have hundreds, and some behaviour is invisible in the drawing.
>
> | The picture says | What to remember |
> |---|---|
> | walk around the rim | in many dimensions the path between corners is not obvious |
> | the field is closed | the region can be unbounded or empty |
> | corners are clean points | many fences can meet at one corner and cause zero-length steps |
> | any point will do | whole-number answers are a different and much harder problem |

### Mistakes and misconceptions

> [!watch] Assuming the answer is a whole number.
> The maximum of x + y with 2x + 2y at most 3 is 1.5. With whole loaves only the best is 1. Linear programming allows fractions, and rounding its answer can give an illegal plan or a poor one.

> [!watch] Starting from the origin when the origin is not allowed.
> A row such as minus x at most minus 4 has a negative right side, so x = 0 breaks it. The one-phase code then walks between points that were never legal and prints a confident wrong number. Test the right sides first, or always use two phases.

> [!watch] Comparing doubles with zero exactly.
> After a few pivots a coefficient that should be 0 may be 1e-17 or -1e-17. Treating it as positive or negative picks a meaningless pivot and can divide by almost nothing. Use a tolerance in every comparison.

> [!watch] Choosing any negative column and any tied row.
> With ties in the ratio test a careless rule can return to a basis it has already visited and cycle for ever. Bland's rule, smallest entering index and smallest leaving index among ties, cannot cycle.

> [!watch] Letting a negative coefficient limit the step.
> In the ratio test only rows with a positive entry in the entering column restrict it. A negative entry means the basic variable grows as the entering one grows, so it sets no limit.

> [!watch] Forgetting that variables are non-negative.
> The tableau assumes every variable is at least 0. A quantity that may be negative, such as a potential or a coordinate, must be written as the difference of two non-negative variables.

> [!watch] Flipping the direction of one inequality in the dual.
> For a maximisation with at-most rows, the prices are non-negative and each product must cost at least its profit. Writing at most there produces a problem whose best answer is zero prices and has nothing to do with the original.

> [!watch] Reading prices from the wrong columns.
> The price of row i sits in the objective row under slack i, column n + i. The columns under the original variables hold reduced costs, which say how far each product is from being worth making.

> [!watch] Adding an equality as a single row.
> An equality needs two rows, at most b and at least b, the second written as minus a times x at most minus b. That second row has a negative right side, so the two-phase method is required.

### Check yourself

**1. Predict.** Maximise x + y with x at most 2, y at most 3 and x + y at most 4. What is the value?

<details class="answer">
<summary>The third row decides</summary>

The value is 4. Both single limits allow 5, but the shared row allows only 4, and points such as (2, 2) and (1, 3) reach it. The whole edge between them is optimal.

</details>

**2. True or false.** If a linear program has an optimum, some corner of the region attains it.

<details class="answer">
<summary>Think of sliding</summary>

True when the region has at least one corner, which the constraints x at least 0 guarantee. A linear objective never gets worse in both directions along a segment, so one can slide to an end.

</details>

**3. Find the bug.** A ratio test picks the row with the largest ratio. What goes wrong?

<details class="answer">
<summary>Another row turns negative</summary>

The entering variable is raised past the first limit, so the basic variable of the tightest row becomes negative and the point leaves the region. The smallest ratio is the only safe step.

</details>

**4. Compute by hand.** What is the dual of maximise 3x subject to x at most 5 and 2x at most 8?

<details class="answer">
<summary>Two prices</summary>

Minimise 5u + 8v with u + 2v at least 3 and u, v at least 0. The choice u = 0, v = 1.5 costs 12, which equals 3 times 4.

</details>

**5. What changes if....** a product has a negative profit?

<details class="answer">
<summary>It never enters</summary>

Its objective coefficient starts positive in the tableau, and in a plain at-most problem with non-negative coefficients it stays out. With minimum-amount rows it may still be forced to be positive.

</details>

**6. Explain it back.** Why is any price list a proof of an upper limit?

<details class="answer">
<summary>Multiply the rows</summary>

Multiply each row by its price and add. The left side then has, for every product, at least its profit times its quantity, and the right side is the cost of the price list. So profit is at most that cost.

</details>

**7. Cost.** How large a dense program is comfortable for this code?

<details class="answer">
<summary>Count one pivot</summary>

One pivot costs the number of rows times the number of columns. With a few hundred of each and a few hundred pivots this is tens of millions of operations. Thousands of each call for a specialised method.

</details>

**8. Recognise.** Which classic problem is the dual of single-source shortest paths?

<details class="answer">
<summary>Potentials</summary>

Maximise the potential of the target subject to d(v) - d(u) at most w for every edge and d(source) = 0. The best potential equals the shortest distance, which is why systems of difference constraints are solved by shortest paths.

</details>

### Change one thing

Suppose the bakery gets one more tin, so `x ≤ 5`. Predict the new profit before computing. Nothing changes: the tin limit was not tight, its price was 0, and (3, 4) is still the best corner. Now give it one more bag of flour instead, `x + y ≤ 8`. The price of flour is 2, so the profit should be 26, and indeed (2, 6) earns 26 while using all 10 quarter-hours.

### Variants and extensions

- **Dual simplex** starts from a point that is optimal but illegal, useful after adding a new row to a solved program.
- **Interior point methods** move through the inside of the region and have polynomial guarantees.
- **Integer programming** requires whole values; branch and bound uses the linear answer as a ceiling.
- **Primal-dual algorithms** build a solution and a price list together, as in the Hungarian method for assignment.
- **Seidel's randomised method** solves programs in two or three dimensions in expected linear time.
- **Lagrangian relaxation** moves a difficult row into the objective with a price, the idea behind the parameter search used in some dynamic programs.

### What to practise next

- Draw the region for the bakery and label each corner with the basis that describes it.
- Write the dual of a flow problem on three edges by hand and find the cut in it.
- Solve the three practice tasks below, then verify each answer with a price list.

### Quick recap

- The best value of a linear program sits at a corner.
- Simplex walks between corners by pivoting.
- Bland's rule prevents cycling; tolerances prevent nonsense.
- Every program has a dual, and the optimal values are equal.
- Slack resources have price zero.
- Two phases handle demands that the origin does not meet.
