---
id: TR-07.06
title: "HLD vs binary lifting vs Euler tour"
level: L6
hard: true
prereqs: [TR-07.05]
cues: ["HLD vs binary lifting vs Euler tour"]
---

> [!story]
> A contest problem has a rooted tree and 200,000 operations. Before writing a heavy-light decomposition, ask what those operations actually require. A kth-ancestor query, a subtree sum and a range addition along an arbitrary path all use different aspects of the tree. HLD is powerful, but a smaller structure can often solve the exact problem with less code and faster queries.

### The picture

> [!picture]
> Imagine three tools for reading a hierarchy. A chain of jump pointers skips ancestors in powers of two. A preorder ledger groups entire departments into intervals. A heavy-first ledger groups both subtrees and sections of selected chains. Which tool fits depends on whether the request is about ancestry, a subtree or an arbitrary route.
>
> | In the situation | In the method |
> |---|---|
> | Jump pointers | Binary lifting |
> | Department interval ledger | Ordinary Euler preorder |
> | Department and route ledger | Heavy-light decomposition |
> | Request type | Required update and query algebra |

![A decision guide compares static distances, ancestors, subtree sums and arbitrary dynamic path operations.](img/06.svg)

### The idea in plain words

Start by identifying the exact vertex or edge set involved in each operation. A subtree contains one vertex and all its descendants. A root path runs from the root to a vertex. An arbitrary path connects two vertices whose lowest common ancestor may lie elsewhere.

Then decide how the data changes. Static values permit preprocessing such as prefix sums and ancestor tables. Point assignments modify one value. Path additions modify every value along a route. Some aggregate operations can cancel a shared prefix, while others cannot.

Binary lifting stores ancestors at powers-of-two distances. It is convenient when we need to jump upwards, find LCA or combine static information along ancestor chains.

Ordinary entry-order flattening groups subtrees into consecutive intervals. It can also handle root path sums under point value changes by using a difference structure that applies a contribution to all descendants.

Heavy-light decomposition groups arbitrary paths into logarithmically many intervals. It is especially useful when the operation is hard to express as a difference of root-path quantities, or when updates themselves apply to arbitrary paths.

### A tiny example by hand

Use the eight-vertex tree. Root paths to vertex 4 and vertex 7 are 0-1-4 and 0-2-6-7. Their LCA is 0.

Initial values in label order are 4,-2,6,3,5,-1,8,2. The root path sum P(4) is 4-2+5=7. P(7) is 4+6+8+2=20. P(0)=4.

Because the aggregate is sum, the arbitrary path sum can be recovered by P(4)+P(7)-2*P(0)+value[0]=7+20-8+4=23. This removes the shared root prefix twice, then restores the LCA value once.

If the only update changes the value of a single vertex, the root path sums can be maintained through subtree range additions and point queries. With a binary lifting LCA table, we can answer arbitrary path sums with O(log n) query time and O(log n) point changes. HLD is available but would usually add a logarithmic factor to these operations.

Now suppose the task asks for the minimum value on path 4 to 7. The answer is -2. You cannot reconstruct a path minimum by subtracting shared root minima. Taking the minimum of two root paths may include a vertex above their LCA that is outside the desired path.

Finally suppose the update adds three to every vertex on route 4 to 7. This changes six direct vertex values in one operation. A simple root-path contribution structure designed for point vertex changes would need multiple additions. HLD can perform this path update by handling three chain intervals.

> [!pause]
> In which of these situations does one ordinary subtree interval directly describe the requested vertex set?

For a subtree operation. A root path or arbitrary path need not be a single interval in an ordinary entry-order array.

### The precise version

Here are the main approaches and their assumptions.

| Required operation | Suitable structure | Typical query cost |
|---|---|---|
| kth ancestor | Binary lifting | O(log n) |
| Static LCA and unit distances | Binary lifting or LCA Euler walk with RMQ | O(log n) or O(1) for suitable static RMQ |
| Static subtree sum | Preorder plus prefixes | O(1) |
| Point assignment, subtree sum | Preorder plus sum BIT | O(log n) |
| Point assignment, arbitrary path sum | Root-path differences plus LCA | O(log n) |
| Static path maximum | Binary lifting with maximum aggregates | O(log n) |
| Point assignment, arbitrary path maximum | HLD plus segment tree | O(log^2 n) |
| Arbitrary path add and sum | HLD plus lazy range tree | O(log^2 n) |
| Mixed path and subtree range operations | HLD shared range tree | O(log^2 n) path, O(log n) subtree |

The binary lifting preprocessing usually costs O(n log n) time and memory. Ordinary preorder costs O(n) time and memory before adding the chosen range structure. HLD preprocessing can cost O(n) time and memory, including a linear-build segment tree.

These are standard solutions for fixed rooted trees. Changing the tree dynamically requires a separate analysis and may call for dynamic tree data structures. The table also assumes the stated aggregates are supported by the selected array structure.

