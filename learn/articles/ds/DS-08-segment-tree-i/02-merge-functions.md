---
id: DS-08.02
title: What a node can store
level: L4
hard: false
prereqs: [DS-08.01]
cues: ["range minimum with updates", "minimum and how many times it appears in a range", "maximum subarray sum with point updates", "segment tree for gcd, and, or, xor", "what to return for nodes outside the query", "segment tree merge function", "neutral value for min segment tree", "segment tree node stores a struct"]
---
> [!story] The weather station
> A weather station logs the temperature once an hour, for n hours, numbered 0 to n − 1. Two kinds of message arrive, mixed together:
> - a **correction**: "the reading for hour 3 was wrong, it is really 2";
> - a **question**: "what was the coldest reading from hour 1 to hour 5, and in how many of those hours was it reached?".
>
> Scanning the hours for every question is the slow method from [[DS-08.01]] again: with 2·10^5 hours and 2·10^5 messages, up to 4·10^10 steps.
>
> Prefix sums do not help here, even before any correction. They work because subtraction undoes addition: the total of hours 4 to 9 is the total up to hour 9 minus the total up to hour 3. Nothing undoes a minimum. If hour 2 was the coldest of the whole day, "the coldest up to hour 3" and "the coldest up to hour 9" are both that same reading, and neither says anything about hours 4 to 9.
>
> The segment tree never needs to undo anything. It only ever **glues** the answers of two neighbouring pieces into the answer of the joined piece. The minimum can be glued: the coldest of hours 0 to 7 is the colder of "the coldest of 0 to 3" and "the coldest of 4 to 7". So the same tree that kept totals in [[DS-08.01]] can keep minimums. This section is about what else a node can keep, and the rules that decide whether a given kind of answer can live in the tree at all.

### The picture: every manager hands up a report card

> [!picture] Report cards in the org chart
> Go back to the office of [[DS-08.01]], where every boss keeps the total of their team. Now the chief wants more than a total. So every boss keeps a small **report card** about their team, with a fixed set of boxes: for example "lowest figure" and "how many people have it".
>
> The office has three rules about cards:
> 1. A salesperson's own card is filled in from their own figure alone.
> 2. A boss fills in their card using **only the two cards** handed up by their two direct reports. They never walk round the desks. So there must be a written rule that turns "the left team's card" and "the right team's card" into "the whole team's card".
> 3. To answer a question about desks l to r, the chief collects the cards of a few bosses whose teams fit inside, and glues them together with the same rule, in desk order from left to right.
>
> | In the office | In the segment tree |
> |---|---|
> | The boxes on a report card | The fields of the value stored in a node: one number for a sum or a minimum, a small struct for more |
> | A salesperson's card, filled from their own figure | The leaf value, made from one array element: `leaf(v)` |
> | The written rule for filling a card from two cards | The merge function: `merge(left, right)` |
> | Handing up the left team's card first | The merge gets the left child's value first; the order can matter |
> | The chief gluing a few cards in desk order | The query merges the values of a few nodes, left to right |
> | A boss who keeps a box that cannot be filled from two cards | A value that does not merge: it cannot be stored in the tree |
>
> The picture has limits. They are listed under "Where the picture breaks".

### The idea in plain words

The tree from [[DS-08.01]] does not care that it adds numbers. It only needs two things: a way to make the value of one element, and a way to glue the values of two neighbouring ranges into the value of the joined range, without looking inside them. Anything you can glue that way can live in the tree, and the tree's code stays the same. Sometimes the value is one number, such as a minimum. Sometimes it is a small bundle of numbers, chosen so that the bundle can be glued.

### One-number cards

Here are the most common one-number values. The "outside value" column is for the query style of [[DS-08.01]], where a node outside the question still has to return something. It must be a value that changes nothing when glued, which mathematicians call the **neutral value** (or identity) of the operation. A second query style, shown further down, does not need one. For signed inputs, store absolute magnitudes in gcd leaves, making sure the magnitude fits the chosen type. For modular products, reduce the values and choose a multiplication type that can hold the intermediate product.

