---
id: DS-17.02
title: "Dynamic sparse trees"
level: L7
hard: true
prereqs: [DS-17.01]
cues: ["sparse segment tree", "dynamic segment tree", "coordinates up to 10^9", "create nodes on demand", "online queries without compression"]
---

> [!story] The road of a billion markers
> A highway has a marker every metre for a million kilometres, numbered 0 to 999,999,999. Sensors report "`x` cars passed marker `p`". The office asks "how many cars between markers `l` and `r`?" The next question depends on the last answer, so you cannot read them all first.

A segment tree over the markers needs about four billion slots. That is gigabytes. Yet after 200,000 reports, at most 200,000 markers hold anything.

In [[DS-10.05]] you squeezed big values into ranks, **coordinate compression**. It needs every value before the tree is built. Here the values arrive one by one. So build the tree one node at a time, as it is needed.

### The picture: a filing cabinet that grows

> [!picture] Drawers built on first use
> An archive covers a billion file numbers. It does not buy a billion drawers. It starts with one label covering everything. When a file for number 731 arrives, the clerk adds a shelf for the half containing 731, then the quarter, and so on down. Halves nobody used stay as a blank space that everyone reads as "nothing here".
>
> | In the archive | In the program |
> |---|---|
> | a label covering a range of numbers | a node |
> | a blank space | child index 0 |
> | "nothing here" | a sum of zero |
> | adding a shelf | `push_back` of a node |
> | all shelves in one long room | the node pool `t` |

**Where the picture breaks.** A real archive could reuse an empty shelf. This tree never frees a node, even if its sum returns to zero.

![A tree over 0 to 15 with only the paths to positions 3 and 12 built.](img/02.svg)

### The idea in plain words

The shape of a segment tree is fixed by the range: the root covers everything, and each node splits in half. So a node does not need to exist to know its range. Store only the nodes some update has passed through. A missing child stands for a block of zeros.

> [!pause] First sub-idea
> A tree covers positions 0 to 15 and nothing has been added. How many nodes exist, and what is the sum of positions 5 to 9?
>
> <details class="answer">
> <summary>Reading is free</summary>
>
> One node, the root. The sum is 0, and asking creates nothing.
>
> </details>

### The second picture: a family tree of answers

> [!picture] A list of relatives
> You record a family tree only for people who have been mentioned. An unmentioned branch is not drawn, and nobody thinks it is full of people.
>
> | In the family tree | In the program |
> |---|---|
> | a person on the chart | a created node |
> | an undrawn branch | index 0 |
> | the chart's order of writing | the order of `push_back` |
> | "look up the line" | a root-to-leaf walk |

**Where the picture breaks.** A missing relative is unknown. A missing node is known exactly: everything under it is zero, or whatever default you chose.

### The rule

1. Keep all nodes in one array. Index 0 means "no node". Index 1 is the root.
2. **Update:** walk from the root to the leaf. Add to each node's sum. Before stepping to a child that is 0, append a new node and record its index.
3. **Query:** walk the usual cover. A node index of 0 returns 0 at once. A query never creates anything.

```pseudo
add(pos, v):
    k ← root; [lo, hi] ← whole range
    loop:
        sum[k] ← sum[k] + v
        if lo = hi: stop
        mid ← lo + (hi - lo) / 2
        choose the half containing pos; create that child if it is 0
        move to it
```

Why indices and not pointers? The array may move when it grows. An index survives that. A reference such as `Node& n = t[k]` does **not** survive a `push_back`, and using it afterwards is a memory error.

{{code: DS-17/sparse.hpp region=sum}}

### A worked example by hand

The range is 0 to 15. Add 2 at position 3, 5 at 12, 1 at 2, then 1 at 3. Guess the node counts first.

{{trace: DS-17/02.trace.md}}

The first add builds four nodes under the root. The second goes the other way at the top, so it builds four more. Position 2 shares all but the leaf with position 3, so it builds one. The last add builds none. The last column is the first position where the running total reaches 4. That walk goes left when the left sum is large enough, and otherwise subtracts it and goes right, as in [[DS-10.02]].

> [!pause] Second sub-idea
> Why does the walk never need to create a node?
>
> <details class="answer">
> <summary>Zeros are never chosen</summary>
>
> A missing left child has sum 0, which cannot reach a positive target. So the walk goes right. It only ends where something is stored.
>
> </details>

### Why it works

> [!why] One sentence
> Every node that would hold a non-zero sum exists, and a missing node really is zero.

**Claim.** After any updates, for every node of the full imaginary tree, the stored sum equals the sum over its range, and a node that does not exist has range sum 0.

**Start.** Only the root exists, with sum 0. All other ranges are zero.

**Update at** `pos`**.** The only ranges whose sum changes are those containing `pos`. They are exactly the nodes on one root-to-leaf path. The walk creates each missing one, starting at 0, and adds `v`. All other ranges are unchanged.

**Query.** It returns the sum of the covering nodes, or 0 for missing ones. Both equal the true range sums.

The code assumes the values are non-negative for `first`, because it chooses a side by comparing sums. With negative values the running total can fall again, and that search needs prefix maxima.

### What it costs

The depth of a tree over 10^9 positions is 30, since `2^30` is above 10^9. One update touches at most 31 nodes, so `q` updates use at most about `31q` nodes and `O(q log C)` time, where `C` is the size of the range. Each node here takes 16 bytes.

In a measured run, 200,000 random additions created 2,685,243 nodes, about 43 MB. That is less than `31 × 200,000`, because the top levels are shared.

