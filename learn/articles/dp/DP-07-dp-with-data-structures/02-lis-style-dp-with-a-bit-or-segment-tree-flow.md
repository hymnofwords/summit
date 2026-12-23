---
id: DP-07.02
title: "LIS-style DP with a BIT or segment tree (Flowers)"
level: L5
hard: false
prereqs: [DP-07.01]
cues: ["longest or heaviest increasing subsequence with large n", "maximum sum increasing chain", "next chosen value must be at least the previous one and rise by at most D", "dp over j < i with a condition on values", "Fenwick tree of prefix maximum", "segment tree indexed by height", "Flowers AtCoder DP Q"]
---
> [!story] The lantern walk
> A street has n lanterns in a fixed order. Lantern i hangs at height h and gives brightness w. You light some of them, keeping their order. Each lit lantern must hang at least as high as the one before it, and no more than D higher, so the procession looks like a gentle climb. You want the most total brightness.
>
> The natural DP asks, for each lantern i, "which earlier lantern should come just before me?" It scans every j < i. With n = 2·10^5 that is about 2·10^10 steps.

[[DP-02.03]] found a longest increasing run with a `tails` list. That trick counts length only. Here each lantern has a **weight**, and there is a limit on the step. The list can no longer describe the best option, so we need something that answers "what is the best chain ending in this height window?"

### The picture: a filing wall sorted by height

> [!picture] One drawer per height
> Imagine a wall of drawers, one for each possible height, in order. Each drawer holds one card: the best brightness of any procession ending at that height. A new lantern arrives. It asks a clerk for the best card in the drawers from h − D to h, adds its own brightness, and files the result in drawer h, keeping whichever card is better.
>
> | On the wall | In the program |
> |---|---|
> | a drawer | a height after compression |
> | the card inside | the best chain ending at that height |
> | "best card from h − D to h" | a range maximum query |
> | filing a better card | a point update, keep the larger |
> | the clerk who finds it quickly | a segment tree |
>
> The picture has limits. They are listed under "Where the picture breaks".

![Six lanterns drawn as bars, with a window of heights 4 to 6 around the lantern of height 6 and the chain 4, 5, 6 highlighted.](img/02.svg)

### The idea in plain words

Process lanterns in street order. When you reach one, every lantern already filed is earlier on the street, so the order rule is taken care of. Only the height rule remains. Keep the best chain for each height in a tree. Ask for the best height in the allowed window. Then file your own result.

The DP table is now indexed by **value**, not by position. That is the whole change. The segment tree of [[DS-08.04]] was built for exactly this.

### A tiny example by hand

Lanterns, in order, are (4, 3), (2, 4), (5, 2), (6, 5), (3, 6), (5, 1), written as (height, brightness), with D = 2. The last column shows the drawers for heights 2 to 6 after each lantern.

> [!pause] Predict
> The lantern (3, 6) may follow heights 1, 2 or 3. What is the best chain it can extend, and what does it file?
>
> <details class="answer">
> <summary>Look at drawers 1, 2 and 3 only</summary>
>
> Drawer 2 holds 4, from lantern (2, 4). It extends that for a total of 4 + 6 = 10.
>
> </details>

{{trace: DP-07/02.trace.md}}

The largest card at the end is 11. It comes from 2, then 3, then 5 in street order: 4 + 6 + 1. A different chain, 4, 5, 6, gives 3 + 2 + 5 = 10. Neither chain starts at the first lantern, so no greedy first pick would find the winner.

### The precise version

For each lantern i in order:

$$dp[i] = w_i + \max\Big(0,\ \max_{j<i,\ h_i-D \le h_j \le h_i} dp[j]\Big)$$

In words: start a new chain, or extend the best earlier chain whose height fits under mine and within D below. The answer is the largest `dp[i]`. The `0` stands for "start here".

The heights can be up to 10^9, so we do not make 10^9 drawers. We **compress**: sort the distinct heights and use their positions as indices. The window h − D to h becomes the index range from the first height at least h − D to the position of h.

