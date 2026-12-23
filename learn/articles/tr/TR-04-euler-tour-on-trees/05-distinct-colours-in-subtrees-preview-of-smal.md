---
id: TR-04.05
title: "Distinct colours in subtrees (preview of small-to-large)"
level: L5
hard: false
prereqs: [TR-04.04]
cues: ["distinct colours in subtrees (preview of small-to-large)"]
---

> [!story]
> A park has a tree of zones. Each zone is labelled with the species of a plant it contains. For every zone, count how many different species occur anywhere below it. In a subtree of four vertices with labels oak, oak, pine, oak the answer is two. Summing one per vertex gives four, so the earlier sum technique cannot be used unchanged. We need to remember which labels occur.

### The picture

> [!picture]
> Imagine collecting lists of species from smaller park zones. Each list already contains each species at most once. When two lists meet, keep the larger list and insert the labels from the smaller one. Duplicate labels merge into one entry. Save the count for a completed zone before giving its list to the parent.
>
> | In the situation | In the method |
> |---|---|
> | Species list for a completed zone | Set of colours in the subtree |
> | Keep the larger list | Swap set ownership if necessary |
> | Copy entries from the smaller list | Set insertion |
> | Record count before passing list upward | answer[u] |

![Reverse preorder merges colour sets from children into their parent and records each answer.](img/05.svg)

### The idea in plain words

The subtree range still tells us exactly which vertices belong to a subtree. The difficulty lies in the aggregate. A distinct count is the size of a set of values. The same value may appear in several branches, so adding their individual distinct counts can double-count colours.

For every vertex we want a set containing all colours of its descendants and itself. A leaf has a set containing just its own colour. A parent takes the union of its children's sets and adds its own colour. The result is the information we need.

If you copy every child's entire set into a brand-new empty parent set, a chain of distinct colours is expensive. The leaf has one colour, its parent has two, the next has three, and so on. The insertion count grows quadratically. We can preserve the largest set already built and insert the smaller ones into it. This method is called small-to-large merging.

### A tiny example by hand

Use the seven-vertex tree from earlier. Assign colours by vertex label as follows.

| Vertex | 0 | 1 | 2 | 3 | 4 | 5 | 6 |
|---|---|---|---|---|---|---|---|
| Colour | amber | blue | amber | blue | green | green | blue |

Preorder is 0,1,3,4,2,5,6. To process children before parents, read that order backwards. Start with vertex 6. Its completed set is {blue}. Record answer[6] = 1. Transfer the set to its parent, vertex 5.

Vertex 5 already has blue from its child. Insert green, record answer[5] = 2 and transfer {blue,green} to vertex 2. Insert amber at 2, record answer[2] = 3 and transfer {amber,blue,green} to vertex 0.

Then process vertex 4, with set {green}. Pass it to vertex 1. Process vertex 3, with set {blue}. Merge the two single-entry sets at 1. Finally process vertex 1 by adding blue. Blue is already present. Its completed set is {blue,green}, so record answer[1] = 2.

The root receives this set. It already has all three colours from the other child. Insert blue and green from the smaller set, which leaves the larger one unchanged. Insert the root's amber, which also already exists. The root's answer is three.

| Completed vertex | Set at completion | Saved answer |
|---:|---|---:|
| 6 | blue | 1 |
| 5 | blue,green | 2 |
| 2 | amber,blue,green | 3 |
| 4 | green | 1 |
| 3 | blue | 1 |
| 1 | blue,green | 2 |
| 0 | amber,blue,green | 3 |

> [!pause] Why is answer[1] still two after the root has received its set?

We stored the numerical answer before transferring ownership. The set may be reused and changed after that point. The saved number remains intact.

### The precise version

Construct a Tour. Iterate its order from the last vertex to the first. Maintain an optional set for every vertex. A present set at an unfinished vertex contains the colours of the child subtrees that have already been processed.

For the current vertex u, create its set if necessary, insert its own colour and record the set's size as answer[u]. If u has a parent p, ensure p has a set. Compare the two sizes. If p's set is smaller, swap ownership of the two sets. Insert every element of the smaller set into the larger one, then destroy the smaller set. The parent now owns the union.

Swapping ownership means that the actual tree labels do not change. The pointers to data change. There is no copying of the larger collection just to change which vertex owns it.

Use a balanced ordered set because it supports inserting a value and suppressing duplicates in O(log n) worst-case time per attempt. Colours may be arbitrary integers. There is no need to allocate an array as large as the largest label.

