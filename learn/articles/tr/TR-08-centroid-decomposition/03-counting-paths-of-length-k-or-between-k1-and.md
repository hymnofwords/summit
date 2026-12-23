---
id: TR-08.03
title: "Counting paths of length k or between k1 and k2"
level: L6
hard: true
prereqs: [TR-08.02]
cues: ["counting paths of length k or between k1 and k2"]
---

> [!story]
> A hiking organisation asks how many unordered pairs of distinct vertices have a path length of exactly k, or a length between k1 and k2 inclusive. The tree may have 200,000 vertices. Centroid decomposition gives a balanced way to partition the endpoint pairs: every pair is handled at the first centroid that lies on its original path and separates its endpoints, or equals one endpoint.

### The picture

> [!picture]
> Imagine checking whether two travellers' routes meet at a checkpoint. If they arrive from different branches of that checkpoint, the length of their connecting route equals their two distances to the checkpoint added together. Travellers from the same branch need further investigation inside that branch.
>
> | In the situation | In the method |
> |---|---|
> | Checkpoint | Current component centroid |
> | Branches | Surviving components after removing centroid |
> | Travel distance to checkpoint | Stored distance from centroid |
> | Pair handled at checkpoint | Endpoints in different branches or one endpoint is centroid |

![Pairs from separate centroid branches have distance equal to the sum of their distances to the centroid.](img/03.svg)

### The idea in plain words

At a current centroid c, divide vertices into its surviving neighbour components and the singleton containing c. If two vertices lie in different neighbour components, their unique connecting path must pass through c. Its length is dist(c,a)+dist(c,b). The same formula holds when one endpoint equals c, whose distance is zero.

We can count all suitable pairs passing through c using only distances to it. Pairs within one surviving component are left for that component's recursive decomposition.

For a requested exact length k, use a frequency array. Begin with one occurrence of distance zero, representing c. Process neighbour branches one at a time. For each distance d in the new branch, count how many previously inserted vertices have distance k-d. Only after answering all such lookups, insert that branch's distances. This counts pairs between distinct groups and never pairs within the incoming group.

For a distance interval, one lookup cannot cover all possible complements. Instead sort the distances and use a two-pointer count for sums at most a threshold. Subtract counts at different thresholds and subtract pairs within each individual branch. The remaining pairs are exactly those passing through the centroid.

### A tiny example by hand

Use the seven-vertex tree from [[TR-08.01]], with centroid 2. Branches after removing 2 contain {1,0}, {3}, and {4,5,6}.

Their distances from centroid 2 are [1,2], [1], and [1,2,2]. Let k=2.

Start with frequency zero=1. The first branch has distances 1 and 2. Distance 1 needs complement 1, which is absent. Distance 2 needs complement 0, which is present once. Count pair {0,2}. Insert the two distances.

The second branch has distance 1. Its complement 1 occurs once in the existing frequency array. Count pair {1,3}. Insert its distance.

The third branch has one distance 1 and two distances 2. The first needs complement 1, which occurs twice, giving pairs {1,4} and {3,4}. Each distance 2 pairs with the centroid at distance zero, giving {2,5} and {2,6}. This branch contributes four.

| Stage | Existing frequencies before lookup | Added pairs |
|---|---|---:|
| First branch [1,2] | 0:1 | 1 |
| Second branch [1] | 0:1,1:1,2:1 | 1 |
| Third branch [1,2,2] | 0:1,1:2,2:1 | 4 |

The centroid contributes six pairs. Inside component {4,5,6}, the next centroid is 4. Its leaves 5 and 6 form one further pair at distance two. The other components have no distance-two pair. The total answer is seven.

> [!pause] Why does pair {5,6} not get counted at centroid 2?

Both endpoints lie inside the same branch {4,5,6}. Their lengths measured via centroid 2 would sum to four, but their actual distance is two through 4. The later component handles them.

### The precise exact-length method

For each centroid c, let m be one plus the total sizes of its stored distance groups. This is the number of vertices in its live component when selected.

If k<=0 or k>=n, the number of distinct-endpoint paths of exact length k is zero. Otherwise for each centroid, skip the whole component when k >= m, because no simple path in m vertices has m or more edges.

Allocate a frequency array of length m, initially zero. Set freq[0]=1. For each branch b, first visit every distance d in b with d <= k and add freq[k-d] to the answer. Next visit those same distances and increment freq[d]. Process all branches this way.

The accumulated answer covers all centroid decomposition levels. The frequency array is freshly created for every centroid. Distances greater than k cannot contribute to an exact length k because the other distance is nonnegative, so skipping them is safe.

### Why every pair is counted exactly once

