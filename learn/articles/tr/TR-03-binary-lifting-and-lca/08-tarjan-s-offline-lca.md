---
id: TR-03.08
title: "Tarjan's offline LCA"
level: L5
hard: false
prereqs: [TR-03.03, DS-06]
cues: ["offline LCA", "Tarjan", "all queries known in advance", "union find on a tree", "answer queries during DFS", "low memory LCA"]
---

> [!story] The exam marker
> A marker has all the questions on the desk before starting. They ask about pairs of rooms in a large building. Instead of preparing tables, the marker walks the building once. Each question is answered the moment the second of its two rooms is reached.
>
> The only record kept is which finished rooms now belong to which corridor, and a union-find keeps it cheaply.

When every query is known beforehand, one depth-first walk and a disjoint-set structure answer all of them, using memory linear in the tree and the queries.

### The picture: finished rooms join their parent

> [!picture] Sealing rooms behind you
> As you finish a room, you merge it into its parent's group. The group of a finished room is therefore named by the nearest room still being explored above it. When you meet the second end of a question, the first end's group name is the answer.
>
> | In the building | In the program |
> |---|---|
> | entering a room | marking it seen |
> | finishing a child | `dsu[child] = parent` |
> | the group name of a finished room | the deepest open ancestor |
> | meeting the second room of a question | `find(first room)` |
> | the answer | that group name |

![Three snapshots of disjoint sets as subtrees are finished.](img/offline.svg)

### The idea in plain words

**A finished subtree is summarised by where it hangs.** While the walk is inside node `v`, every finished part of `v`'s subtree is grouped under `v`, and finished parts of an older branch under their open ancestor. If `u` was seen already, `find(u)` is the lowest ancestor of `u` that is still open, which is the lowest common ancestor of `u` and the current node.

### A tiny example by hand

The tree of the earlier sections, with queries `(4,5), (4,8), (7,8)`.

> [!pause] Before the table: predict
> Which query is answered first, and when?

{{trace: TR-03/offline.trace.md}}

Query `(4,5)` is answered when 5 is finished: 4 has already joined node 2, and `find(4) = 2`. Query `(4,8)` is answered at node 8, when node 2 has long been merged into the root, so the answer is `1`.

### The precise version

1. For each query `i`, attach `i` to both of its nodes.
2. Walk from the root. On entering `v`, mark it seen.
3. After each child returns, set `dsu[child] = v`.
4. For each query attached to `v`: if the other node `u` is seen, set `answer[i] = find(u)`.

{{code: TR-03/offline.teach.cpp region=solve}}

Rules to remember:

1. **Merge the child into the parent, never the other way.** Union by size would lose the meaning of the representative unless you store it separately.
2. **Only answer when the other end is already seen.**
3. **A query with** `a == b` answers itself, since `a` is seen.
4. **Path compression is enough** for speed.

### Why it works

**In one breath.** At the moment of answering, `find(u)` is the lowest open ancestor of `u`, which is where `u` and the current node `v` branch apart.

**Proof.** When the walk is at `v`, the open nodes are exactly the path from the root to `v`. A finished node `u` has been merged upward through its ancestors, stopping at the first open one, so its set's representative is the deepest node on the root-to-`v` path that is an ancestor of `u`. That node is `lca(u, v)`. If `u` is itself open, it is an ancestor of `v`, it is its own representative, and it is the LCA.

**Check on the tiny example.** At node 8 with `u = 4`: the path `1-3-6-7-8` is open, and `4`'s representative is `1`. ✓

### What it costs

Each node is merged once and each query checked twice, so the total is `O((n + q) * alpha(n))`, practically linear. With path compression only, it is `O((n + q) log n)` in the worst case, which is still fast.

| method | memory | online? |
|:---|:---|:---|
| lifting | `n log n` | yes |
| Euler and sparse table | `2n log n` | yes |
| offline Tarjan | `n + q` | no |

### Example problem E1: the marker

> **Problem.** Given the tree and all queries at once, print each LCA in input order.
>
> Limits: `1 ≤ n, q ≤ 10^5`.
>
> Example: chain `1-2-3`, queries `(3, 2)` and `(1, 3)` give `2` and `1`.

**Plan.** One walk with a union-find.

**Testing.** The program was compared with parent walking, on random trees with duplicate queries and queries on equal nodes.

**Contest version.**

