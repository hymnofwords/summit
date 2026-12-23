---
id: DS-06.01
title: "Find with path compression"
level: L4
hard: false
prereqs: [LNG-18]
cues: ["find with path compression", "disjoint set union", "DSU", "union-find", "union find", "parent array", "representative", "root of a set", "find and unite", "same set", "path compression", "path halving", "flatten the path", "forest of trees", "next free pointer", "skip taken cells", "jump pointer", "iterative find", "recursive find", "deep recursion stack overflow", "amortised cost"]
---

> [!story] The department head on the card
> A big company keeps one index card per employee. Each card says only "my manager is ...", and the head of a department has a card that says "my manager is me". To learn who heads Ayesha's department, a clerk reads her card, then her manager's card, then the next, until a card points to itself. That can take many steps when the company has many levels. So the clerk adds a habit: after finding the head, she goes back along the path and rewrites every card on it to say "my manager is the head". The next question about any of those employees takes one step.

Many problems ask the same two questions over and over. Do these two things belong together? Merge these two groups. A **disjoint set union** (also called **union-find**) answers both in almost constant time. The idea is a forest of trees stored in one array: the root of each tree is the **representative** of its set, and two items are in the same set exactly when they have the same root.

This section builds the first half of the structure: the array, the operation **find** that climbs to the root, and the trick that makes it fast: **path compression**. The second half, how to join two trees well, is the next section.

### The picture: cards and managers

> [!picture] The company index cards
> Every part of the program has a counterpart in the card system.
>
> | In the company | In the program |
> |---|---|
> | an employee's card | one entry `parent[x]` of the array |
> | "my manager is me" | `parent[x] == x`: `x` is a **root**, the representative of its set |
> | the head of a department | the root of a tree |
> | reading cards upward until one points to itself | `find(x)`: follow `parent` until a root |
> | two employees in one department | `find(a) == find(b)` |
> | merging two departments: one head reports to the other | `parent[find(a)] = find(b)` |
> | rewriting every card on the path to name the head | **path compression** |

![On the left, five cities in a chain: one points to two, two to three, three to four, four to five, and five is the root. On the right, after one find from city one, every city points straight at city five.](img/compress.svg)

The trace below runs `find(1)` on a chain of six cities. The first call climbs the whole chain. After it, every city on the path points at the root, and the later calls take one step.

{{trace: DS-06/compress.trace.md}}

### The idea in plain words

**A set is a tree.** Store one array `parent`. At the start every item is alone, so `parent[x] = x` for all `x`: each item is the root of a tree with one node. The root of a tree is the name of the whole set. Two items are in the same set exactly when climbing from each of them ends at the same root.

**find.** Starting at `x`, replace `x` by `parent[x]` until `parent[x] == x`. The final `x` is the root.

**unite.** To join the sets of `a` and `b`, find both roots and hang one under the other: `parent[find(a)] = find(b)`. Nothing else changes. Every item of the first set now reaches the second root through the old root.

**The danger.** If sets are joined in a bad order the tree can become a long chain, and a single `find` costs `O(n)`. For `n = 10^5` items and `10^5` finds that is `10^10` steps. The next section fixes the joining; this section fixes the cost of climbing.

**Path compression.** After a `find(x)` we know the root `r`. Every item on the path from `x` to `r` has the same root, so we may point each of them straight at `r`. The sets do not change, only the shape of the trees. The expensive first climb pays for all later climbs along that path.

**Two ways to write it.**
- The **recursive** version is one line: `return parent[x] = find(parent[x])`. It sets every parent on the way back from the root.
- The **path halving** version walks up and makes each visited item point at its grandparent: `parent[x] = parent[parent[x]]`. It is iterative, so there is no deep recursion. Its effect is nearly as good.

**Why avoid deep recursion.** A chain of a million items makes the recursive `find` a million calls deep, and the call stack can overflow. If the trees may be tall (for example, when you use compression alone), prefer path halving, or join sets well as in [[DS-06.02]].

**A second use: skip taken cells.** The same idea works without sets. Let `next[x]` be "the first free cell at or after `x`". Taking cell `x` sets `next[x] = x + 1`. A find on any cell then jumps over all the taken cells at once, and compression shortens the jumps. Two examples below use this pattern.

**What compression guarantees.** On its own, path compression makes any sequence of `m` finds and unites on `n` items cost `O(m log n)` in total. Together with union by size ([[DS-06.02]]) it gives an almost constant cost per operation ([[DS-06.07]]).

### A tiny example by hand

Five cities in a chain, `parent = [2, 3, 4, 5, 5]` for cities 1 to 5. City 5 is the root.

