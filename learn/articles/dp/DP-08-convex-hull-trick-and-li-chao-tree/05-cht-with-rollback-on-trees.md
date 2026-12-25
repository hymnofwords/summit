---
id: DP-08.05
title: "CHT with rollback on trees"
level: L6
hard: false
prereqs: [DP-08.04]
cues: ["convex hull trick on a tree", "lines on root path", "rollback Li Chao", "undo log", "DFS with undo", "ancestors only"]
---

> [!story] The guest book
> A hiker walks down branching trails, writing a note at each shelter, and may overwrite an older note that the new one beats. On the way back the hiker must leave each shelter exactly as it was, so that the next branch sees only the notes of its own path.
>
> So every change is written down, and undone in reverse order on the way up.

On a tree, the useful lines for a vertex are those of its ancestors. A depth-first walk adds a line on entering and removes it on leaving, which a structure with **undo** makes possible.

### The picture: undo on the way up

> [!picture] A stack of changes
> The newest change is undone first.
>
> | On the trail | In the program |
> |---|---|
> | walking down | entering a child |
> | overwriting a note | replacing a node's line |
> | the list of changes | the log |
> | walking back | restoring from the log |

![Changes made going down are undone in reverse going up.](img/rollback.svg)

### The idea in plain words

**A Li Chao insertion changes at most one stored line per level.** Save the old value of each changed node. To leave a vertex, restore the saved values back to the mark taken on entry.

### A tiny example by hand

A path of three vertices, each adding a line.

> [!pause] Before the table: predict
> After leaving the grandchild, which lines remain?

> [!pause] Predict before the table
> Does the log grow or shrink on the way up?

<details class="answer">
<summary>Then check</summary>

It shrinks, back to the mark of each vertex.

</details>

{{trace: DP-08/rollback.trace.md}}

Only those of the root and the child. The log shrinks back to its earlier length.

### The precise version

`push` is Li Chao insertion that records `(node, old line)` before each swap. `undo(mark)` pops records until the log has `mark` entries. The traversal uses an explicit stack with an exit marker, so deep trees do not overflow the call stack.

{{code: DP-08/rollback.teach.cpp region=solve}}

Rules to remember:

1. **Record before changing.**
2. **Undo in reverse order.**
3. **Take the mark before inserting.**
4. **Use an explicit stack** for chains of `10^5` vertices.

### Why it works

**In one breath.** Restoring every changed node, newest first, returns the structure to exactly the state at the mark.

**In more detail.** Each record holds the value a node had immediately before one change. Undoing changes from newest to oldest reverses them one at a time, and after reversing all changes made since the mark, every node holds the value it had at the mark. Since an insertion only modifies nodes through these recorded swaps, the whole tree is restored. The traversal then guarantees that, at a vertex, exactly the lines of the path from the root are present.

**Check on the tiny example.** Entering then leaving a leaf leaves the log at its previous length. ✓

### What it costs

`O(n log C)` time and `O(n log C)` log space in the worst case, though at most one entry per level is added per insertion.

### Example problem E1: minimum over ancestors

> **Problem.** Each vertex `v` carries a line and a point `x_v`. Print for each vertex the minimum at `x_v` over the lines on the path from the root to `v`.
>
> Limits: `n ≤ 12` in the tests; `|x| ≤ 100`.
>
> Example: a single vertex answers with its own line.

**Plan.** Depth-first walk with an undoable tree.

**Testing.** The answers were compared with walking up to the root for every vertex, on random trees.

**Contest version.**

{{code: DP-08/rollback.contest.cpp region=snippet}}

### Dynamic programming down a tree

The same walk solves `dp[v] = min over ancestors u of dp[u] + cost(u, v)` whenever the cost separates. Query with `v`'s point, compute `dp[v]`, then insert `v`'s line for its descendants.

### Why not the deque

The deque hull pops lines, and pops of unbounded length make undoing expensive in the worst case: one vertex with many children can cause the same long pop sequence once per child. A stack version with binary search for the insertion position, changing only one entry and the size, has `O(log n)` insertion and constant-size undo, and is a good alternative when slopes are sorted along every path.

### Merging instead of undoing

If the question is about lines in the **subtree**, not the path, merge the structures of the children, either Li Chao trees node by node or small sets into large ones.

### Offline deletion

The same rollback idea, applied to a segment tree over time, supports lines that are inserted and later removed: each line is added to the `O(log q)` time nodes covering its lifetime, and the walk over time undoes on the way up.

### Worked example: messengers on the roads

