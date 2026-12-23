---
id: DS-15.01
title: "Treap split and merge"
level: L6
hard: true
prereqs: [DS-04.03, DS-09.01]
cues: ["treap", "randomised balanced binary search tree", "split and merge", "random priority", "balanced BST from scratch", "ordered set with insert and erase", "k-th smallest with updates", "Cartesian tree"]
---

> [!story] The leaderboard that will not sit still
> A games café keeps a score board. Scores arrive all evening, some get withdrawn, and players keep asking "how many scores are below mine?". There are up to 200,000 changes and questions. A sorted `vector` answers questions fast, but each new score shifts half the list. That is about 100,000 moves per change, or 10^10 moves in total.
>
> A plain search tree from [[DS-04.03]] makes changes cheap, until scores arrive in rising order. Then it becomes one long chain. An AVL or red-black tree would fix that, but it is a long program to type under contest pressure.

Can a search tree stay balanced with no balance rules at all?

### The picture: lottery tickets on the mobile

Keep the hanging mobile of [[DS-04.03]]. Each arm has a tag, smaller tags hang left, larger hang right. Now give every tag a second thing: a random lottery ticket. The new rule says that a tag with a smaller ticket always hangs above a tag with a larger one.

> [!picture] Tags with tickets
> The shop no longer measures how lopsided the mobile is. It draws a ticket for each new tag and obeys two rules: keys run left to right, tickets grow downwards. Because the tickets are random, the tag that lands on top is a random one. A random top tag cuts the rest into two fair-sized groups most of the time.
>
> | In the shop | In the treap |
> |---|---|
> | the number on the tag | `key`, the search order |
> | the lottery ticket | `pri`, the priority |
> | smaller ticket hangs higher | heap order |
> | smaller keys left, larger right | search tree order |
> | the whole mobile | the treap, held by its root |
> | two mobiles, one with all small tags | the two arguments of `merge` |
>
> **Where the picture breaks:** a real mobile swings and balances by weight. The treap never weighs anything. Only the tickets decide the shape, even if luck makes one side heavier.

The word **treap** joins "tree" and "heap". It is a search tree by key and a heap by ticket, at the same time.

> [!picture] A second view: unzipping a jacket
> Cutting a treap at a score `x` is like opening a zip. You walk down one path. Every node you meet goes to the left flap or the right flap, and takes one whole side with it. Joining two treaps is closing the zip again, choosing which tooth comes next by ticket.
>
> | With the zip | In the program |
> |---|---|
> | the path the slider takes | the search path for `x` |
> | a tooth going left | the node and its left side join the first part |
> | a tooth going right | the node and its right side join the second part |
> | closing the zip | `merge`, one node at a time from the top |
>
> **Where the picture breaks:** zip teeth alternate neatly. A split may send many nodes in a row to the same side.

![Seven keys arranged left to right by value and top to bottom by ticket, with a dashed cut at 65.](img/01.svg)

### The idea in plain words

Every treap operation is built from two moves. **Split** cuts one treap into "everything small" and "everything else". **Merge** joins two treaps when all keys of the first come before all keys of the second. To add a key, split where it belongs, then merge the three parts. To remove one, find it and merge its two children.

### A tiny example by hand

> [!pause] Predict first
> Keys 50, 30, 70 have tickets 12, 25, 18. Which key is at the top, and where do the other two hang?
>
> <details class="answer">
> <summary>Read the tickets first</summary>
>
> Ticket 12 is the smallest, so 50 is the root. The key 30 is smaller than 50, so it hangs left. The key 70 is larger, so it hangs right.
>
> </details>

The table below was printed by the program. A shape is written `key(left, right)`, and a dot means an empty side.

{{trace: DS-15/01.trace.md}}

Look at the split at 65. Node 50 is below 65, so 50 and its whole left side are settled at once. Only its right side still needs cutting. Each row moves one level down, so the number of rows is at most the height.

### The precise version

A **treap** is a binary tree whose nodes hold a key and a priority. For every node `v`:

1. all keys in the left subtree are smaller than the key of `v`, and all keys in the right subtree are larger;
2. the priority of `v` is not larger than the priority of either child.

Keys are distinct here. Each node also stores `size`, the number of nodes in its subtree.

```pseudo
split(v, x):                     returns (keys < x, keys >= x)
    if v is empty: return (empty, empty)
    if key(v) < x:
        (a, b) = split(right(v), x)
        right(v) = a; recompute v
        return (v, b)
    else:
        (a, b) = split(left(v), x)
        left(v) = b; recompute v
        return (a, v)

merge(a, b):                     all keys in a < all keys in b
    if a is empty: return b
    if b is empty: return a
    if pri(a) < pri(b): right(a) = merge(right(a), b); recompute a; return a
    else:               left(b)  = merge(a, left(b));  recompute b; return b
```

"Recompute" means `size = 1 + size(left) + size(right)`.

### Why split and merge are correct

