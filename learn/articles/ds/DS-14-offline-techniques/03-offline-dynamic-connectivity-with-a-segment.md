---
id: DS-14.03
title: "Offline dynamic connectivity with a segment tree over time"
level: L6
hard: false
prereqs: [DS-14.02]
cues: ["offline dynamic connectivity", "edges added and removed", "segment tree over time", "edge lifetime interval", "connectivity with deletions"]
---

> [!story] The guest list with arrival and departure
> A hotel has a list: Mr. A from Monday to Thursday, Ms. B from Tuesday to Sunday. The manager wants to know for each day who is in the house together. She could start from an empty house every day and let everybody check in again. It is wiser to say: "Mr. A is here during the whole first half of the week", and to deal with him once for this half.
>
> Edges in a graph that appear and disappear are such guests. Adding is easy for a DSU, removing is not. If all times are known, nobody has to be removed at all. One only has to go back.

### The picture: half of the week, quarter of the week

> [!picture] Guests and time blocks
> The time is divided into halves again and again. Each stay is put together from a few large blocks.
>
> | In the hotel | In the program |
> |---|---|
> | the days | the operations 0, 1, …, `q − 1` |
> | a guest's stay | the lifetime of an edge |
> | "here for the whole first half" | an edge in the list of one node of the time tree |
> | going from the week into a half | a step down in the tree: unite the edges of this node |
> | returning to the whole week | a step up: roll back |
> | the question on one day | a leaf: read the answer |

![Walk the tree; unite on the way down, undo on the way up.](img/connectivity.svg)

### The idea in plain words

Give each edge the interval of times in which it exists. Lay a segment tree over the time and store each edge in the few nodes that make up its interval, as in a range update. Now walk through the tree. On entering a node, unite its edges. On leaving, undo them. If you stand at the leaf `t`, exactly those edges are united that exist at the time `t`.

### A tiny example by hand

{{trace: DS-14/connectivity.trace.md}}

At the time 2, the nodes 1..4, 1..2 and "2" lie on the way: both edges are present. At the time 4, only 2-3.

> [!pause] Predict first
> How many edges have to be **removed** in this method?
>
> <details class="answer">
> <summary>Answer</summary>
>
> None. All that happens is adding and going back to a mark.
>
> </details>

### The precise version

1. **Lifetimes.** Go through the operations. "Add" at the time `i` notes the start. "Remove" at the time `j` closes the interval: from the start to `j − 1`. Whatever is still open at the end lives until `q − 1`.
2. **Distribute.** Insert each edge with its interval into the segment tree over `0 … q − 1`.
3. **Walk.** At a node: remember the mark, unite the edges stored here. At a leaf: if it is a question, note the number of groups. Otherwise go to the left and then to the right child. At the end, undo to the mark.

{{code: DS-14/connectivity.teach.cpp region=solve}}

The key `minmax(a, b)` makes sure that the edge 2–1 is the same as 1–2. The list per key allows the same edge to be added several times.

### Why it works

**The right edges at each leaf.** An interval is put together from nodes that do not overlap ([[DS-08]]). So for the time `t` inside the interval, exactly one of these nodes lies on the way from the root to the leaf `t`. If `t` is outside, none does. So at the leaf exactly the edges living at the time `t` are united, each once.

**Going back is exact.** The walk leaves the nodes in the reverse order of entering them. That is exactly the order the pile of [[DS-14.02]] demands.

**In one breath.** Time becomes a tree, "remove" becomes "leave the subtree", and that is an undo.

**Check on the tiny example.** The edge 1-2 with the times 1..3: the nodes 1..2 and 3 ✓.

### What it costs

Each interval lies in at most about `2·log2 q` nodes. So there are `O(m·log q)` unions with `O(log n)` each: `O(m·log q·log n)`. In a local run, 100,000 operations on 10,000 vertices took 0.04 seconds.

The memory: the lists contain up to `m·2·log2 q` edges. For `m = q/2 = 5·10^4` that is at most about 1.7 million pairs, and usually far fewer.

### Example problem E1: groups with adding and removing

