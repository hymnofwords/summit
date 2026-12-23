---
id: CON-07.02
title: "The snippet checklist (DSU, BIT, segment tree, modpow, nCr, Dijkstra) written from memory and te"
level: L4
hard: false
prereqs: [CON-07.01]
cues: ["the snippet checklist (DSU, BIT, segment tree, modpow, nCr, Dijk"]
---

> [!story]
> During a contest you recognise a problem that needs a disjoint-set structure. You find a familiar snippet and copy it. A sample passes, but a later case fails because your input vertices are numbered from one and the snippet assumes zero-based indices. The library was useful. The missing step was matching the snippet's contract to the problem. Build a small collection of routines that you can reconstruct, explain and test from memory, then use each with its preconditions visible.

### The picture

> [!picture] A labelled toolbox
> A torque wrench, screwdriver and spanner each have a job and a safe operating range. You practise using them before a repair. The label on each tool explains what it accepts and what it guarantees. A programming snippet should have the same kind of label: purpose, interface, assumptions, complexity and a minimal self-test.
>
> | In the situation | In the method |
> |---|---|
> | tool | reusable function or data structure |
> | operating range | input and numeric preconditions |
> | tool's job | guarantees and output |
> | practice repair | small independently checked test |

![Six tools, each with an explicit contract and a tiny test: DSU, Fenwick, segment tree, modpow, nCr and Dijkstra.](img/02.svg)

### The idea in plain words

A snippet is a small reusable implementation with a documented contract. Learn the invariant first. Then write it from memory, test it against an independent small example, and compare your implementation with the known version. Keep the library coherent: one index convention where possible, explicit units and fixed or parameterised moduli that match the intended tasks.

The following checklist revisits six high-value tools. The implementations use zero-based item indices and half-open ranges where appropriate. Some of the full lessons are later ideas, such as Fenwick trees in [[DS-07]] (L4). You can learn the contract here and return to the complete treatment when it is ready.

### A tiny example by hand

| Tool | A minimal check |
|---|---|
| DSU | join 0,1 in three components; 0 and 1 connected, 2 separate |
| Fenwick | values 3,1,4; prefix(2)=4; add 2 to index 1; prefix(2)=6 |
| Segment sum | values 3,1,4; range(1,3)=5; set index 1 to 9; range(1,3)=13 |
| modpow | 3^5 modulo 1,000,000,007 = 243 |
| nCr | C(5,2)=10; C(5,0)=1 |
| Dijkstra | edges 0→1 weight 5, 0→2 weight 1, 2→1 weight 2; distance 0→1=3 |

> [!pause] Which of these checks depend on an indexing convention?
> Look especially at the endpoints of the range requests.

For both range structures, the right boundary is excluded. Prefix(2) covers indices zero and one. Range(1,3) covers indices one and two. An inclusive interpretation gives a different answer or accesses beyond the array.

### The precise version

**1. Disjoint set union**

DSU maintains disjoint groups under merge operations. Each item has a parent; roots represent components. Find follows parent links to the root, compressing the path. Join attaches one root to another, using component sizes to keep trees shallow.

{{code: CON-07/snippets.hpp region=dsu}}

The constructor takes n items indexed zero through n-1. Find expects a valid index. Join returns true only when it merges different components. The size stored at a root is the number of items in that component. Do not read a nonroot size as a component size. Path compression plus union by size gives near-constant amortised operations. The structure does not support splitting or deleting arbitrary connections.

**2. Fenwick tree for sums**

A Fenwick tree stores sums of blocks determined by the lowest set bit of internal positive indices. Our interface makes item indices zero-based, while internally add starts at index+1. Prefix(r) returns the sum of the first r values. Range(l,r) returns prefix(r)-prefix(l).

{{code: CON-07/snippets.hpp region=bit}}

Require 0<=index<n for updates and 0<=l<=r<=n for range queries. Add takes a delta, not a replacement value. To replace an element, retain its old value and add new-old. Negative values are allowed for sums. If you later implement a prefix-search routine using monotonic sums, that routine has stronger conditions.

**3. Iterative segment tree**

The tree stores a power-of-two padded array. Leaves represent individual values, and each internal node stores the sum of its two children. Set changes a leaf then recomputes ancestors. Range decomposes [l,r) into disjoint tree segments and adds them.

{{code: CON-07/snippets.hpp region=segment}}

Require n>=1, valid indices and representable total sums. The padding is zero, the identity for addition. For maximum queries, the identity must instead be an appropriate negative infinity. For noncommutative operations, the order of combining left and right pieces matters; this sum-specific routine cannot be copied blindly for such operations.

**4. Modular exponentiation**

