---
id: TR-04.02
title: "A subtree becomes one range"
level: L5
hard: false
prereqs: [TR-04.01]
cues: ["a subtree becomes one range"]
---

> [!story]
> A library arranges its categories as a tree. Every category has a number of books assigned directly to it. A visitor asks how many books belong anywhere below a category, including the category itself. Running DFS for every visitor repeats the same work. The hierarchy stays fixed and book counts stay fixed for now. We will turn every query into two array lookups.

### The picture

> [!picture]
> Imagine packing each folder of a filing cabinet together with all of its subfolders. You lay the contents on a long table, finish one folder completely, then start its sibling. Put a marker at the beginning and past the final item in every folder. Counting the contents between two markers now gives the folder's total.
>
> | In the situation | In the method |
> |---|---|
> | Folder | Tree vertex |
> | A book count on each folder | Vertex value |
> | Table position | tin[u] |
> | Two markers | Half-open subtree range |

![A preorder array of seven values, with the range for vertex 1 highlighted.](img/02.svg)

### The idea in plain words

The tree tells us which vertices belong together. Entry order gives those vertices consecutive positions in an array. Put each vertex's value in its own position. Now a subtree sum is the sum of one contiguous slice.

This is a change of representation. The original label identifies a vertex. Its entry index tells you where to find the value in the reordered array. A value can be negative, zero or positive. The order property holds for all of them.

If the values never change, prefix sums give an efficient way to calculate any slice sum. If the values may change, this representation still works. We will add a Fenwick tree in the next lesson to maintain the array while answering queries.

### A tiny example by hand

Use the tree from [[TR-04.01]]. Its preorder is 0,1,3,4,2,5,6. Suppose the values in vertex-label order are 8, -2, 5, 6, 3, -4, 7.

| Entry index | 0 | 1 | 2 | 3 | 4 | 5 | 6 |
|---|---:|---:|---:|---:|---:|---:|---:|
| Vertex | 0 | 1 | 3 | 4 | 2 | 5 | 6 |
| Value | 8 | -2 | 6 | 3 | 5 | -4 | 7 |

Set a[0] to 8, since vertex 0 enters at position 0. Vertex 4 enters at position 3, so a[3] is 3. Notice the difference between the position and the label. Vertex 2 has value 5, goes at position 4 and is the start of the second branch.

Define P[r] as the sum of the first r entries. Then P[0] = 0. Each additional position advances the prefix sum by its value.

| Boundary r | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| P[r] | 0 | 8 | 6 | 12 | 15 | 20 | 16 | 23 |

For the subtree rooted at 1, the range is [1,4). It contains -2,6,3. Add these and obtain 7. Prefix subtraction gives P[4] - P[1] = 15 - 8 = 7. Both calculations agree.

For vertex 5, the interval is [5,7). P[7] - P[5] = 23 - 20 = 3. Its values -4 and 7 add to 3.

> [!pause] Find the total under vertex 2 and under the root. What prefix boundaries do you need?

Vertex 2 has [4,7), whose sum is 23 - 15 = 8. The root's range is [0,7), so its total is 23.

### The precise version

Build one Tour object from the fixed rooted tree. Build an array a of length n satisfying a[tin[u]] = value[u] for every u. Every vertex has exactly one position and each position belongs to exactly one vertex.

Build a prefix array of length n+1. Start with P[0] = 0. For every index i from zero through n-1, assign P[i+1] = P[i] + a[i].

For a query rooted at u, return P[tout[u]] - P[tin[u]]. The subtraction removes exactly the values before the subtree. A query for a leaf therefore becomes P[tin[u]+1] - P[tin[u]], which equals its own value.

If the query asks for the number of descendants including u, choose all values equal to one. The result is tout[u] - tin[u], so a separate prefix array would be unnecessary. If the task counts vertices satisfying a fixed property, choose value[u] equal to 1 when true and 0 otherwise. This is how a sum can stand for a count.

### Why it works

