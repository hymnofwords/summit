---
id: DS-19.05
title: "HLD with segment trees, and mergeable heaps"
level: L8
hard: true
prereqs: [DS-19.04, TR-07]
cues: ["HLD with segment trees", "mergeable heaps (leftist, skew, pairing)", "non-commutative path query", "leftist heap", "skew heap", "pairing heap", "meld two priority queues", "add to every element of a heap"]
---

> [!story] The border post
> A road network forms a tree. Every village checks a parcel, changing its code by `x → a·x + b`. Villages change their rule now and then. Couriers ask what a code becomes on the way from village `u` to village `v`.
>
> Across town, a second office keeps one queue of jobs per village. When a village closes, its queue joins the neighbour's. The office must always know the cheapest job.

Both problems are about **combining**. The first combines rules along a path, and order matters. The second combines two priority queues, and a binary heap cannot do it cheaply.

### Part one: a path on a fixed tree

Heavy-light decomposition ([[TR-07.03]], [[TR-07.04]]) cuts any path into `O(log n)` pieces, each a contiguous run of positions. With sums or maxima, you add up the pieces in any order. With booths you cannot.

### The picture: two one-way timetables

> [!picture] Up line and down line
> A railway publishes one timetable for going up the valley and another for coming down. Each is read in its own direction. A trip with a climb and a descent uses the first for the climb and the second for the descent.
>
> | On the railway | In the tree |
> |---|---|
> | the up timetable | `up`: the booths stored from high position to low |
> | the down timetable | `down`: the booths stored from low to high |
> | climbing from `u` | pieces on `u`'s side, read with `up` |
> | descending to `v` | pieces on `v`'s side, read with `down` |
> | the summit | the last common piece |

**Where the picture breaks.** A real trip meets one summit. The path here can change chains many times, and each change adds a piece on one side.

![The climb from u uses one table and the descent to v uses the other.](img/05.svg)

Positions grow along a chain from top to bottom. Climbing from `u` travels towards smaller positions, so you read the booths in reverse. Store a second copy mirrored, and reading in reverse becomes reading forwards.

{{code: DS-19/hld.hpp region=path}}

The `u` side builds forwards: `from_u = then(from_u, piece)`. The `v` side is collected from the far end, so each new piece goes **in front**: `to_v = then(piece, to_v)`. The last piece sits between them.

> [!pause] First sub-idea
> A path goes up through pieces P1 and P2, then down through pieces Q2 and Q1, where Q1 ends at `v`. Write the composition in order.
>
> <details class="answer">
> <summary>Down pieces in travel order</summary>
>
> P1, P2, the middle piece, Q2, Q1. The loop collects Q1 first, then puts Q2 before it.
>
> </details>

### Why it works

**Claim.** At the start of each loop, `from_u` covers the path from the original `u` up to, but not including, the current `u`. `to_v` covers the path from just below the current `v` down to the original `v`.

**Step.** The side whose chain head is deeper moves. Its piece joins the right end of `from_u` or the left end of `to_v`. Then that side jumps above the chain head.

**End.** Both current vertices are on one chain, so the middle is a single run. The higher vertex is its top. The travel direction is decided by which of `u` and `v` is deeper.

**Cost.** `O(log n)` chain changes, each one segment tree walk of `O(log n)`. So a question costs `O(log² n)`, and an update costs `O(log n)`. A link-cut tree answers in `O(log n)` amortised but has a larger constant.

### Part two: mergeable heaps

A binary heap in an array ([[DS-04.01]]) merges by rebuilding, which is `O(n)`. Merging many times that way is too slow. Three pointer-based heaps do it in logarithmic time.

> [!pause] Second sub-idea
> A piece is read while climbing. Do you take it from `up` or `down`?
>
> <details class="answer">
> <summary>Climbing runs backwards</summary>
>
> From `up`, the mirrored copy, because climbing goes from a high position to a low one.
>
> </details>

