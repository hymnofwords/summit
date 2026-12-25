---
id: DS-17.05
title: "Merging segment trees"
level: L7
hard: true
prereqs: [DS-17.04]
cues: ["merge segment trees", "subtree statistics on a tree", "most frequent colour in every subtree", "combine sparse trees up a rooted tree", "DSU with sets of values"]
---

> [!booknote] No book source
> Segment tree merging is not covered by the books in this library. The complexity argument is written here from first principles. It agrees with public descriptions of the method, and the program is checked against a brute force.

> [!story] The family recipe boxes
> Every person in a family tree has one favourite spice. For each person, you want the commonest spice among that person and all descendants.

With 200,000 people, collecting each subtree separately costs `O(n²)` on a long chain: 2·10^10. A parent's box of tallies is almost the children's boxes put together. The question is how to **pour** one box into another cheaply.

[[TR-06]] solved this by moving the smaller set into the bigger one. Segment tree merging is another answer, and it gives you a tree you can query with ranges.

### The picture: stacking filing trays

> [!picture] Two sets of drawers become one
> Two clerks keep drawers labelled by spice number, built only where something was filed. To combine them, a third clerk walks both cabinets side by side. A drawer that exists in only one cabinet is carried over whole. Only where both have one does the clerk open them.
>
> | In the office | In the program |
> |---|---|
> | a cabinet | the root of a sparse tree |
> | a drawer built only when used | a sparse node |
> | carrying a whole drawer over | returning the other child index |
> | opening two matching drawers | recursing into both |
> | tallies added at the bottom | `best += best` at a leaf |

**Where the picture breaks.** The clerk uses up the second cabinet. After merging, it must not be opened again.

![Two sparse trees merged; only the shared positions are visited.](img/05.svg)

### The idea in plain words

Give each vertex a sparse tree ([[DS-17.02]]) over colours, holding one leaf. Visit vertices from the leaves of the family tree upwards. Merge each child's tree into its parent's. Read the answer at the root of the parent's tree once all its children are in.

> [!pause] First sub-idea
> Tree A holds colour 1 and tree B holds colour 7 out of 8. How many positions do both trees have?
>
> <details class="answer">
> <summary>Only the top</summary>
>
> Only the root. The two paths split immediately, so B's half is attached to A whole.
>
> </details>

### The merge

```pseudo
merge(a, b, lo, hi):
    if a = 0: return b
    if b = 0: return a
    if lo = hi: add b's count into a; return a
    a.left ← merge(a.left, b.left, lo, mid)
    a.right ← merge(a.right, b.right, mid + 1, hi)
    pull(a)
    return a
```

Each node stores the best count in its block, the smallest colour with that count, and how many colours appear. The merge touches **only** places where both trees have a node.

{{code: DS-17/merge.hpp region=node}}

{{code: DS-17/merge.hpp region=single}}

{{code: DS-17/merge.hpp region=merge}}

`single` builds one path, so it creates `O(log C)` nodes, where `C` is the number of colours. Indices, not pointers, because the pool grows.

### The second picture: two piles of books

> [!picture] Shelving a second library
> Books are placed by number. Where the first library has an empty shelf, the second library's whole shelf unit is moved across. Where both have books, you go through them shelf by shelf.
>
> | In the libraries | In the merge |
> |---|---|
> | moving a unit across | attach a subtree, `O(1)` |
> | a shelf both use | one recursive visit |
> | one shelf unit thrown out | one node of `b` retired |

**Where the picture breaks.** Books do not combine into one. Here two counts for the same colour become one number.

### A worked example by hand

Colours 0 to 7. Tree A collects 1 and 6, tree B collects 6 and 7. Then pour B into A.

{{trace: DS-17/05.trace.md}}

The last merge meets four positions in both trees: the root, the node for 4 to 7, the node for 6 to 7 and the leaf 6. Colour 1 sits only in A and colour 7 only in B, so neither is visited. The counter shows eight shared positions in total, because building A and B also used `merge`.

