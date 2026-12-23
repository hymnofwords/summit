---
id: SRT-01.08
title: "Partitioning and the Dutch flag"
level: L2
hard: false
prereqs: [SRT-01.07]
cues: ["partitioning", "dutch national flag", "three way partition", "sort 0 1 2", "move zeros to the end", "std::partition", "stable_partition", "three way quick sort", "many equal values", "one pass in place", "invariant with pointers", "split by a test", "three pointers low mid high"]
---

### Splitting into groups in one pass

Quick sort ([[SRT-01.04]]) is built on one operation: **partition**, which rearranges an array so that a group of values comes before another group. That operation is useful on its own, far beyond sorting. *Move all the zeros to the end. Put all the even numbers before the odd ones. Separate the negative values from the positive ones. Sort a list that contains only the values 0, 1 and 2.*

In all of these, you do not need a full sort. You need the values **split into a few groups**, and a partition does that in a single pass, in place, in about `n` steps. This section shows the two-group split (which you have seen), the **three-group split** known as the *Dutch national flag* problem (three colours: red, white and blue), and how a three-way split repairs quick sort when many values are equal.

> [!picture]
> **Everyday picture: sorting laundry into three baskets.** You stand in front of a pile of clothes with three baskets in a row: whites, colours, darks. You pick up one item from the pile and decide where it goes. Whites go to the front of the first basket, darks to the back of the last, and colours stay in the middle. You hold three markers that show where each section ends, and the unsorted pile shrinks between the markers until it is gone.
>
> | At the baskets | In the algorithm |
> |---|---|
> | the three baskets in a row | the three groups `0`, `1`, `2` along the array |
> | the item in your hand | the value `a[mid]` |
> | the marker after the whites | the pointer `low` (everything before it is 0) |
> | the marker at the start of the unsorted pile | the pointer `mid` |
> | the marker before the darks | the pointer `high` (everything after it is 2) |
> | the pile shrinking | the unknown zone `a[mid..high]` getting smaller |

![A row of nine values with a bar above showing four zones: zeros, ones, an unknown zone of three cells, and twos. Arrows below mark the pointers low, mid and high at the boundaries.](img/flag.svg)

### The idea in plain words

**Two groups.** Keep one boundary. Everything before it passes the test (say, "is even"). Walk through the array. When a value passes the test, swap it to the boundary and move the boundary on. This is the partition of quick sort. The library function is `std::partition` (fast, not stable), and `std::stable_partition` keeps the order inside each group (it may use extra memory).

**Three groups.** Keep **three pointers**. The array is split into four zones by an invariant that must hold at every step:

- `a[0 .. low)` holds only 0s
- `a[low .. mid)` holds only 1s
- `a[mid .. high]` is **not yet looked at**
- `a(high ..]` holds only 2s

Look at `a[mid]`. If it is `0`, swap it with `a[low]` and advance both `low` and `mid` (the swapped value that came to `mid` is a 1, since that cell was in the ones zone, so `mid` can move on). If it is `1`, it is already in the right zone: advance `mid`. If it is `2`, swap it with `a[high]` and move `high` one place left. Do **not** advance `mid` in this last case, because the value that arrived from the right end has not been looked at.

When `mid` passes `high`, the unknown zone is empty, and the array is sorted.

### The precise version

{{code: SRT-01/dutch.cpp region=dutch-flag}}

Here is the algorithm on the row `2 0 1 2 1 0 0 2 1`, with the three pointers and the value under `mid` at each step:

{{trace: SRT-01/dutch.trace.md}}

Follow the first rows. In step 1, `a[mid] = 2`, so it is swapped with the last cell: `high` moves to 7 and the row becomes `1 0 1 2 1 0 0 2 2`. In step 2, `mid` is still 0 and the value now there is 1, so `mid` advances to 1. In step 3, the value is 0: it is swapped with `a[low]`, which holds a 1, so the 0 goes to the front, the 1 lands at `mid`, and both `low` and `mid` advance. In step 4, the value is 1 and `mid` advances. And so on. The final row is `0 0 0 1 1 1 2 2 2`. The whole sort took nine steps for nine values, and every value was touched about once.

The program checks `dutchFlag` against `std::sort` on 500 random rows of 0s, 1s and 2s.

### Example 1 · Two groups: a test, not a value

Many tasks are a two-group split. Move the even numbers to the front and keep their order:

{{code: SRT-01/dutch.cpp region=partition-by-test}}

`stable_partition` returns an iterator to the first element of the second group, so `firstOdd - a.begin()` is the size of the first group. For `5 2 8 3 6 1 4 7` the result is `2 8 6 4 5 3 1 7`: evens in original order, then odds in original order, and four evens. The program asserts this.