| Value in each node | merge(x, y) | Neutral value for "outside" | Why that value changes nothing |
|---|---|---|---|
| Sum | x + y | 0 | x + 0 = x |
| Minimum | min(x, y) | a number at least as large as every element, such as `LLONG_MAX` | min(x, huge) = x |
| Maximum | max(x, y) | a number at most as small as every element, such as `LLONG_MIN` | max(x, tiny) = x |
| Greatest common divisor (non-negative cards) | gcd(x, y) | 0 | gcd(x, 0) = x |
| Bitwise and | x & y | all bits set: −1 in a signed type, `~0` | x & all-ones = x |
| Bitwise or | x \| y | 0 | x \| 0 = x |
| Bitwise xor | x ^ y | 0 | x ^ 0 = x |
| Product modulo MOD (MOD > 1, reduced residues) | x · y mod MOD | 1 | x · 1 = x mod MOD |

Laaksonen lists the same family: any query where you can split a range into two parts, answer each part, and combine the two answers [[book:CPH:102|(p. 92 printed)]], [[book:GCP:147|(p. 135 printed)]].

**A tiny example by hand: the minimum.** Take the sales from [[DS-08.01]], 4 7 2 9 5 1 8 3, and store minimums instead of totals:

![A minimum tree over the sales 4 7 2 9 5 1 8 3: pairs hold 4, 2, 1, 3, halves hold 2 and 1, the root holds 1](img/min-query.svg)

The question min(2, 6) uses exactly the same boxes as sum(2, 6) did, because the shape of the tree and the path of a query do not depend on what is stored. Only the numbers in the boxes changed. The program that ran it logged each step:

{{trace: DS-08/cards-min.trace.md}}

Read the steps in order. The query used the stored minimum of node 5 (indices 2 and 3), of node 6 (indices 4 and 5) and of leaf 14 (index 6). It glued node 6's 1 with leaf 14's 8 into 1, and then glued that with node 5's 2. The answer is 1.

### Two-number cards: the minimum and how often

The weather station wants the coldest reading **and** how many hours had it. One number per node cannot do that. Put two numbers on the card: the minimum, and its count.

How do you glue the card of a left range with the card of a right range? Ask where the minimum of the joined range can be.
- If the left minimum is smaller, the joined minimum is the left one, and every copy of it is in the left range. Take the left card as it is.
- If the right minimum is smaller, take the right card.
- If they are equal, that value is the joined minimum, and its copies are spread over both ranges. Add the two counts.

A leaf's card is (its value, 1).

**A tiny example by hand.** Eight hourly temperatures, at hours 0 to 7: 5 2 7 2 9 2 4 6.

![The min-count tree over 5 2 7 2 9 2 4 6: the root card says 2 ×3](img/mincount-tree.svg)

The program printed every card, then the steps of min(1, 5):

{{trace: DS-08/cards-mincount.trace.md}}

Look at node 2, covering hours 0 to 3. Its children's cards are node 4, "2 ×1" (hours 0 and 1, values 5 and 2), and node 5, "2 ×1" (hours 2 and 3, values 7 and 2). The minimums tie, so the counts add: 2 ×2. Node 3 covers hours 4 to 7 with values 9 2 4 6, so its card is 2 ×1. At the root the minimums tie again, and 2 + 1 gives 2 ×3. For the question min(1, 5), the query used three cards: leaf 9 (hour 1), node 5 (hours 2 and 3) and node 6 (hours 4 and 5). All three say "2 ×1", so the glued answer is 2 ×3. The readings 2 7 2 9 2 agree: the coldest is 2, reached three times.

> [!pause] Quick check
> A correction sets hour 7 to 1. Which cards change, and what does the root card say afterwards?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Only the cards on the path from leaf 15 to the root: leaf 15 becomes 1 ×1, node 7 (hours 6 and 7, values 4 and 1) becomes 1 ×1, node 3 becomes 1 ×1 because 1 is below node 6's 2, and the root becomes 1 ×1 because 1 is below node 2's 2. One reading of 1, and it is the coldest of the day.
>
> </details>

### The precise version

**What a card type needs.** A card type is a type T, here a struct, with two functions:
1. `leaf(v)`: the card of a range that holds the single element v.
2. `merge(A, B)`: given the card A of a range [lo, mid] and the card B of the range [mid + 1, hi] right after it, return the card of [lo, hi].

