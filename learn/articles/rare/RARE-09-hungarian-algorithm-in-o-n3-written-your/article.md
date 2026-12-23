## The 60-second version

The assignment problem chooses a distinct column for every row of a complete cost matrix. The Hungarian algorithm finds the minimum total cost in O(n³) for an n by n square matrix, or O(n²m) for n rows and m≥n columns. It combines an augmenting-path matching search with potential values that certify optimality.

Maintain row potentials u and column potentials v satisfying u[i]+v[j]≤a[i][j]. A tight edge is one where equality holds. Start with the minimum cost in each row as u[i] and all column potentials zero. To match a new row, grow a tree through tight edges, walking from a matched column back to its currently assigned row. If the tree has no available tight outgoing edge, compute the smallest reduced cost leaving it. Increase potentials on tree rows and decrease potentials on tree columns by that amount. New tight edges appear, while the existing matching and tree remain tight.

The cubic implementation stores the minimum slack to every unvisited column. Incorporating a new tree row takes one scan of all columns. Subtract the common potential change from unvisited slacks rather than rescanning the entire tree. Once a free column is reached, reconstruct the augmenting path using its predecessor columns.

## Use this when

- Every requested item must be paired to a distinct available option.
- Pair costs are additive and independent, and the objective is minimum or maximum total cost.
- The matrix is complete or forbidden pairs can be modelled with a provably safe penalty.
- The matrix dimensions are manageable for the cubic dense assignment algorithm.

For maximum reward, negate the entries and solve the minimum version. For a sparse or capacity-constrained problem, consider min-cost flow. Stable matching has a different objective involving blocking pairs.

## When you're stuck on a problem like this

Draw the matrix and find each row's cheapest entry. If multiple rows prefer the same column, independent cheapest choices are not a valid assignment. The alternating tree represents a chain of possible reassignments that may free an occupied option.

Check the signs of the potential convention. Our minimum version always treats reduced cost as a[i][j]-u[i]-v[j]. Increasing u for the tree rows and decreasing v for tree columns leaves the reduced costs of edges internal to the tree unchanged. Edges leaving tree rows become cheaper in reduced-cost terms, until at least one becomes tight. The minimum slack update preserves feasibility.

Implement the column matching p first. The dummy column stores the unmatched row at the start of each augmentation. The predecessor array identifies the column whose matched row supplies the edge to a new column. Once the new free column is discovered, follow the chain back to the dummy to reroute the matching.

For a rectangular matrix, check that unused columns still have potential zero and all real column potentials are nonpositive. Summing the row and column potentials then gives a lower bound on every assignment even when some columns are omitted. Equality with the selected matrix entries is an optimality certificate.

## Cheat card

| Quantity | Meaning |
|---|---|
| u[i], v[j] | Feasible lower-bound potentials |
| a[i][j]-u[i]-v[j] | Reduced cost |
| slack[j] | Minimum reduced cost from current tree to j |
| p[j] | Row currently matched to column j |
| way[j] | Predecessor column for the best slack edge |
| used[j] | Column included in alternating tree |

The dummy column is a search device, not a real assigned resource. Convert the matching to row-to-column order only after processing all rows. The total cost should be computed from the original entries, avoiding confusion with the dummy potential.

### Book shelf

CLRS presents the Hungarian algorithm for maximum-weight perfect matching using feasible vertex labels, equality subgraphs, augmenting trees and label adjustments, with the cubic improvement developed in its exercises and problem section. CP4-2 describes the Kuhn–Munkres formulation in competitive programming, including matrix completion, equality subgraphs, relabeling, augmentation and weighted assignment applications. The lesson converts the maximum labels into a minimum-cost convention and directly implements incremental slack maintenance.

### Checking an optimum

A small instance can be checked by enumerating all distinct column selections. For n rows and m columns there are m!/(m-n)! such assignments, so this is only practical for small sizes. Calculate every candidate's total from the original matrix and retain the minimum or maximum. This independently tests the result without using potentials.

The potential certificate is useful at larger sizes. Check that each row has a valid assigned column, every assigned column is distinct, all reduced costs are nonnegative, and every selected edge has zero reduced cost. For rectangular matrices also ensure unused column potentials are zero and every real column potential is nonpositive. These properties prove that the returned assignment reaches the lower bound. A repeated or invalid column invalidates the assignment regardless of its claimed cost.

