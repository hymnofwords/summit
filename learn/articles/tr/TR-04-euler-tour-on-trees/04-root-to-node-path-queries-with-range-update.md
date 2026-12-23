---
id: TR-04.04
title: "Root-to-node path queries with range-update tricks"
level: L5
hard: false
prereqs: [TR-04.03]
cues: ["root-to-node path queries with range-update tricks"]
---

> [!story]
> An electricity distribution tree has a toll at each junction. A technician wants the total toll along the unique route from the central station to a junction. The toll at a junction may change. Following parent links works on a short route, but a long chain with many queries is too costly. We already know how to turn subtrees into contiguous ranges. Can a path question use that fact?

### The picture

> [!picture]
> Imagine trains that start at one station and branch along a tree-shaped network. Each journey pays a fee at every station it visits. When one station raises its fee, every destination below it has its journey cost raised by the same amount. Write the destinations in entry order. The affected destinations form a single block in the ledger.
>
> | In the situation | In the method |
> |---|---|
> | Fee at station u | value[u] |
> | Cost to destination v | Root-to-v path sum |
> | Destinations passing through u | Subtree of u |
> | Raise all those costs | Add delta to one range |

![A path cost update at vertex 1 affects destinations 1,3,4 exactly.](img/04.svg)

### The idea in plain words

Think about which answers change after an update. If a vertex u changes by delta, a root-to-v sum changes by delta precisely when the path to v contains u. In a rooted tree, that happens exactly when v belongs to the subtree of u.

The affected answers therefore occupy one contiguous interval of entry positions. A node assignment becomes a range addition to an array of path sums. A path query becomes reading one position of that array.

A BIT can support range additions and single-position queries through a difference array. This reverses the roles from the previous lesson. There we added at one position and read a range sum. Here we add to a range and read one position.

### A tiny example by hand

Use the same tree and values as before. Vertex 0 has value 8, vertex 1 has -2, vertex 2 has 5, vertex 3 has 6, vertex 4 has 3, vertex 5 has -4 and vertex 6 has 7.

The path to vertex 3 is 0,1,3. Its total is 8 - 2 + 6 = 12. The path to vertex 6 is 0,2,5,6. Its total is 8 + 5 - 4 + 7 = 16.

| Entry index | 0 | 1 | 2 | 3 | 4 | 5 | 6 |
|---|---:|---:|---:|---:|---:|---:|---:|
| Vertex | 0 | 1 | 3 | 4 | 2 | 5 | 6 |
| Path sum S | 8 | 6 | 12 | 9 | 13 | 9 | 16 |
| Difference D | 8 | -2 | 6 | -3 | 4 | -4 | 7 |

Here D[0] is S[0]. For subsequent indices, D[i] is S[i] minus S[i-1]. Adding the differences through index i reconstructs S[i], since intermediate terms cancel.

Now replace the value at vertex 1 from -2 to 4. The difference is +6. Its descendants occupy [1,4), so the new path sums are 8,12,18,15,13,9,16. Only two differences need change. D[1] increases from -2 to 4, and D[4] decreases from 4 to -2. All the interior differences stay identical.

| Entry index | 0 | 1 | 2 | 3 | 4 | 5 | 6 |
|---|---:|---:|---:|---:|---:|---:|---:|
| New S | 8 | 12 | 18 | 15 | 13 | 9 | 16 |
| New D | 8 | 4 | 6 | -3 | -2 | -4 | 7 |

> [!pause] Why must the subtraction be placed at index 4 even though that index is outside the affected subtree?

Index 4 is the first destination whose path avoids vertex 1. The extra six should stop contributing there. A prefix through index 4 picks up both +6 and -6, so its total stays unchanged.

### The precise version

Let S[tin[v]] be the sum of values on the path from the root to v, including both endpoints. Define D[0] = S[0] and D[i] = S[i] - S[i-1] for i > 0.

A range addition of delta on [l,r) modifies D[l] by +delta and, if r < n, D[r] by -delta. Reconstruct S[i] as the prefix sum of the first i+1 differences.