{{code: TR-03/offline.contest.cpp region=snippet}}

**Recursion depth.** The walk and `find` are recursive here for clarity. For chains of `10^5` or more, convert the walk to an explicit stack, merging a child when you pop it.

### The offline idea in general

"Offline" means reading all questions before answering any, then answering them in the most convenient order. Here the order is the order of the walk. Other examples: sorting queries by weight to answer connectivity questions, sorting by right endpoint for range problems, and processing deletions backwards as insertions.

The same skeleton answers other tree questions: the number of distinct colours on a path, with extra counters, or the number of paths through each node, by adding `+1` at both ends and `-1` at the LCA and its parent, then summing subtrees. That second trick needs the LCA of each path, which this method supplies.

### Path counting with the answers

Given many paths, how often is each node covered? For path `(a, b)` with LCA `c`: add `1` at `a`, add `1` at `b`, subtract `1` at `c`, subtract `1` at the parent of `c`. Then each node's count is the sum of the marks in its subtree. For the three queries of the tiny example, node 2 is covered by `(4,5)` and `(4,8)`, giving `2`.

### Worked example: the same trick for range minima

Offline thinking with a union-find also answers "smallest value from `l` to `r`". Sort the questions by their right end. Go through the array from left to right with a stack of positions whose values rise. When a new element arrives, it removes all larger ones from the stack, and each removed position is joined to the new one. Then `find(l)` gives the position of the minimum of `l..r`.

Array `5, 2, 6, 1, 4`, questions `[0, 2]` and `[2, 4]`.

- Position 0 (value 5): stack `0`.
- Position 1 (value 2): removes 0, which now points to 1. Stack `1`.
- Position 2 (value 6): stack `1, 2`. Question `[0, 2]`: `find(0) = 1`, value 2. ✓
- Position 3 (value 1): removes 2 and 1. Both point to 3. Stack `3`.
- Position 4 (value 4): stack `3, 4`. Question `[2, 4]`: `find(2) = 3`, value 1. ✓

Compare this with the walk on the tree. There a finished child is joined to its parent. Here a beaten element is joined to the one that beat it. In both cases the union-find answers "who is responsible for you **now**?", and the time at which you ask makes the answer right.

### Worked example: a question that must wait

Some questions need two moments. "How many nodes with value at most `x` lie on the path from `a` to `b`?" can be split into counts from the root: `a` plus `b` minus the LCA minus its parent. Each of the four counts belongs to one node.

1. First run: find all LCAs offline.
2. Attach to each node the counts that are needed there, with sign and question number.
3. Second run: walk the tree with a Fenwick tree over the values. Insert on entering, remove on leaving. At each node answer what is attached to it.

Two walks, `O((n + q) log n)`, and no structure stored for every node. The price of offline methods is only this: all questions must be known, and the answers must be put back into the input order. So keep the question number with everything you store.

### Where the picture breaks

> [!picture] Where the sealed rooms stop helping
> The marker needs every question first.
>
> | The picture says | What to remember |
> |---|---|
> | all questions are on the desk | if the next query depends on the last answer, use an online method |
> | rooms are sealed once | with changing trees the groups become stale |
> | the group name is the corridor | if you use union by size, keep a separate `ancestor[root]` array |
> | one walk | a forest needs one walk per tree and a check that both ends share a tree |

### Mistakes and misconceptions

> [!watch] Answering while the other node is unseen
> For the query (4, 8), the walk is at 4 first. Node 8 is still alone in its group, so `find(8)` is 8, and that would be printed. Answer only if the other node was visited already. The second visit does it.

> [!watch] Merging before the child is finished
> If node 5 joins node 2 before its own subtree is walked, then `find` inside that subtree already returns 2 instead of 5. Queries between two nodes below 5 get an answer that is too high. Recurse first, answer, and merge afterwards.

> [!watch] Union by size without storing the ancestor
> When a small group and a large one join, the large one's leader stays. That leader may be a deep node, say 7, while the open ancestor is 1. Keep an array `anc[leader]` and set it to the open node after each union. Or always attach the child below the parent.

> [!watch] Storing a query at one end only
> Store (4, 8) only at node 4. When the walk is at 4, node 8 is unseen, so nothing happens. Later at node 8 no query is found, and the answer stays empty. Attach each query to **both** ends.

