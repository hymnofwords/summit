---
id: SRT-01.03
title: "Merge sort"
level: L2
hard: false
prereqs: [SRT-01.02]
cues: ["merge sort", "merge two sorted lists", "divide and conquer", "n log n", "recursion on halves", "count inversions", "stable sort", "extra memory", "std::merge", "std::inplace_merge", "merging sorted runs", "log n levels"]
---

### Split, sort the halves, join

Bubble sort and insertion sort are limited by the same thing: they move values a little at a time. To do better, a sort has to **move values over long distances** and fix many wrong pairs with one action.

Merge sort does this with a lovely idea. Cut the array in half. Sort each half (the same way, by cutting it in half again). Then **merge** the two sorted halves into one sorted array. Merging is cheap: two sorted lists can be joined in one pass, because the smaller of the two front values is always the next value of the result. That cheap step is where the speed comes from.

Merge sort runs in time proportional to `n log n`, whatever the input. It is stable. It also leads directly to a famous method for counting inversions in `n log n`, which you will meet again in practice problems. And it is the first example in this article of a recursive algorithm that is fast *because* it is recursive: the halving gives only `log n` levels, and each level does a linear amount of work.

> [!picture]
> **Everyday picture: two sorted queues merging into one.** Two lines of people stand at a doorway, each line already sorted by height, shortest first. A guard lets one person through at a time. The guard looks at the two people at the front, and lets the shorter one through. Then looks at the new fronts and again lets the shorter one through. In the end everybody has passed, in order of height, and nobody had to be compared with anyone but the two people at the front.
>
> | At the doorway | In the merge |
> |---|---|
> | the two lines, each sorted | the two halves `a[lo..mid)` and `a[mid..hi)`, each sorted |
> | the two people at the front | the two values under the "fingers" `i` and `j` |
> | the guard picks the shorter one | the comparison `a[j] < a[i]` |
> | people who have passed | the output vector `scratch` |
> | if the heights are equal, the left line goes first | the rule that keeps the sort stable |
> | one line empties first | copy the rest of the other line |

![Two sorted runs, 2 5 8 and 1 3 9, with the front of each marked. Below them the output line holds 1 2 3 and three empty cells.](img/zip.svg)

### The idea in plain words

Merge sort has three steps for a range of the array.

1. **Stop** when the range has zero or one value. It is already sorted.
2. **Divide**: find the middle, and sort the left half and the right half by the same method (two recursive calls).
3. **Merge**: join the two sorted halves into one sorted range.

The merge works with two "fingers", one at the front of each half. Compare the two front values and copy the smaller to the output, then move that finger on. When one half runs out, copy what is left of the other half. Each value is copied once, so merging a range of `m` values costs about `m` steps.

Now count the levels. Each division halves the size: `n`, `n/2`, `n/4`, and so on down to 1. That takes about `log₂ n` levels. At every level, all the merges together touch each value once, which is about `n` steps. So the total is about `n × log₂ n` steps. For `n = 10⁶` that is about 20 million steps instead of the 500 billion of bubble sort.

### The precise version

{{code: SRT-01/merge.cpp region=merge}}

The function `mergeRuns` does the joining. The two runs are `a[lo..mid)` and `a[mid..hi)` (the left end is included, the right end is not, which is the usual convention in C++ and avoids many off-by-one errors). The output goes into `scratch` first, and then it is copied back, because writing straight into `a` would overwrite values that have not been merged yet.

The test is `a[j] < a[i]`: a value from the right run goes first **only if it is strictly smaller**. When they are equal, the left one goes first. So equal values keep the order they had in the input, which is the definition of a stable sort.

`mergeSort` is the recursion: it returns for ranges of fewer than two values, otherwise it sorts both halves and merges them. The recursion is only `log n` deep, so the stack is safe ([[LNG-16.05]]).

Here is the splitting of the row `6 2 8 1 7 3 5 4`, and the number of comparisons:

{{trace: SRT-01/merge.trace.md}}

The first part of the trace is the tree of ranges. The whole row splits into `6 2 8 1` and `7 3 5 4`. Each splits again, and so on down to single values. The merging then happens from the bottom up: `6` and `2` merge to `2 6`, `8` and `1` to `1 8`, and these two merge to `1 2 6 8`. The other half becomes `3 4 5 7`. The last merge makes `1 2 3 4 5 6 7 8`. The whole sort took 17 comparisons.

The table in the trace checks the claim `n log n`. For `n = 1024` the program counted 8,951 comparisons against `n log₂ n = 10,240`. For `n = 100,000` it counted about 1.54 million against 1.66 million. So the cost is a little **below** `n log₂ n`, and it grows at the same rate.

### Example 1 · Merging two sorted lists on their own

