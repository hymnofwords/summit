---
id: TR-09.05
title: "Rerooting with complex states"
level: L7
hard: true
prereqs: [TR-09.04]
cues: ["rerooting with complex states"]
---

> [!story]
> A delivery network asks, for every vertex, how many connected vertex subsets contain that vertex, modulo a supplied number M. A normal tree DP gives the count for one chosen root. Repeating it for every root is quadratic. More advanced rerooting treats each edge direction as a message describing one component, and uses prefix and suffix products to avoid recomputing all siblings when sending a message back.

### The picture

> [!picture]
> Imagine connecting optional model pieces at a junction. Each neighbouring region offers several valid connected pieces attached to the junction's neighbouring vertex. For every direction you may choose one of those pieces or choose nothing. To send a summary back through one direction, combine all the options from the other directions while excluding the direction receiving the summary.
>
> | In the situation | In the method |
> |---|---|
> | Attached piece option | Connected subset containing the boundary vertex |
> | Empty choice | Extra factor of one |
> | Independent neighbour options | Product of factors |
> | Message sent to neighbour | Product excluding that neighbour |

![Prefix and suffix products combine all incident messages except the chosen outgoing direction.](img/05.svg)

### The idea in plain words

Root the tree arbitrarily. For a vertex u, consider a connected selected set that contains u and stays inside its subtree. For each child v, either choose nothing from that branch, or select a nonempty connected set containing v.

Because child branches are disjoint and attach through separate edges to u, these choices combine independently. If the count of nonempty connected choices from v is down[v], then the factor for that branch is 1+down[v]. Multiply all the child factors.

This gives the correct answer for the bookkeeping root, because its subtree includes every vertex. For a different vertex, choices may also extend through its parent. We need the corresponding count from the other side of its parent edge.

Define a message from u to a neighbour v as the count of connected subsets containing u on the u-side of edge u-v. That side excludes v's component. To compute a message to v, combine all incoming messages except the one from v, adding a choice of taking nothing for each.

The message formula works in both directions. We first calculate child-to-parent messages. Then calculate parent-to-child messages, excluding the receiving child. Finally, every vertex combines all its incident messages to get its whole-tree answer.

### A tiny example by hand

Use a four-vertex tree with edges 0-1,0-2,1-3. It is a chain with endpoints 3 and 2, rooted at 0. Let the modulus be 100 for this hand calculation.

Leaves 2 and 3 each have one nonempty connected selection containing them, the singleton. Thus down[2]=down[3]=1.

Vertex 1 has child 3. It may take nothing from that child or take {3}. The two connected selections containing 1 are {1} and {1,3}. Hence down[1]=2.

Vertex 0 has two children. The factor from 1 is three (empty or either of its two choices). From 2 it is two. The root's whole-tree answer is 3*2=6.

Now compute the message from 0 to 1. Exclude the factor from child 1, leaving only child 2. The result is two, representing {0} and {0,2}. This becomes up[1].

The message from 0 to 2 excludes child 2 and is three, representing {0}, {0,1}, {0,1,3}. It becomes up[2].

Vertex 1 now has two incoming factors, 1+up[1]=3 from its parent and 1+down[3]=2 from its child. Its full answer is six. The message from 1 to 3 excludes the child factor and equals three, so vertex 3's full answer is 1+3=4.

Vertex 2 has no child. Its full answer is 1+up[2]=4.

| Vertex | down | up | Whole-tree count |
|---:|---:|---:|---:|
| 0 | 6 | 0 (no parent) | 6 |
| 1 | 2 | 2 | 6 |
| 2 | 1 | 3 | 4 |
| 3 | 1 | 3 | 4 |

> [!pause] Why does the empty choice in each factor not count the completely empty subset?

The current vertex u is always included by the state definition. The empty option applies only to a neighbouring branch. Choosing all factors' empty options gives the singleton {u}.

### The precise version

For each directed original edge from u to v, let msg(u,v) count nonempty connected subsets containing u entirely in the component of u after removing edge u-v. The count is taken modulo M, where M>=1.

For each neighbour w of u other than v, choose either no vertex from the corresponding component or a connected subset containing w. This gives the recurrence msg(u,v)=product over w!=v of (1+msg(w,u)), modulo M.

The answer at u is the product over all neighbours w of (1+msg(w,u)), modulo M.

Root the tree and call the child-to-parent messages down[v]. Compute them in reverse rooted order, starting with the empty product equal to 1 modulo M. The parent-to-child messages are up[v], calculated in forward rooted order. For the root there is no parent factor.

At u in the forward pass, assemble one factor per neighbour. For its parent use 1+up[u]. For a child v use 1+down[v]. Calculate prefix products pref[i] over the first i factors and suffix products suff[i] over factors from i to the end.

The answer at u is the product of all factors. To compute up[v] for a child at neighbour index i, multiply pref[i] and suff[i+1] modulo M. This excludes exactly the receiving child's factor.

