---
id: DS-18.03
title: "Euler tour trees (overview)"
level: L7
hard: true
prereqs: [DS-18.01, TR-04.01]
cues: ["Euler tour tree", "dynamic subtree sum", "component sum with link and cut", "forest as a sequence", "size of the tree containing u"]
---

> [!story] The irrigation districts
> Wells are joined by pipes with no loops. Pipes are laid and lifted all season. The question is not about a route. It is: "how much water is there in everything connected to well 12?"

A link-cut tree is built around paths. It does not easily total everything hanging around a path. An **Euler tour tree** is built around whole trees. It writes each tree as a sequence and keeps the sequence in a balanced tree.

You have seen the tour of a fixed tree in [[TR-04.01]]: each subtree is one contiguous stretch. The new idea is to keep the tour editable. This lesson is an overview, with tested code and no book source.

### The picture: a walk around the fence

> [!picture] The inspector's loop
> An inspector walks the pipes, going down each one and later coming back. The walk is a closed loop, and it is written in a notebook.
>
> | On the walk | In the structure |
> |---|---|
> | standing at well v once | the **loop item** of v |
> | walking a pipe from a to b | the **arc item** a>b |
> | the whole closed walk | one sequence per tree |
> | starting the walk elsewhere | rotating the sequence |
> | the part between going down and coming back | the far side of that pipe |

**Where the picture breaks.** A real inspector revisits a well after every branch. Here each well is written once, so its water is counted once.

### A second picture: a necklace

> [!picture] Beads on a closed string
> The tour is a necklace. You may open it at any bead.
>
> | With the necklace | In the program |
> |---|---|
> | opening at another bead | `rotate_to_front` |
> | tying two necklaces with two new beads | `link` |
> | snipping at the two beads of one pipe | `cut` |
> | weighing a necklace | the sum at the top of the splay tree |

**Where the picture breaks.** A necklace has no first bead. The program stores a first item, chosen by the last operation.

### The idea in plain words

A tree with k vertices becomes k loop items and 2(k − 1) arc items in one sequence. The sequence lives in a splay tree ordered by **position**, as in the implicit treap of [[DS-15.02]]. Each node totals the values below it. To join two trees, start each tour at the chosen vertex and glue them with the two arcs of the new edge. To separate them, cut out what lies between those two arcs.

![A three-vertex tree and its tour of seven items; the two arcs of edge 1-2 enclose the item for vertex 2.](img/03.svg)

### A tiny example by hand

Five wells. Watch where the arcs of each edge sit.

> [!pause] Predict
> The tour is [1 1>2 2 2>1 1>3 3 3>1]. You cut the edge 1-2. Which items form the tree of vertex 2?
>
> <details class="answer">
> <summary>Between the two arcs</summary>
>
> Only the item 2. The arcs 1>2 and 2>1 are thrown away.
>
> </details>

{{trace: DS-18/03.trace.md}}

After `link(2, 4)` the tour starts at vertex 2, because `link` rotates it there first. The last row shows two separate tours.

#### The cut, item by item

Read the last two rows of the table. Before the cut the sequence starts at 2. To remove the edge 1-2, rotate it to start at the arc 1>2. Everything before the arc 2>1 is then the side of vertex 2.

| Stretch | Items | Fate |
|---|---|---|
| the first arc | 1>2 | freed |
| up to the second arc | 2>4 4 4>5 5 5>4 4>2 2 | the tree of vertex 2 |
| the second arc | 2>1 | freed |
| the rest | 1>3 3 3>1 1 | the tree of vertex 1 |

Rotation moved a block from the front to the back. That is why one tree now starts with an arc. Nothing in the method cares.

> [!pause] How many splits and joins does one `cut` use?
>
> <details class="answer">
> <summary>Count the pieces</summary>
>
> One rotation, which is a split and a join, then splits around the two arcs.
>
> </details>

### The precise version

```pseudo
link(u, v):                      # only if not already connected
    A = tour of u, rotated to start at u
    B = tour of v, rotated to start at v
    result = A, arc u>v, B, arc v>u

cut(u, v):                       # only if the edge exists
    rotate the tour to start at arc u>v
    now it reads: u>v, X, v>u, Y
    X is one tree and Y is the other; free both arcs
```

