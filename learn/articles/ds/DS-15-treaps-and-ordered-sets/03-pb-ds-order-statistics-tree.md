---
id: DS-15.03
title: "pb_ds order-statistics tree"
level: L6
hard: true
prereqs: [DS-04.04, DS-15.01]
cues: ["pb_ds", "policy based data structures", "find_by_order", "order_of_key", "ordered_set template", "k-th smallest with insert and delete", "rank of a value in a changing set", "running median", "count inversions with a set"]
---

> [!story] The waiting-room question
> A clinic gives each patient an urgency score. Patients arrive and leave. At any moment the nurse asks two things. "How many people waiting are less urgent than this one?" and "What is the score of the tenth least urgent?"
>
> `std::set` stores the scores in order, but `std::distance` to a score walks one node at a time. With 200,000 patients and 200,000 questions that is up to 4 · 10^10 steps.

The tree inside `std::set` already knows the order. What is it missing?

### The picture: junction signs with village counts

[[DS-04.04]] pictured a set as a country road with a sign at every junction. Now each sign also says how many villages lie down each road.

> [!picture] Signs that count
> To reach the eleventh village, you read the counts. If fewer than eleven villages lie to the left, you go right and subtract those you skipped, plus the junction's own village. You never visit them.
>
> | On the road | In the tree |
> |---|---|
> | a junction with its village | a node with its key |
> | villages down the left road | size of the left subtree |
> | "take me to the eleventh" | `find_by_order(10)` |
> | "how many come before Ashby?" | `order_of_key("Ashby")` |
> | updating the signs after a new village | recomputing sizes along the path |
>
> **Where the picture breaks:** road signs are repainted by a crew, one by one. The library recomputes the counts during insertion and rotations, without you seeing it.

> [!picture] A second view: the race results board
> A board at a fun run lists finishers by time. Your **position** is how many finished before you. The **tenth finisher** is a row on the board. These are two opposite questions about one ordered list.
>
> | At the race | In the library |
> |---|---|
> | the board, sorted by time | the tree in order |
> | "how many beat 25 minutes?" | `order_of_key(25)` |
> | "who is in row 10?" | `find_by_order(9)` |
> | a dead heat, two runners on one time | equal keys, which need a tag to tell them apart |
>
> **Where the picture breaks:** a board can print two identical rows. The tree, as normally configured, keeps only one of each key.

![A search tree of seven keys with a subtree size on each node, showing the walk that skips four items to reach the fifth.](img/03.svg)

### The idea in plain words

The GNU compiler ships extra containers in `ext/pb_ds`. One of them is a red-black tree that stores subtree sizes. It behaves like `std::set` and adds two methods: the item at a position, and the position of a key.

### A tiny example by hand

{{code: DS-15/snips.cpp region=pbds-basic}}

The five template arguments are: the key type; the mapped type (`null_type` makes it a set); the comparison; the tree kind; and the node update policy. The last one is what maintains the sizes. You copy this line; nobody types it from memory the first time.

> [!pause] Predict first
> Insert 40, 10, 30, 20, 30. What do `size()`, `find_by_order(2)` and `order_of_key(25)` give?
>
> <details class="answer">
> <summary>Duplicates and positions start at zero</summary>
>
> The second 30 is ignored, so the size is 4. Position 2 holds 30. Two keys are smaller than 25.
>
> </details>

{{code: DS-15/snips.cpp region=pbds-use}}

`find_by_order` counts from 0 and returns an iterator. `order_of_key(x)` returns the number of keys that compare before `x`. The key `x` need not be present.

### The precise version

For a set `S` with a strict order:

- `order_of_key(x)` is the number of `y` in `S` with `y < x`;
- `find_by_order(k)` points at the `y` with exactly `k` smaller keys, or is `end()` when `k ≥ |S|`;
- `insert`, `erase`, `find`, `lower_bound` work as in `std::set`;
- every one of these costs `O(log n)`.

The two queries undo each other: `order_of_key(*find_by_order(k))` equals `k` for every valid `k`.

### Keeping duplicates

A contest multiset needs copies. The safe method is to store pairs `(value, id)`, with a fresh `id` for each copy. All pairs differ, so the tree is a true set. To count values below `x`, ask for the position of `(x, -1)`, which comes before every real copy of `x`.