The merge step is useful by itself. Whenever you have **two sorted lists** and want one sorted list, merge them in a single pass of `n + m` steps instead of sorting from scratch at `(n + m) log (n + m)`. For example, the sorted lists of arrival times from two doors; or the old sorted list and a small sorted batch of new values.

The C++ library has it: `std::merge(a.begin(), a.end(), b.begin(), b.end(), out.begin())` writes the merged result into `out`. If the two sorted runs sit side by side in one vector, `std::inplace_merge(v.begin(), middle, v.end())` merges them in place (it may use a temporary buffer). Both are stable and both take linear time. You can also use the same two-finger idea to answer questions about two sorted lists without building the merged list: count the pairs `(x, y)` with `x < y`, find the common values, or decide whether one list is inside the other.

### Example 2 · Counting inversions in n log n

Section [[SRT-01.01]] said that the number of inversions is a measure of how unsorted an array is, and that counting them with two loops costs `n²`. Merge sort counts them in `n log n`, with one small change in the merge.

Suppose both halves are already sorted, and we count the inversions that cross the middle: pairs where the left member is in the left half and the right member is in the right half. During the merge, when the value from the right run is taken **before** the remaining left values, it is smaller than every one of those values, because the left run is sorted. If `i` is the left finger, then `mid − i` values are left in the left run, so this right value forms `mid − i` inversions with them. Add that to a counter at that moment.

{{code: SRT-01/merge.cpp region=merge-inversions}}

The function returns the inversions inside the left half, plus those inside the right half, plus the crossing ones counted during the merge. Every inversion is crossing at exactly one level of the recursion (the level where its two values first land in different halves), so none is missed or counted twice.

For the row `4 7 1 9 3 5 2` the function returns 12, the same number that bubble sort made in swaps. The program checks the function against the double loop on 500 random arrays with repeated values. Note the strict `<` in the test: equal values must **not** count as inversions, and the left value goes first when they are equal.

The count can be as large as `n(n − 1)/2`, which for `n = 2·10⁵` is about `2·10¹⁰`, so the counter must be `long long`.

### Example 3 · Reading the cost off the recursion

The recursion tree explains the cost, and you can use the same argument for other divide-and-conquer methods ([[CPX-02]]). Let `T(n)` be the time for `n` values. Sorting two halves costs `2·T(n/2)`, and the merge costs about `n`. So `T(n) = 2·T(n/2) + n`.

Unroll it: the top level costs `n`. The two calls below cost `n/2 + n/2 = n` together. The four below cost `4 · n/4 = n`. Every level costs `n`, and there are `log₂ n` levels, so `T(n) ≈ n log₂ n`.

Two practical points come from the picture. First, the cost does not depend on the order of the input: the splitting is by position, not by value, so a sorted array, a reversed array and a random array all take about the same number of steps. This is **predictable** performance, in contrast to quick sort ([[SRT-01.04]]). Second, the extra memory is a scratch array of the same size as the input. That is the price of the method: `n` extra values. A bad habit is to allocate a new scratch vector inside each merge; allocate it once, as the code does.

> [!why]
> **Why merging is linear and why sorted halves make it so.** To build the output, you need only the smallest remaining value at each step. In a sorted run, the smallest remaining value is always at the front, so you only compare two fronts. If the runs were not sorted, you would have to scan to find the smallest, which costs a whole pass per value. Sorting each half first is what makes the join cheap, and that is the whole trick: the recursion buys sorted halves, and the sorted halves buy a one-pass merge.

### What it costs

Merge sort does about `n log₂ n` comparisons in every case, uses `n` extra memory, and is stable. The recursion depth is `log₂ n`.

| n | comparisons (about) | memory |
|---:|---:|---|
| 1,000 | 8,700 | scratch of 1,000 |
| 100,000 | 1.5 million | scratch of 100,000 |
| 1,000,000 | 19 million | scratch of 1,000,000 |

For one second at `10⁸` steps, `n` can be a few million ([[CPX-01.03]]).

### Where the picture breaks

The doorway is a good picture of the merge. It differs from the array in four ways:

- **Queues hold whole people.** An array stores copies of values, so a merge copies each value into `scratch` and then back.
- **The guard looks at faces.** The program compares values by the test `a[j] < a[i]`. For a struct, the test comes from your comparator ([[LNG-15.03]]).
- **People wait in two lines at the start.** In merge sort, the two sorted lines are made by sorting. The picture shows the merge and hides the recursion.
- **A queue empties.** When one run is empty, the code must copy the other run's remainder. Forgetting those two final loops is a classic bug.

### Common mistakes

> [!watch]
> **Forgetting to copy the leftover run.** Symptom: some values vanish or the tail is garbage. Cause: only the main loop was written. Fix: after it, copy what is left of the left run, and of the right run.

