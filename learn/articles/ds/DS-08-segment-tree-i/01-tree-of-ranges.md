---
id: DS-08.01
title: The tree of ranges
level: L4
hard: false
prereqs: [SRC-03, LNG-10]
cues: ["sum of a range while the array changes", "point update and range query", "q up to 2·10^5 updates and queries", "prefix sums are too slow because values change", "range minimum with updates", "segment tree build query update", "how big should the segment tree array be"]
---
> [!story] The sales office
> A sales office has n salespeople sitting in a row of desks, numbered 0 to n − 1, with n ≥ 1. Each has a sales figure for the week. All day long, two kinds of message arrive, mixed together:
> - a **correction**: "salesperson 3's figure is now 6";
> - a **question**: "what is the total for desks 2 to 6?".
>
> The first idea is to add up the desks for every question. A question about a long stretch reads up to n figures. With n = 2·10^5 desks and 2·10^5 messages, that is up to 4·10^10 additions, around 400 seconds at 10^8 simple steps per second.
>
> The second idea is prefix sums: keep the running total up to each desk, so a question is one subtraction. But a correction at desk 3 changes the running total of desk 3 and of every desk after it. Now the corrections cost up to n steps each, and the same 4·10^10 comes back from the other side.
>
> One method is fast for questions, the other for corrections. A **segment tree** is fast for both: O(log n) per question and O(log n) per correction. For a total of 2·10^5 messages, that is a few million tree visits. On this machine, with 10^5 corrections and 10^5 questions about random stretches of 2·10^5 desks, the add-it-up method took 1.4 seconds and the segment tree took 0.03 seconds.

### The picture: an org chart where every manager knows the team total

> [!picture] A company org chart where each manager keeps the team's total
> The salespeople are organised into teams. Every two neighbouring salespeople have a team leader. Every two neighbouring team leaders have a manager, every two managers have a director, and so on up to one chief at the top. Each boss keeps a notebook with one number in it: the total sales of everyone under them.
>
> When the chief asks "what is the total for desks 2 to 6?", nobody needs to add five figures individually. A few bosses whose whole teams sit inside desks 2 to 6 read out their notebook totals, plus a salesperson or two at the edges. When one salesperson's figure is corrected, only their own chain of bosses, from team leader up to the chief, must fix their notebooks. Nobody else's total changed.
>
> | In the office | In the segment tree |
> |---|---|
> | A salesperson at desk i | A leaf: the array element a[i] |
> | A boss | An inner node of the tree |
> | The boss's team: everyone under them, always a block of neighbouring desks | The range a[lo..hi] that the node covers |
> | The number in the boss's notebook | The value stored in the node: the sum of a[lo..hi] |
> | Each boss has exactly two direct reports, the left half and the right half of the team | Each inner node has two children, covering a[lo..mid] and a[mid + 1..hi] |
> | The chief at the top | The root, node 1, covering the whole array |
> | "Total for desks 2 to 6?" | The query sum(2, 6) |
> | A few bosses read out their totals | The query uses a few nodes whose ranges fit inside [2, 6] |
> | A correction, then each boss up the chain fixes the notebook | A point update, then every node on the path to the root is recomputed |
>
> The picture has limits. They are listed under "Where the picture breaks".

### The idea in plain words

Store the answer, here a sum, not only for each element but also for each half of the array, each quarter, each eighth, and so on down to single elements. Any range you ask about can be assembled from at most two of these stored pieces per level. A question costs O(log n). Each element belongs to exactly one piece per level, so a change to one element repairs one piece per level, which is also O(log n).

### A tiny example by hand

Eight salespeople have these weekly sales, at indices 0 to 7:

```text
index:  0  1  2  3  4  5  6  7
a:      4  7  2  9  5  1  8  3
```

Here is the whole tree. The big number in each box is the total it stores, and the small range under it is the block of desks it covers:

![The sum segment tree over the sales 4 7 2 9 5 1 8 3, with totals 11, 11, 6, 11 for pairs, 22 and 17 for halves, and 39 at the root](img/sum-tree.svg)

A program that builds the tree printed every node with its range and total:

{{trace: DS-08/tree-build.trace.md}}

Read it from the bottom up. The leaves, nodes 8 to 15, hold the sales themselves. Node 4 covers indices 0 and 1, so it holds 4 + 7 = 11. Node 2 covers 0 to 3, so it holds its children's totals added: 11 + 11 = 22. The root, node 1, holds 22 + 17 = 39, the total of everyone.

**A question.** What is the total of a[2..6]? Adding the five values gives 2 + 9 + 5 + 1 + 8 = 25. The tree finds the same number by asking a few boxes:

![The query sum(2, 6): nodes 5, 6 and 14 lie fully inside and give 11 + 6 + 8 = 25; nodes 1, 2, 3 and 7 are partly inside; nodes 4 and 15 are outside](img/sum-query.svg)

The program logged every box the query visited, in order:

{{trace: DS-08/tree-query.trace.md}}

The root covers [0, 7], which is only partly inside [2, 6], so it asks both children. Node 2, covering [0, 3], is also partly inside. Its left child, node 4 with [0, 1], is completely outside and adds nothing. Its right child, node 5 with [2, 3], is completely inside, so its stored 11 is used without looking further down. On the right side, node 6 with [4, 5] is inside and gives 6. Node 7 with [6, 7] is partly inside, so its children are asked: leaf 14 gives 8 and leaf 15 is outside. Total: 11 + 6 + 8 = 25.

**A correction.** Salesperson 3's figure changes from 9 to 6. Only the boxes whose range contains index 3 must change: the leaf, node 11, and its bosses, nodes 5, 2 and 1.

{{trace: DS-08/tree-update.trace.md}}

![After set(3, 6): the path of nodes 11, 5, 2 and 1 is highlighted, with new totals 6, 8, 19 and 36](img/sum-update.svg)

> [!pause] Quick check
> After the correction, which boxes does sum(0, 3) use, and what does it return?
>
> <details class="answer">
> <summary>Answer</summary>
>
> One box: node 2 covers exactly [0, 3], so the query stops there and returns its new total, 19. Check: 4 + 7 + 2 + 6 = 19.
>
> </details>

### The precise version

**The shape.** The root covers the whole array, a[0..n − 1]. A node that covers a[lo..hi] with lo < hi has two children. With mid = lo + (hi − lo) / 2, the left child covers a[lo..mid] and the right child covers a[mid + 1..hi]. A node with lo = hi covers one element and is a leaf. This is the same splitting as merge sort, as Sannemo points out [[book:PAPS:211|(p. 199 printed)]].

**The numbers of the nodes.** The nodes live in one vector. The root is node 1, and node k has its children at 2k and 2k + 1, so the parent of node k is k / 2, rounded down. Halim's book uses the same numbering as the binary heap [[book:CP4-1:144|(p. 114 printed)]].

> [!watch] Node numbers start at 1
> Learn indexes arrays from 0, but the nodes of this tree are numbered from 1. With the root at 1, the children 2k and 2k + 1 never collide. With the root at 0, the rule would have to be 2k + 1 and 2k + 2. Element indices in a[ ] still start at 0, and so do the ranges [lo, hi]. Only the node numbers start at 1, and `node[0]` is never used.

**What each node stores.** node[k] = the sum of a[lo..hi] for the range of node k. For a leaf it is the element itself. For an inner node it is node[2k] + node[2k + 1], because the two child ranges split the parent's range into two pieces with nothing missing and nothing counted twice.

**Build.** Fill the tree from the bottom up, recursively:
1. At a leaf, store a[lo].
2. Otherwise build the left child, build the right child, and store their sum.