### Why the algebra determines the right tool

For sum, we can cancel matching contributions. Let c be the LCA of a and b. Both root paths contain the root-to-c prefix. In the sum P(a)+P(b), every vertex of that shared prefix is counted twice. Subtracting 2P(c) removes all those double-counted vertices. Adding value[c] restores c, leaving every vertex on the desired path once.

For edge values using the edge stored at its child endpoint, P(v) counts edges from the root to v. The edge above c is not part of the desired path. The edge sum is P(a)+P(b)-2P(c), without a restored vertex value.

For XOR with vertex values, corresponding duplicate terms cancel in pairs. The analogous expression is rootXOR(a) XOR rootXOR(b) XOR value[c]. This works because XOR of the same value twice equals zero.

For minimum and maximum, there is no equivalent cancellation operation. Consider a tree in which the root has value -100 and its child c has two children a and b with values 5 and 7. Set value[c]=6. Both root-to-a and root-to-b minima are -100, but the minimum along a-c-b is five. The earlier shared minimum cannot be removed using arithmetic on those two aggregate values.

> [!picture]
> Imagine combining grocery totals from two lists that share some items. If the totals are sums, the shared item values can be subtracted. If the lists only report the cheapest item, they may reveal nothing about the next cheapest item after a shared one is removed.
>
> | Grocery information | Path aggregate |
> |---|---|
> | Total cost | Sum with inverse |
> | Cheapest item | Minimum without cancellation |
> | Shared items | Common root prefix |

A static path minimum can still use binary lifting with extra aggregate tables. For every vertex u and power of two j, store information about the upward segment of length 2^j. When querying, combine segments along the climb. The values are fixed, so these precomputed aggregates remain valid.

With individual value updates, many lifting aggregate entries may depend on the changed vertex. Rebuilding them can be expensive. HLD's array structure supports the local value change directly. With arbitrary path updates, HLD also lets us update one whole segment at once.

> [!pause] Suppose only LCA requests are required. Can HLD answer them without a segment tree?

Yes. Repeatedly climb above the deeper chain head. Once the heads match, return the shallower endpoint. This takes O(log n). Binary lifting is another standard choice and additionally supports kth-ancestor queries directly.

### What it costs to choose

For n=200,000, a binary-lifting table has roughly eighteen levels, so a table of int ancestor labels uses around 14.4 million bytes of raw entries. Storing aggregate values can add further memory depending on the type and the number of tables.

An HLD uses several arrays of n integer entries, plus its segment tree if range operations require one. A lazy sum tree stores 4n long long sums and 4n long long tags. Its range query performs logarithmic work, and an arbitrary path may require multiple ranges.

A static subtree sum using ordinary prefix sums takes one subtraction per query. Implementing HLD for it would provide extra functionality the task does not request, while likely increasing preprocessing constants and implementation complexity.

For point assignments and arbitrary path sums, root-path differences plus LCA can often be faster. HLD remains a valid unified approach if the same problem also needs non-invertible path aggregates, arbitrary path updates or mixed subtree operations.

### C++20 code

{{code: TR-07/hld.hpp region=lca}}

This method is useful when HLD is already part of the solution. Compare chain head depths and jump over light edges until both vertices share a chain. The shallower vertex is their LCA. There is no array query during this procedure.

{{code: TR-07/hld.hpp region=path}}

The path extraction method shares that movement logic and emits the removed chain segment before each jump. A range callback handles the required aggregate or update. The final same-chain interval includes both endpoints in vertex mode and excludes its ancestor endpoint in edge mode.

{{code: TR-07/hld.hpp region=operations}}

These helpers implement the more general dynamic sum problem. They reuse a single flattened array and lazy segment tree. If the required operation changes, the callback and range structure can change as long as the path interval proof still matches the desired vertex or edge representation.

### Example problem E1

Imagine three consecutive contest problems.

The first asks for the kth ancestor of any vertex in a fixed tree. There are no values. Build binary lifting with enough levels for the maximum depth, then apply the powers of two in k. HLD could jump across chains, but the lifting table directly expresses the task.

The second gives a value at each vertex and allows changing a single value or asking for the sum of an entire subtree. Build preorder positions and a BIT as in [[TR-04.03]]. The subtree is a single interval and the updates affect one cell. HLD is unnecessary for this operation set.

The third provides road costs, allows adding d to every road along a path and asks for the total road cost along any path. Store each edge's cost at its deeper endpoint. Build HLD and lazy range sums. Use edge mode for both updates and queries so the incoming edge to the LCA is excluded.

For a concrete test on a chain 0-1-2-3, edge costs into vertices 1,2,3 are 5,7,9. The route from 1 to 3 contains roads 1-2 and 2-3, total sixteen. Add -2 along that route, making the costs into 2 and 3 equal to 5 and 7. The route sum is twelve. The road from 0 to 1 remains five. A path from any vertex to itself has edge sum zero.

