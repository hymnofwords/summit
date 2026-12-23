---
id: TR-02.05
title: "Iterative DFS for deep trees"
level: L4
hard: false
prereqs: [TR-02.03]
cues: ["iterative DFS", "stack overflow in recursion", "recursion depth on a tree", "segmentation fault on a long chain", "deep tree", "explicit stack instead of recursion", "replace recursion with a stack", "post-order without recursion", "bookmark per node", "next pointer per node", "order and reverse", "parents first list", "tree with 200000 nodes in a line", "runtime error on a path graph", "avoid recursion depth limit"]
---

> [!story] The chain that crashes
> You have written a neat recursive function that computes how high each town stands above the bottom of its subtree. It passes every sample. It passes your random tests. You submit, and the judge answers **Runtime Error** on test 31. The test is a single chain of 200 000 towns, `1-2-3-...-200000`. Your function called itself 200 000 levels deep, and the program ran out of room for the notes it keeps about unfinished calls.
>
> Nothing is wrong with your logic. The tree is deeper than the call stack can hold. This section shows how to run the same walk without recursion, so the depth of the tree stops mattering.

### The picture: the rope and the bookmarks

> [!picture] A cave with a rope, and a bookmark at every junction
> Recall the cave with a rope tied at the entrance: you go as deep as you can, and when you hit a dead end you follow the rope back to the last junction. Recursion keeps that rope for you, inside the computer's *call stack*. The call stack is a fixed-size room, and a very deep cave fills it.
>
> The fix is to carry the rope yourself, in a list that can grow as big as memory allows. You also keep a **bookmark** at every junction: which tunnel to try next.
>
> | In the cave | In the iterative walk |
> |---|---|
> | the rope from the entrance to where you stand | the stack of towns, bottom to top |
> | where you stand | the town on top of the stack |
> | going down a tunnel | push the neighbour |
> | the dead end, then back one junction | pop the town |
> | the bookmark at a junction | `next[v]`, how many neighbours of `v` you have already looked at |
> | the notes the recursion kept for you | the stack plus the bookmarks |

![On the left the tree with the path 1, 2, 5, 6 drawn thick. On the right a stack of four boxes holding towns 1, 2, 5 and 6, bottom to top, each with a small pointer showing how many neighbours were looked at.](img/stack.svg)

### The idea in plain words

**Recursion is a stack in disguise.** Every call that has started but not finished is one entry on a hidden stack. The entry holds the town and how far through its neighbours the call has got. You can write that stack yourself.

**Three ways to do it, from simplest to most faithful.**

1. **A list of towns, parents first, then walk it backwards.** Start at the root, and list the neighbours of each listed town that are not its parent. Every town comes after its parent, so walking the list *backwards* handles every town after all of its children. Most bottom-up tree work needs only this: sizes, heights, DP, sums. It never goes deep, because it never recurses at all. Every snippet earlier in this article uses it.
2. **A plain stack.** Push the root. Repeatedly pop a town, process it, and push its neighbours except the parent. This visits every town after its parent, in a depth-first-like order, with the children of a town in reverse order. It is enough for top-down values such as "the sum of values from the root down to this town".
3. **A stack with bookmarks.** This reproduces the recursion step for step. A town is pushed when the recursive call would start and popped when it would return. You get the moment of *entering* and the moment of *finishing* every town. Use it when the work at finishing time needs something that happens only at that moment, such as the highest value in the subtree, or an "undo" of a change made on the way down.

Which one to use is a question about what the work needs. If it needs only "children before parents" or "parents before children", use the list. If it needs the exact moment of return, use bookmarks.

### A tiny example by hand

Take the line `1-2-3`, rooted at town 1. Here is the walk with bookmarks. The stack is written bottom to top.

| step | stack | what happens |
|:---:|:---|:---|
| 0 | 1 | start at the root |
| 1 | 1 2 | town 1 still has an unseen neighbour, 2, so go down |
| 2 | 1 2 3 | town 2 has the unseen neighbour 3, so go down |
| 3 | 1 2 | town 3 has no unseen neighbour except its parent: finish 3 |
| 4 | 1 | town 2 is done: finish 2 |
| 5 | (empty) | town 1 is done: finish 1 |

