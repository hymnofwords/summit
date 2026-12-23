---
id: SRT-01.07
title: "When to use which sort"
level: L2
hard: false
prereqs: [SRT-01.06]
cues: ["which sort to use", "std::sort", "stable_sort", "nth_element", "partial_sort", "counting sort or sort", "sort the indices", "check that a sort is correct", "is_sorted", "is_permutation", "sort and keep the original positions", "choosing a sorting tool", "stable or not", "do I need to sort at all"]
---

### Seven algorithms, four tools

By now you have met seven ways to sort: bubble, insertion, merge, quick, counting, radix, and a theory about the limit. Which one do you reach for when a problem says "sort"?

The honest answer for almost every contest problem is `std::sort`. The next most common answers are `std::stable_sort`, counting sort, and `std::nth_element`. The rest, bubble, insertion, plain merge and plain quick sort, are written by hand in only a few special cases (a **counting inversions** task, a custom merge, or a restricted environment). This section turns the earlier ideas into a short decision procedure, and shows how to check that your sorting code is right.

Before you pick a sort, ask the question that saves the most time of all: **do I need the whole sorted order, or only part of it?** Many problems ask only for the smallest value, the median, the ten largest, or the number of distinct values. Those do not need a full sort.

> [!picture]
> **Everyday picture: choosing how to travel.** To cross the road you walk. To go across town you take a bike or a bus. For a long trip you take a train. For another continent you fly. Nobody takes a plane to buy milk, or walks to another country. The right vehicle depends on the *distance* and on special needs (a wheelchair, a heavy load), and you decide in a second. Sorting is the same: the right tool depends on the *size and kind of the data* and on a few special needs, such as keeping ties in order.
>
> | On the road | In sorting |
> |---|---|
> | walking | insertion sort, for a handful of values or nearly sorted data |
> | a bus that goes everywhere | `std::sort`, the general default |
> | a bus that keeps your seat order | `std::stable_sort`, when ties must keep their order |
> | an express train on one line | counting or radix sort, for small whole numbers |
> | asking only "which is the middle one?" | `nth_element`, no full sort needed |
> | the first ten places in a race | `partial_sort`, only the leaders in order |

![A chart of four questions with the tool each one points to. If the values are small whole numbers, use counting sort. If only the middle or k-th value is needed, use nth_element. If equal items must keep their order, use stable_sort. Otherwise use sort.](img/toolbox.svg)

### The idea in plain words

Ask these questions, in this order. Stop at the first yes.

1. **Are the values small whole numbers** (a range up to a few million, much like `n`)? Use **counting sort**, or a frequency array if you need only the counts. It is linear ([[SRT-01.05]]).
2. **Which positions do you need?** For a single rank `k` from 1 to `n`, use `nth_element` at index `k − 1` for linear average time. To get the smallest `k` in sorted order, use `partial_sort` with the middle iterator at index `k`. A partition alone leaves the prefix unordered ([[SRT-01.04]]).
3. **Must equal items keep their original order?** Records sorted by one key, with ties in input order. Use `stable_sort` ([[LNG-15.05]]).
4. **Otherwise**, use `std::sort`. It is `n log n` in the worst case, sorts in place, and is very fast in practice.

And two more tools for special needs:

- **The data is nearly sorted, or tiny.** Insertion sort is fine and is what the library uses inside. You rarely write it yourself.
- **You need the number of inversions, or you are merging sorted lists.** Write the merge by hand ([[SRT-01.03]]) or use `std::merge`.

### The precise version

The first difference to see is **stability**. Sort tickets by priority only, and watch what happens to tickets with equal priority:

{{code: SRT-01/chooser.cpp region=stable-vs-unstable}}

With `stable_sort`, tickets of equal priority stay in arrival order. With `sort`, they may not. In the trace, on 40 tickets with three priorities, `stable_sort` kept the arrival order inside every priority, and `sort` did not. If the order of ties matters to the answer, a plain `sort` is a bug that appears only on some inputs: for a short array, many implementations happen to keep the order, which hides the problem until a larger test.

The second difference is **how much work** you ask for:

{{code: SRT-01/chooser.cpp region=small-range-and-selection}}

`sortSmall` is counting sort. `medianOf` requires a nonempty vector and calls `nth_element` on a copy. At index `n / 2` it gets the upper middle value for even `n`. On `[1, 3, 7, 9]` that gives 7. If the statement wants the average of the two central values, the answer is 5. The program checks its selected rank against a full sort.

Here is the work, counted in comparisons, for `n = 200,000` values on the compiler used to make these notes:

{{trace: SRT-01/chooser.trace.md}}

The row for counting sort shows 0 comparisons: it never compares, and does `n + 100` steps. Sorting the same small-range values with `std::sort` took about 3.3 million comparisons. For the middle value only, `nth_element` made 627,654 comparisons, about a sixth of what a full sort made (4.2 million). `partial_sort` for the ten smallest values made about 200,000, which is close to `n`: it needs one look at each value, plus a little. The numbers for `sort` and `stable_sort` depend on the library version, so treat them as the right size, not as exact. Both are near `n log₂ n`, which is about 3.5 million.

