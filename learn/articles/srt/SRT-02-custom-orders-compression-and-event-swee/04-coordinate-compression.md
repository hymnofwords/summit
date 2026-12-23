---
id: SRT-02.04
title: "Coordinate compression"
level: L3
hard: false
prereqs: [SRT-02.03]
cues: ["coordinate compression", "compress values", "rank of a value", "sort unique lower_bound", "huge coordinates few points", "difference array on compressed coordinates", "replace values by ranks", "offline compression", "values up to 1e9 array index", "order-preserving relabel", "map values to 0..m-1", "elementary intervals", "closed interval r plus 1"]
---

> [!story] The film editor and the long reel
> A film editor has a reel that runs for three hours. The director has marked four moments on it where the scene changes. The editor wants to know, for any part of the reel, how many cameras were running. She does not need to look at every frame: between two neighbouring scene changes **nothing changes**. So she cuts the reel down to four marked frames, numbers them 0, 1, 2, 3, and keeps a small table that says which real moment each number stands for.
>
> Everything she needs now fits on a card. The three hours are still there, written in the table. To find the real length of a stretch she looks up the real moments of its two ends.

This is **coordinate compression**: replace large, spread-out values by their ranks, `0, 1, 2, …`, keeping the order. It lets you use an array where the values would need a hundred million places. It is a tiny technique, and it turns up in sweep lines ([[SRT-02.05]]), difference arrays ([[DS-02]]), Fenwick trees ([[DS-07]]) and many counting problems.

### The picture: a film strip with only the cut frames

> [!picture] Keep the frames where something changes
> A long strip has twenty frames, and cuts happen at only four of them. Between the cuts the picture does not change. Cut out all the other frames, and number the four that remain from 0 in the original order. To find what happens at a real frame, look up which of the four numbers it falls at or after. To find the real moment of a compressed frame, read the table.
>
> | In the cutting room | In C++ |
> |---|---|
> | the long strip | the range of values, perhaps up to 10^9 |
> | the frames with a cut | the values that actually occur (the ends of segments, the array values, the query points) |
> | keeping only those frames | sort the values and remove duplicates |
> | the number on a kept frame | its **rank**: the position in the sorted list |
> | finding a frame's number | `lower_bound` in the sorted list |
> | the table of real moments | the sorted list itself: `value(id) = list[id]` |
> | the order of frames never changes | compression is **order-preserving** |

![A strip of twenty frames with cuts at frames 1, 4, 9 and 18. Below it a short strip keeps only those four frames, numbered 0 to 3, in the same order.](img/film.svg)

### The idea in plain words

Suppose you have `n` values that can be as large as 10^9, and your algorithm wants to use them as **array indices** or to count things by value. An array of 10^9 places is too big. But only `n` different values actually occur. Give each of them a small number:

1. Put all the values that matter into a list.
2. Sort the list and remove duplicates. Call the result `xs`.
3. The compressed id of a value `x` is its position in `xs`: `id(x) = lower_bound(xs, x) − xs.begin()`.
4. To go back, `value(i) = xs[i]`.

The ids are `0 .. m−1`, where `m` is the number of distinct values. They are **order-preserving**: `x < y` exactly when `id(x) < id(y)`. So any question that only depends on the *order* of the values (rank, "how many are smaller", "is it contained in") has the same answer on the ids.

What about distances? The ids forget how far apart the values are. If a problem needs real lengths, keep the table and compute `xs[i + 1] − xs[i]`.

Three typical uses:

- **Replace values by ranks** to use them as array indices (counting, Fenwick trees, DSU).
- **Compress positions of intervals or segments**, then run a difference array over the compressed places. Between two neighbouring ends, the cover count is constant, so each stretch is handled in one step.
- **Answer queries about values not in the array.** For `x` not in `xs`, `lower_bound` gives the place where it would be inserted: the number of stored values smaller than `x`.

Collect the coordinates that define the stretches. Use both endpoints for `[l, r)`. For closed integer ranges, use `l` and `r + 1` in a type wide enough for the increment. Include query points if they need their own ids. For a membership or rank query, you can also search the sorted keys directly and check the returned position. A fixed numbering requires knowing the keys to be numbered in advance.

### A tiny example by hand