{{code: DS-15/pbds.hpp region=solve}}

`count(x)` is a difference of two positions. `next_id` only ever grows.

{{trace: DS-15/03.trace.md}}

Read the two copies of 40: they are `40#1` and `40#3`. Erasing one removes the older copy and leaves the other.

### Why it works

> [!why] Position is a count of what you pass
> Every time the walk turns right, it passes the left subtree and one node. Those are exactly the smaller keys.

**Claim.** With correct subtree sizes, the walk returns the right position.

**Proof.** Call `before` the number of keys smaller than everything in the current subtree. At the root it is 0. If `k` is smaller than `before + size(left)`, the answer is on the left, and `before` is unchanged. If `k` equals it, the current node has exactly `k` smaller keys. Otherwise the answer is on the right, and `before` grows by `size(left) + 1`. Each step goes down one level, so the walk ends. A red-black tree has height `O(log n)`.

**Pairs.** For pairs, `(a, i) < (b, j)` when `a < b`, or `a = b` and `i < j`. All ids are at least 0, so `(x, -1)` lies after every pair with a smaller value and before every pair with value `x`.

**Check.** In the trace, `count_less(55)` is 2: the two copies of 40.

### What it costs

Each operation is `O(log n)`. A node carries a key, a size, a colour and three pointers. Memory per item is a few dozen bytes, plus the allocator's overhead. The constant is higher than for a Fenwick tree. For 200,000 operations either is fast.

> [!pause] One quick question
> You know all values in advance. Which structure answers "rank" and "k-th" with less memory?
>
> <details class="answer">
> <summary>Think of compression</summary>
>
> A Fenwick tree over the sorted distinct values, with a count in each place. The k-th is found by the binary descent of [[DS-07.04]].
>
> </details>

### Example problem E1: the middle of a changing crowd

> Heights arrive and leave one at a time. After each event, print the lower median of the heights present. Up to 200,000 events.

The lower median of `m` items is the item at position `(m − 1) / 2`, rounded down. With a `RankedBag`, that is one call: `kth((size() - 1) / 2)`.

Heights 170, 160, 180 arrive: the median is 170. Then 175 arrives: the four heights are 160, 170, 175, 180, and position 1 holds 170. Then 160 leaves: the median of 170, 175, 180 is 175.

Why not two heaps? Two heaps find a median well, but removal from the middle of a heap needs extra bookkeeping. The ordered tree removes any item directly.

### A second example: how many earlier ones are bigger

Count the pairs `i < j` with `a[i] > a[j]` in one pass. Before inserting `a[j]`, the number of earlier values greater than it is `size() − count_less(a[j]) − count(a[j])`. For `3 1 2` the three steps add 0, 1 and 1, giving 2 inversions. [[DS-07.03]] solves the same task with a Fenwick tree, which is faster but needs compression.

### Variant: a map with ranks

Replace `null_type` with a value type, and each key carries data, like `std::map`. The position methods work the same way. This gives "the name of the runner in row 10" without a second lookup.

### When not to use it

The library is a GNU extension. It works with g++, which Codeforces, AtCoder and most judges offer, but not with every compiler. It cannot hold your own extra field, such as a subtree sum, without writing a custom node update policy. It cannot reverse a range or insert at a position. For those, write the treap of [[DS-15.02]].

### A third example: a window that slides

For the list 5, 2, 8, 1, 9 print the median of every three neighbours. The bag holds 5, 2, 8, and `kth(1)` is 5. Remove 5 and insert 1: the bag holds 1, 2, 8, and the median is 2. Remove 2 and insert 9: it holds 1, 8, 9, and the median is 8.

Each step is one removal, one insertion and one question. With two heaps you would need to mark removed values and clean up later. Here a removal is an ordinary operation. For contest limits up to about 200,000 this convenience is worth its price.

### Where the picture breaks

The signs suggest you may read any count you like. You may not. Only the two methods are offered. The sizes themselves sit inside the library, and asking for "the number of items in the left subtree" takes a custom policy.

### Mistakes and misconceptions

