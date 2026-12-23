---
id: DS-10.02
title: "Walking down for the k-th or first good position"
level: L5
hard: false
prereqs: [DS-10.01, DS-08.03]
cues: ["first day the balance reaches x with updates and negative values", "first block of k consecutive free seats", "leftmost position where a condition becomes true", "descend a segment tree with several fields", "hotel rooms: find k adjacent empty rooms"]
---
> [!story] The savings jar
> A jar starts empty. Over n days, money goes in or comes out, so the daily entries can be positive or negative. You may correct any entry at any time. The question is: "what is the first day on which the jar holds at least x?"
>
> Adding day by day works, at O(n) per question. [[DS-08.03]] showed a faster walk for running totals: go left if the left half already reaches the target, otherwise subtract and go right. But that walk needed every value to be at least 0.

Why did it need that? Take the entries 1 and −1. The whole jar holds 0 at the end. Ask for the first day it holds at least 1. The answer is day 0. The old walk looks at the root's sum, sees 0, and says "never". A half can end low and still have been high **on the way**.

So the card needs a second field: the highest value the jar reaches while passing through this block. With that field, the walk works again, with any signs.

### The picture: a hiking trail split into stages

> [!picture] Finding where you first climb above a height
> A long trail is split into stages. For each stage you know two things: how much height you gain or lose over it, and the highest point you reach above its starting height. You want the first place on the trail above some target height. Read the first half's notes. If its highest point is enough, the place is in there. If not, walk past it, adjust the target by the height already gained, and look at the second half.
>
> | On the trail | In the tree |
> |---|---|
> | A stage of the trail | A node and its range of days |
> | Height gained over the stage | `sum` |
> | Highest point above the stage's start | `top`, the best non-empty prefix sum |
> | "Is the target reached in the first half?" | `left.top >= need` |
> | Walking past the first half | `need -= left.sum` |
> | The exact spot | The leaf |
>
> The picture has limits. They are listed under "Where the picture breaks".

![A tree of (sum, top) cards over 3, −5, 4, 2, −1, 6, −8, 5 with the walk to index 5 highlighted](img/02.svg)

### The idea in plain words

Stand at the top. At every step, ask the left child one question: "do you contain the place I want?" If yes, go there. If no, account for everything you skipped and go right. A walk costs one step per level.

The question "do you contain it?" must be answerable from the left child's card alone. So the card from [[DS-10.01]] and the walk are designed together.

### A tiny example by hand

The entries are 3, −5, 4, 2, −1, 6, −8, 5, and the target is 6. The running totals are 3, −2, 2, 4, 3, 9, 1, 6, so the first day with at least 6 is index 5. The program walked like this.

{{trace: DS-10/02.trace.md}}

At the root the left half never rises above 4. So the answer is not there. The left half ends at 4, so the right half now only needs to climb 2 more.

> [!pause] Predict
> With the same entries, where does the walk go from the root for a target of 3?
>
> <details class="answer">
> <summary>Compare with the left top</summary>
>
> Left, because the left half's `top` is 4, which is at least 3. It ends at index 0, where the total is already 3.
>
> </details>

### The precise version: first prefix reaching a target

The values a[0..n − 1] may be any integers. For a target x, find the smallest i with a[0] + … + a[i] ≥ x, or report −1. The prefix is never empty, so with x = −100 the answer is usually 0.

A card holds `sum` and `top`, where `top` is the largest sum over non-empty prefixes of the block. A single value v has (v, v). The merge is:

```pseudo
merge(A, B):
    sum ← A.sum + B.sum
    top ← max(A.top, A.sum + B.top)
```

The empty block has `sum` 0 and no prefix at all, so its `top` must be a very small number. The code uses `LLONG_MIN / 4`. Dividing by 4 leaves room to add a negative sum without overflow.

```pseudo
firstReaching(x):
    if root.top < x: return −1
    k ← 1
    while k is not a leaf:
        if left(k).top ≥ x: k ← left(k)
        else: x ← x − left(k).sum; k ← right(k)
    return leaf index of k
```

