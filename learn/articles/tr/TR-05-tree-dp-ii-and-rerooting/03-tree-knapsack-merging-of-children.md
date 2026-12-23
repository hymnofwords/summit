---
id: TR-05.03
title: "Tree knapsack merging of children"
level: L5
hard: false
prereqs: [TR-05.02]
cues: ["tree knapsack merging of children"]
---

> [!story]
> A rescue team can repair exactly k junctions in a tree-shaped network. The repaired junctions must form one connected region, and each has a signed benefit. Choosing the k largest benefits may leave the region disconnected. Trying every subset is too expensive even for fifty vertices. A tree offers a useful way to combine smaller connected regions, provided we know how many vertices each region uses.

### The picture

> [!picture]
> Imagine a workshop assembling a connected model from branches. Each branch supplies options for making a piece attached to its top connector. A piece that attaches to a parent must include the connector at the child's root. The workshop has exactly k slots. It compares combinations of branch pieces by how many slots they use and their total benefit.
>
> | In the situation | In the method |
> |---|---|
> | Attached branch piece | Connected selected set containing child root |
> | Slots used | Number of selected vertices |
> | Benefit | DP value |
> | Attach a piece or skip it | Merge one child knapsack |

![Two child tables combine at a shared parent with an exact vertex budget.](img/03.svg)

### The idea in plain words

Root the tree at any vertex. Consider a connected selection inside the subtree of u that contains u. Its intersection with a child's subtree has a special property. Either that intersection is empty, or it is connected and contains the child itself.

Why must the child be present? Any selected vertex below the child can reach u only through that child. Leaving out the child would break connectivity.

This suggests a table for each vertex. For each possible number of selected vertices, keep the best benefit of a connected selection that contains that vertex and stays inside its subtree. Use an impossible marker for counts that cannot be achieved.

Start with the current vertex alone. Then process one child at a time. Either take nothing from that child, or take a feasible connected piece containing it. Try every combination of sizes that fits within the budget k.

The full connected region might not contain the original bookkeeping root. However, it must contain its highest selected vertex relative to that root. Taking the best k-entry over all vertex tables handles that possibility.

### A tiny example by hand

Use edges 0-1,0-2,1-3,1-4,2-5. Benefits in vertex order are 4,-2,6,3,5,-1. We must select exactly three vertices.

A leaf table has one feasible entry. Vertex 3 has dp[3][1]=3. Vertex 4 has 5, and vertex 5 has -1. A zero-sized selection is impossible for our stated dp because it must contain its root. Skipping a complete child is allowed separately.

Start vertex 1's table with one selected vertex of benefit -2. Merge child 3. Keeping 1 alone gives -2, and selecting both gives -2+3=1. Now merge child 4. Keeping one selected gives -2. To select two, either keep the previous two with benefit 1 or take vertex 1 and vertex 4 with benefit 3. Choose 3. Selecting all three gives 1+5=6.

Vertex 2 has one selected benefit 6. Adding child 5 gives two selected benefit 5.

| Vertex | k=1 | k=2 | k=3 |
|---|---:|---:|---:|
| 3 | 3 | impossible | impossible |
| 4 | 5 | impossible | impossible |
| 5 | -1 | impossible | impossible |
| 1 | -2 | 3 | 6 |
| 2 | 6 | 5 | impossible |

At 0, start with benefit 4. After merging child 1, the table is 4,2,7 for sizes one, two and three. The entry for size three uses vertices 0,1,4 and sums to seven.

Next merge child 2. Size one remains 4. Size two can use the old root with child 2 for ten. Size three has three possible forms. Take no vertices from child 2, giving seven. Take one from that child and two from the previous table, giving 2+6=8. Take two from that child and one from the previous table, giving 4+5=9. The best is nine.

| Stage at 0 | One vertex | Two vertices | Three vertices |
|---|---:|---:|---:|
| Root only | 4 | impossible | impossible |
| After child 1 | 4 | 2 | 7 |
| After child 2 | 4 | 10 | 9 |

The maximum over all size-three tables is nine, achieved by vertices 0,2,5.

> [!pause] Why is the set {0,2,4} with benefit 15 invalid?

The route from 4 to 0 passes through vertex 1. Since vertex 1 is missing, the selected vertices are disconnected.

### The precise version

For fixed k>=1, define dp[u][s] for 1<=s<=k as the maximum weight of a connected set of exactly s vertices in u's subtree that includes u. Entries outside feasible size bounds are omitted or marked impossible.

