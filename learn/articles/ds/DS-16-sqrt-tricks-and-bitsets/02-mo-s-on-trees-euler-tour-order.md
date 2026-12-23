---
id: DS-16.02
title: "Mo's on trees (Euler tour order)"
level: L6
hard: true
prereqs: [DS-16.01, TR-04.02]
cues: ["Mo's on trees", "queries on tree paths", "distinct values on a path", "offline path queries"]
---

> [!story] The colours along a trail
> A nature reserve has 100,000 huts joined by trails into a tree. Every hut flies a flag of some colour. Hikers ask 100,000 questions: "how many different colours will I pass walking from hut u to hut v?"
>
> Walking each path costs up to 100,000 steps, so all of them cost 10^10. A segment tree does not help, because "distinct colours" does not merge. Mo's algorithm works on a line. A path in a tree is not a line.

In [[TR-04.02]] you flattened a tree so that every **subtree** became one range. This lesson uses a longer flattening so that every **path** becomes a range too.

### The picture: tickets in and out

> [!picture] A guestbook signed twice
> A walker explores the reserve from the first hut, depth first. On entering a hut they sign the guestbook. On leaving it for good they sign again. The finished book lists every hut exactly twice.
>
> | In the reserve | In the program |
> |---|---|
> | first signature | `tin[u]` |
> | second signature | `tout[u]` |
> | the guestbook | the array `order` of length 2n |
> | a hut signed twice in a stretch | a hut you walked into and out of again |
> | a hut signed once in a stretch | a hut your route really passes |

**Where the picture breaks.** A real walker chooses a route. Here the order is fixed by one depth-first walk, and the book is an array, so the stretch between two signatures is a slice.

![A six-vertex tree and its twelve-entry tour; path 4 to 6 is the slice from position 3 to 8.](img/02.svg)

### The idea in plain words

A path from u to v is the part of the slice where each vertex appears **once**. A vertex that appears twice was entered and left again, so it is a detour. Slide a window over the guestbook. Each time the window includes a vertex, **toggle** it: include it if it was out, remove it if it was in. Twice-seen vertices cancel themselves.

That single trick turns path questions into range questions, which Mo can handle.

### Which slice, exactly

Sort the two ends so that `tin[u] <= tin[v]`. Let `w` be the **lowest common ancestor** (LCA): the deepest vertex that both paths to the root pass through.

**Case 1: w is u.** Then v lies below u. The path is u, then down to v. Take the slice from `tin[u]` to `tin[v]`. Every vertex on the path appears once, and every side branch appears twice.

**Case 2: w is neither.** The path climbs from u to w and then walks down to v. Take the slice from `tout[u]` to `tin[v]`. It starts by leaving u, so u appears once. It climbs, signing each ancestor's exit, up to but not including w. Then it walks down to v. The vertex w is never signed in this slice, so **add it by hand**.

{{code: DS-16/tree.hpp region=range}}

> [!pause] Predict
> In the figure, what is the slice for the path from 4 to 5, and which vertex is missing from it?
>
> <details class="answer">
> <summary>Two leaves under 2</summary>
>
> The slice is positions 3 to 4: vertex 4 (leaving) and vertex 5 (entering). Vertex 2, their LCA, is added by hand.
>
> </details>

### A first worked example

{{trace: DS-16/02.trace.md}}

Look at the row for 4 to 6. The slice holds 4, 5, 5, 2, 3, 6. Vertex 5 appears twice and cancels, leaving 4, 2, 3, 6. The LCA 1 is added by hand. That is exactly the path 4, 2, 1, 3, 6.

### A second example: a path straight down

Take the path 2 to 4 in the same tree. Vertex 2 is an ancestor of vertex 4, so this is case 1. The slice runs from `tin[2]` to `tin[4]`, which is positions 1 to 2. It holds vertex 2 and vertex 4, once each, and nothing needs adding.

Now ask the same path the other way round, 4 to 2. The code swaps the ends first, because `tin[2]` is smaller. That keeps the two cases to two. Without the swap you would need two more cases for the mirrored slices.

> [!pause] Predict
> For the path from 6 to 2, which case applies, and who is added by hand?
>
> <details class="answer">
> <summary>Two branches</summary>
>
> Case 2. Neither is an ancestor of the other, and vertex 1 is their LCA, so add 1.
>
> </details>

### Finding the LCA

