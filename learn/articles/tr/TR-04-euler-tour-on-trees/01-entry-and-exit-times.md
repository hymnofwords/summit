---
id: TR-04.01
title: "Entry and exit times"
level: L5
hard: false
prereqs: [GR-03]
cues: ["entry and exit times"]
---

> [!story]
> A company stores its reporting structure as a tree. You need to answer whether employee 6 reports, directly or indirectly, to employee 2. Walking up from 6 will work. But if the company has 200,000 employees and a chain of managers, one walk can take nearly 200,000 steps. Repeat that for 200,000 questions and you have about forty billion steps. Can you label each employee once so you can answer later with two comparisons?

### The picture

> [!picture]
> Imagine a surveyor visiting rooms in a building whose corridors form a tree. At each room the surveyor issues a new ticket, explores every room beyond it, then returns. The ticket counter tells us how many rooms have been entered. On leaving a room the surveyor writes down the next unused ticket. Every room explored under that room received one of the tickets between those boundaries.
>
> | In the situation | In the method |
> |---|---|
> | First ticket issued in a room | tin[u], the entry index |
> | Next unused ticket when leaving | tout[u], the exclusive end |
> | Rooms explored before returning | Descendants of u, including u |
> | Ticket ledger | Preorder array |

![The first-entry ledger and end boundaries for a seven-node rooted tree.](img/01.svg)

### The idea in plain words

A rooted tree has exactly one path between its root and any vertex. That path decides who is a parent and who is a child. Once you choose a root, you can talk about the subtree below every vertex.

A depth-first search (DFS) explores one child and finishes everything below that child before trying the next child. That order is important. While exploring a child, there is no reason to start exploring any of its siblings.

Give each vertex a number when you first enter it. Start with zero and increase the counter only when you number a new vertex. Write the current counter again when you finish exploring that vertex. The first number is its entry index. The second is its exclusive exit boundary.

These numbers record a range of positions in a list. The counter does not advance when you return to a parent. Two vertices can therefore have the same exit boundary. Both ranges still have different starts.

### A tiny example by hand

Use vertices 0 through 6. Choose 0 as the root. Its children are 1 and 2. Vertex 1 has children 3 and 4, and vertex 2 has child 5. Vertex 5 has child 6. Always explore children in the order just listed.

When you first enter 0, record index 0. The next unused index becomes 1. Enter 1, then 3. Vertex 3 has no children, so its exclusive boundary is 3. Return to 1 and issue ticket 3 to vertex 4. When 4 finishes, the next index is 4. Finishing 1 needs no new ticket, so its exit is also 4.

The remaining branch starts at index 4, then enters 5 and 6. When 6 finishes, the counter is 7. Returning through 5, 2 and 0 leaves the same counter.

| Vertex | Parent | Entry | Exit | Size |
|---|---:|---:|---:|---:|
| 0 | -1 | 0 | 7 | 7 |
| 1 | 0 | 1 | 4 | 3 |
| 2 | 0 | 4 | 7 | 3 |
| 3 | 1 | 2 | 3 | 1 |
| 4 | 1 | 3 | 4 | 1 |
| 5 | 2 | 5 | 7 | 2 |
| 6 | 5 | 6 | 7 | 1 |

The preorder list is 0, 1, 3, 4, 2, 5, 6. There are seven positions. The boundary 7 is legal, even though there is no element at position 7.

> [!pause] Which test tells you whether 4 is in the subtree of 1?
> Look at the table before reading the next paragraph.

Vertex 4 enters at 3. It lies between the start 1 and exclusive end 4 of vertex 1. Vertex 2 enters exactly at 4, so it belongs to a different branch.

### The precise version

Let n be the number of vertices in a connected undirected tree. Use zero-based vertex labels and array positions. Let t be the number of entries recorded so far.

On entering u, assign tin[u] = t, append u to order and increase t. Explore its children, skipping its parent in the adjacency list. On finishing all children, assign tout[u] = t. The parent of the root is -1.

