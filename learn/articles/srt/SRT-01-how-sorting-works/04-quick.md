---
id: SRT-01.04
title: "Quick sort and quickselect"
level: L2
hard: false
prereqs: [SRT-01.03]
cues: ["quick sort", "partition", "pivot", "random pivot", "worst case n squared", "expected n log n", "quickselect", "k-th smallest", "median without sorting", "in place sort", "not stable", "recursion depth", "sorted input", "nth_element"]
---

### Split by a value, not by a position

Merge sort ([[SRT-01.03]]) splits the array by **position**: the left half and the right half. The halves are sorted, then joined. That costs a scratch array and a merge step.

Quick sort splits by **value**. Pick one value, the **pivot**. Rearrange the array so that everything smaller than the pivot is on its left, and everything larger is on its right. Now the pivot is in its **final place**, and the two sides can be sorted independently. When they are sorted, the whole array is sorted, with nothing to merge.

The partition works inside the array. If the pivot repeatedly leaves one side empty, the sort slows to quadratic time. We will see when randomising the pivot helps. We can also use the same partition to find the **k-th smallest value** without sorting both sides. That is *quickselect*.

> [!picture]
> **Everyday picture: splitting a crowd by a height mark.** A teacher stands the class in a line and holds up one pupil as a marker. "Everyone shorter than this pupil, move to the left of the marker. Everyone taller, to the right." After this one sweep, the marker pupil stands exactly where they will stand in the finished line. The teacher then does the same for the left group and the right group separately. Nobody ever has to be compared across the marker again.
>
> | In the classroom | In the sort |
> |---|---|
> | the marker pupil | the **pivot** |
> | shorter on the left, taller on the right | the **partition** |
> | the marker's final place | the pivot's position in the sorted array |
> | doing it again for each group | the two recursive calls |
> | choosing a marker who is the shortest in the class | a bad pivot: one side is empty, the other holds everyone |
> | choosing a pupil at random | a **random pivot** |

![A row 5 2 1 3 6 8 7 9 after partitioning around the pivot 6. The four smaller values are marked on the left, the pivot is highlighted, and the three larger values are marked on the right.](img/pivot.svg)

### The idea in plain words

One step of quick sort is a **partition** of a range `a[lo..hi]`:

1. Choose the pivot. In the simplest version it is the last value `a[hi]`.
2. Walk through the other values from `lo` to `hi − 1`. Keep a boundary: everything before the boundary is smaller than the pivot. When you meet a value smaller than the pivot, swap it into the boundary position and move the boundary on.
3. At the end, swap the pivot into the boundary position. Now every value before it is smaller, and every value after it is not smaller.

The pivot is in its final place. Quick sort then calls itself on `a[lo..p−1]` and on `a[p+1..hi]`, where `p` is the pivot's position.

The speed depends on how even the split is. If each partition splits the range into two roughly equal parts, there are about `log₂ n` levels, each costing about `n`: that is `n log n`, as in merge sort. If the pivot is the smallest or the largest value every time, one side is empty and the other has `n − 1` values: the levels number `n`, each costing about `n`, and the total is `n²/2`. The **choice of the pivot** decides which.

### The precise version

{{code: SRT-01/quick.cpp region=partition}}

Look at the loop. `boundary` marks the start of the "not smaller" group, and the cells `a[lo..boundary−1]` hold values smaller than the pivot. Every time the walk finds a smaller value at `a[i]`, it swaps it with `a[boundary]` and moves `boundary` on. When the walk ends, the final swap puts the pivot between the groups.

Here is the partition of `5 9 2 7 1 8 3 6` around the last value, 6:

{{trace: SRT-01/quick.trace.md}}

Step through the first table. The value 5 is smaller than 6, so it is swapped with itself and the boundary moves to 1. The value 9 is not smaller. The value 2 is smaller, so it is swapped with `a[1]` (which holds 9): the row is `5 2 9 7 1 8 3 6`. The value 7 is not smaller. The value 1 is smaller: it is swapped with `a[2]` (the 9): `5 2 1 7 9 8 3 6`. And the value 3 is swapped with `a[3]`: `5 2 1 3 9 8 7 6`. At the end the boundary is 4, and the pivot is swapped into place: `5 2 1 3 6 8 7 9`. Every value before position 4 is smaller than 6, every value after is larger.

Now the whole sort:

{{code: SRT-01/quick.cpp region=quicksort}}

The parameter `randomPivot` shows the difference. With a random pivot, the code first swaps a randomly chosen value into the last place, and then partitions as before.

### Example 1 · Why the pivot rule matters

The second table in the trace sorts 3,000 values, counting comparisons. It tries two kinds of input and two pivot rules:

