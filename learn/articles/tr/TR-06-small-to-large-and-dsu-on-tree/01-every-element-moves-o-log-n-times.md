---
id: TR-06.01
title: "Every element moves O(log n) times"
level: L6
hard: true
prereqs: [DS-09]
cues: ["every element moves O(log n) times"]
---

> [!story]
> A university has a hierarchy of departments. Every employee has a job code. For each of 200,000 offline questions, count employees with a specified code under a given department. Scanning every subtree for every question can be quadratic. We can construct frequency maps for subtrees, answer the questions when a map is complete, and reuse the map while building its parent's data. The trap is repeatedly copying a large map.

### The picture

> [!picture]
> Imagine boxes of indexed staff cards. Two boxes need to be combined. If one has two cards and the other has a thousand, retain the large box and move the small box's contents. Each time a card moves, the box that holds it becomes at least twice as large, provided all cards are stored individually.
>
> | In the situation | In the method |
> |---|---|
> | Box | Collection owned by a subtree |
> | Staff card | Individual element |
> | Move smaller box contents | Insert smaller collection into larger |
> | Combined box | Union of the original disjoint groups |

![Merging disjoint groups by retaining the larger collection, then merging overlapping map keys.](img/01.svg)

### The idea in plain words

Process a rooted tree from children to parents. Each completed child map contains frequencies of every value in that child's subtree. At its parent, we combine the child maps, add the parent's own value and answer all questions attached to that parent.

Map entries can be reused. Once the questions for a child are answered, that child map is no longer needed independently. Instead of copying the child's entire collection into a fresh parent map, compare the sizes. Retain the larger map and insert the entries from the smaller one. When keys overlap, add their frequencies.

Small-to-large merging exploits a repeated multiplication effect. In a collection of individual elements, each moved element joins a group at least twice the size of its previous group. Since the entire tree has n elements, each element can undergo at most logarithmically many such moves.

Frequency maps compress duplicate keys. That creates an extra subtlety: two maps can have the same keys. Their union may scarcely grow. We will justify the same overall insertion bound with a proof that counts the original vertices rather than assuming every key doubles its map size.

### A tiny example by hand

Use six vertices with edges 0-1,0-2,1-3,1-4,2-5. Values in label order are 8,3,8,5,3,5.

Reverse preorder processes 5,2,4,3,1,0. Vertex 5 has the map {5:1}. Passing it to 2 retains the child's existing map, since the parent currently has an empty collection. Insert vertex 2's own value 8, giving {5:1,8:1}. Answer any questions for vertex 2 now, then transfer the map to 0.

Vertex 4 produces {3:1}, and vertex 3 produces {5:1}. Both pass to vertex 1. Combine the two maps, then insert vertex 1's value 3. The completed map at 1 is {3:2,5:1}. A question for value 3 at vertex 1 returns two.

The root now has one child map {5:1,8:1} and one {3:2,5:1}. Retain either because their sizes tie. Combine them, obtaining {3:2,5:2,8:1}. Insert the root's own value 8 to get {3:2,5:2,8:2}.

| Completed vertex | Map | Count of 3 |
|---:|---|---:|
| 5 | 5:1 | 0 |
| 2 | 5:1,8:1 | 0 |
| 4 | 3:1 | 1 |
| 3 | 5:1 | 0 |
| 1 | 3:2,5:1 | 2 |
| 0 | 3:2,5:2,8:2 | 2 |

> [!pause] Why are there two instances of value 5 in the root even though each child map contains only one key 5?

A map key represents a frequency. Adding the two frequencies produces a count of two, while retaining one key.

### The precise version

Attach every query (value x, output ID) to its requested subtree root before processing. Build a preorder list with parent and child information. Process vertices in reverse order.

Maintain a frequency map bag[u] for each vertex. Initially every map is empty. At u's turn, its children's completed maps have already been transferred into bag[u]. Increment the count for key[u]. Answer all queries attached to u by looking for their keys, storing zero for absent keys.

If u has parent p, compare bag[p].size() with bag[u].size(). Swap the two containers if the parent owns the smaller one. Iterate through the entries of bag[u], adding each count into bag[p] at its key. Clear bag[u] afterwards. The operations preserve aggregate frequencies regardless of which map was larger.

The query ID matters. We may process queries in an order different from the input. Save each answer at the index of the original query and print that answer array in input order.