Consider any unordered pair of distinct vertices {a,b}. At the initial decomposition component containing both, either its centroid equals one endpoint, lies on the path between them, or does not. In the third case, both endpoints belong to the same surviving component and the recursion continues there.

Eventually the two endpoints cannot remain together without one of them being selected or removed. There is a first selected centroid c that either equals one endpoint or leaves the endpoints in different surviving components. At this point their original path passes through c and their distance equals the sum of their distances to c.

In exact-length counting, one endpoint is in the initial singleton or in an earlier processed branch. The other is in a later branch. When the later branch's endpoint is checked, the earlier endpoint contributes one occurrence at its distance. The complement test counts that pair if and only if their distance equals k.

They cannot be counted before this first separating centroid, because they were in the same incoming branch. They cannot be counted after it, because future live components contain at most one of the two endpoints. Thus each valid pair is counted once and only once.

The order in which branches are processed affects which endpoint is inserted first but does not affect the count.

### Counting an interval of lengths

> [!picture]
> Write all distances to a checkpoint on numbered slips and sort them. Count pairs of slips whose numbers add to at most a limit. Afterwards remove all pairs whose two slips were from the same branch.
>
> | Slips | Counting operation |
> |---|---|
> | All component distances | All candidate pairs |
> | One branch's distances | Invalid same-branch candidates |
> | Threshold difference | Restrict sums to [k1,k2] |

Define F(D,K) as the number of unordered pairs of distinct indices in a list D whose distance values sum to at most K. Sort D in ascending order. Set l=0 and r=D.size()-1. While l < r, inspect D[l]+D[r].

If the sum is at most K, every index from l+1 through r can pair with l, because its value is at most D[r]. Add r-l and increment l. If the sum exceeds K, the largest element D[r] cannot pair with even the smallest remaining value D[l], so decrement r.

For sums between k1 and k2 inclusive, use F(D,k2)-F(D,k1-1).

At centroid c, let all contain distance zero plus every stored branch distance. Compute the interval count on all. Subtract the interval count of each individual branch. The subtracted pairs are exactly the pairs lying in a single branch, regardless of whether their actual original path length equals their sum through c. Every pair from different branches or including c remains, and for those pairs the sum equals the real distance.

For the seven-vertex example, the all list is [0,1,1,1,2,2,2]. For range [2,3], there are three pairs of 0 with 2, three pairs of two 1s, and nine pairs of 1 with 2, totalling fifteen. Within the first branch [1,2], subtract one. Within the third branch [1,2,2], subtract two pairs of 1 and 2. The centroid thus contributes twelve. The component under 4 adds its leaf pair, giving thirteen overall.

> [!pause] Why do we count distinct indices rather than distinct distance values?

Three vertices can all be distance one. They yield three unordered pairs among themselves. Collapsing their distance value into a single slip would lose those possibilities.

### What it costs

At every decomposition level, each vertex belongs to one live component at most. Exact-length counting creates frequency arrays of total length at most n per level and visits each stored distance a constant number of times. Therefore the whole counting procedure takes O(n log n) time, including decomposition building.

For interval counting, sort every component's all list and branch lists. For a component of size m, their total lengths are O(m). Sorting them separately costs O(m log m); the two-pointer sweeps are linear. Across O(log n) levels this gives O(n log^2 n). The implementation calls the helper twice per list, which only adds a constant factor to the bound.

The stored ancestor and distance-group data take O(n log n) memory. The temporary frequency array or sorted list costs at most O(n) additional memory. In specialised offline solutions, one can process groups during decomposition and avoid retaining them.

Use long long for the answer. A tree can have n(n-1)/2 valid unordered pairs, about 20 billion when n=200,000. Distance sums for unit edges fit in int under these constraints.

### C++20 code

{{code: TR-08/centroid.hpp region=exact}}

The exact routine sizes its frequency array to the actual component size. It checks k<m before using a complement, so all accessed indices are valid. The two loops for a branch separately count and insert.

{{code: TR-08/centroid.hpp region=range}}

The at_most helper sorts a copy of the passed list, preserving the stored branch data. It counts pairs of positions with l < r, so no vertex is paired with itself. A negative threshold returns zero because distances are nonnegative.

The range routine subtracts each branch's own candidate sums and adds the candidate sums of the combined component list. Intermediate totals can be negative during this family of operations, so use a signed 64-bit accumulator.

### Example problem E1

Count distinct-endpoint hiking routes of lengths from L to R inclusive in a tree of 200,000 checkpoints. Build CentroidTree once, call range_paths with the two thresholds and output the count.

Test a chain of n vertices. There are n-k unordered pairs at distance k for 1<=k<n. For a range [L,R], sum n-k over all k from max(1,L) through min(n-1,R). This provides a known maximum-size answer.

