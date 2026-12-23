---
id: TR-05.04
title: "Counting colourings"
level: L5
hard: false
prereqs: [TR-05.03]
cues: ["counting colourings"]
---

> [!story]
> A museum wants to paint the rooms of a tree-shaped building. Adjacent rooms must have different colours, and every room has a list of colours that it permits. The manager asks how many complete paintings satisfy all constraints. Without the permitted lists, the count for c colours is c times (c-1) raised to n-1. Lists break that convenient formula. We need to retain the colour at the boundary of each subtree.

### The picture

> [!picture]
> Imagine preparing colour-plan folders for each branch. At a branch's entrance, keep a separate count for every possible entrance colour. The room above can look through the folder and use every plan except plans with the same entrance colour as itself. Choices from separate branches can then be combined independently.
>
> | In the situation | In the method |
> |---|---|
> | Room's chosen paint | DP colour index |
> | Permitted paint list | Allowed-mask bit |
> | Branch plan count by entrance paint | dp[v][j] |
> | Combining independent branch plans | Multiplication |

![A parent colour filters child counts before multiplying independent choices.](img/04.svg)

### The idea in plain words

Root the tree. If we decide the colour of a vertex u, each child subtree becomes an independent counting problem. The only restriction connecting u to a child v is that v must have a different colour. There are no edges between different child subtrees.

For each vertex, store how many valid paintings of its subtree have that vertex painted in each colour. For a leaf, there is one painting for an allowed colour and zero for a forbidden one.

At an internal vertex, fix its colour. For each child, add up all child states whose colour differs from the chosen one. Then multiply those counts together. This is the product rule of counting: choose one valid painting independently from each child subtree.

We can calculate the sum for each child once. To exclude one colour, subtract the count for that colour from the total. This reduces the combination cost from checking every colour pair to checking each colour once per edge.

### A tiny example by hand

Use a tree with edges 0-1, 0-2, 1-3 and 1-4. There are three colours A, B and C. Vertex 0 permits A and B. Vertex 1 permits all three. Vertex 2 permits A and C. Vertex 3 permits only B. Vertex 4 permits B and C.

The leaf counts are easy.

| Vertex | A | B | C |
|---|---:|---:|---:|
| 2 | 1 | 0 | 1 |
| 3 | 0 | 1 | 0 |
| 4 | 0 | 1 | 1 |

Suppose vertex 1 uses A. Child 3 can use B, giving one choice. Child 4 can use B or C, giving two choices. These choices can be combined in 1*2=2 ways.

If vertex 1 uses B, child 3 cannot choose its only allowed colour. That gives zero complete paintings. If vertex 1 uses C, child 3 can choose B, and child 4 can choose B. There is one painting.

Thus dp[1] is [2,0,1], with total three.

Now examine vertex 0. With colour A, child 1 has three minus two, or one compatible painting. Child 2 has two minus one, or one compatible painting. Product is one.

With colour B, child 1 has three minus zero, or three compatible paintings. Child 2 has two minus zero, or two compatible paintings. Product is six.

Vertex 0 may not use C, so that state is zero.

| Vertex | A | B | C | Total |
|---|---:|---:|---:|---:|
| 0 | 1 | 6 | 0 | 7 |
| 1 | 2 | 0 | 1 | 3 |
| 2 | 1 | 0 | 1 | 2 |
| 3 | 0 | 1 | 0 | 1 |
| 4 | 0 | 1 | 1 | 2 |

> [!pause] Why does vertex 1 have zero paintings when it uses B, even though vertex 4 could still use C?

Every child must receive a valid painting. Vertex 3 has no allowed colour different from B. Multiplying by zero eliminates every attempted combination.

### The precise version

There are c available colours numbered 0 through c-1. For this implementation assume 1<=c<=20. An integer mask[u] has bit j set exactly when u permits colour j.

Define dp[u][j] as the number of proper colourings of the subtree rooted at u with u assigned colour j. All counts are modulo M=1,000,000,007.

Before processing children, dp[u][j] equals one for an allowed colour and zero for a forbidden colour. In reverse rooted order, process every child v. Compute total = sum over all j of dp[v][j], modulo M.

For each possible colour j at u, replace dp[u][j] by dp[u][j] times (total - dp[v][j]) modulo M. Add M before taking the remainder to keep the difference nonnegative in C++.