### Why it works

Reverse preorder places every child before its parent. That follows from the fact that preorder enters a parent before entering any descendant. When reversed, the order respects the dependency of each parent on all its descendants.

Induct on the processed vertices. Initially no child has finished and every set is empty or absent. At any unfinished vertex, the accumulated set is the union of the colours in the completed child subtrees that have already transferred to it.

When u becomes current, all its children have finished. Their colours are already in its accumulated set. Inserting colour[u] therefore produces the set of colours over the entire subtree of u. The answer recorded at that point is its exact cardinality.

If u has a parent, transferring the union maintains the parent's invariant. Swapping two set pointers does not change the union. Inserting the smaller set into the larger one produces exactly that union, even when some colours exist in both. Destroying the smaller now removes only redundant storage. The saved answers do not depend on that storage.

This proof applies whether all colours are unique, all equal or mixed. It also explains why saving each answer is important. The parent can later reuse the child's data structure and change its contents.

### What it costs

It is tempting to argue that every merged colour at least doubles the set's size. Duplicates make that argument unreliable. If we merge two sets that both contain blue and green, the resulting set can still have size two.

Instead, count the original vertices represented by each current set. Think of each bag as carrying a disjoint group of vertices, even though the code stores only their distinct colours. When a child bag meets a parent bag, these vertex groups are disjoint. Their masses are their numbers of represented vertices.

The number of colour insertions attempted in a merge is the smaller distinct-set size. Each set size is bounded by its vertex mass. Thus the number of attempts is at most the smaller vertex mass, regardless of which set pointer is retained.

For analysis, charge at most one unit to each vertex in the smaller-mass group. After merging, each charged vertex belongs to a group of at least twice its previous mass. A group can contain at most n vertices. Each vertex therefore receives at most O(log n) charges across the whole traversal.

This bounds the total number of attempted insertions from merges by O(n log n). Inserting each vertex's own colour contributes another n attempts. Each ordered-set insertion requires O(log n) time, even when the colour is already present. The total runtime is O(n log^2 n).

At any moment the represented vertex groups are disjoint. Each stored distinct entry costs one set node and there can be at most n such entries outside a merge. During copying into the retained set, at most another n entries are temporarily present. Thus memory is O(n), including the pointer array, Tour and answers. This bound also depends on releasing the smaller set after each merge.

With n = 200,000, a balanced set always has a manageable logarithmic height, but its individual node allocations have noticeable overhead. For some static distinct-subtree tasks, an offline Fenwick approach can achieve O(n log n). We will preview it below.

### C++20 code

{{code: TR-04/tree.hpp region=colours}}

The vector stores unique_ptr objects. Each pointer owns a dynamically allocated set, or holds null. When the current vertex is processed, its bag may already exist because children transferred their bags earlier.

The set insert operation accepts a single colour or a pair of iterators. Inserting a range copies its distinct labels into the receiving set. If a label occurs in both collections, the set keeps one copy.

The swap changes pointer ownership in constant time. It does not move all the elements. After the merge, bag[u].reset() destroys the losing set. The parent's pointer refers to the retained union. The root needs no transfer, so it finishes with its full set.

{{code: TR-04/tree.hpp region=tour}}

The code uses reverse order from this traversal rather than a recursive postorder function. Its correctness depends on every parent appearing before its children in order. This avoids recursion depth problems even on a long chain.

### Example problem E1

An organisation has a reporting tree. Each employee knows one foreign language, represented as a code. For every manager, output the number of different languages spoken by employees in their team, including themselves.

Choose the manager at the top as the root. Read the n colours, then the tree, build Tour and call distinct_colours. Print one answer for each original label. The code does not require colours to be dense or positive.

Consider a manager with two child teams whose language sets are {2,4,9} and {4,7}. Keep the first set because it is larger. Insert 4 and 7. The resulting set is {2,4,7,9}, of size four. Suppose the manager speaks language 7. Inserting it leaves the answer unchanged. If they instead speak language 11, the answer becomes five.

The direct count of employees may be much greater than five. The union keeps the information required for different language codes. Other details such as frequency are lost, so a task that asks for the most frequent language would need a map from language to frequency.

### An offline range alternative

There is another useful connection to entry ranges. Flatten the colours, then scan the array from left to right. Maintain a BIT with a 1 at the most recent occurrence of each colour seen so far. On seeing a colour again, remove its previous 1 and place a new 1 at the current index.

