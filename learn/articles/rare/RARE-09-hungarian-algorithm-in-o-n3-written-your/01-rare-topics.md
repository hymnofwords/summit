---
id: RARE-09.01
title: "The Hungarian algorithm row by row"
level: L8
hard: true
prereqs: [ALG-04]
cues: ["Rare topics"]
---

> [!story]
> A company must assign three technicians to three jobs. Every technician can perform every job, but the costs differ. Picking the cheapest available job for the first technician can force an expensive assignment for somebody else. We need a method that can reroute previous assignments while proving the final total is as small as possible.

### The picture

> [!picture]
> Keep a potential for each row and column. Their sum gives a lower bound on each individual assignment cost. Tight edges attain the bound exactly. Grow an alternating tree through tight edges; when no tight edge can reach a new column, adjust the potentials until another edge becomes tight.
>
> | In the situation | In the method |
> |---|---|
> | Technician | Row vertex |
> | Job | Column vertex |
> | Assignment cost | Matrix entry a[i][j] |
> | Lower-bound price | Row or column potential |
> | Cost equals potential sum | Tight edge |
> | Reroute assignments | Augment alternating path |

![Hungarian alternating tree and potential update create a new tight edge while preserving matched tight edges.](img/01.svg)

### The idea in plain words

The assignment problem gives a matrix of costs. Row i represents an item that must be assigned, column j represents an available destination, and a[i][j] is the cost of choosing that pair. Every row must be assigned to one column, and columns may be used at most once.

For a square n by n matrix, the result is a perfect bipartite matching. There is no restriction on which edges exist in the complete matrix model, but different edges have different costs. We want the minimum sum of the n selected entries. A rectangular matrix with n rows and m≥n columns has the same objective, with some unused columns permitted.

Choosing each row's cheapest available column greedily can fail. The cheapest column for one row may also be the only reasonably inexpensive option for another. An earlier assignment may need to change, just as unweighted matching uses augmenting paths to reroute existing matches. Hungarian adds a further ingredient: potential values that certify optimality of a weighted matching.

The algorithm maintains a partial matching using only edges that are tight under some feasible potentials. When it cannot find an augmenting path through tight edges, it changes the potentials carefully to reveal another edge without damaging the current matching or the alternating tree. Once every row is matched, the tight edges give an optimal assignment.

The mapped CLRS and CP4-2 discussions present the maximum-weight version using labels that upper-bound edge weights. We will implement the minimum-cost version, with labels that lower-bound costs. All inequalities and potential-update signs are adjusted consistently. Negating finite costs converts between the two objectives.

### A tiny example by hand

Use the square cost matrix

| Row | Column 0 | Column 1 | Column 2 |
|---|---:|---:|---:|
| 0 | 4 | 1 | 3 |
| 1 | 2 | 0 | 5 |
| 2 | 3 | 2 | 2 |

Individually, row 0 wants column 1, and row 1 also wants column 1. Choosing row 0→1 then assigning row 1 to its cheapest remaining column 0 happens to be optimal here. But suppose we process row 1 first. It would take column 1 at cost zero. Row 0 would then choose column 2 at cost three, forcing row 2 to column 0 at cost three, total six. We can do better.

Initial row potentials are each row's minimum cost: u=[1,0,2]. Column potentials are v=[0,0,0]. Define the reduced cost of an edge as a[i][j]-u[i]-v[j]. All reduced costs are nonnegative. An edge is tight when its reduced cost is zero.

The initial reduced cost matrix is

| Row | Column 0 | Column 1 | Column 2 |
|---|---:|---:|---:|
| 0 | 3 | 0 | 2 |
| 1 | 2 | 0 | 5 |
| 2 | 1 | 0 | 0 |

Match row 0 to its tight column 1. For row 1, the only tight edge leads to the same column, which is occupied. Include column 1 and its matched row 0 in the alternating tree. The tree row set is S={0,1} and the used column set is T={1}. No tight edge currently leaves S for column 0 or 2.

