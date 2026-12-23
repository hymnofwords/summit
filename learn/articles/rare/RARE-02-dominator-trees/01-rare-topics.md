---
id: RARE-02.01
title: "Which vertices can no route avoid?"
level: L8
hard: true
prereqs: [ALG-04]
cues: ["dominator tree", "immediate dominator", "every path from the source passes through", "vertex cut off when another is closed", "semidominator", "Lengauer-Tarjan", "mandatory checkpoint in a directed graph"]
---

> [!story] The water board's question
> A town's water flows one way through pipes, from a single pump house to many stations. The board asks, for every station: "If this one shuts for repairs, who else runs dry?"
>
> There are 100,000 stations and 200,000 pipes. Shutting each station on paper and searching the network again works. It also costs about 100,000 searches of 300,000 steps each, or 3 · 10^10 steps. You have one or two seconds.

The answer to all those questions fits in one tree with a line per station. It is called the **dominator tree**. This lesson builds it three ways: by repeated guessing, by a shortcut for graphs without cycles, and by the Lengauer–Tarjan method for any graph.

You already met the undirected cousin of this question. [[GR-08.04]] finds the vertices whose removal splits a graph. Here the roads are one-way and everything is measured from one starting point, and low-link values are no longer enough.

### The first attempt, and its price

Fix a directed graph and a **source** `r`. We only care about vertices that `r` can reach.

A vertex `d` **dominates** a vertex `v` if every path from `r` to `v` passes through `d`. The source dominates everything, and every vertex dominates itself. The other dominators of `v` are its **strict** dominators.

The definition is also a program. Delete `d`, search from `r`, and see who is now missing.

{{code: RARE-02/brute.cpp region=reach}}

One search per deleted vertex costs O(n(n + m)). That is fine for checking answers on tiny graphs, which is how we use it here. It is hopeless for the water board.

### The picture: checkpoints

> [!picture] Gates you cannot walk round
> You leave the city gate and walk one-way streets to a house. Some squares you could avoid by choosing another street. Some you cannot avoid, whatever you choose. Those unavoidable squares are your checkpoints.
>
> | In the city | In the graph |
> |---|---|
> | the city gate | the source `r` |
> | a one-way street | a directed edge |
> | a square on every route to your house | a strict dominator of `v` |
> | the last such square before your house | the immediate dominator `idom(v)` |
> | "who must pass square X" | the subtree of X in the dominator tree |

The checkpoints of one house come in a fixed order. You always meet them in the same sequence, so they form a single line from the gate to your door. Lines that share their beginnings merge into a tree.

### The idea in plain words

**Remember only the last checkpoint.** For each vertex, store the strict dominator closest to it. Follow those links backwards and you collect every dominator, in order, down to the source. The links form a tree rooted at the source, and "`d` dominates `v`" becomes "`d` is an ancestor of `v` in that tree".

### A tiny example by hand

Source 1. The edges are `1→2, 2→3, 3→4, 4→5, 5→6, 6→7, 7→5, 2→4, 3→6, 8→4`.

![The eight-vertex example graph above its dominator tree.](img/01.svg)

> [!pause] Before reading on: predict
> What is the last unavoidable square before vertex 6? The tempting answer is 5, because an edge `5→6` is right there. Find a route to 6 that misses 5.

The route `1, 2, 3, 6` misses 4 and 5. The route `1, 2, 4, 5, 6` misses 3. Both use 2, so `idom(6) = 2`.

Vertex 5 is similar. It looks as if 4 guards it, but `1, 2, 3, 6, 7, 5` goes round. Vertex 8 cannot be reached from 1, so it has no dominators and gets no place in the tree. Its edge into 4 must be ignored.

### The precise version

The **immediate dominator** `idom(v)`, for a reachable `v` other than `r`, is the strict dominator of `v` that every other strict dominator of `v` dominates. The **dominator tree** has an edge `idom(v) → v` for each such `v`.