We store D in the BIT. For an update to u, compute delta from the new and old values. Add delta at tin[u] and subtract delta at tout[u]. If tout[u] equals n, there is no position there in D, so the cancellation can be omitted. The BIT add routine from the previous lesson already performs no write when its external starting position is n.

To initialise the path values, begin with a zero BIT. Treat each vertex's initial value as a range addition on its subtree. After all n contributions, every destination's reconstructed value equals the sum of its ancestors' values.

This initialisation is equivalent to constructing S through DFS and then calculating differences. The contribution method is especially useful because it uses the same range update as a later assignment.

### Why it works

Take two arbitrary vertices u and v. The path from the root to v contains u if and only if u is an ancestor of v, counting a vertex as its own ancestor. The subtree definition therefore identifies exactly the path sums affected by a change at u.

From the entry-order proof, the entry indices of those affected destinations form [tin[u],tout[u]). We only need to show that modifying two differences adds the correct amount to that range.

There are three possibilities for a query index i. If i < l, neither modified difference belongs to D[0] through D[i]. The reconstructed answer changes by zero. If l <= i < r, the prefix includes the addition at l but excludes the subtraction at r. The answer increases by delta. If r <= i, the prefix contains both changes and their sum is zero. When r equals n, the last case never occurs, so there is no need to store D[n].

The BIT maintains sums of differences exactly, including negative ones. Thus the two point additions change every path sum by the required amount and preserve the others.

For initialisation, each vertex contributes its value to precisely its descendants. Fix any destination v. Among all n contributions, those that affect its position are exactly the contributions from its ancestors. Their sum equals the desired path sum. This establishes the invariant before any input operation.

An assignment contributes the difference in the value of one vertex. The same argument shows that the correct path-sum invariant survives every assignment. A point query therefore returns the current path sum.

### What it costs

Every assignment performs at most two BIT additions. A path query takes one BIT prefix. Each takes O(log n) time. Building by applying each initial contribution takes O(n log n) time, and the traversal and arrays require O(n) memory.

The path may contain n vertices. With individual absolute values at most one billion and n at most 200,000, a path sum can reach 200 trillion. Differences and BIT subtotals can represent differences between two such path sums, and intermediate updates also need 64-bit storage. The long long type has more than enough range for these constraints.

Observe that even an update to the root takes logarithmic work. The changed range is [0,n), so only the first difference changes. Every path sum then includes that changed number.

### C++20 code

{{code: TR-04/tree.hpp region=bit}}

The same BIT implementation can sum values or differences. Its meaning comes from what you put into it. Its prefix(r) adds the first r entries. To reconstruct a difference array cell at index i, call prefix(i+1).

{{code: TR-04/tree.hpp region=paths}}

The change method represents a contribution to the subtree interval. It uses the same entry and exit values as before. When it calls b.add(tout[u], -delta), the exit may equal n. The public index is incremented in add, and the strict bound check prevents any write.

The constructor copies the original vertex values to support future assignments and applies every initial contribution. The assign method computes a difference before overwriting the stored value. Query translates the destination into its entry position and asks for one more than that position in the prefix interface.

If both subtree sums and root path sums are required in the same problem, instantiate two structures. Call assign on each whenever a vertex changes. Their BIT contents have different meanings even though they share a Tour.

### Example problem E1

A company manages a set of regional offices, with headquarters as the root. A message sent to an office incurs a processing cost at each office along the route. Costs can be revised, and many customers ask for the cost of a message to a specified office.

Our example begins with a cost of 16 to vertex 6. Assign vertex 2 to 1 instead of 5. Its difference is -4 and its interval is [4,7), so the costs of 2,5,6 all fall by four. Vertex 6 now costs 12. Vertex 3 remains at 12 because it is in the other branch.

Next assign the root to 10 instead of 8. All costs rise by two, giving 14 for vertex 6 and 14 for vertex 3. Assign vertex 6 to -3 instead of 7. Its difference is -10, and only the path ending at 6 changes. Its new total is 4, which agrees with the direct calculation 10+1-4-3.

This test includes a branch update, a root update and a leaf update. Each one makes a different-sized interval of destinations change, but the code executes the same constant number of BIT operations.

### When a path has two arbitrary endpoints

