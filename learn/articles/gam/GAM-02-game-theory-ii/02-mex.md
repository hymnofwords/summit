---
id: GAM-02.02
title: "Mex"
level: L5
hard: false
prereqs: [GAM-02.01]
cues: ["mex"]
---

> [!story]
> You have modelled a game as a DAG. Each state may have many legal moves, and their successor Grundy numbers can repeat. The next step is to calculate the smallest nonnegative number that never occurs among those successors. This sounds easy, but a poorly implemented mex can dominate the runtime or produce wrong numbers when values are large.

### The picture

> [!picture]
> Imagine a car park whose spaces are numbered 0,1,2 and so on. The successor Grundy numbers tell us which space numbers are occupied. The mex is the first free numbered space, starting at zero. Occupying space 1 twice does not change which spaces are free, and an occupied space numbered one million need not matter if the first few spaces are sparse.
>
> | In the situation | In the method |
> |---|---|
> | Space number | Nonnegative integer candidate |
> | Occupied space | Successor Grundy number present |
> | First free space | mex |
> | Two claims for the same space | Duplicate successor values |

![Mark occupied candidate integers 0 through the successor count, then choose the first unmarked position.](img/02.svg)

### The idea in plain words

Mex stands for minimum excluded value. It is the smallest nonnegative integer that does not appear in a collection.

The important words are smallest, nonnegative and absent. If the collection is {1,2,3}, mex is zero. If it is {0,1,3}, mex is two. If the collection is empty, mex is zero.

There is no requirement that input values be ordered. Duplicate values are irrelevant to presence. A large value changes the mex only if it fills the current smallest gap.

To calculate the mex of d values efficiently, we do not need a frequency array as large as the largest value. The answer is at most d. Create marks for integers zero through d, mark the values that lie in that range, then find the first unmarked one.

### A tiny example by hand

Take successor values [4,0,1,1,8]. There are five options, so create six Boolean marks indexed from zero to five.

Start with [false,false,false,false,false,false]. Process 4, setting index four. Process 0 and 1, setting their indices. The duplicate 1 does nothing new. Ignore 8 because it lies outside the candidate range.

| Candidate | 0 | 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|---|---|
| Present? | yes | yes | no | no | yes | no |

Scan from zero. Zero is present, one is present, and two is absent. Thus mex is two.

If the collection consists of [0,1,2,3,4], every candidate below five is marked and mex is five. This is why the mark array needs d+1 entries rather than d.

> [!pause] What is the mex of [1000000000,1000000000]?

Zero. There are two values, but neither occupies candidate zero. We can answer using three Boolean marks and no huge frequency array.

### The precise version

For a list values of length d, define mex(values) as min{x>=0 : x does not occur in values}. Allocate seen of length d+1 with all entries false.

For every x in values, if 0<=x <= d, assign seen[x]=true. Ignore the remaining x values. Then inspect x=0,1,...,d in increasing order. Return the first x for which seen[x] is false.

In game theory, successor Grundy numbers are nonnegative. The check for x>=0 in the reusable helper also prevents invalid indexing if a caller supplies a negative sentinel by mistake. A negative sentinel representing an uncomputed successor should still be treated as an error in the game DP rather than silently accepting an incomplete calculation.

The output type can be int when d fits int. Use size-aware loops if input option lists could exceed that bound.

### Why the bound on mex holds

Among the d+1 numbers 0,1,...,d, at most d distinct numbers can occur in a list of d entries. By the pigeonhole principle, at least one is missing. Hence the smallest missing nonnegative integer is no greater than d.

For each candidate x in that range, seen[x] is true if and only if some entry of values equals x. The scan checks candidates in increasing order, so every candidate before the returned index is present. The returned candidate is absent. Values outside the range cannot affect this outcome because the answer is known to be inside the range.

This proves the algorithm both finds a missing number and finds the smallest one. The proof also establishes the two fundamental mex properties used in the Sprague-Grundy theorem.

If m=mex(values), every integer less than m occurs in values. Otherwise a smaller missing integer would contradict minimality. And m itself is absent by definition. No claim is made about numbers greater than m: they may be present or absent.