The range [tin[u], tout[u]) includes its left endpoint and excludes its right endpoint. Its length is tout[u] minus tin[u]. A vertex v is in the subtree of u exactly when tin[u] <= tin[v] and tin[v] < tout[u]. We count a vertex as its own ancestor for this test. Add the condition u != v when the question asks for a strict ancestor.

If you already know recursive DFS, you can put the entry lines immediately before its child loop and the exit line immediately afterwards. For a chain with 200,000 vertices, recursive calls can exhaust the process stack. Our version keeps explicit frames instead. Each frame stores a vertex and the index of the next neighbour it must inspect. That index lets it resume where it left off.

### Why it works

The DFS call for u begins after its ancestors have entered. Each neighbour other than its parent is the root of a child subtree. Removing the edge to the parent leaves a connected component consisting exactly of u and its descendants.

While the call is active, the search stays in that component. Leaving it would require crossing the parent edge, which is skipped. Every vertex in the component is reached, because every child edge is followed and the same argument applies recursively.

A new entry index is issued for every first visit in this component. No visit outside the component occurs between the entry and the exit of u. Thus the indices used form one consecutive interval. Its first index is tin[u] and the next unused one is tout[u].

Every vertex is entered once. In a tree, an already visited neighbour other than the parent would imply a cycle, so there is no such neighbour. Consequently all n indices are different and exhaust 0 through n-1.

Now revisit vertex 1. Before entering it the counter is 1. Its entire connected component away from the parent contains 1, 3 and 4. The counter advances exactly three times and leaves at 4. This proves the range length and membership test together.

### What it costs

Reading both directions of n-1 edges costs O(n) memory and time. Each frame advances its neighbour index once per adjacency entry. There are 2(n-1) such entries. Each vertex also enters and exits once. The preprocessing therefore costs O(n) time.

The arrays and explicit stack use O(n) extra memory. In a star the stack reaches depth two. In a chain its depth can be n. Reserving space or using an expanding vector keeps this storage on the heap.

A membership test uses two comparisons, so each later question costs O(1). With n = q = 200,000, the preprocessing inspects about 400,000 neighbour entries, then answers 200,000 questions. Indices and sizes fit in a C++ int for these constraints. We will use long long for values and sums in later sections.

### C++20 code

{{code: TR-04/tree.hpp region=tour}}

Read the constructor in three passes. First look at the lines before the loop. They create the root frame and place the root at index zero. The loop then has two possible actions. If the neighbour index has reached the end of the adjacency list, the vertex has finished. Set its exit from the current length of order and pop it.

Otherwise, fetch the next neighbour and advance the frame's index. When the neighbour equals the parent, skip it. For a child, save its parent, assign its entry index from order.size(), append it and push a frame with next equal to zero.

Notice that the local reference f may become invalid when push_back expands the vector. The code never reads that reference after pushing the frame. On the next iteration it takes a new reference to stack.back(). Popping a frame follows the same rule.

There is no special final loop for leaves. A leaf eventually exhausts its adjacency list after skipping its parent. Its entry and exit differ by one. The root's exit is n. Test both properties after writing your own version.

### Example problem E1

An access-control system grants a manager permission to inspect the records of anyone in their department tree. It receives 150,000 queries. The reporting tree is fixed, and each query gives the manager u and employee v.

You could store all permitted pairs, but a long chain has n(n+1)/2 such pairs. For 150,000 vertices that exceeds eleven billion pairs. Instead construct the tree once, build Tour, then call ancestor(u,v) for each query.

Consider additional records 7 and 8 under vertex 4. The new order becomes 0, 1, 3, 4, 7, 8, 2, 5, 6. Vertex 4 moves from interval [3,4) to [3,6). All its new descendants receive entries within that range. Vertex 2 now begins at 6. A query asking whether 8 reports to 4 returns yes. A query asking whether 2 reports to 4 returns no.

