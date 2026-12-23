---
id: TR-09.04
title: "Tree hashing and isomorphism"
level: L7
hard: true
prereqs: [TR-09.03]
cues: ["tree hashing and isomorphism"]
---

> [!story]
> Two companies use trees to describe their reporting hierarchies. Their employee labels differ, and the ordering of children differs. We need to know whether the trees have the same shape, meaning that one can be relabelled to become the other. Comparing degrees is a tempting shortcut, but two different arrangements can have identical degree sequences. We need a representation that captures the entire branching structure.

### The picture

> [!picture]
> Imagine packaging nested folders so you can compare them without their names. Each folder contains a collection of child folders. First describe the children, sort their descriptions, and wrap them together in an outer pair of brackets. The resulting description is independent of how the folders were ordered on the shelf.
>
> | In the situation | In the method |
> |---|---|
> | Folder | Rooted subtree |
> | Empty folder | Leaf encoding () |
> | Sorted child descriptions | Multiset of child subtree shapes |
> | Outer brackets or interned ID | Canonical code for current rooted subtree |

![Rooted subtree encodings depend on sorted child encodings rather than vertex labels or input order.](img/04.svg)

### The idea in plain words

Two rooted trees are isomorphic when there is a bijection between their vertices that maps the root to the root and preserves adjacency. We do not care about original labels or the order in which child edges appear.

A leaf has the simplest rooted shape. For any internal vertex, its rooted shape is determined by the unordered collection of the shapes of its child subtrees. If we sort their descriptions, the collection obtains a canonical order.

One way to represent that description uses brackets. Encode a leaf as (). An internal vertex encodes each child, sorts those strings, concatenates them and surrounds the concatenation with another pair of brackets.

Full strings can become large on long chains. Instead, assign a unique integer ID to every distinct sorted vector of child IDs. Use one shared dictionary when comparing trees. The dictionary identifies equal vectors exactly, so this technique avoids relying on hash collision probability.

For unrooted trees, choose a root that is preserved under isomorphism. Tree centres, the vertices with smallest eccentricity, satisfy this property. There are one or two. Compute the rooted codes at all centres, sort their IDs and compare the resulting lists.

### A tiny example by hand

A leaf has bracket code (). A vertex with one leaf child has code (()). A vertex with two leaf children has code (()()).

Consider a rooted tree whose root has two children. One is a leaf, and the other has one leaf child. Their child codes are () and (()). Sort them lexicographically, so (()) comes before (). Wrap the concatenation to get ((())()).

If another rooted tree has these child branches in the opposite input order, sorting produces exactly the same code. Renaming vertices also has no effect.

With integer IDs, suppose the leaf's empty vector receives ID 0. A vertex with one leaf child has signature [0] with ID 1. A vertex with two leaves has signature [0,0], receiving ID 2. The root described above has signature [0,1], receiving a distinct ID 3.

| Rooted shape | Sorted child IDs | Interned ID |
|---|---|---:|
| Leaf | [] | 0 |
| One leaf child | [0] | 1 |
| Two leaf children | [0,0] | 2 |
| Leaf and one-edge branch | [0,1] | 3 |

The exact numbers assigned depend on the order of first encounters. What matters is that both tree encodings use the same dictionary. Then equal signatures always receive the same ID and unequal signatures receive different IDs.

> [!pause] Why would the ID 1 obtained from a separate dictionary not necessarily mean the same rooted shape?

The second dictionary might encounter a different signature first and assign it ID 1. IDs are meaningful across trees only when they use a shared mapping.

### Why degree summaries are insufficient

Take two unrooted trees with one branching vertex of degree three. In the first tree the three arms have lengths 1,1,3. In the second tree the lengths are 1,2,2. Both have six vertices and the same degree sequence, namely one degree-three vertex, two degree-two vertices and three leaves.

An isomorphism must map the unique degree-three vertex to the other unique degree-three vertex. It must also preserve distances from that branching vertex to the leaves. The distance multisets {1,1,3} and {1,2,2} differ, so the trees are not isomorphic.

Even comparing the multiset of each vertex's neighbouring degrees is insufficient. Consider three-arm trees with arm lengths 3,3,6 and 3,4,5. Both have thirteen vertices, one central degree-three vertex, three degree-one leaves and nine degree-two vertices. Every arm has at least three edges. In each tree, there are three degree-two vertices adjacent to the centre, three degree-two vertices adjacent to leaves, and three other degree-two vertices adjacent to degree-two vertices on both sides. The corresponding neighbourhood degree signatures match. Yet the arm-length multisets differ, so their shapes differ.

This is why a canonical subtree description is needed. It encodes all descendant structure instead of just local statistics.

### The precise rooted algorithm

For a given root, traverse a parent-before-child order and process it backwards. At u, collect the IDs of each child's completed rooted subtree. Sort the vector. Look up that exact vector in a shared dictionary. If it has not been seen, assign it the next unused integer ID. Set id[u] to the dictionary entry for that vector.