Four segments (half-open) on a line: `[100, 5000)`, `[2000, 9 000 000)`, `[100, 2000)` and `[4 000 000, 9 000 000)`. We want to know how many segments cover each stretch.

{{trace: SRT-02/compress.trace.md}}

The ends are `100, 2000, 5000, 4 000 000, 9 000 000`: five distinct values, ids 0 to 4. The difference array `diff` has one entry per id. Each segment adds +1 at its left end and −1 at its right end. For example `diff[0] = 2` because two segments start at 100.

Walk along the ids and keep a running sum. The running sum on the stretch `[xs[i], xs[i+1])` is the number of segments covering it. The stretch from 100 to 2000 is covered twice, from 2000 to 5000 twice (the first and second segments), from 5000 to 4 000 000 once, from 4 000 000 to 9 000 000 twice. The lengths are taken from the table: `1900`, `3000`, `3 995 000`, `5 000 000`. Only five places were needed instead of nine million.

### The precise version

**The basic form.** Sort a copy, remove duplicates, and look up each value.

{{code: SRT-02/snippets.cpp region=compress-basic}}

For `{50, 10, 50, 10^12, 10}` the sorted unique list is `10, 50, 10^12`, and the ids are `1, 0, 1, 2, 0`. The function also returns the list through a reference, so you can go back from an id to its value.

**A small reusable helper.** Many problems compress several kinds of values at once, so a tiny class is convenient.

{{code: SRT-02/snippets.cpp region=compress-class}}

You call `add` for every value, `build` once, and then `id` and `value`. A `lower_bound` finds the place in `O(log m)`.

**Difference array over compressed places.**

{{code: SRT-02/snippets.cpp region=compress-diff}}

`coverCounts` adds the ends of all segments to the compressor, builds it, puts `+1` and `−1` into the difference array at the ids of the ends, and takes the running sum. The entry `cover[i]` is the number of segments covering the stretch from `xs[i]` to `xs[i + 1]`. For the segments `[0,5)`, `[3,8)`, `[3,5)` the ends are `0, 3, 5, 8` and the counts are `1, 3, 1, 0`.

**Closed segments.** A closed segment `[l, r]` on integers covers the points `l, l + 1, …, r`. Write it as `[l, r + 1)` and compress `l` and `r + 1`. Then the same code applies.

### Why it works

**Order is preserved.** The sorted unique list `xs` is strictly increasing. The id of `x` is its index in `xs`. For two values in the list, `x < y` means that `x` comes earlier, so `id(x) < id(y)`. The map is a bijection between the list and `0 .. m−1`, and it is increasing. So all comparisons between values are the same as comparisons between ids.

**Nothing changes between neighbouring ends.** Let the ends of all segments be `xs[0] < xs[1] < …`. Take a stretch `[xs[i], xs[i + 1])`. No segment starts or ends strictly inside it, because every start and end is an `xs` value. So a segment either covers the whole stretch or none of it. The cover count is constant on the stretch, and one number describes it.

**The difference array.** Putting `+1` at `id(l)` and `−1` at `id(r)` for each segment `[l, r)` and taking running sums gives, at the stretch starting at `xs[i]`, the number of segments with `id(l) ≤ i < id(r)`, that is `l ≤ xs[i]` and `xs[i] < r`. Those are exactly the segments that cover the whole stretch.

**Values that are not in the list.** For a query `x` not in `xs`, `lower_bound` returns the first place with `xs[p] ≥ x`, which is the number of stored values smaller than `x`. To test membership, check `p < m` and `xs[p] == x`.

**Check on the tiny example.** The trace has ids 0 to 4 for the five ends. The cover counts 2, 2, 1, 2 are what you get by counting the segments by hand on each stretch, and the lengths add up to `9 000 000 − 100`, the full span.

### What it costs

| Step | Cost |
|---|---|
| collect the values | `O(n)` |
| sort and remove duplicates | `O(n log n)` |
| one `id(x)` lookup with `lower_bound` | `O(log m)` |
| all `n` lookups | `O(n log m)` |
| difference array and running sum | `O(m)` |
| memory | `O(m)` for the list, `O(m)` for the arrays |

