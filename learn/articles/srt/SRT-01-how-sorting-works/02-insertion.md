---
id: SRT-01.02
title: "Insertion sort"
level: L2
hard: false
prereqs: [SRT-01.01]
cues: ["insertion sort", "sorted hand of cards", "shift instead of swap", "nearly sorted input", "insert into a sorted list", "online sorting", "binary search for the place", "shifts equal inversions", "stable", "small arrays", "keep a sorted vector", "n squared worst case"]
---

### Sorting the way you sort cards

Take a hand of cards, dealt one at a time. You pick up the first card. You pick up the second and slide it left or right of the first so that the two are in order. You pick up the third and slide it into the right place among the first two. You keep going. At every moment the cards in your hand are **in order**, and the next card is slid into the gap where it belongs.

That is **insertion sort**. It is as simple as bubble sort ([[SRT-01.01]]) and, in practice, much better: it does fewer operations, it is very fast on input that is already nearly sorted, and it is the sort that real libraries use for tiny arrays. It also gives a good first look at an idea that all sorting algorithms share: *keep a sorted part and make it grow*.

> [!picture]
> **Everyday picture: a hand of cards.** You hold three cards in order, `3 7 9`. The next card from the pile is a `4`. You do not rearrange the whole hand. You find the place where `4` belongs, right after the `3`. You slide the `7` and the `9` one place to the right to make a gap, and drop the `4` in. The hand is `3 4 7 9`, in order again.
>
> | In the hand | In the sort |
> |---|---|
> | the cards in your hand, in order | the sorted prefix `a[0 .. i-1]` |
> | the pile of cards not yet picked up | the rest of the array `a[i ..]` |
> | the card you have picked up | `value = a[i]` |
> | sliding cards one place right | **shifting** larger values to the right |
> | dropping the card into the gap | `a[j + 1] = value` |
> | all the cards are in the hand | the array is sorted |

![A hand of cards 3, a gap, 7 and 9. The new card 4 is above the gap with an arrow pointing down. To the right of a dotted line the cards 8, 2 and 6 wait. A note says 7 and 9 slid one place right, two shifts.](img/cards.svg)

### The idea in plain words

Insertion sort keeps one invariant: *the first `i` values are in order among themselves*. At the start, `i = 1`: one value is always in order. To go from `i` to `i + 1`, take the next value `a[i]` and **insert** it into the sorted prefix.

To insert, start at the right end of the prefix and walk left. As long as the value to the left is larger than the new one, shift that larger value one place to the right. When you reach a value that is not larger (or the start of the array), stop. The gap is now where the new value belongs. Put it there.

The key difference from bubble sort is that insertion sort **shifts** instead of swapping. A swap writes two cells. A shift writes one cell, and the new value is written only once at the end. It is the same idea with about a third of the writes.

There is also a useful way to say what the cost is. The new value must pass every larger value that was before it. Those are exactly the inversions that involve the new value as the right member. So the number of shifts equals the total number of inversions in the array, the same number as bubble sort's swaps.

### The precise version

{{code: SRT-01/insertion.cpp region=insertion}}

Read the inner loop carefully. `j` starts at `i − 1`, the last cell of the sorted part. The loop moves `a[j]` to `a[j + 1]` while `a[j]` is greater than `value`. When it ends, either `j` is `−1` (the new value is the smallest so far) or `a[j] ≤ value`. In both cases, `a[j + 1]` is the free cell where `value` goes.

The test is `a[j] > value`, strictly. For equal values, the loop stops, so the new value lands *after* the equal one that was already there. Equal values keep their original order: the sort is **stable**.

Here is the sort on the row `7 3 9 4 8 2`:

{{trace: SRT-01/insertion.trace.md}}

In step 1, the value 3 is inserted into `7`. One shift makes the room, and the row is `3 7`. In step 2, the value 9 is larger than `7`, so nothing moves. In step 3, the value 4 moves past `9` and `7`: two shifts, and the total is three. In step 4, the value 8 moves past 9: one shift, total four. In step 5, the value 2 moves past all five values in the sorted part, five shifts, total nine. The inversions of the original row are 9, as the program checks.

### Example 1 · Fast when the input is nearly sorted

Because the work is equal to the number of inversions, insertion sort is fast when there are few inversions. The table is from the program, for `n = 2000`:

| input | shifts | compared with n(n−1)/2 = 1,999,000 |
|---|---:|---:|
| already sorted | 0 | 0.0% |
| sorted, then 20 random swaps | 27,176 | 1.4% |
| shuffled | 984,420 | 49.2% |
| reversed | 1,999,000 | 100.0% |

