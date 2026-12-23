---
id: SRT-03.02
title: "nth_element"
level: L4
hard: false
prereqs: [SRT-03.01]
cues: ["nth_element"]
---

> [!story] The middle measurement
> A wind station collects temperature readings for one week. A handful of unusually hot readings make the average a poor description of a typical reading. You want the lower median instead. If the station collects hundreds of thousands of readings, sorting is a reasonable approach, but you only need one position in that order.
>
> C++ already has a tool to do the rank work for you. The interesting part is learning exactly what it promises, so you can use the resulting vector without accidentally treating it as a sorted one.

### The picture

> [!picture] Seating at a narrow door
> You need to place one passenger at seat number five, based on height. Everybody on the left must be no taller than the passenger at seat five. Everybody on the right must be no shorter. Nobody cares which seats within the left block the shorter passengers get.
>
> | At the door | In C++ |
> |---|---|
> | the first seat | begin iterator |
> | seat five | nth iterator, begin plus four |
> | the seat beyond the final seat | end iterator |
> | shorter or equal passengers | the prefix |
> | taller or equal passengers | the suffix |
> | seating inside either block | unspecified arrangement |

![The chosen position separates a prefix that cannot exceed it from a suffix that cannot precede it.](img/nth.svg)

### The idea in plain words

The standard library rearranges the range so that the element at the requested iterator is the element that would occupy that position after sorting with the same ordering rule. It also separates the values on either side of that iterator. You can read the requested element, collect candidates from either side, or sort only a small part afterwards if the output needs it.

### A tiny example by hand

Take readings 12, 6, 10, 2, 6, 20. There are six values. Their sorted order would be 2, 6, 6, 10, 12, 20. The lower median is the third value, 6. The upper median is the fourth value, 10.

Call nth_element with the target iterator begin plus two. Predict which of these rearrangements satisfies the contract.

| Proposed range | Value at index two | All left values at most the right values? |
|---|---|---|
| 6, 2, 6, 20, 10, 12 | 6 | yes |
| 2, 6, 6, 10, 12, 20 | 6 | yes |
| 2, 10, 6, 6, 12, 20 | 6 | no |
| 2, 6, 10, 6, 12, 20 | 10 | no |

> [!pause] Why do we reject the third row?
> Its target value is correct. Look at the other guarantee, before relying on the prefix as the smallest values.

Ten stands in the prefix while six stands in the suffix. The library must prevent that. Both the first and second rows satisfy the contract. We have no right to predict which arrangement our implementation will choose. Even a library update could change its choice.

### Verification trace

The finished program gives the same result for the example, as this table shows.

{{trace: SRT-03/2.trace.md}}

### The precise version

The non-parallel overload takes three random-access iterators. The range starts at first and ends immediately before last. The iterator nth must be inside that range or equal to last. To obtain a value, it must be inside. An empty range or nth equal to last supplies no value to dereference.

For a vector with at least one element and a zero-based index k less than its size, call nth_element with begin, begin plus k and end. Read the value at index k.

{{code: SRT-03/selection.hpp region=library}}

For a custom comparison rule, supply a fourth argument comp. This rule must define a strict weak ordering. In practice this means comp(x,x) is false. If comp(x,y) and comp(y,z) are true, comp(x,z) must also be true. The equivalence relation defined by neither item preceding the other must be transitive too. The standard algorithm relies on these properties while rearranging values.

A descending order is valid. With a descending comparator, index zero gives a largest value and index k gives the value at that position in descending sorted order. If you instead use an ascending comparator for the k-th largest value and k is one-based, use index size minus k. These two conversions describe different orders but yield the same rank value for ordinary numbers.

{{code: SRT-03/selection.hpp region=quick}}

The Quickselect code from the previous lesson helps you understand the contract. It is a possible way of selecting a rank with a partition. The standard library implementation need not use this particular algorithm and may use other strategies, including a fallback when progress is poor. Your code should depend on the library guarantee.

A useful way to remember the iterator arguments is to draw a line along the positions. Put first at the left edge, last one past the right edge and nth at the place where you want the final value. If you are selecting rank one from an array, nth is first. If you are selecting its last rank, nth is last minus one. These are both valid. Passing last itself is permitted, but there is no selected element to read.

### Why it works

The specified result has two parts. First, the element at nth is the one that would appear there after sorting the entire range with the same comparator. When several elements compare equivalent, their identities may differ. Second, for each prefix item p and suffix item q, comp(q,p) must be false. That means no suffix item should precede a prefix item.