**Query: the sum of a[l..r].** Start at the root and, at each node covering a[lo..hi], decide which of three cases you are in. Halim's book spells out the same three cases [[book:CP4-1:146|(p. 116 printed)]]:
1. **Outside**: r < lo or hi < l. No element of this node is asked for. Return 0.
2. **Inside**: l ≤ lo and hi ≤ r. Every element of this node is asked for. Return the stored total and do not look further down.
3. **Partly inside**: anything else. Ask both children and return the sum of their answers.

**Point update: set a[i] = v.** Walk from the root down to the leaf for i, going left when i ≤ mid and right otherwise. Change the leaf. On the way back up, recompute every node on the path from its two children.

```pseudo
query(k, lo, hi, l, r):
    if r < lo or hi < l: return 0
    if l ≤ lo and hi ≤ r: return node[k]
    mid ← lo + (hi − lo) / 2
    return query(2k, lo, mid, l, r) + query(2k + 1, mid + 1, hi, l, r)

update(k, lo, hi, i, v):
    if lo = hi: node[k] ← v; return
    mid ← lo + (hi − lo) / 2
    if i ≤ mid: update(2k, lo, mid, i, v)
    else: update(2k + 1, mid + 1, hi, i, v)
    node[k] ← node[2k] + node[2k + 1]
```

### Why it works

**The reason in one breath:** every node's total is right because its two children's totals are right, the query glues together pieces that exactly cover [l, r], and on each level at most two pieces are only partly inside, so the work is about four nodes per level.

**The totals are right.** Here is why, level by level from the bottom. A leaf stores its own element, which is its range's sum. An inner node's range is split by its children into two pieces with no overlap and no gap, so its sum is the sum of the two child sums. After an update, the only ranges that contain index i are the ones on the path from the leaf to the root, and each of those is recomputed after its child, so every total is right again.

**The query returns the right sum.** Look at the pieces whose totals the query actually uses: the "inside" nodes. Each one lies inside [l, r]. They never overlap, because the query never goes below a node it used. And every index from l to r lies in some used piece: starting from the root, which contains it, the query keeps going down into the child that contains it until it reaches a node that is inside [l, r], which at the latest is the leaf of that index. So the used pieces cover [l, r] exactly once, and their totals add up to the sum.

**Why only O(log n) nodes are visited.** This is the step people find surprising, because the query can call itself twice, which sounds like it could explode. Slow down here.
1. A node is "partly inside" only if its range contains an index of [l, r] and an index outside it. Its range is a block of neighbours, so it must contain l − 1 and l together, or r and r + 1 together. In words: it straddles the left end or the right end of the question.
2. The ranges on one level of the tree do not overlap. So on each level at most one node straddles the left end and at most one straddles the right end: at most **two** partly-inside nodes per level.
3. Only partly-inside nodes make calls. Each makes two, so the next level receives at most four visits.
4. The tree has about log₂ n levels, so the query visits at most about 4 log₂ n nodes. Halim's book gives the same bound of four per level [[book:CP4-1:146|(p. 116 printed)]]. Sannemo argues it another way: after the first split, each branch shares an end with its node, so it branches into one finished piece and one continuing path [[book:PAPS:213|(p. 201 printed)]].

**A check on the tiny example.** sum(2, 6) visited 9 nodes in 4 levels: 1 on the top level, 2 on the next, 4 on the third, and 2 on the last. No level had more than 4. A program that tried every range [l, r] of every array size up to 300 found at most 4 visits and at most 2 "inside" nodes on any one level. For n = 2·10^5 and 2·10^5 random questions, the most visits by any one question was 71. That tree has 18 levels below the root, so the bound of four per level allows at most 1 + 4 · 18 = 73. Here is what the checking program printed:

{{trace: DS-08/facts.trace.md}}

**Laaksonen's way of saying it** [[book:CPH:100|(p. 90 printed)]]: if you cover the range with nodes taken as high in the tree as possible, you need at most two nodes on each level.