1. **find(1), recursive.** City 1 asks city 2, which asks city 3, which asks city 4, which asks city 5. City 5 answers "I am the root". On the way back, city 4 sets `parent[4] = 5`, city 3 sets `parent[3] = 5`, city 2 sets `parent[2] = 5`, and city 1 sets `parent[1] = 5`.
2. **After the call.** `parent = [5, 5, 5, 5, 5]`. One find paid four steps and flattened the chain.
3. **find(2) now.** City 2 looks at `parent[2] = 5`, and 5 is a root. One step.

**Path halving on the same chain.** The same call `find(1)` moves like this. `parent[1] = parent[parent[1]] = 3`, so city 1 points at 3, and `x` becomes 3. Then `parent[3] = parent[parent[3]] = 5`, so city 3 points at 5, and `x` becomes 5, the root. Result: `parent = [3, 3, 5, 5, 5]`. The path is half as long, and a second call would halve it again.

**Next free seat.** Seats 1 to 4. Request 2: `find(2) = 2`, take it, `next[2] = 3`. Request 2 again: `find(2)` goes to 3, which is free, so the answer is 3; take it, `next[3] = 4`. A third request for 2 follows 2 to 3 to 4 and answers 4.

### The precise version

First the plain forest. `find` climbs and `unite` hangs one root under the other:

{{code: DS-06/snippets.cpp region=find-plain}}

Now the same `find` with the two kinds of compression. The recursive version is shorter. The halving version never recurses:

{{code: DS-06/snippets.cpp region=find-compress}}

The next run counts how many parent links `find` follows on a chain of `n` cities in three variants, for two call patterns. The chain is the worst case for the plain version:

{{code: DS-06/chain.run.md}}

Rules to remember:

1. **A root is an item with** `parent[x] == x`, and the root names the set.
2. **Compress on every** `find`, including the finds that `unite` makes at its start.
3. **Compression changes the shape of a tree, never its set.** A path-compressed forest stores the same sets as the uncompressed one.
4. **For tall trees prefer the iterative** `find`. A recursive `find` on a chain of `10^6` can overflow the stack.
5. **For "next free" problems, taking a cell means linking it to the next cell,** and `find` returns the first free cell.
6. **Index from 1 or from 0 consistently,** and make the array one larger when you need a sentinel such as `n + 1`.

### Why it works

**In one breath.** Following parent links never leaves a set, and compression only replaces a link by a shorter link to the same root, so the sets stay the same while the trees get flatter.

**Correctness of find.** Claim: at any moment, `find(x)` returns the root of the tree that contains `x`, and two items are in one set exactly when their roots agree. At the start every item is a root, so every set has one item. `unite(a, b)` changes only one link, `parent[ra] = rb`, where `ra` and `rb` are different roots. Afterwards the tree of `ra` is part of the tree of `rb`: exactly the union of the two old sets. Every other tree is unchanged.

**Correctness of compression.** Suppose compression changes `parent[y]` to the root `r` of `y`'s tree, where `y` was on the path from `x` to `r`. The new parent of `y` is in the same tree as before, and the root of `y`'s tree is still `r`. For items below `y`, the path to the root becomes shorter but still ends at `r`. So the partition into sets is the same as before the change, and later calls still return the correct root. The halving step `parent[x] = parent[parent[x]]` is the same kind of change: the grandparent is in the same tree, one step closer to the root.

**Why it is fast, in a sentence.** A long path is paid for once, and every item on it then has a short path. Counting carefully (an *amortised* argument) shows that `m` operations cost `O(m log n)` with compression alone; [[DS-06.07]] says what happens when it is combined with union by size.

**Check on the tiny examples.** On the five-city chain the first `find(1)` followed four links and every later call followed one. The run shows the same pattern at large size: with no compression, calling `find(1)` `n` times costs about `n²` links, while with compression the total is about `2n`. In the "next free seat" example the third request for seat 2 ends at seat 4, as the table says. The stress tests compare all programs of this section with simple loops on a thousand random inputs each.

### What it costs

One `find` on a plain forest costs the depth of the item: up to `n - 1` links on a chain. With compression, a single call can still be expensive (the first call on a chain), but the *total* of any sequence of `m` calls on `n` items is `O((n + m) log n)`. Memory is one `int` per item: for `n = 10^6` that is 4 MB.

For the "next free" pattern the total cost of `q` requests on `n` cells is `O((n + q) log n)`: every cell is taken at most once, and each take adds one link that later calls compress.

### Example problem E1: the next free seat