When u begins, its only feasible entry is dp[u][1]=w[u]. For each child v, create a fresh table next, filled with an impossible sentinel. For each feasible size x in the current table, preserve next[x] by skipping v. For each feasible size y from one through the child's table size, if x+y<=k, update next[x+y] with the maximum between its present value and dp[u][x]+dp[v][y].

Replace the current table with next after finishing that child. Process every child once. Then record dp[u][k] if that entry exists. The final answer is the maximum of these k-entries across all vertices.

The code limits each table to the lesser of k and the number of vertices represented so far. It discards a child's table once its parent has consumed it. The table of an impossible count uses NEG, a long long value far below any feasible sum. Never add NEG to another number.

### Why it works

Consider the table after processing some children. Its feasible entries represent precisely connected selections that contain u and use vertices only in u and those child subtrees.

Initially, choosing u alone is the only possibility. Suppose the table is correct before merging a new child v. Take any valid selection after that merge. Its intersection with the subtree of v is either empty or contains v. The intersection must itself be connected because the unique path between any two selected vertices in that subtree stays inside it and must be selected.

In the empty case, the selection is already represented in an old entry. In the nonempty case, let y be the size of that intersection and x the size of the remaining selection. The remaining selection contains u and meets the previous table's definition. Its weight is at most dp[u][x], and the child's piece is at most dp[v][y].

Conversely, combining any two feasible pieces from these tables gives a connected selection. They occupy disjoint vertex sets and include the endpoints u and v of the connecting edge. Their sizes and weights add. Every merge candidate is therefore feasible, and every feasible selection is covered by a candidate. Taking maxima yields the exact optimum for every size.

By induction over children, the completed dp[u] is correct. By induction in reverse rooted order, every child's table is correct before being used.

Finally, any connected selected set has exactly one highest vertex relative to the root. If there were two distinct highest vertices at equal depth, their path would contain a shallower common ancestor, which the set must include. All selected vertices are descendants of the highest one. Their set therefore appears in its DP table. Maximising all size-k entries yields the global optimum.

### What it costs

There are n-1 child merges. In a conservative bound, each merge tries up to k old sizes and k child sizes, so the time is O(n k^2). In practice limiting both loops to actual represented vertex counts avoids many unnecessary checks. This is important for leaves and small subtrees.

For n=800 and k=40 the conservative bound is roughly 1.28 million size pairs, which is comfortable in ordinary contests. For n=200,000 and k=1,000 it becomes 200 billion, so this bound cannot justify that case. Sharper tree knapsack analyses or another problem-specific method may be required.

Storing every table would take O(nk) memory. The implementation frees each child table after merging, reducing retained memory. O(nk) remains a safe upper bound, including temporary next rows. Do not assume the temporary allocation costs nothing.

If weights have absolute value at most one billion, a feasible sum for k<=800 has absolute value at most 800 billion. Our sentinel is below all such sums and remains distinct from valid negative optima. Use long long for sums and maintain the impossible checks.

### C++20 code

{{code: TR-05/tree_dp.hpp region=knapsack}}

The outer loop visits vertices in reverse rooted order. At each u, the pair of initial entries represents an impossible zero count and the current vertex of weight w[u]. For each child, a and b are the largest represented sizes in the old and child tables.

The fresh next row is capped at k. Every feasible old count x can survive unchanged if we skip the new child. Otherwise the inner loop tries feasible positive y values with x+y at most k. It tests both states for impossibility before addition.

Once the child's merge is finished, swapping next into dp[u] preserves the new table and frees the old one when next goes out of scope. Swapping dp[v] with an empty vector releases its storage. The child's global candidate has already been recorded, so its table is no longer needed.

{{code: TR-05/tree_dp.hpp region=rooted}}

The table depends on the direction of child edges. Rooted identifies the parent of every vertex, and the test t.parent[v]==u identifies precisely the children to merge.

### Example problem E1

A museum has corridors forming a tree. It wants to open exactly k rooms that are accessible to each other without passing through closed rooms. A signed score reflects revenue minus staffing cost for each room. It may open any connected group.

Suppose the four-room chain has weights -100,7,8,-1 and k=2. Root at the room with weight -100. The table at the deepest leaf has one feasible state -1. The room of weight 8 can combine with it to get 7 for size two. The room with weight 7 can combine with the room of weight 8 for fifteen. The table at the original root gives -93 for size two. The global maximum is fifteen.

A program that returns only dp[root][k] would report -93, missing the best selection because it did not include the arbitrary root. This example is a useful targeted test when the problem does not require selecting the root.