If you have to turn all values into ids, there is a faster way than `n` binary searches: sort pairs `(value, original position)` and walk through them, giving a new id whenever the value changes. It is `O(n log n)` with no `lower_bound`, and it is handy when you have millions of values.

### Example problem E1: the painted fence

> **Problem.** A fence is a line with coordinates from 0 to 10^9. There are `n` painting strokes, and stroke `i` paints the half-open stretch `[l_i, r_i)`. Print two numbers: the total length painted at least once, and the total length painted at least twice.
>
> Limits: n up to 2·10^5, 0 ≤ l < r ≤ 10^9.

An array over all coordinates would have 10^9 places. A direct simulation of every stroke is `O(n · length)`. Compression reduces the line to at most `2n` interesting places.

**Plan.**
1. Collect the ends of all strokes, sort them, and remove duplicates.
2. Build a difference array: `+1` at the id of `l`, `−1` at the id of `r`.
3. Go along the stretches between neighbouring ends. Keep the running sum, which is the number of strokes covering the stretch. If it is at least 1, add the stretch's real length to the first answer. If it is at least 2, add it to the second.

{{code: SRT-02/paint.teach.cpp region=solve}}

`covered` takes the segments, builds `xs`, and fills the difference array with `lower_bound` lookups. The lengths come from `xs[i + 1] − xs[i]` and go into `long long` totals. Here the totals stay below 10^9 and `int` would fit, but `long long` costs nothing and protects you if the limit grows. The last id has no stretch after it, so the loop stops at `m − 2`.

The program was checked against a brute-force program that uses no difference array. It sorts the ends and, for every stretch between neighbours, scans **all** strokes to count how many contain it. The random inputs have 1 to 8 strokes, in three kinds: coordinates 0 to 10 (many shared ends), coordinates up to 10^9, and 41 values spread out as multiples of 25,000,000. 1,000 random inputs and 6 hand-made inputs agreed. The hand-made ones cover one stroke over the whole fence, two identical strokes, two touching strokes, a stroke nested inside another with a third overlapping, two strokes far apart, and three identical strokes.

**Cost.** `O(n log n)` for the sort and the lookups, `O(n)` for the rest. Memory `O(n)`.

**Contest version.** A sorted `map` of changes plays the role of the compressed difference array: the keys are the ends in order, and the values are the changes in the cover.

{{code: SRT-02/paint.contest.cpp region=snippet}}

The loop goes through the ends in order, keeps `cover` and the previous end, and adds the length of each stretch to the right total before applying the change at the next end. It passed the same tests. A `map` is a little slower than a sorted vector, and it is the shortest form to write.

### Where the picture breaks

- **The reel is fixed in advance.** Compression needs all the values at once. If values arrive online and you must answer immediately, you cannot number them beforehand. Use a `set` or `map` with the real values, or a structure that creates places on demand (a dynamic segment tree).
- **Frames carry no lengths.** The ids forget the distances. If you add or compare ids when you meant to add values, the result is wrong. Whenever a length or a sum of real values is needed, go through `xs[i]`.
- **A frame stands for a moment, not a stretch.** The number `i` stands for the point `xs[i]`, and the stretch from `xs[i]` to `xs[i + 1]` needs its own entry. Mixing points and stretches is the most common off-by-one.
- **New values appear later.** If a step creates a value that was not in the list (a midpoint, `x + 1`), you must have added it before building. For closed segments, add `r + 1`.

### Mistakes and misconceptions

> [!watch] Forgetting to remove duplicates
> Without `unique`, equal values occupy several places and `lower_bound` returns the first one. The ids work as ranks of positions, not of distinct values, and the array of counts has holes.

> [!watch] Compressing only the left ends
> The intervals [1, 5] and [3, 9]: your list contains 1 and 3. The place where the first one ends does not exist, and the overlap from 3 to 5 cannot be measured. Put **both** ends into the list.

> [!watch] Mixing half-open and closed segments
> The closed integer range `[3, 5]` covers three points. Convert it to `[3, 6)` before compressing. Ending at 5 would omit the point 5. In a union of strokes that mistake can be hidden if a second stroke covers the missing point.

> [!watch] Using the ids where the values are needed
> A length is `xs[i + 1] − xs[i]`, not `(i + 1) − i`. If you add ids, you are counting stretches, not length.

