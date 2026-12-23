## The 60-second version

**Selection finds a value by its position in sorted order.** You may need the tenth cheapest price or the middle measurement. If one rank is all that matters, arranging every other value is extra work. Partition around a pivot, count the values on each side, and continue where the requested rank can still lie.

- For a mutable vector and one ordinary rank query, use nth_element ([[SRT-03.02]]).
- To understand or control partitioning, use Quickselect with a three-way partition. Its random pivot choices give expected linear time ([[SRT-03.01]]).
- When a worst-case linear guarantee is essential, choose a pivot by selecting the median of medians from groups of five ([[SRT-03.03]]).
- For a stream, keep a heap of the k smallest values and read its largest. For compressed sorted frequencies, find the first prefix count reaching the rank ([[SRT-03.04]]).

The common decision is how many entries can precede a candidate. Count duplicate entries separately. Decide whether the rank describes a value or a particular record with a tie-break before writing any code.

## Use this when

**You need one rank in an array.** A sorting solution is a reliable baseline. It can even be the most convenient solution on small inputs. Compare its O(n log n) complexity with the available time. If the constraints make full ordering costly, ask whether selection can discard the ordering work you do not need.

**You need the k cheapest objects but do not care about their order.** A partition boundary may identify the correct prefix. Summing that prefix takes another pass. If the question asks you to print the prefix in order, sort the prefix after partitioning it.

**The problem has repeated values.** A rank describes a position in a multiset. Ten copies of the smallest key fill ten rank positions. This matters in score cutoffs, duplicate weights and ties. Three-way partitioning gives a place for all equal values at once.

**The data does not fit in memory.** Keeping the k smallest values in a heap can replace storage proportional to the stream length with storage proportional to k. If n is known and k is near n, count ranks from the other end. A compressed frequency table can be even smaller when the number of distinct values is limited.

**The comparison bound matters.** Randomised selection is correct independently of how lucky its pivots are, but the work depends on them. A deterministic median-of-medians pivot gives a bound on the size of the surviving strict side. This is a stronger guarantee than expecting a helpful pivot after a few random choices.

## When you're stuck on a problem like this

1. What is the exact requested output? If it is one value, write down its one-based rank. If it is a group of items, write down how many items should be in the group. If it is an identity, identify the ordering rule.
2. Can the data be accessed in arbitrary order? In a vector you can swap two positions cheaply. A stream may supply each element once and then discard it. Choose the storage model before investigating the running time.
3. Is the collection explicit? If forming every item is too expensive, find a method to count how many would be at most a threshold. Binary search can then locate the first threshold where the count reaches the target. This works for monotone counts over integer keys.
4. Does the task require sorting within a returned group? Selection identifies a boundary. The order within the groups is unspecified. Check the output specification before returning the prefix.
5. Does the task guarantee a valid rank? If no elements exist or the rank exceeds the number of entries, a selection function cannot provide the specified value. Follow the stated rules for invalid requests.
6. Is the expected work enough? If each partition examines m elements and frequently shrinks the interval by a constant fraction, the geometric sum has linear expected size. If a pivot can leave m-1 candidates each time, a worst-case quadratic run is possible. Use the deterministic method where this distinction matters.
7. How large can the counts and sums become? A key may fit in an int while the count of all implicit pairs or sum of selected costs needs a wider type. Widen before multiplying and adding.
8. Will the array be queried again? If many ranks are needed from the same immutable data, ordering once or building cumulative frequencies may save work. If the collection changes after every query, consider a data structure supporting those updates.

Try drawing the sorted positions on a line and mark the requested index. You can do this before deciding how to implement your method. Once you know which interval contains the target, the role of the partition becomes much easier to see. Work with a six-element multiset that contains duplicates. Verify the answer by sorting it by hand. That simple independent check remains useful when you test the program.

## Cheat card

| Request | Method | Cost |
|---|---|---|
| one rank | random Quickselect / nth_element | expected / average O(n) |
| guaranteed linear rank | median of medians | worst-case O(n) |
| kth smallest from stream | max-heap of k | O(n log(k+1)) time, O(k) space |
| rank in sorted frequency blocks | cumulative counts + lower_bound | O(m) setup, O(log m) query |
| many arbitrary ranks, fixed array | sort | O(n log n) setup |
| implicit integer values | monotone count + binary search | cost of one count times number of search steps |

**One-based rank r means index r-1.** For an even-length array of n values, lower median index is n/2-1; upper median index is n/2. Keep these conventions separate from the boundary index k for a prefix of length k.

With three-way partitioning, copy the pivot value and preserve the unknown interval. Below low stays smaller, from low to scan stays equal, from scan to high remains unknown, and high onward stays larger. After a swap with the right boundary, examine the incoming value at scan. Continue left when the target index is below low, continue right when the target is at least high, otherwise return the pivot.

### Book shelf

[[book:CLRS:312|CLRS chapter 9, PDF pages 312–338]] introduces extrema, expected-time selection and the worst-case linear method. Start with the definition of rank and the partition argument. Revisit its discussion of weighted medians after reading the streaming and count lesson.

[[book:ERK:53|Erickson, PDF pages 53–57]] explains deterministic selection using the medians of small groups and compares ways to form the groups. The recurrence is the part to study when you want to understand the worst-case guarantee.