### Why the map is correct

At any unfinished vertex u, its map represents the contributions from completed child subtrees transferred to it so far. Every vertex from such a child subtree contributes exactly one count to its key.

When processing u, every child is finished because reverse preorder places descendants before ancestors. Incrementing key[u] adds the remaining vertex. Its map now contains exactly all frequencies in u's subtree.

A map merge adds frequencies for equal keys and preserves distinct keys from either operand. Since the represented child vertex groups are disjoint, the resulting frequencies count each original vertex exactly once. Swapping containers preserves both sets of counts before the addition. Clearing the consumed map cannot affect the other container.

The saved query answers remain correct because they were read when the subtree map was complete. This establishes the invariant inductively for every processed vertex and all attached queries.

### Why the work is small

First consider unique keys. If a map of size a moves into a map of size b>=a and there are no duplicates, the new map has a+b>=2a entries. Every moved key sees its collection at least double. A key starting in a singleton collection can experience at most floor(log2 n) such doubling events.

> [!picture]
> For overlapping keys, give each map a hidden bag of original employee IDs. Equal job codes share one frequency-map entry, but their employee IDs remain distinct in the hidden bag.
>
> | Hidden object | Role in proof |
> |---|---|
> | Employee ID | Unit of mass |
> | Number of employees represented | Mass of a collection |
> | Two disjoint employee groups | Combined mass equals their sum |

A map that represents a group of a vertices has at most a distinct keys. Consider two maps with vertex masses a and b. Their smaller distinct-entry count is at most min(a,b), even if the smaller entry count belongs to the larger mass.

The merge therefore attempts at most min(a,b) insertions. For the analysis, charge those attempts to distinct vertices in the smaller-mass group. At most one charge per vertex is needed for that merge. Each charged vertex now belongs to a group of mass a+b, at least twice the smaller mass. The groups remain disjoint until another merge; ownership swaps do not alter those groups.

A vertex starts with mass one and never belongs to a group larger than n. Each vertex receives at most O(log n) charges. The total of all insertion attempts is O(n log n). This argument covers even a merge of two identical key sets where the actual map size fails to grow.

> [!pause] Two maps have masses 100 and 2, but their distinct sizes are 1 and 2
> Which one do we physically retain, and where can we charge the one copied entry?

Retain the map with two keys, so the other sends one entry. Charge that attempt to one vertex of the mass-two group. Its group grows to mass 102. The proof need not charge the vertex whose key is physically copied.

### What it costs

With std::map, each frequency update or lookup costs O(log n). Initialising all n vertex values costs O(n log n). Merging performs O(n log n) entry insertions, yielding O(n log^2 n). Queries add O(q log n). Traversal is O(n).

Each map entry consumes storage proportional to one key. At any moment the original vertex groups represented by active maps are disjoint, except during a merge while copied entries coexist temporarily. Their combined number of distinct keys is at most O(n). Clearing the consumed map ensures O(n+q) total memory including queries and answers.

Counts fit in int when n<=200,000. Keys may be signed long long. Answer storage needs q entries. Use find for a query so absent keys do not create extra entries that distort the size comparison and memory accounting.

### C++20 code

{{code: TR-06/merging.hpp region=traversal}}

The iterative DFS stores entry and exclusive exit boundaries. It also records parent, depth and the largest child by subtree size for later lessons. A frame records the next neighbour to inspect. On exit, all descendant entries are already known, so its subtree size is tout[u]-tin[u].

{{code: TR-06/merging.hpp region=queries}}

The second routine creates one frequency map per vertex. It processes vertices in reverse preorder and increments the current vertex's own key. It answers all attached questions before transferring the map.

The call bag[p].swap(bag[u]) swaps ownership of two std::map containers with their default allocators. This preserves the entries without copying them individually. After adding smaller-map counts to the retained map, clear discards the now-redundant nodes.

### Example problem E1

A warehouse hierarchy stores a product code at each vertex. Every query specifies a warehouse and a code, and asks how many occurrences of that code lie under its warehouse. The full query list is available from the start. Read the queries, append each to the appropriate vertex's list along with its original position, and process the tree once.