The merge must be **correct**: whenever A and B are the true cards of two neighbouring ranges, `merge(A, B)` is the true card of the joined range. It must also be **associative**, which means grouping does not matter as long as the order stays the same:

$$\text{merge}(\text{merge}(A, B), C) = \text{merge}(A, \text{merge}(B, C))$$

In words: gluing A to B and then the result to C gives the same card as gluing B to C first and then A to the front. It does **not** have to be **commutative**: `merge(A, B)` and `merge(B, A)` may differ. The tree always passes the left range first, so the order is never lost.

**Two ways to handle the nodes outside the question.**
- **With a neutral value**, as in [[DS-08.01]]: an outside node returns a card E with merge(E, X) = X and merge(X, E) = X for every X. This is the table above.
- **Without one**: never ask a child whose range misses the question. If the question lies entirely in the left half, ask only the left child; if it lies entirely in the right half, ask only the right child; otherwise ask both and merge. Every call then covers at least one element of the question, so no card for "nothing" is ever needed.

The second way is what the code in this section uses. Some cards need an extra representation for an empty range, as the best-run card in Example problem E1 shows. An associative merge together with an identity is called a **monoid**. This is the term you may see in reusable segment tree libraries.

```pseudo
query(k, lo, hi, l, r):              ▹ [l, r] overlaps [lo, hi]
    if l ≤ lo and hi ≤ r: return node[k]
    mid ← lo + (hi − lo) / 2
    if r ≤ mid: return query(2k, lo, mid, l, r)
    if l > mid: return query(2k + 1, mid + 1, hi, l, r)
    return merge(query(2k, lo, mid, l, r), query(2k + 1, mid + 1, hi, l, r))
```

Build and update are the ones from [[DS-08.01]], with `leaf(v)` at the leaves and `merge(left child, right child)` where the sum used to be.

> [!booknote] Names in the books
> Laaksonen talks about dividing a range into two parts and "combining" the answers [[book:CPH:102|(p. 92 printed)]]. Halim's book calls the merge function `conquer`. Its range-minimum tree does not use a neutral value: an outside node returns −1, and `conquer` treats −1 as "nothing here" [[book:CP4-1:149|(p. 119 printed)]]. That works for the book's example, where every value is at least 0. If −1 can be a real value in your array, the marker gets confused with data; the mistakes below show the smallest array where that happens.

### Why it works

**The reason in one breath:** the query glues the cards of a few pieces that cover [l, r] exactly, in left-to-right order, and a correct, associative merge gives the card of the whole range whichever way those pieces are grouped.

**What is being proved.** If `leaf` is right and `merge` is correct and associative, then (a) every node holds the true card of its range, and (b) the query returns the true card of [l, r].

**Part (a), by induction on the height of the node**, which is how many levels sit below it.
- **Base case.** A node of height 0 is a leaf. It holds `leaf(a[i])`, the true card of its one element.
- **Hypothesis.** Every node of height below h holds the true card of its range.
- **Step.** A node of height h covers [lo, hi], and its children cover [lo, mid] and [mid + 1, hi], two neighbouring ranges with nothing missing. Both children have height below h, so by the hypothesis they hold the true cards. The node holds their merge, and the merge is correct, so the node holds the true card of [lo, hi].

After an update, the same argument runs along the path from the changed leaf to the root, and every node off the path still covers values that did not change.

**Part (b).** The pieces whose stored cards the query uses are the "inside" nodes. As shown in [[DS-08.01]], they cover [l, r] exactly once. The recursion always merges the left part's answer before the right part's answer, so the pieces are glued in their left-to-right order, in some grouping. Associativity says every grouping of the same pieces in the same order gives the same card. One grouping is "glue the first two pieces, then the next one, and so on", which by correctness gives the true card of the first two pieces joined, then of the first three, and so on, up to the true card of [l, r].

**A check on the tiny example.** For min(2, 6), the recursion grouped the pieces as merge(node 5, merge(node 6, leaf 14)) = merge(2, merge(1, 8)) = 1. Gluing from the left, as merge(merge(2, 1), 8), also gives 1, and so does a scan of 2 9 5 1 8.

