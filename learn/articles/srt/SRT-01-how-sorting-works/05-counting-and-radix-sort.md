---
id: SRT-01.05
title: "Counting sort and radix sort"
level: L2
hard: false
prereqs: [SRT-01.04]
cues: ["counting sort", "radix sort", "sorting without comparing", "small range of values", "frequency array", "bucket", "pigeonhole", "stable counting sort", "prefix sums of counts", "linear time sort", "digits", "lsd radix"]
---

### Sorting without ever comparing two values

All the sorts so far decide the order by *comparing* two values and asking which is smaller. In the next section you will see that any such sort needs about `n log n` comparisons. But there is a loophole. If the values are **small whole numbers**, you do not have to compare at all. You can use each value as an address.

Imagine sorting exam marks between 0 and 100 for 10,000 students. Make 101 boxes, labelled 0 to 100. Take each student's mark and drop a token into the box with that label. When all tokens are in, walk along the boxes from 0 to 100 and read out what is in each. The marks come out in order. You never compared two marks. The work was one pass to fill the boxes and one pass to read them: about `n + 101` steps.

That is **counting sort**. It is linear in `n` when the range of values is small. This section shows it, a stable version that sorts records by a small key, and **radix sort**, which extends the idea to big numbers by sorting one digit at a time.

> [!picture]
> **Everyday picture: pigeonholes at a post office.** Behind the counter there is a wall of pigeonholes, one for each street number from 0 to 6. The clerk takes the letters from a sack one by one and slips each letter into the hole for its number. The clerk does not compare letters. When the sack is empty, the clerk walks along the wall from hole 0 to hole 6 and picks up the letters hole by hole. They come out sorted by street number.
>
> | At the post office | In the sort |
> |---|---|
> | the wall of pigeonholes in a fixed order | the array `count[0..maxValue]` |
> | the number on a letter | the value (or key) |
> | slipping a letter into its hole | `++count[value]` |
> | how many letters are in a hole | the count for that value |
> | walking along the wall | looping over the values in increasing order |
> | letters in one hole, in the order they arrived | a **stable** sort: ties keep their input order |

![Seven pigeonholes labelled 0 to 6 with counts 0, 2, 2, 2, 1, 3, 1, drawn as stacks of tokens above each hole. A note says reading the holes left to right gives 1 1 2 2 3 3 4 5 5 5 6.](img/pigeon.svg)

### The idea in plain words

**Counting sort of plain numbers.** Make an array `count` of size `maxValue + 1`, all zeros. For each input value `x`, add one to `count[x]`. Then for each value from `0` to `maxValue`, write it `count[value]` times to the output.

**Counting sort of records.** Often you sort records, such as a person with an age, and the key is small but the record carries more data, so you cannot write only the key `count` times. The method changes a little. First count how many records have each key. Then take prefix sums of the counts: `start[key]` is the number of records with a smaller key, so it is the first output place for that key. Last, go through the records **in input order**, and put each at `start[key]`, then increase `start[key]`. Records with the same key fill their block from left to right in the order they arrived. So the sort is **stable**.

**Radix sort.** To sort numbers up to `10ᵈ`, sort them by the last digit (a key from 0 to 9), then by the next digit, and so on up to the first digit. Every pass is a stable counting sort on one digit. After the last pass, the numbers are fully sorted. This works *only because* every pass is stable: a later pass must not undo the order that earlier passes made among equal digits.

### The precise version

The plain version for numbers:

{{code: SRT-01/counting.cpp region=counting-sort}}

The `insert` call writes `count[value]` copies of `value` at the end of `result`. For the values `3 1 4 1 5 2 6 2 5 3 5` the trace shows the counts: one 4, two each of 1, 2 and 3, three 5s, one 6, and no 0. The output is `1 1 2 2 3 3 4 5 5 5 6`.

The stable version for records:

{{code: SRT-01/counting.cpp region=counting-stable}}

Here the key is `r.key` and the record carries an `id`. The two loops over `start` turn counts into starting places. The last loop moves each record to its place in input order. Watch the trace for the records `(2,1) (0,2) (2,3) (1,4) (0,5) (2,6) (1,7)`, where each pair is `(key, id)`: key 0 starts at place 0, key 1 at place 2, key 2 at place 4. The result is `(0,2) (0,5) (1,4) (1,7) (2,1) (2,3) (2,6)`: the records with key 0 are ids 2 then 5, the same order in which they arrived. The program checks this against `std::stable_sort`.

And radix sort, built from the stable version:

{{code: SRT-01/counting.cpp region=radix-sort}}

Each pass takes the digit worth `divisor`, which is `x / divisor % 10`, as the key, and sorts stably. The numbers in the trace are `507 38 214 9 382 77 450 123`:

