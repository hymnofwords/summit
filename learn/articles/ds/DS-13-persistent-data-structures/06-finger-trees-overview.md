---
id: DS-13.06
title: "Finger trees: a persistent sequence with fast ends (overview)"
level: L7
hard: true
prereqs: [DS-13.01]
cues: ["persistent deque with access by position", "push and pop at both ends and keep every version", "what is a finger tree", "2-3 finger tree"]
---

You want a sequence that can grow at **both ends**, give you the k-th item, and keep **every old version**. A plain `deque` loses old versions. A persistent segment tree has a fixed length. A persistent treap works, but each push costs `O(log n)`. A finger tree makes the ends cheap.

### The idea in plain words

In a balanced tree, the ends are far from the root. A finger tree lifts them up. It keeps the first few items and the last few items right at the top, like fingers resting on both ends. Everything in between goes into a smaller, deeper finger tree.

The trick is in what the middle holds. It does not hold items. It holds **bundles of three** items. Its middle holds bundles of three bundles, so nine items each. Each level down, every element is bigger.

So a tree has three parts:

- **front**: 1 to 4 nodes,
- **middle**: a finger tree of bigger nodes, or nothing,
- **back**: 1 to 4 nodes.

A tree with one node is a special case: it sits in front, and back is empty.

### A small example

Push `1, 2, 3, ...` at the back.

| after pushing | front | middle | back |
|---:|---|---|---|
| 1 | 1 | empty | none |
| 2 | 1 | empty | 2 |
| 5 | 1 | empty | 2 3 4 5 |
| 6 | 1 | [2 3 4] | 5 6 |
| 9 | 1 | [2 3 4] | 5 6 7 8 9 is too many, so see below |

Push 9 finds the back holding `5 6 7 8`. It bundles `5 6 7`, pushes that bundle into the middle, and leaves `8 9`. The back never holds more than four.

### Why the ends are cheap

Look at one end. A push normally adds one node to a list of at most three. When the list is full, three nodes move down as one bundle and **two stay**. That end now has room for two more pushes before it can overflow again. So at most about every third push reaches the second level, about every ninth reaches the third, and so on. The sum `1 + 1/3 + 1/9 + ...` is a constant. Pushing is **amortised `O(1)`**.

### Why access is logarithmic

Every node stores its **size**, the number of items below it. To find item `k`, walk the front nodes and subtract sizes. If `k` falls in the middle, recurse into it. Otherwise walk the back. Then go down inside the chosen bundle. The depth is `O(log n)`, because level `d` holds bundles of at least `2^d` items.

Items near either end are found sooner: about `O(log min(k, n-k))`.

### The program

Nodes are never changed after creation. A push builds new nodes along one end and **shares** everything else, so old versions stay valid. Input: `f v x` pushes `x` on the front of version `v`, `b v x` on the back, and `g v k` prints item `k` of version `v`.

{{code: DS-13/finger.contest.cpp}}

### Why it works, and where to be careful

The sharing is safe because every pointer is to a `const` object. The order of items is front, then middle, then back, and inside a bundle left to right. Both push functions keep that order.

One honest limit: the simple amortised argument above counts each version used once. If you push again and again on the **same** full version, you pay the overflow each time. The original structure (Hinze and Paterson, 2006) uses lazy evaluation to keep the bound even then. In C++ the worst single push is still only `O(log n)`.

### The rest of the family

With popping added (the mirror image of pushing) you have a full deque. **Concatenation** of two trees takes `O(log n)`: the inner ends are regrouped into bundles and pushed down. **Splitting** at position `k` also takes `O(log n)`. Replace "size" with any associative summary, such as a maximum, and the same tree answers range questions or acts as a priority queue.

### When to use it in a contest

Rarely. A persistent treap ([[DS-15.01]]) does splits and merges with far less code. Know finger trees because some functional languages use them for their sequence type, and because the "keep the ends near the top" idea is worth having.

### Common mistakes

- **Changing a node in place.** Every old version that shares it changes too. Build a new node.
- **Forgetting the one-node case.** A tree with a single node has an empty back. Both push functions must handle it before anything else.
- **Losing order in a bundle.** When the front overflows, bundle the three items **farthest** from the front end. When the back overflows, bundle the three oldest.
- **Asking for an index that does not exist.** `get` assumes `0 <= k < size`, and an empty tree is a null pointer. Check before you call.
- **Expecting speed.** Each push allocates several objects. A persistent stack or a segment tree over a fixed length is much faster when it is enough.

### Check yourself

1. Why do two nodes stay behind when a full end overflows?

<details class="answer">
<summary>Answer</summary>

So that several cheap pushes follow each expensive one. That gives the amortised constant.

</details>

2. What does a node at depth 3 of the middle contain?

<details class="answer">
<summary>Answer</summary>

Three nodes of depth 2, so 27 items when every bundle has three.

</details>

3. Which field makes access by position possible?

<details class="answer">
<summary>Answer</summary>

The size stored in every node and tree.

</details>