For game states, those properties mean a position of Grundy m cannot move to Grundy m, but it can move to every smaller Grundy value. That is the part of its move structure corresponding to a Nim heap of size m.

### What it costs

Creating seen takes O(d+1) initialisation work. Marking the list takes O(d) operations, and scanning candidates takes at most d+1 operations. Therefore total time is O(d+1) and additional memory is O(d+1).

If you collect successor values for all vertices, the sum of d over the states equals the number of edges E in the game graph. A fresh Boolean array sized to each actual outdegree gives O(V+E) total mex work.

An alternative implementation uses a set of the successor values. Inserting d values costs O(d log d) with an ordered set. Checking successive candidates also costs logarithmic time per candidate, leading to a higher bound. An ordered set can still be convenient for very small examples.

A hash set can achieve expected constant-time membership checks but introduces hashing overhead. The bounded Boolean array uses the proven maximum mex to avoid both large-value allocation and hashing.

For many repeated calls, you can reuse a mark array with timestamps. Instead of clearing every entry, store the current call ID when an index is marked. Treat a cell as present only if its stored timestamp matches the current call. Allocate sufficient capacity for the largest candidate range. When the timestamp counter approaches overflow, reset the table safely. For the teaching version, allocating the exact d+1 entries keeps the invariant easy to check.

### C++20 code

{{code: GAM-02/grundy.hpp region=mex}}

The Boolean vector contains d+1 false bits initially. The first loop marks only valid candidate indices. The next loop returns the first unmarked candidate. The final return is defensive; the pigeonhole proof guarantees at least one missing entry within the actual array.

{{code: GAM-02/grundy.hpp region=subtraction}}

This routine calculates Grundy numbers for a subtraction game on one heap. The list moves contains positive integers that may be removed. For each size s, visit every legal move d <= s and collect the previously computed value g[s-d]. Then assign its mex.

Since every removal is positive, s-d is smaller than s and is already computed by the ascending size loop. The base g[0]=0 follows from initialising the vector and having no legal move at size zero.

### Example problem E1

A game has one pile of stones. Each move removes exactly one, three or four stones, provided there are enough. Players alternate, and the last move wins. Compute the Grundy value of every pile size from zero through seven.

At size zero there is no move: g[0]=0.

At size one, removing one reaches zero, so g[1]=mex({0})=1.

At size two, only removing one is legal, reaching size one. Thus g[2]=mex({1})=0.

At size three, removing one reaches size two with value zero, and removing three reaches size zero with value zero. The mex is one.

At size four, the possible next sizes are three, one and zero. Their values are one, one and zero. The mex is two.

At size five, the next sizes are four, two and one, with values two, zero and one. The mex is three.

At size six, the next sizes are five, three and two, with values three, one and zero. The mex is two.

At size seven, the next sizes are six, four and three, with values two, two and one. Zero is absent, so its Grundy value is zero.

| Stones | Successor values | Grundy |
|---:|---|---:|
| 0 | empty | 0 |
| 1 | 0 | 1 |
| 2 | 1 | 0 |
| 3 | 0,0 | 1 |
| 4 | 1,1,0 | 2 |
| 5 | 2,0,1 | 3 |
| 6 | 3,1,0 | 2 |
| 7 | 2,2,1 | 0 |

The value three first occurs at size five because the three allowed moves produce all of zero, one and two. No state can have a Grundy number greater than three in this game, since it has at most three legal move choices.

If another independent pile has Grundy number two and this pile has size seven, the combined xor is two because g[7]=0. The player should change the other pile if it can reach Grundy zero. They cannot move the seven-stone pile's Grundy from zero to zero, because mex excludes the current value from the successor list.

### A common optimisation boundary

Imagine a problem asks for Grundy values for all pile sizes up to N, and there are k allowed removal sizes. The bottom-up loop considers k moves at each size, and computing mex costs at most O(k). Total time is O(Nk) and memory is O(N+k).

If k is small, this may be efficient for N around one million. If k is of order N, the bound becomes quadratic. You might then exploit the structure of the allowed move set, look for proved periodicity or derive a closed-form formula. A faster mex implementation alone cannot remove the cost of generating every legal transition.