> [!pause] Second sub-idea
> Which colour wins after the merge, and why?
>
> <details class="answer">
> <summary>Six appears twice</summary>
>
> Colour 6, with count 2. Colours 1 and 7 appear once.
>
> </details>

### Why it works

> [!why] One sentence
> A merged node always describes the multiset union of its two old blocks.

**Correctness.** Induction on the block size. A leaf adds the two counts, so it describes the union. If one side is missing, the other side already describes the union. Otherwise both children are unions by induction, and pull recomputes the parent from them.

**Cost.** Count **retired nodes**. A recursive call that goes past the two `if` lines has both `a` and `b`. After it, only `a` is kept, so one node of `b` is never used again. That node cannot be retired a second time. So the number of such calls is at most the number of nodes ever created: `O(n log C)`. Every other call returns at once, and there are at most two of those per real call. The total over all merges is `O(n log C)`, **amortised**.

One merge can still cost a lot. Two full trees over the same colours visit every node. But they cannot do that twice.

> [!hard] Slow down here
> The argument needs `merge` to destroy `b`. If you keep both trees usable by copying nodes, each call creates a node. The bound still holds for time, but memory grows with every call.

### Reading answers at the right moment

After a child is poured into its parent, the child's tree is not safe to use. Some of its subtrees now belong to the parent and will change. So record the answer for `v` when all of `v`'s children have been merged in, and **before** `v` itself is handed up.

The program orders vertices by a breadth-first walk and processes them backwards. That avoids deep recursion on a chain.

{{code: DS-17/merge.hpp region=solve}}

### What it costs

Time `O(n log C)`, memory `O(n log C)` nodes. In a measured run with 200,000 single-colour trees merged in pairs, the program made 3,737,670 nodes and visited 3,423,790 shared positions. So the visits stayed below the nodes, as the proof says. The nodes need 20 bytes each here, about 75 MB.

Compare with small-to-large ([[TR-06]]): `O(n log² n)` with a balanced map, but less memory, and it works with any container. Merging is faster and can answer range questions such as "how many colours below `x`".

### Example problem E1: k-th cheapest in the subtree

**Statement.** Each node of a rooted tree has a price. Answer: what is the `k`-th smallest price in the subtree of `v`?

**First thought.** Sort each subtree. That is `O(n² log n)` on a chain.

**Key observation.** A tree over prices, holding counts, can walk down to the `k`-th ([[DS-10.02]]).

**Solution.** Compress prices. Give each vertex a tree with one count. Merge upwards, and answer all of `v`'s questions at the moment `v`'s tree is complete. Each question walks `O(log C)`.

### A second example: number of different colours

Answering "how many colours in the subtree" needs one more field, `kinds`, which the code already keeps. A leaf of a present colour counts 1, and merging equal leaves must not add them. The test harness caught that mistake at once.

### A third example: DSU with value sets

Join communities as edges arrive, each holding the ages of its people. Keep one sparse tree per DSU root ([[DS-06.01]]). When two roots unite, merge the trees. The same retirement argument gives `O(n log C)` in total.

### The way back: splitting a tree

A merge has an inverse. To cut off the `k` smallest values, walk down one path. Where the left child holds at least `k` values, the whole right child goes to the other tree. Otherwise the left child stays, and you go on to the right with `k` reduced. Only the nodes on this path are created anew, about `log C` of them.

With both operations a surprising problem becomes easy: **sort parts of an array again and again.** Each sorted stretch is stored as one tree plus a direction, rising or falling.

Take 3 1 4 2 5.

1. Sort places 1 to 3 rising. Three trees with one value each merge into `{1, 3, 4}`. The array is 1 3 4 2 5.
2. Sort places 2 to 4 falling. The stretch begins inside the first tree. Split off its smallest value: `{1}` and `{3, 4}`. Merge `{3, 4}` with `{2}`. The array is 1 4 3 2 5.

Each sorting creates at most two splits, so about `2 log C` new nodes. Each merge step destroys one node. Since nothing can be destroyed that was not created, the total is `O((n + q) log C)`.