> [!watch] Looking up a value that is not in the list
> `lower_bound` always returns a position, even for a missing value. If you assume the value exists and index with the result, you may read the next value or the place past the end. Check `xs[p] == x` when it matters.

> [!watch] Not compressing the query points
> If the queries are points, add them to the list before building, or look them up with `lower_bound` and handle the case that they are not stored.

> [!watch] Using a map for every lookup in a tight loop
> A `map<int,int>` from value to id works and costs a tree walk per lookup, with poor cache use. A sorted vector with `lower_bound` is smaller and usually faster. For all values at once, the sorted-pairs method is faster still.

### Check yourself

**1. Predict.**
Compress `{40, 10, 40, 25, 10, 90}`. What are the ids, in input order?

<details class="answer">
<summary>Show answer</summary>

The sorted unique list is `10, 25, 40, 90`. The ids are `2, 0, 2, 1, 0, 3`.

</details>

**2. Find the bug.**
A program compresses the segment ends and then computes the covered length as the sum of `id(r) − id(l)` over the stretches. What is wrong?

<details class="answer">
<summary>Show answer</summary>

The ids are ranks, not coordinates. The difference of two ids counts how many distinct ends lie between them. The real length is `xs[i + 1] − xs[i]` for each stretch.

</details>

**3. Closed or open?**
The strokes are closed integer segments `[l, r]`, and you want the number of integer points painted at least once. What must go into the list?

<details class="answer">
<summary>Show answer</summary>

Both `l` and `r + 1` for every stroke. Treat each stroke as `[l, r + 1)`. Then the length of the painted stretches is the number of painted points.

</details>

**4. Queries.**
The list is `10, 25, 40, 90`. What does `lower_bound` give for `x = 30`, and what does it mean?

<details class="answer">
<summary>Show answer</summary>

It returns place 2 (the value 40). It means two stored values are smaller than 30. Since `xs[2] != 30`, the value 30 is not stored.

</details>

**5. How many places?**
There are 10^5 strokes. At most how many places does the difference array need?

<details class="answer">
<summary>Show answer</summary>

At most `2 · 10^5`, one for each distinct end, plus one spare. Equal ends share a place.

</details>

**6. Online or offline?**
A problem gives you values one by one and wants an answer after each one before the next arrives. Can you compress first?

<details class="answer">
<summary>Show answer</summary>

No: the values are not known in advance, so you cannot number them. Use a `set` or `map` on the real values, or read all the input first if the statement allows it and answer offline.

</details>

### Variants and extensions

- **Compress points and queries together** to run a Fenwick tree over them ([[DS-07]]): count how many stored values are smaller than a query.
- **2D compression.** Compress the `x` coordinates and the `y` coordinates separately. A grid of `n` by `n` places replaces a huge plane, for rectangle problems.
- **Compress the answer space** in a binary search: if only a few values can be the answer, binary search over the sorted list.
- **Dense ranks and competition ranks.** Compression gives dense ranks (no gaps). The "1 + number strictly smaller" rule of [[SRT-02.01]] gives competition ranks with gaps.
- **Hashing as a substitute.** For counting only, an `unordered_map` also avoids the large array, but it loses the order and is exposed to anti-hash inputs ([[LNG-18.06]]).

### What to practise next

- **Drill 1:** write `Compressor` from memory and test it on 1,000 random arrays: check that `value(id(x)) == x` and that the ids are order-preserving.
- **Drill 2:** solve the painted fence with a sorted vector, with a `map`, and with the sorted-pairs method. Time all three on `n = 2·10^5`.
- **Drill 3:** for strokes `[l, r]` closed on integers, print the number of integer points painted at least once. Check with a brute force over a small range.

### Quick recap

- Compression replaces large values by their ranks: sort, `unique`, `lower_bound`. The ids are `0 .. m − 1` and keep the order.
- Put **every** value you will look up into the list: both ends of every segment, the query points, and `r + 1` for closed segments.
- Between two neighbouring ends nothing changes, so a difference array over the ids describes the whole line.
- Real lengths come from `xs[i + 1] − xs[i]`, never from the ids.
- It is an offline technique. `lower_bound` always answers, so check equality when you need membership.