Use `std::partition` when the order inside the groups does not matter (it does not need extra memory). Use `std::stable_partition` when it does. Another common form is to move a single value out of the way, such as zeros: `stable_partition` with the test `x != 0` moves the non-zeros to the front in order, and the zeros fill the end. The practice problem at the end of this article asks for a three-group version with a range test, and the hint explains how to do it with plain loops.

### Example 2 · Three groups by a range

The same three-pointer method splits by *any* three-way classification: values below `L`, between `L` and `H`, above `H`. You first map each value to 0, 1 or 2 with the range test, and the swap logic is the same. The invariant is also the same. A common variant fixes one **pivot value**: smaller than the pivot, equal to the pivot, larger than the pivot. This is the split quick sort needs when there are many equal values.

Note one important difference from the stable version: the Dutch flag algorithm **moves values over long distances** by swapping with `high`, so it is **not stable**. If a task needs the three groups to keep their internal order, use `stable_partition` twice, or collect the groups in three vectors and join them.

### Example 3 · Repairing quick sort for equal values

In [[SRT-01.04]], the two-way partition sends all values equal to the pivot to the "not smaller" side. If every value is equal, each partition peels off one value only, and the cost is `n²/2`. A three-way split fixes it: after one pass, the values equal to the pivot form a block in the middle, and that block is **finished**, so only the smaller and larger sides need further sorting.

{{code: SRT-01/dutch.cpp region=three-way-quicksort}}

The loop is the Dutch flag with the pivot value in place of 1: `<` pivot to the left (like 0), `>` pivot to the right (like 2), equal stays in the middle. After the pass, `a[low..high]` are all equal to the pivot, and the recursion continues on `lo..low−1` and `high+1..hi`.

The trace counts **loop iterations** across all partitions of 4,000 values. Each iteration examines one item. The three-way loop can test both `<` and `>` in that iteration, so the counter measures visits to items.

| n = 4000 | two-way visits | three-way visits |
|---|---:|---:|
| all values equal | 7,998,000 | 4,000 |
| 3 different values | 2,674,398 | 7,895 |
| all values different | 56,602 | 52,952 |

On equal input the three-way version finishes in 4,000 visits. With three distinct values it still uses fewer than 8,000 visits, while the two-way version takes over 2.6 million. With distinct values the counts are close. The two programs also choose pivots differently, so one run cannot tell you which is faster in general.

> [!why]
> **Why the pointer** `mid` **does not advance after a swap with** `high`. The invariant says that `a[mid .. high]` has not been looked at. When `a[mid]` is a 2, you swap it with `a[high]`. The value that arrives at `a[mid]` came from the unknown zone, so it could be a 0, a 1 or a 2. It must be examined, so `mid` stays. But the value that went to `a[high]` is a 2, which belongs after `high`, so `high` moves left by one. In the 0 case, the value that comes into `a[mid]` is the one that was at `a[low]`: it is a 1 (or `low` equals `mid`, and nothing moved), so it is already known and `mid` can advance. In the 1 case nothing moves. Each step shrinks the unknown zone by one cell, so the loop ends after at most `n` steps.

### What it costs

Every partition is one pass: about `n` steps and no extra memory (for the unstable versions).

| Operation | Time | Extra memory | Stable |
|---|---|---|:---:|
| two-way partition (boundary) | `n` | none | no |
| `std::partition` | `n` | none | no |
| `std::stable_partition` | `n` (or `n log n` with no buffer) | up to `n` | yes |
| Dutch flag, three groups | `n` | none | no |
| three-way quick sort | expected `O(n log n)`, linear for a fixed number of distinct values | expected `O(log n)` stack, worst `O(n)` | no |

### Where the picture breaks

The baskets are a good picture of the three zones. They differ from the array in four ways:

- **A basket can grow without limit.** The array has a fixed size. The zones share the cells, and the unknown zone is what is left.
- **You see the whole pile.** The algorithm sees one value at a time, at `mid`. It decides by that value alone.
- **You put an item exactly where it goes.** The array can only swap two cells, so putting a value in place moves another value, and that second value must then be examined.
- **Clothes do not have a "front" in an order.** Inside a group, the values are in whatever order the swaps left them: not stable.

### Common mistakes

> [!watch]
> **Advancing** `mid` **after swapping with** `high`. Symptom: a few 0s or 1s are left in the wrong zone. Cause: the value that came from the right was not examined. Fix: after a swap with `high`, move only `high`.

> [!watch]
> **Looping while** `mid < high`. Symptom: the last unknown value is never classified. Cause: the unknown zone is `a[mid..high]`, including `high`. Fix: loop while `mid <= high`.