The towns finish in the order 3, 2, 1: children before parents.

Here is the same walk on the nine towns of the running example. Every row says what the program does and shows the stack afterwards.

> [!pause] Before the table: predict
> The walk starts at town 1 and takes its neighbours in increasing order. Which town will be the first to finish? And how tall will the stack be at its tallest?

{{trace: TR-02/dfs.trace.md}}

The first town to finish is 4 (step 5): it is a leaf below 2. The stack is tallest at four towns, for example `1 2 5 6` at step 8. That is the depth of the deepest town plus one. The finish order is 4, 6, 7, 5, 2, 9, 8, 3, 1. Every town finishes after everything below it.

### The precise version

**Method 1: the list.** This is the list used by every snippet of this article.

{{code: TR-02/snippets.cpp region=order}}

To use it: build `order` once, then loop `for (int i = n - 1; i > 0; --i)` to go from the bottom up, or `for (int i = 1; i < n; ++i)` to go from the top down.

**Method 2: the plain stack.**
1. Push town 1. Set `parent[1] = 0`.
2. While the stack is not empty: pop `u`. For each neighbour `v` of `u` except `parent[u]`, set `parent[v] = u`, compute whatever `v` needs from `u`, and push `v`.

{{code: TR-02/climb.teach.cpp region=solve}}

**Method 3: the stack with bookmarks.**
1. Push town 1. Set every `next[v] = 0` and `parent[1] = 0`.
2. While the stack is not empty, look at the top `v` without removing it.
3. If `next[v] < size of g[v]`: take the neighbour `c = g[v][next[v]]` and add one to `next[v]`. If `c` is not the parent, set `parent[c] = v` and push `c`. (This is the call that recursion would make.)
4. Otherwise `v` has no neighbour left. Pop it. This is the moment a recursive call would return, so do the finishing work here.

{{code: TR-02/snippets.cpp region=stack-dfs}}

Rules to remember:

1. **Skip the parent.** On a tree the only way back to a visited town is the parent. Without the check, the walk goes up and down the same road forever.
2. **Add one to the bookmark when you read a neighbour, not later.** Otherwise the same neighbour is read again and the program never ends.
3. **Do work at the right moment.** Work that needs the parent's value belongs at push time. Work that needs the children's results belongs at pop time.
4. **The plain stack does not know when a town finishes.** If you need the finishing moment, use bookmarks, or use the list and walk it backwards.
5. **Memory is the only limit.** The stack holds at most the depth of the tree plus one towns, as `int`s. For a chain of `2 * 10^5` towns that is under a megabyte.
6. **Test on a chain.** Random trees are shallow. A chain is the shape that crashes recursion.

### Why it works

**In one breath.** The stack always holds exactly the road from the root to the town you are in, and the bookmarks remember how far each of those towns has got, which is all the information a recursive call keeps.

**Proof for the bookmark walk.** We prove, by induction over the steps, that the stack holds a path from the root to the current town, with each town appearing once, and that `next[v]` for each town on the stack equals the number of its neighbours already read.

- *Base case.* At the start the stack holds the root alone, and all bookmarks are 0.
- *Step: a push.* We push `c` when it is an unread neighbour of the top town `v` and not its parent. The new top is a child of `v`, so the stack is still a path from the root. `c` is not already on the stack: the only town of the stack that `c` could be adjacent to, apart from `v`, would create a cycle, and the tree has none. So each town appears once.
- *Step: a pop.* We pop `v` only when `next[v]` equals its number of neighbours, so everything below `v` has been seen. The new top is the parent of `v`, and the stack is still a path.

Every town is pushed exactly once, because the only road into it is the road from its parent, and that road is read once. Every road is read once from each end, and the bookmarks never go backwards, so the loop runs `2 (n - 1) + n` steps in all.

