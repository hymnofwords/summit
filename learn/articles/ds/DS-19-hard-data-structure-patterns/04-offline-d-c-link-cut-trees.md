---
id: DS-19.04
title: "Offline divide and conquer, and link-cut trees"
level: L8
hard: true
prereqs: [DS-19.03, DS-14.03, DS-18.02]
cues: ["offline D&C", "link-cut trees", "segment tree over time with knapsack", "insert-only structure with deletions", "path composition in a changing forest", "make_root with a non-commutative summary"]
---

> [!story] The stall with a changing crate
> A vendor's crate holds at most `W` kilos of goods. Goods arrive with a weight and a value. Later some are sold to someone else. Between these events the vendor asks: "with capacity `c`, what is the best value I can carry?"
>
> Adding one good to the knapsack table is cheap. Removing one is not possible.

This lesson puts two tools side by side. **Offline divide and conquer on time** ([[DS-14.03]]) handles removals when you know them in advance. A **link-cut tree** ([[DS-18.02]]) handles a changing forest when you do not. The design question is the same in both: what can your summary do, and what must it never do?

### The first attempt

A 0/1 knapsack keeps `best[c]`, the top value within capacity `c`. Adding a good is one loop from high `c` to low. But a maximum forgets. After the loop, you cannot tell which values came from the new good. So there is no `remove`.

Recomputing from scratch after each removal costs `O(n·W)` per question. With 10^4 events and `W = 10^4`, that is 10^12.

### Turn removal into walking back

Each good is alive for a stretch of **questions**: from the first question after its arrival to the last before it leaves. Put it on a segment tree over question numbers. It lands on `O(log q)` nodes that exactly cover its stretch.

Now walk the tree. On the way down, add the goods of each node. At a leaf, answer that question. On the way back up, forget them by **keeping the parent's table**. There is never a removal.

### The picture: a stack of transparencies

> [!picture] Overlays on a projector
> Each node owns a few clear sheets. Going down a branch, you lay them on the screen. Going back, you lift them off. What is on the screen is exactly what is alive now.
>
> | On the projector | In the walk |
> |---|---|
> | a sheet | one good |
> | the screen | the `best` table |
> | laying down sheets | adding items on the way down |
> | lifting the last ones | returning with the old copy |
> | a finished picture | the answer at a leaf |

**Where the picture breaks.** Sheets peel off one at a time. The table cannot. So you keep a copy from before the sheets went down.

![Each item sits on the largest nodes inside its lifetime.](img/04.svg)

{{code: DS-19/knap.hpp region=walk}}

The row `best` is passed **by value**. Each call owns a private copy. The last child can take it with `std::move`, so only one copy per level is alive for the first child.

> [!pause] First sub-idea
> Items live on the node for questions 0..1. The walk reaches questions 2..3. Which table does it start from?
>
> <details class="answer">
> <summary>The parent's copy</summary>
>
> The table as it was at the root of the walk, without the 0..1 items. The first child changed its own copy only.
>
> </details>

### A worked example by hand

Capacity 5 and four questions, each asking about capacity 5. Item (weight 2, value 3) lives for all four. Item (3, 4) lives for questions 0 and 1. Item (1, 2) lives for 2 and 3. Item (2, 5) lives for question 3 only.

{{trace: DS-19/04.trace.md}}

Question 3 sees value 10 from weights 2 and 2 and 1. Question 0 sees 7. Neither table ever had an item removed.

> [!pause] Second sub-idea
> An item is alive for questions 2..3 only. On how many nodes of the four-question tree does it sit?
>
> <details class="answer">
> <summary>Use the largest node</summary>
>
> One, the node for 2..3.
>
> </details>

### Why it works

> [!why] One sentence
> Entering a node adds the goods alive on all of its questions, and leaving restores the table from before.

**Claim.** When the walk is at a node, `best` describes exactly the goods whose stretch covers that node and all its ancestors.

**Base.** At the root the table is empty, then the root's goods are added.

**Step.** A child's table is a copy of its parent's table plus the goods on the child. Sibling walks use separate copies. So nothing from one side reaches the other.

**Result.** A good's nodes are disjoint and cover its stretch exactly. So a leaf's path meets exactly one of them if the good is alive then, and none otherwise.

**Cost.** Each good is added on `O(log q)` nodes, and each addition costs `O(W)`. That gives `O(n W log q)`. The copies cost `O(W)` per node, `O(qW)` in all. Memory is `O(W log q)` for the live tables.

The method needs only one thing from the structure: **cheap insert**. Where insert is amortised, as with a DSU with path compression, copying is safe but **undoing** may not be. That is why [[DS-13.04]] uses a DSU without path compression.

### A second picture: a climbing party

> [!picture] Packs left at camps
> Climbers leave gear at camps on the way up. Coming down to another route, they pick up the pack exactly as it was at the fork.
>
> | On the mountain | In the walk |
> |---|---|
> | a camp | a tree node |
> | gear picked up | items added |
> | the pack at the fork | the saved copy |
> | two routes | two children |

**Where the picture breaks.** Real climbers carry one pack. The program really does hold a copy per level.

### When the future is unknown

Offline D&C needs each removal time. If the next command depends on the last answer, you cannot have it. Then you need a structure that changes live.

For a **forest**, that is the link-cut tree. Suppose each vertex holds a booth `x → a·x + b`, edges come and go, and a question asks what `x` becomes along the path from `u` to `v`. Order matters, so this is the two-direction card of [[DS-19.03]] again.

A link-cut tree keeps each preferred path in a splay tree, ordered by depth. After `make_root(u)` and `access(v)`, the splay tree of `v` is exactly the path from `u` to `v`, in that order. Its `fwd` is the answer. `make_root` flips the order, and flipping must swap `fwd` and `bwd`.