This is a famous olympiad task (CEOI 2009, *Harbingers*). Towns form a tree with the capital 0 as root. From each town `v` a messenger starts for the capital. He needs `S_v` minutes to get ready and `V_v` minutes per kilometre. In any town on his way he may hand over to that town's messenger. What is the shortest time for each town?

Let `D_v` be the distance from the capital. If `v`'s messenger hands over in town `u`, then

`dp[v] = S_v + V_v · D_v + min over ancestors u of ( -D_u · V_v + dp[u] )`.

Slope `-D_u`, intercept `dp[u]`, point `V_v`. The lines belong to the ancestors only.

Take five towns:

| town | parent | road | `S` | `V` | `D` |
|:---:|:---:|:---:|:---:|:---:|:---:|
| 1 | 0 | 20 | 2 | 2 | 20 |
| 2 | 1 | 12 | 1 | 6 | 32 |
| 3 | 1 | 1 | 0 | 9 | 21 |
| 4 | 3 | 4 | 1 | 5 | 25 |

- **Town 1:** only ancestor 0 with line `(0, 0)`. Time `2 + 2·20 = 42`. It adds the line `(-20, 42)`.
- **Town 2:** point 6. The lines give 0 and `-120 + 42 = -78`. Outer terms: `1 + 6·32 = 193`. Result `193 - 78 = 115`. Riding on alone would take 193.
- Leave town 2: its line `(-32, 115)` is undone. Town 3 must not see it.
- **Town 3:** point 9. Lines: 0 and `-180 + 42 = -138`. Outer: `0 + 9·21 = 189`. Result 51. It adds `(-21, 51)`.
- **Town 4:** point 5. Lines: 0, `-100 + 42 = -58`, `-105 + 51 = -54`. The lowest is `-58`, from town 1. Outer: `1 + 5·25 = 126`. Result 68.

The last step is worth a second look. The messenger of town 4 rides **past** town 3 and hands over only in town 1. Town 3's messenger is slow, 9 minutes per kilometre. A greedy rule such as "always hand over at the next town" would give 72.

### A second way: overwrite one place in the hull

In this task the slopes `-D_u` are sorted along every path, since the distance grows downwards. So a hull in an array is possible. The trouble was the pops: a new line may remove many old ones, and undoing would have to bring them all back.

There is an elegant way out. Do not remove anything.

1. Find by **binary search** the place `p` where the new line belongs, that is, the first place whose line has become useless.
2. Remember two things: the old line at place `p` and the old length of the hull.
3. Write the new line to place `p` and set the length to `p + 1`.

The lines behind `p` still lie in the array. They are only out of sight. To undo, write the old line back and restore the old length. That is two assignments, no matter how many lines had been popped.

**Small example.** The hull holds lines A, B, C, D in places 0 to 3, length 4. A new line E makes C and D useless. Then `p = 2`. Remember "C, length 4", write E to place 2, length 3. The array now reads A, B, E, D. Undo: write C to place 2, length 4: A, B, C, D. Everything is back.

Each insertion costs `O(log n)` for the search, each undo a constant. Compared with the Li Chao tree this saves memory: one record per vertex instead of up to `log C`. But it works only with sorted slopes.

### Which structure for which tree question?

| question | method |
|:---|:---|
| lines of the ancestors, slopes sorted along the path | array hull with one overwritten place |
| lines of the ancestors, any slopes | Li Chao tree with a log |
| lines of the subtree | merge the smaller structure into the larger ([[TR-06]]) |
| lines on the path between two given vertices | split the path, for instance by heavy paths |

Always ask first: **which vertices may supply a line?** The answer decides the structure, not the formula.

In the messenger task it is the ancestors, because one rides only towards the capital. If messengers could ride in both directions, every town could supply a line, and neither of the two methods would be right. Then one would split the tree at its centroids ([[TR-08]]), and build one hull for each of them.

### Where the picture breaks

> [!picture] Where the trail differs
> Undo must follow the walk.
>
> | The picture says | What to remember |
> |---|---|
> | notes can be removed any time | only in reverse order of adding |
> | copy the whole book | that costs too much; log only changes |
> | recursion is fine | deep chains can overflow the stack |
> | only the path matters | for subtrees use merging |

### Mistakes and misconceptions

> [!watch] Undoing in the wrong order
> A node is changed twice: from A to B, then from B to C. The log says "it was A", "it was B". If you restore from the front, you set A and then B, and B stays. Go from the back: B, then A.