After all children have been used, dp[u][j] holds the completed subtree count. The final answer is the sum of all states of the root modulo M.

Notice that the product starts with the allowed-colour indicator. If the current colour is forbidden, every multiplication leaves the state zero. If a leaf has no children, its indicator is already the completed count.

### Why it works

For a leaf there are no edges within its subtree. Fix a colour j. A valid colouring exists in exactly one way if j is allowed, and zero ways otherwise. This establishes the base case.

Assume the state counts are correct for all children of u. Fix an allowed colour j at u. The valid paintings of a child subtree v partition into disjoint groups according to the colour of v. Only groups with root colour different from j satisfy the connecting edge. Their total is the sum over all other colours, equal to total[v]-dp[v][j].

Every proper colouring of u's subtree chooses one such compatible colouring independently for each child, together with colour j at u. Conversely every tuple of these compatible child colourings produces one valid colouring of the parent subtree. The tree has no edges connecting different child subtrees, so there are no extra compatibility conditions. Different tuples give different complete colourings.

By the multiplication rule, the number of tuples is the product of compatible counts for all children. If j is forbidden, there are no valid tuples regardless of the children. The initial indicator handles that case.

Induction in reverse rooted order proves every stored state. Finally the proper colourings of the whole tree partition according to the root's colour. Summing the root states gives the desired count.

Reducing counts modulo M at each step preserves these additions, subtractions and products because congruence is compatible with those operations. We never divide by a count, so a zero residue presents no special problem.

### What it costs

There are c states at every vertex. Initialising them takes O(nc) time. For each child, computing its total and excluding its matching colour each take O(c). There are n-1 child edges, so the total runtime is O(nc).

A direct transition that loops over every parent colour and every child colour would cost O(nc^2). When c=20 and n=100,000, that direct bound is about forty million colour-pair checks. The total-minus-matching technique cuts it to a few million arithmetic operations.

All states take O(nc) memory. With n=100,000 and c=20, the raw long long entries consume about 16 million bytes, plus vector overhead. The mask uses an int, and shifts stay at positions zero through nineteen.

Each stored count lies between zero and M-1. A product of two residues is at most (M-1)^2, below the signed long long limit. If the problem uses a much larger modulus, this multiplication may need a wider type. The code treats every possible colour label as a distinct choice.

### C++20 code

{{code: TR-05/tree_dp.hpp region=colouring}}

The DP vector has one row per vertex and c columns. At each vertex, the first inner loop extracts each allowed bit. For every child, accumulate its completed row modulo MOD. This total is held in long long.

The second inner loop computes the compatible count for the parent's chosen colour. Adding MOD before taking the remainder avoids a negative residue. Then multiply the parent's existing count by the compatible count. As children are processed, the parent count grows from its indicator to the product of all child contributions.

{{code: TR-05/tree_dp.hpp region=rooted}}

The parent relation is essential because each adjacency contains both directions. The code processes a neighbour only when it is actually a child. This ensures each child's contribution is used exactly once. If a leaf happens to be the bookkeeping root in a larger tree, the traversal still calculates the same whole-tree count.

### Example problem E1

A network assigns a channel to each router. Each router has a list of permitted channels, represented by a bitmask. Directly connected routers must use different channels. The graph is a tree and there are five channels. Count all valid channel assignments modulo M.

Read n, the tree and masks, construct Rooted, and call count_colours with c=5. If some router has mask zero, no full assignment can exist. Its states are all zero, and the zero count propagates through every ancestor.

Try a two-router tree with three channels. The root allows A and B, while its child allows A and C. If the root uses A, the child can use only C. If the root uses B, the child can use either A or C. The total is three. A formula using only the number of allowable colours per router would give four and fail to remove the shared A conflict.

Now suppose every router permits all five channels. Each root choice has four choices for each non-root router once its parent colour is fixed. The total should equal 5*4^(n-1) modulo M. This is a strong independent test for the DP. On a single router, the answer must equal the population count of its mask.

If every router permits only one common colour, a tree with an edge has no valid assignment. But a one-router tree still has one valid assignment. The base case and transition handle both.

### Adapting compatibility rules

Some problems allow neighbouring vertices to share a colour, or forbid certain ordered colour pairs beyond equality. We can write a compatibility table allowed[parentColour][childColour]. Then the compatible count is a sum over child colours with a true entry in that row.