For two warehouses whose maps are {10:1,20:4} and {20:3,30:1,40:2}, retain the three-key map. Add key 10 with count one and add four to the existing count three for key 20. The union is {10:1,20:7,30:1,40:2}. A query for code 20 at the parent returns seven before adding any parent code. If the parent itself carries code 20, the final count becomes eight.

Now query the first child after building the parent's map. Its former collection may have been cleared or transferred. This is why queries for that child must be answered beforehand. The method is offline: all requests are known and a completed child need not retain permanent access to its own map.

The book's merging-data-structures example uses this same offline frequency-query pattern. We use an explicit traversal and query IDs to make the implementation safe for long chains and preserve answer order.



### Where the picture breaks

The staff boxes picture models physical copying of individual cards. A frequency map stores only distinct keys, so it can merge identical keys without increasing its size. The complexity proof must use represented vertex mass rather than relying on map-size doubling for each copied key.

### Mistakes and misconceptions

> [!watch] Counting distinct entries instead of frequencies
> Maps {5:2} and {5:3} combine to {5:5}. The number of keys is still one.

> [!watch] Copying the large map
> On a chain with different keys, the map of the child is inserted into an empty one at every vertex: 1 + 2 + 3 + … steps, for 100,000 vertices 5 · 10^9. `swap` the two maps first; then only the small one is inserted.

> [!watch] Answering after the map is gone
> The map of `v` moves to its parent, and only then do you read the answer for `v`. Now it is empty, or it contains siblings as well. Answer all questions about `v` directly after its last child is merged.

> [!watch] Asking with `[]`
> `count[key]` for a missing key creates an entry with 0. The map grows by questions, "smaller into larger" picks the wrong side, and `size()` as the number of colours is too large. Use `find`.

> [!watch] Overwriting a frequency while pouring
> One child has the value 8 twice, the other four times. With `big[8] = 2` four of them are lost. The right number is 6. Add: `big[key] += count`.

> [!watch] Claiming that each set doubles
> Both children have the colours {1, 2}. The union has two elements, not four. "The set doubles" is wrong here. What at least doubles is the number of **vertices** behind it, and the proof must count these.

> [!watch] Keeping the used maps
> After pouring, the entries of the small map are still in memory. Over all levels this can add up to `n log n` entries. Clear the map as soon as its content has moved.

### Check yourself

How many times can a unique key move in a tree of eight vertices?

<details class="answer">
<summary>Count doublings from one.</summary>

At most three times: the group it lives in at least doubles with each move, 1, 2, 4, 8.

</details>

What is the answer for an absent key?

<details class="answer">
<summary>Use find.</summary>

Zero. Use `find`, so that the question does not create an entry.

</details>

Why must query IDs be retained?

<details class="answer">
<summary>Processing order follows the tree.</summary>

The answers arise in the order in which the vertices are finished, not in the order of the input. With the number, each one is stored in its place and printed correctly at the end.

</details>

What is the map of a single vertex with key -9?

<details class="answer">
<summary>One frequency entry.</summary>

{-9:1}.

</details>

What if two bags contain the same keys?

<details class="answer">
<summary>Counts combine.</summary>

Their counts are added. The number of different keys may stay the same, but the sum of the counts grows by the size of the smaller subtree.

</details>

Why can mass charging ignore which keys moved?

<details class="answer">
<summary>We bound the number of operations.</summary>

The number of attempts is at most the smaller vertex mass, so those vertices provide enough charge slots.

</details>

What changes if updates arrive online?

<details class="answer">
<summary>Think of consumed maps.</summary>

The method cannot answer arbitrary later subtree requests without retaining or rebuilding information. A different structure is needed.

</details>

### Change one thing

Change vertex 4's value in the example from 3 to 5. Vertex 1's map becomes {3:1,5:2}. The root then contains 3 once, 5 three times and 8 twice. The expected sum of frequencies remains six.

### Variants and extensions

If only distinct counts are needed, store a set and save its size. For minimum or maximum frequency statistics, maintain the necessary extra state when a count changes. A hash map offers expected constant-time updates under suitable hashing assumptions, reducing expected merge time, while an ordered map offers logarithmic worst-case operations.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: TR-06/01.trace.md}}

### Quick recap

Answer each subtree's offline queries before consuming its frequency map. Retain the larger map, add the smaller map's counts and clear it. Use original disjoint vertex masses to prove the logarithmic total number of entry transfers even when keys overlap.
