---
id: GRD-01.01
title: "Sort first"
level: L2
hard: false
prereqs: [LNG-03]
cues: ["sort first", "sort then scan", "adjacent pairs", "neighbours after sorting", "closest pair", "find duplicates", "merge overlapping ranges", "merge intervals", "sort by start", "reduce pairs to neighbours", "n log n instead of n squared", "preprocessing", "order reveals structure", "sorting as a tool"]
---

### Put the data in order before you think

Some problems ask about **pairs**. Is any value repeated? Which two values are closest? Which time ranges overlap? The direct answer is to check every pair. For `n` values that is `n(n − 1)/2` pairs, and for `n = 10⁵` that is five billion checks. The program will not finish in time.

There is a cheap move that often works: **sort the data first**. Sorting costs about `n log n` steps. Once the data is in order, the pairs you care about turn out to be **neighbours**, and a single pass over the neighbours finishes the job. The total is a sort plus a scan, which is far below `n²`.

This section is about that move. It is the first idea of a greedy solution, because almost every greedy method in this course starts with a sort. The sorting itself is covered in [[SRT-01]] and the calling of `std::sort` in [[LNG-15]]. Here the question is different: *what does a sorted array make easy?*

The short answer is three things. Equal values end up side by side. The two closest values end up side by side. And ranges, once sorted by their start, can be merged by walking left to right and keeping one current block. We will do all three, with code that was run and checked against a slow version on random input.

> [!picture]
> **Everyday picture: books on a shelf, ordered by height.** A pile of books lies on the floor. You are asked: "Are two of these exactly the same height?" On the floor you would have to compare every book with every other. Once the books stand on the shelf from shortest to tallest, you only look at books that stand **next to each other**. Two equal books cannot be far apart, because anything between them would have to be equal too.
>
> | On the shelf | In the program |
> |---|---|
> | the pile on the floor | the unsorted array |
> | standing the books in height order | `sort` |
> | two books side by side | `a[i - 1]` and `a[i]` |
> | the gap between two neighbours | `a[i] - a[i - 1]` |
> | a book between two others | a value between two values in the order |
> | walking along the shelf once | one scan of `n - 1` neighbour pairs |

![A shelf of six numbered books in height order 8, 8, 19, 30, 41 and 52. The first two books are highlighted because they are equal. Labels between neighbours show the gaps 0, 11, 11, 11 and 11.](img/shelf.svg)

### The idea in plain words

An array in input order is a mess: any value can be next to any other. A sorted array has a strong property. If `a[i] ≤ a[j] ≤ a[k]`, then `a[j]` sits between `a[i]` and `a[k]` in the array as well. Order in value matches order in position.

That property gives a rule you can use again and again:

> If `x ≤ m ≤ y`, both gaps `m − x` and `y − m` are at most `y − x`. Both are strictly smaller when `x < m < y`.

So at least one closest pair is adjacent after sorting. With three copies of 8, the first and last copies also attain the minimum, but the first two already reveal the zero gap.

- **"Is any value repeated?"** If `x` appears twice, then every value between the two copies equals `x`. So the copies are neighbours, or have only copies of `x` between them. Either way, two equal values are adjacent somewhere.
- **"What is the smallest gap between two values?"** If the closest pair had a value between them, that value would be closer to one of them. So the closest pair has nothing between: they are neighbours.
- **"Which ranges overlap?"** Sort the ranges by start. Then a range can only overlap the block you are building if it starts before that block ends. Ranges that start later cannot reach back.

After the sort the scan needs only the previous element. That is why the code is short.

### The precise version

The first helper answers: does any value appear more than once? It takes a copy, sorts it, and compares each element with the one before.

{{code: GRD-01/sortfirst.cpp region=adjacent-duplicates}}

The loop starts at `i = 1`, so `a[i - 1]` always exists. An empty array and an array with one value give `false`, which is right: they have no pair. The vector is passed **by value**, so sorting does not change the caller's array. If you need the original order later, keep the copy.

The second helper finds the smallest gap between any two values.

{{code: GRD-01/sortfirst.cpp region=closest-pair}}

