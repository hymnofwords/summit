---
id: TR-05.02
title: "Sum of distances to all nodes"
level: L5
hard: false
prereqs: [TR-05.01]
cues: ["sum of distances to all nodes"]
---

> [!story]
> A postal service wants to minimise total delivery distance from a depot. Every village receives one package. The worst distance from the previous lesson would tell us how far the farthest delivery travels. Now we need the sum of all delivery distances for every possible depot. Repeating a traversal for every village would take quadratic time. Moving the depot across one road changes every route length by exactly one, with a sign determined by which side of the road its destination lies on.

### The picture

> [!picture]
> Imagine moving a mobile warehouse from one end of a bridge to the other. The bridge separates two groups of households. Every household on the destination side is now one step closer, and every household on the old side is one step farther away. Count the households on each side before moving the warehouse.
>
> | In the situation | In the method |
> |---|---|
> | Bridge | Tree edge |
> | Households on child's side | size[child] |
> | Households on other side | n-size[child] |
> | Change of delivery total | n-2*size[child] |

![Moving the depot across an edge decreases distances to one component and increases distances to the other.](img/02.svg)

### The idea in plain words

Choose a bookkeeping root, then compute the number of vertices in every rooted subtree. Also calculate the sum of distances from the root to all vertices. These can be obtained together by processing children before parents.

Suppose we know the sum of distances from vertex u to the whole tree. Move our viewpoint across an edge to its child v. The tree splits into two components when we remove the edge. Every destination in v's subtree becomes exactly one edge closer. Every destination outside that subtree becomes exactly one edge farther.

If we know the number of villages on the child's side, we know the total change in distance. We do not need to compute any individual distance again.

This is rerooting with addition. The number of vertices and initial distance sum summarise everything needed for each move.

### A tiny example by hand

Use the six-vertex tree from [[TR-05.01]], with edges 0-1,0-2,1-3,1-4,2-5. Root at 0.

Let size[u] count every vertex in u's subtree, including u. Let sub[u] be the sum of distances from u to those vertices. All leaves have size one and sub zero.

At vertex 1, distances to its two children are both one. Thus size[1]=3 and sub[1]=2. Vertex 2 has size 2 and sub 1. From 0, the contribution from vertex 1's side is sub[1]+size[1]=2+3=5. From vertex 2's side it is 1+2=3. The total is 8.

| Vertex | Subtree size | Distance sum inside subtree |
|---|---:|---:|
| 0 | 6 | 8 |
| 1 | 3 | 2 |
| 2 | 2 | 1 |
| 3 | 1 | 0 |
| 4 | 1 | 0 |
| 5 | 1 | 0 |

Now move from 0 to 1. Three destinations become closer and three become farther. The sum changes by 3-3=0, so answer[1]=8.

Move from 0 to 2. Two destinations become closer and four become farther. The total increases by two and answer[2]=10.

For vertex 3, move from 1 to 3. Only destination 3 becomes closer. The other five destinations become farther. The total increases by four, giving answer[3]=12. Vertex 4 has the same total. Moving from 2 to 5 increases the total by four, yielding answer[5]=14.

| Vertex | Distances in label order | Total |
|---|---|---:|
| 0 | 0,1,1,2,2,2 | 8 |
| 1 | 1,0,2,1,1,3 | 8 |
| 2 | 1,2,0,3,3,1 | 10 |
| 3 | 2,1,3,0,2,4 | 12 |
| 4 | 2,1,3,2,0,4 | 12 |
| 5 | 2,3,1,4,4,0 | 14 |

> [!pause] Why can a move from 0 to 1 have no net change even though every individual distance changes?

The component sizes are equal. The three improvements exactly cancel the three increases.

### The precise version

Root the tree once and obtain a parent-before-child order. Initialise size[u]=1 and sub[u]=0 for each vertex. In reverse order, if u has parent p, add size[u] to size[p] and add sub[u]+size[u] to sub[p].

The second addition counts the distance from p to every vertex in the child subtree. Each such route first takes the edge p-u, then the remaining route measured from u.

After the reverse pass, sub[root] is the sum of distances from the root to every vertex. Set ans[root]=sub[root].

Process vertices in forward order. When v has parent u, compute ans[v]=ans[u]+n-2*size[v]. This uses the subtree size from the original bookkeeping root. It does not require actually rebuilding the rooted tree at v.