**It matches recursion.** In a recursive walk the call for `v` starts when its parent reads the road to `v`, and ends after all roads of `v` are read. The stack walk pushes at the same moment, pops at the same moment, and reads the neighbours in the same order, so every action that recursion would do at call time or return time can be done at push time or pop time, with the same result.

**Why the list works.** The list is built so that every town follows its parent. The bottom-up loop visits the towns in the reverse order, so every town is visited after all the towns that follow it in the list. In particular, after all of its children, because each child follows its parent in the list.

**Check on the tiny example.** On the line `1-2-3`, the list is `1, 2, 3`. Walking it backwards visits 3, 2, 1, the same finish order as the bookmark walk.

### What it costs

Every method takes `O(n)` time. Memory is `O(n)`: for the list, the parents and the bookmarks, a few arrays of `n` integers. The recursion of the same walk uses `O(depth)` of the call stack, and each frame takes tens of bytes. The next table, produced by a program, shows the depth of seven shapes of tree with `n = 200 000` towns, and the call-stack memory a recursive walk would need at 48 bytes per frame.

{{code: TR-02/depth.run.md}}

A chain needs about 9 MB, more than the small default stack of many systems. A tree that grows at random is only 26 levels deep and does not show the problem. A chain, and trees that are mostly a chain, are the dangerous shapes, and they are exactly what a test designer puts in the last tests.

### Example problem E1: the richest route down

> **Problem.** A council has `n` towns joined by `n - 1` roads so that every town can be reached from every other, with town 1 as the capital. Each town has a value that may be negative. A route starts at the capital, goes down away from the capital, and may stop at any town, including the capital itself. Print the largest total value over the towns of a route.
>
> Limits: `1 ≤ n ≤ 2 * 10^5`, `-10^9 ≤ value ≤ 10^9`.
>
> Example: for the nine towns with values 5, -4, 3, 6, -2, 5, 3, -4, 6 the answer is 10 (the route 1, 3, 8, 9: `5 + 3 - 4 + 6`). For a single town worth -5 it is -5.

**Key observation.** A route down from the capital to a town `v` is the road from the capital to `v`. Its total is the total of the parent plus `value[v]`. So the totals can be filled in from the top down, and the answer is the largest total.

**Plan.**
1. Push town 1 on a plain stack, with `total[1] = value[1]`.
2. Pop a town `u`. For every neighbour `v` that is not its parent, set `total[v] = total[u] + value[v]`, remember the largest total, and push `v`.
3. Print the largest total.

{{code: TR-02/climb.teach.cpp region=solve}}

The program was compared with a brute force that adds the values along the road from the capital to every town. The random inputs have 1 to 9 towns, values from -9 to 9, three shapes and shuffled labels. The hand-made inputs include one town worth -5 (-5) and one worth 7 (7), two towns worth -1 and -2 (-1), two worth -1 and 5 (4), a line of three worth 1, -5, 9 (5), three towns with the capital in the middle worth 2, 4, 6 (8), four towns of `-10^9` each (`-10^9`), four towns of `10^9` each in a line (`4 * 10^9`), and the nine towns of the running example (10).

**Cost.** `O(n)`, with `O(n)` memory for the stack.

**Contest version.**

{{code: TR-02/climb.contest.cpp region=snippet}}

### Example problem E2: the peaks

> **Problem.** The same kind of tree, rooted at town 1, with an integer value for each town. A town is a *peak* if its value is strictly larger than the value of every other town in its subtree. A leaf has no other town in its subtree, so a leaf is always a peak. Print the number of peaks.
>
> Limits: `1 ≤ n ≤ 2 * 10^5`.
>
> Example: for the nine towns with values 5, 4, 3, 6, 2, 5, 3, 4, 6, the answer is 4 (the four leaves). On the line of three towns with values 3, 2, 1 it is 3.

**Key observation.** To decide whether `v` is a peak you must know the largest value in its subtree, and you know it only after every child has finished. So the decision belongs to the moment `v` is popped.

