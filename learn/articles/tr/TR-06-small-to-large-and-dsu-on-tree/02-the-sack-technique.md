---
id: TR-06.02
title: "The \"sack\" technique"
level: L6
hard: true
prereqs: [TR-06.01]
cues: ["the \"sack\" technique"]
---

> [!story]
> A forest researcher wants a distinct species count for every subtree. A map per subtree can solve this with small-to-large merging. But when the species labels can be compressed into a short array, we can use one global frequency table and carefully control which subtree's data it holds. The challenge is reusing the largest child's data without leaving unrelated vertices in the table.

### The picture

> [!picture]
> Imagine a researcher carrying one sack of labelled plant samples. They visit smaller side branches first, record their results and empty the sack after each. They then visit the largest branch and keep its samples. At the parent, they collect the smaller branches' samples once more, add the parent's sample and record the result.
>
> | In the situation | In the method |
> |---|---|
> | One sack | Shared frequency array |
> | Largest branch by vertex count | Heavy child |
> | Smaller branches | Light children |
> | Keep or empty after recording | keep flag |

![Light subtrees are processed and cleared before the heavy subtree is kept and the parent's collection is assembled.](img/02.svg)

### The idea in plain words

We can maintain a single frequency array and one counter for how many distinct values appear in it. Adding a vertex increases its colour's frequency. If the frequency changes from zero to one, increase the distinct counter. Removing a vertex decreases its frequency. If the frequency changes from one to zero, decrease the distinct counter.

The entry-order array from the Euler tour lesson lets us add or remove every vertex of a subtree by visiting its contiguous interval. If we rebuild every subtree independently, a chain is expensive. We want to retain data for one child so it never needs to be rebuilt at that parent.

Choose the largest child by subtree size as the heavy child. All other children are light. Process each light child and remove its data afterwards. Process the heavy child and retain its data. At this moment the sack contains exactly the heavy subtree. Add every light subtree again and add the parent. Now it contains precisely the full subtree.

Record the answer. If the caller wants this subtree retained, leave the sack alone. Otherwise remove every vertex in the subtree. This procedure is commonly called DSU on tree or the sack technique.

### A tiny example by hand

Use six vertices again, with edges 0-1,0-2,1-3,1-4,2-5. Let colours in label order be 0,1,0,2,1,2.

Subtree sizes at 1 and 2 are three and two, so the heavy child of 0 is 1. At 1, children 3 and 4 each have size one. Choose 3 as heavy; 4 is light. At 2, child 5 is heavy.

Begin the call for root 0, with keep=false. Process light child 2 first. It processes its heavy child 5, which adds colour 2 and records distinct count one. Keep that data. Vertex 2 now adds colour 0, records distinct count two and clears both vertices because root 0 called it with keep=false.

The sack is empty. Process heavy child 1 with keep=true. Its light child 4 records one for colour 1, then clears. Its heavy child 3 records one for colour 2 and retains it. Vertex 1 adds the light subtree 4 and itself, so frequencies are colour 1 twice and colour 2 once. Record answer[1]=2 and retain these samples.

Finally root 0 adds the two vertices of the light subtree 2. Frequencies become colour 0 once, colour 1 twice and colour 2 twice. Add root colour 0, giving two occurrences of all three colours. Record answer[0]=3. Since the root call was made with keep=false, clear its interval.

| Moment | freq[0] | freq[1] | freq[2] | Saved distinct |
|---|---:|---:|---:|---|
| Finish 5 | 0 | 0 | 1 | 1 |
| Finish 2 | 1 | 0 | 1 | 2 |
| Clear 2 | 0 | 0 | 0 | - |
| Finish 4 | 0 | 1 | 0 | 1 |
| Clear 4 | 0 | 0 | 0 | - |
| Finish 3 | 0 | 0 | 1 | 1 |
| Finish 1 | 0 | 2 | 1 | 2 |
| Finish 0 | 2 | 2 | 2 | 3 |

> [!pause] Why must vertex 2 be cleared before processing heavy child 1?

Otherwise the sack would contain colours from an unrelated subtree while answering queries for 1 and its descendants. Their counts would be too large.

### The precise version

Precompute parent, preorder, tin, tout, subtree size and heavy child. Use zero-based compressed colours from 0 to c-1. The shared frequency array begins at zero, and distinct begins at zero.

A conceptual call solve(u,keep) follows four stages. First call solve(v,false) on every light child v. Next call solve(h,true) for the heavy child h if it exists. Then add all vertices of each light subtree through its entry interval, add u and save the required answer. Finally, if keep is false, remove every vertex of u's interval.

A frame-based implementation can execute the same procedure without recursive calls. Each frame remembers u, its current stage, the next adjacency entry to examine, and keep. Stage zero processes light children one at a time. Stage one calls the heavy child. Stage two assembles the complete sack, records the answer and optionally clears it.

For a vertex addition, test whether its colour frequency was zero before incrementing. For removal, decrement first and test whether the resulting frequency is zero.

### Why the sack contents are correct

We prove two properties for calls that begin with an empty sack. Every subtree answer is recorded with exactly its subtree's vertices present. On return, the sack contains exactly u's subtree when keep=true and is empty when keep=false.

For a leaf, no child call occurs. Adding the leaf gives exactly its subtree. Recording and optionally removing it establishes both properties.

Assume the properties for every child of u. Its light child calls begin with an empty sack, because each previous light call clears itself on return. The induction hypothesis establishes their answers. After all light calls, the sack is empty.

The heavy child call likewise starts empty and returns with precisely its own subtree retained. Its answers were correct by induction. The heavy subtree is disjoint from every light subtree and excludes u. Adding each light subtree once and u once yields exactly u's subtree.

The frequency array records how many present vertices have each colour. The distinct counter changes precisely when a frequency crosses zero. Thus it gives the exact distinct count at the moment of recording. Clearing u's interval removes every present vertex exactly once and restores all frequencies to zero. Keeping it leaves precisely the wanted subtree. This proves the properties.

The root initially calls with an empty sack, so every nested call meets the assumed condition.

### Why the work is small

> [!picture]
> Mark the heavy road in each subtree. A path from the root to a vertex can pass through many heavy roads, but every light road enters a region at most half the size of the preceding region.
>
> | Road type | Size relation |
> |---|---|
> | Light parent-child edge | Child size at most half parent size |
> | Heavy edge | May keep nearly the entire subtree |

If v is a light child of u, some heavy child h has size at least size[v]. Their subtrees are disjoint, so size[u]>=1+size[h]+size[v]>=1+2*size[v]. Thus size[v] < size[u]/2. Every root-to-vertex path contains at most floor(log2 n) light edges.

A vertex x is initially added when its own call assembles its subtree. It is added again only when an ancestor u reconstructs a light child subtree containing x. Each such event corresponds to a light edge on the root-to-x path. Therefore x is added at most 1+floor(log2 n) times.

It is removed when a call with keep=false clears a subtree containing x. Such a call, except the root call, came from a light-child edge. There are at most logarithmically many of these, plus the optional final root clearing.

> [!pause] What happens on a chain of n vertices? Every non-leaf has one child.

Every child is heavy. No light subtree needs to be rebuilt. Each vertex is added once, and the final clearing removes each once.

This establishes O(n log n) frequency updates. Each update costs constant time with compressed colours. Initial compression by sorting costs O(n log n), and the traversal costs O(n). Total time is O(n log n), memory O(n+c).

If updating an auxiliary statistic takes O(log n), the resulting bound becomes O(n log^2 n). Check the cost of both insertion and removal when designing extensions.

### C++20 code

{{code: TR-06/merging.hpp region=traversal}}

On exiting a child, its complete interval length is known. The Tree constructor compares that length against the recorded heavy child of its parent. Ties can choose either largest child.

{{code: TR-06/merging.hpp region=sack}}

The frequency-update lambda visits the slot of one colour. It increments distinct on a transition from zero to one, or decrements it on one to zero. The range lambda visits the precomputed contiguous entry interval.

In the explicit stack, phase zero examines every neighbour, pushing only light children. Before pushing a frame, advance the older frame's neighbour index. Phase one increments the stage before pushing the heavy child. In the final phase, restore light intervals, insert the current vertex, save its answer and optionally clear the full interval. Then pop the frame.

A reference to a vector's back may become invalid when push_back expands it. The code does not access the reference after pushing. Each next iteration obtains a fresh reference to the top frame.

### Example problem E1

A national park labels each zone with one species code, which can be a signed number as large as one billion. It wants the number of different codes in every subtree. Compress labels by sorting unique values and replacing each label by its index in that sorted list. This preserves equality.

Build Tree and call sack_distinct with the compressed array and number of unique codes. Its result is indexed by original vertices, so output in label order.

Test a star with centre colour 1 and three leaves of colours 2,2,3. Compress to colours 0,1,1,2. Choose any leaf as heavy. Each leaf has saved answer one. At the centre, count the two copies of colour 1 in their same frequency slot and the other two different colours separately. The centre's answer is three.

Test a chain of five vertices all with identical colour. The sack contains rising frequencies as the heavy child data is retained. The distinct count remains one for each saved subtree. On final clearing, it reaches zero only after removing the last copy.

When comparing alternative solutions, both this method and small-to-large sets calculate distinct counts. The sack method benefits from constant-time array access and reversible operations. It also lends itself to statistics that update naturally when a single vertex enters or leaves.



### Where the picture breaks

A physical sack can retain material from an earlier unrelated branch. Our algorithm requires a strict contents invariant. The keep flag and processing order ensure that no outside vertex is present when answering a subtree question.

### Mistakes and misconceptions

> [!watch] Beginning with the heavy child
> Its colours stay in the array. When a light child then answers its questions, the foreign colours are counted too. First all light children, each with clearing, then the heavy one, which stays.

> [!watch] Not clearing after a light child
> The colours of the light child 4 are still in the array when child 3 begins. Then 3 reports two colours instead of one. Light children must leave nothing behind (`keep = false`). Only the heavy one, which comes last, may.

> [!watch] Adding the heavy child twice
> Its colours are still in the array, since it was kept. If you add the whole subtree again, each of them has frequency 2 instead of 1. The number of colours is still right, but "how often" is wrong. Add only the light parts and the vertex itself.

> [!watch] Choosing the heavy child by its number of colours
> A child with 10 vertices of ten colours beats one with 100,000 vertices of one colour. Then the large part is light and is walked again and again. The proof of `n log n` counts **vertices**. Choose the largest subtree.

> [!watch] Lowering the number at every removal
> Red occurs twice, one is removed. If the number of colours falls now, it is one too small. It falls only when the frequency **reaches** 0. When adding, it rises only on the step from 0 to 1.

> [!watch] Walking over labels instead of places
> The range `tin[v]` to `tout[v]` contains positions in the order of the walk. Position 3 is not vertex 3. If you take the position as a label, you add a stranger's colour. Translate with `order[i]`.

> [!watch] Colours of 10^9 as indices
> `freq[1000000000]` would need 4 GB. At most `n` different colours occur. Sort them once and give them the numbers 0, 1, 2, … Equal colours must get the same number.

### Check yourself

What does keep=false guarantee when a call returns?

<details class="answer">
<summary>Think about the sack after clearing.</summary>

The array is empty again: all frequencies and the counter are 0.

</details>

What does keep=true return?

<details class="answer">
<summary>The complete subtree.</summary>

Every vertex of the subtree is in the array exactly once, ready for the parent.

</details>

Which child of a star can be heavy?

<details class="answer">
<summary>All sizes tie.</summary>

Any one of them, since all leaves have the size 1.

</details>

Why does a light edge shrink the subtree by at least a factor two?

<details class="answer">
<summary>A heavy sibling is at least as large.</summary>

The parent contains the light child, the heavy one, which is at least as large, and itself. So it is more than twice as large as the light child.

</details>

What happens when the last copy of a colour is removed?

<details class="answer">
<summary>Frequency reaches zero.</summary>

The frequency falls to 0, so the number of different colours falls by one.

</details>

What is the worst-case number of additions of one vertex?

<details class="answer">
<summary>Count light ancestors.</summary>

Once for itself, and once for each light edge above it, at most about `log2 n`. For 100,000 vertices that is at most 17 more times.

</details>

Why does the frame advance its neighbour index before pushing?

<details class="answer">
<summary>Think about returning from a child.</summary>

When the child is finished, the parent's frame is read again. If the index still pointed to this child, it would be processed again and again.

</details>

### Change one thing

Make vertex 4's colour 2 instead of 1 in the six-vertex example. Vertex 1's colours are 1,2,2, still two distinct. After root assembly, the frequencies are colour 0 twice, colour 1 once, colour 2 three times. Root distinct remains three.

### Variants and extensions

For a required colour count, read freq[x] while the sack represents a complete subtree. To answer how many colours occur exactly f times, maintain a second frequency-of-frequencies table and repair it on every add and remove. For statistics that cannot be removed efficiently, small-to-large container merging may be more appropriate.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: TR-06/02.trace.md}}

### Quick recap

Select the largest child by subtree size. Clear all light-child calls, retain the heavy child, reconstruct light intervals and add the current vertex. Save answers only when the sack exactly represents the subtree. The light-edge halving proof bounds additions and removals.
