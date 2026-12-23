---
id: LNG-15.06
title: "Sort-then-scan"
level: L1
hard: false
prereqs: [LNG-15.05]
cues: ["sort then scan", "count duplicates", "unique", "erase unique", "distinct values", "closest pair", "smallest difference", "group by key", "anagram groups", "coordinate compression", "lower_bound", "adjacent elements", "run length"]
---

### Finding twins in a crowd

A hall holds 100,000 visitors, each with a ticket number. The organiser asks three questions. How many *different* tickets were scanned? Which ticket was scanned most often? Is any ticket number scanned twice, which would mean a forgery?

The slow way is to compare every ticket with every other one. That is `n²` comparisons, about `10^10` for this hall, which is far too slow. A much quicker way starts with one move: **sort the tickets**. After sorting, equal tickets stand **side by side**. Every question about duplicates now needs only a comparison of neighbours, which one walk through the list can do.

This idea is called **sort-then-scan**. It is one of the most useful patterns in contests. It turns a question about *all pairs* into a question about *neighbouring pairs*, and it replaces `n²` work by `n log n`.

> [!picture]
> **Everyday picture: a drawer of socks.** A drawer holds a jumble of socks in many colours. To count the pairs, you could take each sock and search the whole drawer for its partner. Or you could first lay out all socks in rows by colour. Now every colour forms one block. To count, you walk along the rows once. A change of colour means a new block, and the length of each block tells how many socks of that colour you own.
>
> | At the drawer | In C++ |
> |---|---|
> | Laying out socks by colour | `sort(a.begin(), a.end())` |
> | One block of equal socks | a **run** of equal values |
> | Walking along the rows | a single loop with two positions `i` and `j` |
> | "New colour starts here" | `a[j] != a[i]` |
> | Block length | `j − i` |
> | Throwing away extra socks of a colour | `unique` and `erase` |
> | Searching the drawer for each partner | the slow `n²` way |

![The sorted list 1, 1, 2, 3, 3, 3 split into three blocks of lengths 2, 1 and 3](img/blocks.svg)

### The idea in plain words

If a list is sorted, then two equal values can only be separated by values that are also equal to them. So **equal values always form one unbroken block**. You never have to search for a partner: it is right next to you.

The same fact helps for nearness. If you want the two values that are closest to each other, you only need to look at neighbours in the sorted list. A value in between would be even closer.

So the plan has two steps. First sort. Then walk through the sorted list once and answer the question with what you see at the neighbours.

### The precise version

The most common walk goes through the blocks of equal values. Two positions do the work. `i` marks the start of a block. `j` runs forward while the value stays the same. When `j` stops, the block is `[i, j)`, and its length is `j − i`. Then the next block starts at `j`.

{{code: LNG-15/snippets.cpp region=runs}}

The outer loop has no `++i`. The line `i = j` moves to the start of the next block. Each element is visited once by `j`, so the whole walk takes `O(n)` steps, although it looks like a loop inside a loop.

Here is the walk for `{3, 1, 3, 2, 3, 1}`. After sorting, the list is `{1, 1, 2, 3, 3, 3}`:

{{trace: LNG-15/runs.trace.md}}

The first block starts at `0` and `j` stops at `2`, because `a[2]` is `2`. So the value `1` occurs twice. The next block starts at `2`, and so on. The answer is `(1, 2)`, `(2, 1)`, `(3, 3)`: the value, then how often it occurs.

An empty list works too. The outer loop never runs, and the result is empty.

### Example 1: how many different values?

Count the distinct tickets and find the most common one. Both come from the same walk. Count one for each block to get the number of distinct values. Take the largest block length to get the highest count.

With the result of `countValues`, the number of different values is `result.size()`, and the most common value is the one with the largest second entry. In the example, the answers are `3` different values and the value `3` with count `3`.

Often you only need the number of distinct values, not the counts. Then there is a shorter route with two library calls:

{{code: LNG-15/snippets.cpp region=unique}}

`unique` walks through a sorted range and moves the first element of each block to the front. It returns the place where the kept elements end. It does **not** shorten the vector. That is why `erase` follows: it cuts off the leftover tail. For `{4, 2, 4, 2, 9}`, the sorted list is `{2, 2, 4, 4, 9}`, and after both calls the vector is `{2, 4, 9}`. The new size is the number of different values.

`unique` removes only *neighbouring* duplicates. On an unsorted list it does very little. That is why the `sort` comes first. The two calls together, `sort` then `erase(unique(...))`, are a standard phrase worth learning by heart.

### Example 2: the two closest values

Given `n` numbers, find the smallest difference between two of them, taken from different positions. For `{10, 3, 18, 7}` the answer is `3`, from `10 − 7`.

Comparing all pairs takes `n²` steps. Sorting makes it simple.

{{code: LNG-15/snippets.cpp region=closest}}

