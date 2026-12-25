---
id: TR-03.07
title: "LCA by Euler tour plus sparse table (O(1))"
level: L5
hard: false
prereqs: [TR-03.03, DS-07]
cues: ["O(1) LCA", "Euler tour", "range minimum query", "RMQ reduction", "many LCA queries", "sparse table on depths", "up to 10^7 queries"]
---

> [!story] The walking tour
> A guide walks a museum shaped like a tree of rooms: into a room, into each side room, and back out again. Every time the guide enters or returns to a room, its name is written in a logbook.
>
> Between the first mention of two rooms, the guide must pass through their closest shared corridor, and it is the room nearest the entrance in that stretch of the log. So the hardest question about the tree becomes "smallest depth in a range".

With a million queries, `O(log n)` per LCA can still be slow. Turning the tree into an array lets a sparse table answer each query with two lookups.

### The picture: the logbook

> [!picture] The shallowest entry between two mentions
> The log lists rooms in the order visited, with the depth of each. Between your first mention and your friend's first mention, the shallowest room is the one where your paths parted.
>
> | In the museum | In the arrays |
> |---|---|
> | walking in and back out | a depth-first walk |
> | each mention | an entry `(depth, node)` |
> | your first mention | `first[a]` |
> | the stretch between mentions | a range of the log |
> | the shallowest room there | the LCA |

![The walk drawn as a depth graph; the highest point between the first visits of 5 and 8 is node 1.](img/euler.svg)

### The idea in plain words

**The walk from** `a` **to** `b` **goes up to their fork and no higher.** It must pass through the LCA, and it cannot rise above it, because to reach `b` it stays inside the LCA's subtree. So the minimum depth in the range is the LCA's depth, and the node with that depth is the LCA.

### A tiny example by hand

> [!pause] Before the table: predict
> How long is the log for eight nodes? Which position first names node 8?

{{trace: TR-03/euler.trace.md}}

The log has `2n - 1 = 15` entries. Between positions 4 and 10 the smallest depth is `0`, at node 1, so `LCA(5, 8) = 1`.

Why does the smallest depth give the answer? Between the first visit to 5 and the first visit to 8, the walk has to leave the branch of 5 and enter the branch of 8. It can only do that at the vertex where the two branches meet. It stays inside the subtree of that vertex all the time, so nothing higher appears in between.

The log has 15 entries because the tree has 7 edges. Each is used twice, once down and once up, and the start adds one more entry.

### The precise version

**Build.**
1. Do a depth-first walk from the root. Write `(depth[v], v)` when entering `v`, and again after returning from each child.
2. Record `first[v]`, the first position of `v`.
3. Build a sparse table of range minima over the log.

**Query.** `l = first[a]`, `r = first[b]`, swapped so `l <= r`. The answer is the node of the minimum pair on `[l, r]`.

**Range minimum by two blocks.** With `j = floor(log2(r - l + 1))`, the answer is `min(sp[j][l], sp[j][r - 2^j + 1])`.

{{code: TR-03/euler.teach.cpp region=solve}}

Rules to remember:

1. **The log has** `2n - 1` **entries,** so size the table for that.
2. **Record the node after each child returns,** not only on entry.
3. **Compare pairs** `(depth, node)`**,** so the minimum carries its node.
4. **The two blocks may overlap,** which is fine for minimum.

### Why it works

**In one breath.** The segment between two first visits contains the LCA and nothing above it.

**Proof.** Let `c = lca(a, b)`. The walk visits the whole subtree of `c` as one contiguous stretch, and `a`, `b` are inside it, so the range `[first[a], first[b]]` lies in that stretch, where no node is above `c`. If `c` is `a`, the range starts at an entry of `c`. Otherwise `a` and `b` lie in different child subtrees of `c` (or one is `c` itself), and leaving one child subtree for another forces a return through `c`, which writes `c` in the log. Either way the minimum depth in the range is `depth[c]`, and only `c` has that depth inside its subtree.

**Check on the tiny example.** The range 4 to 10 includes position 6, node 1 at depth 0. ✓

### What it costs

Walk `O(n)`, table `O(n log n)`, query `O(1)`. The memory is about `2n log(2n)` pairs, twice the lifting table.

| | lifting | Euler with sparse table |
|:---|:---|:---|
| build | `O(n log n)` | `O(n log n)` |
| query | `O(log n)` | `O(1)` |
| memory | `n log n` | `2n log n` |
| extra powers | k-th ancestor, path aggregates | LCA only |

### Example problem E1: the guide

