---
id: SRC-09.02
title: "Counting subset sums"
level: L5
hard: false
prereqs: [SRC-09.01]
cues: ["counting subset sums"]
---

> [!story]
> An event organiser has forty optional donations, some with the same amount. She asks how many distinct sets of donors reach an exact target. An earlier existence checker would stop after finding the first matching pair of half sums. Counting every matching subset requires a stronger invariant: equal sums may correspond to many different donor sets. A frequency of three means three choices, each of which must be counted.

### The picture

> [!picture] Two ledgers with repeated totals
> Each ledger records one row for every subset of its side. Different choices may have identical totals, but they keep separate rows. For a given left row, count all right rows with the complementary total. Add these counts for every left row.
>
> | In the situation | In the method |
> |---|---|
> | a ledger row | one subset of a half |
> | repeated total | different subsets with equal sum |
> | matching right rows | compatible continuations |
> | sum of matching counts | number of full subsets |

![Equal half-sum values appear multiple times; each occurrence corresponds to a separate subset.](img/02.svg)

### The idea in plain words

Enumerate all subset sums of each half while preserving repetitions. Sort the right sums. For each left sum x, locate the block of right values equal to target-x. The length of that block gives the number of right choices that can be combined with this particular left choice. Add it to the answer.

For a target interval [L,R], count right values between L-x and R-x inclusive. The same reasoning replaces an exact lookup with two binary searches at the appropriate bounds.

### A tiny example by hand

Take array 2,2,3,3 and target five. Treat the repeated values as separate elements at distinct positions. Split the two twos and two threes.

| Left sums | Multiplicity |
|---|---:|
| 0 | 1 |
| 2 | 2 |
| 4 | 1 |

| Right sums | Multiplicity |
|---|---:|
| 0 | 1 |
| 3 | 2 |
| 6 | 1 |

> [!pause] How many full subsets reach five?
> Choose a left occurrence of two and a right occurrence of three.

There are two left choices times two right choices, giving four full subsets. If you stored only the sets {0,2,4} and {0,3,6}, you would report one instead. This is the key difference from the existence task.

Write the right list as 0,3,3,6. lower_bound(3) gives index one and upper_bound(3) gives index three. The difference is two. Repeating the left lookup for its two occurrences of two yields two plus two, equalling four.

### The precise version

Generate the half sums by doubling as in [[SRC-09.01]]. Do not erase duplicates. Sort the right vector. For every x from the left list, compute need=target-x, find lower_bound and upper_bound of need, and add their iterator difference. The standard equal_range returns both boundaries.

{{code: SRC-09/meet.hpp region=count}}

For an interval of allowed totals, use lower_bound(L-x) and upper_bound(R-x). The first excludes values below the lower boundary, and the second excludes values above the upper boundary. Their difference counts values in the required closed interval.

{{code: SRC-09/meet.hpp region=interval}}

The interval function assumes L<=R. It also assumes all sums and subtractions fit I64. If the input gives a reversed interval, decide the specified behaviour before calling the function. Usually there are no valid sums. Do not compute an iterator difference that could become negative and cast it to an unsigned count.

If target zero is permitted, the empty subset contributes one. Some problems explicitly ask for nonempty subsets. In that case subtract exactly one when the target condition includes zero, after counting all subsets. Do not subtract one for each half empty choice. Only the combination of both empty half subsets represents the full empty subset.

### Why it works

Every full subset has a unique left part and right part. Its total is their sum. Consider one particular left subset of sum x. The valid right subsets are exactly those whose sum equals target-x. The right vector stores one entry for each possible right subset, by the sum-generation invariant. Even if their sums are the same, their entries are distinct and each corresponds to a distinct subset.

After sorting, equal values form a contiguous block. lower_bound returns the first position whose value is at least the desired sum. upper_bound returns the first position whose value is strictly greater. Every position between them has exactly the desired value, and no matching position lies outside. Therefore the distance between the iterators equals the number of compatible right subsets.