That definition promises a closest one exists. We owe a proof.

> [!why] The dominators of a vertex form one line
> Take two dominators `a` and `b` of `v`. Pick a path from `r` to `v` with no repeated vertex. It contains both. Say `a` comes first on it.
>
> Suppose some path from `r` reaches `b` while avoiding `a`. Follow it to `b`, then follow our chosen path from `b` to `v`. That second piece lies after `a`, so it does not contain `a` again. We have reached `v` without `a`, which is impossible.
>
> So every path to `b` uses `a`, meaning `a` dominates `b`. Any two dominators of `v` are therefore comparable. They form a chain, and the chain has a last member before `v`.

The answer we print is `idom(v)` for every vertex. In these programs the source prints itself and an unreachable vertex prints 0.

### Stage 1: guess and repair

Here is a fact you can use as a rule. A vertex other than `r` is dominated by itself, plus whatever dominates **all** of its predecessors. A **predecessor** of `v` is a vertex with an edge into `v`.

In tree language, `idom(v)` is the deepest common ancestor of all predecessors of `v`. But the tree is what we are trying to find. So we start with no tree and improve a guess.

1. List the reachable vertices in **reverse postorder**: the order a depth-first search finishes them, reversed. Each vertex except `r` then has at least one predecessor earlier in the list.
2. For each vertex in that order, take the predecessors that already have a guess.
3. Combine them two at a time. From each, walk up the guessed tree until the two walkers meet.
4. Repeat whole passes until a pass changes nothing.

The walk in step 3 is the slow version of LCA from [[TR-03.03]]. Positions in the list tell you which walker is deeper down, so no depth array is needed.

{{code: RARE-02/iterative.hpp region=iterate}}

On the tiny graph the guesses settle like this.

{{trace: RARE-02/iterative.trace.md}}

Look at vertex 5. In pass 1 its predecessor 7 has no guess yet, so 5 trusts 4 alone. In pass 2 it hears from 7 and moves up to 2. The last pass only confirms that nothing moves.

**Why it ends, and why the end is right.** A guess only ever moves towards the source, so passes cannot go on for ever. Ignoring an unknown predecessor is optimistic: it can only claim too many dominators. When nothing changes, every claimed dominator set satisfies the rule above. No true dominator is ever thrown away. A false one `d` would have a `d`-free path to `v`, and walking the rule along that path from `r` shows the claim fails at some step.

This is short and often quick. It is not quick on every graph. Make a two-way corridor `1 … k`, and give the source one door into each end. Each pass repairs only one more vertex.

{{code: RARE-02/passes.cpp region=family}}

{{trace: RARE-02/passes.run.md}}

A corridor of `k` rooms takes `k` passes over `k` rooms. That is quadratic work even before counting the walks, so large contest graphs need something better.

### Stage 2: no cycles, so use LCA

Suppose the graph is acyclic. Process vertices in **topological order** ([[GR-06]] territory: every edge goes forwards in the list). When you reach `v`, all of its predecessors are already final. One pass is enough, and nothing is ever repaired.

So `idom(v)` is the LCA, in the dominator tree built so far, of all reachable predecessors of `v`. Then `v` hangs under that vertex as a new leaf.

Binary lifting fits perfectly. A new leaf never changes anyone else's ancestors. You can fill its whole jump table the moment you attach it, and ask LCA questions straight away.

{{code: RARE-02/dag.cpp region=dag}}

Cost: one LCA per edge, so O((n + m) log n) time and O(n log n) memory. If a problem says the graph is a DAG, stop here. This is the version to remember first.

### Stage 3: number the search

General graphs need one new idea. Run a depth-first search from `r` and number vertices in the order you first meet them. From now on **a vertex is its number**, and "smaller" means "discovered earlier". The search edges form the DFS tree.

`idom(w)` must lie on the tree path from `r` to `w`, since that path is one of the paths. The question is how far up you must go. What lets a path skip part of the tree path is a **detour**.

