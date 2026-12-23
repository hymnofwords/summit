---
id: DS-08.05
title: The bottom-up tree
level: L4
hard: false
prereqs: [DS-08.01, DS-08.02]
cues: ["iterative segment tree", "non-recursive segment tree", "segment tree in an array of size 2n", "sum query loop with l % 2 and r % 2", "segment tree when n is not a power of two", "shortest segment tree code", "segment tree vs Fenwick tree"]
---
### What changes, and why bother

The recursive tree of [[DS-08.01]] carries each node's range [lo, hi] along in every call. There is a shorter way to write the same tree, with no recursion at all. Put the leaves at the **end** of the array, and let two loops climb from the bottom. This is the version Laaksonen teaches first [[book:CPH:100|(p. 90 printed)]], [[book:GCP:146|(p. 134 printed)]], and it is the one many people keep in their snippet library. It uses 2n numbers instead of 4n, and its update and query are each about five lines.

### The layout

For an array a of n ≥ 1 elements, use a vector t of 2n entries:
- the leaves sit at the back: t[n + i] = a[i];
- the boxes above sit at the front: t[k] = t[2k] + t[2k + 1] for k from n − 1 down to 1;
- t[0] is not used.

The numbering is the same as before: the children of box k are 2k and 2k + 1, and its parent is k / 2. When n is a power of two, this is exactly the tree of [[DS-08.01]], box for box. The program printed the vector for the sales 4 7 2 9 5 1 8 3:

{{trace: DS-08/bottomup-layout.trace.md}}

Compare it with the drawing in [[DS-08.01]]. t[1] = 39 is the root. t[5] = 11 is the box for indices 2 and 3. t[14] = 8 is the leaf of index 6.

The build loop runs **from n − 1 down to 1**. That order matters: box k needs boxes 2k and 2k + 1, which have bigger numbers, so they must be finished first.

### The update

Change the leaf t[n + i]. Then walk up: set k = k / 2, recompute t[k] from its two children, and repeat until k reaches 1. It is the same path as in the recursive tree, walked upwards instead of downwards.

### The query: two fingers climbing

To add up a[l..r], put a left finger on leaf n + l. Put a right finger on leaf n + r. Then, round after round, while the left finger is not past the right one:
1. If the left finger is on a **right child** (an odd number), its parent also covers the element to its left, which is outside the question. So the parent is no use. Take this box's total alone, and move the finger one step right.
2. If the right finger is on a **left child** (an even number), its parent also covers the element to its right, which is outside. Take this box alone, and move the finger one step left.
3. Move both fingers up one level: divide each by 2.

Any box that was not taken has its parent's whole range inside the question, so the parent will deal with it one level up. That is why the loop never takes too little.

**A worked example.** The rounds of sum(2, 6):

{{trace: DS-08/bottomup-query.trace.md}}

In round 1 the fingers are on leaves 10 and 14 (indices 2 and 6). The left finger is even, a left child, so its parent, box 5, covers indices 2 and 3, both inside. Leave it for later. The right finger is even, a left child: its parent, box 7, would also cover index 7, which is outside. So take t[14] = 8 alone and step left. In round 2 the fingers are on boxes 5 and 6. Box 5 is a right child, so take it (11); box 6 is a left child, so take it too (6). The fingers have crossed: stop. The total is 8 + 11 + 6 = 25, from boxes 14, 5 and 6, the same boxes the recursive query used.

**Why the loop is right**, in short. Look at the start of any round. The boxes from the left finger to the right finger, on the current level, cover exactly the part of [l, r] not yet added. Each round either takes a box at an end, or keeps it for its parent, whose range is then still inside the question. Each round climbs one level, so the loop does about log₂ n rounds and takes at most two boxes per round. That matches the "at most two nodes per level" of [[DS-08.01]].

### When n is not a power of two

Laaksonen and Sannemo both assume n is a power of two. They pad the array with extra elements that change nothing [[book:CPH:99|(p. 89 printed)]], [[book:PAPS:211|(p. 199 printed)]]. For sums the padding is 0. Halim's book pads a 7-element range-minimum example to 8 elements. The extra value is infinity, drawn as 99, so it can never be the minimum [[book:CP4-1:144|(p. 114 printed)]].