The tour code also stores, for each vertex, its ancestors 1, 2, 4, 8 steps up. To find the LCA, first lift the deeper vertex until both have the same depth. If they are now equal, that vertex is the answer. Otherwise jump both upwards in decreasing powers of two, whenever the jumps land on **different** vertices. At the end both sit just below the answer, so take one more step.

Any correct LCA method works here. The Mo part only needs `w` for the case test.

### The precise version

The tour is built without recursion, so a chain of 100,000 huts cannot overflow the call stack. The same walk records each parent and depth, which give the LCA by binary lifting.

{{code: DS-16/tree.hpp region=tour}}

Then the queries are ranges over an array of length `2n`. The block size is `2n / √q`. The window has its own membership bit per vertex.

{{code: DS-16/tree.hpp region=solve}}

Note `toggle`. It is used when the window grows and when it shrinks. Growing across a second copy removes the vertex. Shrinking across it puts it back. The extra vertex is toggled in, read, and toggled out again, so the window stays honest.

### Why it works

> [!why] One sentence
> A vertex is on the path exactly when the slice holds one of its two signatures, plus the LCA.

**What is being proved.** For `tin[u] <= tin[v]`, the slice named above holds an odd number of copies of exactly the path vertices, apart from the LCA in case 2.

**The walk's rule.** The walk enters a vertex, visits its whole subtree and then leaves. So the entries and exits of a subtree sit between the two signatures of its root.

**Case 1.** The slice runs from entering u to entering v. A vertex strictly between them on the path was entered and not yet left, so it appears once. u and v also appear once. A side branch that was finished in between is entered and left inside the slice: twice. A side branch not yet started appears zero times.

**Case 2.** The slice runs from leaving u to entering v. Ancestors of u below w are left after u, so their exits are inside the slice, once each. Ancestors of v below w are entered before v, inside the slice. u is signed once by its exit, v once by its entry. Any other subtree visited between them is fully inside: twice. w was entered before the slice began and is left after it ends: zero times.

**End.** A toggle per copy keeps a vertex exactly when its count is odd. Adding w in case 2 completes the path.

**Check.** For 5 to 5 the slice is position `tin[5]` alone. It contains 5 once, which is the whole path.

> [!picture] Folding a ribbon
> Pinch the tour like a ribbon with loops in it. A detour is a loop that leaves the main line and returns. Fold each loop flat against itself and it vanishes, leaving the straight ribbon from one end to the other.
>
> | On the ribbon | In the algorithm |
> |---|---|
> | a loop | a vertex and everything below it, entered and left |
> | folding it flat | two toggles cancel |
> | the straight ribbon | the path |
> | the pinch point at the top | the LCA, sometimes off the ribbon |

**Where the picture breaks.** The pinch point is on the ribbon in case 1 and off it in case 2. The two cases must stay separate.

### Why it stays fast

The array has `2n` entries and each move toggles one vertex. With block `B`, the left end moves at most `B` per question and the right end crosses the array once per block: `O(qB + n²/B)`. So the total is `O((n + q)√n)`, the same as Mo on a line, with a constant of about two.

### Example problem E1: the lonely colours

> For each path, count colours that appear on exactly one hut of it.

**First attempt.** Walk the path and fill a table. That costs the path length per question, up to 10^10 steps.

**The observation.** "Exactly once" changes by one step at a time. When a vertex is toggled, take the colour's old count out of the tallies, change it, and put it back in:

- `lonely` gets `-1` if the count was 1, then `+1` if the new count is 1.
- `distinct` works the same with "greater than 0".

The program above already does this and returns both numbers. So the second question costs nothing extra.

**Check on a chain.** Huts in a line with colours 1, 2, 1, 3: the whole path has colour 1 twice, colours 2 and 3 once. So the lonely count is 2 and the distinct count 3.

### Worked example: toggles by hand

Take the tour from the figure, with path 4 to 6. The window is positions 3 to 8. Start empty and walk the positions.

| Position | Vertex | Toggle result | Inside the window now |
|---:|---:|---|---|
| 3 | 4 | add | 4 |
| 4 | 5 | add | 4 5 |
| 5 | 5 | remove | 4 |
| 6 | 2 | add | 4 2 |
| 7 | 3 | add | 4 2 3 |
| 8 | 6 | add | 4 2 3 6 |

Then toggle the LCA, vertex 1, in: the set becomes the path. After reading the answer, toggle it out again.

### What it costs