Lazy operations are dearer. Pushing a tag needs both children to exist. In the same test, 200,000 random paints created 8,343,485 nodes of 24 bytes, about 200 MB. Check the memory limit before you choose this.

> [!pause] Third sub-idea
> If all positions were known before the run, would you still use a sparse tree?
>
> <details class="answer">
> <summary>Compression is smaller</summary>
>
> Usually not. A compressed array of 200,000 slots is far smaller and faster. Laaksonen says the same [[book:GCP:282|(p. 274)]].
>
> </details>

### Painting ranges on demand

The second structure counts painted positions under "paint `[l, r]` on" and "paint `[l, r]` off". It is the lazy tree of [[DS-09.03]] with children created at push time. A node keeps `on`, the number of painted positions, and a tag with three states: none, all off, all on.

The query does not push at all. When it meets a node with a tag, the whole block has one colour. The answer is the overlap length or zero.

{{code: DS-17/sparse.hpp region=cover}}

The length of a block is not stored. It comes from the range carried down the recursion. Pass the correct left and right lengths to push, or the counts drift.

### Example problem E1: the booking office

**Statement.** Days are numbered up to 10^9. Requests book or cancel all days `l` to `r`. After each request, print the number of booked days. Requests are encrypted with the previous answer.

**First thought.** Keep a set of disjoint intervals. It works, but merging and splitting intervals has many edge cases.

**Key observation.** Booked and cancelled are two colours, and the answer is the count of "on". Encryption rules out compression.

**Solution.** `paint(l, r, 1)` or `paint(l, r, 0)`, then `count(0, C-1)`, which reads the root's answer in one step. With 100,000 requests expect at most a few million nodes.

### A second example: the k-th free ticket

Tickets 1 to 10^9 start free. Sell ticket `x`, or name the `k`-th free ticket. Store the number of **sold** tickets. A node of length `len` then holds `len - sold` free ones, and a missing node holds `len`. The walk goes left if the free count there is at least `k`. The default is no longer zero, and it depends on the length. That is the general rule: a missing node stands for the untouched value of its whole block.

### A third example: a set of numbers

Insert numbers up to 10^9 and ask how many lie in `[l, r]`. This is the sum tree with `add(x, 1)`. A balanced-tree set with order statistics ([[DS-15.01]]) does it in less memory. The sparse tree wins when you also need tags on ranges, or when you will merge trees ([[DS-17.05]]).

### Where the picture breaks

- **The archive never shrinks.** Cancelling a booking leaves its nodes behind.
- **Missing does not always mean zero.** For a minimum tree, a missing node must mean "infinity" or the starting value.
- **A walk on a half-built tree must not dereference index 0 blindly.** Here index 0 is a real empty node with zeros, which is what makes `t[t[k].left].sum` safe.

### Mistakes and misconceptions

> [!watch] Using a strict test in the walk
> Add 4 at position 3 and ask for the 4th item. The right answer is 3, and `need < onLeft` wanders right and prints 999,999,999.

> [!watch] No check against the total
> Ask an empty tree for the second item. It should print -1, but the walk ends at the last position.

> [!watch] Adding only at the leaf
> Add 1 at position 9 and ask for positions 8 to 11. It prints 0, because ancestors were never updated.

> [!watch] Keeping the tag after pushing
> Paint 0 to 9 on, position 0 off, then ask. The tag remains on the root, so it answers 10 instead of 9.

> [!watch] Forgetting to recompute the parent
> Paint 4 to 6 on and count 3 to 9. Without the pull step the root keeps 0.

> [!watch] Ignoring a tag while reading
> Paint 2 to 8 on and count 5 to 12. The children of the tagged node are stale or missing, and the program prints 1 instead of 4.

> [!watch] Off-by-one block length
> Paint 4 to 6 on. Using `hi - lo` as the length counts 1 day instead of 3.

### Check yourself

**1. Compute.** How many nodes at most does one point update create for a range of size 16?

<details class="answer">
<summary>One per level below the root</summary>

Four: the root exists, and the path has four more levels.

</details>

**2. Predict.** After adding at 0 and at 15, how many nodes exist including the root?

<details class="answer">
<summary>The paths split at once</summary>

Nine: the root, and two separate paths of four nodes each.

</details>

**3. Find the bug.** `Node& a = t[k]; t.push_back({}); a.left = 5;`

<details class="answer">
<summary>The array moved</summary>

`push_back` may reallocate, so `a` dangles. Write through the index again after the push.

</details>

**4. What changes if** every position starts at 7 instead of 0?

<details class="answer">
<summary>Defaults scale with length</summary>

A missing node of length `len` means `7 × len`. New nodes start with that value.

</details>

**5. True or false.** Queries increase the node count.

<details class="answer">
<summary>Reading is free</summary>

False for the sum tree. In the paint tree, a count never pushes, so it creates nothing either.

</details>

**6. Which technique?** All positions arrive before the first question.

<details class="answer">
<summary>Compress</summary>

Sort the positions and use a normal array tree. It is smaller and faster.

</details>

**7. Explain it back.** Why is a missing child safe to read as zero?

<details class="answer">
<summary>No update ever passed it</summary>

Every update creates each node on its path. So a node that does not exist has had no update anywhere below it.

</details>

**Change one thing.** Make the range `-10^9` to `10^9`. Which line computes `mid`, and why is `(lo + hi) / 2` now risky for negative sums? Test with `lo = -3` and `hi = -2`.

### Book shelf for this lesson

[[book:GCP:281|GCP §15.2.2 (pp. 273–274)]] introduces dynamic and sparse trees with pointer nodes. This lesson uses a pool of indices instead, which is easier to reuse for persistence and merging.
