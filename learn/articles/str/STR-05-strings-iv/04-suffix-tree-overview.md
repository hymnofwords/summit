---
id: STR-05.04
title: "Suffix tree (overview)"
level: L7
hard: false
prereqs: [STR-05.03]
cues: ["suffix tree", "compressed trie of suffixes", "Ukkonen", "branching substrings", "suffix tree from LCP array", "end marker"]
---

> [!story] The index at the back of the book
> An indexer wants a structure where any phrase of a book can be looked up letter by letter. Writing every suffix on its own branch of a huge diagram would need billions of strokes.
>
> The indexer sees that most branches run a long way without forking. So the diagram draws only the forks and the ends, and writes beside each line "see page so and so, so many letters" instead of copying the letters.

The **suffix tree** is the trie of all suffixes of a string with every unbranched path squeezed into one edge. It has at most about `2n` nodes, and each edge stores a pair of positions in the text instead of letters.

This section is an overview: what the tree is, why it is small, how it relates to the suffix array and the automaton, and how to obtain its shape without the intricate linear construction.

### The picture: forks and ends only

> [!picture] Squeeze the straight runs
> A node is kept where the text branches, or where a suffix ends.
>
> | In the index | In the program |
> |---|---|
> | a branch point | an internal node |
> | the end of an entry | a leaf |
> | see page, so many letters | edge as a pair of positions |
> | a special mark at the end of the book | the `$` terminator |

![Every substring is a path from the root; only forks are nodes.](img/tree.svg)

### The idea in plain words

Add a character `$`, smaller than every letter and used nowhere else, to the end. Then no suffix is a prefix of another, so every suffix ends at its own leaf: there are exactly `n + 1` leaves. Every internal node except possibly the root has at least two children, so there are fewer internal nodes than leaves.

The tree can be read from a sorted list of suffixes. Visiting suffixes in order is a depth-first walk of the tree, and the common prefix of neighbours tells where the walk turns.

### A tiny example by hand

Take `aba$`. Its suffixes are `aba$`, `ba$`, `a$`, `$`.

> [!pause] Before the table: predict
> Where does the tree branch below the root?

> [!pause] Predict first
> How many nodes does the whole tree have?

<details class="answer">
<summary>Then check</summary>

Six: the root, one branch and four leaves, one for each suffix.

</details>

{{trace: STR-05/tree.trace.md}}

After the single letter `a`, which is followed once by `b` and once by `$`.

### The precise version

The program sorts the suffixes, then adds them one by one while keeping the stack of string depths along the path to the most recent leaf. For a new suffix sharing `h` letters with the previous one, pop every depth greater than `h`. If the depth now on top is smaller than `h`, the path splits inside an edge: push `h` as a new node. Then push the leaf.

The number of letters on all edges is the sum, over the suffixes in order, of length minus shared letters. That is also the number of different substrings of the text with its marker.

{{code: STR-05/tree.teach.cpp region=solve}}

Rules to remember:

1. **Add a unique smallest terminator.**
2. **Edges store positions,** never copies of text.
3. **Leaves:** one per suffix, `n + 1` in all.
4. **Internal nodes are exactly the branching substrings.**

### Why it works

**In one breath.** Each new suffix in sorted order leaves the previous path at depth equal to their common prefix, and adds one leaf and at most one branching node.

**In more detail.** In a trie, a depth-first traversal in letter order visits the leaves in sorted order of their strings. The path to two consecutive leaves is shared up to their longest common prefix, so the new leaf branches there. The stack holds the node depths on the current path; popping the deeper ones closes finished subtrees. A new internal node is needed only when no node sits at depth `h` yet. Since each suffix adds one leaf and at most one split, the count is at most `2n + 2` including the root.

The letters added by a suffix are those past the shared part, and they are new to the trie, so summing them counts every trie node except the root, which is the number of distinct substrings.

**Check on the tiny example.** For `aba$`: sorted suffixes `$`, `a$`, `aba$`, `ba$` share 0, 0, 1, 0 letters. Letters added: `1 + 2 + 3 + 3 = 9`, nodes `1 + 4 + 1 = 6`. ✓

### What it costs

The program here sorts suffixes by direct comparison, which is `O(n^2 log n)` in the worst case and is meant for understanding. With the doubling or linear suffix array and the linear LCP algorithm the whole construction is `O(n log n)` or `O(n)`. Ukkonen's algorithm builds the tree directly, online, in `O(n)`.