You can pad, and for walking down the tree as in [[DS-08.03]] you should. But for update and query, the loops above work for **any** n without padding. Here is the vector for n = 6:

{{trace: DS-08/bottomup-odd.trace.md}}

Look at the strange root: t[1] = t[2] + t[3], where t[2] covers a[2..5] and t[3] covers a[0..1]. It glues the right part **before** the left part, and for some n a box even covers leaves that are not next to each other. With a sum, the wrapped order is harmless. With a merge that cares about order, t[1] may be wrong for the original array. A range query still works. To see why, start with the consecutive leaf positions n + l through n + r. They describe the requested elements in their original order. Each round first removes any unpaired left or right endpoint. The remaining nodes form complete sibling pairs. Replacing each pair by its parent preserves the original left-to-right sequence, because those two summaries describe consecutive pieces in the pending sequence. A wrapped node can never be produced by this merging process. This is why a full-range query is safe and reading t[1] directly may be unsafe.

For a concrete order-sensitive example, imagine that each leaf contains one letter and the merge joins strings. The associative merge of six letters reveals exactly where the root is rotated. This diagram also shows how `get(0, 5)` uses the left and right accumulators introduced below.

![For letters ABCDEF, the unpadded root stores CDEFAB. The full query assembles AB and CDEF in original order to return ABCDEF.](img/bottomup-order.svg)

The stress test checked the loops on 1,000 random arrays of random lengths from 1 to 33, most of them not powers of two. A program that adds up each range agreed every time, with no padding at all.

### Cards that care about order

With the cards of [[DS-08.02]], one more change is needed. The loop above adds boxes to a single total from both ends. So the boxes do not arrive in left-to-right order: in the example, 8 (index 6) was taken before 11 (indices 2 and 3). For a sum or a minimum that does not matter. For the best-run card, it does.

The fix is to keep **two** results. The left result collects the boxes taken by the left finger, each glued on at its right side. The right result collects the boxes taken by the right finger, each glued on at its left side. At the end, glue left result + right result. The results start as the neutral card, so this implementation needs a neutral value. An explicit empty flag, as in [[DS-08.02]], is one option. For the best-run card, a "minus infinity" of −2·10^18 works. Two of them added together, −4·10^18, still fit in a `long long`. Under the bounds in [[DS-08.02]], a real total or best prefix has absolute value at most 2·10^14. Every expression involving the marker fits in `long long`, and any candidate involving its impossible prefix or suffix stays below every real candidate. If you change those bounds, check the marker again or use an explicit empty flag.

The contest version below does exactly this, for any card type with `leaf`, `merge` and `id`:

{{code: DS-08/bottomup.contest.cpp region=snippet}}

It was checked on the same 1,000 random tests and 5 hand-made inputs as the recursive card tree, with minimum-and-count and best-run questions.

The loop there is written half-open, the way many contest libraries write it. `r += n + 1` turns the inclusive right end into an exclusive one. `l & 1` means "l is odd". `--r` steps back before taking the box.

### The teaching version

{{code: DS-08/bottomup.teach.cpp region=tree}}

- The build is two loops: leaves, then boxes from n − 1 down to 1.
- In `sum`, both fingers move up in the loop header: `l /= 2, r /= 2`.
- `l % 2 == 1` means "l is a right child"; `r % 2 == 0` means "r is a left child".

It was checked on the 1,000 random tests and 4 hand-made inputs of the recursive sum tree.

### Which tree to write

| | Recursive tree ([[DS-08.01]]) | Bottom-up tree | Fenwick tree (DS-07) |
|---|---|---|---|
| Memory | 4n | 2n | n + 1 |
| Code length | longest | short | shortest |
| Sums | yes | yes | yes |
| Minimum, maximum, any card | yes | yes, with a neutral card | only with extra tricks |
| Walking down ([[DS-08.03]]) | easy | pad n to a power of two first | yes, for sums |
| Range updates with lazy propagation (DS-09) | the usual base | possible, but much harder | only special cases |

Halim's book has a similar comparison between the segment tree and the Fenwick tree [[book:CP4-1:152|(p. 122 printed)]]. Choose by the operations you need. The recursive layout makes ordered descent and lazy propagation easier to reason about. The bottom-up layout handles any appropriate associative merge with an identity, even complex cards, when its two accumulators preserve order. A Fenwick tree remains a compact choice for point updates and range sums.