Inspect the reduced costs from S to columns outside T. The minimum is 2, achieved by row 1→column 0 and row 0→column 2. Increase the potentials of both tree rows by two and decrease the potential of column 1 by two. Now u=[3,2,2] and v=[0,-2,0]. The matched edge 0→1 stays tight, because its row increased by two and its column decreased by two. New edges to columns 0 and 2 become tight.

Choose the tight edge from row 1 to free column 0, augment the matching, and then match row 2 to its tight column 2. The assignment is row 0→1, row 1→0 and row 2→2, with total cost 1+2+2=5.

The sum of the final row potentials is seven, and the column potentials sum to minus two. Their total is five, equal to the cost of the assignment. The following proof explains why this equality certifies optimality.

> [!pause] Could an assignment of cost four exist even if we have not tried every permutation of columns?

No. The feasible potentials give a lower bound of five on every complete assignment. A feasible assignment achieving five proves the optimum, so no cheaper assignment can exist.

### The precise version

Let there be n rows and m≥n columns. A valid assignment is an injective function f from rows to columns. Its cost is the sum of a[i][f(i)].

Use row potentials u[i] and column potentials v[j] such that

$$u_i+v_j\le a_{ij}\quad\text{for every row }i\text{ and column }j.$$

For rectangular assignments also maintain v[j]≤0 for every column. This extra sign condition handles unused columns. With equal side sizes, all columns are used and their potential signs would not matter, but the implementation uses the nonpositive convention for both cases.

The reduced cost r[i][j]=a[i][j]-u[i]-v[j] is nonnegative. An edge with r=0 is tight, and a matching consisting only of such edges is a tight matching. A legitimate initial choice is u[i]=min over j of a[i][j] and v[j]=0. It remains feasible even for negative input costs.

For any assignment f, summing feasibility over its chosen edges gives

$$\sum_i a_{i,f(i)}\ge \sum_i u_i+\sum_{j\text{ used}}v_j\ge \sum_i u_i+\sum_j v_j.$$

The last inequality follows because omitted column potentials are nonpositive. The rightmost quantity is a lower bound on the cost of every complete assignment. If the assignment uses only tight edges and unused columns have potential zero, both inequalities become equalities. That assignment is optimal.

This proof gives us a concrete optimality certificate. We can independently verify all potential inequalities, selected edge tightness, nonpositive column potentials, zero potentials for unused columns, and the reported cost. The certificate need not reproduce the exact search choices made by Hungarian.

### Why it works: growing an alternating tree

We match one new row at a time. Suppose the current partial matching uses only tight edges. Pick an unmatched row as a root and grow an alternating tree. From any tree row, explore tight edges to columns not yet in the tree. If such a column is free, an augmenting path has been found. Follow the recorded predecessor chain, alternately adding and removing matching edges, to match the root and preserve the matching of all previously assigned rows.

If the reached column is occupied, include that column and its unique matched row in the tree. The matched edge is tight by the invariant, so it can be followed backwards. Continue growing the tree.

Let S be the rows in the tree, including the root, and T the real columns included in the tree. Before reaching a free column, every column of T is matched to a different row of S, and S also includes the unmatched root. Therefore |S|=|T|+1. Since n≤m and the graph is complete, at least one column lies outside T while this search is in progress.

If no available tight edge leaves S toward a column outside T, choose

$$\delta=\min_{i\in S,\ j\notin T}(a_{ij}-u_i-v_j).$$

Increase u[i] by Δ for tree rows i∈S. Decrease v[j] by Δ for tree columns j∈T. Leave all other potentials unchanged.

Check the four possible edge categories. Edges from S to T have unchanged reduced cost because the two potential changes cancel. Edges from outside S to outside T also stay unchanged. Edges from outside S to T increase reduced cost by Δ and remain feasible. Edges from S to outside T decrease reduced cost by Δ, but Δ was chosen no larger than any such reduced cost. Thus every reduced cost remains nonnegative. At least one outgoing edge from S to a new column attains zero reduced cost.

All previously matched edges remain tight. Existing matched edges inside the tree join S to T, where the reduced cost is unchanged. Matched edges outside the tree have both endpoints outside the tree, because including a matched column includes its matched row and each nonroot tree row was reached via its own matched column. The alternating-tree edges also stay tight, because their endpoints are in S and T.

