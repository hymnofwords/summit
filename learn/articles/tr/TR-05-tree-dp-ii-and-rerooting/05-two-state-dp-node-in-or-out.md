---
id: TR-05.05
title: "Two-state DP (node in or out)"
level: L5
hard: false
prereqs: [TR-05.04]
cues: ["two-state DP (node in or out)"]
---

> [!story]
> A conservation team wants to place sensors at selected vertices of a tree-shaped trail network. Adjacent vertices cannot both hold a sensor, because their coverage interferes. Each vertex has a signed score. Choose any independent set giving the largest possible score. Greedily taking the most valuable vertex can block two or more neighbouring choices whose combined score is greater. The question at every boundary is whether the vertex is selected.

### The picture

> [!picture]
> Imagine two versions of a schedule folder for each zone. In the first version, its entrance sensor is installed. Every immediate child must then have its entrance sensor switched off. In the second version, the entrance is empty. Every child may independently choose whichever schedule is better.
>
> | In the situation | In the method |
> |---|---|
> | Sensor installed at entrance | in[u] state |
> | Entrance empty | out[u] state |
> | Installed parent blocks child | Use out[v] |
> | Empty parent allows either child state | Use max(in[v],out[v]) |

![Two DP states per subtree with different allowed child states.](img/05.svg)

### The idea in plain words

An independent set contains no pair of adjacent vertices. In a rooted tree, choosing a vertex affects which choices are allowed at its children and parent. It does not directly forbid its grandchildren, since those are two edges away.

For each subtree, keep two values. One is the best score when its root is selected. The other is the best score when its root is excluded. Once the choice for the root is fixed, every child can be solved independently.

If u is selected, each child must be excluded. Take the best excluded state from every child, then add u's own weight.

If u is excluded, each child can be selected or excluded. Take the larger state at each child and add all those contributions.

At the bookkeeping root, both states are allowed, so the larger gives the best independent set.

### A tiny example by hand

Use edges 0-1,0-2,1-3,1-4,2-5. Benefits are 4,-2,6,3,5,-1.

For a leaf, selecting it gives its own weight and excluding it gives zero. Leaf 3 has in=3 and out=0. Leaf 4 has in=5 and out=0. Leaf 5 has in=-1 and out=0.

For vertex 1, selecting it forces leaves 3 and 4 to be excluded. Thus in[1]=-2+0+0=-2. Excluding 1 allows the better choice at each leaf, so out[1]=max(3,0)+max(5,0)=8.

For vertex 2, selecting it gives 6+out[5]=6. Excluding it gives max(-1,0)=0.

| Vertex | in | out |
|---|---:|---:|
| 3 | 3 | 0 |
| 4 | 5 | 0 |
| 5 | -1 | 0 |
| 1 | -2 | 8 |
| 2 | 6 | 0 |

Now select vertex 0. Its child 1 must be excluded, contributing eight. Its child 2 must be excluded, contributing zero. The result is in[0]=4+8+0=12.

Instead exclude 0. Vertex 1 can choose eight by being excluded, and vertex 2 can choose six by being selected. The result is out[0]=8+6=14.

| Root choice | Contribution from 1 | Contribution from 2 | Root weight used | Total |
|---|---:|---:|---:|---:|
| In | 8 | 0 | 4 | 12 |
| Out | 8 | 6 | 0 | 14 |

The optimal independent set is {2,3,4}. Vertex 5 has negative weight, so leaving it out is better. Vertices 3 and 4 can both be selected because no edge connects them.

> [!pause] Why can in[1] be negative? Should we replace that negative value with zero?

The in state requires selecting vertex 1. Replacing its score with zero would allow a selection that violates that condition. The out state already represents excluding the vertex.

### The precise version

Root the tree arbitrarily. Let in[u] be the maximum total weight of an independent set in u's subtree that contains u. Let out[u] be the maximum total weight of an independent set in the same subtree that excludes u.

Initialise in[u]=w[u] and out[u]=0. Process vertices in reverse rooted order. For each child v, update in[u] by adding out[v]. Update out[u] by adding max(in[v],out[v]).

At the end, the answer is max(in[root],out[root]). The empty set is allowed. As a result the global answer is at least zero, although in states may be negative.

The state definition refers to the subtree boundary vertex. Every state must meet its own constraint even when that constraint gives a worse score than an unconstrained selection.

### Why it works

The leaf case follows directly. The only set containing a leaf is the singleton, with score w[u]. The only set excluding it is the empty set, with score zero.