A common implementation trap is failing to process zero-slack transitions. If Δ is zero, the current potentials are already sufficient to expose another tight edge. The algorithm still advances to a previously unused column, so progress does not depend on Δ being positive. Test an all-zero matrix to ensure this case terminates and returns distinct columns.

### Before practice

Start with a 1 by 1 matrix including a negative number. Then try repeated equal entries, a rectangular matrix with extra columns, and a matrix where many rows share their cheapest option. For an impossible shape n>m, detect the issue before running the complete assignment algorithm. In the witness task several matchings can attain the same optimum; the checker verifies distinct valid column IDs and their actual total rather than demanding a particular tie-breaking order.

### Bounds and transformations

For costs bounded in absolute value by 10^9 and n≤300, a feasible assignment's total magnitude is at most 3·10^11. Use a signed 64-bit type for the total and also for potential differences. To maximise rewards, negate costs in that range safely and negate the final optimum. A forbidden-pair penalty is not universally safe; it must dominate every legitimate difference in the intended assignment objective. Always check which original edges the chosen mapping uses.

### Practice assignment

#### Task 01: Cheapest covering assignment

Read n m and a complete n by m matrix of signed costs. Assign each row a distinct column and minimise the total.

**Constraints.** 1 ≤ n,m ≤ 300, absolute costs ≤ 10^9.

**Output.** Minimum total cost, or IMPOSSIBLE if n>m.

**Sample input**

```input
3 3
4 1 3
2 0 5
3 2 2

```

**Sample output**

```output
5
```

The optimum may require rerouting an earlier choice.

<details class="spoiler">
<summary>A hint for task 01</summary>

Maintain feasible minimum-cost potentials and incremental slacks.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 1
-7

```

```output
-7
```

```input
2 1
2
3

```

```output
IMPOSSIBLE
```

```input
2 3
1 1 8
1 4 -2

```

```output
-1
```

```input
2 2
0 0
0 0

```

```output
0
```

</details>

<details class="spoiler">
<summary>Task 02: Maximum reward assignment</summary>

Read the same matrix format, interpreting each entry as a reward. Maximise the sum using one distinct column per row.

**Constraints.** Same limits as Task 01.

**Output.** Maximum reward, or IMPOSSIBLE if n>m.

**Sample input**

```input
3 3
4 1 3
2 0 5
3 2 2

```

**Sample output**

```output
11
```

Negating all rewards converts the maximum problem into a minimum problem.

<details class="spoiler">
<summary>A hint for task 02</summary>

Use the same assignment solver on negated entries, then negate its cost.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 1
-7

```

```output
-7
```

```input
2 1
2
3

```

```output
IMPOSSIBLE
```

```input
2 3
1 1 8
1 4 -2

```

```output
12
```

```input
2 2
0 0
0 0

```

```output
0
```

</details>

</details>

<details class="spoiler">
<summary>Task 03: Print an optimal placement</summary>

Read n m and the signed cost matrix. Print both the minimum cost and the chosen column for each row.

**Constraints.** Same limits as Task 01. Column IDs are zero-based.

**Output.** IMPOSSIBLE if n>m. Otherwise the minimum total followed by n distinct column IDs.

**Sample input**

```input
3 3
4 1 3
2 0 5
3 2 2

```

**Sample output**

```output
5 1 0 2
```

The checker accepts any assignment attaining the minimum cost.

<details class="spoiler">
<summary>A hint for task 03</summary>

Invert p[j], the assigned row at column j, to recover a row-to-column mapping.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 1
-7

```

```output
-7 0
```

```input
2 1
2
3

```

```output
IMPOSSIBLE
```

```input
2 3
1 1 8
1 4 -2

```

```output
-1 0 2
```

```input
2 2
0 0
0 0

```

```output
0 0 1
```

</details>

</details>

### Where to return if you get stuck

Return to the alternating-tree update and lower-bound proof.

Return to the maximum-weight conversion and its sign convention.

Return to the predecessor-chain reconstruction and certificate.