```pseudo
sorted ← distinct heights
for each lantern (h, w) in street order:
    from ← first index in sorted with value ≥ h − D
    at ← index of h
    chain ← w + tree.maximum(from .. at)
    tree.raise(at, chain)            (keep the larger card)
    answer ← max(answer, chain)
```

### Why it works

**The reason in one breath:** when lantern i asks, the tree holds exactly the finished chains of the lanterns before it, stored by height.

**Claim.** Before lantern i, drawer v holds the largest `dp[j]` over j < i with compressed height v, or 0.

**Start.** Before the first lantern all drawers are 0.

**Keeping it true.** Lantern i computes `dp[i]` from the drawers of exactly the allowed heights. By the claim, their maximum is the largest `dp[j]` over earlier lanterns whose height fits. So `dp[i]` is correct. Then we raise drawer h to at least `dp[i]`. Drawers never decrease, and the claim holds for i + 1.

**Why "ask first, record second" matters.** If the lantern recorded itself before asking, its own height is inside its window. It would extend itself and count its brightness twice.

**Why a maximum is enough.** A later lantern only cares how bright the best chain ending at some height is. Which lanterns it used does not change what may follow. That is the DP property: the state is (last height), and the value is the best total.

### What it costs

Sorting is O(n log n). Each lantern does two binary searches, one query and one update, each O(log n). Total O(n log n), about 4·10^6 basic steps for n = 2·10^5. Memory is O(n).

Brightness up to 10^9 times 2·10^5 lanterns is 2·10^14, so the card values must be `long long`.

### The code

The tree stores a maximum in every node. It is filled bottom-up, as in [[DS-08.05]].

{{code: DP-07/02.cpp region=tree}}

{{code: DP-07/02.cpp region=main}}

Notes on the lines. `lower_bound` finds the first height that is large enough. The query is half-open, so `at + 1` includes drawer `at` itself: equal heights are allowed. `raise` keeps the larger of the old and new card, because several lanterns can share a height. Both programs passed 1,000 random tests against the quadratic DP.

### Example problem E1: no limit on the climb

**Statement.** The same street, but D is infinite: any later lantern at least as high may follow.

**What changes.** The window starts at the smallest height, so every query is a **prefix**. A prefix maximum needs less than a segment tree. The Fenwick tree of [[DS-07.02]] can keep prefix maxima, provided values only grow.

{{code: DP-07/02f.cpp region=fenwick}}

The update walks up the covering cells and keeps the larger value. The query walks down the block sizes. It is about a third of the code, and it runs a little faster.

**Why "only grow" is the condition.** A Fenwick cell stores the maximum of a block. If one value in the block shrank, the cell would not know which other value was second best. Our cards only grow, so this never happens. For sums, the same Fenwick could take away a value. For maxima it cannot.

**A small check.** Heights 1000 and 1001 with brightness 1 each: compression maps them to 0 and 1, and the answer is 2. Indexing the Fenwick directly by height reads far outside the array.

### Which lanterns were chosen?

The tree gives the best value, not the list. To recover the list, store in each drawer a pair: the best total and the **index of the lantern** that achieved it. When lantern i asks, it learns which lantern it should follow. Save that as `from[i]`.

At the end, start at the lantern with the largest `dp` and follow `from` backwards until it says "nobody". Reverse the list, and you have the procession in street order.

```pseudo
chain, who ← tree.maximum(window)        (who = none if chain = 0)
dp[i] ← chain + w[i]
from[i] ← who
tree.raise(height of i, (dp[i], i))
```

On the tiny example the best lantern is number 5, height 5. It points to number 4, height 3, which points to number 1, height 2. That gives heights 2, 3, 5 and brightness 4 + 6 + 1 = 11.

### Where the classic puzzle sits

The title of this section mentions Flowers, task Q of the AtCoder DP contest. It is a chain of this family, with its own details. It is left for you to solve: you now own every tool it needs. Read its rules for ties and order before you code.