Sum this number over every entry of the left vector. For every matching full subset, its unique left part is processed once and its unique right part belongs to the matching block. Hence that full subset is counted once. A full subset cannot be represented by another pair of left and right index subsets because the halves are disjoint.

The interval proof uses the same bijection. A full subset with left sum x satisfies L <= x+y <= R exactly when L-x <= y <= R-x. Sorting places all right values in that closed range in a contiguous region. lower_bound and upper_bound mark its endpoints. Thus the counted region contains exactly the compatible right subsets for that left choice.

You could group repeated left and right sums into pairs of (value,count). For a left group of frequency c and matching right group of frequency d, add c*d. This is equivalent to processing each left occurrence individually and adding d each time. It can be faster when many different subsets share sums. In the worst case all sums differ, so grouping may provide no asymptotic improvement.

### What it costs

For balanced halves, each sum list has about 2^(n/2) entries. Generation costs linear time in the list lengths. Sorting one list and binary searching both bounds for each entry costs O(n 2^ceil(n/2)) time. Space is O(2^ceil(n/2)).

The answer can be as large as 2^n. If every item has value zero and the target is zero, every subset matches. For n=40 the answer is 1,099,511,627,776, which fits signed 64 bits but not 32 bits. Using an unsigned 64-bit count makes the nonnegative nature of the answer explicit. For larger n, even if you can exploit special structure to count without enumerating, you may need wider arithmetic or modular arithmetic. Ensure that a multiplication of group frequencies is performed in a type large enough before addition.

For exact matches, a sorted two-pointer join provides an alternative. Sort both lists. Start a pointer at the smallest left sum and the largest right sum. If their sum is too small, increase the left pointer; if too large, decrease the right pointer. At equality, count the lengths of the equal-value runs on both sides, add their product and skip both runs. After sorting, this join takes linear time in the two lengths. It needs careful implementation of group boundaries but performs fewer independent binary searches.

### Example problem E1: Counting signed balances

Array A contains 0,0,-2,2. Count subsets with total zero. Split into first two zero items and the last two nonzero items. The left list is 0,0,0,0, representing four choices. The right list is -2,0,0,2. There are two right choices of sum zero: empty, and choosing both -2 and 2.

Each left entry matches those two entries. The result is 4*2=8. If the problem asks for nonempty subsets, subtract one, giving seven. The zeros each double the number of choices without changing the sum. Removing duplicate half sums would give the wrong answer by a large factor.

You can verify the result without enumerating all sixteen subsets individually. Either take both of the nonzero items or take neither, and choose any subset of the two zeros. Two ways times four ways gives eight. This provides an independent combinatorial check of the multiplicity logic.

### Example problem E2: Count totals in a permitted window

A list contains 1,2,4,8, and allowed totals are from five through nine. Split into left 1,2 and right 4,8.

Left sums are 0,1,2,3. Sorted right sums are 0,4,8,12.
- x=0 needs right values from 5 through 9. Only 8 matches.
- x=1 needs values from 4 through 8. Both 4 and 8 match.
- x=2 needs values from 3 through 7. Only 4 matches.
- x=3 needs values from 2 through 6. Only 4 matches.

Total five. As an independent check, powers of two represent each integer sum from 0 through 15 uniquely, so the five integers 5,6,7,8,9 each correspond to one subset.

Now change the allowed interval to [4,8]. For x=0, both endpoints are valid right sums and must be counted. Using lower_bound for the upper endpoint would exclude 8. That would implement a half-open interval instead of the specified closed one. Use upper_bound for the upper endpoint.

### Example problem E3: Exactly k selections

An event needs exactly four donors from a list, and their sum must equal the target. A numeric sum alone cannot enforce the count of chosen items. Include the size of each half subset in its summary. Put right-half sums into vectors grouped by subset size. For a left subset with size c, look only in the right vector for size k-c, provided this is a valid size.

The same bijection of full subsets proves correctness. Any valid subset decomposes into halves with counts adding to k. Any matching sum pair of the required counts produces a valid full subset. The generation still enumerates up to 2^(n/2) subsets per side, but grouping may reduce the number of candidate right sums searched per left entry.