The helper returns `INT_MAX` if fewer than two values arrive. Handle that case separately because no pair exists. The mathematical gap is non-negative after sorting, but it can exceed `INT_MAX`. For unrestricted 32-bit inputs, widen before subtracting with `1LL * a[i] - a[i - 1]` and use `long long` for the running minimum and return value.

Here are both helpers on the row `41 8 19 8 30 52`, followed by a run of the third helper (merging ranges), which the next sections use:

{{trace: GRD-01/sortfirst.trace.md}}

In the first table the pair `8, 8` has difference 0, and `equal?` is `yes`: the row has a repeat, and the closest gap is 0. The other neighbours are `11` apart. In the second part, the program checked each helper against the slow all-pairs version on 500 random arrays and they agreed every time. The last table shows the saving: for a million values the all-pairs method does about `5 · 10¹¹` checks, and the sorted scan does `999,999`.

### Example 1 · Is any value repeated?

A class of `n` students each writes a locker number. Is any locker used twice?

The slow way compares every pair. The fast way sorts the numbers and compares neighbours, using `hasDuplicate` above. For `n = 10⁵`, the sort does about `1.7 million` comparisons, and the scan does `99,999`. A computer does that in a few milliseconds.

Take the row `7 3 9 3 5`. Sorted, it reads `3 3 5 7 9`. The first two neighbours are equal, so the answer is yes. For the row `7 3 9 4 5`, sorted `3 4 5 7 9`, no neighbours match, so the answer is no.

Two other tools solve the same task. A `set` can store the numbers and reject a second copy ([[LNG-17.04]]). A frequency array works if the values are small ([[LNG-10.04]]). Sorting is the tool that needs no assumption about the values, and that is why it is the one to try first. It also keeps going when the question grows: "how many *distinct* values are there?" becomes "count the places where `a[i] != a[i - 1]`, plus one".

### Example 2 · The closest pair of values

A list of `n` building heights. What is the smallest height difference between two buildings?

After sorting, the answer is the minimum of the `n − 1` neighbour gaps. Here is why this is enough. Suppose the closest pair is `a[i]` and `a[k]` with `i < k`, and suppose there is an index `j` between them. Then `a[i] ≤ a[j] ≤ a[k]`. The gap `a[j] − a[i]` is at most `a[k] − a[i]`, so the pair `a[i], a[j]` is at least as close. So a closest pair can always be chosen with `k = i + 1`.

On the row `41 8 19 8 30 52`, the gaps are `0, 11, 11, 11, 11`, so the answer is `0`. On `3 9 1 7`, sorted `1 3 7 9`, the gaps are `2, 4, 2`, so the answer is `2`.

Two practical details. First, the difference of two values of magnitude up to `10⁹` reaches `2 · 10⁹`, a little below the limit of a 32-bit `int` (about `2.147 · 10⁹`). A little more range and it overflows ([[LNG-04.03]]). Use `long long` when the values are large and may be negative. Second, if the task asks *which* pair, store the positions too: sort indices by value, as in [[SRT-01.07]], or keep `(value, index)` pairs.

### Example 3 · Merging overlapping time ranges

A room is booked in several time ranges `[start, end]`. Some overlap. How many separate blocks of time are booked, and what are they?

Sort the ranges by start. Now walk through them and keep one **current block**. For each range:

- If its start is at most the block's end, it overlaps the block. Extend the block's end to the larger of the two ends.
- Otherwise it starts after the block, so the block is finished. Store it and start a new block with this range.

The last block is stored when the walk ends. This is `mergeRanges`:

{{code: GRD-01/sortfirst.cpp region=merge-ranges}}

The trace above shows the six ranges `(9,12) (1,4) (3,6) (11,15) (20,22) (5,5)`. After the sort they come as `(1,4) (3,6) (5,5) (9,12) (11,15) (20,22)`. The range `(3,6)` starts inside `[1,4]`, so the block becomes `[1,6]`. The point range `(5,5)` is inside it. The range `(9,12)` starts after 6, so a new block opens. The range `(11,15)` starts at 11, inside `[9,12]`, and the block grows to `[9,15]`. The last range stands alone. The result is three blocks: `[1,6]`, `[9,15]`, `[20,22]`.

