---
id: DS-07.05
title: "Choosing between the three"
level: L4
hard: false
prereqs: [DS-07.04]
cues: ["choosing between the three"]
---

> [!story]
> A student learns three range-query tools and begins using a segment tree for every question involving subarrays. The solutions often work, but several are slower or more complicated than necessary. Another student uses prefix sums everywhere and gets stuck as soon as point updates arrive. The important skill is to identify which information the task needs, how the operation combines, and whether the data changes. Then choose the smallest structure whose contract fits.

### The picture

> [!picture] A toolbox with three kinds of measurement
> A fixed record of totals is like a printed ledger. A sparse table is like a catalogue of premeasured block results. A dynamic tree is like a ledger whose small groups can be corrected independently. Each makes some queries cheap and asks for a different amount of preparation.
>
> | In the situation | In the method |
> |---|---|
> | printed running ledger | static prefix sums |
> | catalogue of overlapping blocks | static sparse table |
> | repairable block ledger | Fenwick or segment tree |
> | requested measurement and change pattern | operation and update contract |

![The choice flows from static or changing data, then the operation and required query type.](img/05.svg)

### The idea in plain words

Ask two questions first. Will the underlying array change after preprocessing? Which operation must answer the query? For static sums, prefix sums are excellent. For static minima, sparse tables make frequent queries constant time. For point additions and range sums, Fenwick trees provide logarithmic operations and compact storage. Segment trees support a broader range of associative operations with point updates, at the cost of a more general structure.

The phrase "choosing between the three" covers the common families of prefix/sparse preprocessing, Fenwick trees and segment trees. The precise choice follows from the problem's required operations rather than familiarity with a particular snippet.

### A tiny example by hand

Take array [5,2,8,1,6]. Consider three different request sets.

| Request set | Example | Best starting choice |
|---|---|---|
| static range sums | sum [1,4) | prefix sums |
| static range minima | min [0,5) | sparse table |
| point adds and sums | add 3 at index two; sum [1,4) | Fenwick |
| point assignments and minima | set index two to -2; min [1,4) | segment tree |

> [!pause] Which outputs actually change after a point update at index two?
> Identify all queries covering that index. A static precomputed answer might become stale.

For the sum request [1,4), the initial value is 2+8+1=11. After adding three at index two it becomes 14. For the minimum request, replacing eight by -2 makes the answer -2. A dynamic data structure must update the relevant stored summaries.

### The precise version

If no updates occur and queries ask for sums, precompute p and use the difference formula. This also works for additive quantities like counts, or for XOR prefixes using XOR to cancel the earlier prefix.

{{code: DS-07/range.hpp region=prefix}}

If the array stays static and queries ask for an idempotent associative operation such as min, max, gcd, bitwise AND or OR, a sparse table can combine two overlapping blocks. It needs O(n log n) preprocessing and O(n log n) storage, but O(1) query work for these operations.

{{code: DS-07/range.hpp region=sparse}}

If changes are point additions and queries are additive sums, use a Fenwick tree. Range sums come from two prefix sums. The structure uses O(n) storage. Point assignment can be handled by storing the old element and adding the difference. Cumulative-order queries can also use binary lifting when all frequencies are nonnegative.

{{code: DS-07/range.hpp region=fenwick}}

For point updates with a general associative operation such as min or a concatenation that needs ordered combination, use an appropriate segment tree. The sum segment snippet in [[CON-07.02]] illustrates a tree with padded leaves; [[DS-08]] gives the full treatment. The order of combining query pieces must respect the operation, especially when the operation is not commutative.

### Why it works

Each choice rests on a different structural property. Prefix sums exploit invertibility. We can subtract the effect of the earlier prefix from the later one. For an operation like minimum, knowing two prefix minima cannot undo the earlier values. If both prefixes contain a very small old value outside the requested interval, their minima may be equal even though the interval minimum is larger.

A sparse table exploits associativity to build longer blocks from two smaller adjacent blocks. Its constant-time overlapping query also depends on idempotence: applying the operation to the same element twice does not affect the result. Minimum satisfies that. Sum does not, so an overlapping two-block sum query would double-count.

Fenwick trees exploit the structure of aligned blocks for additive updates. A point delta can be incorporated into each containing block by adding the same delta. Arbitrary minimum replacements do not admit that update rule. If a previous minimum grows, the new minimum could come from another item and cannot be inferred from the old minimum alone.