**Where the order matters.** With sums and minimums, swapping the two cards changes nothing. With the best-run card of Example problem E1 it does. The program glued the two halves of that example in the wrong order, as merge(node 3, node 2), and got a card that says the best run is 9. That is the best run of a different row, the right half followed by the left half, and no run of the real row adds up to 9. This is why the tree always passes the left child first.

**A merge that is not correct: the average.** Suppose each node stores the average of its range and the merge takes the average of the two children. For three values 0, 0, 1, the left child covers two of them and the right child covers one. The program's tree said 0.50; the true average is 0.33. The two halves have different sizes, so they should not count equally. The fix is the usual one for this kind of trouble: **store what can be glued, and work out the answer at the end.** Store the pair (sum, count), merge both by adding, and divide only when you answer the question.

### What it costs

| Operation | Time | Why |
|---|---|---|
| Build | O(n · M) | n leaves and n − 1 merges, each costing M |
| Query | O(log n · M) | O(log n) nodes visited, at most one merge each |
| Update | O(log n · M) | One merge per level on the path to the root |
| Memory | 4n cards | The vector size from [[DS-08.01]] |

Here M is the cost of one merge. For sums, minimums, and the cards in this section, M is a small constant: a few comparisons and additions. For gcd, one merge runs Euclid's algorithm, which takes O(log V) steps for values up to V, so a query costs at most O(log n · log V).

**Memory grows with the card.** The program measured the cards and the size of a whole tree for n = 2·10^5:

{{trace: DS-08/cards-sizes.trace.md}}

A typical memory limit is 256 MB, so all of these fit easily. A card with dozens of numbers, such as a 10 × 10 table, would need 100 times the memory of a sum tree. Count before you code.

### The code

**Teaching version.** The minimum-and-count card is a struct with its two rules. The keyword `static` puts a function inside the struct's type rather than inside one card, so `MinCount::leaf(5)` means "the leaf rule of the MinCount card type".

{{code: DS-08/merge.teach.cpp region=mincount}}

- `merge` checks the two strict cases first. Only when neither minimum is smaller are they equal, and then the counts add.
- Taking a whole card with `return left;` keeps its count, which is right: every copy of the joined minimum is in that range.

The tree itself is written once, for any card type:

{{code: DS-08/merge.teach.cpp region=tree}}

- `template <class Card>` makes one tree definition work for every card type. `SegTree<MinCount>` is the tree of minimum cards, and `SegTree<Stretch>` is the tree of best-run cards from Example problem E1.
- The query is the second style from the precise version: the two `if` lines before the last `return` make sure a child is asked only if its range overlaps the question. There is no "outside" case at all.
- In `build`, `update` and `query`, the left child's card is always the first argument of `merge`.

**Contest version.** The same template, compact, with both card types:

{{code: DS-08/merge.contest.cpp region=snippet}}

Both versions were checked on 1,000 random arrays of up to 30 elements, each with up to 40 mixed corrections and questions of both kinds, and on 5 hand-made inputs: one element, all equal, all negative, the example of this section, and values of ±10^9. The reference program found minimums by scanning and best runs by trying every start and every end.

### Example problem E1: Best stretch of days

**The statement.** A food truck records its profit for each of n days, numbered 0 to n − 1. A profit can be negative, because a rainy day can cost more than it earns, and |profit| ≤ 10^9. You get q messages, with n and q up to 2·10^5:
- "set i v": the profit of day i was recorded wrongly and is really v;
- "best l r": the owner considers opening only for a run of consecutive days inside days l to r. What is the largest total profit of a non-empty run of consecutive days within [l, r]?