### Example 1 · Sort the positions, not the values

Often you need the sorted order *and* the original positions. "The ranks of the values," "which person is the tallest," "the order of the indices that would sort the array." Do not sort the values and then try to look them up again. Sort the **indices** with a comparator that looks the values up:

{{code: SRT-01/snippets.cpp region=index-sort}}

Here `order[0]` is the position of the smallest value, `order[1]` of the next smallest, and so on. The tie rule `x < y` compares positions when the values are equal, so equal values come out in their original order, and the sort is stable by construction even though `std::sort` is not. The original array is not changed. For `3 1 3 2 1`, the order is positions `1 4 3 0 2`: the two 1s at positions 1 and 4, the 2 at position 3, the two 3s at positions 0 and 2. The program asserts this.

The same trick sorts several arrays in step, such as names and ages: sort the index array by age, then read names through it. It is also the way to compute the **rank** of each value: `rank[order[k]] = k`.

### Example 2 · Checking that a sort is correct

When you write a sort yourself, or a custom comparator, test the result. A sorted output is correct when two conditions hold. It must be **in order**, and it must contain **exactly the same values** as the input. Checking only the order is a trap: a function that returns an empty vector, or one that drops a value, passes it.

{{code: SRT-01/snippets.cpp region=sort-check}}

`is_sorted` checks the order. `is_permutation` checks that the result has the same values as the original, with the same multiplicities. The program tries a correct result, a result that is in order but has a wrong value, and a result with right values in the wrong order, and the check catches both bad ones.

This fits in a loop with random small inputs, the stress-test method of [[CON-03.07]] and [[SRC-01.07]]: generate a small random array, run your sort, run the check, and print the array if it fails. For a custom comparator the same loop is the fastest way to find the bug of a comparator that breaks the strict ordering rule ([[LNG-15.04]]).

### Example 3 · Sorting is a tool, not a goal

The best sort is sometimes no sort. The earlier sections suggest four shortcuts, and a quick check of each can save time and bugs.

- **Only the extremes.** The minimum and maximum need one pass: `min_element`, `max_element`. No sort.
- **Counting duplicates, or the most common value.** A frequency array or a `map` counts in one pass. Sorting also works (equal values sit together), but it costs `n log n`.
- **Is it sorted already?** One pass with `is_sorted`. If the input is guaranteed sorted, do not sort it again.
- **Keep a collection sorted as values arrive.** A `multiset` inserts in `log n`, and an insertion into a sorted vector is fine for a few thousand values ([[SRT-01.02]]).

On the other side, there are tasks where sorting first turns a hard problem into an easy one: finding two values with a given sum, merging overlapping intervals, grouping equal items, matching the smallest with the smallest. That is the subject of the next article, on sorting and greedy methods ([[GRD-01.01]]).

> [!why]
> **Why start with the library sort?** For a range of n elements, `std::sort` guarantees `O(n log n)` comparisons in the worst case. A common implementation starts with quick sort, switches to heap sort if recursion goes too deep and uses insertion sort for small ranges. The library can choose the details. Spend your time choosing the key, checking ties and deciding whether you need the whole range sorted.

### What it costs

| Tool | Time | Extra memory | Stable |
|---|---|---|:---:|
| `std::sort` | `O(n log n)` worst case | typically `O(log n)` stack | no |
| `std::stable_sort` | `O(n log n)` with a buffer, up to `O(n log² n)` without | up to `O(n)` | yes |
| `std::partial_sort` (first `k` sorted, `k ≥ 1`) | `O(n log(k + 1))` | typically an in-place heap | no |
| `std::nth_element` | `O(n)` on average | implementation-dependent, plus `O(n)` for the example’s copy | no |
| counting sort | `O(n + m)` for keys in `[0, m)` | `O(m)` counts, plus `O(n)` output for stable records | yes (stable record version) |
| insertion sort | `n + inversions` | none | yes |
| `std::merge` | `n + m` | the output | yes |

For `10⁶` values, `n log₂ n` is about 20 million. For `10⁷`, it is about 233 million. A comparison of two long strings can cost much more than a comparison of two integers, so time a representative input when the limit is tight ([[CPX-01.03]]).

### Where the picture breaks

Choosing a vehicle is a good picture of choosing a tool. It differs from sorting in four ways:

- **A journey has one distance.** Your data may have several features at once, such as small keys and a need for stability, and then two rules apply.
- **A taxi is always available.** `std::sort` is the taxi, and for general values it is always good enough. There is no rush-hour penalty for choosing it.
- **You pay for the fare.** In the program, the cost of a bad choice is not money but wrong answers (an unstable sort) or a time limit (a quadratic sort).
- **Travellers can switch half way.** An algorithm can switch too: the library switches to insertion sort in small ranges. You do not do this yourself.