> **Problem.** A theatre row has `n` seats numbered 1 to `n`, all free. There are `q` requests; request `p` asks for seat `p`. If seat `p` is free it is given to the guest. Otherwise the guest takes the nearest free seat with a larger number. If there is none, the guest leaves. For each request print the seat given, or 0 if the guest left.
>
> Limits: `1 ≤ n, q ≤ 2 * 10^5`.
>
> Example: `n = 5` and the requests 2, 2, 2, 5, 5 give 2, 3, 4, 5, 0.

**Plan.**
1. **Array** `next` with `next[x] = x` for `x = 1..n + 1`. The seat `n + 1` is a sentinel meaning "none".
2. **Request** `p`: `s = find(p)`. If `s = n + 1` print 0. Otherwise print `s` and set `next[s] = s + 1`.

{{code: DS-06/seats.teach.cpp region=solve}}

A seat that is taken points at its right neighbour, so a find from any taken seat slides over the whole block of taken seats to the first free one. Compression makes the next slide one step.

The program was compared with a plain one that scans seat by seat for a free one. The random inputs have up to 8 seats and up to 13 requests. The hand-made inputs include one seat with one request, one seat with three requests (the answers are 1, 0, 0), three seats with the requests 3, 3, 3, 1, 2, four requests that all ask for seat 1, a row where requests come from the right end first, a row with no request, and six requests for seat 2 in a row of 6.

**Cost.** `O((n + q) log n)`.

**Contest version.**

{{code: DS-06/seats.contest.cpp region=snippet}}

### Example problem E2: the last coat of paint

> **Problem.** A fence has `n` cells numbered 1 to `n`, all unpainted. A painter applies `q` coats in order: coat `i` paints every cell from `l_i` to `r_i` with colour `c_i`, covering any earlier colour. Print the final colour of every cell, or 0 for a cell that was never painted.
>
> Limits: `1 ≤ n, q ≤ 2 * 10^5`, `1 ≤ c ≤ 10^9`.
>
> Example: `n = 6` and the coats (1, 4, colour 1), (3, 6, colour 2), (2, 3, colour 3) give `1 3 3 2 2 2`.

**Plan.** Painting in order would repaint the same cells many times. Work backwards instead: the last coat decides its cells for good.
1. **Same** `next` **array** as before: `next[x]` is the first cell at or after `x` that has no final colour yet.
2. **For coats from the last to the first:** start at `x = find(l)`. While `x ≤ r`, give cell `x` the colour, set `next[x] = x + 1`, and continue with `x = find(x)`.
3. **Print** the colours.

{{code: DS-06/coats.teach.cpp region=solve}}

Each cell receives its colour exactly once, at the moment the latest coat that covers it is processed. A coat that covers only decided cells costs one `find`, however long the interval is.

The program was compared with a plain one that paints every cell of every coat in order. The random inputs have up to 9 cells and up to 7 coats with colours 1 to 5. The hand-made inputs include one cell and no coat, one cell and one coat, two coats over the same whole fence, three overlapping coats, three coats on one cell (the last colour wins), a long coat covered by two shorter ones, and two coats that paint the same colour on the two ends.

**Cost.** `O((n + q) log n)`.

**Contest version.**