**First thought.** For each question, run the classic one-pass method for the best run (Kadane's algorithm, taught with prefix sums in DS-02) over days l to r. That is O(n) per question, so up to 4·10^10 steps again.

**Second thought: one number per node.** Put "the best run inside my range" on each card and glue with max. The program's search for the smallest failing input found it at once: for the two days 1 1, both halves say "best 1", so the tree says 1, but the run of both days earns 2. The best run of a joined range can **cross the middle**, and neither half's best run knows about it.

**Third thought: what would a crossing run need?** A run that crosses the middle is a run that ends at the right end of the left part, followed by a run that starts at the left end of the right part. The two sides can be chosen separately, so the best crossing run is

- the best run ending at the left part's right end, called its best **suffix**,
- plus the best run starting at the right part's left end, called its best **prefix**.

So each card needs its best prefix and best suffix too. But then the parent must also report its own prefix and suffix, so that its parent can use them. A prefix of the joined range either stays inside the left part, or covers the whole left part and continues into the right part. That needs the left part's **total**. The suffix is the mirror image. The card closes up with four numbers:

| Field | Meaning | How the joined card gets it |
|---|---|---|
| total | sum of the whole range | left.total + right.total |
| prefix | best non-empty run starting at the left end | max(left.prefix, left.total + right.prefix) |
| suffix | best non-empty run ending at the right end | max(right.suffix, right.total + left.suffix) |
| best | best non-empty run anywhere inside | max(left.best, right.best, left.suffix + right.prefix) |

A single day v has the card (v, v, v, v): the only run is the day itself.

> [!booknote] The static version of the best-run idea
> The EPI sample discusses splitting the maximum-subarray problem into left-only, right-only and crossing cases [[book:EPI:71|(p. 67 printed)]]. Its static linear-time program allows an empty run and returns 0 on an all-negative array. Our food truck problem requires at least one day. The four fields retain enough information to recompute a joined range in constant time, so the dynamic tree can handle a point correction without redoing a scan. Check the empty-run convention before choosing the leaf and identity.

![The rule for best at the root: left best 5, right best 5, across 4 + 2 = 6, so the joined best is 6](img/stretch-merge.svg)

**Why the rule is right.** Take any non-empty run inside the joined range [lo, hi], with the split after mid.
1. It lies inside the left part, or inside the right part, or it contains both mid and mid + 1. There is no fourth option.
2. If it lies inside one part, that part's `best` is at least its total.
3. If it crosses, it splits into a non-empty piece ending at mid and a non-empty piece starting at mid + 1. The first piece is at most `left.suffix` and the second at most `right.prefix`. And the run made of the best suffix and the best prefix really exists.
4. So the largest of the three candidates is the best run. The prefix and suffix rules follow by the same case split with one end fixed.

**A tiny example.** The profits for 8 days are 3 −4 5 −1 2 −6 4 1. The program printed every card, and then the steps of best(1, 6):

{{trace: DS-08/cards-stretch.trace.md}}

Look at the root, which glues node 2 (days 0 to 3, card 3 | 4 | 4 | 5) and node 3 (days 4 to 7, card 1 | 2 | 5 | 5). The best run inside the left part is 5, the best inside the right part is 5, and the best crossing run is the left suffix 4 (days 2 and 3, 5 − 1) plus the right prefix 2 (day 4). That gives 6, the root's best.

For the question best(1, 6), the query glued leaf 9, node 5, node 6 and leaf 14, and its answer is 6: days 2 to 4, 5 − 1 + 2. A brute-force check over every run agreed.

**The code.** The card, with each rule commented:

{{code: DS-08/merge.teach.cpp region=stretch}}

The tree is `SegTree<Stretch>` from the code above, unchanged. In `main`, a "best l r" message prints `bestTree.get(l, r).best`, and a "set i v" message calls `bestTree.set(i, v)`.

**How to represent an empty range** An outside node would need a card meaning "no days at all". Its prefix, suffix and best would have to be minus infinity, because no non-empty run exists. With `LLONG_MIN` standing in for minus infinity, the merge computes `left.total + right.prefix`, and adding a negative total to `LLONG_MIN` overflows. The mistakes below show what that did on this machine. The query that never asks outside children avoids the problem completely. Another safe representation is a card with an explicit empty flag. If either argument is empty, return the other card before doing arithmetic. In the bottom-up tree, a finite negative marker also works under the stated bounds, as [[DS-08.05]] explains.

**Cost.** Each message costs O(log n) merges of four numbers, so 2·10^5 messages take a few million steps. The totals reach 2·10^5 · 10^9 = 2·10^14, so every field is a `long long`. The card takes 32 bytes, and the tree 25.6 MB.

**The lesson.** When one number per node does not glue, ask: "to glue two of these, what else would I need to know about each side?" Add those fields, then check that the new fields can themselves be glued. Stop when the card closes up.

### Where the picture breaks

- **A real boss can glance at the desks.** A boss in the tree cannot. Everything the parent needs must be on the two cards. That is the whole difficulty of choosing a card, and the picture makes it look easier than it is.
- **A real report card can be read in any order.** The tree's cards come in a fixed order, left team first. With the best-run card, reading them the other way round gives a wrong answer.
- **A real office can ask for "nobody's card".** In the tree, an empty range may need a special card representation. The tree can avoid ever asking for it.
- **Real cards can hold anything.** Some summaries need more information than a fixed handful of numbers. For unrestricted values, a distinct-value count, median or mode by itself cannot be merged. When the possible values form a small fixed alphabet, a bitset of present values can answer distinct-count queries by union. For a larger alphabet, the memory per node can become prohibitive.

### Mistakes and misconceptions

The program behind the table below tried every small array, shortest first and values in increasing order, together with every question, until each wrong tree gave a wrong answer. A last control row runs the correct best-run card on every array up to length 6 and finds nothing.

{{trace: DS-08/mistakes.trace.md}}

> [!watch] A best-run card that keeps only "best"
> Gluing two "best run" numbers with max misses every run that crosses the middle. Smallest breaking case, from the table: {1, 1}, where the tree says 1 and the true best run is 2. Keep total, prefix, suffix and best.

> [!watch] 0 as the outside value of a min tree
> Copying the outside value 0 from the sum tree makes every question that passes an outside node answer at most 0. Smallest breaking case: {1, 1} and min(0, 0), where the tree says 0 instead of 1. Use a number above every element, or the query that never asks outside children. The same mistake in a max tree breaks on all-negative arrays: for {−5, −3}, max(0, 0) came out as 0 instead of −5.

> [!watch] LLONG_MIN as minus infinity, then added
> An "empty" best-run card made of `LLONG_MIN` breaks the moment a negative total is added to it. Smallest breaking case: {−1, −1} and best(0, 0). Built without checks, the program printed 9223372036854775807; the checking build stopped it with "Illegal instruction". With only positive values the bug hides, which makes it nasty. Skip outside children or represent the empty card explicitly. A finite negative marker is safe only after checking all possible additions and ensuring it is below every real answer.

> [!watch] −1 as the mark for "nothing" when −1 is a real value
> A merge that treats −1 as "no value here", in the style of Halim's `conquer`, mistakes a real −1 for an empty range. Smallest breaking case: {−1, 0} and min(0, 1), where the tree says 0 instead of −1. Use a value outside the range of the input, or no marker at all.

> [!watch] 1 as the outside value of a gcd tree
> 1 is neutral for multiplication, not for gcd: gcd(x, 1) = 1 for every x. Smallest breaking case: {1, 2} and gcd(1, 1), where the tree says 1 instead of 2. The neutral value of gcd is 0.

> [!watch] Storing an answer that does not glue, such as an average
> The average of two averages is right only when both halves have the same size. Smallest breaking case: {0, 0, 1}, where the tree says 0.50 instead of 0.33. Store (sum, count) and divide when you answer.

> [!watch] A tie that keeps only one count
> In the minimum-and-count merge, `if (left.value <= right.value) return left;` forgets the copies in the right range. Smallest breaking case: {1, 1} and min(0, 1), where the tree says "1 ×1" instead of "1 ×2". Equal minimums add their counts.

> [!watch] Left and right swapped in a merge whose order matters
> Building the prefix from the right part, or gluing `merge(right, left)`, describes a different row. Smallest breaking case: {−2, 1, 1} and best(0, 2), where the tree says 1 instead of 2. The left part's card is always the first argument.

### Check yourself

**1. Predict the output.**
In the min-count tree over the temperatures 5 2 7 2 9 2 4 6, which cards does min(3, 7) use, and what does it return?

<details class="answer">
<summary>Answer</summary>

Two cards: leaf 11 (hour 3, "2 ×1") and node 3 (hours 4 to 7, "2 ×1"). The root glues them into "2 ×2". Check: the readings 2 9 2 4 6 have minimum 2, reached twice. Note that node 2 was not used as a whole, because it also covers hours 0 to 2, which are outside the question; the query went down to leaf 11 through node 5.

</details>

**2. Compute by hand.**
Write the best-run card (total, prefix, suffix, best) of the three days −6 4 1.

<details class="answer">
<summary>Answer</summary>

Total −1. Prefix: the runs starting at the left end are −6, −2 and −1, so −1. Suffix: the runs ending at the right end are 1, 5 and −1, so 5. Best: 5, the run 4 1. The program's tree for the 8-day example glued exactly this card for days 5 to 7: −1 | −1 | 5 | 5.

</details>

**3. True or false, with a reason.**
A merge function must give the same card when its two arguments are swapped.

<details class="answer">
<summary>Answer</summary>

False. It must be associative, not commutative. The best-run merge is a counterexample: merge(node 3, node 2) in the 8-day example gave a best of 9, while the correct merge(node 2, node 3) gives 6. The tree always passes the left part first, so commutativity is never needed.

</details>

**4. Find the bug.**
A range-maximum tree returns 0 for nodes outside the question. It passes every test where the values are positive and fails on {−5, −3}. Which question fails first, and why?

<details class="answer">
<summary>Answer</summary>

max(0, 0). The root is only partly inside, so it asks both children. The right child is outside and returns 0, and max(−5, 0) = 0. The program gave 0 for max(0, 0) and for max(1, 1). The outside value must be below every element, such as `LLONG_MIN` (safe here, because the max merge never adds), or the query must skip outside children.

</details>

**5. Which technique fits?**
Questions ask "how many different values are in a[l..r]?" while values change. Can a small card do it?

<details class="answer">
<summary>Answer</summary>

The two counts alone are insufficient. If one half has distinct values {1, 2} and the other has {2, 3}, the joined count is 3. With {3, 4} on the right it is 4, although both child counts are unchanged. For a small value universe a bitset can record exactly which values appear. With unrestricted values and updates, look at offline techniques such as Mo's algorithm with updates (DS-16, an L6 idea).

</details>

**6. What changes if …**
… the food truck owner may also choose to open on no days at all, so the answer is never below 0?

<details class="answer">
<summary>Answer</summary>

Now an empty run counts, with total 0. A day v gets the card (v, max(v, 0), max(v, 0), max(v, 0)), and the merge stays the same. Now a neutral card exists: (0, 0, 0, 0), "no days, best run empty". A test program built this version with the outside value (0, 0, 0, 0) and compared it with trying every run on 604,106 questions over random arrays: all matched.

</details>

**7. Explain it back.**
In three sentences, explain why the merge must be associative.

<details class="answer">
<summary>Answer</summary>

The tree glues the pieces of a range in groups that depend on where the range falls, not in one fixed way. The build glues by halves, and a query glues whatever pieces it happens to collect, for example merge(node 5, merge(node 6, leaf 14)). Associativity guarantees that every grouping of the same pieces in the same order gives the same card, so every question gets the true answer.

</details>

### Variants and next steps

- **Where is the minimum?** Store the pair (value, index) and, on a tie, keep the smaller index, which is always the left one. Then a query returns the position of the first minimum in [l, r]. Laaksonen finds the minimum's position another way, by walking down from the root; that is [[DS-08.03]].
- **Products of matrices** (an L5 idea, see ALG-01 Matrix exponentiation). A card can be a small matrix, and the merge a matrix product. Matrix products are associative but not commutative, so the left-first rule matters there too.
- **Cards over values instead of positions.** A sum tree whose leaves stand for values, not positions, counts inversions and nested segments: [[DS-08.04]].
- **The same cards without recursion.** The bottom-up tree in [[DS-08.05]] needs a neutral value, because its query loop glues from both ends at once.
- **Changing a whole range.** "Add 5 to every element from l to r" with these cards needs lazy propagation, the subject of the lazy segment tree article (DS-09).