> [!watch]
> **Using** `<=` **in the merge test.** Symptom: sorting works, but equal values change order. Cause: taking from the right run when the values are equal. Fix: take from the right only if `a[j] < a[i]`.

> [!watch]
> **Merging into** `a` **directly.** Symptom: a wrong result, with some values repeated. Cause: the output overwrites values of the runs that have not been merged. Fix: merge into `scratch`, then copy back.

> [!watch]
> **A mid that makes an empty half.** Symptom: infinite recursion. Cause: a range of one value is not stopped, and `mid` equals `lo`. Fix: return when `hi − lo < 2`.

> [!watch]
> **An** `int` **inversion counter.** Symptom: right for small inputs, negative or random for large ones. Cause: 200,000 falling values have 19,999,900,000 inversions, and an `int` ends at 2,147,483,647. Fix: use `long long` for the counter **and** for the return value of the function.

> [!watch]
> **Allocating** `scratch` **in every call.** Symptom: slow code with a lot of memory traffic. Cause: a new vector in each merge. Fix: make one `scratch` of size `n` and pass it down.

> [!watch]
> **Mixing two ways to write ranges.** Symptom: one value in the middle is never sorted. Cause: the halves are `[lo, mid)` and `[mid + 1, hi)`, so `a[mid]` belongs to neither. Fix: with an open end, the second half begins exactly at `mid`. Write `[lo, hi)` above the function and keep to it.

### Check yourself

**A tie across the split** Two sorted halves contain (2, Ada), (4, Jo) and (2, Bo), (3, Kim). Sort by number only. Which 2 should come first if the merge must preserve the original order?

<details class="answer">
<summary>Show the reasoning</summary>

Ada came from the left half and appeared earlier in the input. Take Bo only if the right key is strictly smaller. On equality take Ada. Looking only at the output numbers 2, 2, 3, 4 cannot reveal an unstable merge. Keep the names in your test.

</details>

1. **Q1:** How many levels does merge sort's recursion have for `n = 1024`?

<details class="answer">
<summary>Show answer</summary>

About ten (`log₂ 1024 = 10`), plus the level of single values at the bottom.

</details>

2. **Q2:** Merge `1 4 6` and `2 3 9`. In which order do the values leave?

<details class="answer">
<summary>Show answer</summary>

`1, 2, 3, 4, 6, 9`. Fronts: `1/2` take 1; `4/2` take 2; `4/3` take 3; `4/9` take 4; `6/9` take 6; the left run is empty, so copy 9.

</details>

3. **Q3:** In the inversion count, why does a right value add `mid − i` and not 1?

<details class="answer">
<summary>Show answer</summary>

The left run is sorted, so the right value is smaller than the front left value and every left value after it. That is all `mid − i` values left in the left run.

</details>

4. **Q4:** Why does merge sort take the same time for sorted and for shuffled input?

<details class="answer">
<summary>Show answer</summary>

It splits by position and merges every level in full, whatever the values are, so every input has about `n log n` comparisons.

</details>

5. **Q5:** What is the price of merge sort compared with insertion sort?

<details class="answer">
<summary>Show answer</summary>

An extra array of `n` values, and a bit more overhead per step. In return the time is `n log n` instead of `n²`.

</details>

### Variants and extensions

- **Bottom-up merge sort.** Merge runs of length 1, then 2, then 4, with no recursion.
- **Natural merge sort.** Start with the runs that already exist in the input, and merge those.
- **External sorting.** For data too big for memory, sort pieces, then merge the sorted pieces from disk. Merging is the key step.
- **Merging** `k` **lists.** Use a priority queue with the front value of each list ([[LNG-17.06]]).
- **Counting other crossing pairs.** The same merge pattern counts pairs with other relations, for example pairs with `a[i] > 2·a[j]` (the merge pass needs a second loop for the count).
- **Parallel sorting.** The two recursive calls are independent, so they can run at the same time.

### What to practise next

- **Drill 1:** merge two sorted lists of five values by hand, writing the fronts at each step.
- **Drill 2:** write `mergeSort` and check it against `std::sort` on 1,000 random arrays with repeated values. Add a stability test using pairs.
- **Drill 3:** count inversions with `sortAndCount`, and check against the double loop on random arrays of 50 values.

### Quick recap

- Merge sort splits the range, sorts both halves, and merges them in one pass.
- Merging two sorted runs costs the total length: take the smaller front each time.
- There are `log₂ n` levels and each costs about `n`, so the sort costs `n log₂ n` in every case.
- Take from the right run only when strictly smaller, and the sort is stable.
- During the merge, a right value taken early adds `mid − i` inversions: the count costs `n log n`.
- It needs a scratch array of `n` values. Allocate it once.