| pass | sorting by | row after the pass |
|---:|---|---|
| 1 | digit worth 1 | 450 382 123 214 507 77 38 9 |
| 2 | digit worth 10 | 507 9 214 123 38 450 77 382 |
| 3 | digit worth 100 | 9 38 77 123 214 382 450 507 |

After pass 1 the row is sorted by the last digit (0, 2, 3, 4, 7, 7, 8, 9), with `77` after `507` because they arrived in that order. After pass 2 it is sorted by the last *two* digits: `07, 09, 14, 23, 38, 50, 77, 82`. After pass 3 it is sorted by the whole number. Each pass keeps the order of the earlier passes for ties, and that is the invariant.

### Example 1 · When counting sort is the right tool

Counting sort needs `n + maxValue` steps and `maxValue + 1` memory. So it wins when `maxValue` is not much bigger than `n`. The program compares it with `n log₂ n`:

| n | largest value | counting sort steps (n + max) | n log₂ n |
|---:|---:|---:|---:|
| 1,000,000 | 100 | 1,000,100 | 19,931,569 |
| 1,000,000 | 1,000,000 | 2,000,000 | 19,931,569 |
| 1,000 | 1,000,000,000 | 1,000,001,000 | 9,966 |

For a million values below 100, counting sort is twenty times fewer steps. For a million values up to a million it is still ten times fewer. But for 1,000 values up to a billion it is a hundred thousand times **worse**: the array of counts would have a billion cells, which is also 4 GB of memory.

The rule of thumb: use counting sort when the values are whole numbers in a **small known range**, such as `0..10⁶`, marks, ages, letters (26 or 256 values), digits, or the degrees of a graph. Otherwise use a comparison sort.

### Example 2 · The frequency array you already know

A frequency array, `++count[x]`, is the same idea, and you used it in [[LNG-10.04]]. Counting sort is a frequency array that also *prints the values in order*. In many problems you do not need the sorted array at all, only the counts: the most common value, whether there are duplicates, how many values fall in a range. The count array answers those without any sorting, and in `n` steps.

Two cases come up often. To sort **letters**, make 26 counters. To sort **numbers that can be negative**, shift them so that the smallest becomes zero: store `x − minValue` in the index, and add `minValue` back when you print. For a range such as `−10⁶ .. 10⁶`, the shifted range is two million, so that costs two million cells, which is fine.

### Example 3 · Radix sort for big numbers

What if the values are up to `10⁹`? A single counting sort would need a billion cells. Radix sort does **nine** passes over the decimal digits (or fewer with a bigger base), and each pass uses only 10 counters. Each pass costs `n + 10`, so the whole sort costs about `9 · (n + 10)`, which is linear in `n`.

You can use a larger base to reduce the number of passes. With base 256, a 32-bit number needs four passes of 256 counters. With base 65,536, two passes. For most contest problems `std::sort` is fast enough, and you will rarely write a radix sort. Know it for two reasons. First, it shows that the `n log n` barrier belongs to *comparison* sorts, not to sorting itself. Second, the idea *sort by one part at a time, each pass stable* is useful elsewhere: for example, to sort strings, or a pair `(a, b)` by `a` then `b`, you can sort by `b` first and then stably by `a`.

> [!why]
> **Why later passes must preserve earlier digit order.** After the pass on the last digit, the numbers are in order of last digit. The next pass sorts by the tens digit. Two numbers with the same tens digit must stay in the order the last-digit pass gave them, because that order is the correct order for them (their tens digits tie, so the last digit decides). A stable pass preserves exactly that order. An unstable pass could swap them, and the sort would be wrong. The final pass on the leading digit makes the digit-by-digit order the numeric order: the most significant digit is the **last** to be sorted, so it is the strongest key. This is the same as sorting a list of names by first name, and then stably by surname: the result is ordered by surname, and the first name decides ties.

### What it costs

| Method | Time | Extra memory | Stable |
|---|---|---|:---:|
| counting sort of numbers | `n + maxValue` | `maxValue` | n/a |
| counting sort of records | `n + maxKey` | `maxKey` and a copy of the records | yes |
| radix sort, `d` digits in base `B` | `d (n + B)` | `n + B` | yes |

For comparison, `std::sort` uses `O(n log n)` comparisons and does not guarantee stability. Typical implementations sort in the original array with `O(log n)` stack space.

### Where the picture breaks

The pigeonholes are a good picture of counting. They differ from a program in four ways:

- **There are only seven holes.** A program with a range of `10⁹` cannot afford a hole for every value. The picture hides the memory.
- **Letters are only numbers.** Real records have text and several fields. The stable version moves whole records, which costs a copy.
- **Holes hold letters in a pile.** In the stable version, the order *inside* a hole is kept by the prefix-sum trick. A real wall would need a queue in each hole.
- **Street numbers are whole.** A real value may be a decimal or a string. Counting sort does not apply unless you map each value to a small integer first.

### Common mistakes