> **Problem.** Answer `q` LCA queries on a tree rooted at 1.
>
> Limits: `1 ≤ n ≤ 10^5`, `q ≤ 10^6`.
>
> Example: on the star with centre 1, `LCA(2, 3) = 1`.

**Plan.** Walk once, build the table, answer in constant time.

**Testing.** The program was compared with parent walking on random shapes, including chains, which make the log go far down and back up.

**Contest version,** the same structure with a read loop:

{{code: TR-03/euler.contest.cpp region=snippet}}

**No recursion.** The walk keeps its own stack and a "next neighbour" index per node. A recursive walk is shorter, but a chain of `10^5` nodes can overflow the call stack on some judges.

### A shorter log

Listing only the parent of each new node in DFS order gives an array of length `n` instead of `2n`: for `tin[a] < tin[b]`, the LCA is the node of smallest depth among the parents of nodes in positions `tin[a]+1 .. tin[b]`. It halves the memory and is popular in contest code. The idea is the same: the range between two nodes contains a child of the LCA on the way to `b`.

**Encoding.** Depth and node can be packed into one integer `depth * 2^20 + node`, which makes the table a plain array of `long long` or `int`.

### Worked example: one query, step by step

The log of the tiny tree, with positions from 0:

| position | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 | 14 |
|:---|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| node | 1 | 2 | 4 | 2 | 5 | 2 | 1 | 3 | 6 | 7 | 8 | 7 | 6 | 3 | 1 |
| depth | 0 | 1 | 2 | 1 | 2 | 1 | 0 | 1 | 2 | 3 | 4 | 3 | 2 | 1 | 0 |

`LCA(5, 8)`: first positions 4 and 10. The range has 7 entries, so the block length is 4, `j = 2`.

- Block from 4 to 7: nodes `5, 2, 1, 3`, the shallowest is 1.
- Block from 7 to 10: nodes `3, 6, 7, 8`, the shallowest is 3.

The shallower of the two is 1. ✓ The blocks overlap at position 7. For a minimum that does no harm.

`LCA(6, 8)`: positions 8 and 10, three entries, blocks of 2: `6, 7` and `7, 8`. The answer is 6. Node 6 is an ancestor of 8, and no special case was needed.

### The way back: a range minimum as an LCA

The connection works in both directions. For an array, build the **Cartesian tree**: the smallest element becomes the root, and the parts to its left and right are treated in the same way.

Array `5, 2, 6, 1, 4`: root 1 at position 3. To its left stands `5, 2, 6` with root 2, whose children are 5 and 6. To its right stands 4.

The smallest value between positions 0 and 2 is `LCA(5, 6) = 2`. ✓ Between positions 2 and 4 it is `LCA(6, 4) = 1`. ✓

So "range minimum in a fixed array" and "LCA in a fixed tree" are the same problem in two costumes. If you have a good solution for one, you have one for the other. The tree is built with a stack in `O(n)` ([[DS-03]]).

### A detail that costs points

Compare by **depth**, not by node number. If nodes are numbered in DFS order, though, a smaller number also means "entered earlier". Then you can store the entry number of the parent and take the plain minimum of numbers, without pairs. That halves the memory and is usually the fastest version in practice. Test it against the simple climbing method on a hundred small random trees before you rely on it.

### Where the picture breaks

> [!picture] Where the logbook stops helping
> The log records a finished tour.
>
> | The picture says | What to remember |
> |---|---|
> | the tree is fixed | adding a leaf shifts the log; rebuild or use lifting |
> | only the fork is wanted | k-th ancestors need the lifting table |
> | constant time is always better | cache misses in a large table can make lifting competitive |
> | one tree | a forest needs a root per tree or a virtual root |

### Mistakes and misconceptions

> [!watch] Writing a node only when you enter it
> The log is then 1, 2, 4, 5, 3, 6, 7, 8. Between 4 and 5 it contains only these two, and the smallest depth belongs to 4. The right answer is 2. Write the parent again each time you **return** to it.

> [!watch] A table for `n` entries
> Eight nodes give a log of 15 entries: one for each entry and one for each return over 7 edges. A table for 8 is written past its end. Reserve `2n`, and compute the number of levels from `2n` too.

> [!watch] Not ordering the two positions
> For the query (8, 5) the first position is 10 and the second 4. The length `4 - 10 + 1` is negative, and `__lg` of it is undefined. Swap the positions if the first is larger. The LCA does not depend on the order.

> [!watch] Computing the logarithm in floating point
> For `2^50 - 1` the function `log2` returns exactly 50, because the difference is too small for a `double`. With `float` that happens much earlier. The block then sticks out of the range. `__lg(x)` counts binary digits and is exact.