For a stretch stored as falling, swap the roles: the first `k` places then hold the `k` **largest** values. This is the usual mistake here.

### Where the picture breaks

- **The retired cabinet is gone.** A question about a child, asked after the parent was built, needs the answer saved earlier.
- **Merging is not splitting.** Cutting a tree back apart needs a separate split operation, which this lesson does not cover.
- **Order of the colours matters** for ties. Here the smallest colour wins because the left child is preferred.

### Mistakes and misconceptions

The first six failures use two vertices: a parent 0 and a child 1.

> [!watch] Letting the right child win ties
> Colours 1 and 2. The answer at the root should be colour 1, and `>=` gives 2.

> [!watch] Taking the larger count at a common leaf
> Parent and child both have one item of colour 0. Together there are 2. With `max` the leaf keeps 1, as if both were the same item. Two trees that meet at a leaf stand for different items: add the counts.

> [!watch] Adding the kinds at a common leaf
> Both trees have colour 0, so each leaf says `kinds = 1`. If you add them as you add the counts, the leaf claims 2 different colours in one place. At a leaf, `kinds` is 1 as soon as the count is positive. Adding is right only for **different** halves.

> [!watch] Forgetting to recompute the node after merging
> A tree with colour 1 and a tree with colour 2 are merged. The children are right now, but the root still says `kinds = 1`, its value from before. The answer is read at the root, so you print 1 instead of 2. Pull after both recursive calls.

> [!watch] Returning the empty side
> Writing `if (a == 0) return a` throws the other tree away: again 1 kind instead of 2.

> [!watch] Merging only one half
> If the call for the right child is missing, the parent keeps only its own right side. All colours of the child in the upper half of the range vanish. A test with small colour numbers passes. Merge left with left **and** right with right.

> [!watch] Parents before children
> A chain 0, 1, 2 with colours 0, 1, 1. Merging in increasing order reads the root too early and hands up an unfinished tree. The root should report colour 1 twice.

### Check yourself

**1. Compute.** A tree with `C = 8` colours holds one colour. How many nodes is it?

<details class="answer">
<summary>A path</summary>

Four: the root, two inner nodes and the leaf. Each level halves the range of 8.

</details>

**2. True or false.** One merge can take `O(C)` time.

<details class="answer">
<summary>Full trees</summary>

True, if both trees are full. But each step of a merge removes a node, so the total over all merges stays bounded.

</details>

**3. Predict.** You merge a tree with itself. What happens?

<details class="answer">
<summary>Counts double</summary>

Every shared node is met, and leaf counts double. It is not a legal use.

</details>

**4. Find the bug.** A solver stores `root[v]` and queries it after all merges.

<details class="answer">
<summary>Changed underneath</summary>

Subtrees of `v`'s tree may have been adopted and then modified. Answer offline, at the right moment.

</details>

**5. Which technique?** For each subtree, count distinct values, with memory very tight.

<details class="answer">
<summary>Small-to-large</summary>

A set per vertex, merged smaller into larger ([[TR-06]]). It stores one entry per value, while a tree needs a whole path of nodes for it.

</details>

**6. What changes if** each vertex has a weight and you want the colour with the largest total weight?

<details class="answer">
<summary>Add weights</summary>

The leaves hold totals, and `pull` still takes the larger side. Nothing else changes, because two leaves still add up when they merge.

</details>

**7. Explain it back.** Why can the total number of overlap visits not exceed the nodes created?

<details class="answer">
<summary>One retirement each</summary>

Each visit joins two nodes into one, so one node is retired for ever.

</details>

**Change one thing.** Report the largest colour among ties. Change one comparison in `pull`, and check which of your tests notices.

### Book shelf for this lesson

No book in the library covers this method. The sparse tree comes from [[book:GCP:282|GCP §15.2.2 (p. 274)]]. The merge idea appears in public write-ups on segment tree merging, and the bound above is proved here.