A map finds the two arc nodes of an edge. Freed arc nodes are reused.

{{code: DS-18/ett.hpp region=node}}

`pull` adds up three things: the number of items, the number of loop items and the sum. Arcs have value 0 and count as no vertex.

{{code: DS-18/ett.hpp region=sequence}}

{{code: DS-18/ett.hpp region=linkcut}}

`connected` splays u, then v. If they share a splay tree, v is now the top and u has been pushed under it, so u has a parent. If they do not, u is still a top.

{{code: DS-18/ett.hpp region=query}}

### Why it works

> [!why] One sentence
> In a depth-first walk, everything beyond an edge is written between going across it and coming back.

**Invariant.** Each sequence is a closed depth-first walk of one tree, read from some starting point.

**Rotation** keeps it, since a closed walk may start anywhere. **Link**: A starts and ends at u as a closed walk, and B likewise at v. Walking A, crossing to v, walking B and crossing back is a closed walk of the joined tree. **Cut**: after rotating to u>v, the walk crosses to v, visits exactly v's side, crosses back by v>u, then visits the rest. There is no other way from v's side to u's side, so the two stretches are closed walks of the two trees.

**Sums** are right because each vertex has exactly one loop item.

#### Size and membership

The same top node answers three questions. Its `vertices` field is the number of wells in the district. Its `sum` field is the water. Its identity says which district you are in, until the next splay changes which node is on top. So never store a top node as a district name. Splay again and compare.

A rooted question works too. "The subtree of v, where p is its parent" is the v side of the edge p-v. You must know the parent, because a tour that may start anywhere does not record one.

### Sum of one side

"Water on v's side of the pipe p-v" needs no new machinery. Cut the pipe, read the component of v, link it again. It costs three operations.

### What it costs

Every operation is a fixed number of splays and one or two lookups in the arc map. That is O(log n) amortised. A release build linked 100,000 vertices into a random tree and ran 200,000 component sums in about 0.43 seconds here.

### Which dynamic tree?

| You need | Link-cut tree | Euler tour tree |
|---|---|---|
| link, cut, connected | yes | yes |
| sum or max along a path | yes | no |
| sum over a whole tree or one side of an edge | with extra bookkeeping | yes |
| change the root | a flag flip | rotate the sequence |
| typical code size | medium | medium |

**Why no path sums?** The items between u and v in a tour include detours. For sums you can cancel detours with +value on entry and −value on exit, for root paths. That trick fails for maximum, which has no inverse.

### Worked example: three districts

Wells hold 10, 20, 30. Lay 1-2 and 2-3: well 1 sees 60. Lift 2-1: well 1 sees 10. Pour 5 into well 1: it sees 15, and well 3 sees 50. The third practice task prints exactly these.

### Example problem E1: the changing districts

> n wells, pipes forming no loops, and three kinds of change: lay a pipe, lift a pipe, pour water. Report the water connected to a given well.

**First attempt.** A search from the well costs O(size) per question. One long line of 10^5 wells makes that 10^10 in total.

**The observation.** The question ignores routes. It only needs the total of a tree, so keep each tree as one sequence with a sum on top.

**Why not union-find?** It merges totals well but cannot lift a pipe. [[DS-14.03]] handles removals only when all operations are known ahead.

**Beyond forests.** Fully dynamic connectivity on general graphs, online, keeps spanning forests as Euler tour trees on several levels. The method of Holm, de Lichtenberg and Thorup has O(log² n) amortised updates. It is far longer than anything here and contests rarely need it.

### Worked example: joining two trees, item by item

Tree A has wells 1 and 2, tree B has wells 3 and 4:

- A: `[1 1>2 2 2>1]`
- B: `[3 3>4 4 4>3]`

Lay a pipe between 2 and 4.

**Turn A** so that it starts at 2. Cut before the loop 2, and put the front part at the back: `[2 2>1 1 1>2]`. No arc was changed. Only the place at which the ring is open has moved.

**Turn B** so that it starts at 4: `[4 4>3 3 3>4]`.

**Join** with the two new arcs, one for the way there and one for the way back:

`[2 2>1 1 1>2 2>4 4 4>3 3 3>4 4>2]`.