### A second picture: two tournament ladders

> [!picture] Two champions meet
> Two knockout brackets meet. Only the two champions play. The winner stays on top, and the loser hangs under the winner.
>
> | At the tournament | In the heap |
> |---|---|
> | champion | the root with the smallest key |
> | match | one comparison |
> | the loser's whole bracket | a subtree under the winner |
> | the winner's other fans | the existing children |

**Where the picture breaks.** Where you hang the loser decides how long later merges take. The three heaps differ only there.

### Leftist heap

A **null path length** (`npl`) of a node is the number of nodes on the shortest way down to a missing child. An empty tree has 0. A **leftist heap** keeps `npl(left) ≥ npl(right)` at every node. So the right path is the short one.

**Fact.** A node with `npl = k` has at least `2^k − 1` nodes below and including itself. Proof by induction: both children have `npl ≥ k − 1`, so the size is at least `1 + 2(2^(k−1) − 1)`. So the right path of an `n`-node heap has at most `log₂(n + 1)` nodes.

Merge walks only down right paths. It takes the smaller root, merges its right child with the other heap, then swaps children if needed. The cost is `O(log n)` worst case.

{{code: DS-19/leftist.hpp region=merge}}

A **pop** merges the two children of the root. A **shift** adds `d` to the root and remembers `add` for the children. `push` hands it down, as in [[DS-09.01]]. A shift keeps the heap order, because all keys in the heap move together.

{{trace: DS-19/05.trace.md}}

### Skew heap

A **skew heap** drops `npl`. After each merge step it **always** swaps the children. No field, no test. Any single merge can be long, but the total over many merges is `O(log n)` per merge amortised.

**Why.** Call a node **heavy** if its right subtree holds more than half its nodes. Call the number of heavy nodes the potential. A walk down right paths passes through at most `O(log n)` light nodes, because size halves at each. Each heavy node it passes becomes light after the swap. So heavy visits pay for themselves. Light visits can create at most `O(log n)` new heavy nodes.

Falling pushes build a chain 100,000 nodes long on the left in both heaps. That is fine, since both merge only down the right side. My skew code is a loop, because one merge could otherwise recurse very deeply.

{{code: DS-19/skew.hpp region=merge}}

### Pairing heap

A **pairing heap** keeps a list of children. Merging is one comparison: the loser becomes the first child of the winner. Insert and merge are `O(1)`.

The pop does the work. Merge the children in pairs from left to right. Then merge the results from right to left.

{{code: DS-19/pairing.hpp region=merge}}

{{code: DS-19/pairing.hpp region=pop}}

Pop costs `O(log n)` amortised. After 100,000 rising pushes, my root had 99,999 children; one pop left the new root with 49,999. The known analysis of pop and of decrease-key is involved. I state them and do not prove them.

### Which heap?

| Need | Choose |
|---|---|
| worst-case merge | leftist |
| shortest code | skew |
| many cheap inserts and merges | pairing |
| no merge at all | `std::priority_queue` |

### Example problem E1: closing villages

**Statement.** There are 10^5 job queues. Jobs arrive with a cost. A village can close: its queue joins another. Inflation adds `d` to every cost in one queue. Report and remove the cheapest job.

**First thought.** A `multiset` per village, moving the smaller into the larger. Inflation breaks it, since adding to all keys costs `O(size)`.

**Key observation.** A heap of pointers can merge in logarithms and carry one add tag at its root.

**Solution.** One `Leftist` pool, one root index per village. Merge sets the other root to 0.

**Check on a tiny case.** Jobs 5 and 1 in one queue. Add 10. Remove the cheapest, which is 11. The next is 15.

### A second example: a road with one segment

A path tree with two villages: booths `2x` and `x+7`. From village 1 to village 0, sending 5 goes `5 + 7 = 12`, then `24`.

### A third example: tree with merging queues

