---
id: TR-06.03
title: "Tree knapsack in O(n²) total"
level: L6
hard: true
prereqs: [TR-06.02]
cues: ["tree knapsack in O(n²) total"]
---

> [!story]
> You need the best connected set containing exactly k vertices in a tree. The previous tree-knapsack topic gave the correct child merge, with a conservative O(n k^2) time bound. For n=2,000 and k=2,000 that bound is eight billion size-pair iterations. But most child's tables are much shorter than k. By counting the work across the whole tree, we can obtain an O(n^2) bound for a size-aware merge.

### The picture

> [!picture]
> Imagine combining sets of numbered cards, one branch at a time. When two disjoint groups meet, lay their cards down as the rows and columns of a rectangle. Each row-column cell corresponds to one pair with one card from each side. After merging, neither group will ever meet the other as two separate groups again.
>
> | In the situation | In the method |
> |---|---|
> | Rows | Vertices already represented at the parent |
> | Columns | Vertices of the incoming child subtree |
> | Rectangle area | Upper bound on size-pair transitions |
> | Combine the two groups | Finish one child merge |

![Rectangles of sizes a by b account for distinct unordered vertex pairs across merges.](img/03.svg)

### The idea in plain words

Tree knapsack uses a table indexed by selected size. When combining a current parent table with one child's table, we try a number of vertices taken from the parent part and a number taken from that child.

An overly pessimistic estimate charges k^2 work for every child. But a leaf contributes only a table of size one. A subtree of three vertices cannot offer a four-vertex selection. We should limit the loops to the numbers of vertices actually represented by the tables.

Consider a merge where the old parent part represents a vertices and the incoming child subtree represents b vertices. At most a*b positive size pairs can be tried. The two represented groups are disjoint. After the merge, they will never be separated again.

We can charge each potential transition to a distinct pair of vertices crossing the merge. Each unordered pair of original vertices becomes cross-component at exactly one merge throughout the algorithm. That gives a quadratic total, even though there may be many individual merges.

### A tiny example by hand

Use a tree with edges 0-1,0-2,1-3,1-4,2-5. There are six vertices. Assume first that the budget k is six, so no table needs truncation.

Vertex 1 starts with its own singleton. Merge child 3, another singleton. The represented masses are a=1,b=1, giving a*b=1. Now merge child 4 into a group of size two. This gives 2*1=2.

Vertex 2 merges child 5 into its singleton, giving 1*1=1. When the root processes vertex 1, its own initial singleton meets the completed three-vertex subtree. This gives 1*3=3. Finally the root's group has size four and meets the two-vertex subtree of 2, costing 4*2=8.

| Merge | First mass | Second mass | Pair budget |
|---|---:|---:|---:|
| 1 with 3 | 1 | 1 | 1 |
| {1,3} with 4 | 2 | 1 | 2 |
| 2 with 5 | 1 | 1 | 1 |
| 0 with subtree 1 | 1 | 3 | 3 |
| Root partial with subtree 2 | 4 | 2 | 8 |
| Total | | | 15 |

The total is 15, which equals six choose two. The pair {3,4} belongs to the second merge. The pair {3,5} belongs to the final merge. The pair {0,4} belongs to the merge of the root and subtree 1.

> [!pause] If the root merges subtree 2 before subtree 1, will the sum of rectangle areas change?

The first root merge becomes 1*2=2, and the second becomes 3*3=9. Their sum is still eleven. The rectangles change shape but count exactly the same cross-component vertex pairs.

### The precise version

Use the connected-knapsack state from [[TR-05.03]]. Define dp[u][s] as the greatest weight of a connected set of exactly s vertices in u's subtree containing u. The initial state at u is dp[u][1]=w[u]. Counts beyond the represented vertex mass or budget k are not allocated.

For each child v, let a be the current maximum represented positive count at u and b the maximum count allocated for v. These are at most k and at most the true masses of the two groups.

Create next of length min(k,a+b)+1, filled with NEG. For each positive x<=a, preserve dp[u][x] in next[x] to skip the child. For each y from one through b with x+y<=k, combine feasible states by adding weights and maximising next[x+y].

Replace dp[u] with next and release dp[v]. Record the completed size-k state at each vertex if it exists. Return the best of these states across the tree.

The state semantics are unchanged from the earlier topic. Only the accounting and the implementation's loop limits matter here.

### Why the transition remains correct

Fix a connected selected set that includes u and stays within the part of the subtree processed so far. It either contains no vertex from the new child branch, or contains v and a connected selected piece in that child's subtree. The unique path from any chosen descendant to u requires every intervening vertex.