Other tight edges may disappear when their reduced cost increases. This is harmless as long as the existing matching and relevant tree remain tight. The update guarantees a new tight connection out of the tree rather than promising that every earlier equality edge is preserved.

Column potentials begin at zero and only decrease, so they remain nonpositive. Only columns already reached while matched are updated. Consequently an unmatched real column always has potential zero. Augmentation matches one formerly free column and leaves all previously matched columns matched. These properties persist after every new row.

> [!picture]
> During a blocked search, store the smallest reduced cost from any tree row to each unvisited column. Select the smallest of these values as Δ, and subtract it from all unvisited slacks. The column attaining zero now has a tight incoming edge.
>
> | Tree object | Stored quantity |
> |---|---|
> | Reached tree column | used[j] |
> | Matched row of column j | p[j] |
> | Minimum cost to reach column j tightly | slack[j] |
> | Column preceding j in the tree | way[j] |
> | Smallest pending slack | Δ |

### Keeping the search cubic

A direct implementation might repeatedly scan all edges from S to outside T to find Δ. That can take O(n²) per potential update, leading to an O(n⁴) bound on a square graph. The key optimisation is incremental slack maintenance.

For every unvisited column j, store slack[j], the smallest reduced cost of any edge from the tree rows S to j. When one new row enters S, scan all unvisited columns once. Compute its reduced cost to each column, and lower slack[j] if the new row provides a better candidate. If it does, store the predecessor column that led to that row in way[j].

Choose the unvisited column j1 with minimum slack value Δ. Apply the potential update: increase the potentials of all tree rows and decrease those of used columns. For any unvisited column, each reduced cost from S decreases by the same Δ. Thus subtract Δ from its stored slack value without rescanning all tree rows. The chosen column j1 now has zero slack and can be included in the alternating tree. A zero Δ is legal; it means a tight edge was already available.

We can represent a tree row by the column through which it was reached. Use one-based row and column arrays internally, with a dummy column 0. The matching p[j] is the row currently assigned to column j, or zero if free. Set p[0] to the new root row. Initially j0=0; processing this dummy column introduces the root row. At each iteration, mark j0 as used and obtain the new row i0=p[j0]. Scan its edges and update the unvisited slacks and predecessors. Potential updates run over used columns, updating the corresponding rows p[j] exactly once.

When j1 is free, finish the search. Follow way[j1] to its predecessor column j0, assign p[j1]=p[j0], and continue backwards until reaching dummy column zero. This reverses the alternating path and matches the new root.

### Why it works: termination and the bound

For each iteration the algorithm selects a real column that was not yet used, with zero reduced cost after potential adjustment. If that column is free, the augmentation is complete. Otherwise it introduces a new matched row into the tree, which has not yet been processed because distinct matched columns have distinct rows. Every iteration therefore advances the search to another column. There are only finitely many columns, and n≤m ensures at least one free column exists before augmenting the next row.

The previous invariant proof shows every existing matched edge and every predecessor edge needed for the augmentation stays tight during potential changes. A newly chosen edge is tight because its slack becomes zero. Reversing the recorded path consequently produces a larger tight matching. Growing this matching n times covers all rows.

Feasibility and the zero potentials of unused columns have been maintained, so the final tight assignment attains the lower bound. Our earlier certificate argument proves optimality.

At outer iteration i, at most i-1 columns were matched before adding the new row. The search can pass through at most i-1 such columns before selecting a free column. Thus at most i iterations are needed. Each iteration scans and updates O(m) columns. The total time is O(m·(1+2+...+n))=O(n²m). In the square case this is O(n³), the desired bound. Extra storage beyond the O(nm) input matrix is O(n+m): potentials, column matching, visited marks, slack values and predecessors.

### C++20 code

The reference accepts a rectangular complete cost matrix, with n≤m for a possible assignment. It returns the cost, the chosen column of every row and the potentials. It handles an empty row set with cost zero, and returns an empty optional when there are too few columns.

{{code: RARE-09/hungarian.hpp region=hungarian}}

