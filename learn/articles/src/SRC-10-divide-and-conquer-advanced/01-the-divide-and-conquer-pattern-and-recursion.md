---
id: SRC-10.01
title: "The divide-and-conquer pattern and recursion trees"
level: L7
hard: false
prereqs: [DP-08]
cues: ["divide and conquer", "recursion tree", "count inversions", "closest pair of points", "master theorem"]
---

> [!story] Two sorted piles
> A library is to find out how badly its shelf is out of order. The measure: how many pairs of books stand the wrong way round? With 100,000 books there are five billion pairs. Nobody compares them all.
>
> The librarian gives the left half of the shelf to one assistant and the right half to another. Each sorts their half and reports the number of wrong pairs in it. What is missing are the pairs with one book from each half. And now both halves are sorted. While the two piles are merged, these pairs can be counted almost for nothing.

### The picture: a tree of tasks

> [!picture] Split, wait, combine
> Each task is cut into two smaller ones. The real work is done on the way back up.
>
> | In the library | In the program |
> |---|---|
> | half of the shelf | the range `[lo, mid)` or `[mid, hi)` |
> | the reports of the assistants | the two recursive calls |
> | merging the sorted piles | the loop with `i` and `j` |
> | a book from the right pile goes first | it passes all books left in the left pile: `mid − i` pairs |
> | one book alone | the end of the recursion |

![Draw the tree and add up the work on each level](img/pattern.svg)

### The idea in plain words

**Divide and conquer** has three steps. Divide the input. Solve the parts by the same method. Combine the results. The question that decides everything is the third: **what can the two halves tell each other cheaply**, now that each is finished? Being sorted is a classic answer.

### A tiny example by hand

Merge the sorted halves [2, 4] and [1, 3]:

{{trace: SRC-10/inversions.trace.md}}

The 1 passes both left numbers: 2 pairs. The 3 passes only the 4. Together 3 inversions between the halves: (2,1), (4,1), (4,3).

> [!pause] Predict first
> How many inversions does `4 2 3 1` have in total?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Inside the halves: (4,2) and (3,1). Between them, after sorting to [2,4] and [1,3]: 3. Together 5.
>
> </details>

### The precise version

An **inversion** is a pair of positions `i < j` with `a[i] > a[j]`.

{{code: SRC-10/inversions.teach.cpp region=solve}}

The comparison `a[i] <= a[j]` lets equal values from the left go first. So equal values are never counted as an inversion.

### Why it works

**In one breath.** Each pair lies in the left half, in the right half, or across the middle, and each kind is counted exactly once.

**In more detail.** Sorting a half does not change which pairs lie **across** the middle, because all elements of the left half still stand left of all in the right half. When `a[j]` is taken from the right pile, all remaining left elements are larger, and all left elements taken earlier were smaller or equal. So `mid − i` is exactly the number of inversions with this `a[j]`.

**Check on the tiny example.** `2 + 1 = 3`. ✓

### What it costs: the recursion tree

Draw the tree of calls and write the work beside each node, without the work of the children. On each level of merge sort the ranges have the total length `n`. There are `log2 n` levels. So `O(n log n)`.

For `T(n) = a·T(n/b) + n^c` (`a` parts of size `n/b`), level `i` costs `n^c·(a/b^c)^i`. That is a geometric series:

| Comparison | What dominates | Result |
|---|---|---|
| `a < b^c` | the root | `n^c` |
| `a = b^c` | all levels equal | `n^c·log n` |
| `a > b^c` | the leaves | `n^(log_b a)` |

This is the **master theorem**. Examples: `2T(n/2) + n` gives `n log n`. `T(n/2) + n` gives `n`. `3T(n/2) + n` (Karatsuba) gives `n^1.585`.