{{code: DS-19/lct.hpp region=pull}}

{{code: DS-19/lct.hpp region=ops}}

Three guards matter. `link` refuses an edge that would make a loop. `cut` checks the two vertices are neighbours. `send` checks they are connected. Every operation costs `O(log n)` amortised ([[DS-18.02]]).

### Example problem E1: conveyor factory

**Statement.** A factory has machines joined by belts that never form a loop. Belts are added and removed during the day. Each machine turns a part size `x` into `a·x + b`. Questions ask the size of a part sent from machine `u` to machine `v`, and commands arrive one at a time.

**First thought.** Walk the path. That is `O(n)` per question.

**Key observation.** The order of machines matters, so a path needs a direction. The forest changes, so no fixed numbering exists.

**Solution.** `PathBooths`. Each question is `make_root(u)`, check the root of `v`, `access(v)`, then read `fwd`.

**Check on a tiny case.** Machines A3 (add 3), D (double), A1 (add 1) in a line. Sending 5 from the first to the last gives 17. Sending 5 the other way gives 15.

### A second example: the same data, offline

If all belt changes are known, compare. The time-tree method works too, but the summary must **insert** edges. A path composition has no cheap insert into a tree that changes its shape. So keep link-cut here. The design question picks the tool, not the word "offline".

### A third example: what the time tree is good at

Ask "after each change, is the graph still bipartite?" A DSU with parity supports insert and undo. Its merge is a few writes, so the time tree wins. It beats any dynamic-tree solution on length and speed.

### Where the picture breaks

- **The projector needs the full schedule.** An online judge that hides the next query blocks it.
- **Link-cut needs a forest.** A new edge in a loop breaks its claim of a tree.
- **Copies are not free.** A table of size 10^5 copied on 2·10^5 nodes is too slow. Then undo individual writes with a log instead.

### Mistakes and misconceptions

> [!watch] Filling the knapsack upwards
> Capacity 4, one item of weight 2 and value 5, ask about capacity 4. The answer is 5. Going upwards uses the item twice and prints 10.

> [!watch] Letting siblings share a table
> Capacity 5. Add item (2, 9), ask, remove it, ask. The answers are 9 and 0. Passing the changed table on prints 9 and 9.

> [!watch] A lifetime one question too long
> The same input. Ending the stretch at the removal question keeps the item for the second ask, printing 9 9.

> [!watch] Flipping without swapping directions
> Machines `x+1`, `2x`, `x+3`, `3x` in a line, numbered 1 to 4. Send 0 from 4 to 1, set machine 4 to `x+7`, and send 0 again. The answers are 15 and 12. A flip that keeps `fwd` and `bwd` as they were prints 24 and 15.

> [!watch] Setting a value without access
> On the same line, send 0 from 4 to 1. Then set machine 2 to `x+7` twice and machine 3 to `x+7`, and send again. The answers are 7 and 15. Skipping `access` leaves stale totals above the changed node, and the second answer prints as 11.

> [!watch] Reading without the root test
> Two machines, not joined, ask from 1 to 2. The answer is -1. Skipping the test reads an unrelated tree and prints 12.

> [!watch] Cutting two vertices that are not neighbours
> Join 1-2 and 2-3, cut 1-3, ask 1 to 3. The answer is 3. A weak neighbour test breaks the tree and prints -1.

### Check yourself

**1. Which tool?** Edges are added and removed, the whole script is given, and you ask if two vertices are connected.

<details class="answer">
<summary>Time tree with undo</summary>

A DSU with rollback on a time segment tree ([[DS-14.03]]). No link-cut needed.

</details>

**2. True or false, with a reason.** A structure with amortised insert is safe for the time tree with undo.

<details class="answer">
<summary>Undo can replay the expensive step</summary>

False in general. Undoing restores the old state, so the same costly work can happen again. Copying is safer but dearer.

</details>

**3. Compute.** A good arrives before question 3 and leaves before question 7. Which questions see it?

<details class="answer">
<summary>Half-open in events, closed in questions</summary>

Questions 3, 4, 5 and 6. At question 7 the good has already gone.

</details>

**4. Find the bug.** `walk` takes `std::vector<long long>& best`.

<details class="answer">
<summary>Changes leak</summary>

Both children edit one table. The second child sees the first child's goods.

</details>

**5. What changes if** the table has `W = 10^6`?

<details class="answer">
<summary>Copies dominate</summary>

`O(qW)` copies and `O(nW log q)` additions are too slow. Look for a smaller state, or a different model.

</details>

**6. Predict.** After `make_root(u)` and `access(v)`, which node's card do you read?

<details class="answer">
<summary>The top of the path's splay tree</summary>

`v`, which `access` splayed to the top. Its subtree is the whole path.

</details>

**7. Explain it back.** Why must a flip swap `fwd` and `bwd` at once?

<details class="answer">
<summary>The card must already be right</summary>

A parent reads its child's card while the child's flag may still be waiting. So the flag may only delay work below, never leave the card wrong.

</details>

### Change one thing

Make the knapsack **unbounded**, so each good can be used many times. Only the loop direction changes: go upwards. The time tree and its proof stay the same.

### Variants and extensions

- **Longest-living forest.** When removal times are known, [[DS-18.04]] keeps a spanning forest by death time. It drops the log for connectivity.
- **Virtual subtree sums.** A link-cut node can also keep the sum of its light children. Then subtree totals work too, at the cost of more bookkeeping.
- **Divide and conquer on values.** Parallel binary search ([[DS-14.04]]) is the sibling of this walk, but it splits answers rather than time.

### Book shelf for this lesson

| Book | Where | What to read |
|---|---|---|
| Guide to CP | [[book:GCP:302\|§15.6.4]] | A timeline with undo for connectivity |
