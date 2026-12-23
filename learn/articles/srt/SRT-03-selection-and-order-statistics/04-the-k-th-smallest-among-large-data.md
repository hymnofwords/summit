---
id: SRT-03.04
title: "The k-th smallest among large data"
level: L4
hard: false
prereqs: [SRT-03.03]
cues: ["the k-th smallest among large data"]
---

> [!story] The queue of readings that never stops
> A bridge sends a weight reading for each vehicle that crosses. An engineer needs the hundredth smallest reading from today's stream. The device can store a few hundred numbers, but there may be ten million vehicles over a long observation period.
>
> A vector holding ten million 64-bit readings uses about eighty million bytes before any other storage. The device may have far less memory. Quickselect needs an accessible range to partition. How do we keep the evidence for a rank when we cannot keep all the readings?

### The picture

> [!picture] The hundred places on a low-price shelf
> Imagine a shop with room for one hundred labels on its shelf. Only the hundred cheapest labels seen so far belong there. Keep track of the most expensive label currently on the shelf. When the next price is cheaper than that label, replace the expensive label. Otherwise the newcomer cannot improve the shelf.
>
> | At the shelf | In the algorithm |
> |---|---|
> | available places | requested rank k |
> | labels already kept | up to k smallest values observed |
> | the most expensive kept label | top of a max-heap |
> | replacing a label | pop then push |
> | the final most expensive kept label | kth smallest value |

![The heap retains the smallest k readings, and the largest of them forms the boundary for future arrivals.](img/heap.svg)

### The idea in plain words

Keep only the requested number of smallest readings. Until the container is full, insert every reading. Once it holds enough readings, compare each newcomer with the largest kept reading. If it is smaller, replace that largest reading. After the last input, the largest kept reading is the requested order statistic.

### A tiny example by hand

We want the third smallest from the stream 8, 2, 6, 4, 1, 9, 4. Keep three readings in a max-heap, which is a container exposing its largest stored value. For the hand trace we will arrange the kept values in increasing order for readability. The actual heap is not required to store its elements in that order.

| New reading | Kept values for illustration | Largest kept value | Decision |
|---|---|---|---|
| 8 | 8 | 8 | insert |
| 2 | 2, 8 | 8 | insert |
| 6 | 2, 6, 8 | 8 | insert |
| 4 | 2, 4, 6 | 6 | replace 8 |
| 1 | 1, 2, 4 | 4 | replace 6 |
| 9 | 1, 2, 4 | 4 | discard |
| 4 | 1, 2, 4 | 4 | discard an equivalent value |

> [!pause] Why can we discard the final 4?
> Suppose the engineer cares only about the value at rank three. Would keeping the new 4 instead of the old one change that value?

No. The three smallest values can include either copy of 4. If the engineer cares about the earlier crossing's identity, we need a tie rule. The comparison can use a pair consisting of the reading and its time index. This gives each vehicle a place in the order while keeping the same heap approach.

### Verification trace

The finished program gives the same result for the example, as this table shows.

{{trace: SRT-03/4.trace.md}}

### The precise version

A priority queue in C++ gives an efficient way to retrieve the largest item and remove or insert elements. The default ordering of priority_queue for ordinary numbers is a max-heap. Internally it maintains a heap property rather than a full sorted order. Refer to the heap material in the data structures track if the parent-child relationship is unfamiliar.

Read n and k first, where 1 <= k <= n. Then read exactly n values. If the heap contains fewer than k values, insert the next one. Otherwise examine its top. If the next value is strictly smaller, remove the top and insert the smaller value. If the next value is equal or larger, leave the heap unchanged. After consuming the stream, return the top value.

{{code: SRT-03/selection.hpp region=stream}}

The function takes an input stream so that it can read the values one by one. The testing harness also constructs a memory stream, since it needs to send the same generated data to several independent selection algorithms. In your solution to a memory-limited problem, pass cin directly. Do not build a vector or a string holding all values first.

For the kth largest, reverse the heap ordering. Keep the k largest values and remove the smallest kept value whenever a larger arrival should replace it. You can use a min-heap with a greater comparator. When k is close to n and n is known beforehand, the kth smallest is also the (n-k+1)th largest. Keep the smaller of those two heap sizes if memory is the main limitation.

### Why it works

Let t be the number of readings consumed so far. The invariant states that the heap holds a multiset equal to the min(t,k) smallest readings among the first t inputs. Multiset means that duplicate values occur with their multiplicities rather than collapsing into a set.

Before any reading, the heap is empty and the claim holds. Suppose it holds before the next reading. If there are fewer than k kept values, every earlier reading is already in the heap. Adding the new reading preserves the invariant.

Otherwise, let b be the largest kept value. There are k kept values no larger than b. Every previously discarded value is at least b. If the new value x is at least b, we already have k entries no larger than x. Leaving the heap as it is keeps a correct set of the k smallest values. If x is smaller than b, replace one occurrence of b with x. Every kept value is now at most b, and every discarded value is at least b, including the removed occurrence. Thus no discarded value is strictly earlier in sorted order than a kept value. We still hold k values, so their multiset is a valid selection of the k smallest.