### Why it works

**The reason in one breath:** at every node on the walk, the answer lies inside this node and is the first position where the running total **counted from the node's start** reaches the remaining target.

**Start.** At the root, the check `top ≥ x` says some prefix reaches x, so an answer exists inside the root.

**Keeping it true.** A prefix of the node either ends in the left child or contains all of the left child and ends in the right. If `left.top ≥ x`, some prefix ending in the left child reaches x. Every such prefix comes before every prefix ending in the right, so the first one is on the left. If `left.top < x`, no prefix ending in the left child reaches x. So the answer is in the right child. A prefix of the node that ends there equals `left.sum` plus a prefix of the right child. Reaching x therefore means the right part reaches x − `left.sum`.

**End.** The walk reaches a leaf, and the leaf contains the answer. It goes down one level per step, so it finishes.

Notice that no step assumed the values are positive. That assumption was only needed when `sum` was used in place of `top`.

### A second walk: the first block of k free seats

Return to the theatre row of [[DS-10.01]]. A group of k people asks: "where is the first place we can sit together?" The card already has `pre`, `suf` and `best`, so the tree knows where to go.

At a node whose `best` is at least k, there are three places the **leftmost** block can be, checked in this order:

1. entirely in the left child, if `left.best ≥ k`;
2. otherwise across the middle, if `left.suf + right.pre ≥ k`. Then it starts `left.suf` seats before the middle;
3. otherwise entirely in the right child.

The order is by starting position. A block inside the left child starts before any crossing block that could be found here. A crossing block starts before the middle, so it starts before any block inside the right child.

Case 2 ends the walk at once. There is nothing deeper to search, because the start is now known exactly.

{{code: DS-10/walk.hpp region=block}}

**A small run.** Seats `10011101`, k = 3. The left half `1001` has `best` 1. Its `suf` is 1, and the right half `1101` has `pre` 2, so 1 + 2 ≥ 3. The block starts at position 4 − 1 = 3: seats 3, 4 and 5 are free.

### What it costs

The walk visits one node per level, O(log n), with constant work at each. Compare binary searching over the answer with a range query inside: that costs O(log² n). The walk wins because it reuses the splits the tree already has.

Running totals can reach 2·10^5 · 10^9 = 2·10^14, so use `long long`.

### The code

The signed prefix walk:

{{code: DS-10/walk.hpp region=prefix}}

{{code: DS-10/02.cpp region=main}}

Both walks passed 1,000 random tests each against direct scanning, including negative entries and unreachable targets.

### Example problem E1: the night the tank overflows

**The statement.** A water tank is empty at the start. For n hours, you know the net change in each hour, positive or negative. The tank is huge enough that you only care about the mathematical total, which may go below zero. Messages either correct one hour, or ask: "starting from hour s, with the tank empty at that moment, what is the first hour at which the total reaches v?" Print −1 if it never does.

**What is new.** The count starts at s, not at 0. There are two ways to handle this.

**Way one: change the target.** The total from s to i is P(i) − P(s − 1), where P is the running total from hour 0. Asking it to reach v is asking P(i) to reach v + P(s − 1), with i ≥ s. That "i ≥ s" condition is not automatic, since earlier prefixes may also be that high.

**Way two: walk the tiles.** The range [s, n − 1] is covered by O(log n) nodes, from left to right. Visit them in order. For each, if its `top` is at least the remaining target, the answer is inside it: walk down from there. Otherwise subtract its `sum` and move on. That is at most O(log n) tiles and one walk, so O(log n) in total. This is the general recipe for "first good position at or after s".

The same recipe answers "first block of k free seats at or after s", with one extra care: a block can cross from one tile to the next. Keep the merged card of the tiles already passed, and test `seen.suf + tile.pre ≥ k` before looking inside the tile.

### The k-th of something

"The k-th free seat" is the walk of [[DS-08.03]] with `sum` of zeros and ones. Three variations are common.