You can extend the summary to other compatible features, such as total volume or an indicator of whether a restricted item was selected. However, every new dimension may make the join more expensive. If compatibility cannot be checked efficiently from a compact summary, splitting alone does not provide a good algorithm.

### Where the picture breaks

Ledger rows correspond to distinct subsets, even when their numeric values match. A set of totals is enough for existence but destroys the row multiplicity needed for counting. Other constraints may require additional columns of information, such as the number of selected elements.

### Mistakes and misconceptions

> [!watch] Removing equal sums
> For 2, 2, 3, 3 and the target 5 there are four choices: each 2 with each 3. If each sum is kept only once, you count one. Every entry stands for its own choice of indices. Keep the repeats.

> [!watch] Finding one match instead of all
> `lower_bound` shows the first 3 in the right list. If you add 1 for "found", the second 3 is lost. Count the whole block: `upper_bound - lower_bound`.

> [!watch] `lower_bound` at the upper end
> "Sum from 4 to 6": in the list 4, 6, 6, 8, `lower_bound(6)` points **to** the first 6, and both sixes are missing. For the upper end use `upper_bound(6)`, for the lower one `lower_bound(4)`.

> [!watch] Subtracting the empty choice twice
> For non-empty subsets with the sum 0 you must subtract 1, for "nothing on both sides". Left empty and right not empty is an ordinary choice. If you leave the 0 out of both lists, these are missing as well.

> [!watch] Counting values instead of places
> In `2 2 3` the 5 can be reached with the first or the second 2. Those are two subsets. If you count different **values**, you get one. The statement usually means places; look at a sample with equal numbers.

> [!watch] Forgetting that the count can be huge
> Forty zeros and the target 0: all `2^40` subsets fit, about 10^12. An `int` overflows, although all numbers are 0. Use `long long` for the count.

> [!watch] Forgetting a further condition
> "Exactly 3 numbers with the sum 10": your count also contains sets with 2 or 4 numbers. Sort the sums of the right half into lists by **number of items**. A left sum with `j` items then looks in the list for `3 − j`.

### Check yourself

How many subsets of four zeros reach zero?

<details class="answer">
<summary>Each item may be included independently</summary>

16, all `2^4` subsets, the empty one included.

</details>

What is equal_range's iterator difference?

<details class="answer">
<summary>The matching run</summary>

The number of entries equal to the target. In a sorted list they stand side by side, from the first position to just before the second.

</details>

If target range is [L,R], what right range is needed for left x?

<details class="answer">
<summary>Move x across</summary>

From `L − x` to `R − x`. Subtract the left sum on all sides of `L ≤ x + y ≤ R`.

</details>

What should be subtracted for a nonempty zero-sum query?

<details class="answer">
<summary>One special subset</summary>

1, for the choice that takes nothing in both halves. It also has the sum 0, but it is not a non-empty subset.

</details>

How do two groups of frequencies c and d contribute at equality?

<details class="answer">
<summary>Independent choices</summary>

`c · d`, since each of the `c` left choices goes with each of the `d` right ones.

</details>

Why is the pair decomposition unique?

<details class="answer">
<summary>Fixed disjoint halves</summary>

Each original index belongs to exactly one half.

</details>

### Change one thing

For values 2,2,3,3, change target from five to four. The only matching full subset chooses both twos and neither three. The count is one.

### Variants and extensions

When half sums have a narrow range, arrays of frequencies can replace sorting. For a different task where choices are considered indistinguishable by value rather than by index, the generation itself must avoid duplicate objects. Reconcile the combinatorial meaning of a choice with the counting contract.

### Verified program outputs

Here is what the finished program printed on some small cases. The input column shows the values in the order the program reads them.

{{trace: SRC-09/02.trace.md}}

### Quick recap

Keep multiplicities when counting. A full subset decomposes into one left and one right subset; use equal_range for exact targets and lower/upper bounds for closed target intervals.