Imagine a partition algorithm that covers the requested position with an equal group, as in [[SRT-03.01]]. Each time the active region shrinks, it establishes that discarded values on its left cannot exceed the active values, and discarded values on its right cannot be smaller. When the rank falls inside an equal group, everything before it is no greater than the chosen value. Everything after it is no smaller. This is one way to obtain the stated contract.

For a custom comparator, substitute “precedes” for “is smaller than”. Equality in the partition argument becomes equivalence under the comparator. Two records can have different names yet the same score. If the comparator examines only score, it treats those records as equivalent for the purpose of arranging the vector. The proof of rank membership is unaffected. To identify a particular record, add a secondary field to the ordering.

This lets us reason about the prefix even when it is unsorted. Let k be a count, with zero less than k less than n. Call nth_element at index k. The k entries before index k are a valid choice of the k smallest values. To prove this, suppose a strictly smaller value had been left outside while a larger value was inside. That would violate the cross-boundary ordering guarantee. If a tie straddles the boundary, either choice of identical score is acceptable for a sum of scores.

There is a distinction between the selected element and the prefix count. For a rank k expressed as a one-based value, use index k-1. For a prefix containing exactly k items, use the iterator begin plus k as the boundary, provided k is less than n. If you only need the prefix, the case k equals n is already solved. Handling the empty prefix as a separate case also makes the code easy to read.

### What it costs

The ordinary overload has linear average complexity in the size of the range. This is a library-level average guarantee. It does not promise a particular number of comparisons on a particular vector or a worst-case linear bound. Do not transfer the exact pivot analysis of your own Quickselect code to an unknown library implementation.

The cost of the comparisons matters too. For integers, comparison is constant time. For long strings, a comparison can examine many characters. For records, copying and swapping may also be expensive. If you only need to arrange indices, put indices in a vector and compare the records they reference. The record storage remains in its original order but each comparison must do additional accesses. This may or may not be faster on your machine.

A million 64-bit readings occupy eight million bytes of element storage, plus vector bookkeeping. If the original order matters, copying the entire vector before selection needs another eight million bytes of elements. That copy is a linear operation. Always count it. The library interface does not specify a fixed auxiliary storage bound that you should rely on as a portable guarantee. The implementation of Quickselect in the previous lesson gives you explicit control over its own working storage.

Comparing full sort and selection is useful when designing a solution. If a problem makes a million independent rank requests on the same vector, full sorting takes O(n log n) followed by constant work per query. Running selection anew for each query can be much more expensive. For one query, selecting avoids ordering every pair of unrelated elements. For the first k elements in sorted order, selection followed by sorting the prefix costs average O(n) plus O(k log k). When k is close to n, a direct sort may be simpler.

### Example problem E1: Buying a trial batch

A shop needs exactly four sample items. Their prices are 19, 5, 17, 5, 8, 2, 15 and 3 units. The shop wants to minimise the sum of the prices. Every item is equally useful. There are no discounts.

The task is to choose the four cheapest. It does not ask for a sorted list of their prices. The sorted order would start 2, 3, 5, 5. Their sum is 15. You can obtain this without sorting the full range. Set the partition boundary at index four. Then sum indices zero through three. The value at index four itself is the fifth smallest and should not be added.

Suppose the shop needs only the most expensive item in that batch. Instead of summing the prefix, select index three. The answer is 5. Notice how the question changed the index used in nth_element. In the first version, index four marks the first excluded item. In the second version, index three is the included item you need to print.

If the shop needs no items, return zero without reading any element. If it needs every item, sum the entire vector. In the intermediate cases, use nth_element. A 64-bit sum is appropriate when a price fits in a signed 32-bit integer but the number of items may be large. For example, a hundred thousand items with price two billion have a total of two hundred trillion, far outside a signed 32-bit integer.

### Example problem E2: A leaderboard with ties

Five entrants have the following scores.

| ID | Score |
|---|---:|
| 15 | 70 |
| 3 | 80 |
| 9 | 70 |
| 8 | 90 |
| 1 | 80 |

The published rule says higher scores come first, with the lower ID first among tied scores. Find the entrant in third place.

The correct ordering is ID 8, ID 1, ID 3, ID 9, ID 15. So the third entrant is ID 3. If your comparator only considers score, both ID 1 and ID 3 compare equivalent. The third score will be 80, but the library is allowed to place either person there. That would fail the stated rule for identities.

Define the ordering in two stages. If the scores differ, the larger score precedes the smaller. If they match, the smaller ID precedes the larger. Then select index two. This comparator produces a definite order because each ID is unique. Notice why using greater-than-or-equal to compare scores would be wrong. If two scores match, each would precede the other. The ordering rule is broken.