Count: 4 loops and `2 · 3` arcs make 10 items. ✓ Follow it with a finger: you walk from 2 to 1 and back, then over to 4, on to 3, and home again.

Each of the steps is a split or a join of sequences. So the whole operation costs a fixed number of `O(log n)` steps, no matter how large both trees are.

### Where do I find an arc?

To cut the pipe 2-4 you must find the items `2>4` and `4>2` in the sequence. Searching would be slow. So keep a table from the pair `(u, v)` to its node. A hash table does it, or a map with the key `u · n + v`.

Do not store **positions**. These shift with every operation. A node address stays valid, and its position can be computed by climbing to the root and counting what lies to the left.

### What it is used for

The most important use is connectivity in graphs **with** loops, when edges come and go without warning. A spanning forest is stored as Euler tours. If a forest edge is removed, its tree falls into two parts, and a replacement is wanted among the other edges. For this each loop item also stores whether its vertex has spare edges. The sum over a sequence then says at once whether searching this part is worthwhile. With a clever system of levels the average cost becomes `O(log² n)`. For contests the offline method of the next lesson is nearly always enough.

### Mistakes and misconceptions

> [!watch] Linking without rotating first
> Gluing the tours as they are gives a sequence that is not a walk. A later "sum on one side" came out 8 instead of 0.

> [!watch] Cutting without rotating to the first arc
> Then v>u may come before u>v. On a small run a component of 1 vertex was reported as 3.

> [!watch] Linking two vertices that are already connected
> `link(2, 2)` must return false. A test that looks only for an existing edge 2-2 finds none, adds two arcs, and reports success. The same happens for two ends of a longer route. The sequence is no longer the walk of a tree. Ask `connected(u, v)` first.

> [!watch] Reporting the item count as the vertex count
> Items include arcs. A two-vertex tree has 4 items, and the faulty program printed 4.

> [!watch] Changing a value without splaying
> The node gets its new value, but the nodes above it keep their old sums. The root is asked, and it still says 0 for a component that holds -16. Bring the node to the root first, then change it, then recompute it. Now nothing is above it.

> [!watch] Forgetting one of the two arcs
> The edge 1-2 stands in the sequence twice, as `1>2` and as `2>1`. If you store only the first in the map, `cut(1, 2)` finds one end of the block and not the other, so it does not know where the tree of vertex 2 ends. Enter both directions at every link, and delete both at every cut.

> [!watch] Using the tree for graphs with loops
> The pipes 1-2, 2-3 and 3-1 form a loop. The third one has no place in the walk, because a walk around a tree crosses each edge exactly twice. If you link it all the same, later cuts give nonsense. Test `connected` first, and keep the extra edge in a separate list.

### Check yourself

**1. Count.** How many items has the tour of a tree with 6 vertices?

<details class="answer">
<summary>Loops plus arcs</summary>

16: 6 items for the vertices, and two arcs for each of the 5 edges.

</details>

**2. True or false.** The first item of a sequence is always a loop.

<details class="answer">
<summary>Look at the last trace row</summary>

False. After a cut a tour may start with an arc.

</details>

**3. Predict.** What is between u>v and v>u when v is a leaf?

<details class="answer">
<summary>A leaf has nothing else</summary>

Only the item of `v` itself. A leaf has nothing else below it.

</details>

**4. What changes if** you want the largest value in a tree?

<details class="answer">
<summary>Only pull</summary>

Take the maximum in `pull` instead of the sum. That is enough, because nodes are always recomputed and nothing is ever subtracted.

</details>

**5. Find the bug.** `connected(u, u)` runs two splays and tests for a parent.

<details class="answer">
<summary>Same node twice</summary>

u ends as a top with no parent, so it says false. Test `u == v` first.

</details>

**6. Which structure?** Edges come and go; ask the maximum on a path.

<details class="answer">
<summary>Path, not tree</summary>

A link-cut tree, because it can ask about paths. A tour knows only whole subtrees and components.

</details>

**7. Explain it back.** Why does a treap work here as well as a splay tree?

<details class="answer">
<summary>What is needed</summary>

Only split, join and finding the position of a node. Any balanced sequence tree with parent pointers gives these.

</details>

**Change one thing.** Store two loop items for each vertex. Predict. Sums double unless only one of them carries the value.
