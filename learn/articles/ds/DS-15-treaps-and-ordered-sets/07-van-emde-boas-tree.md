---
id: DS-15.07
title: "The van Emde Boas tree: successor in O(log log U)"
level: L7
hard: true
prereqs: [DS-15.03]
cues: ["predecessor and successor among small integer keys", "faster than O(log n) ordered set", "keys below 2^20 or 2^24", "van Emde Boas"]
---

A `std::set` answers "what is the next key after x?" in `O(log n)`. If the keys are integers below `U`, we can do better: `O(log log U)`. For `U = 2^32` that is about 5 steps.

### The idea in plain words

Cut a key into two halves of its bits. The **high half** says which **cluster** the key is in. The **low half** says where it is inside the cluster. With `U = 2^16` there are 256 clusters of 256 keys each.

Each node keeps:

- its clusters, each a smaller tree over the low half,
- a **summary**, another smaller tree that records which clusters are non-empty,
- its **minimum** and **maximum**.

Halving the number of bits at each level is the whole point. 32 bits become 16, then 8, then small enough to finish. Binary search over bits, not over keys.

### The two rules that make it fast

A recursion that calls itself twice on half the bits would cost `O(log U)`. Two rules make sure only one real call happens.

**Rule 1: the minimum is not stored in any cluster.** It lives only in the node. So putting the first key into an empty tree is instant.

**Rule 2: check the maximum before going down.** For a successor, if the key's own cluster has a maximum larger than the low half, the answer is inside that cluster. Otherwise ask the summary for the next non-empty cluster and take its minimum, which is known at once. Either way, **one** recursive call.

In insert, a new key may need two calls: one to mark the cluster in the summary and one to insert into the cluster. But when the summary call is needed, the cluster was empty, so inserting into it is instant.

### A small example

Take `U = 16`, so clusters of 4. Insert 2, 3, 7, 14.

| stored as | value |
|---|---|
| node minimum | 2 |
| cluster 0 | {3} |
| cluster 1 | {3} (meaning key 7) |
| cluster 3 | {2} (meaning key 14) |
| summary | {0, 1, 3} |
| node maximum | 14 |

**Successor of 3.** Cluster 0 has maximum 3, not more than the low half 3. The summary says the next non-empty cluster after 0 is 1. Its minimum is 3, so the answer is `1·4 + 3 = 7`.

### Stopping early

Once a block has 64 keys or fewer, a single 64-bit word holds it. "Next set bit" is one machine instruction. This removes the bottom levels and most of the memory.

### The program

Input: `bits q`, then `+ x` to insert, `- x` to erase, `? x` to test, and `> x` for the smallest key larger than `x` (or -1).

{{code: DS-15/veb.contest.cpp}}

### Why erase is correct

Removing the minimum needs a replacement, since it is not stored below. The first key of the first non-empty cluster is pulled up, and then **that** key is deleted from its cluster. If the cluster becomes empty, the deletion below was instant, because it held one key. So only one of the two calls does real work again.

The maximum is repaired from the summary: the last non-empty cluster's maximum, or the minimum if nothing is left below.

### What it costs

Time is `O(log log U)` for insert, erase, contains and successor. Memory is the catch. A node with `k` bits reserves about `2^(k/2)` cluster pointers, even though clusters are created only when used. For `U = 2^24` this is comfortable. For `U = 2^32` use hash maps for the clusters, or use a different structure.

### When to use it

- Keys are integers in a known, moderate range and you do very many successor queries.
- Otherwise: a bitset with a few summary levels of 64 ([[DS-16]]) is shorter and often faster in practice. An ordered set ([[DS-15.03]]) also counts ranks, which this tree does not.

### Common mistakes

- **Storing the minimum in a cluster as well.** Then insert into an empty node is no longer instant, and the time bound is lost.
- **Two real recursive calls.** In insert, only call into the summary when the cluster was empty. In successor, decide with the cluster maximum before going down.
- **Forgetting duplicates.** This is a set. Inserting a key twice must change nothing, so test `contains` first.
- **Shifting by 64.** In the word-sized base case, `~0ULL << 64` is undefined. Handle `x = 63` separately, as the program does.
- **Allocating the whole universe.** Create clusters only when a key arrives.
- **Using keys outside the range.** Nothing checks them. A negative key or one of at least `U` reads out of bounds.

To find a **predecessor**, mirror the successor code: swap minimum with maximum, and remember that the minimum is not stored in a cluster, so test it last.

### Check yourself

1. Why is inserting into an empty node instant?

<details class="answer">
<summary>Answer</summary>

It only sets the minimum and maximum. Nothing goes into a cluster.

</details>

2. In successor, when do we ask the summary?

<details class="answer">
<summary>Answer</summary>

When the key's own cluster is empty or has no key larger than the low half.

</details>

3. How many times can 32 bits be halved before at most 6 remain?

<details class="answer">
<summary>Answer</summary>

Three times: 16, 8, 4.

</details>