**Unequal parts.** For `T(n) = Σ a_i·T(b_i·n) + g(n)` there is a general rule by Akra and Bazzi. Find `p` with `Σ a_i·b_i^p = 1`. Then `T(n)` grows like `n^p·(1 + ∫ from 1 to n of g(u)/u^(p+1) du)`. Example: `T(n) = 2T(n/4) + 3T(n/6) + n`. With `p = 1`: `2/4 + 3/6 = 1`. The integral of `1/u` is `ln n`. So `n log n`. The parts need not be exactly whole: rounding up or down changes nothing in the result.

> [!pause] Quick check
> An algorithm splits into parts of `n/3` and `2n/3` and needs `n` steps for combining. What is its running time?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `p = 1`, since `1/3 + 2/3 = 1`. So `O(n log n)`. In the tree: each level costs at most `n`, and there are at most `log_1.5 n` levels.
>
> </details>

### Example problem E1: the shelf

> **Problem.** Print the number of inversions of an array.
>
> Limits in the local tests: `n ≤ 40`.
>
> Example: `4 2 3 1` gives 5; equal values are no inversion.

**From first reading to a plan.** Count pairs with a condition on position **and** value. Halving takes care of the position: every left element stands before every right one. Only the value is left.

**Testing.** All pairs are compared. The arrays contain many equal values. For `n = 10^5` in falling order the result is `4,999,950,000`, which needs 64 bits.

{{code: SRC-10/inversions.contest.cpp region=snippet}}

### A second classic: the closest pair

Points in the plane are given. Which two are closest? Sort by `x`, halve, and solve both sides. Let `d` be the smaller of the two results. Only points in a **strip** of width `d` on both sides of the middle line can form a closer pair.

{{code: SRC-10/closest.teach.cpp region=solve}}

{{trace: SRC-10/closest.trace.md}}

In the strip, sorted by `y`, each point needs to be compared only with those less than `d` above or below it. On each side of the line, a square of side `d` holds at most 4 points with pairwise distance at least `d`. So there is only a constant number of comparisons per point. The merge by `y` is the information that both halves pass on. In total `O(n log n)`.

### A worked example: the best segment

Which connected segment of `3 −5 4 −1 2 −6 1` has the largest sum? Give each range four numbers: the total, the best sum from the left end, the best sum up to the right end, and the best sum anywhere.

| Range | total | from left | to right | best |
|---|:---:|:---:|:---:|:---:|
| `3 −5 4 −1` | 1 | 3 | 3 | 4 |
| `2 −6 1` | −3 | 2 | 1 | 2 |
| both | −2 | 3 | 1 | 5 |

The last row follows from the first two alone. Best anywhere: the better of 4 and 2, or "to right" plus "from left" across the middle, `3 + 2 = 5`. From the left end: 3, or the whole left total plus the right part, `1 + 2 = 3`. The segment is `4 −1 2`. With so small a summary, combining costs a constant, and `2T(n/2) + 1` gives `O(n)`.

### Finding the combining step

Ask these questions for a new problem about segments or pairs:

1. **Which objects cross the middle?** Only they are left to be handled.
2. **What must each half know about itself?** For "largest sum of a segment": the best sum, the best sum that touches the left end, the one that touches the right end, and the total. Such a small summary can be combined in `O(1)`, and then a segment tree works too ([[DS-08]]).
3. **Can the crossing objects be sorted by their largest element?** For "segments whose maximum has a property": fix on which side the maximum lies. The other side moves with a pointer.

**Split at a special place.** Instead of the middle, split at the position of the **maximum**. All segments through this place have the same maximum. The two parts can be very unequal. If the combining step costs only as much as the **smaller** part, the total is still `O(n log n)`: each element belongs to the smaller part at most `log2 n` times, because its range at least halves each time. If it costs as much as the whole range, the worst case is `O(n²)`.

### Where the picture breaks

> [!picture] Where the library differs
> The assistants work one after another, and their reports must be short.
>
> | The picture suggests | What is true |
> |---|---|
> | two assistants are twice as fast | the program has one; the gain comes from counting many pairs at once |
> | any halving helps | only if combining costs less than comparing all pairs |
> | smaller tasks are always cheaper | below about 30 elements, a simple loop is faster than the recursion |
> | the halves do not know each other | in some problems the left one must be finished first, see [[SRC-10.05]] |