Another trap is subtracting scores to decide their order. If a score can be close to an extreme integer value, subtracting a large negative score from a large positive score may overflow. A direct comparison of two scores avoids that arithmetic. The comparator does not need the distance between the scores.

### Where the picture breaks

The passenger story has a visible person at the separating seat. Some calls use nth equal to last. There is then no such person in the range. Also, the analogy suggests equivalent passengers might preserve their initial queue order. The library gives no stability guarantee. If a result requires stable identities among equivalent keys, add the original position to the ordering rule or use an appropriate stable algorithm.

### Mistakes and misconceptions

> [!watch] One past the rank
> For 9, 4, 1, asking for rank two means index one. Passing index two returns 9 rather than 4.

> [!watch] Reading the end position
> For three values, `nth_element(v.begin(), v.end(), v.end())` changes nothing, and `*v.end()` lies outside. That happens when "the `k` smallest" is asked with `k = n`. Treat this case separately: all elements belong to it.

> [!watch] Assuming the prefix is ascending
> For a vector with four items, the first two may be the correct cheapest pair in reverse order. Sort the prefix if the requested output needs ascending values.

> [!watch] A comparison with `<=`
> For two equal values, `5 <= 5` is true in both directions. The library assumes that this cannot happen and may run out of the array. With all values different nothing shows. Use `<`.

> [!watch] Losing the rule for ties
> Places 3 and 4 both have 80 points. The statement says "the smaller number comes first", but your comparison looks only at the points. Which one lands at the border is chance. Compare points first, then the number.

> [!watch] Expecting the old order afterwards
> After the call, `v[0]` is no longer the first input element. If you print "person 1 has 50 points", it may be another person. Work on a copy, or let a list of **indices** be arranged.

> [!watch] Adding two extreme median values before widening
> A median average of two values close to two billion overflows a signed 32-bit addition. Convert before adding, or use a safe average method suited to the type and rounding rule.

### Check yourself

Which iterator selects the lower median of ten elements?

<details class="answer">
<summary>Convert position five</summary>

Use begin plus four. The lower median is rank five when the size is ten.
</details>

Can nth_element return a fully sorted vector?

<details class="answer">
<summary>Think about allowed results</summary>

Yes. Sorting satisfies all its guarantees. It may also return an unsorted prefix or suffix, so you must never rely on that particular arrangement.
</details>

You need the sum of zero cheapest items. What should you do?

<details class="answer">
<summary>An empty sum</summary>

Return 0. "The `k` cheapest" are then no elements at all, so there is no last one to read. A call with `k − 1 = −1` would leave the array.
</details>

For ranks counted from the largest, what ascending index selects the third largest among twelve values?

<details class="answer">
<summary>Count backwards</summary>

Index 9. Of twelve values, two are larger than the third largest, so nine stand before it: `12 − 3 = 9`.
</details>

Does the prefix guarantee tell you the original indices of the selected items?

<details class="answer">
<summary>Keep identity in the data</summary>

Only if the items carry their original indices, or if you partition a vector of indices. Rearranging plain values can lose identity.
</details>

Suppose six records have the same key. Is the fourth key defined?

<details class="answer">
<summary>Key versus record</summary>

The fourth key is defined and equals the common key. Which record appears there is unspecified unless your ordering resolves ties.
</details>

### Change one thing

Replace the garage's requirement with four cheapest items printed in increasing order. Partition at index four, then sort the four-element prefix. This additional ordering costs O(k log k), where k is four here. For our prices the printed values are 2, 3, 5, 5. The other four items need never be ordered. If the required output contains original IDs, keep them attached to the prices before partitioning.

### Variants and extensions

Median calculations often require both central values when the length is even. Select the upper median at index n/2. The lower median is the maximum of the preceding prefix, because every prefix element precedes or ties the chosen value. One additional scan yields it. This avoids another selection. When the median definition is the arithmetic mean, compute the mean with a type and rounding rule consistent with the task.

Some questions ask for a list of the k smallest objects in sorted order. partial_sort is another standard library tool for that contract. It explicitly sorts the prefix and leaves the rest in an unspecified order. A heap-based implementation gives work proportional to n log k for a nontrivial prefix. Choose between it and selection followed by sorting based on the constraints and the required guarantee.

### Quick recap

Use nth_element when a mutable random-access range already fits in memory and one rank matters. Write down whether the rank is one-based or whether an iterator marks a prefix length. Trust the partition guarantee. Preserve identity and order when they matter. An unsorted group of the right values is often all you need.