The answer at a vertex counts its distance to itself as zero. Including this term makes the definition uniform for every vertex.

### Why it works

First prove the inward pass. When a leaf is processed, its initial size one and distance sum zero are correct. For any non-leaf u, its children partition the descendants other than u. Assume each child has correct size and sub values before it transfers information. Each child's vertices contribute one extra edge of distance from u compared with distance from that child. Hence adding size[v] to the child's sum gives the exact contribution from that subtree. Adding across all children and including u establishes both values for u.

At the root its subtree is the whole tree, so sub[root] equals the desired answer.

For any edge from parent u to child v, removing it separates exactly size[v] vertices from the remaining n-size[v]. For a destination x inside the child component, the unique path from u to x uses the edge u-v. Removing that first step shows dist(v,x)=dist(u,x)-1. For a destination in the other component, the route from v to x must first cross to u. Thus dist(v,x)=dist(u,x)+1.

Summing the changes gives -size[v]+(n-size[v]) = n-2*size[v]. Since the forward order visits every parent before its children, an induction establishes the correct ans at each vertex.

Notice the distinction between size[v] and the number of descendants excluding v. The destination v itself belongs to the component that becomes closer. Its distance changes from one to zero, so it must be counted.

### What it costs

The rooting and both passes each require linear time. The arrays size and ans use O(n) memory, and each tree edge is involved in a constant number of contributions. Every answer is calculated in O(1) once its parent's answer is known.

A chain rooted at an endpoint has distances 0,1,2,...,n-1. Their sum is n(n-1)/2. At n=200,000 this is 19,999,900,000, beyond 32-bit signed integer range. Store sums in long long. In the formula n-2*size[v], the individual counts fit in int here, but the code explicitly computes the arithmetic in 64-bit storage to avoid relying on that limit.

For weighted edges of nonnegative weight w, the change becomes w*(n-2*size[v]). The inward contribution becomes sub[v]+w*size[v]. Product bounds must be checked against the largest possible w and n. With n=200,000 and w at most 10^9, the sum can exceed the signed 64-bit range on a chain. Wider arithmetic may be required.

### C++20 code

{{code: TR-05/tree_dp.hpp region=rooted}}

Rooted supplies an order in which children follow their parents. We use that order both ways. Notice that the order need not be a depth-first tour because this DP does not use array intervals.

{{code: TR-05/tree_dp.hpp region=distances}}

For memory efficiency, the function reuses ans for the inward distance sums. Initially every entry holds zero. The reverse loop adds the completed subtree's size and distance contribution to its parent. The root's answer is final after that loop.

The forward loop overwrites every other ans entry using its parent's final answer. This is safe because no future step needs the earlier subtree-distance sum. The original subtree sizes remain available until the function finishes.

Look at the expression with 2LL. Multiplying a size by a long long value produces a long long result. The sum stays in the same type. A local variable holding the answer must also be long long.

### Example problem E1

A city plans a single emergency station in a tree-shaped road network. Each intersection must be reachable from the station. Each road costs one unit of travel time. The goal is to choose the intersection with the minimum total travel time to all intersections, breaking ties by the smallest label.

For n=100,000, a traversal from every possible station would visit ten billion vertices. Build Rooted, call distance_sums and scan the returned array once. Keep the smallest answer and its vertex label.

In our six-vertex example the optimum total is eight. Both 0 and 1 achieve it. The tie rule chooses 0. The eccentricity objective from the previous lesson also chooses 0 here, but the two objectives can differ. A large branch can make the total-distance optimum favour that branch even if a long thin branch determines the maximum distance.

Try a chain with five vertices. The sum at endpoint 0 is 0+1+2+3+4=10. The subtree sizes for subsequent vertices are 4,3,2,1. Apply the formula across the chain. Move changes are -3,-1,+1,+3, giving answers 10,7,6,7,10. The middle vertex minimises the sum.

If the task instead asks for the average distance to all other vertices, divide each sum by n-1 when n>1. For n=1 the average to an empty set needs a convention from the statement. Since the denominator is identical for all vertices, the minimum-sum vertex also minimises the average when n>1.

### Weighted destinations

Suppose every village x requests demand[x] packages. The cost of a depot is the sum of demand[x] times the distance to x. The same edge argument holds. Define mass[u] as the sum of demands in u's subtree and total as the mass of the root.