Why can a later range never overlap an *earlier closed* block? Its start is at least the start of every range before it, and the block already ended before that start. Nothing to the right can reach back. This is the same "nothing between" idea in another shape.

The rule `start <= end` treats ranges that touch at one point as overlapping. If the statement says they should stay separate, change it to `<`. Read the statement for this detail every time.

> [!why]
> **Why sorting makes pair questions easy.** Take any property of a pair `(x, y)` that gets *better* as the two values get closer, such as "equal" or "small gap". After sorting, if `x` and `y` have a value `m` between them, the pair `(x, m)` has the property at least as well as `(x, y)` does. So a best pair can always be found among neighbours. The sort replaces `n(n − 1)/2` candidates by `n − 1`, and the proof is one inequality. The same logic is behind most "sort then scan" solutions.

### What it costs

Sorting takes `O(n log n)` comparisons ([[SRT-01.06]]). At `n = 200,000`, `n log₂ n` is roughly 3.5 million. The scan then checks exactly 199,999 neighbouring pairs.

| Step | Time | Extra memory |
|---|---|---|
| copy the array | `n` | `n` values |
| sort | `n log n` | none or `n` |
| one scan over neighbours | `n` | none |

A few facts to hold:

- A sort changes the order. If you need the original positions, sort `(value, index)` pairs or sort an array of indices, as in [[SRT-01.07]].
- Differences and sums of large values overflow `int`. Use `long long` ([[LNG-04.03]]).
- Equal values are fine for the neighbour argument. They only make the gap 0.
- For ranges, the sort key is the start. Ties in the start do not matter for merging, because `max` handles them.
- If the values are small whole numbers, counting can replace the sort ([[SRT-01.05]]), and the whole method is `n + m`.

### Where the picture breaks

The shelf of books is a one-number picture, and real problems are bigger:

- **A shelf has one key.** Real records have several fields. "Closest" may mean closest in time, or in price, and the sort must use the field the question is about.
- **Neighbours work for one dimension only.** On a map with `x` and `y`, the nearest point is not always the next one in `x`-order. Sorting by one coordinate does not give the closest pair in the plane without more work.
- **A shelf has no equal-looking different books.** Two equal values may be different records. Sorting may put them in either order unless you ask for a stable sort ([[SRT-01.07]]).
- **Books do not overflow.** The difference of two large values can exceed what an `int` holds.
- **Sorting is not free.** On a very small array, or one that is already in order, a quadratic check may be as fast and easier to read. Use sorting when `n` is large enough to matter.

### Common mistakes

> [!watch]
> **Sorting the original array when you still need it.** Symptom: later code reads values in the wrong positions. Cause: `sort(a.begin(), a.end())` changes `a` in place. Fix: sort a copy, or store `(value, index)` pairs first.

> [!watch]
> **Comparing** `a[i]` **with** `a[i + 1]` **and running to the end.** Symptom: a crash or a garbage value at the last index. Cause: the loop reads one cell past the array. Fix: start the loop at `i = 1` and compare with `a[i - 1]`, or stop at `n - 1`.

> [!watch]
> **Using** `int` **for gaps and sums.** Symptom: a negative gap or a wrong answer on tests with values near `10⁹`. Cause: `a[i] - a[i - 1]` overflows once values pass about `10⁹` in magnitude. Fix: store the values in `long long`.

> [!watch]
> **Merging ranges without sorting by start.** Symptom: blocks that should join stay apart. Cause: the walk assumes later ranges start later. Fix: `sort(ranges.begin(), ranges.end())`. Pairs sort by the first member by default.

> [!watch]
> **Extending the block's end with the new range's end.** Symptom: a short range inside a long one shrinks the block. Cause: `end = range.end` instead of the larger of the two. Fix: `end = max(end, range.end)`.

> [!watch]
> **Deciding the touching case by habit.** Symptom: one test fails, the one where two ranges meet at a point. Cause: `<=` versus `<` chosen without reading the statement. Fix: ask "do ranges that share only an end overlap?", and write the answer in a comment.