Assume the two states of all children of u are correct. Take an independent set in u's subtree containing u. Since the edge from u to each child belongs to the tree, the set cannot contain any child root. Inside every child subtree, its intersection must therefore be a feasible out choice. Since the child subtrees are disjoint, the sum of their out values plus w[u] is an upper bound on the set's total.

Conversely, choosing the best out set independently in every child subtree and including u creates a valid independent set. No chosen child root conflicts with u, and there are no edges between the different child subtrees. The total achieves the upper bound. This proves the in recurrence.

Now take an independent set excluding u. The edge from u to each child imposes no further constraint. Each child intersection can have either state, so its weight is at most max(in[v],out[v]). Choosing the better state independently in every child subtree achieves the sum of these maxima and leaves u excluded. This proves the out recurrence.

By induction over reverse rooted order, every computed state is exact. Every independent set of the whole tree either contains the root or excludes it. The two cases cover all feasible sets, so the larger final value is the desired optimum.

This proof also explains why a greedy decision based only on w[u] is unsafe. Choosing u influences all adjacent child choices, which may have different downstream scores. The two state values include these consequences.

### What it costs

There are two long long states per vertex. Each edge is examined a constant number of times. Rooting costs O(n) and processing states costs O(n), so runtime and memory are both O(n).

If each weight has absolute value at most one billion and n=200,000, any sum has absolute value at most 200 trillion. This fits in signed long long. Even when every weight fits in int, the sum of many selected positive vertices may overflow int.

The explicit rooted order avoids recursion depth concerns on long paths. Its memory use depends on vertex count, rather than the height of the call stack.

If the task also asks for one optimal set, keep the two arrays rather than returning only the value. Reconstruct the choices in parent-before-child order. At the root, choose the better state. When a parent is selected, force its child out. When a parent is excluded, choose whichever state is larger at that child. Use a deterministic tie convention if the task requires one.

### C++20 code

{{code: TR-05/tree_dp.hpp region=independent}}

The vector out starts with zeros. The vector in is a copy of the weights. At each u in reverse rooted order, every child's values are already complete. For each child, the in contribution is out[v], and the out contribution is the greater of both child states.

There is no need to store an impossible sentinel because both states always have at least one feasible selection. The in state can choose u alone. The out state can choose no vertices. Negative in values retain their proper meaning.

{{code: TR-05/tree_dp.hpp region=rooted}}

Rooted gives a direction to each edge and guarantees the dependence order. If the original tree is given with arbitrary undirected edges, the test t.parent[v]==u is still valid. The input does not need to list parents in increasing vertex-label order.

### Example problem E1

A data centre wants to activate monitoring devices in a tree of rooms. Devices in adjacent rooms interfere. Each room has a projected gain from activating its device, and the goal is to maximise total gain. The company may activate no devices.

Suppose the rooms form a three-vertex chain with weights 6,10,6. Picking the greatest single weight activates the middle room and blocks both endpoints. Its score is ten. Picking both endpoints gives twelve and is valid. The DP discovers this without guessing.

Root at vertex 0. Leaf 2 has in=6 and out=0. Vertex 1 has in=10 and out=6. Vertex 0 has in=6+out[1]=12 and out=max(10,6)=10. The answer is twelve.

Try a star where the centre has weight 100 and each of four leaves has weight 30. Activating the centre gives 100. Activating all leaves gives 120. The centre's states capture exactly this trade-off.

Now suppose all scores are negative. The out states choose no devices where appropriate, so the final answer is zero. That is valid because the task allows an empty independent set. If a modified task demands at least one selected device, the final answer may be negative. One can maintain extra state for whether any vertex is selected, or observe that when all weights are negative the best nonempty independent set is the greatest single weight. Zero scores require the same careful interpretation of the nonempty constraint.

### Counting rather than maximising

The same two-state boundary appears when counting independent sets. Define in[u] as the number of independent sets containing u and out[u] as the number excluding u. A leaf then has in=1 and out=1.

If u is selected, each child must be out, but choices across children are independent. Multiply all out[v] counts. If u is excluded, each child can use either state. Multiply all sums in[v]+out[v]. At the root add the two counts, because the choices are disjoint.

For a three-vertex chain, list the sets: empty, {0}, {1}, {2}, {0,2}. There are five. The counts at leaf 2 are one and one. Vertex 1 has in=1 and out=2. Vertex 0 has in=2 and out=3. Their sum is five.