The dummy column provides the mapping p[0]=root, so the potential update loop can handle the root and all other tree rows uniformly. The dummy column's own potential is not part of the certificate and is not returned. Compute the final cost by summing the original matrix entries of the assigned columns.

The most delicate line is way[j]=j0 when a new row improves the slack of column j. This stores the preceding tree column, whose matched row is the origin of that edge. During augmentation, p[j]=p[way[j]] moves that row to its new column. The chain ends at zero, where p[0] identifies the new root.

The following helper verifies the optimality certificate for the minimum-cost version.

{{code: RARE-09/hungarian.hpp region=certificate}}

It checks the output's shape, valid distinct column choices, selected-edge tightness, all lower-bound inequalities, nonpositive column potentials and zero unused-column potentials. This provides an independent mathematical check even for large matrices where enumerating permutations is impossible.

> [!pause] Why does checking only that every selected edge is tight fail if the potentials are infeasible?

An edge can be tight under arbitrary potentials without those potentials lower-bounding the cost of every alternative edge. Both feasibility and tightness are needed for the proof. In a rectangular graph, the unused-column condition is also required.

### Example problem E1

**Allocate all technicians.** There are n technicians and m jobs, with n≤m. Assign each technician to a different job and minimise total cost. The input contains a complete n by m matrix of signed integer costs. Return the minimum total.

Apply Hungarian with the technician side as rows. Negative costs are allowed because the initial row minimum potentials make all reduced costs nonnegative. Use signed 64-bit arithmetic for the costs, potentials and slack. For constraints n,m≤500 and absolute cost at most 10^9, sums and potential arithmetic comfortably fit 64 bits. Avoid values close to the type's minimum or maximum if negating costs or calculating reduced differences.

For small matrices, check the result by enumerating all ordered selections of n different columns and taking the minimum total cost. For larger matrices, the potential certificate gives a strong independent check. Matrices whose rows all prefer the same column exercise alternating-tree growth, and matrices with ties test zero-slack steps. A rectangular matrix with many unused columns checks both the matching reconstruction and the sign of column potentials.

### Example problem E2

**Maximum reward placement.** Given a matrix of rewards instead of costs, choose distinct jobs for all technicians maximising the reward. Negate every reward and run the same minimum-cost solver. The minimum negated cost is the negative of the original maximum reward, so negate the reported cost. Preserve the original assignment. The helper also reverses the signs of the potentials so they provide an upper-bound certificate for maximum rewards.

{{code: RARE-09/hungarian.hpp region=max_assignment}}

In a sparse assignment problem, some pairs may be forbidden. A complete-matrix Hungarian implementation can represent them with a sufficiently large penalty provided a finite bound on valid assignment costs is known. Always verify the chosen assignment uses no forbidden pair. If no legal covering assignment exists, the penalised solver still returns a complete matrix assignment, which may use a forbidden edge. A min-cost flow solver on the actual compatibility network may be more natural for sparse or capacity-constrained cases.

For optional assignments, dummy rows or columns can represent the choice of leaving an item unmatched. Choose dummy costs according to what that choice means. If the problem prioritises maximum cardinality first and then minimum or maximum cost, ensure that the penalty or reward for cardinality dominates every possible difference in the secondary objective, or use a flow formulation solving the two goals explicitly. The complete assignment code by itself assumes every row requires one distinct column.

### Where the picture breaks

The technician model assumes each row has to be assigned and each column has capacity one, with additive independent costs. Hungarian does not directly express preferences and blocking pairs from stable matching. It also does not directly solve a problem where the cost of assigning one technician changes depending on another technician's assignment. Sparse forbidden edges and optional assignments need careful modelling.

### Mistakes and misconceptions

> [!watch] Copying the signs from a maximum problem
> Many texts describe the largest sum: there `u + v ≥ a`. For the smallest cost it is `u + v ≤ a`, and the labels move the other way: rows in the tree up, columns down. With mixed signs reduced costs become negative. Test that they never do.

> [!watch] Starting with 0 although costs are negative
> A cost of −5 with labels 0 gives the reduced cost −5, which must not happen. The search then relies on a wrong order. Start each row label with the minimum of its row, as the program here does.