Now change all scores to negative values. The requirement still demands exactly k opened rooms. With a three-room chain of weights -3,-2,-1 and k=2, the best sum is -3 from the last two rooms. Starting an optimum at zero would give a false positive result. Initialise it to NEG.

A different statement may permit opening at most k rooms and allow the empty selection. Then take the maximum over all feasible positive sizes up to k, also considering value zero for the empty group. The state definition changes only in the final choice.

### Why the new row matters

Within a merge, each child subtree must be selected at most once. If you update an old table in ascending size order in place, a state you just created using a child could be reused with that same child again.

For instance, let a parent have benefit 1 and a single leaf of benefit 5. If you form size two with value 6 and then reuse that new entry to form size three by adding the same leaf, you get an impossible value 11. A fresh next row makes the old states immutable throughout the merge. The allowed choices are exactly those of a single child.



### Where the picture breaks

The model pieces connect at one top connector because every child subtree attaches through a unique edge. If the graph has cycles, an optimal selected set may connect parts of two branches through another route. The DP decomposition needs a true tree.

### Mistakes and misconceptions

> [!watch] Selecting largest weights independently
> On chain 5,-100,6 with k=2, taking endpoints gives 11 but is disconnected. Only adjacent pairs are valid.

> [!watch] Filling the table with 0
> Vertex 5 has the value -1. "Choose exactly one" must give -1. If the size 2, which does not exist, holds 0, it looks better than every real choice with negative values. Mark impossible sizes with a very small number.

> [!watch] Forgetting to leave a child out
> A root with two leaves, exactly 2 vertices wanted. If each child must give at least one, only size 3 arises, and size 2 seems impossible. The old values of the row must be carried over: they stand for "nothing from this child".

> [!watch] Overwriting the row while reading it
> The leaf with the value 5 is added: size 2 becomes 9. A moment later size 3 reads the new value for size 2 and adds the same leaf once more. Write into a new row, or go from large sizes to small ones.

> [!watch] Returning only the table of the root
> The best group of three may lie deep in one branch and not contain the root at all. `dp[0][3]` knows only groups **with** vertex 0. Take the maximum of `dp[u][3]` over all vertices.

> [!watch] Computing with the marker
> `NEG + 6` is a little larger than `NEG`. If a later test asks `== NEG`, the impossible state passes as possible. Skip an entry if one of the two parts is impossible.

> [!watch] Confusing exact and at-most budgets
> With weights -1,-2 and k=2, an exact selection has value -3. Do not return zero.

### Check yourself

What states are feasible for a leaf?

<details class="answer">
<summary>It must include itself.</summary>

Only size one, with the leaf's weight.

</details>

Why must a chosen child's piece include the child?

<details class="answer">
<summary>Use the unique path to the parent.</summary>

Without the child, vertices in that branch cannot connect to u.

</details>

Can skipping a child be represented by y=0?

<details class="answer">
<summary>Separate from the connected-child definition.</summary>

Yes, as a special skip transition of weight zero.

</details>

How do you solve a version requiring root 0 to be selected?

<details class="answer">
<summary>Look at the global choice.</summary>

Then only `dp[0][k]` counts, since this table contains vertex 0 by definition.

</details>

For k=1, what does the algorithm choose?

<details class="answer">
<summary>Every singleton is connected.</summary>

The largest weight of a single vertex. A connected choice of size 1 is just one vertex, and the answer is taken over all vertices as the top.

</details>

How do you prevent a child from being added twice?

<details class="answer">
<summary>Review table ownership.</summary>

Read the values from the old row during the whole merge, and write into a new one. If you write into the same row, a later size reads a value that already contains this child.

</details>

### Change one thing

Change the example's vertex 5 weight from -1 to 9. The size-two state of vertex 2 becomes 15. Selecting vertices 0,2,5 now gives 19, still connected, and the root's size-three answer becomes 19.

### Variants and extensions

Tree knapsack can count selections instead of maximising a score. Replace maximum by addition and combine counts by multiplication, working modulo the requested modulus. The same connectivity decomposition applies, but identities and impossible states become zero counts. A budget of weights rather than number of vertices requires indexing by cost and handling zero-cost items carefully.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: TR-05/03.trace.md}}

### Quick recap

Keep a table for connected choices containing each subtree root. Merge each child once, preserving the possibility of skipping it. Distinguish impossible counts from negative benefits, and choose the best completed size-k state across all possible highest selected vertices.