Segment trees store results over a hierarchical partition of the index range. An associative operation lets each internal node combine its children. When a point changes, recomputing the nodes on its ancestor path restores their summaries. Range queries combine disjoint canonical blocks. For minimum, a raised old minimum is handled because each recomputed parent sees both children's current minima. No inverse is needed.

Thus the decision is not based solely on query speed. It follows from which stored summary can be combined or maintained efficiently. More flexible structures often carry additional implementation or memory costs. A simpler structure can give a faster and clearer solution when the task's requirements match its contract.

### What it costs

| Structure | Build | Query | Point update | Space |
|---|---|---|---|---|
| prefix sums | O(n) | O(1) sum | O(n) rebuild or repair | O(n) |
| sparse min table | O(n log n) | O(1) min | potentially expensive repairs | O(n log n) |
| Fenwick sum | O(n) linear build | O(log n) | O(log n) add | O(n) |
| iterative segment tree | O(n) bottom-up | O(log n) | O(log n) set | O(n) |

These are word-operation bounds for constant-time combines. If the node stores a more costly object, such as a long string or large set, the cost of combining may dominate. A segment tree whose merge costs O(k) for a k-sized state does not automatically have constant-cost O(log n) query work.

Consider n=200,000 and q=200,000. If the task is static sum, prefix preprocessing and queries require roughly a few hundred thousand arithmetic operations in the main algorithm. A dynamic tree would introduce logarithmic loops that are unnecessary under this contract. If the task has 200,000 interleaved updates, rebuilding a prefix array every time becomes quadratic in the input scale; Fenwick makes each operation logarithmic.

For static minimum, sparse table can offer very fast queries when q is large and memory is available. If q is small, a segment tree's O(n) build and O(log n) queries may have a lower total preparation cost. If there are only one or two short queries, scanning those intervals may be sufficient. Always estimate total work, not only the asymptotic cost of an individual query.

### Example problem E1: Static restaurant totals

A restaurant has n daily revenues. It asks q times for total revenue between inclusive one-based days L and R. No corrections occur. Use a 64-bit prefix array and answer p[R]-p[L-1] after translating the boundaries. You do not need a tree. For the initial revenues [5,2,8,1,6], days two through four total eleven.

If the problem is later changed to include revenue corrections at single days, a Fenwick tree supports the same output using range(L-1,R). For a replacement, retain each old revenue and calculate the delta. The query interface remains half-open; the data maintenance changes.

### Example problem E2: Static route bottlenecks with changes

A railway records a safe speed limit for every section and asks for the minimum speed limit along many stretches. If the limits never change, a sparse min table works. For n=200,000 and q large, its memory may be acceptable and queries are constant time.

If repairs change particular section limits, prefix minima cannot be repaired by subtraction. A Fenwick sum tree cannot supply the minimum. Build a segment tree with min combine and an identity above every valid speed limit for unused leaves. Its point assignments recompute ancestors. A query covers the same half-open index interval, but now the minimum reflects current limits.

If instead the question repeatedly adds a value to every speed limit in a long interval and queries range minimum, simple point updates would be too costly. A lazy segment tree can maintain pending range changes, discussed in [[DS-09]] (L5 idea). The change in update type matters even though the query operation stayed minimum.

### Example problem E3: Frequencies and medians

A library has book IDs grouped by price. Books are added and removed frequently, and requests ask for the kth cheapest available book. An ordinary static sorted list is costly to rebuild. A Fenwick tree over compressed price frequencies can add or remove counts and descend to a rank. A segment tree of counts can do the same by descending to a child according to the left count. Both rely on nonnegative frequencies.

If the request changes to median of a static vector just once, selecting via nth_element may be simpler. If the final output includes a fully sorted list, one ordinary sort may outperform repeated dynamic rank extraction. The best structure depends on the whole query pattern.

### Example problem E4: An operation without idempotence

Suppose each array element is a small matrix, and a query asks for the product in left-to-right order. Matrix multiplication is associative, but generally not commutative or idempotent. A two-overlapping-block sparse query is invalid because overlapping factors would be repeated. A prefix product can only be cancelled if the required inverses exist and the multiplication order is respected.