> [!watch] Using less_equal to keep copies
> `tree<int, …, less_equal<int>, …>` looks clever. After inserting 5, 5, 9 the size is 3. But `find(5)` fails, `erase(5)` removes nothing, and `lower_bound(5)` returns 9. In the checking build with `-D_GLIBCXX_DEBUG` the program aborts. Use pairs.

> [!watch] Expecting copies from the version with `less`
> You insert 5 twice, and `size()` says 1. With `less<int>` the tree is a set, and the second insertion is ignored without a message. Later ranks are too small. Store pairs `(value, id)` with different ids, so that equal values are different keys.

> [!watch] Counting positions from 1
> In the tree 10, 20, 30, `kth(1)` returns 20. Positions begin at 0, so the smallest is `kth(0)`. If the statement asks for "the k-th smallest" and counts from 1, pass `k - 1`.

> [!watch] Forgetting that the count is strict
> With 10, 20, 30, `count_less(20)` is 1. The rank of 20 counting from 1 is that plus one.

> [!watch] Reusing ids
> If the id is `size()`, then insert 5, insert 7, erase 5, insert 7 repeats the pair `(7, 1)`. The insert is ignored. The program then reported size 1 and `count(7) = 0`, since `count` relies on `next_id`.

> [!watch] Using `*` on `end()`
> With one element, `find_by_order(1)` returns `end()`. Reading `*end()` has no defined result: it may crash, or give a number that looks fine. Test `k < size()` before you ask, or compare the iterator with `end()`.

> [!watch] Subtracting positions the wrong way
> `order_of_key` returns an unsigned type. For 1, 2, 3, `order_of_key(1) − order_of_key(3)` printed 18446744073709551614. Cast to `int` first.

> [!watch] Erasing a guessed pair
> `erase({5, 0})` removed nothing when the copy of 5 had id 1. Find the copy with `lower_bound({5, -1})`, then erase that iterator.

> [!booknote] What the book shows
> [[book:CP4-1:120|CP4-1 §2.3.4 (pp. 90–91 printed)]] introduces the tree with `#include <bits/extc++.h>` and asks what to do about duplicates. Including the two `ext/pb_ds` headers, as above, is enough. [[book:CLRS:633|CLRS §17.1]] builds the same structure from a red-black tree and counts ranks from 1.

### Check yourself

**1. Compute.** The bag holds 2, 4, 4, 7. What is `count_less(4)`, and what is `count(4)`?

<details class="answer">
<summary>Below, then equal</summary>

One item is below 4, so `count_less(4)` is 1. There are two copies of 4.

</details>

**2. Predict.** Same bag: `kth(2)`?

<details class="answer">
<summary>Positions 0, 1, 2</summary>

The order is 2, 4, 4, 7, so position 2 holds 4.

</details>

**3. True or false.** `order_of_key(x)` requires `x` to be in the set.

<details class="answer">
<summary>It counts smaller keys</summary>

False. It counts the keys below `x`, present or not.

</details>

**4. What changes if** you want the k-th **largest**?

<details class="answer">
<summary>Turn the position round</summary>

Use `find_by_order(size() - k)` for `k` counted from 1. Or build the tree with `std::greater`.

</details>

**5. Which technique?** Ranks with updates, all values known offline, very tight memory.

<details class="answer">
<summary>Compress</summary>

A Fenwick tree over the compressed values. It needs one number per value and no pointers.

</details>

**6. Find the bug.** `if (s.find_by_order(k) != nullptr)`

<details class="answer">
<summary>What type is returned?</summary>

It returns an iterator, not a pointer. Compare with `s.end()`.

</details>

**7. Explain it back.** Why does the pair method work?

<details class="answer">
<summary>Make every key distinct</summary>

Distinct ids make all keys different, so the set keeps every copy. The order still sorts by value first.

</details>

### Change one thing

Replace values by strings. `RankedBag` with `std::pair<std::string, int>` answers "how many names come before this one". Now ask for the sum of the `k` smallest values. The library tree stores sizes only, so it cannot answer. That is the step to your own treap, with a `sum` field beside `size`.

**Book shelf for this lesson.** [[book:CP4-1:117|CP4-1 §2.3.4, order statistics tree (p. 87 printed onwards)]] · [[book:CLRS:633|CLRS §17.1, dynamic order statistics (PDF 633)]].