### Mistakes and misconceptions

> [!watch] Splitting without a base case
> For `hi − lo = 1`, `mid = lo`, and the right half is the same range again. The recursion does not end. Test `hi − lo < 2`.

> [!watch] Counting with `<` in place of `<=`
> For `[2]` and `[2]`, the right element would go first and be counted as an inversion.

> [!watch] `total += i − lo`
> For `2 1` you get 0 instead of 1, and for `1 2` you get 1 instead of 0. `i − lo` counts the left elements that are already taken, and these are **not** larger. The larger ones are still waiting: `mid − i`. For `2 4 1 3` both versions give 3, so this sample does not find the mistake.

> [!watch] `int` for the result
> For 10^5 elements in falling order there are 4,999,950,000 inversions. An `int` shows 704,982,704, which looks quite normal. The elements themselves are small, so nobody thinks of an overflow. Use `long long` for the total and for the return value.

> [!watch] Sorting again in each step
> `sort` in place of merging makes `O(n log² n)`. This is often acceptable, but not for `n = 10^6`.

> [!watch] Using the master theorem for the wrong form
> `T(n) = T(n − 1) + n` is not a division: it gives `n²`. And `2T(n/2) + n log n` gives `n log² n`, between two cases of the table.

> [!watch] Splitting at the maximum and looping over the longer side
> For a sorted array the maximum is always at the end. One part is empty, the other has `n − 1` elements. If you loop over the longer one, that makes `n²/2` steps.

### Check yourself

**1. Compute by hand.** The running time of `T(n) = 4T(n/2) + n`.

<details class="answer">
<summary>Answer</summary>

`a = 4 > b^c = 2`: the leaves dominate, `n^2`.

</details>

**2. Predict.** How many inversions does an array with `n` different elements have at most, and when?

<details class="answer">
<summary>Answer</summary>

`n(n − 1)/2`, when it is sorted in falling order. Then every pair is in the wrong order, and this is the number of pairs.

</details>

**3. Compute by hand.** `T(n) = T(n/2) + T(n/4) + n`.

<details class="answer">
<summary>Answer</summary>

`Σ b_i = 3/4 < 1`, so the root dominates: the levels cost `n, (3/4)n, (9/16)n, …`, together at most `4n`. So `O(n)`.

</details>

**4. True or false.** Sorting the halves destroys the information about inversions across the middle.

<details class="answer">
<summary>Answer</summary>

False. These pairs depend only on which half an element is in, and on its value.

</details>

**5. Find the bug.** For the closest pair, a program compares each point in the strip with **all** others in the strip.

<details class="answer">
<summary>Answer</summary>

If all points lie on one vertical line, the strip contains everything, and it takes `n²` steps. Stop as soon as the difference in `y` reaches `d`.

</details>

**6. What changes if.** you count pairs with `a[i] > 2·a[j]`?

<details class="answer">
<summary>Answer</summary>

Count before merging with a separate pair of pointers, then merge as usual. The condition for counting and the one for sorting are different now.

</details>

**7. Explain it back.** Why does the smaller half give `log n` and the larger one not?

<details class="answer">
<summary>Answer</summary>

An element that is handled as part of the smaller side ends up in a range at most half as large. That can happen only `log2 n` times. As part of the larger side, its range may shrink by one element only.

</details>

### Change one thing

You want for **each** element the number of smaller elements to its right. Predict the change.

Keep the original positions with the values. When a left element is taken during merging, all right elements already taken are smaller: add `j − mid` to its counter.

### Quick recap

- Divide, solve, combine; look only at what crosses the middle.
- Ask what each half can hand up: sorted order, a small summary, a pointer.
- Costs: compare `a` with `b^c`, or draw the tree; Akra–Bazzi for unequal parts.
- With very unequal parts, spend time only on the smaller one.
- A small summary per half also gives you a segment tree.
- Closest pair: the strip needs only a constant number of comparisons per point.
