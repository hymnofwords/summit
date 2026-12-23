---
id: DS-17.06
title: "Persistent lazy propagation"
level: L7
hard: true
prereqs: [DS-17.05]
cues: ["persistent segment tree with range updates", "range add on old versions", "versioned range assign", "lazy tag without push down", "copy before push"]
---

> [!story] The contract history
> A company keeps the salaries of 200,000 desks. Head office issues "raise desks `l` to `r` by `x`" starting from **any earlier plan**, and auditors ask for totals under any plan.

[[DS-13.01]] gave you versions by copying one path per point update. Range updates need lazy tags ([[DS-09.01]]), and lazy tags are moved downwards by `push`. That is the problem: `push` changes children, and those children are shared with older versions.

### The picture: photocopying a shared binder

> [!picture] Never write on the shared page
> A team shares a binder. Anyone who wants a change takes a photocopy of the page first and writes on the copy. Old readers still open the original.
>
> | In the office | In the tree |
> |---|---|
> | a page | a node |
> | the shared original | a node reachable from older roots |
> | writing on the copy | `t.push_back(Node(t[old]))` |
> | a sticky note on the page | a lazy tag |
> | handing a note down a level | `push`, which copies first |

**Where the picture breaks.** Photocopying every page for one small change would fill the room. The tree copies only the pages on the touched paths.

![A new root with a tag shares both children with the old root.](img/06.svg)

### The idea in plain words

Two designs work. In the first, a tag **stays where it lands**. It is never pushed. A query adds up the tags it passes on the way down. In the second, you keep pushing, but you make fresh copies of the children first. The first suits "add", which can be summed in any order. The second suits "assign".

> [!pause] First sub-idea
> A tree stores `sum` and a permanent `add` on a node of length 4. The stored sum is 56 and the tag is 10. What did the children's sums total?
>
> <details class="answer">
> <summary>The tag is already inside</summary>
>
> `56 - 40 = 16`. The node's own sum includes its own tag.
>
> </details>

### Design one: permanent tags

Rule: a node's `sum` includes its own tag and everything below it, but **not** tags on its ancestors.

- **Update.** Copy the node. Add `x × overlap` to the copy's sum. If the node is fully inside the range, add `x` to its tag and stop. Otherwise recurse and relink.
- **Query.** Carry `above`, the total of tags seen on the way. A fully covered node returns `sum + above × length`.

{{code: DS-17/plazy.hpp region=add}}

A node outside the range is returned unchanged, so the new tree shares it.

### The second picture: price tags on shop shelves

> [!picture] A discount label on an aisle
> A shop puts "3 off" on a whole aisle. It does not relabel each tin. At the till, you add up the labels on the aisle, the shelf and the tin.
>
> | In the shop | In design one |
> |---|---|
> | the label on the aisle | `add` on a node |
> | the till collecting labels | `above` in `sum` |
> | a new season's labels | a new version |

**Where the picture breaks.** Labels can be added in any order, but "set the price to 5" cannot just be added. For that, design two is needed.

### A worked example by hand

Four values 5 2 8 1. Version 1 adds 10 to everything. Version 2 subtracts 3 from positions 1 and 2, starting from version 1.

{{trace: DS-17/06.trace.md}}

The first update creates one node: the whole range is covered, so only the root is copied. The second creates five. Version 0 still sums to 16 after both. Version 2 reads position 1 as 2 + 10 - 3 = 9, collecting the root's tag on the way.

> [!pause] Second sub-idea
> Why does version 2's root show a tag of 10?
>
> <details class="answer">
> <summary>Copied with the node</summary>
>
> It was copied from version 1, tag included. The new update only touched deeper nodes.
>
> </details>

### Design two: push, but onto copies

For assign, a tag replaces whatever is below. Collecting tags on the way down would need their order. It is simpler to push, and to copy the children at the moment of pushing. Nodes that are only read are never pushed. The query stops at a tagged node and multiplies.

{{code: DS-17/plazy.hpp region=assign}}

`stamp` makes a new node saying "the whole block equals `v`". Its children are still the old ones, which is fine, since the tag overrides them.

### Why it works

> [!why] One sentence
> No node is ever changed after the version that created it is finished.

**Sharing is safe.** Every write goes to a node appended during the current update. An older root can only reach nodes that existed when it was built. So its answers never change.

**Design one is correct.** Induction on depth: the value of position `i` equals its leaf sum plus the tags of all nodes on the path above the leaf. An update adds `x` to exactly the topmost nodes covering the range, so each position in the range gains `x` once. The sums along the way are updated by overlap.

**Design two is correct.** It is the ordinary lazy tree of [[DS-09.03]] with one difference: `stamp` writes to a fresh copy. The answers therefore match a non-persistent tree for that version.

> [!hard] The trap is mutating through an old index
> Writing `t[left].sum` where `left` came from an older version silently corrupts history. Test by asking old versions again after each update.

### What it costs

Both designs need `O(log n)` time per operation. Memory is the price. In a measured run with `n = 200,000` and 200,000 updates from the newest version, design one created 47.1 nodes per update of 24 bytes. That is about 226 MB. Design two created 95.9 nodes of 32 bytes, about 610 MB. The second is often over the limit.

So before you choose, ask: do old versions really need to stay alive? If the queries are known in advance, walk the version tree with a single non-persistent lazy tree and undo on the way back ([[DS-14.03]]).

### Example problem E1: parallel raise plans