> [!watch]
> **Mixing up the invariant.** Symptom: random-looking errors after changing a line. Cause: the meaning of `low`, `mid`, `high` is not written down. Fix: write the four zones in a comment before coding, and check each line against them.

> [!watch]
> **Expecting stability from the swaps.** Symptom: for the records `2a 2b 1`, the output is `1 2b 2a`: the two records with key 2 have changed places. Cause: the Dutch flag swaps over a distance and jumps over equal keys. Fix: use `stable_partition`, or collect into three vectors and join them.

> [!watch]
> **Using a two-way quick sort on data with many repeats.** Symptom: *Time limit exceeded* on an array with few distinct values. Cause: equal values all go to one side. Fix: a three-way split, or `std::sort`.

> [!watch]
> **Forgetting the return value of** `partition`. Symptom: you know the groups exist but not where they end. Cause: ignoring the iterator it returns. Fix: store it. It points to the first element of the second group.

> [!watch]
> **Setting** `high` **to** `n`. Symptom: a crash, or a strange value in the array. Cause: the unknown zone includes `a[high]`, and `a[n]` does not exist. Fix: start with `high = n - 1`. If you prefer an open end, then change the loop condition and the swap as well.

### Check yourself

1. **Q1:** What does the invariant of the Dutch flag algorithm say about `a[mid .. high]`?

<details class="answer">
<summary>Show answer</summary>

Those cells have not been looked at yet. Everything before `low` is 0, between `low` and `mid` is 1, and after `high` is 2.

</details>

2. **Q2:** After `a[mid] == 2` and a swap with `a[high]`, which pointer moves and which stays?

<details class="answer">
<summary>Show answer</summary>

`high` moves left by one. `mid` stays, because the value that arrived at `a[mid]` came from the unknown zone and must be looked at.

</details>

3. **Q3:** What is the running time of the Dutch flag algorithm on `n` values?

<details class="answer">
<summary>Show answer</summary>

The loop runs exactly `n` iterations, so its time is `O(n)`. Each iteration removes one element from the unknown region. An array position can be examined many times. On `[2, 2, 2]`, the middle pointer stays at index zero while the right boundary retreats three times. Count the shrinking region to prove the bound.

</details>

4. **Q4:** Why does three-way quick sort not slow down when all values are equal?

<details class="answer">
<summary>Show answer</summary>

The first pass puts all values in the "equal to the pivot" block, which needs no more sorting, so the recursion ends at once. Two-way partition would peel off one value per pass.

</details>

5. **Q5:** You must split into "negative", "zero" and "positive" and keep the order inside each group. Which tool?

<details class="answer">
<summary>Show answer</summary>

`stable_partition` twice (or three vectors that you append to and then join). The Dutch flag swaps would break the order.

</details>

6. **Q6:** Run the algorithm on `2 0 1`. How many swaps does it make?

<details class="answer">
<summary>Answer</summary>

Two. First the 2 changes places with the 1: `1 0 2`. The 1 stays, and `mid` moves on. Then the 0 is swapped to the front: `0 1 2`.

</details>

### Variants and extensions

- **Dutch flag with four or more groups.** One more pointer for each extra group, but the invariant is harder to keep.
- **Move zeros to the end in place.** A two-pointer pass, with a write pointer and a read pointer.
- **Partition around the median.** `nth_element` partitions so that the middle value is in place.
- **Sorting 0/1 arrays.** The two-group partition is enough, and the answer is the count of 1s.
- **Select the k smallest.** Partition and recurse into one side, as in quickselect.
- **Lomuto against Hoare.** Two classic partition schemes. Hoare's does fewer swaps and has a more delicate end condition.

### What to practise next

- **Drill 1:** run the Dutch flag by hand on `1 2 0 1 0 2 2`, writing `low`, `mid`, `high` and the row at each step.
- **Drill 2:** write the three-way quick sort, and measure the comparisons on an array of 5,000 values from 1 to 5.
- **Drill 3:** write a function that moves all values less than `x` to the front, using only a boundary, and check it against `stable_partition`.

### Quick recap

- A partition splits an array into groups by a test, in one pass, in place.
- The Dutch flag uses three pointers and an invariant with four zones: 0s, 1s, unknown, 2s.
- After swapping with `high`, move only `high`: the new `a[mid]` is unexamined.
- Three-way quick sort finishes all copies of the pivot together. If every value is equal, one linear pass finishes the sort.
- `std::partition` is fast and unstable. `std::stable_partition` keeps order inside each group.
- Write the invariant in a comment before the code.