Calculate a^e modulo a fixed prime by repeated squaring. Maintain a result for the processed exponent bits and a base representing the current power. When the lowest exponent bit is set, multiply the result by the base and reduce modulo the modulus; square the base and halve the exponent.

{{code: CON-07/snippets.hpp region=modpow}}

Exponent must be nonnegative. The code normalises negative bases. With modulus 1,000,000,007, the product of two reduced residues fits signed 64-bit. A different large modulus may require wider multiplication. Exponent zero returns one modulo this modulus, even when the base is zero, which is the conventional empty product used here.

**5. Binomial coefficients modulo a prime**

For prime modulus p and precomputed limit N is less than p, factorials of positions up to N are nonzero modulo p and have multiplicative inverses. Fermat's little theorem provides inverse(a)=a^(p-2) mod p for nonzero a. Use one exponentiation for inverse factorial N!, then derive earlier inverse factorials by multiplication.

{{code: CON-07/snippets.hpp region=ncr}}

Get(n,k) returns zero when k is outside 0..n. Otherwise n must be within the precomputed range and nonnegative. The constructor requires N>=0 and N is less than MOD. If n is at least MOD, factorial eventually becomes zero modulo MOD, so the formula cannot be used with this inverse table. Composite moduli also need different methods.

**6. Dijkstra's shortest paths**

The priority queue contains candidate distances and vertices, ordered by smallest distance. Start with distance zero to the source. Extract a candidate; ignore it if it no longer equals the best known value for its vertex. Relax outgoing edges using a better candidate distance.

{{code: CON-07/snippets.hpp region=shortest}}

All edge weights must be nonnegative. The graph uses zero-based vertices. Unreachable vertices retain INF. The finite distances you need must be strictly below INF, otherwise the sentinel representation cannot distinguish them. The code avoids overflowing the addition by skipping candidates at or beyond that bound. Convert INF to any output sentinel required by the statement.

### Why it works

Each snippet preserves an invariant. DSU parent links form rooted trees representing equivalence classes. Joining different roots merges exactly two classes, and path compression changes representation without changing membership.

A Fenwick tree stores the sum of a block ending at each positive internal index. Adding at a position updates precisely the blocks containing that position. Prefix(r) repeatedly removes the lowest set bit of r, visiting disjoint blocks whose union is the first r positions. Subtract two prefix sums to obtain a range.

A segment tree node stores the sum of its descendants. Recomputing a path after a leaf change restores the invariant on that path; all unrelated nodes remain correct. The range traversal selects only disjoint pieces of the requested interval. Their union gives the whole interval.

Modular exponentiation uses the invariant result*base^remaining equals the original power modulo MOD. If the remaining exponent is odd, transferring one base factor to result makes the remaining exponent even. Squaring the base and halving an even exponent preserve the product. Termination occurs when the exponent reaches zero. Factorial combinations then follow the formula n!/(k!(n-k)!), interpreted as multiplying modular inverses under the stated prime and nonzero conditions.

Dijkstra's correctness depends on nonnegative weights. When the smallest unsettled candidate is extracted, a better route through an unsettled vertex would have to reach that vertex at a distance no smaller than the current candidate, then add a nonnegative edge cost. Thus it cannot produce a strictly smaller route to the extracted vertex. This justifies finalising its best distance; stale queue entries are discarded.

These short proofs are reminders. Rebuild each one by tracing a small input before relying on the implementation.

### What it costs

| Tool | Time | Storage |
|---|---|---|
| DSU | near-constant amortised find/join | O(n) |
| Fenwick | O(log n) update or query | O(n) |
| Segment sum | O(log n) update or query | O(n) |
| modpow | O(log e) for exponent e>=1 | O(1) |
| nCr | O(N+log p) preparation, O(1) query | O(N) |
| Dijkstra | O((n+m) log(n+m)) with lazy heap entries | O(n+m) |

For very small tasks, a loop or a sort may be easier than importing a structure. The choice should follow the actual operations. Fenwick handles additive prefix sums compactly. Segment trees support a wider class of associative range operations with suitable identity and composition. DSU handles connectivity under merges. Dijkstra handles nonnegative shortest paths.

### Example problem E1: Connect and bill

There are four devices, initially isolated, with balances 3,1,4,2. The network adds an edge between devices 0 and 1. DSU confirms they are now connected. It tells you nothing about the balance on device 2.

A separate task asks for the total balance on devices [1,4), which is 1+4+2=7. Use a Fenwick or segment sum query. After setting device 1's balance to nine, the new total is 9+4+2=15. With Fenwick add a delta of eight; with the segment structure set the leaf to nine.