A sorted input needs only `n − 1` key comparisons for nonempty input. In this run, 20 swaps led to about 27,000 shifts. For a uniformly shuffled list of distinct keys, each pair has probability one half of being inverted, so the expected shift count is `n(n − 1)/4`. A strictly decreasing list needs twice that many.

This is why insertion sort is a good choice **when the data is almost in order**: a log that is sorted by time and has a few late entries, or a list in which you add one value and re-sort. Its cost is `n + (number of inversions)`, which is small when the array is close to sorted.

### Example 2 · Keeping a vector sorted as values arrive

Sometimes the values do not come all at once. You receive them one at a time and want the collection to be sorted at every moment. The insertion idea does this directly. Find the place for the new value, and insert it:

{{code: SRT-01/insertion.cpp region=insert-into-sorted}}

The place is found with `upper_bound`, which does a binary search for the first value greater than the new one, so the position is after any equal values (this keeps equal values in arrival order). `insert` then shifts the larger values right. Finding the place costs `log n`. The shifting still costs up to `n` per insertion, so building a sorted vector of `n` values this way costs up to `n²` moves, and in practice it is quick for a few thousand values because moving memory is cheap.

The program checks that inserting the values one at a time into an empty vector gives the same result as insertion sort. For a collection that must stay sorted with many insertions and removals, a `set` or `multiset` is the right tool ([[LNG-17.04]]), since those insert in `log n` time.

### Example 3 · Why libraries use it for short ranges

For a long array, the number of inversions can be about `n²/4`, so insertion sort is slow. But for a **short** array, say 16 values or fewer, the `n²` cost is a handful of operations, and insertion sort has two advantages over the fast sorts: it has almost no overhead (no recursion, no extra array, a tight inner loop), and it is stable.

This is why the standard library's `std::sort` is not a pure quick sort. A common design runs a fast sort on the large range, and when a piece is small, finishes it with insertion sort. You do not need to write this yourself, and it is good to know that the fast sorts are rarely used alone. Merge sort ([[SRT-01.03]]) and quick sort ([[SRT-01.04]]) are the two main ideas; practical code combines them with insertion sort at the bottom.

A useful habit that follows from the invariant: **when you can say what part of the array is already correct, say it in a comment.** Here it is `a[0 .. i-1]` is sorted. The same habit makes loops in other problems easier to get right.

> [!why]
> **Why the number of shifts equals the number of inversions.** When `a[i]` is inserted into the sorted prefix, it passes exactly the values in the prefix that are larger than it. Those are the values to its left that are larger: the inversions in which `a[i]` is the right member. Add this over every `i`, and each inversion is counted once, at the moment its right member is inserted. The prefix was already sorted among itself, so no inversion is missed or counted twice. So the total number of shifts is the total number of inversions, and the running time is `n + inversions`.

### What it costs

Insertion sort does between `n − 1` and `n(n − 1)/2` shifts, and about as many comparisons. It uses no extra memory (it works in place), and it is stable.

| Input | Shifts | Time |
|---|---:|---|
| sorted | 0 | about `n` |
| nearly sorted | few | about `n` |
| random order | about `n²/4` | about `n²` |
| reversed | `n(n − 1)/2` | about `n²` |

At `n = 100,000`, a reversed array of distinct values needs `100,000 · 99,999 / 2 = 4,999,950,000` shifts. The same size already sorted needs none. Use the inversion count or the worst-case bound when deciding whether insertion sort fits.

### Where the picture breaks

A hand of cards is a good picture of the invariant. It differs from the array in four ways:

- **Your eye finds the place at once.** The program walks left one cell at a time. Binary search can find the place faster, but the shifting still takes time.
- **Cards slide.** An array shifts every cell one by one. Moving `k` cells costs `k` steps.
- **A hand is small.** The picture suggests that insertion is always fast. It is fast for short or nearly sorted arrays only.
- **Cards are all different.** Real data has equal values, and the strict `>` in the loop is what decides where an equal value lands.

### Common mistakes

> [!watch]
> **Testing** `a[j] >= value`. Symptom: equal values change their order, and the sort stops being stable. Cause: shifting equal values as well. Fix: shift only while `a[j] > value`.

> [!watch]
> **Checking** `a[j]` **before** `j >= 0`. Symptom: a crash or a garbage read when the new value is the smallest. Cause: the condition `a[j] > value && j >= 0` reads `a[-1]`. Fix: put `j >= 0` first: `j >= 0 && a[j] > value`.

