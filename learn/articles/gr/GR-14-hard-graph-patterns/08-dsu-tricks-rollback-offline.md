---
id: GR-14.08
title: "Offline connectivity: DSU with rollback"
level: L8
hard: false
prereqs: [GR-14.07]
cues: ["offline dynamic connectivity", "DSU rollback", "segment tree on time", "edge deletion", "union by size"]
---

> [!story] The ferry timetable
> Between the islands there are ferry lines. Each day exactly one line is opened or closed. In the evening somebody asks: into how many separate groups are the islands divided now?
>
> Opening is easy: a DSU merges two groups. But closing? The DSU does not remember why two islands belong together. If a line closes, there may be a way round, or not. A DSU cannot delete.

But if the **whole timetable** is known in advance, you never have to delete. You only have to **undo**, always the last thing first, like taking plates off a pile.

### The picture: a tree over time

> [!picture] Each line covers a period
> Write down for each line from which day to which day it is in service. Cut each period into a few large blocks of days. Then walk through the tree of blocks.
>
> | In the timetable | In the program |
> |---|---|
> | the days | the leaves of a segment tree |
> | the period of a line | `O(log q)` nodes of the tree |
> | going down into a block | uniting along all its lines |
> | going back up | `undo` to the old state |
> | a day at the bottom | the answer for this day |

![At each leaf, exactly the lines of this day are active](img/rollback.svg)

### The idea in plain words

If you walk through the tree in depth, then at a leaf exactly those lines are active whose nodes lie on the way from the root to this leaf. These are the lines whose period contains the day. When going back up, the last unions are undone in reverse order. That is easy if the DSU writes down each change.

### A tiny example by hand

Two islands. On day 1 the line 0–1 opens, on day 2 it closes.

{{trace: GR-14/rollback.trace.md}}

The line is in service only on day 1. On this day there is one group, on day 2 there are two.

> [!pause] Predict first
> There are 8 days, numbered 0 to 7. A line is in service from day 1 to day 6. Into which blocks is this period cut?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `[1,1]`, `[2,3]`, `[4,5]`, `[6,6]`: four blocks. At most two are needed on each level of the tree.
>
> </details>

### The precise version

1. Read all events. For each line, find its periods `[from, to]`. Lines that are never closed run to the end.
2. Insert each period into a segment tree over the days. Each node has a list of lines.
3. Walk through the tree recursively. At a node: remember the length of the history. Unite along all lines in the list. At a leaf, write down the answer. Otherwise visit both children. At the end, undo everything back to the remembered length.

{{code: GR-14/rollback.teach.cpp region=solve}}

**The DSU with memory.** `unite` hangs the smaller tree under the larger one and writes the hung root into `history`. `undo` takes the last entry `b`, subtracts its size from its parent and makes it a root again. `find` must **not** shorten any paths.

### Why it works

**In one breath.** At each leaf, exactly the lines are united that are in service on this day, and between two leaves only the ends of the recursion are taken away.

**Why does undoing work?** After a union, only two numbers have changed: `parent[b]` and `size[a]`. If all later unions have been undone, both have exactly the value they had right after this union. So the old state can be restored. In another order this is wrong: a later union may already have changed `size[a]` or hung `a` somewhere else.

**Why no path compression?** It changes many parents in one `find`, and these changes depend on unions that will be undone. One would have to write them all down. Union by size alone keeps the trees flat: whenever the depth of a vertex grows by 1, its tree at least doubles. So the depth is at most `log2 n`.

**Check on the tiny example.** Day 1: united, 1 group. Undo. Day 2: 2 groups. ✓

### What it costs

Each of the `q` periods is in at most `2·log q` lists. Each union costs `O(log n)`. Together `O(q·log q·log n)`. For `q = n = 10^5` that is at most about `10^5·34·17 ≈ 6·10^7`, and in practice far less.

### Example problem E1: the ferries

> **Problem.** There are `n` islands and `q` events. Each names two islands: if the line does not exist, it is opened, otherwise closed. After each event, print the number of groups.
>
> Limits in the local tests: `n ≤ 6`, `q ≥ 1`.
>
> Example: `n = 2`, twice the pair 0–1: `1`, `2`.

**From first reading to a plan.** Adding and deleting edges with questions about connection. Are all events known at the beginning? Then this method. If each question depends on the previous answer, it does not work.

**Testing.** After each event, the groups are computed anew. The tests contain loops, reopened lines, and the same pair in reversed order.

{{code: GR-14/rollback.contest.cpp region=snippet}}

### What else can be undone?

The method works for every data structure in which **adding** is easy and the last addition can be undone.

- **Is the graph bipartite?** Use a DSU that stores, for each vertex, whether it has the same colour as its parent. A line inside a group between two vertices of equal colour creates an odd ring. Count these conflicts, and undo the count as well.
- **The largest group, the sum of squares of the sizes, the sum of all group values:** write the old value into the history before each change.
- **Knapsack with items that come and go:** the DP array is copied on each level of the tree: `O(log q)` copies.
- **Largest value of a set of lines at `x`:** a Li Chao tree with a history ([[DP-08.03]]).

> [!pause] Quick check
> At a node, the graph is found not to be bipartite. What follows for all days below it?
>
> <details class="answer">
> <summary>Answer</summary>
>
> They are all "no", since lines are only added on the way down. The recursion can stop here and write "no" for the whole block.
>
> </details>