### What it costs

| Operation | Time | Why |
|---|---|---|
| Build | O(n) | Each of the 2n − 1 nodes is filled once |
| sum(l, r) | O(log n) | At most 4 visits per level, about log₂ n levels |
| set(i, v) | O(log n) | One node per level on the path from the leaf to the root |
| Memory | 4n numbers | See below |

**How big must the vector be?** The tree always has exactly 2n − 1 nodes: n leaves and n − 1 bosses. A program checked this for every n up to 10^5. But the node **numbers** do not stay below 2n when n is not a power of two, because some leaves sit one level deeper than others. The first size where a vector of 2n is too small is n = 6, where the largest node number is 13. Over all n up to 10^5, the largest node number reached 3.98 n, at n = 65,792. So the code uses 4n, which Halim's book also recommends as a safe size [[book:CP4-1:145|(p. 115 printed)]]. Here is why that bound works for every positive n. Let P be the smallest power of two at least n. Splitting a range roughly in half reaches single elements after at most log₂ P splits. Putting the same node numbers into a perfect tree of P leaves needs an array of 2P entries, including the unused index 0. Every node of our tree occupies one of those positions. Since P < 2n, 2P < 4n. Some of those entries are unused, but allocating 4n keeps the numbering safe.

**Measured.** With n = 2·10^5 and 10^5 corrections mixed with 10^5 questions about random ranges, the tree took 0.03 seconds on this machine. Adding up each range took 1.4 seconds, and that was with random ranges. Questions about the whole array would make it much slower.

**When not to use it.** If the array never changes, prefix sums answer each range sum in O(1) after O(n) preparation, and they are far shorter to write. Halim's book calls a segment tree "overkill" for static data [[book:CP4-1:144|(p. 114 printed)]]. The segment tree earns its place when corrections and questions are mixed. For static minimum queries, CP4 Book 2 §9.3 demonstrates a sparse table that answers in O(1) after O(n log n) preparation [[book:CP4-2:221|(Sparse Table Data Structure)]]. It also shows the indexing distinction between returning a minimum value and returning its position. Static range minima recur in suffix-array and lowest-common-ancestor algorithms, where you may need millions of queries over data that never changes. Those applications are covered later.

### The code

**Teaching version.** The tree is a struct holding n and the vector of node totals. Building:

{{code: DS-08/segtree.teach.cpp region=build}}

- `build(a, 1, 0, n - 1)` is called once, from the constructor, for the root.
- The recursion goes all the way down before any total is stored, then stores totals on the way back up. That order is what makes "children first, then parent" true.

The query:

{{code: DS-08/segtree.teach.cpp region=query}}

- The first two `if` lines handle outside and inside ranges. If neither applies, the last line asks both children.
- 0 is the right answer for "outside" because adding 0 changes nothing. For other operations this value changes, as [[DS-08.02]] shows.
- `sum(l, r)` hides the root's range, so callers write `tree.sum(2, 6)`.

The update:

{{code: DS-08/segtree.teach.cpp region=update}}

- Only one of the two recursive calls runs, so the update walks a single path.
- The last line runs on the way back up, after the child has been fixed.

**Contest version.** The same tree, compact, as a struct you can paste:

{{code: DS-08/segtree.contest.cpp region=snippet}}

Both versions were checked on 1,000 random arrays of up to 33 elements, each with up to 40 mixed corrections and questions, and on 4 hand-made inputs, against a program that adds up every range. The values went up to ±10^9, so the totals needed `long long`.

### Example problem E1: Lamps in a corridor

**The statement.** A corridor has n lamps, numbered 0 to n − 1, each on or off. You get q messages. "flip i" switches lamp i: on becomes off and off becomes on. "count l r" asks how many lamps from l to r are on. Both n and q are up to 2·10^5.