From the proof in the previous lesson, the set of vertices in the subtree of u equals the set whose entry indices lie in [tin[u],tout[u]). Because tin is a bijection, each vertex in the subtree contributes exactly once to the array interval.

The prefix definition tells us that P[tout[u]] contains every value before the exclusive boundary. It includes both the desired interval and every earlier position. P[tin[u]] contains exactly those earlier positions. Subtraction cancels each of them once and leaves every position in the subtree once.

Neither argument requires values to be positive. Prefix sums can decrease, as they do between boundaries 5 and 6. Their difference remains a valid sum. Avoid using a binary search on these prefixes unless you establish the monotonicity that binary search requires.

Suppose we change the adjacency order and visit the second branch first. Vertex 1 now occupies the last three positions of the array. It contains the same three values as before. Addition is commutative, so their total stays 7. Hence the result does not depend on how siblings are ordered.

### What it costs

The traversal costs O(n). Flattening the values also visits n entries. Building P performs n additions. For q queries, the total runtime is O(n+q). A naive DFS per query may take O(nq), since each query can target the root.

Memory is O(n). The values, flattened array and prefix array each contain about n long long entries. For n = 200,000 and absolute values at most one billion, any prefix or subtree sum has absolute value at most 200 trillion. This is greater than the range of a signed 32-bit integer. It fits in signed 64-bit storage.

Prefix subtraction uses two long long operands, so the operation is also carried out in long long. If you initialise an accumulator with a plain zero in a library function such as accumulate, the accumulator may be an int. Use 0LL when the sum needs 64-bit arithmetic.

### C++20 code

{{code: TR-04/tree.hpp region=flatten}}

The loop uses t.order to enumerate all vertices. It would also work to enumerate labels from 0 to n-1. The important line assigns to a[t.tin[u]]. Assigning to a[u] would store label order and destroy the connection to the subtree ranges.

Given a flattened array, the prefix loop starts with a vector of n+1 zeros. For each i, copy the previous prefix and add a[i]. Query using the two boundaries directly, with no +1 or -1 adjustment.

{{code: TR-04/tree.hpp region=bit}}

This second piece previews a different representation of the same prefix operation. A BIT stores partial sums and computes prefix(r) on demand. Notice that its range(l,r) expression is the same subtraction as the static prefix approach. In the next lesson we will examine why the two loops work and why this representation handles changes.

### Example problem E1

A conservation group records every parcel of a woodland under one administrative region. Regions are arranged as a rooted tree. Each vertex has a signed net change in recorded trees and a flag indicating whether its inspection is overdue. A report asks for both the net stock change and the number of overdue parcels below a region.

Instead of walking the hierarchy twice for each query, build one Tour. Construct two flattened arrays. In the first, store the direct count. In the second, store 1 for an overdue inspection and 0 otherwise. Both arrays use the same entry indices. Create a separate prefix array for each.

Suppose our seven-vertex example holds overdue flags 0,1,0,1,0,1,1 in label order. Their flattened array is 0,1,1,0,0,1,1, and its prefix array is 0,0,1,2,2,2,3,4.

The report for vertex 1 asks for the interval [1,4). Its net change is 7, and its overdue count is 2 - 0 = 2. Negative numbers represent a net loss.

Now suppose reports ask for the average net change per parcel. Divide the sum by the subtree size using the same boundaries. Convert to a floating-point type before division if the output requires a fractional answer. A subtree always contains its root, so the divisor is at least one.

The expensive step in the original solution was enumerating parcels. Flattening removes that enumeration from every query. Once the report changes to include dynamic inspections, a static prefix array will become stale. The data structure needs to change, while the tree transformation can stay.

### Choosing the aggregate

Sum happens to support inverses: a prefix can be cancelled by subtraction. XOR has a similar cancellation operation because x XOR x equals zero. A prefix XOR array can answer subtree XOR by applying XOR to the two boundary prefixes.