> [!watch] Setting the mark after the insertion
> If you store the log length only after inserting your line, the undo goes back to that point, and your own line stays in the tree. The sibling branch then uses a vertex that is not above it. Mark first, then insert.

> [!watch] A change that is not logged
> In the Li Chao tree the new line and the stored one may swap at **every** level. If you log only the last level, the swaps above remain. Write the old value to the log before each single assignment.

> [!watch] Recursion on a deep tree
> In a path of 200,000 vertices every call waits until all below are finished. The stack ends before that. Use your own stack with two kinds of entries, "enter" and "leave", and undo at "leave".

> [!watch] Combining it with tricks that count on averages
> Path compression in a disjoint set is fast on average over many operations. With undo, the same expensive operation can be repeated again and again. The same goes for popping from a deque. Use structures where **each** operation is cheap.

> [!watch] A range that is too narrow
> All query points of the whole tree must lie in the range, also those of deep vertices. If depth is the point and you built the tree for 0 to 1000, deeper vertices get wrong values. Find the smallest and largest point first.

> [!watch] One log for two structures
> If two trees write into the same log, "the last 5 entries" contains changes of both. Undoing one of them sets back the other. Give each structure its own log and its own marks, or store in each entry which one it belongs to.

### Check yourself

**1. Predict.** Log length after entering and leaving one vertex?

<details class="answer">
<summary>Restore</summary>

Unchanged. Everything logged since the mark is taken off again.

</details>

**2. True or false.** Siblings see each other's lines.

<details class="answer">
<summary>Undo</summary>

False. When you leave the first sibling, its lines are undone, before you enter the next.

</details>

**3. Find the bug.** Undo loop `for (auto& e : log)` from the front.

<details class="answer">
<summary>Order</summary>

The newest entry must be restored first. From the front, a node that changed twice ends with the wrong value.

</details>

**4. What changes if....** queries concern the subtree?

<details class="answer">
<summary>Direction</summary>

A subtree is not a path from the root, so undoing does not help. Give each child its own structure, and merge them upwards, the smaller into the larger.

</details>

**5. Compute by hand.** Changes per insertion with range size 201?

<details class="answer">
<summary>Depth</summary>

At most about 9: one node per level is changed, and a range of 201 values has `1 + ⌈log2 201⌉ = 9` levels.

</details>

**6. Explain it back.** Why is rollback cheaper than copying?

<details class="answer">
<summary>Count</summary>

Only the changed nodes are saved, a logarithmic number.

</details>

### Worked example: a fork

Root has line `A = (0, 10)`; children `B = (1, 0)` and `C = (-1, 0)`; queries at 3 for both children.

- Enter the root: `A` is stored at the top node. The log has one entry.
- Enter child `B`: at the middle 0, `B` gives 0 and `A` gives 10, so `B` takes the node and `A` walks on. The query at 3 takes the smaller of `B = 3` and the stored `A = 10`, giving 3.
- Leave `B`: the log is rewound, `A` is back at the top.
- Enter child `C`: it sees only `A` before adding itself. At 3 the answer is `-3`.

Without the rewinding, child `C` would also see `B`, which is not its ancestor, and the answer at `x = -3` would be wrong. That is exactly the kind of error a random test on small trees finds quickly.

### Memory

The log holds at most one entry per level for each active ancestor, so its size is bounded by the depth of the path times `log C`, not by the number of vertices ever visited.

**7. Predict.** After leaving the root, how long is the log?

<details class="answer">
<summary>Everything undone</summary>

0. Every change was taken back when its vertex was left, the ones of the root last. A log that is not empty shows a forgotten `undo`.

</details>

### Change one thing

Each query names any vertex and a new `x`, after the tree is fixed. Predict. Answer offline: attach queries to vertices and answer them during the walk.

### Variants and extensions

- **Answers at once.** A persistent Li Chao tree gives each vertex the version of its root path. Then queries need not wait for the DFS.
- **Any path, not only from the root.** Split the path into heavy chains, with one hull per segment-tree node ([[TR-07.04]]).
- **The same pattern with groups.** A DSU with rollback also undoes its changes when the DFS leaves a vertex ([[DS-14.02]]).
- **Lines with a lifetime.** Put each line into a segment tree over time and walk that tree ([[DS-14.03]]).

### What to practise next

- Trace the log on a three-vertex path.
- Solve a tree DP with lines.
- Then take the practice pack.

### Quick recap

- DFS: insert on entry, undo on exit.
- Log each replaced line.
- Restore newest first.
- Use an explicit stack.