The **semidominator** `semi(w)` is the smallest vertex `v` that has a path `v → … → w` whose inner vertices are all **larger than** `w`. A single edge `v → w` counts, as it has no inner vertices.

> [!picture] The fire escape
> A building is explored floor by floor, and each room gets the next number. The main staircase is the route the explorer used. A fire escape leaves the staircase, passes only through rooms explored after `w`, and comes in at `w`'s window.
>
> | In the building | In the graph |
> |---|---|
> | the main staircase to room `w` | the tree path from `r` to `w` |
> | rooms explored after `w` | vertices with larger numbers |
> | a fire escape ending at `w` | a detour |
> | the highest door any fire escape starts from | `semi(w)` |
> | the stairs it lets you skip | tree vertices that cannot dominate `w` |

In the tiny graph, numbers and names agree by design. `semi(6) = 3` through the edge `3→6`. `semi(5) = 3` as well, through `3→6→7→5`, since 6 and 7 are larger than 5. Yet `idom` of both is 2. So the semidominator is a strong clue and not yet the answer. There is a higher fire escape, `2→4`, which lands *between* 3 and 5.

> [!pause] Checkpoint
> In one line: what does `semi(w)` rule out as a dominator, and what can it not rule out on its own?

It rules out every tree vertex strictly between `semi(w)` and `w`. It cannot tell whether another detour, landing somewhere below `semi(w)`, also gets round `semi(w)` itself.

### Why the two rules work

This is the hard part. Slow down. We write `a ↓ b` for "`a` is an ancestor of `b` in the DFS tree, or equal to it".

**One fact about depth-first search.** If `v < w`, every path from `v` to `w` passes through a common tree ancestor of both.

If `v ↓ w`, that ancestor is `v`. Otherwise `v` sits in an earlier branch than `w`. An edge from a smaller number to a larger one always goes into the smaller vertex's own subtree. So a path cannot jump from the earlier branch into the later one; it has to climb to a shared ancestor first.

**Two ready consequences.** `semi(w)` is a proper tree ancestor of `w`, and `idom(w) ↓ semi(w)`. For the first, the tree parent is one candidate, so `semi(w) < w`. The fact above then puts `semi(w)` on the tree path, because every inner vertex of the detour is too large to be an ancestor of `w`. For the second, the tree path to `semi(w)` followed by the detour avoids everything strictly between.

**Rule A: how to compute semi.** Take the smallest of these, over all edges `v → w`:

- `v` itself, when `v < w`;
- `semi(u)`, for every `u > w` with `u ↓ v`.

Each candidate is real: take `u`'s detour, walk down the tree to `v`, step to `w`. All inner vertices exceed `w`. Nothing is missed either. Take the best detour `x0 = semi(w), x1, …, xk = w`. If `k = 1`, the first bullet has it. Otherwise let `x_j` be the first inner vertex that is a tree ancestor of the last inner vertex `x_{k-1}`. The fact above forces every earlier inner vertex to be larger than `x_j`. So `x0 → … → x_j` is a detour for `x_j`, and `semi(x_j) ≤ x0` appears in the second bullet.

**Rule B: from semi to idom.** Let `s = semi(w)`. Look at the tree path below `s` down to `w`, and pick the vertex `u` there with the **smallest semi**. Then:

- if `semi(u) = s`, then `idom(w) = s`;
- if `semi(u) < s`, then `idom(w) = idom(u)`.

![The two cases of rule B drawn as tree paths with detours.](img/02.svg)

**Case 1.** We know `idom(w) ↓ s`, so show that `s` dominates `w`. Take any simple path from `r` to `w`. Let `x` be its last vertex numbered below `s` (if there is none, `s` is the source). Let `y` be the first vertex after `x` that lies on the tree path from `s` to `w`.