In the first case its weight is captured by the old state. In the second, the two selected pieces are disjoint. Their size counts x and y sum to the total, and the edge u-v connects them. Combining the best pieces of those same sizes yields a valid connected set with at least as much weight.

Every candidate transition builds a feasible connected set for its size, and every feasible set is captured by one candidate. Consequently the new row is exact. Processing children before parents establishes all completed rows.

Any nonempty connected set has a unique highest vertex in the rooted tree, so taking all completed size-k states covers every possible global solution.

### Why the total number of size pairs is quadratic

> [!picture]
> Think of every merge as joining two disjoint teams of workers. Cross-team introductions happen once when the teams join. Later they are members of the same team, so they are never introduced as a cross-team pair again.
>
> | Team action | Complexity interpretation |
> |---|---|
> | Joining groups of masses A and B | A*B cross-group vertex pairs |
> | Trying x and y size indices | At most A*B attempts |
> | Later merges with other groups | No repeated pair from the joined group |

Use capital A and B for the actual numbers of original vertices represented by the merging parts. Use lowercase a and b for the table size limits. Since a<=A and b<=B, the number of positive size-pair attempts is at most a*b<=A*B.

Every original vertex begins as its own group. Every parent-child merge joins two disjoint groups, never splitting them. For a fixed unordered pair of original vertices, there is exactly one first merge after which they belong to the same group. This pair contributes exactly once to the sum of A*B over all merges.

The tree ends with a single group containing every original vertex, so every unordered pair is counted. Therefore the sum of A*B is n(n-1)/2.

The skip transitions cost O(a) per merge, and filling next costs O(a+b). Both are bounded by O(A*B) because A and B are positive integers, with A+B<=2AB. Releasing the consumed row likewise costs at most its length. Thus all merge work totals O(n^2), including row initialisation and skip handling. The remaining per-vertex work and traversal cost O(n).

> [!pause] What if a child offers only one feasible size but its subtree contains a hundred vertices?
> Does the proof still work?

Yes. The table loops cannot exceed that child's true mass. Infeasible states can only reduce the number of useful transitions. The upper bound remains valid.

### What it costs

The quadratic bound is useful when n is moderate and k may be large. For n=2,000 there are fewer than two million unordered vertex pairs, so the accounted positive size-pair loop work is manageable. The other linear-in-table costs add constant multiples of that bound.

For small k, the earlier O(nk^2) bound may be smaller. Both analyses hold for the same code, so we can use their minimum as a conservative estimate. Do not apply the quadratic argument to a variant whose table indices represent a resource budget larger than the number of original vertices. An arbitrary weight capacity can exceed subtree size, invalidating the pair charge.

At any moment, retained DP rows represent disjoint groups of vertices. Each row stores at most its group mass plus a zero index. The sum of these row lengths is O(n) while the groups are disjoint. During a merge, next temporarily coexists with the two input rows but is at most the sum of their positive lengths plus one. Freeing consumed rows immediately keeps the total DP storage O(n), including that temporary allocation. Retaining every completed subtree row would instead admit quadratic storage on a chain.

Values use long long. NEG is below all feasible sums for the stated constraints. The code tests impossible states before addition.

### C++20 code

{{code: TR-06/merging.hpp region=knapsack}}

The loop uses actual vector sizes as a and b. Each child table has already been completed. The fresh row stops at min(k,a+b), and the inner condition ensures x+y<=k. The previous row is not modified until every transition from it has been considered.

The line that releases dp[v] happens after the child's best answer has been saved and all possible combinations with the parent have been made. The next vector is destroyed after swapping, so the old row does not remain allocated.

{{code: TR-06/merging.hpp region=traversal}}

The reverse entry order supplies child-before-parent processing. Unlike a sorting-based small-to-large merge of maps, this knapsack operation needs to try pairs of sizes. Retaining the bigger map or table alone does not remove that Cartesian product. The pair accounting is the appropriate explanation of its cost.

### Example problem E1

A mountain trail restoration programme chooses exactly k connected checkpoints. Each has a signed benefit. There are up to 2,000 checkpoints. A direct implementation preallocating k+1 cells for every vertex and running k squared loops per edge risks doing work on thousands of impossible sizes.

Use the size-limited method. On a star of n vertices, each leaf table has one positive size, so the root merges one size at a time. With a budget equal to n, the root's old table lengths grow from one to n-1. The total number of size-pair iterations is 1+2+...+(n-1), exactly n(n-1)/2.