After sorting, `{3, 7, 10, 18}`, the neighbour differences are `4`, `3` and `8`. The smallest is `3`.

Do we have to check every pair? Try `4, 4, 4`. The first and last entries have the smallest possible gap, zero, even though they are two places apart. The first two entries give the same gap. That is all we need to prove.

> [!why]
> **Why checking neighbours is enough.** Pick any two positions `i < j` in the sorted list. The next value after `a[i]` is at most `a[j]`. Subtract `a[i]` from both sides and you get `a[i + 1] − a[i] ≤ a[j] − a[i]`. So the first step towards `j` already gives a gap at least as small as the whole jump. Every pair you skip is matched or beaten by a pair you check.

The argument also covers equal values. If two numbers are equal, they end up adjacent, and their difference is `0`. That is the smallest possible, so a list with a repetition has the answer `0`.

The code takes the difference as a `long long`. Values up to `10^9` in absolute size give differences up to `2·10^9`, which does not fit in an `int`.

### Example 3: groups with the same key

Sometimes the things that should be put together are not equal as they stand, but they become equal under a **key**. The classic case is anagrams: `"listen"` and `"silent"` use the same letters. If you sort the letters of each word, both become `"eilnst"`. Words are anagrams exactly when their sorted forms are equal.

So: replace each word by its sorted form, then sort the list of forms, then walk through the blocks.

{{code: LNG-15/snippets.cpp region=anagram-key}}

For `listen, tea, silent, eat, enlist` the keys are `eilnst, aet, eilnst, aet, eilnst`. Sorted: `aet, aet, eilnst, eilnst, eilnst`. The biggest block has length `3`, so the answer is `3`.

The same trick applies whenever you want to group items that are "the same up to something": a string and its reverse, a fraction in lowest terms, a road written in both directions. Turn each item into a **canonical form** that is equal for items of the same group, and sort the canonical forms ([[LNG-14.02]] has the road example).

This is a place where a different tool could do the job: a `map<string, int>` that counts the keys. It gives the same answers. The sort-then-scan version keeps everything in one flat vector, which is quicker to write and very fast. A map is better if you must answer questions while the data is still arriving.

### Example 4: replacing big values by small ranks

A statement gives values up to `10^9`, but only `n = 10^5` of them appear. You would like to use them as array indices, which is impossible directly. The remedy is **coordinate compression**: replace each value by its **rank**, the number of distinct values smaller than it.

{{code: LNG-15/snippets.cpp region=compress}}

First copy the values, sort the copy, and remove duplicates. The copy is now the list of different values in order. For each original value, `lower_bound` finds its position in that list. That position is its rank. The smallest value gets `0`, and equal values share a rank. For `{40, 10, 40, 25}` the sorted distinct list is `{10, 25, 40}`, and the ranks are `{2, 0, 2, 1}`.

`lower_bound(first, last, x)` returns the first place in a sorted range where the element is not smaller than `x`. It does a binary search, which costs `O(log n)`. The topic on binary search explains how it works ([[SRC-03]]). For now it is a tool: "where does `x` belong in this sorted list?".

Compression keeps the order of the values. If `a < b`, then `rank(a) < rank(b)`. That is the property that matters when the problem is about order, such as counting pairs in a certain relation. You will meet this technique again with Fenwick trees ([[DS-07]]).

### Choosing the tool

| Question | Sort-then-scan | Alternative |
|---|---|---|
| Number of different values | `sort` then `unique` | `set` and `size()` |
| Counts of each value | run lengths | `map<int, int>` |
| Is there a duplicate? | any neighbours equal | `set` while reading |
| Smallest difference | adjacent differences | none as simple |
| Group by key | canonical key, sort, blocks | `map<key, vector>` |
| Values as small indices | compress | `map` from value to index |

The sorted vector is best when all the data is present at the start. A `set` or `map` is best when elements arrive one at a time and you must answer in between.

### What it costs

Sorting is `O(n log n)` and the scan is `O(n)`, so the total is `O(n log n)`. The brute-force way for the same questions is `O(n²)`. For `n = 10^5`, that is about `1.7 · 10^6` against `10^10` steps.

The memory is the vector itself, plus a copy if you must keep the original order. Keys such as sorted words add the length of the words.

### Where the picture breaks

Socks have a colour that you can see. A computer sees only the comparison. If the comparison is a poor stand-in for "the same" (for example, floating-point numbers that differ in the last digit), blocks of "equal" values fall apart. For real numbers, compare neighbours with a tolerance **in the scan**, never in the sort ([[LNG-15.04]]).

Also, laying out the socks takes a while. If you need only the *largest* count, a hash table might be faster. But for the usual contest sizes, a sort is fast enough and simpler to get right.

### Common mistakes

