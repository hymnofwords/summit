## The 60-second version

**Dynamic trees and connectivity** are about answers that must survive change. Edges appear and vanish, and recomputing from scratch is too slow. Five ideas cover the contest cases.

1. **Splay tree.** A search tree with no balance data. Splay what you touch, parent first when the line is straight ([[DS-18.01]]).
2. **Link-cut tree.** A changing forest with path questions. Each preferred path is a splay tree ([[DS-18.02]]).
3. **Euler tour tree.** A changing forest with whole-tree totals. Each tree is a sequence ([[DS-18.03]]).
4. **Edges with known lifetimes.** Keep the spanning forest that lives longest ([[DS-18.04]]).
5. **Cheapest forest under change.** Swap out the dearest edge of a new loop; offline, shrink the graph ([[DS-18.05]]).

### One-minute example

Cables arrive with costs. So far the cheapest forest joins four buildings for 20, using costs 7, 4 and 9. A cable of cost 5 arrives between two ends already connected. Walk the path between those ends. Its dearest cable costs 9. Drop it and take the new one: the total is 16. No other cable needed a second look. A link-cut tree does that walk in logarithmic time.

### What ties these together

Every method keeps a small structure that is **just enough** to answer, and repairs it locally. Splaying repairs a tree along the path you used. `access` repairs the chains. A spanning forest remembers only the edges that could still matter. When you meet a new dynamic problem, ask what you can forget safely, and prove it. That proof is usually one sentence about a cycle or a lifetime.

Read the limits too. With 10^5 vertices and 10^5 operations, one linear walk per operation is 10^10 steps. A logarithm per operation is a few million. The constants in this article are large, so use a simpler tool whenever the tree is fixed or all operations are known.

## Use this when

- Edges of a **forest** are added and removed, and you ask about a **path**.
- Edges of a forest change and you ask about the **whole tree** or one side of an edge.
- Edges of any graph have **known closing times**, and you ask about connectivity at once.
- Edges arrive one by one and you must report the **cheapest spanning forest** or a bottleneck.
- Weights change and all changes are known in advance.
- You need an ordered set or a sequence that also supports splaying moves.

Choose something else when the tree never changes: heavy-light decomposition is faster and easier. Choose plain union-find when edges are only added. Choose the segment tree over time of [[DS-14.03]] when everything is known ahead and you only ask about groups.

### Recognition clues

| Statement says | Move | Lesson |
|---|---|---|
| "cut and join", "on the path between" | link-cut tree | [[DS-18.02]] |
| "cut and join", "everything connected to u" | Euler tour tree | [[DS-18.03]] |
| "temporary edge for d minutes" | longest-living forest | [[DS-18.04]] |
| "add and remove, all given at once" | segment tree over time, or the forest method | [[DS-18.04]] |
| "after each new road, the total cost" | path maximum and swap | [[DS-18.05]] |
| "after each price change, the MST weight" | offline contraction and reduction | [[DS-18.05]] |
| "k-th smallest, sum of smallest, with removal" | splay tree, or the policy tree | [[DS-18.01]] |

### Map of the article

| Lesson | What you get |
|---|---|
| [[DS-18.01]] | The three splay cases, the access lemma, an ordered bag |
| [[DS-18.02]] | access, make_root, link, cut and path maximum |
| [[DS-18.03]] | Tours as sequences, component sums, a comparison |
| [[DS-18.04]] | Death times, the forest that lives longest, its proof |
| [[DS-18.05]] | Arriving edges, then offline weight changes |

Read .01 before .02 and .03. Read .02 before .04 and .05.

## When you're stuck on a problem like this

1. **Ask what changes.** Only additions often means union-find or one swap per edge.
2. **Ask what is known ahead.** The whole list, each lifetime, or nothing.
3. **Ask path or tree.** That choice picks link-cut or Euler tour.
4. **Ask if it stays a forest.** If loops can appear, decide which edge of a loop may be forgotten.
5. **Put edge values on extra nodes.** Then path tools work on edges.
6. **Write the slow program first.** A search over neighbour sets is short and catches nearly every pointer bug.
7. **Test the nasty shapes:** a long chain, a star, loops, repeated edges, a removal of something absent.
8. **Print the tree.** For a splay bug, check after each operation that every child points back to its parent.

## Cheat card

| You want | You write |
|---|---|
| Splay | zig at the root; zig-zig: rotate p then x; zig-zag: x twice |
| After any walk | splay the deepest node visited |
| Pull order | old parent first, then x |
| Top of a splay tree | no parent, or the parent does not list you |
| Splay in a link-cut tree | push flags from the top down, then rotate |
| access | splay y; right child = previous path; climb |
| make_root | access, then flip |
| path u..v | make_root u, check find_root v, access v |
| cut u..v | make_root u, access v; u is v's left child with no right child |
| Edge value | a new node linked to both ends; vertices hold the minimum |
| Euler tour link | rotate both tours, glue with two arcs |
| Euler tour cut | rotate to one arc; what lies before the other is one tree |
| Longest-living forest | keep maximum spanning forest by death time |
| Incremental MST | replace the path maximum if it is dearer |
| Offline MST | contract with moving edges free; delete with them absent |

**Costs.** All link-cut, Euler tour and splay operations are O(log n) amortised. One call can be O(n).

**The three most common bugs.** Pushing flags too late. Cutting without the neighbour test. Linking two vertices that are already connected.

**Snippets.** `SplaySet`, `LinkCut`, `EulerForest`, `offline_connectivity`, `GrowingForest`, `OfflineMst`.

### Practice assignment · Five problems