{{code: DS-06/coats.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the index cards stop helping
> The cards explain the climb and the shortcut. They leave out some points.
>
> | The picture says | What to remember |
> |---|---|
> | the clerk rewrites the cards on the path | only the items on the path change. Items hanging off the path are not touched and keep their longer routes |
> | a card says who the manager is | the array holds numbers, so the items must be numbered; use a map or sorted order for names |
> | a department can be split again | a union-find only joins. It has no operation to remove an item from a set |
> | after compression, everyone is one step away | only the items that were on the path. Other items may still be far from the root |
> | finding costs one step after the first time | one step for that item, but a different item in the same tree may still need a long climb |
> | the head of a department is fixed | the representative can change after every `unite`, so never store it for later |

### Mistakes and misconceptions

> [!watch] Forgetting to find the roots before uniting
> `parent[a] = b` is wrong unless `a` and `b` are roots. If `a` is deep in a tree, you cut `a` off its old tree and attach it to `b`, taking its old children along and leaving the rest of its old set behind. Always write `parent[find(a)] = find(b)`.

> [!watch] Storing the representative
> After `unite`, the root of a set may change. Comparing `find(a) == find(b)` at query time is always right. A root saved earlier may be out of date.

> [!watch] A recursive `find` on a tall tree
> A chain of `10^6` items makes the recursion a million levels deep and may overflow the stack. Use path halving, or make sure the trees stay shallow with union by size.

> [!watch] Initialising the array to zero
> The array must start as `parent[x] = x`. Starting from zeros makes every item point at item 0 and the program loops or merges everything.

> [!watch] Off-by-one in the sentinel
> In "next free" problems the last cell needs a successor. If the array has only `n` entries, `next[n] = n + 1` reads outside it. Size the array `n + 2` and treat `n + 1` as "none".

> [!watch] Using the wrong order in the backward pass
> In the paint problem the last coat wins, so the passes must go from the last coat to the first. Going forwards would give the first coat the final say.

> [!watch] Counting the groups by counting managers wrongly
> You count how many **different** values stand in `parent`. For the chain 1 ← 2 ← 3 the values are 1, 1 and 2, so you get two groups instead of one. Only an item with `parent[x] == x` stands for a group. Or start with `n`, and subtract 1 for each successful union.

### Check yourself

**1. A chain.** Cities 1 to 4 have `parent = [2, 3, 4, 4]`. What is `parent` after `find(1)` with full compression?

<details class="answer">
<summary>Show answer</summary>

`[4, 4, 4, 4]`. The call climbs 1 → 2 → 3 → 4, and on the way back every city on the path (1, 2 and 3) is set to point at 4.

</details>

**2. Halving.** The same chain, but with path halving. What is `parent` after `find(1)`?

<details class="answer">
<summary>Show answer</summary>

`[3, 3, 4, 4]`. City 1 points at its grandparent 3 and `x` becomes 3. City 3 points at its grandparent, which is 4 (city 3's parent is 4, whose parent is 4), so `parent[3] = 4`. City 2 is never visited, so it keeps `parent[2] = 3`. The result is `[3, 3, 4, 4]`.

</details>

**3. Same set?** After `unite(1, 2)` and `unite(3, 4)`, are 1 and 4 in the same set? What if `unite(2, 3)` follows?

<details class="answer">
<summary>Show answer</summary>

Not at first: the sets are `{1, 2}` and `{3, 4}`, so the roots differ. After `unite(2, 3)` the roots of the two sets are joined, so `find(1) == find(4)` and they are in the same set.

</details>

**4. Seats.** Three seats are free. Requests 2, 3, 2, 2 arrive. What is given?

<details class="answer">
<summary>Show answer</summary>

2, 3, 0, 0. The first request takes seat 2. The second takes seat 3. The third finds that seats 2 and 3 are taken and the next free seat is the sentinel, so the guest leaves. The fourth does the same.

</details>

**5. Cost.** A chain of `n = 10^5` items is queried with `find(1)` a hundred thousand times with no compression. About how many links are followed?

<details class="answer">
<summary>Show answer</summary>

About `10^5 * 10^5 = 10^10`, far too slow. With compression the first call costs `10^5` and every later call one link, about `2 * 10^5` in all.

</details>

**6. Spot the bug.** A student writes `void unite(int a, int b) { parent[a] = b; }`. What is wrong?

<details class="answer">
<summary>Show answer</summary>

`a` and `b` may not be roots. If `a` is inside a tree, the assignment moves `a` alone to the new parent and cuts it off from its own root. The rest of its old set stays behind, and the sets are wrong. The correct line is `parent[find(a)] = find(b)`.

</details>

### Variants and extensions

- **Union by size or rank.** The next section joins the smaller tree under the larger, which keeps trees shallow even without compression ([[DS-06.02]]).
- **Next free with deletion of a range.** The paint problem generalises to "assign each cell once" jobs: every cell is processed once and skipped afterwards.
- **Previous free cell.** Point to `x - 1` instead of `x + 1` to find the first free cell at or before `x`.
- **Compressing without recursion.** Two loops: the first finds the root, the second walks the path again and sets every parent to the root. It avoids deep recursion and compresses fully.
- **Kruskal's algorithm.** The union-find is the engine of the minimum spanning tree algorithm that scans edges by weight ([[GR-05]]).
- **Connected components by traversal.** For a fixed graph, a DFS or BFS finds components too ([[GR-02]]). The union-find wins when edges arrive over time.

### What to practise next

- Go on to [[DS-06.02]] to keep trees shallow by joining them well.
- Write `find` in both styles and run them on a chain of `10^6` to see the stack difference.
- Solve the "next free" pattern in a new setting: a list of tasks, each wanting the earliest free day on or after a given day.

### Quick recap

- A union-find stores sets as trees in one array: `parent[x] == x` marks a root, and the root names the set.
- `find` climbs to the root; `unite` hangs one root under the other, always via `find`.
- Path compression points every item on the climbed path straight at the root; path halving does it iteratively.
- Compression changes shapes, never sets, and makes repeated finds cheap.
- The "next free" pattern links a used cell to its neighbour, and `find` jumps over every used cell at once.
- The next step is to join the trees by size ([[DS-06.02]]).