> [!watch]
> **Why did the size stay the same?** `unique` returns a new logical end. The prefix before it contains one element from each consecutive run of equal values. The remaining elements are valid but their values are unspecified. Cut off that tail with `auto last = unique(a.begin(), a.end()); a.erase(last, a.end());`

> [!watch] `unique` without sorting
> From `{1, 2, 1}` nothing is removed, since the two ones are not neighbours. You count 3 different values instead of 2. Sort first: `{1, 1, 2}`. If the original order matters, use a `set` of values already seen.

> [!watch]
> **A scan that reads before the start.** Symptom: wrong results or a crash for the first element. Cause: comparing `a[i]` with `a[i - 1]` at `i = 0`. Fix: start the loop at `1`, or guard with `i > 0`.

> [!watch]
> **Forgetting the last block.** Symptom: the largest group is missed when it comes last. Cause: the count is stored only when a *change* is seen, and there is no change after the last element. Fix: use the `i` and `j` walk, which closes each block, or store after the loop.

> [!watch]
> **Differences in** `int`. Symptom: negative or huge differences for big inputs. Cause: `a[i] - a[i - 1]` overflows. Fix: use `long long` for the values or the difference.

> [!watch]
> `lower_bound` **on an unsorted list.** Symptom: arbitrary ranks. Cause: binary search assumes sorted data. Fix: sort and `unique` the copy, then search in it.

> [!watch] **Differences only to one side.** Symptom: "the nearest value to `x`" is sometimes wrong. Cause: after `lower_bound` only the element found is looked at. For `{1, 6, 20}` and `x = 8` it is 20, at distance 12, but 6 is only 2 away. Fix: compare with the element before it as well, if there is one.


### Check yourself

1. **Q1:** After sorting, `{5, 1, 5, 5, 2}` becomes `{1, 2, 5, 5, 5}`. What are the block lengths?

<details class="answer">
<summary>Show answer</summary>

`1`, `1` and `3`, for the values `1`, `2` and `5`.

</details>

2. **Q2:** What does `unique` return?

<details class="answer">
<summary>Show answer</summary>

An iterator to the end of the part that keeps the first element of each block. The elements behind it are leftovers, so you cut them off with `erase`.

</details>

3. **Q3:** Why does the smallest difference of a list appear between neighbours of the sorted list?

<details class="answer">
<summary>Show answer</summary>

From any position, its next neighbour is at least as close as any value farther to the right. So one of the gaps you check must attain the minimum. In `4, 4, 4`, every gap is zero, including the one from first to last.

</details>

4. **Q4:** The ranks of `{7, 7, 3, 9}` after compression?

<details class="answer">
<summary>Show answer</summary>

`{1, 1, 0, 2}`. The distinct sorted values are `3, 7, 9`, and each rank is the position in that list.

</details>

5. **Q5:** You need to group words that are anagrams of each other. What is the key?

<details class="answer">
<summary>Show answer</summary>

The word with its letters sorted. Two words are anagrams exactly when their sorted forms are equal.

</details>

6. **Q6:** The sorted list is `{2, 4, 4, 7, 7, 7}`. How do you find the number of different values in one pass, without `unique`?

<details class="answer">
<summary>Answer</summary>

Count the first element, and then every element that differs from the one before it: 2, 4 and 7, so 3. Equal values stand next to each other, so a new value shows itself at its first place.

</details>

### Variants and extensions

- **Count one value.** On a sorted vector, `upper_bound(x) − lower_bound(x)` counts how often `x` occurs in `O(log n)`. `equal_range` gives both ends at once.
- **Find any duplicate.** `adjacent_find(a.begin(), a.end())` returns the first place where two neighbours are equal.
- **Two lists.** To find common elements of two lists, sort both and walk through them with one position in each ([[LNG-14.06]] has the merge walk). This is the idea of the two-pointer method ([[SRC-02]]).
- **Sorting events.** Many problems turn into a sorted list of events with one scan, such as the museum counts in [[LNG-14.03]].
- **Counting sort.** If values are small whole numbers, a count array replaces the sort and runs in `O(n + c)`.

### What to practise next

- **Drill 1:** read `n` numbers and print how many appear exactly once.
- **Drill 2:** read `n` numbers and print `YES` if any value occurs at least twice, without nested loops.
- **Drill 3:** solve practice problem 04, "Word families", and then rewrite the answer with a `map` to compare.

### Quick recap

- After sorting, equal values form blocks, and nearby values are neighbours.
- Walk through the blocks with two positions: `j` runs while the value stays the same, then `i = j`.
- `sort` then `erase(unique(…))` leaves the distinct values.
- Some neighbouring pair attains the smallest gap. Other pairs may tie it.
- Group things by a canonical key, such as the sorted letters of a word, and sort the keys.
- `lower_bound` on the sorted distinct values gives the rank, which compresses big values into small indices.