The vertices between `x` and `y` are all larger than `y`. If not, take the smallest of them. The DFS fact makes it an ancestor of `y`, and it is at least `s`, so it was on the tree path before `y`. That contradicts the choice of `y`. Hence `semi(y) ≤ x < s`. No vertex below `s` on the path has such a small semi, because `semi(u) = s` was the smallest. So `y = s`, and the path goes through `s`.

**Case 2.** First, `idom(w)` cannot be lower than `idom(u)`. A route round a vertex to `u`, followed by the tree path to `w`, also goes round it to `w`. Also `idom(w) ↓ s`, above `u`. So it remains to show that `idom(u)` dominates `w`.

Repeat the argument with `idom(u)` in place of `s`. It gives a vertex `y` on the tree path from `idom(u)` to `w`, with `semi(y) < idom(u)`, on our path. We know `idom(u) ↓ semi(u)`, so `semi(y) < semi(u)`. Then `y` is not below `s`, by the choice of `u`. Nor is it strictly between `idom(u)` and `u`: the detour at `y` would then carry you round `idom(u)` to `u`. Only `y = idom(u)` is left. ∎

### The forest that answers "who is lowest?"

Both rules ask the same question: among the vertices on a tree path, whose `semi` is smallest? Process `w` from the largest number down to 2. After computing `semi(w)`, **link** `w` under its tree parent in a second forest. That forest holds exactly the tree edges below vertices already processed.

`eval(v)` returns the vertex with the smallest `semi` on the forest path from `v` upwards, leaving out the forest root. If `v` is not linked yet, it returns `v`. This single function serves both rules:

- For Rule A, a predecessor `v < w` is unlinked, and its `semi` still equals its own number. A predecessor `v > w` is linked, and `eval` scans exactly the ancestors `u > w`.
- For Rule B, vertex `v` waits in a **bucket** at `semi(v)`. When the child of `semi(v)` on the path to `v` gets linked, the whole path below `semi(v)` is in the forest.

`eval` shortens the path as it walks, as a disjoint set union does, while keeping the best label seen.

Rule B's second case says "the same as `idom(u)`", which may not be known yet. Store `u` as a note. A last pass in increasing number order copies `idom(u)`, which by then is final.

### The full trace

Read from the largest number downwards. The last column shows the vertices leaving the bucket of the parent.

{{trace: RARE-02/lt.trace.md}}

At row 4 both 6 and 5 leave the bucket of 3. Each finds `u = 4`, whose semi is 2, above 3. So both are marked "same as 4". Row 3 then decides `idom(4) = 2`, and the final pass copies it into 5 and 6. That matches the routes you found by hand.

### What it costs

The search visits each vertex and edge once. Each edge costs one `eval`, and each vertex one more when it leaves its bucket. With path compression only, the total is O((n + m) log n). A version with balanced linking has a better bound, but needs more code and is rarely needed in contests.

Memory is O(n + m). All stored values are vertex numbers or counts up to `n`, so `int` is enough. For `n = 100,000` and `m = 200,000`, the work is a few million simple steps.

| Method | Works on | Time |
|---|---|---|
| Delete and search | any graph | O(n(n + m)) |
| Guess and repair | any graph | at least quadratic in the worst case |
| LCA in topological order | acyclic graphs | O((n + m) log n) |
| Lengauer–Tarjan | any graph | O((n + m) log n) |

### C++20 code, one piece at a time

The search uses its own stack. A path of 100,000 vertices would be a deep recursion. It also records, for each vertex, the numbers of the vertices with an edge into it. Unreached vertices never enter these lists.

{{code: RARE-02/lt.teach.cpp region=dfs}}

`eval` compresses from the top of the path downwards, so each label is repaired before the vertex below reads it.

{{code: RARE-02/lt.teach.cpp region=eval}}

The main loop is Rule A, then the link, then Rule B for whoever was waiting.

{{code: RARE-02/lt.teach.cpp region=main}}

The closing pass resolves the notes and translates numbers back to vertex names.