### A second use: how many chains?

Replace each card with a pair (best length, number of ways). When two cards meet, the longer one wins. If the lengths tie, add their counts. The tree combines pairs the same way it combines numbers, because this merge does not care about order. That gives the number of longest non-decreasing chains in O(n log n).

### Where the picture breaks

- **Real drawers hold many cards.** A drawer keeps only the best one. You cannot list the chains afterwards without saving extra "came from" links.
- **A clerk could remove a card.** A max Fenwick tree cannot. A segment tree can, by rebuilding the parents on the path.
- **Drawers appear only for heights you know.** Compression needs every height in advance. If heights arrive one at a time, use a map-based tree or a dynamic segment tree.
- **The street order is fixed.** If you could light lanterns in any order, you would sort by height and there would be no DP.

### Mistakes and misconceptions

> [!watch] Recording before asking
> With D = 0 and a single lantern (5, 3), the answer is 3. If you file it first and then ask for heights up to 5, you find the lantern itself and extend it: 6. Ask first, then file. The lantern may follow only earlier ones.

> [!watch] Overwriting instead of keeping the larger
> Lanterns (2, 12), (7, 8), (1, 8), (3, 14) with D = 4 should give 26. A plain assignment prints 22, because a weak later card wipes a strong earlier one.

> [!watch] Excluding equal heights
> Query `[from, at)` instead of `[from, at]`. Two lanterns of height 4 with D = 0 then give 1 instead of 2.

> [!watch] Wrong bound for the window's low end
> Use `lower_bound(h − D)`, not `upper_bound`. Lanterns (3, 1), (5, 1) with D = 2 give 2; the wrong bound gives 1.

> [!watch] Answering with the last chain
> The best procession may not end at the last lantern. For (5, 9) then (1, 1) the answer is 9, not 1.

> [!watch] `int` for the chain
> Three lanterns of brightness 10^9 add to 3·10^9. An `int` chain prints 2000000000.

> [!watch] Heights as indices
> Heights go up to 10^9, and no array is that long. Sort the different heights and use their ranks. The lower end of the window, `h − D`, is usually not a height of the list: find its place with `lower_bound`.

### Check yourself

**1. Predict.**
D = 0. Which lanterns may follow one another?

<details class="answer">
<summary>Rise by at least zero and at most zero</summary>

Only lanterns of equal height. The answer is the largest total brightness of one height.

</details>

**2. Change the rule.**
Now each must be strictly higher. What one change do you make?

<details class="answer">
<summary>Move the right end of the window</summary>

Query `[from, at)`, excluding the lantern's own height. Every step must then rise.

</details>

**3. Find the bug.**
A student sorts the lanterns by height and then runs the DP. Why is it wrong?

<details class="answer">
<summary>What did sorting destroy?</summary>

The street order. Sorting lets a chain use lanterns out of order.

</details>

**4. What changes for minimum total cost?**

<details class="answer">
<summary>Mirror the combine</summary>

Use a minimum tree filled with "impossible", and take min instead of max. The empty chain still costs 0.

</details>

**5. Cost.**
Why is a segment tree here O(log n) per lantern, not O(n)?

<details class="answer">
<summary>Count tree levels</summary>

A query picks at most two nodes per level and an update visits one per level.

</details>

**6. Explain it back.**
Why does processing in street order remove one of the two conditions?

<details class="answer">
<summary>Ask what is already in the tree</summary>

Only earlier lanterns are filed, so "j < i" is automatically true. The tree only has to check heights.

</details>

### Change one thing

Let the climb limit D be different for each lantern: lantern i may follow only heights from h − D_i to h. Nothing in the method breaks, because each lantern asks its own window. Now try the reverse: D belongs to the **previous** lantern. Then a window query no longer works, since the condition is h_j ≥ h − D_j. Think about which number you would have to sort by instead.

The next section sorts events by time before asking: [[DP-07.03]].