These examples illustrate how the statement directs the representation. The same tree can need different structures depending on the requested operations.

### A final recognition exercise

When deciding, write down the operation contract in a few words: fixed or changing tree, vertex or edge values, subtree or path, update type and aggregate. Then test whether ordinary rooted intervals are enough, whether root-prefix cancellation is valid, and whether an ancestor table can precompute the information without becoming stale.

If those approaches do not support the required combination, HLD offers a general reduction from arbitrary fixed-tree paths to a few array intervals. Its elegance lies in this reduction. The range structure still has to implement the operations correctly.



### Where the picture breaks

The three-tool analogy can suggest one technique always dominates another. These are different representations with different operations and costs. The right choice comes from the problem contract and whether the aggregate supports cancellation.

### Mistakes and misconceptions

> [!watch] Taking the heaviest tool every time
> For "the 5th ancestor of u" binary lifting needs three lines and a table. The decomposition into chains can do it too, with far more code and more places for errors. List the operations first, then choose the smallest structure that does them all.

> [!watch] Subtracting minima
> The minimum from the root to `u` may come from a vertex high above the fork. Then the path itself has another minimum, and no subtraction finds it. Sums cancel, minima do not. Use jumps that store the minimum, or chains.

> [!watch] Asking old jump tables after a change
> The jump table stores the maximum over 1, 2, 4, 8 … edges. If one value changes, up to `n log n` entries are wrong, and nothing warns you. With changes between the queries, use chains with a segment tree.

> [!watch] Forgetting the LCA vertex in a sum formula
> The path 4–2–5 has the values 1, 10, 1, and the root above 2 has 7. The sums from the root are 18, 18 and, for vertex 2, 17. `18 + 18 − 2·17 = 2`, but the path has 12. The 10 was added twice and taken away twice. Add the value of the LCA once more.

> [!watch] Adding an LCA value for edge sums
> The edges below vertex 2 weigh 2 and 3, and the edge above it weighs 9. The sums from the root are 11, 12 and 9. `11 + 12 − 18 = 5` is already right. If you add "the value of the LCA", you get 14, because its value is the edge that leads out of the path. This correction is only for vertex values.

> [!watch] Confusing ordinary preorder with an LCA Euler walk
> Vertex 2 has the children 4 and 5. In preorder they stand side by side: 2, 4, 5. The smallest depth between 4 and 5 belongs to 4 or 5, not to the LCA 2. In the Euler walk, 2 is written again on the return: 2, 4, 2, 5. Use this one for the range minimum.

> [!watch] Assuming HLD handles edge insertion or removal automatically
> You delete an edge and want to go on with the same positions. But sizes, heavy children and heads were computed once, before all questions. The program still finds a path over the deleted edge. Changing **values** is no problem. For changing edges, use link-cut trees or work offline.

### Check yourself

Which structure directly answers kth-ancestor queries?

<details class="answer">
<summary>Think of powers of two.</summary>

Binary lifting: one jump for each binary digit of `k`.

</details>

Which simple structure solves static subtree sums?

<details class="answer">
<summary>Use one entry interval.</summary>

Entry order with prefix sums. A subtree is one interval, so a query is one subtraction.

</details>

Why can arbitrary path sums use root prefix cancellation?

<details class="answer">
<summary>Shared prefix terms are additive.</summary>

The way from the root to the LCA is contained in both sums and is subtracted twice. Then the LCA vertex itself is added back once.

</details>

Why does arbitrary path minimum fail under the same formula?

<details class="answer">
<summary>Min has no inverse.</summary>

The shared minimum may conceal every value on the actual path.

</details>

What is suitable for dynamic path addition plus path sum?

<details class="answer">
<summary>Combine intervals and lazy tags.</summary>

Heavy-light decomposition with a segment tree. The path becomes a few ranges, and the tree can add to a range and sum it.

</details>

What is the edge path sum between identical vertices?

<details class="answer">
<summary>The path uses no roads.</summary>

Zero. There is no edge between a vertex and itself.

</details>

When can HLD LCA be a convenient choice?

<details class="answer">
<summary>Consider existing preprocessing.</summary>

When HLD is already built for other path operations and only LCA is additionally needed.

</details>

### Change one thing

Modify the third contest problem so updates replace one road cost at a time and queries ask only sums. Store road weights at child endpoints, maintain root sums with subtree contributions, and use the edge root-sum formula with LCA. The powerful path-range update is no longer required.

### Variants and extensions

Static path aggregates may use lifting tables or other range structures. For sparse static LCA requests, a simpler climb can suffice if bounds allow. Dynamic-tree operations such as linking and cutting edges generally need structures with a different maintenance model, such as link-cut trees.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: TR-07/06.trace.md}}

### Quick recap

Choose based on the exact operation contract. Binary lifting handles jump and ancestor information, entry-order intervals handle subtrees and additive root-path tricks, and HLD supports broad arbitrary path operations through a logarithmic number of array ranges.