| input | pivot rule | comparisons |
|---|---|---:|
| shuffled | last value | 39,570 |
| shuffled | random value | 40,496 |
| already sorted | last value | 4,498,500 |
| already sorted | random value | 38,096 |

For `n = 3000`, `n log₂ n` is about 34,652. Both rules are close to this scale on the shuffled row. On the sorted row the last-pivot version makes `2999 + 2998 + … + 1 = 4,498,500` comparisons. The random version made 38,096 in this run.

Why did the sorted row cause trouble? The last value was always the largest. A random pivot breaks that link between position and rank for distinct values. Now try a row of five sevens. Whichever seven you pick, how many elements are strictly smaller? Zero. The code leaves four items on the same side again.

### Example 2 · Quickselect: the k-th smallest without sorting

Sometimes you need only *one* value of the sorted order: the smallest, the median, the 100th smallest. Sorting everything is more work than needed. After a partition, you know the pivot's final position `p`. Compare it with the position `k − 1` that you want:

- If `p = k − 1`, the pivot is the answer.
- If `p > k − 1`, the answer is in the left part: continue there.
- If `p < k − 1`, the answer is in the right part: continue there.

Only **one** side is searched each time, not both:

{{code: SRT-01/quick.cpp region=quickselect}}

With balanced splits the work looks like `n + n/2 + n/4 + …`, less than `2n`. Random splits vary. On distinct values, quickselect with random pivots takes linear time in expectation. Very uneven splits can still take quadratic time. On `8 3 5 1 9 2 7`, the program finds `1`, `3` and `9` for ranks 1, 3 and 7.

The standard library has the same method: `std::nth_element(first, nth, last)` puts the value that belongs at position `nth` in place, with smaller-or-equal values before and larger-or-equal values after. You can call it instead of writing quickselect. Section [[SRT-01.07]] shows it next to the other tools. Note that `k` here counts from 1 (the first smallest), while the position in the array counts from 0.

### Example 3 · What can still go wrong

Quick sort has three weak points that are good to know.

**Many equal values.** With the partition above, values equal to the pivot all go to the "not smaller" side. If every value is equal, one side is again empty each time, and the cost is `n²`, even with a random pivot. The cure is a three-way partition (smaller, equal, larger), which is the topic of [[SRT-01.08]].

**Recursion depth.** Repeatedly removing one pivot can leave `n` active calls. To bound the stack, recurse on the smaller side and handle the larger side with a loop. Each new recursive call then has at most half as many elements, so the stack uses `O(log n)` frames even when the sort is slow.

**Not stable.** The partition swaps values over long distances, so equal values can change their relative order. If a problem needs stability (sorting records by one key, keeping ties in input order), use merge sort or `std::stable_sort` ([[LNG-15.05]]).

> [!why]
> **Why random pivots help with distinct values.** Follow one item through the partitions. About half the possible pivots lie in the middle half of the ranks. Each such split leaves at most three quarters of the range to follow. It takes about two tries on average to get one such split, and `O(log n)` such splits to reach one item. Each item therefore takes part in `O(log n)` partitions on average. Adding over all items gives expected `O(n log n)` work.

### What it costs

| Case | Comparisons | Extra memory |
|---|---|---|
| random pivot, distinct values | expected `O(n log n)` | expected `O(log n)` depth, worst case `O(n)` |
| last pivot, increasing distinct values | `n(n − 1)/2` comparisons | `O(n)` depth |
| quickselect, random pivot and distinct values | expected `O(n)`, worst case `O(n²)` | `O(1)` working space plus the input copy |

The partition scans neighbouring cells and needs no scratch array. Quick sort still uses stack space and can take quadratic time even with random pivots. If many values tie, use a three-way partition ([[SRT-01.08]]) to finish the whole equal block in one pass.

### Where the picture breaks

The class and the marker pupil show the partition well. They differ from the program in four ways:

- **A teacher sees everyone.** The program meets values one by one and can only swap, so the partition is a careful sweep with a boundary.
- **A marker is chosen by sight.** The program chooses blindly: it knows nothing about the values in the range except by looking at them.
- **Pupils have different heights.** Equal values are the hard case. The partition has to decide on which side they go, and a plain two-way rule piles them on one side.
- **A class sorts itself in parallel.** The program does one sweep after another, so the order of the recursive calls and their depth matter.

### Common mistakes

> [!watch]
> **A fixed pivot on sorted input.** Symptom: *Time limit exceeded* on tests that are sorted or reversed. Cause: first or last value as the pivot. Fix: a random pivot, or the median of three values.

> [!watch]
> **Forgetting the final swap of the pivot.** Symptom: the pivot stays at the end and the sides are not separated. Cause: the walk ends but the pivot is not moved. Fix: `swap(a[boundary], a[hi])` after the loop.

