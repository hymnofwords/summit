---
id: LNG-18.07
title: "Coordinate compression"
level: L3
hard: false
prereqs: [LNG-18.06]
cues: ["coordinate compression", "values up to 10^9 but only n of them", "replace values by ranks", "sort unique lower_bound", "compress two arrays together", "compress interval endpoints", "dense rank", "index by value is too big", "offline queries need ranks", "rank of an element", "count the numbers smaller than x", "map values to 0..k-1", "shrink the coordinates", "binary indexed tree needs small indices", "ties get the same rank"]
---

> [!story] The metro map
> A city has four stations at distances 7, 30, 500 and 90,000 metres from the river. A tourist map that is drawn to scale needs a sheet 90 km long, and the first three stations would be one smudge at the left end. So the transport office draws a **metro map**: the stations sit at equal spacing, in the right order, and the real distances are thrown away. It tells you which station comes after which, and nothing about how far apart they are.
>
> For most questions a rider asks ("which stop is after this one?", "how many stops between these two?") the metro map answers equally well as the scale map, and it fits on a postcard.
>
> **Coordinate compression** is making a metro map of your numbers. When a program cares only about the **order** of values and not their size, you replace each value by its place in the sorted list. 90,000 becomes 3, and the arrays you need shrink from 90,001 cells to 4.

Suppose a problem supplies 200,000 values as large as `10^18`. Even a billion four-byte counters would need four billion bytes. A counter for each distinct value uses at most 800,000 bytes for the counters themselves. Keep the sorted original keys separately so you can translate between values and ranks.

### The picture: from real distances to metro stops

> [!picture] A metro map
> A scale map has each station at its real distance, so the gaps between stations vary widely. A metro map keeps only the order: stop 0, stop 1, stop 2, stop 3. If two lines share a station, it is one stop with one number. To use the map you need a way to convert in both directions: from a real distance to a stop number (look up the station), and from a stop number back to a real distance (read it from the list).
>
> | On the maps | In the program |
> |---|---|
> | the real distances 7, 30, 500, 90,000 | the original values |
> | the list of distinct stations in order | `sort` then `unique`: the vector `values` |
> | the stop number of a station | its rank: `lower_bound(values, v) - values.begin()` |
> | the real distance of stop k | `values[k]` |
> | two stations at the same place | equal values: they share a rank |
> | a tourist who needs the real distance between stops | something the ranks have thrown away |

![Four values 7, 30, 500 and 90000 drawn at their real positions, and below them the four stops 0, 1, 2 and 3 at equal spacing, joined by dashed lines.](img/metro.svg)

### The idea in plain words

Suppose a problem gives you n numbers and asks only things such as "which is larger", "how many are smaller" or "how many are between", never "how far apart". Then the exact values are noise. What matters is the order. Compression has three steps:

1. **Copy** the values into a vector and **sort** it.
2. **Remove duplicates** from the sorted copy with `unique`. Now you have the distinct values, in order. Call this vector `values`.
3. **Look up** each original value with `lower_bound` in `values`. The position it returns is the **rank**: 0 for the smallest, 1 for the next, and so on. Equal values get the same rank.

After this, a value v with rank r can be used as an index into an array of size `values.size()`, and an array element at index r stands for the value `values[r]`.

### A tiny example by hand

Take the six numbers 500, 30, 500, 7, 90000, 30. The program printed each stage:

{{trace: LNG-18/compress.trace.md}}

The sorted copy has the repeated values together. `unique` squeezes each run into one value, leaving 7, 30, 500, 90000. The last table shows what `lower_bound` finds for each original value: 500 is at index 2, 30 at index 1, 7 at index 0 and 90000 at index 3. The array 500, 30, 500, 7, 90000, 30 has become 2, 1, 2, 0, 3, 1. The order of every pair of values is unchanged: whenever one original is smaller than another, its rank is smaller too.

### The precise version

**The recipe as a function.**

{{code: LNG-18/snippets.cpp region=compress}}

`distinctSorted` is a second result: the list that turns a rank back into the original value. The function uses `erase` with `unique`, because `unique` only moves the distinct values to the front and returns the new end; it does not shorten the vector. The erase is what removes the leftover tail.

**Two arrays, one numbering.** If a problem has two arrays and you need to compare values **across** them, they must share one list, or equal values would get different ranks.

{{code: LNG-18/snippets.cpp region=compress-both}}

Compress separately, and an element 7 in the first array and a 7 in the second can get ranks 0 and 3. Put both into one list first, as the function does.

**Interval endpoints.** For a problem about intervals [l, r), only the endpoints matter. Compress the endpoints into a short list, and work on an array indexed by position in that list.

{{code: LNG-18/snippets.cpp region=compress-intervals}}

With `pts` sorted and distinct, the gap between stop k and stop k + 1 has real length `pts[k+1] - pts[k]`. If a question is about lengths, remember to read the real distances back from `pts`, not to use the ranks as lengths.