{{code: RARE-02/lt.teach.cpp region=finish}}

Here is the same method as one function for your library. It keeps `semi` values as DFS numbers, so comparing them compares discovery order.

{{code: RARE-02/dom.hpp region=contest}}

The tested programs were compared with delete-and-search on thousands of small random directed graphs, including self-loops, repeated edges and unreachable parts.

### Example problem E1: the station worth guarding

**Problem.** A pump house `s` feeds `n` stations through one-way pipes. Station `v` "depends on" station `d` if closing `d` cuts `v` off. Which station other than the pump house has the most dependants, itself included? Print the station and the count. Ties go to the smallest number.

**Reading it.** "Cut off when `d` closes" is the definition of "`d` dominates `v`". So the dependants of `d` are its subtree in the dominator tree. Build the tree, add up subtree sizes, take the largest.

{{code: RARE-02/dom.hpp region=sizes}}

{{code: RARE-02/e1.cpp region=solve}}

On the tiny graph the answer is station 2, with 6 stations. That is the water board's question solved for every station at once, in one build and one bottom-up sum. A station's subtree size is exactly "who runs dry if it shuts".

### Example problem E2: the forced stop on the way out

**Problem.** Visitors wander one-way corridors towards a single exit `t`. For every room, name the first other room that every route to the exit must pass.

The question runs *towards* a vertex, not away from it. Reverse every edge and the exit becomes a source. Dominators of the reversed graph are called **post-dominators**.

{{code: RARE-02/post.cpp region=post}}

Rooms that cannot reach the exit print 0. Do not add extra edges to "help" them: that would invent routes. With several exits, add one new vertex that every exit points to, and dominate from it.

### Example 3: a street that everyone must use

Dominators are vertices. What if the question is about edges: which one-way streets lie on every route from `r` to `t`?

Cut every edge `u → v` in half with a new vertex: `u → x → v`. The street is unavoidable exactly when `x` dominates `t`. Walk from `t` up the dominator tree and collect the new vertices on the way. You meet the streets from last to first.

The graph grows to `n + m` vertices and `2m` edges, so size your arrays for that. Two parallel streets become two separate vertices, and neither dominates. That is correct, because either can replace the other. For undirected graphs, use the bridge method of [[GR-08.03]] instead.

### Where the picture breaks

The city picture treats checkpoints as places you stand. It says nothing about **how many** routes exist, or their lengths. A square on every *shortest* route need not be a dominator, because longer routes count too.

It also has one gate. Move the gate and the whole tree can change; there is no cheap update. The fire escape picture breaks too: a real escape is one staircase, while a detour is any walk through later-numbered vertices, and it depends on the order your search happened to take. Change the search order and `semi` may change. `idom` never does.

### Seven mistakes and the smallest inputs that expose them

Inputs are `n m s` followed by the edges, written here on one line. Outputs list `idom` for each vertex.

> [!watch] Using the DFS parent as the answer
> Input `3 3 1; 1→2, 2→3, 1→3`. The parent of 3 is 2, so this prints `1 1 2`. The right line is `1 1 1`: the edge `1→3` goes round 2.

> [!watch] Stopping at the semidominator
> Input `4 5 1; 1→2, 2→3, 3→4, 1→3, 2→4`. Printing `semi` gives `1 1 1 2`, but the answer is `1 1 1 1`. The higher detour `1→3` gets round 2. Rule B is not optional.

> [!watch] Forgetting the final pass
> On the eight-vertex graph, leaving out the copy step prints `1 1 2 2 4 4 6 0`. Vertices 5 and 6 still hold the note "same as 4" as if it were their answer.

> [!watch] Running the guess-and-repair loop once
> Input `4 6 1; 1→2, 2→3, 3→2, 3→4, 4→3, 1→4`. One pass prints `1 1 2 1`; repeating until stable gives `1 1 1 1`. Vertex 3 was decided before 4 had a guess.