> [!watch]
> **Looking only at neighbours for every question.** Symptom: for `-10 1 2 9` you want the pair whose sum is closest to 0, and you find `1 + 2 = 3`. The best one is `-10 + 9 = -1`. Cause: neighbours are right for the smallest **difference**, and not for every goal. Fix: ask which pairs can be best. For sums, use one pointer from each end.

### Check yourself

1. **Q1:** Why must two equal values be neighbours, or separated only by equal values, in a sorted array?

<details class="answer">
<summary>Show answer</summary>

Any value between two copies of `x` in a sorted array is at least `x` and at most `x`, so it is `x`. Everything between the copies is another copy.

</details>

2. **Q2:** The sorted row is `2 5 6 12 20`. What is the smallest gap, and which pair gives it?

<details class="answer">
<summary>Show answer</summary>

The gaps are `3, 1, 6, 8`. The smallest is `1`, from the pair `5, 6`.

</details>

3. **Q3:** Ranges `(4,6) (1,5) (7,9) (6,7)` are merged with the rule "overlap if start ≤ end of block". How many blocks result?

<details class="answer">
<summary>Show answer</summary>

After sorting by start: `(1,5) (4,6) (6,7) (7,9)`. With the rule `≤` the block grows to `[1,5]`, then `[1,6]`, then `[1,7]` because `6 ≤ 6`, then `[1,9]` because `7 ≤ 7`. The answer is one block. With the rule `<` the first two ranges still join into `[1,6]`, but `6 < 6` is false, so `(6,7)` starts a new block, and `(7,9)` starts another. That gives three blocks.

</details>

4. **Q4:** A friend finds the closest pair of values by sorting and comparing only the first and last values. What is wrong?

<details class="answer">
<summary>Show answer</summary>

The first and last values are the *farthest* pair, not the closest. The closest pair is always a neighbour pair, so every neighbour gap has to be checked.

</details>

5. **Q5:** You need the closest pair of values and also their original positions. What do you sort?

<details class="answer">
<summary>Show answer</summary>

Sort pairs `(value, original index)`, or an array of indices ordered by value. The neighbour scan then reads the original positions from the pair or the index.

</details>

6. **Q6:** How do you count the different values in the sorted row `1 1 2 5 5`?

<details class="answer">
<summary>Answer</summary>

Count the places where a value differs from the one before it, and add 1 for the first: the 2 and the first 5 are new, so there are 3.

</details>

### Variants and extensions

- **Counting distinct values.** After sorting, count positions where the value changes. The answer is the number of changes plus one for a non-empty array.
- **The mode.** After sorting, equal values form runs. The longest run is the most frequent value.
- **Sort and binary search.** Sort once, then answer many "is `x` present?" questions with binary search ([[SRC-03]]).
- **Sort and two pointers.** For "is there a pair with sum `s`?", sort, then move one pointer from each end towards the middle.
- **Sweep over events.** Turn each range into a `+1` at its start and a `−1` at its end, sort the events, and walk through them. This counts how many ranges are open at each moment.
- **Sort to unlock a greedy rule.** Matching, scheduling and selection problems often become easy once the items are in the right order. This is the topic of the rest of GRD-01 ([[GRD-01.02]]).

### What to practise next

- **Drill 1:** for the row `15 3 9 3 21 12`, write the sorted row, the neighbour gaps, and the answers to "any repeat?" and "smallest gap?".
- **Drill 2:** merge the ranges `(2,5) (8,10) (4,7) (11,11) (10,12)` by hand with the rule `<=`, then with the rule `<`. Compare the two answers.
- **Drill 3:** write the all-pairs version of `smallestGap` and test it against the sorted version on 1,000 random small arrays. Then time both for `n = 20,000` ([[CON-03.07]]).

### Quick recap

- Sorting turns many pair questions into neighbour questions. The sort costs `n log n` and the scan costs `n`.
- The reason is "if something lies between two values, it is closer to each of them": equal pairs and closest pairs are neighbours.
- Ranges sorted by start can be merged in one walk with one current block, using `max` for the end.
- Sort a copy, or sort `(value, index)` pairs, when positions matter.
- Use `long long` for gaps. Decide how touching ranges behave before coding.
- Sorting is the first step of most greedy solutions in the sections that follow.