Five original tasks cover the lessons. Task 01 is open. Solve the others with the lesson closed, then compare. Each has starter files and a local checker in the practice folder. Run `node check.mjs 01` there.

#### 01 · The cheapest stalls

A market keeps the prices of its open stalls. `1 x` opens a stall with price `x`. `2 x` closes one stall with price `x`, or does nothing if there is none. `3 k` asks for the total of the `k` cheapest open stalls, or `-1` if fewer than `k` are open. Input `q`, then the lines. `q ≤ 100,000`, `1 ≤ x ≤ 10^9`, `0 ≤ k ≤ 100,000`.

```input
7
1 40
1 15
1 40
3 2
2 15
3 2
3 3
```

```output
55
80
-1
```

The stalls 15 and 40 are the two cheapest of the first three, giving 55. After 15 closes they are 40 and 40, giving 80. Only two stalls are open, so asking for three gives -1.

<details class="answer">
<summary>Hint</summary>

Keep a sum in every node and walk down, taking whole left subtrees. See [[DS-18.01]].

</details>

<details>
<summary>02 · Tallest toll on the line</summary>

Stations are joined by track that never forms a loop. `1 u v` lays track (ignored if `u` and `v` are already connected). `2 u v` removes the track joining them directly (ignored if none). `3 u x` sets the toll of `u`. `4 u v` asks for the largest toll on the route, ends included, or `-1`. Input `n q`, the tolls, the lines. `n, q ≤ 100,000`, `0 ≤ x ≤ 10^9`.

```input
4 9
5 9 2 7
1 1 2
1 2 3
1 3 4
4 1 4
2 3 2
4 1 4
4 3 4
3 4 1
4 3 4
```

```output
9
-1
7
2
```

The route 1 to 4 first passes tolls 5, 9, 2, 7, so the answer is 9. Removing 3-2 separates them. The route 3 to 4 has tolls 2 and 7. After station 4 drops to 1 it is 2.

<details class="answer">
<summary>Hint</summary>

Update a value only after `access`. See [[DS-18.02]].

</details>
</details>

<details>
<summary>03 · Water districts</summary>

Wells are joined by pipes that never form a loop. `1 u v` lays a pipe (ignored if already connected). `2 u v` removes a direct pipe (ignored if none). `3 u x` pours `x` litres into well `u`. `4 u` asks for the water in all wells connected to `u`. Input `n q`, the amounts, the lines. `n, q ≤ 100,000`, amounts and `x` from 0 to 1,000, and no well exceeds 10^9.

```input
3 8
10 20 30
1 1 2
1 2 3
4 1
2 2 1
4 1
3 1 5
4 1
4 3
```

```output
60
10
15
50
```

At first all three wells are joined and hold 60. Lifting the pipe 2-1 leaves well 1 with 10. Pouring 5 gives 15, while wells 2 and 3 hold 50.

<details class="answer">
<summary>Hint</summary>

Keep each tree as a tour with sums. Use 64-bit totals. See [[DS-18.03]].

</details>
</details>

<details>
<summary>04 · Rented bridges</summary>

There are `n` islands and no bridges. At minute `i` (from 1) a bridge between `a` and `b` is rented for `d` minutes, so it is open during minutes `i` to `i+d-1`. After each rental print the number of groups. Input `n q`, then `q` lines `a b d`. `n, q, d ≤ 100,000`. `a` may equal `b`, and bridges may repeat. Answer each minute before reading the next.

```input
3 6
1 2 3
2 3 4
1 3 5
1 1 1
3 3 1
2 2 9
```

```output
2
1
1
1
1
2
```

The first rental leaves 2 groups and the second leaves 1. Bridge 1-2 closes at minute 4, but 2-3 and 1-3 still join everyone. At minute 6 the only useful bridge left is 1-3, so there are 2 groups.

<details class="answer">
<summary>Hint</summary>

Keep the forest that lives longest. Close expiring forest bridges before adding the new one. See [[DS-18.04]].

</details>
</details>

<details>
<summary>05 · Cables on offer</summary>

Buildings 1 to `n` have no cables. `1 u v w` offers a cable of cost `w`; print the total cost of the cheapest set of offered cables that connects all it can. `2 u v` asks for the smallest possible dearest cable on a route from `u` to `v`: `-1` if there is no route, 0 if `u = v`. Input `n q`, then the lines. `n, q ≤ 100,000`, `1 ≤ w ≤ 10^9`.

```input
4 7
2 1 4
1 1 2 7
1 2 4 8
2 1 4
1 1 4 3
2 1 4
2 2 2
```

```output
-1
7
15
8
10
3
0
```

The first question has no route. The offers 7 and 8 give a total of 15 and a bottleneck of 8. The offer of 3 replaces the 8, so the total is 10 and the dearest cable from 1 to 4 costs 3.

<details class="answer">
<summary>Hint</summary>

Put each cable on its own node and swap out the path maximum. Totals need 64 bits. See [[DS-18.05]].

</details>
</details>

### Where to return if you get stuck

| If this went wrong | Go back to |
|---|---|
| Sizes or sums are off after removals | [[DS-18.01]] |
| A path answer is stale or a route is lost | [[DS-18.02]] |
| A district total is wrong after lifting a pipe | [[DS-18.03]] |
| The group count drifts after a closing | [[DS-18.04]] |
| The total does not fall after a cheap cable | [[DS-18.05]] |

### Book shelf

| Book | Where | What to read |
|---|---|---|
| Guide to CP | [[book:GCP:302\|§15.6.4 (p. 294)]] | Dynamic connectivity with a timeline and undo |

No book in the shelf covers splay trees, link-cut trees or Euler tour trees. These lessons are marked **no book source**.