**First thought.** Keep the lamps in a vector and count by walking from l to r. Each count can take 2·10^5 steps, and with 2·10^5 messages that is again up to 4·10^10 steps.

**Second thought: what is being counted?** Write each lamp as a number: 1 for on, 0 for off. Then "how many lamps from l to r are on" is the sum of those numbers from l to r. A count question is a range sum.

**Third thought: what does a flip do?** It changes one number, from 0 to 1 or from 1 to 0. That is a point update. The tree's update sets a value, so you need to know the new value: keep your own copy of the lamp states, flip it there, and send the new value to the tree.

**The solution.** A sum tree over the 0s and 1s:

{{code: DS-08/lamps.teach.cpp region=lamps}}

For ten lamps 1 0 1 1 0 0 1 0 1 1, the program answered "count 0 9" with 6 and "count 2 5" with 2. After "flip 4", "count 2 5" became 3. After "flip 0", "count 0 3" gave 2. It was checked against a version that counts by walking, on 1,000 random corridors and 2 hand-made ones.

**Cost.** Each message costs O(log n), so 2·10^5 messages cost a few million steps.

**The lesson.** Many problems do not say "sum". They say "how many", "is there any", "the total weight". The modelling step is to find numbers whose sum is the answer, here 1 for on and 0 for off. Then a sum tree does the rest.

### Where the picture breaks

- **Real bosses can have any number of reports.** In the tree every boss has exactly two, and the two halves are as equal as possible. That is what keeps the tree only about log₂ n levels tall.
- **A real office could ask the salesperson directly.** In the picture, asking one person is as cheap as asking a boss. In the tree, reaching a leaf means walking down from the root, so the tree prefers bosses high up.
- **Real teams can be reorganised.** The tree is built once for a fixed n. Inserting a new desk in the middle of the row shifts everyone, and the tree would have to be rebuilt. Halim's book asks what to do about this in an exercise [[book:CP4-1:151|(p. 121 printed)]]. Structures that allow it, such as treaps, come much later.
- **A boss's notebook can hold anything you can glue together.** The picture uses totals. The tree can also store a minimum, a maximum, or a small bundle of numbers, as long as two children's values can be combined into the parent's. That is the subject of [[DS-08.02]].

### Mistakes and misconceptions

> [!watch] A vector of 2n nodes for the recursive tree
> The recursive tree has 2n − 1 nodes, but their numbers can go far beyond 2n. Smallest breaking case: n = 6, where the largest node number is 13 and a vector of 12 is too small. The checking build stops at the first out-of-range index. Use 4n.

> [!watch] Forgetting to fix the bosses after an update
> Changing only the leaf leaves every total above it stale. Smallest breaking case: a = {1, 2}, set(0, 5), then sum(0, 1): the root still says 3 instead of 7. The last line of the update, `node[k] = node[2k] + node[2k + 1]`, must run on the way back up.

> [!watch] Getting the overlap test wrong at the edges
> Writing `if (r <= lo || hi <= l) return 0;` treats a range that merely touches the question as outside. Smallest breaking case: a = {4, 7}, sum(0, 0). At the root, lo = 0 and r = 0, so `r <= lo` is true and the query returns 0 instead of 4. Ranges here include both ends, so "outside" is `r < lo || hi < l`.

> [!watch] Totals in int
> Sums of up to 2·10^5 values of up to 10^9 reach 2·10^14, far beyond the `int` limit of about 2.1·10^9. Smallest breaking case: three values of 10^9. Two of them add up to 2·10^9, which still fits, but the root's total of 3·10^9 does not. A copy of the tree with `int` totals printed −1294967296 for sum(0, 2), and the checking build stopped it with "Illegal instruction" at that addition. Use `long long` for the totals.

> [!watch] Asking for sum(l, r) with l > r
> An inclusive range with l > r is empty. The sum query above eventually returns 0, although some internal boxes may still be visited. The public interface assumes 0 ≤ l ≤ r < n. If a problem allows endpoints in either order, normalise them first. If it allows genuinely empty intervals, return 0 explicitly before descending. Other kinds of query may need a different empty-range result.