Suppose a later task asks for the sum along the path from a to b, rather than giving the root as one endpoint. Let c be their lowest common ancestor. If P(v) is the root-to-v sum including both endpoints, the answer is P(a)+P(b)-2P(c)+value[c].

The first two sums count every shared ancestor of a and b twice. Subtracting twice P(c) removes all these shared ancestors, including c itself. Adding value[c] restores the one occurrence required on the path.

This technique combines the root path structure with an LCA method from [[TR-03.01]]. For a genuinely arbitrary path minimum or a path assignment, this cancellation formula is unavailable. Heavy-light decomposition is one of the structures that supports broader path operations.



### Where the picture breaks

The railway model assumes a fixed tree and additive station fees. If travel routes can take cycles or choose cheaper alternatives, descendants need not correspond to all routes using a station. The single interval update depends on the unique root path.

### Mistakes and misconceptions

> [!watch] Updating only the changed node's path sum
> On chain 0-1-2, changing 1 affects paths to both 1 and 2. Add over its subtree.

> [!watch] Using the tree for subtree sums
> You ask it for the prefix up to vertex 5 and expect the path 0–2–5. But the prefix contains 1, 3 and 4 as well, a different branch. For path sums the tree must store **changes**: `+x` at the entry, `−x` at the exit.

> [!watch] Cancelling at tout-1
> For a leaf [2,3), adding and subtracting at 2 cancels the entire update. Cancel at 3.

> [!watch] Asking one place too early
> The path sum of `u` is the prefix up to and **including** its own position. For the root this position is 0, and `prefix(0)` returns 0 instead of 8. Ask `prefix(tin[u] + 1)`.

> [!watch] Forgetting negative cancellation
> Adding +6 at l and +6 at r makes later destinations increase by twelve. Subtract at r.

> [!watch] Writing behind the end
> For a change at the root the exit position is `n`. `diff[n]` does not exist in an array with `n` places. In the Fenwick tree the loop ends there by itself; in a plain array you need `n + 1` places.

> [!watch] Losing the meeting vertex
> For the path from `a` to `a` the formula `P(a) + P(a) − 2P(a)` gives 0, but the vertex itself has the value 8. The meeting vertex was subtracted twice and added twice through both paths. Add `value[c]` once.

### Check yourself

Which destinations change after updating a leaf?

<details class="answer">
<summary>Its subtree has size one.</summary>

Only the leaf itself, since nothing lies below it.

</details>

Which destinations change after updating the root?

<details class="answer">
<summary>Every path begins there.</summary>

All of them: every path from the root contains the root.

</details>

What difference updates add 5 on [2,5)?

<details class="answer">
<summary>Start and stop markers.</summary>

D[2]+=5 and D[5]-=5 if index 5 exists.

</details>

What does a prefix through index 5 see?

<details class="answer">
<summary>Both markers.</summary>

Zero: the added value and its cancellation both lie before this place.

</details>

How can S be built without computing each root path separately?

<details class="answer">
<summary>Think about contributions.</summary>

Each vertex contributes its value over its subtree. Add all these ranges.

</details>

Why is a path query a prefix of length tin+1?

<details class="answer">
<summary>The difference at tin belongs to that position.</summary>

The value of `u` is the sum of the changes at positions 0 to `tin[u]`. Those are `tin[u] + 1` positions, and the last one is the change at `u` itself.

</details>

### Change one thing

Change vertex 0 from 8 to -2 in the initial example. The delta is -10 and its range is [0,7). All path sums fall by ten, so vertex 6 now has sum 6 and vertex 0 has sum -2. No right cancellation is needed.

### Variants and extensions

An alternative initialisation visits the traversal order and calculates the path sum of each vertex from its parent's sum plus its own value. Parents appear before children. Store adjacent differences of the resulting array in the BIT. Root path XOR can also use cancellation with XOR operations, while minimum and maximum need different structures.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: TR-04/04.trace.md}}

### Quick recap

A node's value contributes to every root path ending in its subtree. Represent path sums as differences, add delta at the entry and cancel at the exclusive exit. Recover each requested path sum with one BIT prefix.
