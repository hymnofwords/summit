---
id: GR-07.06
title: "Cycle lengths and distances"
level: L5
hard: false
prereqs: [GR-07.05]
cues: ["cycle lengths and distances"]
---

> [!story]
> A robot follows a compulsory arrow at each location. The map contains loops, and a long series of arrows may feed into each loop. A query asks where the robot will be after an enormous number of jumps, or how soon it can reach a particular location. Following every jump individually would be far too slow.

### The picture

> [!picture]
> Represent each tail vertex by its depth before entering its cycle. Assign consecutive positions to cycle vertices along the forward direction. Binary lifting stores where a vertex goes after powers of two jumps; cycle positions give distances around the loop.
>
> | In the situation | In the method |
> |---|---|
> | Robot position | Vertex |
> | Number of moves to loop | Depth |
> | Location where loop begins | Entry |
> | Index along clockwise loop | Cycle position |
> | Shortcut of 2^j moves | Binary lifting table |

![Tail depths, cycle positions and doubling shortcuts for successor queries.](img/06.svg)

### The idea in plain words

The previous lesson computed the structure of every functional graph component. Now we use that information to answer queries quickly. There are two common questions. The first asks for the vertex reached after k jumps from a given start. The second asks for the least number of jumps needed to reach a target, or whether that target can ever be reached.

Since each vertex has exactly one successor, there is exactly one orbit from a particular start. We do not choose among paths as in a shortest-path graph with many outgoing edges. The challenge is to avoid repeatedly following a potentially very long sequence.

A useful general tool is **binary lifting**. If we know where to arrive after 2^j jumps from every vertex, we can combine those shortcuts according to the bits of k. For example, 13 jumps are 8+4+1 jumps. Applying the shortcut for eight jumps, then four, then one gets to exactly the same state as thirteen individual successor applications.

A different shortcut comes from the cycle structure. If the start takes d jumps to enter a cycle of length L, then after d jumps the subsequent position depends only on the remainder of k-d modulo L. We can use this to answer cycle-target distance queries with simple arithmetic. For targets on tails, the depth values tell us precisely how many jumps are required if the target is reachable at all.

### A tiny example by hand

Use next=[1,2,3,1,2,4,6] again. Its nontrivial cycle is 1→2→3→1. Assign positions 0,1,2 to those vertices. Vertex 5 enters the cycle at vertex 2 after two jumps through 4.

Consider the query asking for the vertex after 11 jumps from 5. The first two jumps are 5→4→2. There are nine jumps remaining on a cycle of length three. Nine modulo three is zero, so the answer is 2. We could also combine binary shortcuts of lengths 8,2,1. The repeated sequence makes both calculations agree.

For distance from 5 to 3, the start has depth two and entry 2. The target has position two while the entry has position one. One jump along the cycle leads to 3. Thus the total distance is 2+1=3.

For distance from 5 to 1, the entry position is one and the target position is zero. The raw difference is -1, so add the cycle length three and take modulo three. Two cycle jumps are required, yielding 2+2=4.

What about 0 to 4? Both eventually reach the same cycle, but vertex 0 enters at 1 while vertex 4 lies on another tail. Once an orbit enters a cycle, it cannot leave that cycle for a tail. The distance is impossible. In fact both vertices have depth one. The only way to travel between two equal-depth tail vertices would be zero jumps, which cannot change the vertex ID.

| Query | Result | Reason |
|---|---:|---|
| 5 to 4 | 1 | Tail successor |
| 5 to 3 | 3 | Two tail jumps, one cycle jump |
| 5 to 1 | 4 | Two tail jumps, two cyclic steps |
| 0 to 4 | -1 | Different tail branches |
| 2 to 2 | 0 | Already at target |
| 0 to 6 | -1 | Different cycle components |

> [!pause] Starting from 3, can the robot ever reach 5, even after a million jumps?

No. Vertex 3 is already on the cycle. All future successors stay on the cycle, whereas vertex 5 has positive depth. Sharing a component ID only tells us that two states eventually visit the same cycle; it does not establish mutual reachability.

### The precise version

Build an array up[j][u] giving the vertex reached after exactly 2^j jumps from u. The base layer up[0][u] is next[u], one jump. Each higher layer composes two shortcuts from the previous layer:

$$up[j][u]=up[j-1][up[j-1][u]].$$

For a query k, begin at u and examine the binary digits of k. Whenever bit j is set, replace the current vertex by up[j][current]. This computes exactly k jumps, because the bit values sum to k and following a deterministic successor for a jumps then b jumps is the same as making a+b jumps.

The reference table has 64 levels and accepts an unsigned 64-bit number of jumps. For constraints k≤10^18, 60 levels would also suffice because 10^18 is below 2^60. When k is known to be smaller, allocate only the number of levels needed to save memory. The supplied example always builds 64 levels to support the complete unsigned 64-bit range.

For minimum-distance queries from u to v, first compare their component IDs from the functional decomposition. If they differ, their eventual cycles differ, and v cannot occur on the orbit from u. Return -1.