**Statement.** Version 0 is the array. Each operation "from version `v`, add `x` to `[l, r]`" creates a new version, and others ask the sum of a range in a given version.

**First thought.** Copy the array per version: `O(n)` per operation, too slow.

**Key observation.** Add tags commute, so they need no push.

**Solution.** `PersistAdd`, with `root[id]` for every version. Each operation is `O(log n)`.

### A second example: the oldest plan under budget

Version `t` results from the first `t` updates. Find the first version whose total on `[l, r]` exceeds a budget. If all updates are non-negative, totals only grow, so binary search over versions with `sum(root[mid], l, r)`. With mixed signs, binary search is wrong. You need a different tool.

### A third example: copy a segment between versions

"Replace `[l, r]` of version `u` with the same positions of version `v`". Walk both roots together. Where a node is inside the range, point to `v`'s node. Design two handles this cleanly after pushing. Design one needs the tags above to be added to the borrowed node, since they are not stored in it. Write it as a test of your understanding.

### Count the memory before you write

An update on `[l, r]` may visit up to four nodes per level. With 18 levels that is about 70 copies. For `2·10^5` updates you get 14 million nodes. With two child numbers, a sum and a tag, a node takes 24 bytes. Together 336 MB. That is too much for most limits.

Three ways out:

- **Only suffixes.** "Add x to `[l, r]`" is "add x from l onwards" and "add −x from r + 1 onwards". Each of them creates a single path. That is 36 copies at most, about half.
- **Smaller numbers.** If values below `2^31` suffice, a node takes 16 bytes.
- **No persistence at all.** This is the best one if all questions are known in advance.

### Offline: walk through the tree of versions

Each version comes from an older one. So the versions form a **tree** with version 0 as its root. Go through it depth first with a single ordinary segment tree. On entering a version, apply its update and answer its questions. On leaving, undo the update by applying the opposite.

Take 5 2 8 1, with sum 16. Version 1 adds 10 to everything. Version 2 starts from version 1 and subtracts 3 from places 1 and 2. Version 3 starts from version **0** and adds 1 to place 4.

| step | sum |
|:---|:---:|
| enter 1 | 56 |
| enter 2 | 50 |
| leave 2 | 56 |
| leave 1 | 16 |
| enter 3 | 17 |

Memory for one tree, and twice as many updates. For additions the opposite is easy. For "set all to v" it is not, since the old values are lost. Then record the changed nodes on a stack and restore them, as with a DSU with rollback.

### Where the picture breaks

- **A new root is not a new tree.** Most pages are shared, so deleting an old version frees almost nothing without reference counting.
- **Tags need an order.** Add commutes. Assign followed by add does not, and design one cannot carry both without extra care.
- **The pool is bounded.** Reserve memory, or check that the limit covers `q × (nodes per update)`.

### Mistakes and misconceptions

> [!watch] Changing the node in place
> Start with 7 2, make version 1 by adding 1, then ask version 0. It should be 9 and prints 11.

> [!watch] Forgetting the tags above
> Zeros, add 6 to both, ask version 1 for the first value. It prints 0, not 6.

> [!watch] Counting the node's own tag twice
> Zeros, add 6, ask the sum of both in version 1. It prints 24 instead of 12.

> [!watch] Adding the full block length
> Zeros, add 5 to one position. The sum of both should be 5 and prints 10.

> [!watch] Pushing into shared children
> Four zeros, assign 5 to all, then assign 9 to one place. The first two values of version 0 should sum to 0, and the program prints 10.

> [!watch] Keeping the flag after pushing
> Assign 5 to both, then 9 to the first. The sum of the first value in version 2 should be 9 and prints 5.

> [!watch] Ignoring the flag while reading
> The children of a stamped node hold the old values. A read into them prints 0 instead of 6.

### Check yourself

**1. Compute.** A full-range add in design one creates how many nodes?

<details class="answer">
<summary>Only the root</summary>

One. The root is covered completely, and only it is copied.

</details>

**2. True or false.** A query can create nodes in design two.

<details class="answer">
<summary>Reads do not push</summary>

False. The query adds up the tags on its way and changes nothing.

</details>

**3. Predict.** Version 3 is built from version 1, not 2. Does it see version 2's changes?

<details class="answer">
<summary>Branches are independent</summary>

No. It starts from the root of version 1, and version 2 only made its own copies.

</details>

**4. Find the bug.** `Node& copy = t[old]; t.push_back(copy);`

<details class="answer">
<summary>Self-reference and reallocation</summary>

Taking a copy value first is safe: `Node copy = t[old]; t.push_back(copy);`. A reference can dangle when the array grows.

</details>

**5. Which design** for "range add and range maximum" on versions?

<details class="answer">
<summary>Permanent tags work</summary>

Design one: store the maximum including the node's own tag, and add `above` when reading.

</details>

**6. What changes if** memory is 64 MB and `q = 2·10^5`?

<details class="answer">
<summary>Go offline</summary>

Persistence does not fit. Use one lazy tree and a DFS over the version tree with undo.

</details>

**7. Explain it back.** Why is sharing safe?

<details class="answer">
<summary>Writes only to new nodes</summary>

Old roots reach only old nodes, and those are never written.

</details>

**Change one thing.** Add a range maximum query to design one. Which two lines change, and what does `above` do for a maximum?

### Book shelf for this lesson

[[book:GCP:282|GCP §15.2.2 (pp. 274–275)]] introduces persistent segment trees with point updates. The lazy versions are extensions, checked here against stored copies of every version.