The root's ID represents the entire rooted tree. Compare two rooted trees using the same dictionary. Equal IDs indicate equal shapes.

For unrooted trees of equal size, find their centre sets. Encode each tree rooted at each of its centres, using the one shared dictionary. Sort the resulting one- or two-element ID lists and compare them. If the vertex counts differ, return false immediately.

Centres are defined by eccentricity, and any graph isomorphism preserves distances. Thus it preserves the centre set. There can be two centres, so using only one arbitrarily selected centre could depend on labelling.

### Why the rooted encoding is exact

We prove by induction on the number of vertices in a rooted subtree that two subtrees have the same ID exactly when they are rooted-isomorphic.

The smallest subtree is a leaf. Every leaf has an empty child signature, so every leaf receives the same ID. No non-leaf can have an empty child signature, so a leaf ID does not identify a larger rooted shape.

Assume the claim for smaller rooted subtrees. If two subtrees rooted at u and v are isomorphic, the isomorphism maps u to v and establishes a bijection between their children. Corresponding child subtrees are rooted-isomorphic, so by induction their IDs are equal. The two sorted child vectors are identical. The shared dictionary assigns them the same ID.

Conversely, suppose u and v have the same ID. The dictionary assigns a unique ID to each exact sorted vector; the two child vectors must match. Thus we can pair child subtrees having equal IDs, including repeated occurrences. By induction every paired child subtree has a rooted isomorphism. Their vertex sets are disjoint and there are no edges between different child subtrees. Combine these mappings and map u to v. This gives a bijection preserving all edges of the rooted subtrees.

Therefore ID equality is equivalent to rooted isomorphism. The proof also explains why sorting must preserve multiplicities. A vertex with two identical child branches is different from a vertex with only one such branch.

> [!picture]
> Imagine stamping a sorted list of child-folder catalogue numbers with a new number. Different lists never share a catalogue number. Equal lists get the existing number. The dictionary is shared between every archive being compared.
>
> | Catalogue rule | Exactness condition |
> |---|---|
> | Equal vectors share one ID | Equivalent child multisets |
> | Different vectors get different IDs | No collisions |
> | Repeated entries retained | Child multiplicity preserved |

For the unrooted comparison, if the trees are isomorphic, their centre sets correspond. The rooted shapes at corresponding centres match, so their sorted ID lists match.

Conversely, if the nonempty centre-ID lists match, one centre of the first tree has the same rooted ID as a centre of the second. The rooted equivalence proof produces an adjacency-preserving bijection. Ignoring the roots leaves an unrooted isomorphism.

> [!pause] Can two trees with different centre-set sizes be unrooted-isomorphic?

No. An isomorphism preserves eccentricity and therefore preserves both the centres and their number.

### What it costs

For full bracket strings, a subtree of size m has encoding length 2m. On a chain, building an encoding for every vertex repeatedly processes growing strings, which can cost quadratic time and storage if all strings are retained.

The interned representation stores vectors of child IDs. The total lengths of these vectors across all vertices of one rooted tree equal n-1. Sorting a child vector of length d takes O(d log(d+1)), so the total sorting cost is bounded by O(n log n).

The ordered dictionary compares vectors lexicographically. A lookup or insertion requires O(log n) comparisons, each of which examines at most the length of the queried vector plus a constant. Summing over query-vector lengths and vertex count gives O(n log n) time for these dictionary operations. Storing at most one vector per distinct signature costs O(n) total vector entries for a constant number of encodings.

Computing centres with diameter sweeps takes O(n) time. Encoding at most two centre roots per tree repeats processing only a constant number of times, so comparing two n-vertex trees costs O(n log n) time and O(n) memory in this implementation.

A hash table or compact hash of the sorted child description can improve expected performance in some implementations, but a finite fixed hash may collide unless exact equality is verified. The ordered dictionary here uses exact vector equality. The O(n log n) bound includes sorting and dictionary operations.

### C++20 code

{{code: TR-09/advanced.hpp region=iso}}

rooted_id creates the rooted parent list and processes vertices backwards. For each vertex, gather completed IDs only from its children, sort the vector and emplace it into the dictionary. If the vector already exists, emplace returns its existing entry. Otherwise the current dictionary size supplies a new unique ID.

isomorphic checks tree sizes, uses Diameter to identify centres and encodes each possible centre root using one dictionary object. It sorts the lists and compares them.

{{code: TR-09/advanced.hpp region=distances}}

The Diameter helper finds diameter endpoints and the middle vertex or two vertices on their path. The next lesson explains why these are precisely the centres. For isomorphism the significant property is that all centres are determined by distances and therefore invariant to relabelling.

### Example problem E1

A forest-classification program receives two undirected trees and asks whether their shapes agree. Input labels and adjacency order may be completely different.