> [!why] Each step settles a node together with one whole side
> If a node's key is below `x`, so is everything on its left. Nothing there needs to move.

**Claim for split.** It returns two valid treaps holding exactly the keys below `x` and the rest.

**Proof by induction on the subtree size.** An empty tree is trivial to check: both parts are empty. Now let `v` have a key below `x`. Every key on its left is smaller still, so `v` and the left side belong to the first part. The right side is smaller than the whole tree, so by induction it splits correctly into `a` and `b`. Keys in `a` are larger than the key of `v`, so hanging `a` on the right keeps search order. Their priorities were already not smaller than that of `v`, because they came from below `v`. So heap order holds. The other case is the mirror image.

**Claim for merge.** The root of the answer must have the smallest priority of all nodes. In a treap that is one of the two roots. Say it is the root of `a`. Its left side stays. Everything else, its right side and all of `b`, must go on its right, and both contain only larger keys. That is the smaller merge we call. The same argument covers `b`.

**Check on the trace.** The first merge row compares tickets 12 and 18. Node 50 wins, and the rest is merged under its right side. That matches the proof.

> [!pause] One quick question
> Why must every key in `a` be smaller than every key in `b` before you call `merge(a, b)`?
>
> <details class="answer">
> <summary>Look at where b ends up</summary>
>
> Merge never looks at keys. It hangs `b`, or parts of it, to the right of nodes from `a`. If a key in `b` were smaller, it would sit on the wrong side and searches would miss it.
>
> </details>

### Why the height stays small

Sort the keys and number them 1 to `n`. When is key `j` an ancestor of key `i`? Look at the block of keys from `i` to `j`. Whichever of them has the smallest ticket sits above the others and separates them. So `j` is above `i` exactly when `j` holds the smallest ticket in that block.

The block has `|i − j| + 1` keys, and each is equally likely to win. So the chance is `1 / (|i − j| + 1)`. The depth of key `i` is its number of ancestors. By linearity of expectation, the expected depth is the sum of these chances.

$$E[\text{depth of } i] = \sum_{j \ne i} \frac{1}{|i-j|+1} \le 2\left(\tfrac{1}{2} + \tfrac{1}{3} + \dots + \tfrac{1}{n}\right) \le 2\ln n$$

In words: the average depth of any key is at most about `2 ln n`, whatever order the keys arrived in. For a million keys, `2 ln n` is about 28.

The same argument shows a second fact. With distinct keys and distinct priorities there is **exactly one** treap. The smallest priority must be the root, the keys split around it, and each side repeats. The history of insertions cannot matter.

### What it costs

`split` and `merge` walk one path each, so they cost `O(height)`, which is `O(log n)` on average. Insert and erase are a constant number of these walks. Memory is one node per key: here five 4-byte fields, so 20 bytes. `n = 200,000` needs about 4 MB.

"Expected" refers to the tickets, not to the input. An enemy who cannot see your random numbers cannot build a bad case.

The heights below were measured by inserting 1, 2, 3, … in order.

{{trace: DS-15/height.run.md}}

### The code

The node and its bookkeeping come first. Index 0 means "no node". It has size 0, so `t[t[v].left].size` is always safe.

{{code: DS-15/treap.hpp region=node}}

`tickets` is a `std::mt19937`, so `tickets()` returns a number up to about four billion. Equal tickets are then rare, and they do no harm when they happen.

{{code: DS-15/treap.hpp region=split-merge}}

The structured binding `auto [small, big] = split(...)` unpacks the returned pair. In `split`, the recursive call finishes before `t[v].right` is written. In `merge`, the winner stays in place and receives the result of a smaller merge.

{{code: DS-15/treap.hpp region=update}}

`insert` asks `contains` first. Without that, a second copy of the key would enter and the distinct-key rule would break. `erase_at` needs no split: the two children of the doomed node are already in the right order for `merge`.

### Example problem E1: seats by ticket number

> A theatre sells seat numbers in any order, and some are returned. After each event, print how many sold seats have a number below `x`. Up to 200,000 events.

The set of sold seats changes, so sorting once is not possible. Each seat is a key. Selling is `insert`, returning is `erase`, and the question is a walk that counts.

Walk from the root towards `x`. Every time you go **right**, the current node and its whole left side are below `x`, so add `size(left) + 1`. Every time you go left, add nothing. This is `rank` in [[DS-15.05]], and it costs `O(log n)`.

Sell 40, 10 and 30, then ask for `x = 35`. The answer is 2, the seats 10 and 30. Return 10 and ask again: the answer is 1.

### A second example: joining two queues

Two ticket queues are sorted, and every number in the first is below every number in the second. Merging them as lists costs `O(n)`. As treaps it is one `merge`, along two paths. The reverse move, "cut off everyone from number 500 upwards", is one `split`. A `std::set` has no way to do either in `O(log n)` through its standard interface.

### Variant: inserting by rotations