> **Problem.** Operations: `1 a b` add, `2 a b` remove (ignored if absent), `3` report the number of groups.
>
> Limits: `n ≤ 6`, `q ≤ 30` in the tests; `10^5` in contests.
>
> Example: adding a loop or a duplicate edge changes nothing to the answer.

**From first reading to a plan.** Edges are added **and** removed, and all operations are in the input. Lifetimes, then DFS over time.

**Testing.** Answers were compared with recomputing groups at every question.

{{code: DS-14/connectivity.contest.cpp region=snippet}}

### A complete run with nine operations

Four vertices 0 to 3. The operations with their times:

| time | operation |
|:---:|---|
| 0 | add 0–1 |
| 1 | question |
| 2 | add 1–2 |
| 3 | question |
| 4 | remove 0–1 |
| 5 | add 2–3 |
| 6 | question |
| 7 | remove 1–2 |
| 8 | question |

**Lifetimes:** 0–1 from 0 to 3. 1–2 from 2 to 6. 2–3 from 5 to 8.

**In the tree over 0 to 8** the halves are 0–4 and 5–8, then 0–2, 3–4, 5–6, 7–8, and so on. The edges lie here:

- 0–1: the nodes `[0, 2]` and `[3, 3]`;
- 1–2: the nodes `[2, 2]`, `[3, 4]` and `[5, 6]`;
- 2–3: the node `[5, 8]`.

**The questions:**

| time | nodes on the way with edges | edges | groups |
|:---:|---|---|:---:|
| 1 | `[0, 2]` | 0–1 | 3 |
| 3 | `[3, 4]`, `[3, 3]` | 1–2, 0–1 | 2 |
| 6 | `[5, 8]`, `[5, 6]` | 2–3, 1–2 | 2 |
| 8 | `[5, 8]` | 2–3 | 3 |

The answers are 3, 2, 2, 3 ✓. The edge 2–3 was united only once for its four points in time. That is the gain.

> [!pause] Quick check
> Which edges are united on entering the root?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Those that live during the whole time. Here there are none.
>
> </details>

### Only questions as time

The leaves for "add" and "remove" are never read. They only cost time and memory, and they make every way through the tree longer than it has to be. So number only the questions: the edge lives from the next question after the adding to the last question before the removing. If this interval is empty, throw the edge away. That happens whenever an edge is added and removed without a question in between. The tree gets smaller: with 10^5 operations and 1000 questions, it has only 1000 leaves. For the nine operations above, the four questions 0 to 3 remain, and the edge 0–1 has the interval from 0 to 1.

### What you can ask at a leaf

Everything the rollback structure knows at that moment:

- **Are `a` and `b` connected?** Two `find` calls.
- **How large is the group of `a`?** The size at the root.
- **Is the graph bipartite?** Parity DSU with rollback. If an odd cycle is closed at an inner node, the whole subtree has the answer "no", and one need not go down any further.
- **The smallest sum over all groups?** With additional data that are written to the log.
- **Knapsack with items that come and go:** the DP row is copied for each depth. An item lies in `log q` nodes, each costs `O(W)`.
- **Lines that come and go, largest value at `x`:** a Li Chao tree with undo ([[DP-08]]).

So the method makes an **add-only structure** into one with removal, for the price of a factor `log q`. The structure must be able to undo, or it must be small enough to copy.

### And if the times are not known?

Then the problem is online. For forests there are link-cut trees, and for general graphs a structure with `log n` levels of spanning forests ([[DS-18]]). Both are much longer. So always check first whether all operations can be read in advance.

**A middle way:** the time of removal is known at the moment of adding. Then one can keep a spanning forest in which the edges with the latest end are preferred. This needs link-cut trees too, but only one level.

**If only removals occur,** reading backwards is far shorter ([[DS-14.05]]). **If only additions occur,** a plain DSU is enough.

### Where the picture breaks

> [!picture] Where the hotel differs
> Guests come and go in the order of time. The program visits the time in a tree.
>
> | The picture suggests | What is true |
> |---|---|
> | the manager lives through the days one by one | she does so here as well: the leaves are visited from left to right; only the work is bundled |
> | a guest checks in once | an edge is united up to `2·log2 q` times, in separate blocks |
> | two guests with the same name are one | the same edge can be added twice, and one removal takes away only one of them |
> | who has left is forgotten | everything must be known in advance, even the departure |