[[book:ADM:524|Skiena, PDF page 524]] motivates selection through rank-based data analysis. [[book:KT:753|Kleinberg and Tardos, PDF pages 753–759]] analyses central splitters and the expected number of rounds of randomised selection. Use the proof in the first lesson to translate their terminology into the three-way partition used here.

### Practice assignment

Four problems test distinct decisions. The first tests ranks and ties. The second asks for a prefix rather than a single cutoff. The third asks you to rebuild deterministic selection. The fourth makes expanding the input infeasible. A correct sample output does not establish the running time guarantee. Explain how your program handles the maximum input before running the checker.

#### Task 01: Cutoff at the race

Read n and k, then n signed finishing adjustments. Print the kth smallest value, counting duplicates.

**Constraints.** 1 <= k <= n <= 200000; -1000000000 <= value <= 1000000000.

**Output.** Print one integer followed by a newline.

**Sample input**

```input
8 4
9 2 4 2 6 2 7 5

```

**Sample output**

```output
4
```

Eight adjustments are 9, 2, 4, 2, 6, 2, 7, 5. Rank four is 4.

<details class="spoiler">
<summary>A hint for task 01</summary>

Try the rank with equal adjustments.

</details>

<details class="spoiler">
<summary>Additional boundary cases</summary>

```input
1 1
5

```

```output
5
```

```input
6 4
5 5 5 5 5 5

```

```output
5
```

```input
4 1
8 2 1 7

```

```output
1
```

```input
4 4
8 2 1 7

```

```output
8
```

```input
3 2
-9 -2 0

```

```output
-2
```

</details>

<details class="spoiler">
<summary>Task 02: A cheap batch</summary>

Read n and k followed by n nonnegative prices. Print the sum of the k cheapest prices.

**Constraints.** 0 <= k <= n <= 200000; 1 <= n; 0 <= price <= 1000000000.

**Output.** Print one integer followed by a newline.

**Sample input**

```input
5 3
9 2 4 2 6

```

**Sample output**

```output
8
```

The three cheapest of 9, 2, 4, 2, 6 are 2, 2 and 4, so their sum is 8.

<details class="spoiler">
<summary>A hint for task 02</summary>

The boundary iterator can mark the first excluded price.

</details>

<details class="spoiler">
<summary>Additional boundary cases</summary>

```input
1 0
7

```

```output
0
```

```input
1 1
7

```

```output
7
```

```input
3 3
5 3 2

```

```output
10
```

```input
3 2
5 5 7

```

```output
10
```

```input
4 4
1000000000 1000000000 1000000000 1000000000

```

```output
4000000000
```

</details>

</details>

<details class="spoiler">
<summary>Task 03: The guaranteed cutoff</summary>

Read n and k followed by n signed values. Print the kth smallest value with a deterministic worst-case linear selection algorithm.

**Constraints.** 1 <= k <= n <= 200000; -1000000000 <= value <= 1000000000.

**Output.** Print one integer followed by a newline.

**Sample input**

```input
8 6
18 3 14 8 2 17 12 4

```

**Sample output**

```output
14
```

The sixth smallest in 18, 3, 14, 8, 2, 17, 12, 4 is 14.

<details class="spoiler">
<summary>A hint for task 03</summary>

Group the candidates and choose a representative pivot.

</details>

<details class="spoiler">
<summary>Additional boundary cases</summary>

```input
1 1
0

```

```output
0
```

```input
9 5
4 4 4 4 4 4 4 4 4

```

```output
4
```

```input
7 1
9 8 7 6 5 4 3

```

```output
3
```

```input
7 7
8 7 6 5 4 3 2

```

```output
8
```

```input
5 2
-9 -9 3 8 8

```

```output
-9
```

</details>

</details>

<details class="spoiler">
<summary>Task 04: Compressed crossing records</summary>

Read m and k, then m pairs of strictly increasing signed weights and positive counts. Print the kth smallest reading in the expanded multiset without expanding it.

**Constraints.** 1 <= m <= 200000; weights are between -1000000000 and 1000000000; counts between 1 and 1000000000; 1 <= k <= sum of counts.

**Output.** Print one integer followed by a newline.

**Sample input**

```input
3 6
300 2
500 5
550 1

```

**Sample output**

```output
500
```

Counts 2, 5 and 1 for weights 300, 500 and 550 put rank six in the block of 500.

<details class="spoiler">
<summary>A hint for task 04</summary>

Subtract whole blocks or search cumulative counts.

</details>

<details class="spoiler">
<summary>Additional boundary cases</summary>

```input
1 1
-3 1

```

```output
-3
```

```input
2 2
1 2
4 5

```

```output
1
```

```input
2 3
1 2
4 5

```

```output
4
```

```input
2 7
1 2
4 5

```

```output
4
```

```input
3 2500000000
1 1000000000
2 1000000000
3 1000000000

```

```output
3
```

</details>

</details>


### Where to return if you get stuck

For task 01, return to the rank conversion and three-way partition in [[SRT-03.01]]. Trace the equal block before moving any boundaries. For task 02, return to the prefix guarantee in [[SRT-03.02]] and inspect the distinction between a count and a rank. For task 03, return to the witness argument in [[SRT-03.03]], then implement the small-range case before adding the recursive representative selection. For task 04, return to the cumulative block example in [[SRT-03.04]]. Check the case where a rank exactly equals a prefix count.

Use the local Practice pack to run your own implementation. The large cases remain in the pack. Make a new example after fixing a failed test so you can check that the reasoning applies beyond the input you have already seen.