Read both graphs and call isomorphic. For two four-vertex stars with different centre labels, their unique centres are found independently. Each centre has three leaf children, so both signatures are [0,0,0] under the same dictionary. Their root IDs match.

Now compare a four-vertex star with a four-vertex chain. The star has one centre, while the chain has two. The centre-ID lists have different lengths, giving false.

Compare two labelled paths of equal length. Their one or two centre-rooted codes agree even when one input reverses the labels. The method uses only rooted subtree shapes, so the adjacency order and labels do not affect the result.

A useful independent brute method for small trees is to build full bracket strings for every possible root and compare the lexicographically smallest string. This avoids using the same centre selection and ID dictionary as the fast method. The stress suite uses this idea for independent comparison.



### Where the picture breaks

Nested folder descriptions ignore child order, as appropriate for unordered rooted trees. If the problem specifies ordered children, sorting would destroy relevant information. Also, integer IDs from separate dictionaries cannot be directly compared because their numeric assignment history may differ.

### Mistakes and misconceptions

> [!watch] Comparing only degrees
> Three-arm trees with lengths 1,1,3 and 1,2,2 share degrees but differ in shape.

> [!watch] Comparing only the neighbourhood of each vertex
> In two trees every vertex may see the same degrees around it, while one tree has arms of length 3 and 3 and the other of length 2 and 4. A signature that looks one step far cannot notice this. Encode whole subtrees from the leaves up.

> [!watch] Not sorting the child numbers
> One tree lists its children as (leaf, chain), the other as (chain, leaf). The shapes are equal, but the vectors `(0, 1)` and `(1, 0)` are not, and you report "different". Sort each vector before you look it up.

> [!watch] Removing equal children
> A root with two leaves has the vector `(0, 0)`. If you use a set, it becomes `(0)`, the same as a root with one leaf. A tree with three vertices then equals one with two. Keep every copy.

> [!watch] A separate dictionary for each tree
> Numbers are given out in the order in which shapes appear. In the first tree 1 may mean "two leaves", in the second "a chain". Equal numbers then say nothing. Use one dictionary for all trees that you compare.

> [!watch] Rooting both trees at vertex 1
> For trees without a root, vertex 1 may be a leaf in one drawing and the middle in the other. The same path of three vertices then gets two different codes. Root at the centre, which does not depend on the labels. With two centres try both.

> [!watch] Believing that equal hash values prove equal trees
> Two different trees can get the same 64-bit number. By chance that is very rare, but for a fixed formula somebody can prepare it. For certainty give each different list of child classes its own number in a map.

### Check yourself

What is the signature of a leaf with integer encoding?

<details class="answer">
<summary>It has no children.</summary>

An empty vector, since a leaf has no children. All leaves share this shape and one number.

</details>

Why do IDs need a shared dictionary?

<details class="answer">
<summary>Numbers are assigned by encounter order.</summary>

Only shared interning makes identical numbers represent identical signatures.

</details>

How many centres can a unit-edge tree have?

<details class="answer">
<summary>Look at the diameter midpoint.</summary>

One, or two that are neighbours. They are the middle of a longest path: a path with an even number of edges has one middle vertex, one with an odd number has two.

</details>

Why preserve duplicate child IDs?

<details class="answer">
<summary>Multiplicity matters.</summary>

Two equal branches are a different shape from one: the tree has more vertices.

</details>

Can equal degree lists prove isomorphism?

<details class="answer">
<summary>Try different arm lengths.</summary>

No. Equal degree lists are necessary, but trees of different shape can share them.

</details>

Why do centres survive relabelling?

<details class="answer">
<summary>Distances are preserved.</summary>

A new numbering does not change any distance. So the vertex with the smallest largest distance stays the same vertex and only gets another name.

</details>

What is the complexity of the exact ordered dictionary implementation?

<details class="answer">
<summary>Account for sorting and lexicographic key comparisons.</summary>

`O(n log n)` time and `O(n)` memory. Each vertex occurs in one child list, all lists together have `n − 1` entries, and sorting and searching add the logarithm.

</details>

### Change one thing

Compare a five-vertex star with another five-vertex star after relabelling its centre as vertex 3. Both unique centre-rooted signatures contain four identical leaf IDs. The trees are isomorphic. Replace one leaf edge by an extension of another leaf and compare again; the resulting branching shape differs.

### Variants and extensions

For coloured or labelled tree isomorphism, include the current vertex's colour or label as part of its signature before interning the sorted child IDs. For ordered trees, retain the specified child order. For weighted edges, include the weight paired with each child ID and sort those combined entries.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: TR-09/04.trace.md}}

### Quick recap

Canonicalise a rooted subtree by sorting its child shape IDs and interning the exact vector in a shared dictionary. For unrooted trees compare codes rooted at invariant centres. Degree summaries are insufficient, and exact interning avoids hash collisions.