| structure | nodes or entries | memory per letter |
|:---|:---|:---|
| suffix trie | up to about `n^2 / 2` | far too much |
| suffix tree | at most about `2n` | large constant |
| suffix automaton | at most about `2n` states | large constant |
| suffix array with LCP | `2n` integers | smallest |

### Example problem E1: size of the tree

> **Problem.** Print the number of nodes of the suffix tree of `s$`, root and leaves included, and the total number of letters on its edges.
>
> Limits: `n ≤ 12` in the tests.
>
> Example: `aba` gives `6 9`.

**Plan.** Sorted suffixes and a stack of depths.

**Testing.** Compared with a definition-based count: branching substrings are those followed by at least two different characters.

**Contest version.**

{{code: STR-05/tree.contest.cpp region=snippet}}

### What the tree answers

**Is** `p` **a substring?** Walk from the root along `p`, comparing with the edge labels: `O(length of p)`.

**How often does it occur?** The number of leaves below the point reached.

**Longest repeated substring:** the deepest internal node by string depth.

**Longest common substring of two texts:** build the tree of `a#b$` and take the deepest node with leaves from both sides.

**Number of distinct substrings:** total edge letters, minus the substrings that contain the marker, which are `n + 1`.

### Relation to the other structures

An internal node of the tree corresponds to an **LCP interval** of the suffix array: a maximal run of neighbouring suffixes sharing at least some length. Anything that is a tree walk can therefore be done with the array and a stack, which is why contest programs rarely build the tree itself. The suffix link tree of the automaton built on the **reversed** string is the suffix tree of the original string without the marker, so the automaton construction of the first section is also a practical way to build a suffix tree.

### Ukkonen in one paragraph

Ukkonen's algorithm adds one letter at a time. Leaf edges are stored as running "to the current end", so they grow by themselves. An active point marks where the next insertion happens, and suffix links jump from one insertion to the next. Each letter is then handled in amortised constant time. The details are easy to get wrong; learn it from a full treatment before relying on it, and keep the array or automaton for contests. This section does not include an implementation of it.

### Worked example: splitting an edge

While adding `aba$` after `a$`, the previous path is root, then a leaf at depth 2. The shared length is 1. Popping the leaf leaves only the root at depth 0, which is smaller than 1, so a node at depth 1 is created on the edge to the old leaf, and the new leaf hangs beside it.

### Edge labels in practice

Store for each node its parent, its string depth and one starting position of a suffix passing through it. The label of the edge from parent to child is then the slice of the text from `start + parent depth` to `start + child depth`. No letters are ever copied, which is the whole reason the tree fits in linear memory. When comparing a pattern against an edge, compare letter by letter against that slice and stop at the first mismatch.

### Where the picture breaks

> [!picture] Where the book index differs
> The tree points into the text.
>
> | The picture says | What to remember |
> |---|---|
> | entries copy the phrase | edges store two positions |
> | every letter is a fork | only real branchings are nodes |
> | the index is written once | online building needs Ukkonen |
> | phrases are words | any substring is a path |

### Mistakes and misconceptions

> [!watch] Leaving out the end marker
> In `aba` the suffix `a` is also the beginning of `aba`. It ends in the middle of an edge and has no leaf of its own. The tree has two leaves for three suffixes, and counting leaves gives a wrong number of occurrences. With `$`, every suffix ends at a leaf.

> [!watch] Storing the text on the edges
> The edges to the leaves of `abcd…` have the lengths n, n - 1, n - 2 … For 10^5 letters, copies need 5·10^9 characters. Store two numbers per edge, the start and the end in the text. The letters are already there.

> [!watch] A marker that occurs in the text
> If the text contains `$` itself, a suffix can again be the beginning of another one, and the order of the letters is wrong too. Leaves disappear, and the counts are too small. Choose a character that is smaller than all others and occurs nowhere.

> [!watch] Creating a node when one already exists at that depth
> Two suffixes share 2 letters, and the stack already has a node of depth 2. If you split without a test, a second node of depth 2 appears with an edge of length 0. Paths and counts then go wrong. Pop first. Split only if the top is **shallower** than the shared length.