The counting proof still works because each child's choice is constrained only by the connecting edge and the parent's fixed state. The total-minus-matching optimisation depends on the special equality prohibition. With an arbitrary compatibility table, direct summation may be necessary.

The same idea can handle edge-specific compatibility. Store a different table or relation on each edge and use it during the merge. Check cost carefully when c is large.

A further variant asks for the cheapest colouring rather than the count. Use a minimum cost state for each colour, select the cheapest compatible state from a child and add its cost to the parent total. An impossible child state needs an infinity marker. The algebra changes, but the boundary colour still describes the information that must cross the edge.



### Where the picture breaks

The folder approach assumes the only connection between subtrees is their parent. If separate child branches have an extra edge, two independently chosen valid plans can conflict. Counting then requires more boundary information than one colour.

### Mistakes and misconceptions

> [!watch] Taking the child's total without a filter
> Both ends of an edge may only be A. There is no valid colouring. If you multiply with **all** ways of the child, you get 1. Leave out the child's ways that have the same colour as `u`.

> [!watch] Adding the numbers of the children
> One child has two ways, the other three. Each of the two goes with each of the three: 6. With a sum you get 5, and at three children the gap grows. Independent choices are multiplied.

> [!watch] Starting the product with 0
> A leaf that may be B has one way for B. If its value begins with 0, everything above it becomes 0. The product starts with 1 for each allowed colour, and with 0 for each forbidden one.

> [!watch] Ignoring what `u` itself may be
> Vertex 0 may be only A or B. The children would allow C as well, so the product for C is positive, and you count colourings that are forbidden. Set the value to 0 for every colour that is not in the list of `u`.

> [!watch] A negative remainder
> The total is 2 after the reduction, although the part to subtract is 5. `2 − 5 = −3`, and as a factor this gives negative counts. Write `(total − part + MOD) % MOD`.

> [!watch] Multiplying in `int`
> Two remainders near 10^9 have a product near 10^18. In `int` it overflows before `%` is applied, and the result looks like an ordinary remainder. Use `long long` for the factors.

> [!watch] Reading only one colour of the root
> Vertex 0 may be A or B. `dp[0][A]` counts only the colourings in which it is A. The cases exclude one another and together cover everything, so add them up over all allowed colours.

### Check yourself

What does a leaf with mask 5 and three colours contribute?

<details class="answer">
<summary>Binary 101.</summary>

The states `[1, 0, 1]`. The mask 5 is binary 101: colours 0 and 2 are allowed, colour 1 is not. A leaf has one way for each allowed colour.

</details>

Why can the compatible count be total minus one term?

<details class="answer">
<summary>Only equality is forbidden.</summary>

Only one colour of the child is forbidden: that of the parent. So all ways of the child minus the ways with this colour are left. One subtraction replaces a loop over all colours.

</details>

If two children have compatible counts 0 and 7, what is the product?

<details class="answer">
<summary>Both children must be painted.</summary>

Zero. If one child cannot be coloured, the whole choice is impossible.

</details>

How many proper colourings of a three-vertex path use two unrestricted colours?

<details class="answer">
<summary>Choose root then alternate.</summary>

Two: the first vertex decides, and then the colours alternate.

</details>

What if the problem specifies the root must be colour B?

<details class="answer">
<summary>Choose the final state.</summary>

Return only `dp[root][B]` instead of the sum over all colours. The values below stay the same, since each one already stands for a fixed colour of its vertex.

</details>

When would the O(c) merge fail?

<details class="answer">
<summary>Change compatibility.</summary>

When the forbidden pairs are arbitrary, for example "A next to B is forbidden, A next to A is not". Then each colour needs another sum over the child's states, up to `c²` steps per edge.

</details>

### Change one thing

In the example allow vertex 3 to use A as well as B. For vertex 1, the counts become [2,1,2]. At root 0, A gives (5-2)*1=3 and B gives (5-1)*2=8. The final answer becomes eleven.

### Variants and extensions

For unrestricted colours, the formula c(c-1)^(n-1) follows from choosing the root then one of c-1 colours at every other vertex. For a prescribed root colour, omit the initial factor c. If edge restrictions depend on the parent and child colours, use the compatibility-based recurrence and account for its cost.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: TR-05/04.trace.md}}

### Quick recap

Condition each subtree's count on its root colour. For every child exclude the matching state, then multiply independent child choices. Sum the final root states and maintain modular arithmetic throughout.