### Why the message recurrence is correct

Remove an edge u-v. The connected component containing u consists of u and a set of disjoint components, one reached through each neighbour w other than v.

Any connected set in this component containing u either avoids a neighbouring component entirely, or contains w and a connected subset within that component. The necessity follows because the only path from u into that component crosses the edge u-w, and the unique path between any two selected vertices must remain selected.

Conversely, choosing any valid connected piece from each of several neighbour components and joining them at u creates a connected set containing u. The components are disjoint, and their edges to u are enough to connect them. Distinct combinations create distinct selected sets.

The number of possibilities for a component is one for the empty option plus msg(w,u) for the nonempty options. By the multiplication rule these independent choices yield the stated product. The argument with all neighbours included gives the full answer at u.

The reverse pass computes messages from child components before their parents need them. The forward pass has the message from above available before processing descendants. Prefix and suffix products exclude the receiving direction, so every transmitted message satisfies the recurrence. Induction in the two orders establishes all messages and hence every answer.

### Why prefix and suffix products matter

> [!picture]
> Think of a lineup of factor cards. To omit one card, multiply the product of everything before it and everything after it. Precompute the prefix and suffix products once for the lineup.
>
> | Factor position i | Excluded product |
> |---|---|
> | Before i | pref[i] |
> | After i | suff[i+1] |
> | Combine the remaining factors | pref[i]*suff[i+1] |

One tempting shortcut is to calculate the total product and divide by the excluded factor. This is unsafe modulo an arbitrary M. A factor can lack a multiplicative inverse even when it is nonzero. It can also equal zero modulo M.

For example, take a star with centre and four leaves and modulus six. Every leaf contributes factor two. The centre's total product is 2^4 modulo six = 4. Excluding one factor should leave 2^3 modulo six = 2. But two has no modular inverse modulo six, and ordinary integer division of the reduced product can lose information in other cases. There is no general division rule here.

Prefix and suffix products use multiplication only. The product of all factors before index i and all factors after i contains every allowed factor once and omits exactly the receiving direction. This remains valid for prime or composite moduli, including M=1 and zero residues.

> [!pause]
> At a vertex with d neighbours, what happens if you recompute the product over d-1 factors separately for each child?

The vertex may cost O(d^2). A star would make this quadratic in n. Prefix and suffix products make each exclusion constant time after one linear preparation.

### What it costs

Each edge is inspected a constant number of times in the inward and outward passes. At a vertex of degree d, building its factor, prefix and suffix arrays takes O(d+1) time. Computing every excluded product then takes O(d) time. Since the sum of degrees is 2(n-1), the total runtime is O(n).

The stored down, up and answer arrays take O(n) memory. Temporary factor arrays for one vertex take O(d) memory and are released when the loop advances. Since d<=n-1, total storage is O(n).

For mod<=1,000,000,007, multiplying two residues fits in signed long long. The implementation reduces after every product. The identity is 1%mod so the modulus-one case works correctly, giving zero for all counts modulo one.

The actual number of connected sets can be exponential in n. On a star, every subset of leaves can accompany the centre. Modular reduction is essential when the statement asks for a modular answer rather than an exact huge integer.

### C++20 code

{{code: TR-09/advanced.hpp region=reroot}}

The first loop initialises every down state with the multiplicative identity. In reverse heavy-first order, it multiplies one factor per child. This calculates the child-side connected-set counts.

The second loop visits parents before children. It allocates one factor per original neighbour. If the neighbour is the recorded parent, use up[u]; otherwise it is a child and use down[v]. The prefix and suffix products are built with identity values at their two boundaries.

The full prefix product is ans[u]. Each child obtains up[v] by multiplying the prefix before that child's index and the suffix after it. No division takes place.

{{code: TR-07/hld.hpp region=sizes}}

Only parent and a parent-before-child ordering are needed from the decomposition. The reference reuses HLD's established traversal; a plain rooted DFS or BFS order is also sufficient for this particular DP.

### Example problem E1

A volunteer network is a tree. For every volunteer u, count how many connected teams include u, modulo an integer M that may be composite. The empty team is not counted because u must belong to every team in its answer.

Read the tree and M, build the rooted ordering, call connected_containing and output the n residues in original label order.

For a star of five vertices, the centre belongs to 2^4=16 connected subsets, one for each subset of leaves. A leaf belongs to its singleton and any team containing both that leaf and the centre, with the other three leaves independently optional. Its count is 1+2^3=9. With M=6 the expected residues are centre four and leaves three.

For a chain of n vertices, connected subsets are contiguous intervals. If u has zero-based index i along the chain, an interval containing it has i+1 choices for its left endpoint and n-i choices for its right endpoint. The answer is (i+1)*(n-i) modulo M. This provides a maximum-size oracle without enumerating subsets.