For minimum and maximum, prefix cancellation does not work. Imagine values 1,7,4. The minimum of the first three and the minimum of the first one both equal 1. You cannot reconstruct the minimum of 7 and 4 from those two ones. A segment tree, sparse table or another range minimum structure would be appropriate, depending on updates and the query requirements.

The same limitation appears for distinct counts. A colour present before the boundary might also occur inside the range. Removing counts can remove too much. Section [[TR-04.05]] explores that case.



### Where the picture breaks

The filing markers assume the contents of a folder occupy one contiguous stretch. Arbitrary paths between two vertices need not occupy one stretch of preorder. Prefix subtraction also depends on an aggregate with a cancellation operation.

### Mistakes and misconceptions

> [!watch] Leaving values in vertex order
> For edges 0-1, 0-2, 1-3, order is 0,1,3,2. The subtree of 1 needs values of 1 and 3. Assign through tin.

> [!watch] Misaligning the prefix boundaries
> For a single value 5, P is [0,5]. P[0] - P[0] returns zero. Use P[tout] - P[tin].

> [!watch] A prefix array with only `n` places
> The root covers the range from 0 to `n`, so its sum needs `P[n]`. With `n` places this entry lies outside. The answers for small subtrees are right, only the one for the root is garbage. Reserve `n + 1`.

> [!watch] Sums in `int`
> Three offices have the value 10^9 each. Every single value fits, but the prefix of three is 3 · 10^9 and becomes negative. Later prefixes carry the error on. Make the prefix array `long long`, and add in `long long`.

> [!watch] Subtracting minima
> For values 1,7,4 the two prefix minima are both 1, but the final two elements have minimum 4. Use a range-minimum method.

> [!watch] Confusing size with end
> For interval [4,7), size is 3 and end is 7. Use tin+size if you store size instead.

> [!watch] Keeping stale prefixes after a change
> For [5,7], P[2] is 12. After changing 5 to 9, the true sum is 16. Rebuild or maintain a dynamic structure.

### Check yourself

What is a[tin[3]] in our example?

<details class="answer">
<summary>Find vertex 3's own value.</summary>

6: vertex 3 has the entry number 2, and `a[2] = 6`.

</details>

What is the prefix array for [-2,6,3]?

<details class="answer">
<summary>Start with the empty prefix.</summary>

0, -2, 4, 7: each entry is the sum of all values before it.

</details>

Why is the root's sum P[n]?

<details class="answer">
<summary>Consider its left boundary.</summary>

The root is entered first and left last, so its interval is `[0, n)`. The sum is `P[n] − P[0]`, and `P[0]` is 0.

</details>

How do you count vertices with negative values?

<details class="answer">
<summary>Use indicator values.</summary>

Flatten 1 for negative values and 0 otherwise, then query their sum.

</details>

Does the argument work for XOR?

<details class="answer">
<summary>Each repeated value cancels.</summary>

Yes. XOR undoes itself: in `P[r] ^ P[l]` every element before `l` occurs twice and cancels. What remains is the XOR of the range.

</details>

If a query asks for minimum, can you subtract prefixes?

<details class="answer">
<summary>Try [1,7,4].</summary>

No. For the values 1, 5, 7 every prefix has the minimum 1, and the 5 cannot be recovered from that. The minimum has no inverse. Use a sparse table or a segment tree.

</details>

### Change one thing

Replace value[3] = 6 by -6 in the example and manually rebuild P. Vertex 1 now totals -5, the root totals 11 and vertex 2 remains 8. The boundaries remain identical.

### Variants and extensions

Store an edge's weight at its deeper endpoint when working with a fixed root. To sum edges strictly inside the subtree of u, exclude u's incoming edge by taking [tin[u]+1,tout[u]). The root has no incoming edge. For multiple independent properties, keep one value array per property and reuse the same Tour.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: TR-04/02.trace.md}}

### Quick recap

Flatten vertex values by entry index. For static sums build n+1 prefixes and subtract at the two subtree boundaries. For dynamic values or aggregates without cancellation, choose a suitable array data structure.