The inward sum adds sub[v]+mass[v] for every child. Moving to v decreases the contribution from its component by mass[v] and increases the other component by total-mass[v]. Thus ans[v]=ans[u]+total-2*mass[v].

For nonnegative demands this models weighted delivery cost. A vertex with zero demand can still be a valid depot. Check integer limits using the maximum possible total demand times the greatest distance.

This derivation shows why the rerooting formula is not a memorised special case. The movement changes one quantity for each vertex. Summarising the affected component gives the change in the aggregate.



### Where the picture breaks

The bridge analogy depends on removing an edge splitting the graph. In a graph with alternative routes, some destination distances might stay the same when the depot moves. The signed change derived here relies on unique paths and unit edges.

### Mistakes and misconceptions

> [!watch] Using size[u] rather than size[v]
> On a chain 0-1-2, moving from 0 to 1 changes by 3-2*2=-1. Using size[0]=3 gives -3.

> [!watch] Not counting `v` itself
> You move from the centre of a star with 5 leaves to a leaf. The leaf comes 1 closer, the 5 others go 1 farther away: +4. If the leaf's part has the size 0, you compute +6. The size includes `v`.

> [!watch] The wrong sign
> On the chain 0-1-2 the sum for 0 is 3, for 1 it is 2. With `2 · size − n = 2 · 2 − 3 = +1` you get 4. The vertices below come closer, so they count negatively: `n − 2 · size[v]`.

> [!watch] Forgetting the edge to the child
> Two vertices, one edge: the sum for the root is 1. If you add only the sum of the child, 0, the result is 0. Each vertex below the child is one step farther from the parent: add `size[child]`.

> [!watch] Reading the parent's value too early
> The formula needs the finished answer of the **parent**. If you go through the list from the back, it is still 0 there, and all values below are too small. Two passes: first from the leaves to the root, then from the root to the leaves.

> [!watch] Sums in `int`
> At the end of a chain of 200,000 vertices the distances 1 to 199,999 add up to about 2 · 10^10, ten times the limit of `int`. The shift from parent to child then carries the error through the whole tree. Use `long long`.

> [!watch] Changing the sizes on the way
> You "move the root" to `v` and swap the sizes of both ends. For the next child of the old root they no longer fit. The formula needs only the sizes from the first pass. Leave them as they are.

### Check yourself

What is the total distance from a single vertex to the whole tree?

<details class="answer">
<summary>Its only distance is to itself.</summary>

0. There is only the distance from the vertex to itself.

</details>

A tree has n=10 and a child subtree of size 7. What is the change moving to the child?

<details class="answer">
<summary>Count closer and farther.</summary>

`10 − 2 · 7 = −4`. Seven vertices come one step closer, the other three go one step away.

</details>

What happens when size[v]=n/2?

<details class="answer">
<summary>Both sides have equal size.</summary>

Nothing: as many vertices come closer as move away, so the sum stays the same.

</details>

Why does the inward sum add size[v]?

<details class="answer">
<summary>Every route starting at the parent includes one extra edge.</summary>

There are size[v] destinations that each receive one extra unit.

</details>

What formula applies to an edge of weight 4?

<details class="answer">
<summary>Each changed distance changes by four.</summary>

`4 · (n - 2 · size[v])`: every vertex comes closer or moves away by 4.

</details>

How do weighted demands modify the formula?

<details class="answer">
<summary>Replace counts by total demand.</summary>

Replace the number of vertices by the demand: `total - 2 · demandBelow[v]`.

</details>

### Change one thing

Add a new leaf 6 to vertex 5 in the earlier tree. From 0 it is distance three, so the root sum grows from 8 to 11. The subtree of 2 now has size three out of seven. Moving to vertex 2 adds 7-6=1, giving total 12.

### Variants and extensions

For distances on nonnegative weighted trees use weighted edge contributions. For total demand, replace counts by masses. When both apply, multiply the mass difference by the edge weight. For the sum of squared distances, the update also depends on existing distance sums on each side; the size alone is insufficient.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: TR-05/02.trace.md}}

### Quick recap

Calculate the root's whole-tree distance sum and every subtree size in one inward pass. Moving across an edge changes the total by n minus twice the child's size. Propagate that formula in parent-before-child order.