> [!watch] Rebuilding the whole tree after every correction
> Calling build after each update costs O(n) per correction, which is the prefix-sum problem again. Smallest breaking case: 2·10^5 corrections on 2·10^5 elements, about 8·10^10 steps. Update the path, not the tree.

> [!watch] "A segment tree is always the right tool for ranges"
> When the array never changes and questions ask for sums, prefix sums are simpler and faster: O(1) per question. Smallest breaking case: a static array with 2·10^5 sum questions, where the tree is longer to write and slower to run. Reach for the tree when values change between questions.

### Check yourself

**1. Predict the output.**
In the tree for 4 7 2 9 5 1 8 3, which boxes does sum(1, 4) use, and what does it return?

<details class="answer">
<summary>Answer</summary>

Leaf 9 (index 1, value 7), node 5 ([2, 3], total 11) and leaf 12 (index 4, value 5). The answer is 7 + 11 + 5 = 23, which matches 7 + 2 + 9 + 5.

</details>

**2. Compute by hand.**
In the same tree, set(6, 2). Which totals change, and to what?

<details class="answer">
<summary>Answer</summary>

The path from leaf 14 to the root: leaf 14 becomes 2, node 7 ([6, 7]) becomes 2 + 3 = 5, node 3 ([4, 7]) becomes 6 + 5 = 11, and the root becomes 22 + 11 = 33. One box per level changes.

</details>

**3. True or false, with a reason.**
A query for the whole array, sum(0, n − 1), visits only one node.

<details class="answer">
<summary>Answer</summary>

True. The root covers [0, n − 1], which is inside the question, so case 2 returns the root's total at once.

</details>

**4. Find the bug.**
`SumTree` is built with `node(2 * a.size())` and passes every test with n = 8, then crashes on n = 6. Why?

<details class="answer">
<summary>Answer</summary>

For n a power of two, the node numbers stay below 2n, but for other sizes some leaves sit a level lower. For n = 6 the largest node number is 13, and the vector has only 12 entries. Use `4 * a.size()`.

</details>

**5. Which technique fits?**
An array of 10^5 numbers never changes, and there are 10^6 questions "sum of a[l..r]".

<details class="answer">
<summary>Answer</summary>

Prefix sums. With no corrections, each question is one subtraction, O(1), after O(n) preparation. A segment tree would work too, but it is slower and longer for nothing.

</details>

**6. Explain it back.**
In three sentences, explain why a query visits at most four nodes on each level.

<details class="answer">
<summary>Answer</summary>

A node is only partly inside the question if its block of indices straddles the left end or the right end of the question. Nodes on one level do not overlap, so at most two of them can straddle an end. Only those partly-inside nodes ask their two children, so the next level gets at most four visits.

</details>

### Variants and next steps

- **Other operations.** Replace "+" with min, max, gcd or xor, and 0 with the matching neutral value, and the same tree answers range minimum, maximum, gcd or xor. Bigger bundles, such as "the minimum and how many times it appears", are in [[DS-08.02]].
- **Searching inside the tree.** "Where is the first element ≥ x?" and "where is the k-th 1?" can be answered by walking down from the root, choosing a child at each step, in O(log n). That is [[DS-08.03]].
- **A tree over values instead of positions.** Counting inversions and nested segments uses a tree whose leaves are values, not desks: [[DS-08.04]].
- **A shorter, loop-based tree.** The bottom-up tree stores the leaves at positions n to 2n − 1 and needs no recursion: [[DS-08.05]].
- **Changing a whole range at once.** "Add 5 to every element from l to r" needs lazy propagation, which is the lazy segment tree article (DS-09). For point changes and range sums, a Fenwick tree (DS-07) is shorter. Its specialised range-update forms cover other cases too.