For a star with n vertices, there are n-1 centre-leaf pairs at distance one and (n-1)(n-2)/2 leaf pairs at distance two. Other positive distances are absent. For range [1,2], the answer is n(n-1)/2, every distinct pair. For range [2,2], it is exactly the leaf pair count.

For a single vertex, the answer is zero for every interval because endpoints must be distinct. If a statement counts zero-edge paths from a vertex to itself, add n when zero lies in the allowed interval.

The exact-length version can use exact_paths for the faster frequency bound. The range version handles both endpoints of the requested interval without repeating exact counting for every length.



### Where the picture breaks

The traveller analogy uses a checkpoint that actually lies on the unique path. If two travellers arrive from the same surviving branch, the path may avoid the checkpoint. These pairs must be excluded at that level and handled by the recursive component.

### Mistakes and misconceptions

> [!watch] Inserting the branch before checking complements
> From the centroid c, a branch leads to a and on to b, with the distances 1 and 2. For `k = 3`, a and b add up to 3 and are counted. But they are neighbours, with distance 1. Do all look-ups of a branch first. Only then insert its distances.

> [!watch] Forgetting the centroid at distance zero
> Routes starting at the centroid would be missed. Initialise freq[0]=1 and all={0}.

> [!watch] Counting pairs from one branch in all
> The vertex a hangs on the centroid and has two children at distance 2. For the total 4, the common list counts this pair, although the two are only 2 apart. Their real way turns round at a. Count the same thing inside each branch, with distances from the centroid, and subtract it.

> [!watch] Pairing a vertex with itself
> In the sorted list a vertex at distance 1 fits with itself for the sum 2. But a path needs two different ends. Let the two pointers satisfy `l < r`. A component with one vertex contributes nothing.

> [!watch] Subtracting `F(L)` instead of `F(L - 1)`
> `F(x)` counts pairs with length **at most** `x`. For lengths from 2 to 4 the difference `F(4) - F(2)` also removes the pairs of length 2. Subtract `F(1)`. Test with `L = R`: the result must be the count for one length.

> [!watch] Using a global-sized zeroed frequency vector for every centroid
> There are 100,000 centroids, and most pieces have only a few vertices. If each one clears an array of length 100,000, that is `10^10` steps. The small sample is fast. Give the array the size of the piece, or set only the used entries back to 0.

> [!watch] The answer in an `int`
> In a star with 200,000 leaves every two leaves have distance 2. That makes 19,999,900,000 pairs, about nine times the limit of `int`. Use `long long` for the total and for each product.

### Check yourself

If d=3 and k=7, what complement is needed?

<details class="answer">
<summary>Use the sum equation.</summary>

Four, because `3 + 4 = 7`.

</details>

Why start the frequency array with freq[0]=1?

<details class="answer">
<summary>Include the current centroid.</summary>

It stands for the centroid itself, which can be one end of a path.

</details>

Why are two vertices in different surviving components connected through c?

<details class="answer">
<summary>Removing c separates them.</summary>

Between two vertices of a tree there is only one path, and the components were joined only over `c`.

</details>

If a sorted list has D[l]+D[r]<=K, how many pairs with l remain?

<details class="answer">
<summary>All intermediate values are smaller.</summary>

`r - l`. All partners between `l` and `r` are smaller than `D[r]`, so they fit as well.

</details>

Why is k1-1 used at the lower threshold?

<details class="answer">
<summary>The requested interval is inclusive.</summary>

Only the lengths strictly below `k1` must go. The length `k1` itself belongs to the answer.

</details>

What is the answer for k=0 with distinct endpoints?

<details class="answer">
<summary>Zero-edge paths do not connect different vertices.</summary>

Zero. Two different vertices are at least one edge apart.

</details>

Why does each pair belong to one centroid level?

<details class="answer">
<summary>Find the first separating centroid.</summary>

Before that level both are in the same piece. The first centroid that separates them handles the pair, and afterwards no piece contains both.

</details>

### Change one thing

Set exact k=3 for the seven-vertex example. The centroid's branches contain three distance-one vertices and three distance-two vertices. Their cross-branch combinations contribute nine minus three same-branch combinations, or six. The smaller components have no distance-three pairs, so the total is six.

### Variants and extensions

For nonnegative weighted edges, a sorted-distance range method works with weighted distances and a suitably wide integer type. An exact-length frequency array indexed by distance may be too large; use sparse frequency maps or another suitable counter. The separation and inclusion-exclusion proofs remain valid.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: TR-08/03.trace.md}}

### Quick recap

Assign every endpoint pair to its first separating centroid. Count exact complements across distinct branches before inserting. For a range, subtract the same-branch candidate sums from the combined candidate sums, using two thresholds and sorted two-pointer counting.