### Mistakes and misconceptions

> [!watch] The interval up to `j` in place of `j − 1`
> At the time of removal, the edge is already gone. Since the time `j` is itself no question, this mistake is invisible here. It becomes visible as soon as only questions are numbered.

> [!watch] Losing edges that are never removed
> If you store an interval only when "remove" comes, an edge that lives to the end is never stored. For "add 1-2, ask" the answer is then "not connected". After reading, go through all edges that are still open, and let them end at the last time.

> [!watch] Treating 1–2 and 2–1 as different edges
> "Add 1 2" and later "remove 2 1" mean the same edge. If the ends are not ordered, the removal finds no partner, and the edge seems to live for ever. Store `(min, max)` as the key.

> [!watch] Undoing only at the leaves
> The edges of an inner node hold for all times below it. If you do not undo them when leaving **this** node, they are still there in the right neighbour, where they no longer exist. Mark on entering each node, undo on leaving it.

> [!watch] Path compression in the structure
> Compression changes parents outside `unite`, and these changes are not in the log. After undoing, some vertices still point to a root that is no longer theirs. Small tests often pass. Use union by size alone, as in [[DS-14.02]].

> [!watch] The same edge twice
> If "add" overwrites the start of an edge that already exists, one life is lost. Whether a second one counts as a copy or is ignored is decided by the statement.

> [!watch] Walking down to every leaf
> With 10^6 points in time, but only 1,000 questions, most parts of the tree contain no question at all. Still their edges are united and undone. Count the questions in each part first, and go back at once where there are none.

### Check yourself

**1. Compute by hand.** The times are 0 to 7. In which nodes does the interval from 1 to 6 lie?

<details class="answer">
<summary>Answer</summary>

`[1, 1]`, `[2, 3]`, `[4, 5]`, `[6, 6]`: the largest whole nodes that fit.

</details>

**2. Compute by hand.** How often is an edge united that lives during the whole time?

<details class="answer">
<summary>Answer</summary>

Once, at the root. Its interval covers everything there.

</details>

**3. Predict.** What do you get if the undo is forgotten?

<details class="answer">
<summary>Answer</summary>

The edges of the past remain. The number of groups never rises again.

</details>

**4. True or false.** The order of the edges within a node plays a role for the answers.

<details class="answer">
<summary>Answer</summary>

False. The groups are the same. Only the shape of the DSU trees can differ.

</details>

**5. Find the bug.** A program marks after the unions: `for (…) unite(…); mark = log.size();`.

<details class="answer">
<summary>Answer</summary>

Then nothing of this node is undone. The mark must be set **before** the unions.

</details>

**6. What changes if.** vertices appear and disappear as well?

<details class="answer">
<summary>Answer</summary>

A vertex that is switched on and off gives a lifetime to each of its edges: the common part of the lives of both ends. For vertices of high degree, this can become many intervals.

</details>

**7. Explain it back.** Why is a segment tree the right structure for the time?

<details class="answer">
<summary>Answer</summary>

It divides each interval into few blocks, and the way to a leaf meets each living edge exactly once. The walk through the tree enters and leaves in the order of a pile.

</details>

### Change one thing

Each edge has a weight, and each question asks for the weight of a minimum spanning forest. Predict whether the method carries over.

Not with a DSU alone: adding a light edge can push out a heavy one. With a link-cut tree that finds the heaviest edge on a path, one can add edges and undo this exactly: cut one, link one. With the tree over time, this solves the task in `O(m·log q·log n)`. For weights in the narrow range from 1 to `k`, `k` DSUs are enough.

### Quick recap

- Each edge has a lifetime; everything still open lives until the end.
- Segment tree over time: each edge in `O(log q)` nodes.
- Down: unite. Leaf: answer. Up: undo.
- `O(m·log q·log n)`, all operations known in advance.
- Turns any add-only structure with undo into one with removal.