**How many values are smaller than x?** Keep the **sorted copy with duplicates** (not the unique one). Then `lower_bound(sorted, x) - sorted.begin()` is the count of elements smaller than x, even when x itself is not in the list. This is a different question from the rank, and mixing them up is a common slip: the rank counts **distinct** values below, and this counts **elements**.

**Compressing strings and other keys.** The recipe does not care about the type. For a list of words, `sort` and `unique` give the distinct words in alphabetical order, and `lower_bound` gives each word's number. Afterwards a `vector<int>` of counts indexed by that number replaces a `map<string,int>`, and a lookup is a binary search on a short list, not a hash of a long string. This pays off when the same keys are used many times, because you pay for the string comparisons once, during the ranking.

**Dense ranks, strict ranks and ties.** The ranks above are **dense**: equal values share one rank and there are no gaps. Other conventions exist (give each equal value the lowest, or highest, or an average place). Read the statement and choose the one it describes.

### Why it works

The sorted distinct vector `values` is strictly increasing. `lower_bound(values, v)` returns the first position whose value is not smaller than v. When v is one of the values, that position holds exactly v, so the rank is the index of v. The rank map is strictly increasing: if u < v then the index of u is less than the index of v, since `values` is sorted. And equal values have the same index, since there is one cell per distinct value.

So ranking **preserves order and equality**, and that is all the problem asked for. Any statement that depends only on "is a smaller, equal or larger than b" gives the same answer on ranks as on the originals. It fails for a statement that uses the **difference** or the **sum**: these are not preserved.

**Cost.** The sort takes O(n log n), `unique` takes O(n), and each `lower_bound` takes O(log n), so the whole recipe is O(n log n).

**Check on the tiny example.** 7 < 30 < 500 < 90000 became 0 < 1 < 2 < 3. The two 500s became two 2s, the two 30s two 1s. Every comparison among the six numbers has the same result before and after.

### What it costs

| Step | Time | Memory |
|---|---|---|
| sort the copy | O(n log n) | n |
| `unique` and `erase` | O(n) | none extra |
| rank of one value (`lower_bound`) | O(log n) | none |
| value of one rank (`values[r]`) | O(1) | none |
| an array indexed by rank | O(1) per access | k cells, k ≤ n |

A map from value to rank is an alternative: it gives O(log n) per lookup too, and one more line of code per use. The sorted vector uses less memory, about 4 bytes per value, against about 40 per map entry.

### Example problem E1: ranks and counts

> **Problem.** You get n numbers. First print the dense rank of each, where the smallest value has rank 0 and equal values share a rank. Then answer q queries. Each query gives a number x, which may or may not be in the list. Print how many of the n numbers are smaller than x.
>
> Limits: n and q up to 2·10^5, values between −10^9 and 10^9.

**Plan.**
1. Sort a copy, remove duplicates, and rank each value with `lower_bound` on the distinct list.
2. For the queries, use a second copy that is sorted but **keeps** duplicates. The number of elements smaller than x is the position `lower_bound` returns in that list.
3. The ranks and the counts answer different questions, so use two different lists.

{{code: LNG-18/squash.teach.cpp region=solve}}

`compress` uses the global `values` as the distinct list. `countSmaller` takes the list that keeps duplicates. Take the six numbers 500, 30, 500, 7, 90000, 30 and the query x = 500. The right answer is 3 (the two 30s and the 7). If you wrongly passed `values`, the answer would be 2, the rank of 500. A brute-force test catches this kind of mix-up at once.

The program was checked against a brute-force program that, for each number, counts the smaller distinct values directly, and, for each query, counts the smaller elements directly. It ran on 1,000 random small inputs and 6 hand-made inputs. The hand-made ones include a single number, all numbers equal, a decreasing run, the two extremes plus and minus 10^9, and a query below everything and above everything.

**Cost.** O(n log n) for the sort and O((n + q) log n) for the lookups. About 4·10^5 × 18 = 7 million steps.

**Contest version.** Uses a `map<int,int>` to give ranks (first appearance in sorted order gets the next number), and the same sorted copy for the counts.

{{code: LNG-18/squash.contest.cpp region=snippet}}

It passed the same tests. The `map` version has one pass fewer to write and more memory; the vector version is faster and is the one to learn.

### Where the picture breaks

- **A metro map loses distances.** If the problem asks about differences, sums or lengths, ranks are not enough. Keep the `values` list and read real numbers back when you need them.
- **A map can be drawn once.** Compression is **offline**: you need all the values before you can rank any. If the numbers arrive one by one and each answer is needed at once, you cannot compress in advance. Use a `map` or `set` instead, or read all the input first.
- **Two lines share a station.** If two arrays are about the same thing, compress them together, or the stations get different numbers on different maps.
- **Metro stops are whole numbers.** If an interval ends between two stops, you may have to include a point between them. A common fix is to add `x + 1` or `x - 1` to the list of points, when the problem treats a point as a unit.

### Mistakes and misconceptions

> [!watch] Forgetting erase after unique
> `unique` does not shrink the vector. Without `erase(unique(...), end())` the tail holds leftover copies and `values.size()` is wrong. Smallest test: the vector 5, 5.