On a rooted tree, give each vertex the heap of its subtree, merging the children's heaps upwards. Each merge is `O(log n)`, so the whole pass is `O(n log n)`. Compare the set-merging of [[DS-17.05]].

### Where the picture breaks

- **Heap order says nothing about search.** You cannot find an arbitrary key in a mergeable heap.
- **Merged heaps are gone.** The old roots no longer exist. Keep a list of roots, and zero the used one.
- **Path pieces are directed.** A commutative shortcut silently works on sums and fails here.

### Mistakes and misconceptions

> [!watch] Putting the descending pieces after
> On a tree where `v` is two chains down, `to_v = then(to_v, piece)` reverses the order. In one run the answer 389 became 393.

> [!watch] Reading the climb with the downward table
> The climb from `u` must use `up`. Swapping it gave 49 for an answer of 34.

> [!watch] Comparing vertex depth, not chain head depth
> Three villages in a star: moving the deeper vertex rather than the deeper chain can jump past the meeting point. The program crashed.

> [!watch] Always reading the last piece downwards
> Booths `2x`, `x+7`, path from 1 to 0, value 5. The answer is 24, and forcing `down` gives 17.

> [!watch] Popping without push
> Push 1 and 5, add 10, pop, look. The answers are 11 and 15. Without push the second reads 5.

> [!watch] Merging without push
> Push 5, add 10, push 20, pop twice. The answers are 15 and 20. Without the push the new job sits under an old debt and reads 30.

> [!watch] Merging a heap with itself
> One queue with a job of 5, asked to merge into itself. The answer is 5. Zeroing its root afterwards loses it and prints -1.

### Check yourself

**1. Predict.** The leftist heap has `npl` 3 at the root. What is the fewest nodes it can hold?

<details class="answer">
<summary>Full levels</summary>

`2^3 − 1 = 7`. The first three levels must be completely full.

</details>

**2. True or false, with a reason.** A skew heap merge is `O(log n)` in the worst case.

<details class="answer">
<summary>Only amortised</summary>

False. A single merge can walk a long right path. Only the average over many operations is logarithmic.

</details>

**3. Compute.** A pairing heap has children A, B, C, D, E in that order. Which pairs does pop merge first?

<details class="answer">
<summary>Left to right</summary>

(A, B), (C, D), and E alone. Then E joins (C, D), then (A, B) joins that result.

</details>

**4. Find the bug.** A dropped-odd version only merges full pairs.

<details class="answer">
<summary>The odd child is lost</summary>

E vanishes from the heap. Keep it as its own group.

</details>

**5. What changes if** the question is the largest job?

<details class="answer">
<summary>Flip the comparison</summary>

Swap the test so the larger root wins. The add tag is unchanged.

</details>

**6. Which technique?** A static tree, path sums, no order involved.

<details class="answer">
<summary>Simpler</summary>

Prefix sums to the root and the lowest common ancestor. No heavy-light needed.

</details>

**7. Explain it back.** Why does the mirrored copy make upward reads easy?

<details class="answer">
<summary>Order reverses</summary>

Position `p` moves to `n − 1 − p`, so a downward run becomes an upward run in the mirror, read left to right.

</details>

### Change one thing

Let the queries read **edge** rules instead of village rules. Put each edge on its lower vertex, and skip the top vertex of the last piece. That single change affects only the middle run.

### Variants and extensions

- **Lazy updates on paths.** To assign a rule to a whole path, both tables need tags. See [[DS-19.01]].
- **Delete an arbitrary key.** A lazy second heap of removed keys handles it, while keys stay ordinary.
- **Persistent heaps.** A leftist merge copies its right path, so old heaps survive. A skew heap under persistence loses its amortised bound, as [[DS-19.02]] warns.

### Book shelf for this lesson

No book in the Learn shelf covers leftist, skew or pairing heaps. The proofs above are written here and the code is checked against a plain list. Treat the pairing bounds as standard results not proved here.