For a query interval [l,r), answer it immediately after processing index r-1. Each colour occurring inside the interval has its most recent occurrence at or after l and before r, so contributes exactly one to the BIT range sum. All other colours contribute zero.

For colours [a,b,b,c], after processing position 3 the active positions are 0,2,3. The interval [1,4) contains the active positions 2 and 3, so its distinct count is two. Answering all subtree ranges by increasing exclusive right boundary gives O(n log n) Fenwick work, with a map or compressed array for last occurrences.

That is an alternative for fixed colours and queries known in advance. Small-to-large merging prepares you for richer per-subtree information, such as frequency maps and collections of statistics. The full development belongs to TR-06.



### Where the picture breaks

Physical species lists might need to be preserved for every zone. Our solution saves only each zone's count and allows its set to be consumed. Keeping a full independent set for every vertex may demand quadratic space on a chain.

### Mistakes and misconceptions

> [!watch] Adding child cardinalities
> Sets {2,4} and {4,7} have counts two and two, but their union has size three. Insert actual labels.

> [!watch] Forgetting the vertex's own colour
> A leaf with the colour green has no children, so its set stays empty, and you report 0 colours. In a chain each number is one too small when the colours differ. Insert the own colour **before** you read the size.

> [!watch] Going through the entry order from the front
> Vertex 1 comes before its children 3 and 4. If you finish it first, their sets are still empty, and you count one colour instead of two. Go through the list from the back: then every child is ready before its parent.

> [!watch] Copying the child's set in any case
> A chain of 100,000 vertices with different colours: the lowest set travels up and is copied at each step, with 1, 2, 3, … elements. That is 5 · 10^9 insertions. Take over the larger set with `swap`, and insert only the smaller one.

> [!watch] Storing a pointer to the set as the answer
> For the child you store "its set", and later the parent takes over the same set and adds its colour. When printing, the child shows 2 instead of 1. Store the **number** at the moment when the vertex is finished.

> [!watch] Not emptying the smaller set
> After pouring, the elements stand in both sets. Along many levels this adds up to `n log n` stored elements, for 200,000 vertices several hundred megabytes. Clear the smaller one, or replace it by an empty set.

> [!watch] Subtracting distinct prefix counts
> For [a,b,a], distinct(first 3)-distinct(first 1)=1, but [1,3) has two colours. Use actual unions or last occurrences.

### Check yourself

What are the answers on a chain of three equal colours?

<details class="answer">
<summary>Duplicates collapse.</summary>

1, 1, 1. Every subtree contains only this one colour.

</details>

What happens when the parent bag is empty?

<details class="answer">
<summary>Compare its size to the child's.</summary>

Take over the child's bag with `swap`. That costs one step, no matter how large it is. The child then holds the empty bag, and the parent goes on with the full one.

</details>

Why can reverse preorder replace recursive postorder here?

<details class="answer">
<summary>Check the order of every edge.</summary>

A parent appears before each child in preorder, so reversing processes the child first.

</details>

Do equal-sized sets always double in size when merged?

<details class="answer">
<summary>Consider identical sets.</summary>

No. Two sets of the same size may contain the same colours, and then the union is not larger. What at least doubles is the number of vertices behind the set, and the proof counts those.

</details>

What if a colour is negative?

<details class="answer">
<summary>A set is keyed by the value.</summary>

Nothing changes. A `set` only compares values and does not use them as positions. In an array of counters, however, a negative colour would need compression first.

</details>

When can the offline BIT answer [l,r)?

<details class="answer">
<summary>Find the last position needed.</summary>

As soon as the scan has passed `r − 1` and before it takes in position `r`. Then the marks show the last occurrence of each colour up to exactly this point.

</details>

### Change one thing

Change vertex 4 from green to blue in the example. Vertex 1's set becomes {blue}, so its answer drops to one. Vertex 2 retains all three colours because it contains amber, green and blue. The root still has three.

### Variants and extensions

Replace each set by a map from colour to count for frequency queries. During merges add counts for equal colours instead of merely inserting keys. Carry over the same ownership approach, but prove the cost for the operations you actually perform. Dynamic recolouring introduces a new problem because saved subtree answers can become stale.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: TR-04/05.trace.md}}

### Quick recap

Process vertices in reverse entry order. Merge smaller colour sets into larger ones, save each completed count, and transfer ownership to the parent. Charge merge work by represented vertex masses to handle duplicate colours safely.