This demonstrates the importance of defining the desired quantity before writing the recurrence. The permitted combinations of states remain the same. Optimisation uses maximum over alternative choices and addition of independent contributions. Counting uses addition over disjoint alternatives and multiplication of independent choices.

### Related two-state problems

Minimum-weight vertex cover also has two states based on membership. A vertex cover must include at least one endpoint of every edge. If u is excluded, all child vertices must be included. If u is included, each child can use either state. Minimisation replaces maximisation.

For nonnegative weights the complement of a vertex cover is an independent set and vice versa. Their scores add to the total vertex weight, which provides another route to the minimum-weight cover. Check whether the statement requires an exact size or other constraints before using that relation.

For a tree matching, a useful boundary state can represent whether a vertex is already matched to its parent. The allowed combinations differ because a vertex can participate in at most one selected edge. Merely reusing the independent-set recurrence would not solve matching.



### Where the picture breaks

The schedule folders work because selecting u only creates a direct conflict with each neighbour. If two sensors also interfere at distance two, a parent's choice alone no longer summarises all restrictions between its children. You need states that capture the larger interaction.

### Mistakes and misconceptions

> [!watch] Choosing every positive vertex
> On an edge with weights 5 and 6, both positive choices conflict. The optimum is six.

> [!watch] Raising a negative value to 0
> Vertex 5 has the value -1, so `in[5] = -1`. If you set it to 0, a chosen vertex suddenly costs nothing, and "the root must be in" gives a sum that is too large. The state "out" already offers the 0.

> [!watch] Allowing the child although the parent is in
> Vertex 0 with 4 is chosen, and for child 2 you take the better of its two values. That may contain 2 itself, a neighbour of 0. The sum is too large for any valid choice. If `u` is in, only `out[v]` counts.

> [!watch] Taking all children because the parent is out
> If 2 is left out, you add `in[5] = −1`, although `out[5] = 0` is better. "May be chosen" does not mean "must be chosen". Take the larger one of both values for each child.

> [!watch] Returning only in[root]
> A chain 6,10,0 rooted at endpoint 0 may favour excluding the root. Compare both root states.

> [!watch] Only one value for each vertex
> For vertex 1 you store "8 is best", with 3 and 4 chosen. Whether 1 itself is inside is lost. The parent does not know whether it may be chosen. Store both: the best **with** the vertex and the best **without** it.

> [!watch] Not asking whether the empty choice counts
> For -3 and -5 on one edge, the answer is 0 if nobody needs to be chosen. If at least one must be, it is -3, the largest single value. The DP alone gives 0. Read the statement, and treat this case separately.

### Check yourself

What are the states for a leaf of weight -4?

<details class="answer">
<summary>Selected and excluded.</summary>

`in = −4` and `out = 0`. Taking the vertex costs its weight; leaving it out costs nothing. The better value is 0, so it stays out.

</details>

For an included vertex, can a grandchild be included?

<details class="answer">
<summary>Only adjacency is forbidden.</summary>

Yes. The rule forbids only neighbours. If `u` is in, its children are out, and `out[child]` allows each grandchild to be in or out.

</details>

Why add child scores rather than multiply?

<details class="answer">
<summary>This is optimisation of total benefit.</summary>

The children's subtrees share no vertices, so their sums belong together.

</details>

What is the answer for one edge with weights 3 and 5?

<details class="answer">
<summary>Both endpoints cannot be chosen.</summary>

Five. Only one end may be chosen, so take the larger one.

</details>

How does the final formula change when the root is required?

<details class="answer">
<summary>Use one conditional state.</summary>

Then only `in[root]` counts.

</details>

How many independent sets are there on a two-vertex edge?

<details class="answer">
<summary>List the legal subsets.</summary>

Three: empty and either singleton.

</details>

### Change one thing

Change vertex 0's weight in the earlier example from 4 to 10. Its in state becomes 10+8+0=18. Its out state stays 14. The optimal set changes to {0,3,4}.

### Variants and extensions

For a forced or forbidden vertex, mark the disallowed membership state impossible and propagate it cautiously. For exactly k selected vertices, add a cardinality dimension to both states and merge child tables by sizes. For counting optimal solutions, store both maximum score and the number of ways to achieve it, summing counts only on tied optimal scores.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: TR-05/05.trace.md}}

### Quick recap

Store one best score with the boundary vertex included and one with it excluded. Included parents force child roots out. Excluded parents allow the better child choice. Sum contributions and compare both root states.