> [!watch]
> **Overwriting the value being inserted.** Symptom: the row has a duplicate and a missing value. Cause: the shifting writes into `a[i]` before the value was saved. Fix: copy `a[i]` into `value` before the loop.

> [!watch]
> **Dropping the value in the wrong cell.** Symptom: the new value ends one place off. Cause: writing `a[j]` instead of `a[j + 1]` after the loop. Fix: after the loop, `j` points at the first value that did **not** move, so the gap is `j + 1`.

> [!watch]
> **Believing insertion sort is fast.** Symptom: *Time limit exceeded* on a large random input. Cause: about `n²/4` shifts. Fix: it is a tool for short or nearly sorted arrays. Use `std::sort` for the rest.

> [!watch]
> **Using a plain vector for a large stream of inserts.** Symptom: a slow program with 10⁵ inserts into a sorted vector. Cause: each `insert` shifts up to `n` cells. Fix: use a `multiset` ([[LNG-17.04]]).

> [!watch]
> **Hoping that binary search makes it fast.** Symptom: you find the place in `log n` steps, and the program is still too slow. Cause: finding is cheap now, but the larger values must be shifted as before, about `n²/4` times in all. Fix: use it only when comparisons are expensive, or take another sort.

### Check yourself

1. **Q1:** What does insertion sort guarantee about `a[0 .. i-1]` before step `i`?

<details class="answer">
<summary>Show answer</summary>

It is sorted (among itself). These are the same values the array started with in those places, only rearranged.

</details>

2. **Q2:** How many shifts does insertion sort make on `2 1 4 3`?

<details class="answer">
<summary>Show answer</summary>

Two shifts. Inserting 1 moves 2 to the right, producing `1 2 4 3`. Inserting 4 shifts nothing. Inserting 3 moves 4 to the right, producing `1 2 3 4`. Writing the saved key back is a separate operation from shifting a larger value.

</details>

3. **Q3:** For which kind of input is insertion sort fastest, and what is its time there?

<details class="answer">
<summary>Show answer</summary>

An already sorted input, or one with few inversions. The time is about `n` plus the number of inversions.

</details>

4. **Q4:** Why does the loop condition test `j >= 0` before `a[j] > value`?

<details class="answer">
<summary>Show answer</summary>

When the new value is the smallest, `j` reaches `−1`, and reading `a[-1]` is out of range. Because `&&` stops at the first false part, putting `j >= 0` first prevents the bad read.

</details>

5. **Q5:** Why do libraries finish small ranges with insertion sort?

<details class="answer">
<summary>Show answer</summary>

For a short range the `n²` cost is only a few operations, and insertion sort has almost no overhead, so it beats the fast sorts there.

</details>

6. **Q6:** How many shifts does insertion sort make on `5 4 3 2 1`?

<details class="answer">
<summary>Answer</summary>

10. The values are inserted one after another and pass 1, 2, 3 and 4 larger ones. That is also the number of inversions, `5 · 4 / 2`.

</details>

### Variants and extensions

- **Binary insertion sort.** Find the place with binary search, so there are only `log n` comparisons per value. The shifts remain, so the time stays `n²`.
- **Shell sort.** Insertion sort on values far apart first, then closer, so that big moves happen early. It is faster in practice than plain insertion sort.
- **Sorting a linked list.** On a linked list the insertion does not need shifting, only the search.
- **Online sorting.** Keep a sorted structure as values arrive: a sorted vector for few values, a `multiset` for many.
- **Checking for nearly sorted data.** If a statement says that each value is at most `k` places from its final place, insertion sort runs in about `n·k`.
- **Insertion as a building block.** Several algorithms use "insert into a sorted structure" as a step, including some greedy and scheduling methods.

### What to practise next

- **Drill 1:** run insertion sort by hand on `5 2 4 6 1 3`, write the row after each step, and count the shifts.
- **Drill 2:** write insertion sort and bubble sort, and compare the number of writes each makes on random arrays of 1,000 values.
- **Drill 3:** make an array that is sorted except for 10 values moved to random places. Measure the shifts, and compare with the formula `n + inversions`.

### Quick recap

- Insertion sort keeps a sorted prefix and inserts the next value by shifting larger values right.
- The number of shifts is the number of inversions. The time is about `n` plus that number.
- It is very fast on nearly sorted input, about `n²/4` on random input, and `n²/2` on reversed input.
- It is stable when the shift test is `a[j] > value`, and it sorts in place.
- It is the right tool for short ranges and for adding to a sorted vector. For long arrays, use a fast sort.
- Say which part is already correct in a comment: it is the loop invariant.