For a singleton, there is one connected subset containing it. Under M=1 its printed residue is zero. For M>1 it is one. Both passes correctly handle empty neighbour lists through the initial prefix value.

### Beyond product states

The same exclusion idea works for other associative combinations. Suppose a directed message is a pair of values, or a small DP structure, and combining two disjoint groups is associative with an identity. Prefix and suffix combinations can then provide the product or merge excluding any one neighbour without an inverse.

You must establish the meaning of the message and the cost of the combine operation. If combining states costs O(B), the per-vertex preparation costs O(dB) and the total becomes O(nB). If the combination order matters, preserve the order of factors consistently.

The product recurrence here is an example of the more general directed-edge message method: define information over one side of every edge, calculate messages toward the root, then send information back without including the receiving side.



### Where the picture breaks

The model-piece choices are independent because distinct neighbour components have no connections except through the selected junction. In a graph with cycles they may interact. The prefix and suffix combination trick also requires the chosen merge to be associative and have a suitable identity.

### Mistakes and misconceptions

> [!watch] Forcing every branch into the team
> In the chain 3-1-0-2 there are 6 connected sets that contain 0. If each child contributes only `down[v]`, the product `2 · 1 = 2` counts only sets that use both branches. Each branch may also stay empty: use `1 + down[v]`, which gives `3 · 2 = 6`.

> [!watch] Counting a team of nobody
> "Connected teams that contain `u`": the child may stay out, so each factor has a 1 for "nobody from here". But the product itself always contains `u`. If you add 1 for the empty team, a single vertex has 2 instead of 1.

> [!watch] Printing the downward value for every vertex
> For a leaf the downward value is 1: only itself. But teams with this leaf can reach over its parent into the whole tree. The part above is missing. Multiply by the message that comes from the parent.

> [!watch] Dividing the product by one factor
> The modulus is 6, a child has the factor 3, and you want the product without it. 3 has no inverse modulo 6. If a factor is 0, the product is 0, and nothing leads back. Compute prefix and suffix products of the children.

> [!watch] Multiplying all siblings again for each child
> A star with 100,000 leaves needs 99,999 factors for each leaf, 10^10 in all. Build the products from the left and from the right once. "All but `i`" is then one multiplication.

> [!watch] Taking the message from above for the answer
> `up[u]` counts the teams that contain the **parent** of `u` and lie outside the subtree of `u`. The vertex `u` itself does not occur in it. The answer needs both: `down[u] · (1 + up[u])`.

> [!watch] A 1 where the modulus is 1
> Modulo 1 every number is 0. Your products begin with 1, and a leaf without factors prints 1. Begin with `1 % M`. This case is rare, but it stands in the limits.

### Check yourself

What is a leaf's downward connected-set count?

<details class="answer">
<summary>It must include itself.</summary>

One, the leaf alone (modulo `M`, so 0 if `M = 1`).

</details>

Why does each child factor contain 1+down[v]?

<details class="answer">
<summary>Each branch may be omitted.</summary>

One empty choice plus every attached connected choice.

</details>

What is the message across an edge to neighbour v?

<details class="answer">
<summary>Exclude that neighbour's side.</summary>

The product of all other incoming factors at the sender: everything that lies on its side of the edge.

</details>

Why is a composite modulus a problem for division?

<details class="answer">
<summary>Inverses need not exist.</summary>

A factor can share a divisor with `M`, such as 3 with 6, and then has no inverse. Also a factor may be 0. Prefix and suffix products need no division at all.

</details>

How does pref[i]*suff[i+1] help?

<details class="answer">
<summary>Omit position i.</summary>

`pref[i]` holds all factors before `i`, `suff[i+1]` all after it. Their product leaves out only number `i`, without a division.

</details>

What is the star centre count for four leaves?

<details class="answer">
<summary>Choose any subset of leaves.</summary>

`2^4 = 16`: each leaf is in the team or not, and the centre always is.

</details>

What is the time complexity when each factor combines in O(1)?

<details class="answer">
<summary>Sum degrees over all vertices.</summary>

`O(n)`: each edge is used once in each direction.

</details>

### Change one thing

For a chain of five vertices with root 0, the number of connected intervals containing vertex 2 is 3*3=9. The endpoint counts are five and the two adjacent-to-centre counts are eight. Under modulus six the answer list is [5,2,3,2,5].

### Variants and extensions

A rerooting message can carry sums, maxima, pairs of aggregates or other associative state. Use prefix and suffix combines to exclude one neighbour when no inverse exists. If a vertex-specific transformation is applied to the combined state, perform it after computing the excluded product.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: TR-09/05.trace.md}}

### Quick recap

Define a message for one side of a directed edge. Combine all other incoming factors to send the message back. A reverse pass computes downward messages and a forward pass uses prefix and suffix products to compute upward messages and all-root answers.