### Common mistakes

> [!watch]
> **Using** `sort` **when ties must keep their order.** Symptom: correct on small samples and wrong on large tests. Cause: `sort` is not stable, and short arrays often look stable. Fix: `stable_sort`, or a comparator that breaks ties by position.

> [!watch]
> **Sorting everything for one value.** Symptom: the code is correct and slow. Cause: `sort` when `nth_element` or `min_element` would do. Fix: ask how much of the order you really need.

> [!watch]
> **Counting sort with a large range.** Symptom: *Memory limit exceeded*. Cause: a count array of a billion cells. Fix: use `sort` unless the range is a few million at most.

> [!watch]
> **Checking only the order of the output.** Symptom: a broken sort that passes your test. Cause: not checking that the values are the same. Fix: `is_sorted` and `is_permutation` together.

> [!watch]
> **Sorting the values and losing the positions.** Symptom: you cannot say which original item is which. Cause: sorting a copy of the values. Fix: sort the indices, or sort pairs `(value, index)`.

> [!watch]
> **A comparator that breaks the ordering rules.** Symptom: a crash or an endless loop inside `sort`. Cause: using `<=` or inconsistent rules. Fix: `<` only, and consistent ([[LNG-15.04]]).

> [!watch]
> **Writing your own sort in a contest.** Symptom: twenty minutes gone, and a crash on equal values. Cause: the wish to show the algorithm, although nobody asks for it. Fix: `std::sort` is tested and fast. Write a sort yourself only when you need something from inside it, such as the number of inversions.

### Check yourself

1. **Q1:** You need the median of 10⁶ values. Which tool, and why?

<details class="answer">
<summary>Show answer</summary>

First check the definition. For one million values, `nth_element` at zero-based index 500,000 gives the upper median. The largest value in the preceding half is the lower median. If you need their average, widen before adding and divide by `2.0`. Selection plus one scan takes linear time on average.

</details>

2. **Q2:** Which tools are stable?

<details class="answer">
<summary>Show answer</summary>

`stable_sort`, insertion sort, merge, and the record version of counting sort. `std::sort`, quick sort, `nth_element` and `partial_sort` are not.

</details>

3. **Q3:** Values are whole numbers from 0 to 1,000 and `n = 10⁶`. How would you sort them, and what does it cost?

<details class="answer">
<summary>Show answer</summary>

Counting sort with 1,001 counters. It costs about `n + 1,001` steps, far below `n log n`.

</details>

4. **Q4:** What two things must a correct sort result satisfy?

<details class="answer">
<summary>Show answer</summary>

It must be in order, and it must contain exactly the same values as the input.

</details>

5. **Q5:** How do you sort `n` names by age and keep each name with its age?

<details class="answer">
<summary>Show answer</summary>

Sort an index array by age, breaking ties by index, and read names and ages through the sorted indices. Or sort a vector of pairs `(age, name)` and make sure the tie rule is what the problem asks.

</details>

6. **Q6:** Values arrive one after another, and after each one you must print the smallest so far that has not been removed. Do you sort again each time?

<details class="answer">
<summary>Answer</summary>

No. Sorting after each of 10⁵ values is far too much work. A `priority_queue` keeps the smallest on top and takes about `log n` steps per change.

</details>

### Variants and extensions

- **Sorting by several keys.** One comparator with a chain of tests, or stable passes from the least important key to the most important, as in radix sort.
- **Sorting a few huge records.** Sort pointers or indices, not the records, to avoid copying.
- **External sorting.** Data that does not fit in memory: sort chunks, then merge them.
- **Parallel sorting.** Libraries can sort on several cores, through execution policies.
- **Sorting networks.** A fixed sequence of compare-and-swap steps for very small `n`, used in hardware and some SIMD code.
- **Radix sort in practice.** For millions of 32-bit keys, a hand-made radix sort can beat `std::sort`, a trick used in speed-critical code.

### What to practise next

- **Drill 1:** list five old problems where you used `sort`, and for each say whether a lighter tool would have done.
- **Drill 2:** write a function that returns the rank of each value in an array (equal values get equal ranks), using an index sort.
- **Drill 3:** build a small test harness: a random array generator, your sort, and the `isCorrectSort` check, run for a thousand rounds.

### Quick recap

- Ask: do I need the whole order? If not, use `min_element`, `nth_element` or `partial_sort`.
- Small whole numbers: counting sort. Ties must keep their order: `stable_sort`. Otherwise `std::sort`.
- Insertion sort for tiny or nearly sorted data, merge for two sorted lists and for counting inversions.
- Sort indices when you need the original positions, with ties broken by position.
- Check a sort with `is_sorted` and `is_permutation` together, on many small random inputs.
- A comparison sort of `10⁶` values fits one second. The count is about `n log₂ n` comparisons.