Building the tour and the lifting table costs `O(n log n)` time and memory. Each question costs one LCA, `O(log n)`, then the Mo moves. For `n = q = 10^5` the moves are about `(2·10^5)·√(10^5)`, a few times 10^7. That is comfortable.

### Testing a tree solution

The slow program walks the path with parent pointers and fills a table. It is a few lines, and it catches every mistake in the slicing. Test on three shapes, since each breaks a different thing:

- a **chain**, where every path is case 1 and the slices are long;
- a **star**, where almost every path is case 2 through the centre;
- random trees, which mix the two.

Also ask `u = v` often. It is the smallest window there is, one position, and it exposes off-by-one errors.

### Combining with updates

Colour changes can be added as in [[DS-16.01]]. A change to a vertex that is **inside** the window right now removes its old colour and adds the new one. "Inside" means the membership bit is on, not that its position is within the slice. A vertex that appears twice is out, so nothing changes in the tallies. The block size becomes about `(2n)^(2/3)`. This lesson's code does not include it. Treat it as an exercise and test it against a walk.

### Where the picture breaks

A slice describes a path only for **vertex** questions. For values on edges, store each edge's value on its deeper vertex and leave the LCA out. The LCA's stored value belongs to the edge above the path.

### Mistakes and misconceptions

> [!watch] Forgetting to add the LCA
> Tree with root 1 and children 2 and 3, colours 0, 1, 2. The path 2 to 3 has three colours. Without the LCA the answer is 2.

> [!watch] Adding the LCA when u is already it
> On two huts, asking the path 1 to 2, adding u again toggles it out. The answer 2 becomes 1.

> [!watch] Using add instead of toggle
> Without the removal, detours stay. On a four-hut tree the lonely count 4 became 1, because a detour hut counted twice.

> [!watch] Slicing from `tin[u]` in case 2
> Starting at entry instead of exit keeps u's whole subtree and the answer for 2 to 3 drops to 2.

> [!watch] Counting vertices instead of colours
> `count[v]` in place of `count[colour[v]]` counts vertices. On a chain of one colour, the path 1 to 3 gives 3 colours instead of 1.

> [!watch] Leaving the extra vertex in the window
> The next question starts with a stray hut. Asking 2 to 3 twice gave 3 and 3, then 2 and 2.

> [!watch] Taking `n` instead of `2n` for the block
> The tour of 100,000 vertices has 200,000 entries. With a block computed from `n`, the pointers move about 1.4 times farther than needed. No answer is wrong, but near the time limit it decides. Compute from the length of the array.

### Check yourself

**1. Compute.** How long is the tour of a tree with 1,000 vertices?

<details class="answer">
<summary>Two signatures each</summary>

2,000: each vertex appears once on entering and once on leaving.

</details>

**2. Predict.** For a path that goes straight down from u to v, how many vertices are added by hand?

<details class="answer">
<summary>Case one</summary>

None. The slice begins at `u` itself, which is the common ancestor here. In the other case the ancestor does not occur in the slice and is added by hand.

</details>

**3. True or false.** The vertex w appears twice in the slice in case 2.

<details class="answer">
<summary>Where is w signed?</summary>

False. It appears zero times, since it is entered before the slice and left after it.

</details>

**4. What changes if** the question asks about edge colours?

<details class="answer">
<summary>Push down</summary>

Give each edge's colour to its lower vertex and skip the LCA.

</details>

**5. Find the bug.** A solver toggles the extra vertex in but not out.

<details class="answer">
<summary>Window honesty</summary>

Every later answer includes a vertex that the pointers do not know about, and counts drift.

</details>

**6. Which technique?** 10^5 offline questions for the number of distinct values on a path.

<details class="answer">
<summary>Tour then Mo</summary>

The Euler tour with entry and exit turns the path into a range, in which vertices beside the path occur twice. Mo's algorithm with "switch on, switch off" removes these and counts the colours of the rest.

</details>

**7. Explain it back.** Why do side branches disappear?

<details class="answer">
<summary>Twice is zero</summary>

The walk signs every side branch in and out inside the slice, and two toggles cancel.

</details>

**Change one thing.** Ask for the number of colours that occur an even number of times. Keep the window and toggles, and change only what `toggle` tallies. Task 2 of the assignment asks for this.

### Book shelf for this lesson

The mapped pages treat Mo on an array, not on trees: [[book:GCP:272|GCP §15.1 (p. 263)]]. The tour with entry and exit is the one built in [[TR-04.01]]. The extension here is standard and was checked against walking every path on random trees.