**Plan.**
1. Walk with a stack and bookmarks. Keep `highest[v]`, the largest value among the towns below `v`, starting at the smallest possible number.
2. When `v` is popped, `highest[v]` is final. If `value[v] > highest[v]`, count a peak.
3. Pass the news to the parent: `highest[p] = max(highest[p], highest[v], value[v])`.

{{code: TR-02/summit.teach.cpp region=solve}}

The program was compared with a brute force that lists every subtree explicitly. The random inputs have 1 to 9 towns, values from 1 to 6 (so ties occur), three shapes and shuffled labels. The hand-made inputs include one town (1), two towns with values 1 and 2 (1) and 2 and 1 (2), lines of three with values 1, 2, 3 (1) and 3, 2, 1 (3), a root with two equal children (2), a five-town tree with values 1, 5, 5, 2, 3 (3), the running example (4), and a line of six with decreasing values (6).

**Cost.** `O(n)`.

**Contest version.**

{{code: TR-02/summit.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the rope stops helping
> The picture of the rope and bookmarks explains the walk. It leaves out some details.
>
> | The picture says | What to remember |
> |---|---|
> | the rope is always as long as the road home | true on a tree; in a graph with cycles you also need a *visited* mark, because a neighbour may already have been seen through another road |
> | you decide at each junction | the plain stack decides all neighbours at once, so it visits the children of a town in reverse order |
> | the stack can grow as big as the cave | it lives in ordinary memory, which is larger than the call stack, but it is not unlimited |
> | going back is free | popping is cheap, but the *work* you do on the way back is yours to write |
> | the cave is a tree | with several components you start a new walk from each unseen town |

### Mistakes and misconceptions

> [!watch] Forgetting the parent check
> With a plain stack on two joined towns, town 1 pushes 2, then 2 pushes 1, then 1 pushes 2, and the walk never ends. The only road back to a visited town is the road to the parent, so skip it.

> [!watch] Not advancing the bookmark
> If you read `g[v][next[v]]` but forget to add one, the same neighbour is read again and again. The program does not end.

> [!watch] Doing the finishing work at push time
> Count a peak when the town is pushed, and `highest[v]` is still the smallest possible number, so every town counts. On the running example the program prints 9 instead of 4.

> [!watch] Treating a plain-stack order as a finishing order
> The plain stack gives an order where each town comes after its parent. It does not tell you when a town is *finished*. If you compute a subtree sum in the order the stack pops, the sum is incomplete. Compute it by walking the list backwards instead.

> [!watch] Expecting increasing order of children from the plain stack
> A plain stack reads the neighbours of a town in increasing order but pops the last one first. If the problem needs the children in increasing order, use bookmarks.

> [!watch] Testing only on random trees
> A random tree of `2 * 10^5` towns is about 26 levels deep, and recursion never fails on it. The run table above shows a chain of the same size needs 9 MB. Always try a chain.

> [!watch] Believing a bigger stack is a plan
> Compilers and judges have options for a larger stack, but they differ from system to system, and they do not help when the judge's limit is lower than your test. Writing the walk with a stack of your own works everywhere.

### Check yourself

**1. Predict.** On the line `1-2-3-4`, rooted at 1, write the stack after each step of the bookmark walk, and the finish order.

<details class="answer">
<summary>The stack grows to four towns, then shrinks</summary>

The stack goes `1`, `1 2`, `1 2 3`, `1 2 3 4`, then shrinks: `1 2 3`, `1 2`, `1`, empty. The finish order is 4, 3, 2, 1.

</details>

**2. True or false.** The iterative walk uses less memory than recursion.

<details class="answer">
<summary>Count entries, then bytes per entry</summary>

Not in the number of entries: both hold one entry per level of depth. But an entry on your own stack is one `int` (plus one for the bookmark), while a call frame takes tens of bytes. And your stack lives in the large ordinary memory, not in the small call stack. The gain is that the limit is much higher, not that the walk is magic.

</details>

**3. Find the bug.** A plain-stack walk pushes every neighbour of `u` without checking `parent[u]`. What happens on the two towns `1-2`?

<details class="answer">
<summary>Follow the stack for four steps</summary>

Pop 1, push 2. Pop 2, push 1. Pop 1, push 2. It repeats forever. Adding the check `v != parent[u]` stops it, because the only neighbour of 2 is its parent.

</details>

**4. What changes if...** the graph had a cycle? What must you add to the walk?

<details class="answer">
<summary>Is the parent the only visited neighbour?</summary>

A visited mark for every town. On a tree the parent is the only neighbour that can be visited already, so the check `v != parent[u]` is enough. With a cycle, a neighbour may have been reached by another road, and only a mark tells you so. Skipping the parent alone would loop around the cycle forever.

</details>

**5. Compute by hand.** In E2, the line `1-2-3` has values 3, 2, 1 and the line `1-2-3` with values 1, 2, 3. How many peaks in each?

<details class="answer">
<summary>Which towns beat everything below them?</summary>

Values 3, 2, 1: all three are peaks, because each is larger than everything below it. Values 1, 2, 3: only town 3 (the leaf) is a peak, because towns 1 and 2 have a larger value below them. The hand-made list gives 3 and 1.

</details>

**6. Explain it back.** In three sentences, say why a stack with bookmarks does exactly what recursion does.

<details class="answer">
<summary>What does a call frame store?</summary>

A call frame stores which town the call is for and how far through its neighbours it has got. The stack stores the town, and the bookmark stores how far. Pushing is starting the call, and popping is returning from it, so every action recursion would do at those two moments can be done at the same moments in the loop.

</details>

### Change one thing

Compute the height of a chain of towns twice: with a recursive function and with the list method. Predict first: at what size does the recursive version stop working, and does the list version care?

On the machine used to write this article (Windows, g++ 15.2, the default stack of that build), the recursive version works for 1 000 and 20 000 towns, and fails for 60 000 and 200 000 with the Windows stack overflow code. The list version prints the right height for 200 000. Output of `learn/work/TR-02/demos/variations-05.ps1` (the program is `deep.cpp` in the same folder):

```text
rec 1000: output [rec on a chain of 1000 towns: height 999] exit code 0
rec 20000: output [rec on a chain of 20000 towns: height 19999] exit code 0
rec 60000: output [] exit code -1073741571
rec 200000: output [] exit code -1073741571
iter 200000: output [iter on a chain of 200000 towns: height 199999] exit code 0
```

The code `-1073741571` is the Windows number for a stack overflow. On other systems the same crash looks different, for example as a segmentation fault, and the depth at which it happens differs. The depth where recursion fails is a property of the machine, which is the reason to avoid depending on it.

### Variants and extensions

- **Entry and exit times.** Record a counter when a town is pushed and again when it is popped. A subtree becomes one range of times. The article on Euler tours does this.
- **Undo on the way back.** If the walk changes a shared structure on the way down (add a value to a counter, say), undo it at pop time. Only the bookmark walk can do this.
- **Several components.** Start a new walk from every town not yet visited, with a visited mark.
- **Graphs with cycles.** Add a visited mark and do not use `parent` as the only filter. Depth-first walks of general graphs follow the same pattern.
- **Breadth-first order.** The list is itself a breadth-first order. A queue instead of a stack gives the same list, in layers.
- **Binary trees.** The three standard orders (pre, in and post) are special cases: record the town at push, between the two children, or at pop.

### What to practise next

- Take a recursive solution you have written for a tree problem, and rewrite it with the list method. Compare the answers on a chain of 200 000 towns.
- Write the walk with bookmarks and print the stack at every step on a tree you draw. Compare with a hand trace.
- Continue with the next section: DP with subtree sizes.

### Quick recap

- Recursion keeps a hidden stack, and a deep tree can fill it. A chain of 200 000 towns is the classic way to find out.
- The simplest fix is the list: towns in an order where every town follows its parent, walked backwards for bottom-up work.
- A plain stack gives a top-down order. A stack with a bookmark per town reproduces recursion step for step and gives the finishing moment.
- On a tree, skip the parent. On a graph with cycles, keep a visited mark.
- All methods are `O(n)`, and the limit is memory, not the call stack.