> [!watch] `lower_bound` on a list that is not sorted
> In `{5, 1, 9}` you look for 1. The search looks at the middle, goes to one side and returns some position, without any message. Ranks are then wrong, and sometimes equal. First `sort`, then `unique`, then search.

> [!watch] Compressing two lists separately
> Shops at 3 and 8, customers at 5 and 8. In the first list 8 has the rank 1, in the second one too, but 5 gets 0 like the shop at 3. The comparison says "same place". Put **all** values into one list before giving ranks.

> [!watch] Using ranks as distances
> The stops 10, 11 and 500 have the ranks 0, 1 and 2. The rank distance is 1 both times, the real one 1 and 489. Ranks keep only the order. For lengths go back: `values[b] − values[a]`.

> [!watch] Mixing dense ranks and counts
> The rank of x is the number of **distinct** values below x. The count of smaller elements includes repeats. Use the list with duplicates for counts.

> [!watch] Throwing the original values away
> At the end the rank 4 is the answer, and you print 4. The task wants the value, for example 720. Keep the sorted list of values: `values[4]` leads back.

> [!watch] Off by one with an index of size k
> An array indexed by rank needs `values.size()` cells, ranks 0 to size − 1. Fenwick-style code that counts from 1 needs size + 1 cells and rank + 1.

### Check yourself

**1. Predict the output.**
The input is 40, 10, 40, 20. What are the dense ranks?

<details class="answer">
<summary>Show answer</summary>

Sort and remove duplicates to get `[10, 20, 40]`. The zero-based positions are 0, 1 and 2. Looking up the original sequence gives `2, 0, 2, 1`. Both copies of 40 get the same id. The gap of one rank between 20 and 40 represents a numerical gap of 20.

</details>

**2. Find the bug.**
A student writes `sort(v.begin(), v.end()); unique(v.begin(), v.end());` and then uses `v.size()` as the number of distinct values. For 5, 5, 7 the program prints 3. Why, and what is the fix?

<details class="answer">
<summary>Show answer</summary>

`unique` moves the distinct values to the front but does not change the size. Fix: `v.erase(unique(v.begin(), v.end()), v.end());`. Then `v.size()` is 2.

</details>

**3. Count or rank?**
For the numbers 10, 10, 20, 30, what is the rank of 30, and how many numbers are smaller than 30?

<details class="answer">
<summary>Show answer</summary>

The rank of 30 is 2 (the distinct values below are 10 and 20). The count of numbers smaller than 30 is 3 (10, 10 and 20).

</details>

**4. Complexity.**
You have n = 2·10^5 values up to 10^9. What does an array indexed by value cost, and what does the compressed array cost?

<details class="answer">
<summary>Show answer</summary>

An array of 10^9 + 1 ints needs about 4 GB, which no judge allows. The compressed array has at most 2·10^5 cells, about 800 KB. The compression itself costs O(n log n), under 4 million steps.

</details>

**5. Both arrays.**
Two arrays a = [5, 9] and b = [9, 100] must be compared across arrays by value. A student compresses each array alone and gets a = [0, 1], b = [0, 1]. What is wrong?

<details class="answer">
<summary>Show answer</summary>

The 9 in `a` has rank 1 and the 9 in `b` has rank 0, so equal values look different, and the 5 and the 9 in `b` look the same as in `a`. Compress the combined list 5, 9, 100: then a = [0, 1] and b = [1, 2].

</details>

**6. When not to compress.**
A problem reads the numbers one by one and must print an answer after each one. Why does the three-step recipe not apply directly?

<details class="answer">
<summary>Show answer</summary>

The recipe needs to see all values before it can rank any, because the rank of a value depends on all the others. With online input, use a `set` or `map`, or read the whole input first if the judge allows it.

</details>

### Variants and extensions

- **Compress with the neighbours.** For some interval problems, add x − 1 and x + 1 for each endpoint x, so that the gaps between points get a stop of their own.
- **Compress strings or pairs.** The same recipe works for any type with `<` and `==`.
- **A hash map to rank.** `unordered_map<int,int>` from value to rank also works, with the cautions of [[LNG-18.06]].
- **Compression and indexed trees.** A Fenwick tree or a segment tree needs small indices. Compression turns 10^9-valued points into the 1 … k that the tree wants. Those structures come in [[DS-07]] and [[DS-08]].

### What to practise next

- **Drill 1:** compress 100, 5, 100, 70, 5 by hand, then check with a program.
- **Drill 2:** write `compressTogether` from memory and test it on a = [5, 9], b = [9, 100].
- **Drill 3:** change the ranks to **strict** ranks where equal values get the lowest place of their group (1, 1, 3 for 5, 5, 7), and say which line changes.

### Quick recap

- Compression keeps the **order** of values and drops the sizes. Use it when only comparisons matter.
- Recipe: copy, `sort`, `erase(unique(...))`, then rank with `lower_bound`.
- Equal values share a rank. Ranks run from 0 to k − 1.
- Compress several arrays or intervals together if you compare across them.
- Use the list with duplicates to count elements smaller than x.
- The cost is O(n log n) and the result lets you index arrays of size k, not 10^9.