> [!watch] Taking the smallest node number
> In the example 1 is the root, so the smallest number happens to work often. Rename the root to 9 and it fails. The range minimum must compare **depths**, and the table must remember which node has that depth.

> [!watch] Both blocks starting at `l`
> For the range 4 to 10 there are 7 entries, and the block length is 4. One block covers 4 to 7, the other must cover 7 to 10. It starts at `r - 2^j + 1`. Without this shift, the last three entries are never looked at.

> [!watch] Forgetting how much memory the table needs
> For 10^6 nodes the log has 2·10^6 entries and 21 levels. With 4 bytes each that is 168 MB, over many limits. Lifting needs about half. Another way uses a log with `n` entries only and stores the parent of each entered node.

### Check yourself

**1. Predict.** Log length for a single node?

<details class="answer">
<summary>2n - 1</summary>

`1`: the node is entered once, and there is nothing to return to.

</details>

**2. True or false.** Any occurrence of `a` and `b` works, not just the first.

<details class="answer">
<summary>Range between visits</summary>

True: any occurrence of each gives a range with the same minimum.

</details>

**3. Find the bug.** `j = __lg(r - l)`.

<details class="answer">
<summary>Length</summary>

The length is `r - l + 1`; with `r = l` the logarithm of zero is undefined.

</details>

**4. What changes if...** you want the maximum depth in the range?

<details class="answer">
<summary>Meaning</summary>

Then you get the deepest node that the walk visits in between. It lies below the LCA, so it tells you nothing about common ancestors.

</details>

**5. Compute by hand.** `LCA(4, 5)` from the log.

<details class="answer">
<summary>Positions 2 to 4</summary>

Node 2. The range from 4 to 5 has the depths `2, 1, 2`, and the 1 belongs to node 2.

</details>

**6. Explain it back.** Why can the walk not rise above the LCA between the two visits?

<details class="answer">
<summary>Contiguity</summary>

The walk leaves a subtree only when it is completely finished. Both nodes lie inside the subtree of the LCA, so between them the walk stays in it.

</details>

### Worked example: writing the log yourself

Take the star with centre 1 and leaves 2, 3, 4. The walk writes `1, 2, 1, 3, 1, 4, 1`, seven entries for four nodes, with depths `0, 1, 0, 1, 0, 1, 0`. First positions are `1:0, 2:1, 3:3, 4:5`.

For `LCA(2, 4)` the range is positions 1 to 5: depths `1, 0, 1, 0, 1`. The minimum is `0`, node 1. Two positions hold it, and either names the same node, because a depth on this range is held by one node only.

### Why the sparse table answers in one step

A range of length `len` is covered by two blocks of length `2^j`, where `2^j <= len < 2^(j+1)`: one starting at `l` and one ending at `r`. Together they cover the range, possibly twice in the middle. Taking a minimum twice changes nothing. For a range of length 7, `j = 2`, so blocks `[l, l+3]` and `[r-3, r]` share position `l+3`.

This is the same idea as in the range-query topic, and it is why the structure cannot answer sums this way: a sum would count the shared part twice.

### A linear-time refinement

Adjacent entries in the log differ in depth by exactly one. That special property allows a structure with linear build and constant query: cut the log into short blocks, precompute all possible up-down patterns of a block, and keep a sparse table only over block minima. It is rarely needed in contests, where the simple table is fast enough for `10^5` or `10^6` nodes.

### Memory estimate

For `n = 10^5` the log has `2 * 10^5` entries and 18 levels, `3.6 * 10^6` pairs of two integers, about 29 MB. Packing each pair into one integer halves that.

### Change one thing

Store only `first` and the depths, without node names, and answer distance queries. Predict: the range minimum gives the depth of the LCA, so `depth[a] + depth[b] - 2 * min` answers distances without ever naming the LCA.

### Variants and extensions

- **Linear preparation.** Neighbouring depths differ by exactly 1. Cut the tour into short blocks and store the answers for each of the few block shapes.
- **All questions known in advance.** Then one DFS with a DSU is enough ([[TR-03.08]]).
- **Virtual trees.** Entry times and LCAs of neighbours build the small tree of some chosen vertices ([[TR-09.01]]).
- **Subtree queries** use the same walk, see [[TR-04]].

### What to practise next

- Write the log for a tree of five nodes.
- Code the packed-integer version.
- Continue with the offline method.

### Quick recap

- Log each visit and return: `2n - 1` entries.
- LCA is the shallowest node between first visits.
- Sparse table gives `O(1)`.
- Use lifting when you also need ancestors.