The induction establishes the invariant after all n readings. Since n is at least k, the heap contains exactly k readings. Its largest is the value that occupies rank k in sorted order. When equal values straddle the boundary, the choice between copies does not change this rank value.

Look back at the trace. After reading 4 as the fourth input, the old boundary was 8. Replacing 8 with 4 leaves cutoff 6. Every discarded item, in this case only 8, is at least 6. After reading 1, the new boundary is 4. The removed 6 and the earlier discarded 8 are both at least 4. Future discard decisions depend only on this boundary and the heap contents.

### What it costs

A heap of size k uses O(k) storage. Each insert or remove uses O(log k) comparisons for k greater than one. Inspecting the top is constant time. At worst every arrival after the first k replaces a value. Thus the full running time is bounded by O(n log(k+1)). Writing k+1 keeps the expression meaningful for k equal to one, where the procedure becomes a linear minimum scan.

For ten million readings and k equal to one hundred, the element array in the heap needs storage for only one hundred 64-bit numbers at its current size. The underlying vector may reserve a little extra capacity. The rough number of heap levels is seven. Many arriving values will only require one comparison with the boundary. We cannot guarantee this on every input. A stream in strictly decreasing order forces a replacement for every arrival after the heap fills.

If you can read the data twice, there may be a different option. For integer data drawn from a small known range, count occurrences. Then scan the counts in increasing value order until their cumulative total first reaches the requested rank. For a range of size U, this takes O(n+U) time and O(U) storage. The array of counts may be smaller or larger than a heap. Estimate both from the actual constraints.

For example, if the possible scores are integers from 0 to 100, a count array has 101 entries regardless of the number of people. If the values are arbitrary 64-bit integers, allocating counts for all possible values is impossible. A sorted list of distinct observed keys and their counts is another representation, but building that list costs memory proportional to the number of distinct keys.

### Example problem E1: Packed readings

Suppose the bridge uses run-length encoding. It reports sorted distinct weights and how often each occurred.

| Weight | Count | Cumulative count |
|---|---:|---:|
| 300 | 2 | 2 |
| 500 | 5 | 7 |
| 550 | 1 | 8 |
| 700 | 3 | 11 |

It asks for the sixth smallest reading. Expanding the data would produce eleven values, five of which are 500. Rank six is in the block for 500. The cumulative count before that block is two, and the cumulative count ending at that block is seven.

If we need to answer many such rank queries, build the cumulative counts once. The prefix totals are 2, 7, 8, 11. They are increasing here because each count is positive. Use lower_bound to find the first prefix total at least as large as a valid rank. The corresponding weight is the answer.

{{code: SRT-03/selection.hpp region=counts}}

The function expects matching nonempty arrays, sorted distinct keys, nonnegative counts accumulated into the prefix vector and a positive rank at most the final prefix count. Check all these conditions when reading untrusted input. A zero-frequency key can remain in the arrays. It cannot be selected by lower_bound for a positive valid rank because its prefix value equals the previous prefix value. The first qualifying prefix will occur no later than the actual positive count reaching the rank.

If some counts are very large, check whether the total fits the integer type. For values reported in billions across many machines, a signed 32-bit count may overflow. An unsigned 64-bit value is suitable if the specification guarantees totals at most its maximum. If the input can exceed that, the representation or comparison strategy must change. When answering only one query, you can avoid overflow by reducing the remaining positive rank by each count that is smaller than it, stopping as soon as a count is at least the remaining rank.

The proof is a counting argument. All keys before the selected key have a cumulative count below the rank. At least that many positions are occupied before we reach the key. Including the selected key makes the cumulative count reach or exceed the rank. Thus the desired position belongs to precisely that key's repeated block.

### Example problem E2: A rank without storing the values

A different engineer can ask the archive how many recorded integers are at most a proposed threshold. The archive may hold far more values than the program can store. The engineer needs the rank value and knows that all readings are integers between zero and one million.

Let C(x) be the count of readings at most x. If x increases, the count cannot decrease. We seek the smallest x with C(x) >= k. This is a monotone yes-or-no question, so binary search on the answer applies.

For the small readings 3, 5, 5, 8 and rank three, C(4) is one, C(5) is three, and C(6) is three. The first threshold reaching three is 5. There may be a series of thresholds with the same count. We want the first one meeting the condition.

A particularly useful application is an implicit collection. Imagine two sorted lists of nonnegative integers and the task of finding the kth smallest sum formed by one entry from each list, counting each pair. Forming every sum explicitly can be quadratic. To count sums at most x, scan the first list in increasing order and maintain a pointer to the last allowable entry in the second list. As the first entry grows, the allowable position in the second list can only move left. Add the allowable prefix lengths to obtain C(x). This count takes time proportional to the combined lengths rather than their product.

For lists 1, 4 and 2, 5, 7 the pairs give sums 3, 6, 8, 6, 9, 11. The sorted sums are 3, 6, 6, 8, 9, 11. To find rank four, try threshold 7. Only three pairs qualify. Threshold 8 allows four pairs and is the first threshold to reach four. The answer is 8. For n and m entries, the total number of pairs may be n*m, which can overflow a 32-bit integer. Use an appropriate widened type for counts and sums. Also ensure midpoint arithmetic is safe for the chosen threshold bounds.

