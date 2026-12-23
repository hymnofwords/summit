---
id: DS-15.06
title: "Treap vs segment tree"
level: L6
hard: true
prereqs: [DS-15.02, DS-09.01]
cues: ["treap or segment tree", "which data structure", "dynamic array with insert and delete", "segment tree cannot insert", "range update range query with insertions", "implicit treap versus segment tree", "constant factor of treaps", "choose a balanced tree or Fenwick"]
---

> [!story] Two contestants, one problem
> Two friends see "change a value, ask a range sum". One writes a segment tree in three minutes. The other writes the implicit treap they learned last week, because it can do anything. Both are correct. One finishes quickly, and the other hits the time limit on a large test.
>
> The next problem says "insert a new value in the middle". Now the segment tree cannot do it, and the treap can.

How do you know, before writing, which one the problem needs?

### The picture: a chef's knife and a multi-tool

> [!picture] The right tool from the drawer
> A chef's knife slices fast and clean. A pocket multi-tool can slice, open cans and tighten screws, but slices slowly. You take the multi-tool only when you need one of its other jobs.
>
> | In the kitchen | In the code |
> |---|---|
> | the chef's knife | a segment tree or Fenwick tree |
> | the multi-tool | the implicit treap |
> | slicing bread | point change, range sum |
> | opening a can | insert, erase, reverse, move |
> | weight in your pocket | memory per item and constant factor |
>
> **Where the picture breaks:** a multi-tool slices badly. A treap slices correctly, only slower. The answers are always the same.

> [!picture] A second view: fixed shelving and modular boxes
> A warehouse with steel shelving finds any box fast, because every position has a fixed address. Stackable boxes can be re-arranged, but you must count through stacks to find one.
>
> | In the warehouse | In the program |
> |---|---|
> | fixed shelf addresses | array positions in a segment tree |
> | stacks that can be moved | treap subtrees |
> | adding a shelf in the middle | impossible on steel |
> | counting through stacks | walking by sizes |
>
> **Where the picture breaks:** you can rebuild steel shelving overnight. A segment tree can also be rebuilt, in `O(n)`, if changes to its shape are rare.

![A decision chart: fixed positions use a segment or Fenwick tree, ranks of values use pb_ds or Fenwick, and moving items use an implicit treap.](img/06.svg)

### The idea in plain words

Ask one question: **do items change position?** If not, use a segment tree or a Fenwick tree. If items are only added and removed by value, and you need ranks, use the library tree. If items are inserted, cut, moved or reversed by position, use the implicit treap.

### A tiny example by hand

> [!pause] Predict first
> Eight values sit in both structures. Position 3 is set to 10. Which of them can then reverse positions 1 to 6?
>
> <details class="answer">
> <summary>One has fixed positions</summary>
>
> Only the treap. The segment tree stores position `i` in leaf `i`, and reversal would rewrite six leaves.
>
> </details>

{{trace: DS-15/06.trace.md}}

The last two rows show the limit. The segment tree was never told about the reversal or the insertion. Its number is right for the array it still holds.

### The precise comparison

| Task | Segment tree | Implicit treap |
|---|---|---|
| point change, range sum or min | `O(log n)` | `O(log n)` expected |
| range add, range assign | with lazy notes ([[DS-09.01]]) | with the same notes |
| walk down to the k-th free item | yes ([[DS-08.03]]) | yes, by size |
| insert or erase in the middle | no | `O(log n)` |
| reverse or move a block | no | `O(log n)` |
| memory per item | about 2 to 4 numbers | value, sum, ticket, size, two links |
| worst case | guaranteed | expected |
| code length | short | longer |

### Why both give the same sums

> [!why] Both store totals of pieces that do not overlap
> A range is split into a few whole pieces, and their totals are added.

**The shared idea.** Every node holds the total of a stretch of the sequence. A range query gathers a few stretches that together form the range exactly.

**Segment tree.** The stretches are fixed when the tree is built. Each level halves the range, so a query needs at most about two nodes per level.