> [!booknote] Where the bottom-up tree comes from
> Laaksonen credits the bottom-up implementation to the textbook of Paweł Stańczyk (Warsaw, 2006). He notes that segment trees first appeared in geometric algorithms of the late 1970s, citing Bentley and Wood [[book:CPH:99|(p. 89 printed)]], [[book:GCP:144|(p. 132 printed)]]. Sannemo builds the same array from the sparse-table decomposition after removing the overlapping intervals. It keeps only 2N − 1 intervals for N padded elements. A point change touches at most 1 + log₂ N of them [[book:PAPS:211|(p. 199 printed)]]. In the same book, take care with Algorithms 11.8–11.9: stop the update before writing index 0, split by the current node's own endpoints, and for half-open intervals reject touching endpoints using ≤. These details keep the indexing consistent with the implementation above.

### Mistakes

The program behind this table tried every small array, smallest first, against a direct answer:

{{trace: DS-08/bottomup-mistakes.trace.md}}

> [!watch] One result for both sides with a card that cares about order
> Gluing boxes from both ends into one total mixes up their order. Smallest breaking case: {−2, 1, 1, −2} and best(0, 2), where the tree says 1 instead of 2. Keep a left result and a right result.

> [!watch] Building from the top
> Running the build loop from k = 1 upwards fills each box before its children exist. Smallest breaking case: {0, 0, 0, 1} and sum(0, 3), answered 0 instead of 1. Build from k = n − 1 down to 1.

> [!watch] Mixing inclusive and half-open ends
> The half-open loop needs `r = n + r + 1`. Starting it at `n + r` drops the last element. Smallest breaking case: {1} and sum(0, 0), answered 0. Pick one style and write it in a comment next to the loop.

### Check yourself

**1. Predict the output.**
For the 8 sales above, which boxes does the bottom-up loop take for sum(1, 4)?

<details class="answer">
<summary>Answer</summary>

Round 1: the fingers are on 9 and 12. 9 is odd, so take t[9] = 7 and move to 10; 12 is even, so take t[12] = 5 and move to 11. Round 2: the fingers are on 5 and 5. 5 is odd, so take t[5] = 11 and move to 6; 5 is not even, so nothing. Round 3: 3 > 2, stop. The boxes are 9, 12 and 5, with 7 + 5 + 11 = 23. The recursive query used the same three in the first check question of [[DS-08.01]].

</details>

**2. True or false, with a reason.**
The bottom-up tree only works when n is a power of two.

<details class="answer">
<summary>Answer</summary>

False for the update and the query. The loops give the right answers for every n, and the stress test checked random lengths from 1 to 33. Some boxes then cover odd pieces, like the root for n = 6, which glues a[2..5] before a[0..1]. The query only combines consecutive pieces in the pending sequence, so it never chooses a wrapped node. A direct walk from the root in original array order needs the padded layout or another representation with correctly ordered child ranges. Pad n up to a power of two for that.

</details>

**3. What changes if …**
… the tree stores minimums instead of sums?

<details class="answer">
<summary>Answer</summary>

The build and update use `min` instead of `+`. The query starts from a value above every element, such as `LLONG_MAX`, instead of 0. The minimum does not care about order, so one result is enough. With the contest version, that is a card type whose `leaf(x)` is x, whose `merge` is `min`, and whose `id()` is `LLONG_MAX`.

</details>

### Variants and next steps

- **Change a range, ask about one element.** Suppose every update adds x to a whole range [l, r], and every question asks for one a[i]. Build the difference array: d[0] = a[0], and d[i] = a[i] − a[i − 1] for i > 0. For an update, add x at l and subtract x at r + 1 if r + 1 < n. Then a[i] is a prefix sum of the differences, and a sum tree or a Fenwick tree answers it [[book:CPH:103|(p. 93 printed)]]. Difference arrays come in the prefix-sums article (DS-02).
- **Change a range, ask about a range.** That needs lazy propagation: the lazy segment tree article (DS-09).
- **Insert or delete elements.** Both trees are built for a fixed n. Halim's book asks what happens when elements are inserted or deleted [[book:CP4-1:151|(p. 121 printed)]]: every index after the change shifts, and the tree would have to be rebuilt. Structures that allow it, such as implicit treaps (DS-15), come much later.