> [!watch] Searching all edges in each round
> For every update you look at all rows of the tree times all columns: `n²` steps, `n²` times. For `n = 500` that is 6 · 10^10. Keep the smallest gap for each column, and update it when a row joins the tree: `n³` in all.

> [!watch] Storing the wrong predecessor
> `way[j]` must name the column from whose row the best offer for `j` came. If the column handled last is stored for all, walking back at the end moves the pairs along a path that does not exist. Two rows then hold the same column. Write `way[j]` only when `minv[j]` gets smaller.

> [!watch] Expecting that all tight edges stay tight
> After raising the labels, an edge from outside the tree to a column inside may lose its zero. That is allowed. Only the edges of the current matching and of the search tree must stay. If you store "tight" once and reuse it later, you follow edges that no longer cost 0.

> [!watch] Ignoring the columns left over
> With 3 rows and 5 columns two columns stay free. The proof that the result is optimal needs their labels to be 0 and all column labels to be at most 0. If you forget this in your check, it reports an error for a correct result.

> [!watch] Accepting a forbidden pair without noticing
> Missing pairs got the cost 10^9. If no complete matching exists, the method still returns one, with a total above 10^9. Printed as an ordinary answer, that is wrong. Look through the chosen pairs at the end, and report "impossible" if one is forbidden.

> [!watch] Costs in `int`
> Each entry is at most 10^9, but the total of 500 rows reaches 5 · 10^11, and the labels can grow as well. The comparison of two reduced costs overflows long before the output. Use `long long` for costs, labels and `minv`.

### Check yourself

What is a reduced cost in the minimum formulation?

<details class="answer">
<summary>Use the potential inequality.</summary>

`a[i][j] − u[i] − v[j]`: what is left of the cost after both labels are subtracted. It must never be negative; that makes the sum of all labels a lower bound.

</details>

When is an edge tight?

<details class="answer">
<summary>Check reduced cost.</summary>

When its reduced cost is 0. A perfect matching of such edges costs exactly the sum of the labels, and no matching can cost less.

</details>

Why is a tight complete matching optimal with feasible potentials and zero unused potentials?

<details class="answer">
<summary>Sum the selected edge equalities.</summary>

Its cost equals the potential lower bound on every valid assignment.

</details>

What happens when the alternating tree has no outgoing tight edge?

<details class="answer">
<summary>Find smallest pending reduced cost.</summary>

Use Δ equal to the minimum slack and adjust the tree potentials so at least one new edge becomes tight.

</details>

Why do matched edges stay tight after the update?

<details class="answer">
<summary>Consider their endpoints.</summary>

They either belong entirely to the tree, where row and column adjustments cancel, or lie entirely outside it.

</details>

How does slack maintenance avoid O(n²) work?

<details class="answer">
<summary>Only one new tree row is added at a time.</summary>

Scan its O(m) edges once and update all slacks by the common Δ, instead of rescanning every tree row.

</details>

What does p[0] represent?

<details class="answer">
<summary>Think of the dummy column.</summary>

The new row, still without a partner, from which the current search begins.

</details>

### Change one thing

Suppose the objective is maximum reward rather than minimum cost. Negate all finite rewards before running the minimum-cost algorithm, and negate the returned optimal cost. If also returning potentials, negate them so their sums provide upper bounds on original reward entries. Ensure the permitted reward range can be negated without integer overflow.

### Variants and extensions

The square assignment problem can also be solved by padding a rectangular graph with dummy vertices, but the direct n≤m form avoids that padding. Small n admits a subset DP over chosen columns. Sparse weighted assignment can be formulated as min-cost flow. Weighted general-graph matching requires a different family of algorithms, such as weighted blossom, and cannot directly use this bipartite assignment routine.

{{trace: RARE-09/01.trace.md}}

### Quick recap

Hungarian constructs a minimum-cost covering assignment using feasible row and column potentials, a tight matching and alternating-tree augmentation. Incremental column slacks expose new tight edges efficiently while preserving the matching. A completed tight assignment attains a verifiable potential lower bound. The square algorithm runs in O(n³), and the rectangular version in O(n²m).
