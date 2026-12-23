---
id: TR-09.03
title: "Centroid decomposition with updates"
level: L7
hard: true
prereqs: [TR-09.02]
cues: ["centroid decomposition with updates"]
---

> [!story]
> A rescue system can toggle stations active and inactive. Previously a centroid hierarchy let us find the nearest active station. Now the operator wants the sum of distances from the queried village to all currently active stations, perhaps to estimate total transport effort. Taking a minimum across centroid ancestors no longer works. We need to sum contributions while preventing one station from being counted at several ancestor centroids.

### The picture

> [!picture]
> Imagine district offices compiling transport reports. A village consults the offices along its responsibility hierarchy. Each office reports the total cost of reaching its active stations through the office. But a child district will report the stations it contains separately. Subtract that child district's contribution from the parent report before adding the child report.
>
> | In the situation | In the method |
> |---|---|
> | District office | Centroid ancestor c |
> | Number of active stations | cnt[c] |
> | Total station-to-office distances | sum[c] |
> | Child district's share | subcnt and subsum stored for the next centroid child |

![Totals contributed by an ancestor component are corrected by subtracting the query's own child component.](img/03.svg)

### The idea in plain words

We can maintain more than a nearest marked distance at each centroid. Store how many marked vertices belong to its decomposition component and the sum of their distances to that centroid. If a query vertex u has distance d to c, the sum of route lengths from u through c to those marked vertices is sum[c]+cnt[c]*d.

However, routing every connection through c can be wrong for vertices in u's own remaining component after removing c. Some of those true paths avoid c. We want to count only marked vertices that were separated from u at c, plus c itself if it is marked.

The centroid ancestor records for u are ordered from the first centroid to u's own centroid. If c is not the final ancestor, the next centroid child describes precisely the surviving component that contains u. Store a separate count and distance sum for that child component, measured relative to its centroid parent c.

When querying at c, subtract that child component's estimated contribution. Continue to the smaller component. The marked vertices excluded at one level are handled later, when they split from u.

Each toggle updates these totals along the vertex's ancestor list. Unlike a minimum that needs a multiset for deletions, sums and counts can be decreased directly.

### A tiny example by hand

Use the seven-vertex original tree from TR-08. Its first centroid is 2. Removing 2 leaves {0,1}, {3}, and {4,5,6}. Their next centroids are 0,3,4. The centroid ancestors of 6 are [(2,2),(4,1),(6,0)], with original distances.

Mark vertices 0 and 5. Centroid 2 receives count two and distance sum four because both marked vertices are distance two from it.

For child component 0 under centroid 2, store subcnt[0]=1 and subsum[0]=2: the marked vertex 0 lies in that component and is distance two from its parent centroid 2. For child component 4 under centroid 2, store subcnt[4]=1 and subsum[4]=2, from marked vertex 5.

At centroid 4, count is one and sum is one, because marked vertex 5 is one edge from it. For child centroid 5, subcnt[5]=1 and subsum[5]=1, measured relative to 4.

Now query vertex 6.

At centroid 2, d=2. Its raw total is 4+2*2=8. Subtract the same-component share through child 4, equal to 2+1*2=4. The corrected contribution is four, the distance from 6 to marked vertex 0.

At centroid 4, d=1. Its raw total is 1+1*1=2. The next child in u's list is 6, which has no marked vertices. Subtract zero. This contributes two, the distance from 6 to marked vertex 5.

At centroid 6, count and sum are zero. The final answer is four plus two, or six.

| Ancestor c | Raw sum | Same-child subtraction | Contribution |
|---|---:|---:|---:|
| 2 | 8 | 4 | 4 |
| 4 | 2 | 0 | 2 |
| 6 | 0 | 0 | 0 |

Toggle vertex 0 off. Its contributions to centroid 2 and centroid 0, and to the component summary under 2, are removed. Query 6 now returns two.

> [!pause] What does the query at 6 return when no vertices are marked?

Zero, because the sum over an empty marked set is zero. This differs from the earlier nearest-station task, which returns -1 when no station is available.

### The precise version

Use the decomposition's anc[u] lists, in order from the root centroid to u. For centroid c, cnt[c] counts currently marked vertices in its decomposition component, and sum[c] sums their original distances to c.

For every non-root centroid child h of c, subcnt[h] counts marked vertices in h's component, while subsum[h] sums their original distances to c, the parent centroid. Note the coordinate: subsum[h] is measured to c, rather than to h.

Initially all totals are zero. Maintain marked[u]. To toggle u, delta is +1 if it was unmarked and -1 if it was marked. For every record (c,d) at index i of anc[u], add delta to cnt[c] and delta*d to sum[c]. If the next record exists, let h be its centroid label. Add delta to subcnt[h] and delta*d to subsum[h].

To query u, loop over the same list. Add sum[c]+cnt[c]*d. If a next centroid h exists, subtract subsum[h]+subcnt[h]*d. Continue until the last record, whose entire contribution may be used.

All counts and aggregate sums use signed long long. The Boolean marked status prevents removing contributions that were never inserted.

### Why the component totals remain correct

By construction, anc[x] contains precisely the centroids selected while x belonged to their live components. Thus x belongs to the decomposition component of c exactly when c occurs in anc[x].

When a currently unmarked x is activated, the toggle loop increases cnt[c] and sum[c] at precisely those centroids by one and dist(c,x). For a removal, it performs the inverse. This maintains the stated invariant.

When there is a next centroid h after c in that list, x belongs to the particular surviving component of c represented by h. Updating subcnt[h] and subsum[h] with the current distance d=dist(c,x) records exactly its contribution to that child component measured from c. No other component of c contains x.

> [!picture]
> Think of a parent office's register as containing all its child offices' entries. Each child office keeps an additional subtotal measured in the parent's coordinate system. A caller subtracts the subtotal belonging to its own child office and descends into that office.
>
> | Register | Contents |
> |---|---|
> | cnt[c], sum[c] | Entire component, distances to c |
> | subcnt[h], subsum[h] | h's component, still distances to c |
> | Difference | Stations outside the query's child component |

### Why the query is correct

Fix a query vertex u and an active marked vertex x. Follow the decomposition ancestor list of u. At an ancestor c, if x is outside c's component, it contributes nothing to the stored totals. If x lies in the same surviving component as u, it contributes to both the raw total and the corresponding child subtotal. The subtraction cancels its contribution exactly.

Let c be the first separating centroid of the pair u and x, or the first centroid equal to either endpoint. At that level, x belongs to c's component but does not belong to the surviving component containing u, unless u itself is c and there is no further child component. Thus x's contribution is retained.

The original path from u to x passes through c, so dist(u,c)+dist(c,x)=dist(u,x). The retained contribution is exactly the true distance.

At every subsequent ancestor in u's list, x is outside the smaller component containing u, so it cannot contribute again. Consequently each marked vertex contributes exactly one true distance. Summing over all active x gives the desired answer.

The case u=x is included at c=u. Its distance is zero, so retaining this station contributes zero, as required.

> [!pause] What if we subtract sum[h] instead of subsum[h] at centroid c?

sum[h] measures distances to h. The raw total was measured via c. These quantities use different coordinate origins, so the two contributions do not cancel. The child correction must be measured relative to c.

### What it costs

Constructing the centroid decomposition and its cached ancestor-distance lists takes O(n log n) time and memory. The additional count and sum arrays use O(n) storage.

A toggle visits O(log n) ancestor records. Each step performs a constant number of signed additions. Therefore toggling takes O(log n) time. A query also takes O(log n), because every record requires only additions, multiplications and at most one subtraction. This is faster per update than deletion-aware nearest-marked queries using multisets, which require logarithmic ordered-container operations per ancestor.

The distance sum can be as large as n*(n-1) for a query, within signed 64-bit range for n<=200,000. The intermediate raw total through a centroid can be greater than the true total because it includes detours, but every distance to a centroid is at most n-1, and each candidate distance sum per marked vertex is at most 2(n-1). The stored values and intermediate products comfortably fit long long here.

For weighted edges, check the maximum weighted distance times the maximum number of marked vertices. With large edge lengths, larger arithmetic may be necessary.

### C++20 code

{{code: TR-08/centroid.hpp region=build}}

The earlier construction orders every anc[u] list from initial centroid down to u itself. Consecutive entries are a direct centroid parent-child relationship, representing nested components. Original distances are recorded before recursing.

{{code: TR-09/advanced.hpp region=centroid_sum}}

MarkDistances stores four arrays and a marked status vector. The toggle method chooses a signed increment from the old status, flips the Boolean, and visits every record. The current centroid receives the total contribution. The next centroid label indexes the child-component correction, but the current distance d is stored there.

The query method revisits the same record sequence. It adds the raw count-times-distance expression and the stored sums. When a next record exists, subtract its component's corresponding raw expression. The final record does not have a child correction.

### Example problem E1

A transport service receives commands toggling whether a depot is active and queries asking for the sum of distances from a location to all active depots. Every road has unit length and the tree remains fixed.

Build CentroidTree from the original edges. Instantiate MarkDistances. A toggle calls its toggle method, while a sum request calls query.

Consider a star with centre 0 and leaves 1,2,3. Activate leaves 1 and 2. Querying the centre returns 1+1=2. Querying leaf 3 returns 2+2=4. Querying leaf 1 returns 0+2=2. After deactivating leaf 2, querying leaf 1 returns zero and querying leaf 3 returns two.

This test verifies self-distance, equal-distance stations, deletion and cancellation of the query's own containing branch.

Consider a chain with n vertices. Mark both endpoints. From position u, the distances to the endpoints add to u+(n-1-u)=n-1, constant for every query vertex. If the last endpoint is deactivated, the sum becomes u. On a maximum-sized chain, these formulas provide a simple independent expected-answer check.

### Other additive centroid summaries

If the required sum weights every marked vertex x by a fixed signed weight w[x], maintain total weight and weighted distance sum instead of count and distance sum. On activation add w[x] and w[x]*dist(c,x); on deactivation subtract them. The same partition argument works because each marked vertex's contribution is additive.

For a query counting marked vertices within a distance D of u, the complement subtraction still applies, but now each ancestor needs counts of distances <= D-dist(u,c). Ordered distance lists with Fenwick trees or other count structures can maintain those queries. Their per-record lookups and updates can add another logarithmic factor.

For a maximum or minimum that cannot be subtracted, the component-correction approach needs different summary structures. The nearest-marked proof used safe upper bounds and an exact witness; it did not rely on subtracting minima.



### Where the picture breaks

The office subtotal analogy works for additive quantities, where a subgroup's contribution can be removed exactly. A minimum cannot be corrected by subtracting another minimum. The query also relies on the original distances and the first-separating-centroid property of trees.

### Mistakes and misconceptions

> [!watch] Adding the totals of all levels
> A station near `u` is counted at every centroid that lies above both: at the first one correctly, at the next one with a detour. Subtract at each level the part that comes from the **same** branch as `u`.

> [!watch] Measuring the correction to the wrong centre
> At centre `c` you want to remove the stations that lie in the same part `h` as the query. At `c` they were added with their distance to `c`. If `subsum[h]` holds their distances to `h`, you subtract another number, and a remainder stays. Store the distance to the **parent** centre.

> [!watch] Storing one correction per centre
> Centre 2 has three parts: {0, 1}, {3} and {4, 5, 6}. For a query in the last part you must remove only its stations. A correction stored at `c` mixes all three. Store it under the next centre `h`, which names the part.

> [!watch] Correcting at the last level as well
> On the way from the top centre to `u`, a correction is needed whenever a next centre follows. At `u` itself nothing follows. If you subtract there too, you remove stations that nobody counted twice, and the sum may become negative.

> [!watch] Using the depth in the centroid tree as distance
> For vertex 6 the centres are 2, 4 and 6, with the distances 2, 1 and 0 in the original tree. The levels are 0, 1 and 2. Neighbouring levels may be many roads apart. Store the true distance for each vertex and level.

> [!watch] Forgetting to take a station out again
> When a station closes, the counts and sums at all its centres still contain it, and later answers are too large. Closing is the same walk as opening with `delta = -1`: subtract 1 from the count and the distance from the sum.

> [!watch] Distances in `int`
> 100,000 active vertices at one end of a chain of 200,000: the sum of their distances reaches about 10^10. Each single distance is small, the sum is not. Use `long long` for all totals.

### Check yourself

What does cnt[c] count?

<details class="answer">
<summary>Look at component membership.</summary>

The marked vertices in the part that `c` was the centre of, that is, those with `c` in their list of centres.

</details>

What coordinate does subsum[h] use?

<details class="answer">
<summary>Think of its parent report.</summary>

The distances to the parent centre of `h`, because that is where the double counting happened.

</details>

What is the raw contribution at c if d=3, cnt=4 and sum=10?

<details class="answer">
<summary>Add count times d.</summary>

22: `4 · 3 + 10`. Each of the 4 routes first runs the 3 roads to `c`.

</details>

Why subtract the next child component?

<details class="answer">
<summary>It still contains the queried vertex.</summary>

Those stations lie in the same branch as the query vertex. The way over the centroid `c` would be a detour for them. They are counted at a deeper centroid, with their true distance.

</details>

When is a marked vertex counted?

<details class="answer">
<summary>Find the first separation.</summary>

At the first centroid (from below) whose component contains both, that is, where the two are separated or one of them is the centroid itself. There the path really runs over the centroid.

</details>

What is the answer with no marked vertices?

<details class="answer">
<summary>Empty sum.</summary>

Zero. All counts and sums are 0, so nothing is added.

</details>

Why can updates run in O(log n) without multisets?

<details class="answer">
<summary>The totals are additive.</summary>

Each centroid stores only a count and a sum. Switching a vertex on or off adds or subtracts one term there. A multiset is needed only for a minimum, which cannot be subtracted.

</details>

### Change one thing

In the seven-vertex example, mark vertices 0,5 and 6. Query 6. The distances are four, two and zero, giving six. Deactivating 0 changes the result to two. Marking the query vertex itself contributes exactly zero.

### Variants and extensions

For weighted marked stations, replace counts by total weights and distance sums by weighted distance sums. For threshold counts, maintain per-centroid and per-child distance distributions rather than single totals, and account for the additional order-statistics operations.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: TR-09/03.trace.md}}

### Quick recap

Maintain total marked counts and distance sums at centroid ancestors, plus child-component corrections measured to the parent centroid. At query time subtract the same-child share at every level so every active vertex contributes its exact distance at its first separating centroid.