Many books and older codes insert differently. Add the key as a leaf, like a plain search tree. Then, while its ticket is smaller than its parent's, **rotate** it up one level, using the rotations of [[DS-04.03]].

{{code: DS-15/rot.hpp region=rotate}}

It builds the same treap, by the uniqueness fact above. It does fewer writes per insert. It is harder to extend to sequences, so the rest of this article uses split and merge.

### Where the picture breaks

The mobile suggests a shape that somebody adjusts. Nobody does. The shape is fully determined by keys and tickets, and "balanced" only holds with high probability. A single run can give a height of twice the average. Also, the zip picture ignores recursion: a split rebuilds links while returning, from the bottom up.

### Mistakes and misconceptions

> [!watch] Inserting a key that is already there
> Calls: insert 5, insert 5, ask for position 1. Correct output ends `none`. Without the `contains` check the program prints `5`, because two copies went in. The set rule was broken at the second insert.

> [!watch] Forgetting to recompute sizes in split
> Insert 6, 8, 1, 2, 3, then ask for position 3. The right answer is 6 with size 5. The broken program answered 2 and claimed size 7. Every node whose child changes must be recomputed.

> [!watch] Merging in the wrong order
> Insert 1, then 2, then ask whether 1 is present. Calling `merge(merge(big, new), small)` prints 0. Merge trusts you about the order and never checks a key.

> [!watch] Forgetting the root itself when counting
> With keys 1, 2, 3, the count below 3 is 2. Writing `count += size(left)` without `+ 1` prints 1. Going right skips the left side **and** the current node.

> [!watch] Not reducing k when you go right
> Insert 5, 6, 2, 9 and ask for position 1. The answer is 5. Writing `k -= before` instead of `k -= before + 1` gives 6.

> [!watch] Tickets that are all equal
> With every ticket set to 7, inserting 1 to 1,000 in order gives height 1,000. The tree is a legal treap and a useless one. Ties are harmless only when they are rare.

> [!watch] Merging twice instead of splitting first
> Insert 2, then 1, by `merge(merge(a, b), new)`. The new key lands at the far right. A search then finds 2 but not 1. The new node goes **between** the two parts.

> [!booknote] What the books do
> [[book:GCP:284|GCP §15.3 (pp. 276–281 printed)]] calls the priority a weight, and also puts the smallest on top. It builds the treap over array positions, which is [[DS-15.02]]. Its sample code draws weights with `rand()`. On this MinGW compiler `rand()` returns at most 32,767, so large treaps get many equal weights. The table above shows the measured heights are still reasonable at these sizes. `std::mt19937` removes the question.

### Check yourself

**1. Draw it.** Keys 1, 2, 3 with tickets 3, 1, 2. What is the shape?

<details class="answer">
<summary>Smallest ticket first</summary>

Key 2 has ticket 1 and is the root. Key 1 goes left and key 3 goes right: `2(1, 3)`.

</details>

**2. True or false.** The same keys and tickets can give two different treaps if inserted in another order.

<details class="answer">
<summary>Think about the root</summary>

False, when keys and tickets are distinct. The smallest ticket must be the root, and each side is forced in the same way.

</details>

**3. Compute.** You split `2(1, 3)` at `x = 3`. Which nodes does the walk visit?

<details class="answer">
<summary>Follow the search for 3</summary>

It visits 2, which is below 3, and turns right. It visits 3, which is not below 3, and turns left into nothing. Two nodes.

</details>

**4. Change one thing.** What if `split` used `<=` in place of `<`?

<details class="answer">
<summary>Where does x itself go?</summary>

Keys equal to `x` join the first part. That is useful for duplicates, but `rank` and `insert` must agree on which side equals go.

</details>

**5. Explain it back.** Why is key `j` an ancestor of key `i` only if `j` has the smallest ticket in the block between them?

<details class="answer">
<summary>Think about who separates them</summary>

If another key in the block had a smaller ticket, it would be above both. It would then send `i` and `j` to different sides, or be `i` itself.

</details>

**6. Price it.** A million keys: roughly how deep is a typical key?

<details class="answer">
<summary>Use two natural logs</summary>

At most about `2 ln(10^6)`, near 28 on average. The whole height is larger. The measured height was 47.

</details>

**7. Find the bug.** A student writes `erase` as "split at `x`, then drop the whole second part". What goes wrong?

<details class="answer">
<summary>What else is in that part?</summary>

The second part holds `x` and every larger key. Only one node may be removed, so the walk to that node is needed, or a second split just above `x`.

</details>

### Change one thing

Allow duplicate scores. Remove the `contains` test, and let `split` send equal keys to one fixed side. Ranks still work, because they count strictly smaller keys. `erase` should remove **one** matching node, which `erase_at` already does. The next lesson changes something bigger: it stops storing keys at all.

**Book shelf for this lesson.** [[book:GCP:284|GCP §15.3, splitting and merging (p. 276 printed)]] · [[book:CLRS:633|CLRS chapter 17, augmenting search trees (PDF 633)]].