**Treap.** The stretches are whatever the two splits leave behind. After cutting at `l` and at `r + 1`, the middle piece is a treap of exactly the range. Its root's `sum` is the answer. No assumption about fixed positions is made.

**Check.** In the trace, both columns agree until the sequence changes shape.

> [!pause] One quick question
> Why can a segment tree not "shift" a suffix to make room?
>
> <details class="answer">
> <summary>Count the leaves that move</summary>
>
> Every later item changes leaf, so a suffix of length `m` needs `m` updates. That is `O(n)` per insertion.
>
> </details>

### What it costs

The next table was measured on this machine: 200,000 items, then 200,000 random point sets and 200,000 random range sums on each structure.

{{trace: DS-15/bench.run.md}}

On this run the segment tree was well over ten times faster than either treap. The exact milliseconds will differ on your machine and from run to run. The reason is memory. The segment tree is one array, read along short upward paths. A treap follows links to nodes scattered in memory, and its paths are longer.

### The complete structure

If a problem needs insert, reverse, range add and range minimum together, the implicit treap carries two notes. The reversal note is from [[DS-15.02]] and the add note from [[DS-09.01]].

{{code: DS-15/full.hpp region=node}}

`apply` updates a node's value, sum and minimum at once, and records what is still owed below. `push` hands both notes down. A sum is changed by `d * size`, because every item in the subtree grows.

{{code: DS-15/full.hpp region=ops}}

Each public operation is one call to `with_range`. It was tested against a plain `vector` on a thousand random command lists.

### Example problem E1: the queue with a surcharge

> A queue of parcels has weights. Parcels may join at any position and leave from any block. A surcharge adds `d` to a block. Report the total and lightest weight of a block.

"Join at any position" rules out a segment tree built on the start. The treap handles all commands. Add weights 5, 9, 2. Add 10 to positions 1 to 2, giving 5, 19, 12. The block 0 to 2 has total 36 and minimum 5. Insert 1 at position 1: the block 0 to 2 is now 5, 1, 19, total 25 and minimum 1.

### A second example: when a segment tree still wins

Suppose parcels only join at the **end**, and there are at most 200,000 joins. Build a segment tree with 200,000 places, all empty. A join fills the next free place. Nothing moves, so the lighter structure works. The same trick handles deletions: mark the place empty and let counts skip it, as in [[DS-08.03]].

If all commands are known before you start, you can often place every future item in advance. That is the offline view, and it keeps the segment tree.

### Reading four statements

Practise the question "what moves?" on short statements.

- **"Seats are taken and freed; find the k-th free one."** Seats never move. Use a segment tree of counts.
- **"Cards are cut and stacked again; name the card at position p."** Positions move. Use the implicit treap.
- **"Scores arrive; print the rank of each new score."** Only values are ordered. Use the library tree, or compress and use a Fenwick tree.
- **"A playlist grows only at the end; sum the lengths of a block."** New positions are predictable. Prefix sums are enough.

The last one is the trap. The word "playlist" suggests editing, but the statement allows none. Read the list of commands, not the story around it.

### The other alternatives

- **Fenwick tree** ([[DS-07.02]]): smallest and fastest for sums and counts on fixed positions.
- **pb_ds tree** ([[DS-15.03]]): ranks and positions among values, no extra fields.
- **Square-root blocks**: simple for odd queries, `O(√n)` each.
- **std::set**: order only, no counts.

### Do not forget the plain vector

There is a third competitor: a `std::vector` with `insert`, `erase` and `std::reverse`. Every operation costs O(n), but as one long, even run through memory, which computers are very good at.

For 2,000 values and 2,000 operations that is at most 4 million element moves. It is finished at once, and the program has five lines. For 200,000 of each it is up to 40 billion, and then you need the treap.

So the decision has three steps. Small limits: vector. Large limits with fixed positions: segment tree. Large limits with moving positions: treap. And the vector remains useful even in the third case. It is the slow reference with which you test the treap, operation by operation, on small random inputs. Since most treap mistakes come from a forgotten push or pull, such a test finds them within seconds.