> [!watch] Saving answers by the pair
> If (4, 5) and (5, 4) both appear, or the same pair twice, a map from pairs to answers needs extra care. Store the index of the query with it, and write `answer[index]`. Then printing in the input order is free as well.

> [!watch] Recursion on a long chain
> A line of 200,000 nodes needs 200,000 nested calls, often more than the stack holds. Use your own stack with a pointer to the next child. `find` can also become deep; shorten its path in a loop.

> [!watch] Marking the node as seen too late
> For a query (4, 4) the "other" node is 4 itself. If you look at the queries first and set `seen[4] = true` afterwards, both copies find it unseen, and there is no answer. Mark the node before you go through its queries.

### Check yourself

**1. Predict.** When is `(7, 8)` answered?

<details class="answer">
<summary>Second end</summary>

While the walk is at node 7, after 8 is finished. At that moment 8 has joined 7, so `find(8) = 7`.

</details>

**2. True or false.** The method can answer queries that arrive one by one.

<details class="answer">
<summary>Offline</summary>

False. All queries must be known before the walk, because they are answered during it.

</details>

**3. Find the bug.** `dsu[v] = child`.

<details class="answer">
<summary>Direction</summary>

The direction is wrong: the finished **child** joins its parent, `dsu[child] = v`. Otherwise `find` leads down instead of up.

</details>

**4. What changes if...** a query has `a` an ancestor of `b`?

<details class="answer">
<summary>Open ancestor</summary>

At `b`, `a` is seen and open, so `find(a) = a`.

</details>

**5. Compute by hand.** Query `(5, 3)` in the tiny tree.

<details class="answer">
<summary>Branches at the root</summary>

`1`. When the walk reaches 3, the branch of 2 is finished and belongs to the root.

</details>

**6. Explain it back.** Why is the representative the LCA?

<details class="answer">
<summary>Deepest open ancestor</summary>

A finished part is joined to the lowest ancestor that is still open. When `v` is processed, the open ancestor above `u` lies on the way to `v` too.

</details>

### Worked example: the whole walk with its sets

Follow the queries `(4,5), (4,8), (7,8)` through the walk. The order of events is: enter 1, enter 2, enter 4, finish 4 (join 2), enter 5, finish 5.

At node 5, query `(4,5)` sees 4 already visited. `find(4)` follows `4 -> 2`, and 2 has not yet joined anything, so the answer is `2`.

Next, finish 5 (join 2), finish 2 (join 1). The sets are now `{1,2,4,5}` with name 1. Then enter 3, 6, 7, 8. At node 8, query `(4,8)`: `find(4)` follows `4 -> 2 -> 1`, answer `1`. Path compression now points 4 straight at 1.

Finish 8, which joins 7. Back at node 7 its own queries are checked: `(7,8)` sees 8 visited, and `find(8) = 7`. Answer `7`, an ancestor pair.

### Checking before or after the children

The check for a node's queries may happen after its children, as here, or on entry. Both work, provided the other end has been marked seen. Checking after the children is the usual form, because then a query between a node and its own descendant is found when the walk returns.

A query whose two ends are the same node is answered when that node is processed: it is seen, and `find` returns itself.

### Comparing the three methods on one task

For `n = q = 2 * 10^5`: lifting does about `7 * 10^6` table reads after building `3.6 * 10^6` cells. The Euler method builds `7 * 10^6` cells and then reads two per query. The offline method touches each node once and each query twice, with a few union-find steps each. All are fast; the choice is about memory, online need, and what else you want from the table.

### Change one thing

Instead of the LCA, ask for the distance between each pair. Predict the addition. Compute depths in the same walk, then `depth[a] + depth[b] - 2 depth[lca]` after all answers are in.

### Variants and extensions

- **Edges that vanish.** Read the events backwards. Then edges only appear ([[DS-14.05]]).
- **Adding on paths.** `+1` at `a` and `b`, `−1` at the LCA and at its parent. The sums over subtrees give the value of each vertex.
- **Merging sets.** Pour the smaller set into the larger one ([[TR-06.01]]).
- **Deep trees.** Replace the recursion by an own stack ([[TR-02.05]]).

### What to practise next

- Run the method by hand on a star with four leaves.
- Make the walk iterative.
- Then try the practice pack.

### Quick recap

- One walk; finished children join parents.
- When the second end appears, `find` the first.
- Nearly linear, linear memory.
- Needs all queries in advance.