If v is on a tail, meaning depth[v]>0, any route reaching v must do so before entering the cycle. Along every tail step, the depth decreases by exactly one. Therefore the only possible number of jumps is d=depth[u]-depth[v]. If d is negative, return -1. Otherwise compute jump(u,d) and test whether it equals v. Equality yields distance d; inequality yields -1 because no other step count can reach that tail depth before entering the cycle.

If v is a cycle vertex, then depth[v]=0. Vertex u enters its eventual cycle at e=entry[u]. Because the component IDs agree, e and v are on the same directed cycle. Let L=length[u]. The number of forward cycle steps from e to v is

$$r=(position[v]-position[e]+L)\bmod L.$$

The total distance is depth[u]+r. Adding L before modulo makes the numerator nonnegative because both positions lie between zero and L-1. If u is already on the cycle, depth[u]=0 and entry[u]=u, so the same formula works without a special case.

### Why it works

For binary lifting, induction on j proves the table formula. The base j=0 is one application of next, equal to 2^0 jumps. Assume a layer j-1 correctly represents 2^(j-1) jumps. Applying that layer from u gives the intermediate state after those jumps, and applying the same layer to the intermediate state takes another 2^(j-1) jumps. Together they are 2^j, proving the recurrence.

For a query, maintain the invariant that the current vertex is the result of all jumps represented by the already processed set bits. Initially no jumps have been processed. If a bit is zero, the state stays the same; if it is one, the shortcut advances by precisely that number of jumps. Once every bit has been considered, the total advancement is exactly k.

For distance queries, different component IDs are impossible because if the orbit of u contains v, their future sequences coincide from that occurrence onward and they reach the same eventual cycle. Thus the component check is necessary.

For a tail target, before reaching the cycle, every step reduces depth by one. Afterwards the depth stays zero forever. Consequently a particular positive target depth can occur at most once along the orbit. The difference of depths determines the only candidate jump count. Testing the actual resulting vertex distinguishes different branches reaching the same cycle.

For a cycle target, the orbit from u reaches e after depth[u] jumps. Since a cycle advances through every one of its L positions in order and wraps around, the target is reached after exactly r steps for the first time on that cycle, with 0≤r<L. Any other visit to v occurs r plus a positive multiple of L steps after entry. A cycle target cannot be reached during the tail before entry. Therefore depth[u]+r is the minimum number of jumps reaching it.

This also explains the zero-distance result when u=v, even if u lies on a cycle. The shortest required number of jumps is zero; a request for the shortest positive return time would need separate handling.

### What it costs

Functional metadata takes O(n) time and memory, as established in lesson 5. With B lifting levels, the table costs O(nB) time and memory to build. A jump query uses O(B) time. A distance query involving a tail target also uses O(B) time because it requires one jump. A distance query with a cycle target uses O(1) arithmetic after the preprocessing.

Since the reference uses B=64, it stores 64 integers per vertex in the table. For n=200,000, that is 12,800,000 integers, approximately 51.2 MB before vector overhead. Check the memory limit when selecting the number of levels. If distance queries are the only requirement, every candidate jump count is smaller than n, so approximately log2(n)+1 levels suffice. A problem asking for enormous k values needs enough levels for those values, or an implementation exploiting the cycle directly.

The table uses unsigned 64-bit k. An ordinary 32-bit integer or a signed shift by 63 can cause overflow or undefined behaviour. Reading the query in the proper type and shifting it right is a straightforward way to inspect bits safely.

### C++20 code

The implementation provides a Jumps object and a distance_to helper taking the previously computed metadata.

{{code: GR-07/components.hpp region=jumps}}

The component data is built by the function below. In particular, position is -1 for noncycle vertices, and entry points to a real cycle vertex.

{{code: GR-07/components.hpp region=functional}}

In the tail-target case, the code checks that d is nonnegative before converting it to the unsigned input type of the jump function. Without that check, a negative difference would become a huge unsigned number and could produce an irrelevant cycle position rather than reliably rejecting the query.

In the cycle case, do not use position[u] when u may be a tail vertex. Use the position of entry[u]. The stored component ID for both vertices guarantees their cycle lengths refer to the same cycle, so the modulo computation uses a common L.

### Example problem E1

**Robot travel queries.** Given a functional graph on n locations and q pairs of locations u,v, return the smallest number of jumps needed to go from u to v, or -1 if the target is unreachable.

Precompute the structure and binary lifting. Each query first checks component IDs. An unreachable tail from a different branch is detected by the depth difference and one exact jump. A cycle destination in the same component is always reachable; its distance is the tail length plus a cyclic position difference.

On the hand example, queries from 5 to 4,3,1 produce 1,3,4 respectively. The query from 4 to 5 is impossible because depth[4] is smaller than depth[5]. A query from cycle vertex 1 to tail vertex 0 is also impossible. Test both directions of a pair, because directed distances need not be symmetric.

An independent small oracle follows successors from u until the first repeated state. Store the first visit index of every state. If v occurs, report that index; otherwise report -1. Repeat this for every ordered vertex pair of a small random functional graph, and compare all results with the lifting-based implementation.