### Where the picture breaks

The tool drawer suggests a clean choice. Real problems mix needs. A treap can also serve as an ordered set, a segment tree can hold ranks of compressed values, and both answers may pass. Pick the one you can write without mistakes, after checking the limits.

### Mistakes and misconceptions

> [!watch] Adding d to the sum once
> Values 1 to 12, add 10 to positions 4 to 10, then sum positions 8 to 11. The answer is 72. With `sum += d` the program said 62. The missing part was in subtrees nobody had visited.

> [!watch] Updating the sum but not the value
> Three values 1, 2, 3, add 10 to all, then read position 1. The answer is 12. The broken program gave 2: the node's own value was never changed.

> [!watch] Zero as the empty minimum
> The minimum of 1, 2, 3 printed 0. The empty node must have the largest possible value.

> [!watch] Never passing the note down
> Add 10 to everything, then read position 0. Without the two `apply` calls in `push`, it read 1 instead of 11.

> [!watch] Writing into the empty node
> Without the `v == 0` test in `apply`, an add on an empty side changed node 0. Later minima printed huge negative numbers.

> [!watch] A sum in 32 bits
> Two weights of 2,000,000,000 fit in an `int`, but their sum was shown as −294967296. A tree with such a sum then also cuts at the wrong places, because the comparison goes wrong. Use `long long` for every sum over a subtree.

> [!watch] Using the treap for everything
> Fixed positions with sums and point changes need no treap. The table above shows a cost of more than ten times. At tighter limits that decides the verdict.

> [!booknote] Where the books put it
> [[book:GCP:284|GCP §15.3.3]] notes that treaps can be extended to work "almost like segment trees", by keeping sums or minima. The segment tree itself is GCP chapter 9 and section 15.2.

### Check yourself

**1. Which technique?** Fixed array, point updates, range maximum.

<details class="answer">
<summary>Nothing moves</summary>

A segment tree. A Fenwick tree handles maxima only in limited cases.

</details>

**2. Which technique?** Insert characters anywhere and count vowels in a block.

<details class="answer">
<summary>Positions move</summary>

An implicit treap. Each node also stores the number of vowels below it.

</details>

**3. True or false.** A treap's `O(log n)` is guaranteed.

<details class="answer">
<summary>Where does the randomness come from?</summary>

False. It is an expected value over the random priorities. A bad case is possible, but very unlikely.

</details>

**4. Predict.** The treap holds `3 1 4`. Reverse all, then add 1 to position 0.

<details class="answer">
<summary>Position 0 after the reversal</summary>

The reversed line is `4 1 3`, so the result is `5 1 3`.

</details>

**5. What changes if** all insertions are known before the first query?

<details class="answer">
<summary>Plan the positions</summary>

You can often compute final places in advance and use a fixed segment tree.

</details>

**6. Explain it back.** Why are treaps slower at the same big-O?

<details class="answer">
<summary>Think about memory</summary>

Links jump around memory, paths are deeper, and each step does more work: push, pull and split.

</details>

**7. Find the bug.** `add` calls `apply(m, d)` but does not glue the pieces back.

<details class="answer">
<summary>Where is the root now?</summary>

The sequence is left in pieces and `root` is stale. `with_range` exists to prevent this.

</details>

### Change one thing

Add "set every value in a block to `x`" next to "add `d`". Keep a flag for an assignment and apply the composition rule of [[DS-09.03]]: a new assignment clears any pending add. Reversal does not interact with either note. Now ask what happens if the block must be **rotated** by `k`. No new note is needed: it is two splits and a merge, as in the deck example of [[DS-15.02]].

**Book shelf for this lesson.** [[book:GCP:284|GCP §15.3.3, treaps as segment trees (p. 281 printed)]] · [[book:CLRS:640|CLRS §17.2, how to augment (PDF 640)]].