> [!watch] Using vertex numbers as a topological order
> Input `3 2 1; 1→3, 3→2`. Processing 1, 2, 3 reaches vertex 2 before its predecessor. It is declared unreachable and prints `1 0 1` instead of `1 3 1`.

> [!watch] Keeping edges from unreachable vertices
> Input `4 3 1; 1→2, 2→3, 4→3`. Feeding vertex 4 into the LCA prints `1 1 1 0`. The right line is `1 1 2 0`. No route from the source uses that edge.

> [!watch] Comparing labels by number instead of by semi
> `eval` must return the vertex whose `semi` is smallest, not the vertex with the smallest number. The second choice picks the highest vertex on the path, which may have no detour at all. Input `5 6 1; 1→3, 1→5, 3→2, 3→4, 4→5, 5→2` then prints `1 3 1 3 1` instead of `1 1 1 3 1`. Small graphs often hide this mistake, so test against delete-and-search on random input.

### Check yourself

**1. Can a vertex have two immediate dominators?**

<details class="answer">
<summary>Think about two dominators on one simple path.</summary>

No. Any two dominators of a vertex are comparable, so they form a chain. A chain has one last member.

</details>

**2. Edges are** `1→2, 1→3, 2→4, 3→4, 4→5`**. What are** `idom(4)` **and** `idom(5)`**?**

<details class="answer">
<summary>Count the routes into the diamond.</summary>

`idom(4) = 1`, because neither 2 nor 3 is on both routes. `idom(5) = 4`, its only way in.

</details>

**3. Why may you fill a new leaf's lifting table at once in the DAG method?**

<details class="answer">
<summary>Can a later vertex change an earlier one?</summary>

Topological order makes all routes to the leaf final when it is attached. Later vertices cannot create a new way into it, so its ancestors never change.

</details>

**4. In the tiny graph, why is** `semi(5) = 3` **although no edge runs from 3 to 5?**

<details class="answer">
<summary>Inner vertices only need to be larger than 5.</summary>

The path `3→6→7→5` has inner vertices 6 and 7. Both exceed 5, so 3 qualifies. Vertex 2 does not: every path from 2 into 5 passes 3 or 4.

</details>

**5. What would go wrong if the bucket were emptied before linking** `w` **to its parent?**

<details class="answer">
<summary>Which vertex would `eval` fail to see?</summary>

The path from `semi(v)` down to `v` would be missing its top vertex, `w`. If `w` has the smallest `semi` there, `eval` would miss it and give a dominator that is too low.

</details>

**6. A vertex has one incoming edge,** `u → v`**, from a reachable** `u`**. What is** `idom(v)`**?**

<details class="answer">
<summary>Is there any other door?</summary>

`u`. Every route to `v` ends with that edge, and no vertex can sit between `u` and `v`.

</details>

**7. Adding an edge: can a dominator tree vertex move further from the source?**

<details class="answer">
<summary>A new street gives new routes.</summary>

For vertices that were already reachable, no. More routes can only remove dominators, so depths stay or shrink. A newly reachable vertex joins the tree.

</details>

### Change one thing

Make every street two-way. Take the sample graph from [[GR-08.01]], write each edge in both directions, and dominate from vertex 1. The tested program prints `1 1 1 3 4 4 6`.

So vertices 3, 4 and 6 have children in the dominator tree, apart from the source. Those are exactly the cut vertices you found by low-link. The reason is short. A dominator tree child of `v ≠ r` is cut off from `r` when `v` goes, so `v` is a cut vertex. Conversely, removing a cut vertex separates something from `r`, so it dominates that something. The source needs its own test, as it did before.

### Quick recap

`d` dominates `v` when every route from the source to `v` uses `d`. The immediate dominators form a tree, and "cut off when `d` closes" means "in `d`'s subtree". On a DAG, take the LCA of the predecessors in topological order. On a general graph, number a DFS, find each semidominator, then look for a higher detour below it.