**How to add your own quantity.** Ask two questions. Which numbers does one union change? Can their old values be stored in a constant amount of memory? If both answers are good, extend the history entry by these numbers. For "sum of the squares of the group sizes", a union of groups with `a` and `b` members adds `2ab`, so storing the old sum is enough.

### Simpler tricks that are often enough

**Only deletions.** Read the events backwards. Deleting becomes adding, and a normal DSU with path compression is enough.

**Questions with a limit.** "Are `a` and `b` connected if only lines with a price of at most `x` are used?" Sort lines and questions by price, and add step by step.

**When were `a` and `b` first connected?** Give each union the time at which it happened. In a DSU without path compression, the answer is the largest time on the path between `a` and `b` in the DSU tree. That takes `O(log n)` per question. Or use the Kruskal reconstruction tree ([[GR-05.10]]).

**Many questions "from which time on …?"** Use parallel binary search: all questions halve their intervals at the same time, and in each of the `log q` rounds the DSU is built once.

**Few special elements.** Divide the events into blocks of about `√q`. Within a block, only few lines change. Unite all the others once, and add the changing ones for each question, with undoing.

**A path in place of a tree.** If the lines are to be active in a sliding window (add at the end, remove at the beginning), a trick with two stacks turns "remove the oldest" into "remove the newest" with an extra factor of `log`.

### Where the picture breaks

> [!picture] Where the timetable differs
> Everything rests on knowing the future.
>
> | The picture suggests | What is true |
> |---|---|
> | the timetable is known | if events arrive one by one with forced answers, much more difficult structures are needed |
> | a line has one period | it can have many; each gets its own entry |
> | undoing is as good as deleting | only the most recent union can be undone |
> | the DSU knows the ways | it knows only the groups; the length of a way or a bridge needs more |

### Mistakes and misconceptions

> [!watch] Path compression in `find`
> After `undo`, compressed vertices point to roots to which they no longer belong. The program then says that islands are connected although no line runs. Small tests often pass.

> [!watch] Not using union by size
> Without path compression and without sizes, the trees can become chains. With 10^5 islands in a row, each `find` takes up to 10^5 steps.

> [!watch] Ending the period on the wrong day
> If a line is closed on day `i`, it was last in service on day `i − 1`. With `i` in place of `i − 1`, the tiny example gives 1 on day 2.

> [!watch] Lines that are never closed
> The line opens on day 3 and stays open to the end. As no closing event comes, it is never put into the tree and is missing on all days. After reading, insert all lines that are still open, up to the last day.

> [!watch] Two names for one line
> The pairs (0, 1) and (1, 0) must be the same line. `minmax` sorts the ends.

> [!watch] Taking back exactly one union
> At one node three lines were added, two of them effective. If you undo one step on leaving, one union stays and falsifies all following days. Note the length of the log on entering, and undo down to it.

> [!watch] Undoing the size in the wrong order
> `size[parent[b]] −= size[b]` must come before `parent[b] = b`. Otherwise the size is subtracted from `b` itself.

### Check yourself

**1. Compute by hand.** Three islands. Events: 0–1, 1–2, 0–1, 1–2. How many groups after each event?

<details class="answer">
<summary>Answer</summary>

2, 1, 2, 3.

</details>

**2. Predict.** How many entries does the history have at most at the same time?

<details class="answer">
<summary>Answer</summary>

`n − 1`. Each entry is a successful union, and more are not possible.

</details>

**3. True or false.** The answers are computed in the order of the days.

<details class="answer">
<summary>Answer</summary>

True. The recursion goes into the left half first, so it reaches the leaves from left to right, and each leaf is a day. The answers can be printed at once.

</details>

**4. Find the bug.** The program for "is it bipartite" stops the recursion early at a conflict, but returns before undoing.

<details class="answer">
<summary>Answer</summary>

The unions of this node remain and spoil all later days. Undo on every way out.

</details>

**5. What changes if.** the events contain questions "are `a` and `b` connected?" in between?

<details class="answer">
<summary>Answer</summary>

Only questions need days. Give each question a number, and count the periods in question numbers. Lines whose period contains no question are left out.

</details>

**6. Compute by hand.** `q = 1,000` days. In how many nodes does a period lie at most?

<details class="answer">
<summary>Answer</summary>

The tree has 10 levels below the root. At most two nodes per level: under 20.

</details>

**7. Explain it back.** Why is undoing easy but deleting hard?

<details class="answer">
<summary>Answer</summary>

Undoing takes back the most recent change, and everything it touched is unchanged since then. A deletion in the middle would have to rebuild all later unions.

</details>

### Change one thing

Each line has a length, and each evening the question is: how long is the **minimum spanning tree** of the lines in service? Predict whether the method can be used.

Not directly. Adding a line to a spanning tree can throw out another one, and the DSU does not know which. There is an extension with link–cut trees, or a version of the time tree that first marks and contracts edges that are certainly in the tree or certainly not. On each level the graph then shrinks to the size of the time block, and the total is `O(q log² q)`.

### Quick recap

- All events known: turn each edge into periods, and put them into a segment tree over time.
- Walk in depth, unite on the way down, undo on the way up.
- DSU with sizes, without path compression, with a history.
- Only deletions: read backwards.
- The method carries every structure whose last change can be undone.