The snippet contracts explain the difference. Passing nine as the Fenwick delta would make the balance ten, giving total sixteen instead of fifteen. Passing a delta of eight to segment set would overwrite the leaf with eight, giving fourteen. Both implementations can be correct while the call site uses the wrong meaning.

### Example problem E2: Reconstruct a snippet

Pretend you have forgotten modular exponentiation. Derive it from the invariant. To calculate 5^6, begin result=1, base=5, exponent=6. Square the base to 25 and halve exponent to 3. Since it is odd, multiply the result by 25. Square base to 625 and halve exponent to 1. Multiply result by 625, obtaining 15,625, then finish at zero exponent.

Reproduce this argument with modular reduction after each multiplication. Compare a new implementation against a slow loop multiplying by the original base e times for small exponents. Include zero, one and negative base tests. This exercises both the arithmetic and the stopping rule rather than relying on memorised code.

For Dijkstra, use a triangle whose direct edge is heavier than a two-edge alternative, an isolated vertex, parallel edges, and zero-weight edges. For nCr, compare small results with Pascal's recurrence rather than the same factorial formula. Independent checks protect against shared errors.

### Where the picture breaks

A physical tool remains the same each time you use it. A programming snippet may change when you alter the modulus, merge operation or index convention. Any such change needs a fresh correctness check. A passing test for sum segments does not establish the correctness of an arbitrary maximum or string-composition version.

### Mistakes and misconceptions

> [!watch] Mixing up the first index
> Your union-find counts from 0 to `n − 1`, the input from 1 to `n`. `join(1, n)` then writes behind the array. Subtract 1 **once**, directly while reading, and use only the inner numbers after that.

> [!watch] Mixing up "add" and "set"
> A Fenwick tree adds: to turn 3 into 5 you must add 2. If you pass 5, the element is 8. The segment tree in the list sets. Write beside each function what its argument means.

> [!watch] A 0 as the start for a maximum
> You turn the sum tree into a maximum tree and leave the neutral element 0. For the values −5 and −2 the answer is 0, which does not occur at all. For the maximum it must be the smallest possible value.

> [!watch] Inverse factorials when `n` reaches the prime
> For `p = 7` and `n = 7`, `7!` is 0, and 0 has no inverse. All values of the table become 0, and every binomial too. The snippet is valid only for `n < p`. For small primes use Lucas.

> [!watch] Taking the remainder too late
> `a * b % mod` with `int` factors near 10^9 overflows in the product. The remainder of a wrong number is wrong. One factor must be a `long long` before you multiply.

> [!watch] Dijkstra with negative edges
> With `0-1` of 2, `0-2` of 3 and `2-1` of -2, vertex 1 is finished at 2. The way over 2 costs 1. The method relies on "later ways are longer", which negative edges break. Use Bellman–Ford.

> [!watch] Believing the snippet makes the solution right
> The segment tree has passed 10,000 tests. In the task it still gives wrong answers, because you hand over `r` instead of `r + 1`. The snippet is tested, the **call** is not. Run the sample, and one case with a range up to the end.

### Check yourself

What does DSU join return?

<details class="answer">
<summary>New merge</summary>

True if different components were joined.

</details>

How does Fenwick replace value a by b?

<details class="answer">
<summary>Apply a delta</summary>

Add `b - a` at this index, since the tree can only add.

</details>

What does range(l,r) exclude?

<details class="answer">
<summary>Half-open contract</summary>

The item at `r`: the range runs from `l` to `r - 1`.

</details>

Why can the inverse factorial table fail at n is at least MOD?

<details class="answer">
<summary>A zero factorial residue</summary>

n! contains the prime modulus as a factor and has no inverse.

</details>

Why skip a stale Dijkstra candidate?

<details class="answer">
<summary>Compare best known distance</summary>

It belongs to an older, longer distance. The vertex was already handled with a better one, and going through its edges again only costs time.

</details>

What should you do after changing a snippet's interface?

<details class="answer">
<summary>Re-establish its contract</summary>

Run the test again, with the border cases. A snippet is checked only in the form in which it was tested; "only one parameter more" is a new program.

</details>

### Change one thing

Change the segment-sum problem to a range minimum. The combine operation becomes min and the padding identity becomes a sufficiently large value. Rework the query and initialisation accordingly; merely replacing addition in one line is insufficient.

### Variants and extensions

As the library grows, keep a small self-test driver per reusable contract. A general-purpose segment tree can accept a combine function and identity, but the resulting abstraction still needs a proof and representative tests for each operation.

### Verified program outputs

Here is what the finished program printed on some small cases. The input column shows the values in the order the program reads them.

{{trace: CON-07/02.trace.md}}

### Quick recap

Rebuild six essential routines from their invariants, state their preconditions, and verify them independently. Reuse a snippet only when the problem fits its contract.