A segment tree stores products of disjoint blocks and combines the pieces in their original order. This is appropriate when point changes occur as well. For static data there are also specialised disjoint sparse-table approaches, but the standard overlapping min table cannot be transplanted. This example is a reminder that the algebraic proof determines the data structure's contract.

### Where the picture breaks

The toolbox picture suggests that each structure has a fixed cost. Actual costs vary with the size of stored states, number of operations, cache behaviour and memory. Compare total work with the constraints. A more advanced tool can be unnecessary when a straightforward scan or prefix array satisfies the problem.

### Mistakes and misconceptions

> [!watch] Using a tree for every static sum
> The array never changes, and there are `10^6` questions. With a tree, each one costs about 17 steps twice, and the program is longer. Prefix sums need one subtraction. Both are right, so only time and typing are lost. Look for the word "change" or "update" in the statement before you choose.

> [!watch] Prefix minima for any range
> For `[5, 2, 8, 1, 6]` the prefix minimum is 2 after two elements and 1 after five. The minimum of `[2, 3)` is 8, and no calculation with prefix minima gives it. A minimum cannot be undone. Use a sparse table, or a tree if values change.

> [!watch] Overlapping blocks for sums
> A sparse table answers with two blocks that may share elements. For the sum of `[0, 5)` it would add the first four and the last four: `16 + 17 = 33` instead of 22. This trick works only for operations where repeating does nothing, such as minimum, maximum and gcd.

> [!watch] Using Fenwick sum for arbitrary minimum replacement
> The values are 3 and 7, and the stored minimum is 3. Now 3 is replaced by 9. The new minimum is 7, but the entry can only compute `min(3, 9) = 3`. It has forgotten the 7. A sum can be corrected by a difference, a minimum cannot. Use a segment tree, which asks both children again.

> [!watch] Not looking at the kind of change
> "Add 3 to one element", "set one element to 3" and "add 3 to a whole range" are three different tasks. A Fenwick tree does the first directly. For the second you need the old value, and for the third a tree of differences. Underline the word in the statement.

> [!watch] Looking only at the time per query
> A sparse table answers in one step. But for 10^6 elements it needs 20 million entries first. If there are only 10 queries, a plain loop is faster and shorter. Add up: preparation + queries + memory.

> [!watch] Changing the order of the factors
> For matrices or strings, `A · B` is not `B · A`. A segment tree collects pieces from the left and from the right. If you join them in the order in which they are found, the product is wrong. Keep a left and a right result, and join them at the end.

### Check yourself

Best standard tool for fixed array and many sum queries?

<details class="answer">
<summary>Invertible operation</summary>

Prefix sums: `O(n)` once, and then one subtraction per query.

</details>

Best static nonempty min query with ample memory?

<details class="answer">
<summary>Idempotence</summary>

A sparse table: `O(1)` per question after `O(n log n)` preparation. Two overlapping blocks do no harm to a minimum.

</details>

What handles additive point updates and range sums compactly?

<details class="answer">
<summary>Dynamic prefixes</summary>

A Fenwick tree. It needs one number per element, and both operations take `O(log n)`.

</details>

Why choose a segment tree for point replacement and range min?

<details class="answer">
<summary>Recombine children</summary>

It computes the minimum again from both children. An old minimum cannot be subtracted, as a sum can.

</details>

Why cannot a sparse min table store sums for O(1) overlapping queries?

<details class="answer">
<summary>Double counting</summary>

The two blocks may share elements, and those would be added twice.

</details>

What additional condition allows Fenwick kth search?

<details class="answer">
<summary>Monotone counts</summary>

No frequency may be negative, so that the running totals never fall.

</details>

### Change one thing

Change a static minimum task so one element may change after every query. The prebuilt sparse answers may become stale. A segment tree with minimum combine and point assignment is a suitable dynamic replacement.

### Variants and extensions

Later topics cover lazy propagation for range changes, offline query methods and persistent structures. Choose those tools when the query/update pattern requires them. Do not add complexity without a demonstrated need.

### Verified program outputs

The finished program printed these results. The inputs are written in the order the program reads them.

{{trace: DS-07/05.trace.md}}

### Quick recap

Decide from mutability and algebra: static additive queries favour prefixes, static idempotent queries favour sparse tables, dynamic additive queries favour Fenwick, and dynamic associative operations favour segment trees.