- **k-th from the right end.** Ask the right child first. If it holds fewer than k, subtract and go left.
- **k-th position satisfying a condition that changes.** Store 1 for "satisfies" and update the leaf when it changes.
- **k-th by value instead of position.** Build the tree over values. That is [[DS-10.05]].

### Where the picture breaks

- **A hiker can turn back. The walk cannot.** It decides once at each node. That is safe only because the card answers the question exactly. A card that says "maybe" forces backtracking.
- **Heights on a trail change smoothly.** Entries in the array may jump by any amount. The method does not care.
- **The trail has one start.** For a different start s you need the tile method above.
- **Not every condition has a one-sided test.** "First position where the running total equals x" cannot be read from a `top` alone when entries jump over x. You would need the lowest point too, and even then a block can straddle x without touching it.

### Mistakes and misconceptions

> [!watch] Using the sum where the highest point is needed
> With negative entries, a block can end low after being high. Smallest breaking case: entries 1, −1 and target 1. The sum test answers −1; the truth is index 0.

> [!watch] A strict comparison
> `left.top > x` skips a left half that reaches x exactly. Smallest breaking case: entries 5, 0 and target 5, which then returns index 1.

> [!watch] Forgetting to shrink the target
> When going right you must subtract `left.sum`. Smallest breaking case: entries 1, 1, 1, 1 and target 3, which then returns index 3 instead of 2.

> [!watch] Skipping the root test
> Without `root.top < x`, an unreachable target still walks to some leaf. Smallest case: one entry 1, target 5, returns index 0.

> [!watch] LLONG_MIN as "no prefix"
> The merge computes `A.sum + B.top`. A negative sum plus `LLONG_MIN` overflows. Use a smaller-magnitude marker such as `LLONG_MIN / 4`.

> [!watch] Testing the crossing block first
> In the seat walk, the order must be left, across, right. Smallest breaking row: `11011` with k = 2. Testing across first gives start 3, but seats 0 and 1 are already free.

> [!watch] Printing the number of the node
> The walk ends at node 13 of a tree with 8 leaves. The index is `13 - 8 = 5`. If you print 13, the answer lies outside the array. Subtract the number of leaves at the end.

### Check yourself

**1. Build a card.**
Give (sum, top) for the block −2, 5, −4.

<details class="answer">
<summary>List the three prefix sums</summary>

The prefixes are −2, 3 and −1. So sum = −1 and top = 3.

</details>

**2. Merge by hand.**
merge of (sum −1, top 3) with (sum 2, top 6)?

<details class="answer">
<summary>Shift the right top by the left sum</summary>

sum = 1. top = max(3, −1 + 6) = 5.

</details>

**3. Predict.**
Seats `1101111` and k = 3. What start does the walk return?

<details class="answer">
<summary>Where is the first run of three?</summary>

3. Seats 0 and 1 are only two. Seat 2 is booked. Seats 3, 4, 5 are the first three.

</details>

**4. What changes for "first day the jar falls to x or below"?**

<details class="answer">
<summary>Mirror the field</summary>

Store `low`, the smallest non-empty prefix sum: min(A.low, A.sum + B.low). Test `left.low ≤ x`. The rest of the walk is the same.

</details>

**5. Explain it back.**
Why does the walk cost O(log n) and not O(log² n)?

<details class="answer">
<summary>Count questions asked per level</summary>

Each level asks one question of one card, then goes down. It never starts a fresh range query from the root.

</details>

**6. Find the bug.**
A student writes the seat walk and returns `lo + half − right.pre` in the crossing case. What goes wrong?

<details class="answer">
<summary>Which side does the block start on?</summary>

A crossing block starts inside the left child, `left.suf` seats before the middle. `right.pre` measures how far it reaches into the right child, not where it starts.

</details>

### Change one thing

Ask for the **last** day on which the jar holds at least x. Prefix sums from the left still define the value, so `top` is still the right field. Try the right child first: it contains the answer if `left.sum + right.top ≥ x`. You then go right with target x − `left.sum`, and otherwise go left with x unchanged. Only the order of the two tests changes.

The next section leaves walking behind and changes the order of the questions instead: [[DS-10.03]].