On a chain, each parent initially offers one size, and its single child may offer almost n sizes. The merge rectangle now has one row and many columns, but the sum across all edges is again n(n-1)/2 when there is no cap.

On a balanced tree, rectangles have more varied shapes. The same pair argument covers them without estimating the height or branching factor.

Try scores [4,-2,6,3,5,-1] on the earlier six-vertex tree with k=3. The best size-three selection is {0,2,5}, value nine. The code caps rows at three, so transitions needing four or more selected vertices are never tried.

If k=6, the only feasible selection includes all six vertices and its total is fifteen. A negative-benefit vertex cannot be removed because the budget is exact. If k=1, the best selection is the single vertex of weight six. These boundary cases help confirm that the row limits have not changed the state meaning.



### Where the picture breaks

The rectangle argument relies on each positive table index counting a number of vertices, at most the mass of its group. If indices instead represent a large arbitrary weight capacity, there can be far more indices than original vertices, so the unordered-pair accounting no longer justifies O(n^2).

### Mistakes and misconceptions

> [!watch] A row of length `k + 1` for each leaf
> 100,000 leaves with `k = 5,000` give 5 · 10^8 entries, although each leaf knows only the sizes 0 and 1. The length of a row is the size of the subtree plus 1, and never more than `k + 1`.

> [!watch] Always looping up to `k`
> In a star with 100,000 leaves and `k = 1,000`, each merge would take 10^6 steps, 10^11 in all. The leaf has two entries, so 2,000 are enough. Loop up to the real lengths of both rows.

> [!watch] Not counting the filling of new rows
> Each merge creates a row with 5,001 entries filled with "impossible", even if both parts have 3 vertices. With 100,000 merges that is 5 · 10^8 steps for nothing. Give the new row only the length it needs.

> [!watch] Applying the proof to arbitrary capacity
> One vertex can carry weight 10^9 yet the table can have many capacity indices. The vertex pair charge does not apply.

> [!watch] Reading states that are already overwritten
> If you write the merged values into the same row, `row[2]` may already contain this child, and is used again for `row[4]`. The child is chosen twice. Write into a new row, and swap at the end.

> [!watch] Keeping the rows of all vertices
> On a chain, the rows have the lengths 1, 2, 3, …: for 20,000 vertices 2 · 10^8 entries. After merging nobody needs the child's row. Release it with `swap` or `move`.

> [!watch] Computing with "impossible"
> A subtree of 2 vertices has no choice of size 3, marked with `-10^18`. If you add 50, the result is no longer equal to the marker and passes as a real value. Skip impossible states before you add.

### Check yourself

How many cross-group pairs are in a merge of masses 3 and 4?

<details class="answer">
<summary>Multiply the two group sizes.</summary>

Twelve: each of the 3 with each of the 4.

</details>

How many unordered pairs exist for n=6?

<details class="answer">
<summary>Use n(n-1)/2.</summary>

Fifteen, `6 · 5 / 2`.

</details>

Why is each pair charged only once?

<details class="answer">
<summary>Look at the first merge joining the two vertices.</summary>

After the merge both vertices are in the same group, and groups never split. So the pair cannot meet at another merge.

</details>

What if k cuts the table below its actual group mass?

<details class="answer">
<summary>Compare a with A.</summary>

The upper bound still holds because fewer size pairs are attempted.

</details>

What is the exact answer for k=n?

<details class="answer">
<summary>Every vertex is forced.</summary>

The sum of all weights. With `k = n` there is only one choice, all vertices, so it is a good test for the merging.

</details>

Why do skip transitions fit the same accounting?

<details class="answer">
<summary>B is at least one.</summary>

A <= AB, so the extra old-row work is bounded.

</details>

Why can active storage be linear?

<details class="answer">
<summary>Think about disjoint groups.</summary>

Retained table lengths are bounded by the total mass of disjoint represented vertex groups; only a temporary merge row duplicates storage.

</details>

### Change one thing

Use the earlier six-vertex tree but cap k at two. The final root merges have fewer attempted combinations than their rectangle bounds. The best connected pair is {0,2}, giving score ten. The bound of fifteen potential cross-vertex pairs still holds.

### Variants and extensions

For a simple cardinality-knapsack count, the same mass-accounting argument applies to pair transitions. With several states per size, multiply the work by the number of state combinations. If a transition also loops over values unrelated to subtree size, account for that extra factor separately.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: TR-06/03.trace.md}}

### Quick recap

Limit tables and loops to represented vertex counts and k. Charge a merge's possible size pairs to cross-group original vertex pairs. Every unordered vertex pair meets in exactly one merge, yielding an O(n^2) total bound.