> [!watch]
> **Recursing on** `p` **instead of** `p ± 1`. Symptom: infinite recursion. Cause: the pivot is included in a side, so the range never shrinks. Fix: the sides are `lo..p − 1` and `p + 1..hi`.

> [!watch]
> **Mixing 1-based** `k` **and 0-based positions.** Symptom: quickselect returns the neighbour of the wanted value. Cause: comparing `p` with `k` instead of `k − 1`. Fix: write the position `k − 1` once, and use it everywhere.

> [!watch]
> **Expecting a stable result.** Symptom: records with equal keys come out in a different order. Cause: the swaps in a partition. Fix: use `stable_sort` when the order of ties matters.

> [!watch]
> **A bad generator.** Symptom: the random pivot gives the same bad splits every run. Cause: `rand() % n` without a good seed or with a tiny range. Fix: `mt19937` with a seed, and `rng() % size` ([[LNG-19.09]]).

> [!watch]
> **Many equal values.** Symptom: *Time limit exceeded* when all values are the same, even with a random pivot. Cause: with the test "smaller than the pivot", nothing goes to the left, and the range shrinks by only 1. For 200,000 values that is 2·10^10 steps. Fix: split into smaller, equal and larger ([[SRT-01.08]]).

### Check yourself

1. **Q1:** After one partition around a pivot, which value is in its final place?

<details class="answer">
<summary>Show answer</summary>

The pivot. Everything before it is smaller and everything after it is not smaller, so it is where it will be in the sorted array.

</details>

2. **Q2:** Why is quick sort with "last value as pivot" quadratic on a sorted array?

<details class="answer">
<summary>Show answer</summary>

The last value is the largest, so each partition leaves all the other values on one side. There are `n` levels, with sizes `n − 1`, `n − 2`, and so on, adding up to about `n²/2`.

</details>

3. **Q3:** How does quickselect differ from quick sort in the recursive step?

<details class="answer">
<summary>Show answer</summary>

After a partition, only the side containing rank `k` can matter. For example, if the pivot lands at rank 6 and we want rank 3, all values to its right can be ignored.

</details>

4. **Q4:** What does a random pivot guarantee?

<details class="answer">
<summary>Show answer</summary>

For distinct values, randomising the pivot gives expected `O(n log n)` sorting time regardless of the starting order. Individual runs can still split badly. Equal values need separate care because this partition sends all ties to one side.

</details>

5. **Q5:** Is quick sort stable? Give the reason.

<details class="answer">
<summary>Show answer</summary>

The version shown here is unstable. Label the equal records in `2a, 2b, 1`. With 1 as the last-element pivot, neither 2 moves during the scan. The final pivot swap produces `1, 2b, 2a`. The keys are sorted but the two records have reversed their relative order.

</details>

6. **Q6:** You look for the second smallest of 7 values. After the partition, the pivot stands at position 4, counted from 0. Where do you go on?

<details class="answer">
<summary>Answer</summary>

Only in the left part, positions 0 to 3. The second smallest value belongs at position 1, and everything from 4 on is too large.

</details>

### Variants and extensions

- **Median of three.** Choose the median of the first, middle and last value as the pivot. It beats the sorted-input case with no random numbers, though a hand-made input can still defeat it.
- **Hoare's partition.** Two walkers meet from both ends. It does fewer swaps than the version above.
- **Introsort.** Quick sort that switches to heap sort if the depth gets too large. This is what `std::sort` is in many libraries, so the worst case is `n log n`.
- **Median of medians.** A pivot rule that guarantees linear time for selection (a theory topic).
- **Smaller side first.** Recurse on the smaller side and loop on the larger: the depth is at most `log₂ n`.
- **Partial sorting.** `std::partial_sort` gives the `k` smallest values in order in `n log k` time.

### What to practise next

- **Drill 1:** partition `7 2 9 4 6 1 8` around its last value by hand, and write the row after each step.
- **Drill 2:** write quick sort with both pivot rules, and measure the comparisons on a sorted array of 2,000 values.
- **Drill 3:** write quickselect, and use it to find the median of 100,001 random values. Check against `sort`.

### Quick recap

- Quick sort partitions around a pivot: smaller on the left, the rest on the right, the pivot in its final place.
- Then it sorts the two sides the same way. There is no merge step and no extra array.
- Choosing the last value on sorted distinct input takes `n(n − 1)/2` comparisons. Random pivots give expected `O(n log n)` time for distinct values.
- Quickselect follows one side only. Use `std::nth_element` to put a chosen rank in place without sorting the whole range.
- Many equal values break the two-way partition: use a three-way split ([[SRT-01.08]]).
- Quick sort is in place and not stable. Use `stable_sort` when ties must keep their order.