### Where the picture breaks

The shelf illustration gives the impression that the kept items can be read in order. A heap gives efficient access to its top. It does not provide a sorted iteration guarantee. Removing every item one by one gives a sequence in heap priority order, but this destroys the heap and costs additional time. If you need all selected items, plan their output order separately.

Discarding a value also loses information. If the requested rank changes later from one hundred to one thousand, the one-hundred-place shelf cannot recover the values already discarded. The method requires a known rank or a known upper bound on which ranks will be asked.

### Mistakes and misconceptions

> [!watch] Choosing the wrong heap
> To retain two smallest values from 2, 9, 5, a max-heap exposes 9 for replacement by 5. A min-heap exposes 2, the one you want to keep.

> [!watch] Removing on every arrival
> For the smallest value from 2, 9, replacing 2 with 9 would lose the answer. Compare the incoming value to the current boundary.

> [!watch] Asking for more than there is
> The third smallest value of `7 7 3`, counted without repeats, does not exist. The heap has two elements, and its top is printed as if it were the third. Test the size first, and read how the statement counts repeats.

> [!watch] Counting unique keys instead of readings
> The third smallest from 1, 1, 9 is 9. The second smallest is 1. A set that drops duplicates has different rank semantics.

> [!watch] Using a strictly greater threshold test
> For prefix totals 2, 7 and rank 7, the selected key is at prefix total 7. A test using greater than would wrongly skip it.

> [!watch] Writing out a compressed list
> The input says "value 5, one billion times". If you insert the 5 that often, you need 4 GB. Sort the pairs (value, count), add up the counts, and stop as soon as `k` is reached.

> [!watch] Treating a changing stream rank as a static query
> Once old candidates have been discarded, a request for a larger rank may be impossible to answer. Maintain the required information for all supported operations.

### Check yourself

What is the heap boundary after reading 10, 3, 8 with k equal to two?

<details class="answer">
<summary>Retain the best two</summary>

The heap keeps 3 and 8. Its top is 8, which is the second smallest.
</details>

When n is known to be one million and k is 999,999, which small heap could you use?

<details class="answer">
<summary>Count from the other end</summary>

The value with rank 999,999 is the second largest. A min-heap with the two largest values is enough, and its top is the answer. A heap for the rank itself would hold nearly everything.
</details>

Can a heap of three values give the fifth smallest after the stream ends?

<details class="answer">
<summary>Lost candidates</summary>

No. It keeps the three smallest values. The fourth and the fifth were thrown away when they were not needed, and they do not come back.
</details>

A key has prefix total 20 and the previous prefix total is 13. Which ranks belong to it?

<details class="answer">
<summary>Read the repeated block</summary>

Ranks fourteen through twenty inclusive.
</details>

If C(x) is zero below 4, rises to three at 4 and stays three through 9, what threshold gives rank two?

<details class="answer">
<summary>First true threshold</summary>

Four. Up to 4 there are three values, below it none, so the ranks 1 to 3 all have the value 4. The numbers from 5 to 9 do not occur in the data.
</details>

Why might you need more than a 32-bit integer to count pairs?

<details class="answer">
<summary>Multiply the sizes</summary>

Two lists of 100,000 entries give ten billion pairs. Their count exceeds the signed 32-bit maximum.
</details>

### Change one thing

In the first stream trace, change k from three to two. The heap contains 2 and 8 after the first two readings. The reading 6 replaces 8, the reading 4 replaces 6, and the reading 1 replaces 4. The remaining readings are 9 and 4, neither of which is smaller than the new boundary 2. The answer is 2. Check it by sorting the seven readings. This gives 1, 2, 4, 4, 6, 8, 9.

### Variants and extensions

A weighted median treats each item as carrying a nonnegative weight. Sort the items by key and locate the first key whose cumulative weight reaches half of the total. We use the lower crossing convention for positive total weight. For integer weights this is the order statistic of the expanded multiset at rank ceil(total/2). With real weights, compare the cumulative weight to half the total directly and respect the numeric accuracy requirements. Selecting with a pivot can avoid sorting: sum weight below, equal to and above the pivot, retain the proper side, and adjust the residual target weight when moving right.

A weighted median minimises the sum of weighted absolute distances on a line. Move a proposed location slightly right. The contribution of each item to its left grows in proportion to its weight, while the contribution of each item to its right shrinks. If the right side has more than half the total weight, moving right decreases the objective. If the left side has more than half, moving left decreases it. A location with at most half the weight strictly on either side is optimal, since moving away cannot reduce the objective. There can be an entire optimal interval when exactly half the weight lies on either side of a gap. In two dimensions with separate horizontal and vertical absolute distances, choose weighted medians independently for the two coordinates.

### Quick recap

Match the method to the representation and access pattern. Heap selection supports one pass over a stream with limited storage. Prefix counts support repeated rank queries on compressed sorted keys. Monotone threshold counting supports rank queries over implicit collections. Every technique answers the same question about the first position where enough values have been counted.