> [!watch]
> **A count array that is too small.** Symptom: a crash or garbage for the largest value. Cause: size `maxValue` instead of `maxValue + 1`. Fix: indices run from 0 to `maxValue`, so there are `maxValue + 1` cells.

> [!watch]
> **Negative values as an index.** Symptom: a crash, or a write outside the array. Cause: `count[x]` with `x < 0`. Fix: subtract the minimum first, and add it back when printing.

> [!watch]
> **Counting sort with a huge range.** Symptom: *Memory limit exceeded*, or a slow program. Cause: `maxValue` is far bigger than `n`. Fix: use `std::sort`, or compress the values first (replace each by its rank among the distinct values).

> [!watch]
> **An unstable record placement.** Symptom: records with equal keys come out in reverse or mixed order. Cause: filling each block from the end, or walking the records backwards without adjusting. Fix: walk the records in input order and use the starting places, as in the code.

> [!watch]
> **Forgetting to take prefix sums.** Symptom: every record of a key is placed at the same spot, or only the first block is filled. Cause: using the counts as places. Fix: turn counts into starting places by adding each count to the next.

> [!watch]
> **An unstable pass in radix sort.** Symptom: the result is nearly sorted but a few numbers are out of place. Cause: a pass that is not stable, such as `std::sort` on the digit alone. Fix: every pass is a stable counting sort or `stable_sort`.

> [!watch]
> **Starting with the highest digit.** Symptom: `21` stands before `12` at the end. Cause: you sort by the tens first and by the units afterwards. The last pass wins, and it puts the 1 of `21` before the 2 of `12`. Fix: go from the lowest digit to the highest, so that the most important one comes last.

### Check yourself

1. **Q1:** What does counting sort do instead of comparing values?

<details class="answer">
<summary>Show answer</summary>

It uses each value as an index into an array of counts, adds one for each occurrence, and then reads the values out in increasing index order.

</details>

2. **Q2:** How many steps does counting sort need for `n` values in `0..m`?

<details class="answer">
<summary>Show answer</summary>

About `n + m`: one pass over the values to count, one pass over the range to write them out.

</details>

3. **Q3:** Counting sort for 1,000 values up to `10⁹`: good or bad idea?

<details class="answer">
<summary>Show answer</summary>

Bad. It needs a billion counters and a billion steps, against about 10,000 comparisons for `std::sort`.

</details>

4. **Q4:** Why use stable passes in least-significant-digit radix sort? Which ties matter on the first pass?

<details class="answer">
<summary>Show answer</summary>

After sorting by units, `21` must come before `24`. A tens pass sees two 2s and must preserve that order. The first pass has no earlier digit order to protect, so an unstable first pass can still sort bare numbers correctly. To preserve the input order of records with equal full keys, use stable passes throughout.

</details>

5. **Q5:** How do you counting-sort numbers in `−5..5`?

<details class="answer">
<summary>Show answer</summary>

Add 5 to each, so the range is `0..10`, count into 11 cells, and subtract 5 when you write the values out.

</details>

6. **Q6:** You sort numbers below 10^6 with radix sort and take three decimal digits at a time. How many passes are needed, and how large is the count array?

<details class="answer">
<summary>Answer</summary>

Two passes, for the last three digits and the first three. Each uses 1,000 counters. Together that is about `2 · (n + 1000)` steps.

</details>

### Variants and extensions

- **Bucket sort.** Spread real numbers in a known range over `n` buckets, and sort each small bucket (by insertion sort).
- **Radix sort with a bigger base.** Base 256 gives four passes for 32-bit values.
- **Sorting strings by radix.** One pass per character position, from the last to the first, when all strings have equal length.
- **Frequency tables.** Count the letters of a string to compare anagrams, with 26 counters ([[LNG-10.04]]).
- **Prefix sums of counts.** The same `start` array answers "how many values are smaller than `x`" in one lookup.
- **Coordinate compression.** Sort the distinct values and replace each by its rank, so that a large range becomes `0..n−1` and counting works.

### What to practise next

- **Drill 1:** counting-sort the marks `70 85 70 90 85 100 70` by hand, writing the counts for each mark.
- **Drill 2:** sort records `(key, id)` stably by key using prefix sums, and check against `stable_sort` on random inputs.
- **Drill 3:** radix-sort numbers below 10⁶ in base 10 (six passes), and check against `std::sort`.

### Quick recap

- If the values are whole numbers in a small range, count them instead of comparing them.
- Counting sort costs `n + maxValue` steps and `maxValue + 1` memory. It is a frequency array that prints in order.
- For records, take prefix sums of the counts to get starting places, and place records in input order: the sort is stable.
- Radix sort applies a stable counting sort to one digit at a time, from the least significant digit to the most.
- The `n log n` barrier applies only to sorts that compare values.
- If the range is far larger than `n`, use `std::sort`.