The input may number employees from 1. Subtract one while reading endpoints and queries. Every index inside Tour then uses the same convention. If asked to output an employee ID, add one back.

This solves the access problem with linear preprocessing and constant work per query. The unchanged tree is what lets these labels survive every question.

### Applying the entry order

{{code: TR-04/tree.hpp region=flatten}}

The flatten function places each supplied value at that vertex's entry index. It never changes the vertex labels or adjacency list. We can now keep a tree for relationships and an array for computations. The next lesson develops that connection.

A useful debugging exercise is to print order, then check that order[tin[u]] equals u for every vertex. Check tout[u] <= n and tin[u] < tout[u]. For each tree edge oriented from parent p to child c, check that tin[p] < tin[c] and tout[c] <= tout[p]. These checks reveal entry and exit errors early. They do not validate arbitrary input graphs. The constructor relies on the tree guarantee.



### Where the picture breaks

A surveyor with a ledger can record entry and exit while revisiting rooms through extra corridors. Our parent-only traversal cannot handle cycles. It assumes a connected tree and a fixed root. Changing either the edges or the root may change the entire interpretation of a subtree.

### Mistakes and misconceptions

> [!watch] Advancing the counter on exit
> For 0 with child 1, issuing an exit ticket gives four events but only two vertices. Keep the preorder counter for this representation.

> [!watch] Including the right boundary
> In a star with order 0,1,2, vertex 1 has [1,2). Including 2 accidentally adds its sibling.

> [!watch] Issuing a ticket when returning
> For the chain 0-1-2, appending parents again yields duplicate entries. Append only on first entry.

> [!watch] Skipping all neighbours of a non-root
> On 0-1-2, vertex 2 is missed. Skip only parent[1], which is 0.

> [!watch] Forgetting to advance the frame index
> On 0-1, the root keeps selecting 1 after returning. Increment before pushing a child.

> [!watch] Treating root as its own parent for every vertex
> On 0-1-2, the parent of 2 is 1. Store the actual DFS edge.

> [!watch] Using recursive DFS without checking depth
> A chain of 200,000 vertices can exhaust stack space. The explicit frame stores the same state on the heap.

### Check yourself

What is the interval of the only vertex in a one-node tree?

<details class="answer">
<summary>Count the entry.</summary>

[0,1). The counter advances once.

</details>

Can two vertices have equal tin?

<details class="answer">
<summary>Every entry consumes a position.</summary>

No. The counter rises with every entry, so no number is given twice.

</details>

Can two exits be equal?

<details class="answer">
<summary>Think about a chain.</summary>

Yes. On 0-1, both vertices finish after the second entry, so both exits equal 2.

</details>

Does vertex 1 in the example contain vertex 2?

<details class="answer">
<summary>Check the exclusive end.</summary>

No. `tin[2]` equals `tout[1]`, so 2 begins where the range of 1 has ended.

</details>

Why does skipping the parent suffice?

<details class="answer">
<summary>Use the unique path property.</summary>

An edge to another previously visited neighbour would form a cycle.

</details>

How do you test whether u is a strict ancestor of v?

<details class="answer">
<summary>Remove the equality case.</summary>

Require `ancestor(u, v)` and `u != v`. The interval test alone is true for a vertex and itself, because an interval contains itself.

</details>

### Change one thing

Reverse the order of the root's children in the example. Predict the new order 0,2,5,6,1,3,4. Vertex 2 now has [1,4) and vertex 1 has [4,7). Their memberships stay the same. Rebuild with the reversed adjacency order to check both ranges.

### Variants and extensions

A DFS event tour may record both arrival and departure, and an LCA Euler walk may repeat each parent after returning from a child. Those representations serve different queries. This topic uses exactly one entry per vertex. The subtree size is the interval length, which is the size column in the tree traversal arrays of GCP and CPH.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: TR-04/01.trace.md}}

### Quick recap

Choose a root. Number vertices on first entry, record the next unused index on exit, and treat each subtree as a half-open range. Keep the traversal iterative if the tree may be deep.