For huge jump counts, an independent oracle can collect the entire orbit before its first repeat, then directly index the tail or use the remainder within the cycle. This avoids needing to simulate all k steps. Include k=0, exactly the depth, depth plus one, and a very large k near the type's maximum. These cases check the base layer, bit order, tail entry and wraparound all at once.

### Where the picture breaks

The shortcut model assumes a deterministic successor, not a choice of routes. Adding the lengths of two shortcuts works because the second shortcut begins at the state returned by the first. The cycle-position arithmetic measures forward steps along a directed cycle; using an absolute difference would incorrectly assume reverse travel is allowed.

### Mistakes and misconceptions

> [!watch] Filling layer 0 with "zero jumps"
> If `up[0][v] = v`, all higher layers are copies of it, and every query returns its own start. Layer 0 is **one** jump: `up[0][v] = next[v]`. Then layer `j` stands for `2^j` jumps, and `k = 0` uses no layer at all.

> [!watch] Jumping from the start again for each bit
> For `k = 3` on `0→1→2→3`, the bits are 1 and 2. Using `up[0][0] = 1` and then `up[1][0] = 2` ends at 2 instead of 3. The second jump must begin where the first one ended: `v = up[j][v]`.

> [!watch] Taking "same cycle" as "reachable"
> Let `0→2` and `1→2` lead into the loop at 2. Both 0 and 1 belong to cycle 2, but you never get from 0 to 1. Reaching a target on a tail means that it lies on your own way: jump `depth[u] - depth[v]` steps from `u` and check that you stand on `v`.

> [!watch] Letting a negative difference become a huge number
> From a vertex of depth 1 to a target of depth 3 the difference is -2. In `unsigned` that is 4,294,967,294, and the lifting code happily jumps that far. The answer should be "impossible". Compare the depths first, in a signed type, and leave early.

> [!watch] Reading a cycle position for a tail vertex
> Vertex 5 with depth 2 has no place on the cycle, so `position[5]` still holds the initial 0. For the target 3, the program computes the distance as if it had entered at position 0. Walk to the entrance first: distance `= depth[u] + (position[target] - position[entry[u]])`, taken around the cycle.

> [!watch] Forgetting to wrap around
> On the cycle 1, 2, 3 with positions 0, 1, 2, the way from 3 to 1 is one step. `position[1] - position[3]` is `-2`, and C++ gives `-2 % 3 = -2`. Write `(a - b + len) % len`, which gives 1.

> [!watch] Too few layers for the largest `k`
> With 20 layers you can jump up to `2^20 - 1`, about a million steps. For `k = 10^9` the higher bits are dropped without any message and the vertex is wrong. `10^9 < 2^30` needs 30 layers, `10^18` needs 60. Derive the number from the limit in the statement.

### Check yourself

What does up[3][u] represent?

<details class="answer">
<summary>Think of powers of two.</summary>

The vertex after `2^3 = 8` jumps from `u`. Row `j` always stands for `2^j` jumps, so any number of jumps is put together from its binary digits.

</details>

Why use up[j-1] twice in the recurrence?

<details class="answer">
<summary>Split the jump count.</summary>

`2^j` jumps are twice `2^(j−1)`. The first half leads to a vertex in between, and from **there** the second half starts: `up[j-1][up[j-1][u]]`.

</details>

Does same cycle component guarantee a tail target is reachable?

<details class="answer">
<summary>Compare branches.</summary>

No. The goal may lie on another tail. In a graph with one exit each, after `depth[u] − depth[v]` jumps there is only one possible place. Jump there and compare.

</details>

Can a cycle vertex reach a positive-depth target?

<details class="answer">
<summary>Where do successors stay?</summary>

No. From a cycle you only move around the cycle. A target with positive depth lies on a tail outside it.

</details>

What is the cyclic distance from position 4 to position 1 on length 6?

<details class="answer">
<summary>Wrap forward.</summary>

(1-4+6) mod 6=3.

</details>

What is the minimum distance from u to itself?

<details class="answer">
<summary>Zero jumps are permitted.</summary>

Zero. You are already there. The length of the cycle would be the answer to a different question: the smallest **positive** number of steps back to `u`.

</details>

### Change one thing

If the only operation is a huge kth-successor query, the cycle structure allows reducing k after reaching the entry. When k<depth[u], jump only within the tail. Otherwise enter the cycle and reduce the remaining jump count modulo its length. The lifting table then needs enough levels for at most n jumps, which can substantially reduce memory.

### Variants and extensions

Binary lifting also appears in rooted-tree ancestor and lowest common ancestor problems, where repeated parent applications replace the functional successor. In graphs with weighted transition times instead of unit jumps, additional accumulated weights may be stored alongside each shortcut. For reachability between states that can choose among multiple outgoing transitions, this unique-orbit distance method no longer applies.

{{trace: GR-07/06.trace.md}}

### Quick recap

Build powers-of-two successor shortcuts. To reach a tail target, check that its depth is no larger and verify the unique candidate jump. To reach a cycle target in the same component, add the start's tail depth to the forward modular cycle distance. Different cycle components cannot reach each other.