> [!watch] Counting nodes where letters are meant
> In `banana$` the node for `ana` is only two edges below the root, but its string has three letters. For "longest repeated substring", the depth in **letters** decides. Store the string depth in each node.

> [!watch] Recursing over a deep tree
> The text is 200,000 times the letter `a`. Each suffix is the beginning of the next one, so the tree is a chain with one level for each letter. A recursive walk needs 200,000 calls inside each other and can crash. Random texts give shallow trees and hide this. Use your own stack.

> [!watch] Sorting copies of all suffixes
> It works for `banana`. For 10^5 letters the copies take 5·10^9 bytes, and for `aaaa…` each comparison reads a whole suffix. Use a suffix array with its LCP values, and build the tree from the two in linear time.

### Check yourself

**1. Predict.** Leaves of the tree of `aaaa` with marker.

<details class="answer">
<summary>One per suffix</summary>

Five: one for each of the four suffixes, and one for the marker alone.

</details>

**2. True or false.** The tree has at most about twice as many nodes as letters.

<details class="answer">
<summary>Branching argument</summary>

True. There are `n + 1` leaves, and fewer inner nodes than leaves, because each of them branches.

</details>

**3. Find the bug.** The stack is not popped before testing for a split.

<details class="answer">
<summary>Old branches</summary>

The top still holds the old leaf, so no node is ever created.

</details>

**4. What changes if....** you need occurrence counts?

<details class="answer">
<summary>Leaves</summary>

Count the leaves below each node. When a node is popped, add its number to its parent.

</details>

**5. Compute by hand.** Nodes for `ab` with marker.

<details class="answer">
<summary>No repeats</summary>

4: the root and three leaves. No letter occurs twice, so nothing branches below the root.

</details>

**6. Explain it back.** Why is the suffix trie too big?

<details class="answer">
<summary>Every substring is a node</summary>

It has one node for each different substring, up to `n(n + 1)/2`. The suffix tree joins paths without branches into one edge.

</details>

**7. Cost.** Which structure uses least memory?

<details class="answer">
<summary>Integers only</summary>

The suffix array with its LCP values: two numbers per letter, and no children lists.

</details>

### Worked example: banana

The suffixes of `banana$` in sorted order are `$`, `a$`, `ana$`, `anana$`, `banana$`, `na$`, `nana$`, and each shares 0, 0, 1, 3, 0, 0 and 2 letters with the one before. Walking the list, a branching node appears at depth 1 (the string `a`), another at depth 3 (the string `ana`), and a third at depth 2 (the string `na`). With the root that makes four internal nodes, and with seven leaves the tree has eleven nodes.

The deepest branching node is at depth 3, so the longest repeated substring is `ana`. The node `ana` has two leaves below it, so `ana` occurs twice. The node `a` has three leaves below it, so `a` occurs three times. All of these answers were read from the shared-prefix numbers without drawing a single edge, which is exactly why the array form is preferred in practice.

The letters on the edges add up to the lengths of the seven suffixes, 1, 2, 4, 6, 7, 3 and 5, less the shared letters, which sum to 6. That gives 22. The marker belongs to seven of those substrings, leaving 15, the number of different substrings of `banana`.

### A habit worth keeping

When a problem is described in terms of a suffix tree, translate it before coding. A node becomes a range of neighbouring suffixes, its depth becomes the smallest shared length inside the range, and a child becomes a smaller range inside it. A stack that merges ranges as the shared lengths fall does the work of a tree walk in a dozen lines.

### Change one thing

You must find the longest substring that appears at least three times. Predict. Take the deepest node, by string depth, with at least three leaves below it, or a window of three in the suffix array.

### Variants and extensions

- **Ukkonen.** Builds the tree letter by letter in linear time. All leaves grow by themselves, and suffix links lead to the next place.
- **Nodes without a tree.** Each inner node is a range in the suffix array whose LCP values are at least some `ℓ`. A stack finds all of them ([[DS-12.01]]).
- **Several texts.** Join them with different separators and mark which text each leaf comes from ([[STR-06.01]]).
- **Automaton of the reversed string** as a tree builder.

### What to practise next

- Draw the tree of `banana$`.
- Count its nodes with the program and by hand.
- Then read the automata section.

### Quick recap

- Trie of suffixes, paths squeezed.
- At most about 2n nodes.
- Terminator gives one leaf per suffix.
- Obtainable from the sorted suffixes.