For very large state spaces, memoised Grundy evaluation can be useful when only a few states are reachable from the requested positions. Ensure the state representation uniquely identifies future legal moves, and that the recursion eventually terminates.



### Where the picture breaks

The car park picture helps with membership and the first gap. It does not imply that the largest occupied space bounds the storage you need. The important bound is the number of given values, which guarantees a gap among the first d+1 nonnegative candidates.

### Mistakes and misconceptions

> [!watch] Beginning the search at 1
> For {1, 2, 3} the mex is 0, and a state with this number is lost. If you begin at 1, you get 4 and call it won. The 0 is the most important candidate of all. Start the loop there.

> [!watch] Taking the largest value plus one
> For {0, 2} that gives 3, but the first gap is 1. The two agree only when there is no gap, as for {0, 1, 2}, and that is why short tests pass. Go up from 0 and stop at the first missing number.

> [!watch] One mark too few
> With the three successors 0, 1 and 2 the answer is 3. An array with three marks ends at index 2, and the search runs outside. For `d` successors you need the candidates 0 to `d`: `d + 1` marks.

> [!watch] Using the maximum input value as array length
> The successors have the values 0 and `10^9`. An array up to the maximum needs 4 GB as `int`. But two values can block at most two candidates, so the answer is at most 2. Three marks are enough: for `d` values, use `d + 1` marks, and ignore everything larger.

> [!watch] Counting repeated values
> For {0, 0, 1, 1, 3} there are five values, but only three different ones. If you count how many places are filled instead of marking which, you miss the gap at 2. A mark is set or not set; setting it twice changes nothing.

> [!watch] Leaving stale marks from an earlier call
> The first list is `{0, 1}`, the second is `{1}`. The mex of the second is 0. If the mark for 0 is still set from the first call, you get 2. The function is right on the first call, so a single test does not show it. Clear the marks, or store the number of the call in them.

> [!watch] Computing a successor before its state is known
> The only successor has the value 1, but its entry is not filled yet and still contains 0. The mex of `{0}` is 1, and the right answer, the mex of `{1}`, is 0. An empty entry looks like a real value. Go from small heaps to large ones, or compute with recursion and memory.

### Check yourself

What is mex({})?

<details class="answer">
<summary>Start at zero.</summary>

Zero. Nothing is there, so 0 is missing.

</details>

What is mex({1,2,3})?

<details class="answer">
<summary>Is zero present?</summary>

Zero, because 0 itself does not occur.

</details>

What is mex({0,0,1,1,3})?

<details class="answer">
<summary>Find the first gap.</summary>

Two. 0 and 1 are there, however often, and 2 is not.

</details>

Why is mex of d values at most d?

<details class="answer">
<summary>Count d+1 candidate integers.</summary>

There are `d + 1` candidates from 0 to `d`, but only `d` values. So at least one candidate is missing.

</details>

How many mark entries are needed for four options?

<details class="answer">
<summary>Include candidate d.</summary>

Five, for the candidates 0 to 4.

</details>

If a state has Grundy three, what smaller values must appear among its options?

<details class="answer">
<summary>Use the missing-value property.</summary>

Zero, one and two. Otherwise the mex would be smaller.

</details>

### Change one thing

In the subtraction example remove the move of four stones, leaving {1,3}. Both legal removals are odd, so every move flips pile parity. Inductively the Grundy values are zero at even sizes and one at odd sizes: an even pile can only reach odd values one, and every odd pile can reach an even value zero. This gives a simple pattern to compare with the original table.

### Variants and extensions

For bigger generated value sets, sorting and scanning can calculate a mex without a dense array, but it generally costs O(d log d). For many repeated small mex calls, bounded timestamp arrays can reduce allocation overhead while retaining linear work per call.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: GAM-02/02.trace.md}}

### Quick recap

Mex is the first absent nonnegative integer. For d values, inspect only candidates zero through d. Mark membership and scan from zero. This gives linear work and the exact smaller-number availability property used by Grundy theory.
