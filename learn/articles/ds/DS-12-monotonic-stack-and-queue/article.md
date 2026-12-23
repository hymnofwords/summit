## The 60-second version

**A monotonic stack or deque keeps only candidates that may still be useful.** An older candidate can be removed permanently when a newer candidate is at least as good for every future query in the chosen scan direction. Every item enters once and leaves at most once, which leads to linear total work.

- For nearest strictly smaller or greater elements, use a stack with the correct scan direction and comparison.
- For a largest histogram rectangle, compute areas when limiting bars leave a monotonic stack. A binary grid of all-one rectangles can be processed as one histogram per row.
- For moving-window minima, use a deque. Remove expired indices from the front and dominated indices from the back.
- To implement a full FIFO queue with minimum queries, maintain two stacks that each store a cumulative minimum.
- For a DP recurrence where a moving range of preceding states supplies a min or max, maintain those states with a monotonic deque.

These methods depend on a proof of dominance or a proof of amortised transfers. They can remove nested loops without requiring a general range-query tree.

**Sums over all blocks:** count for each value how many blocks it rules, starts times ends. The same borders give the Cartesian tree ([[DS-12.06]]).

## Use this when

The task asks for the nearest earlier or later element satisfying a comparison. A backwards scan from each position can examine a large prefix again and again. A monotonic stack uses the fact that any newer, no-worse candidate makes some older candidates permanently irrelevant. The tie rule must match whether the comparison is strict.

A task asks for the maximum rectangle under adjacent bars. The limiting height is one of the bar heights. Find the largest interval that can support that height; its shorter boundaries determine width. The stack computes the relevant spans. For a grid requiring every covered cell to be one, maintain consecutive vertical heights and apply the histogram algorithm at each row.

A window moves right over an array or stream, and its minimum or maximum is needed. The deque retains candidate indices with ordered values. It can remove old indices when they expire and remove dominated indices when newer values arrive. If the task also needs FIFO removal of every value, even a dominated one, a two-stack aggregate queue may be appropriate.

A dynamic-programming recurrence considers preceding indices in a moving range. If their scores can be compared independently of the destination, a deque provides the best valid predecessor without scanning the whole range. Prove the transition and its dominance property before optimising.

A task asks for a sum over **all** subarrays of their minimum, maximum or spread. Group the blocks by the value that decides them ([[DS-12.06]]).

## When you're stuck on a problem like this

1. Write down the exact query. Is it previous or next? Smaller or greater? Strict or non-strict? Does the answer request a value, an index, width, or a count?
2. Decide which direction makes candidates available before the query. Previous queries naturally scan left to right. Next queries can scan right to left.
3. Identify what makes a candidate permanently irrelevant. If a newer candidate is no worse and remains available longer, removing the older one may be justified. State the future-query argument to avoid discarding necessary information.
4. Store indices when positions matter. They identify nearest neighbours, allow expiry and determine histogram widths.
5. Separate removal conditions. In a stack, pop from the top when dominated. In a sliding deque, old indices expire from the front and dominated values leave the back.
6. For histograms, check the area proof. Every feasible rectangle can use its shortest bar's height, and a maximal span is bounded by shorter bars. Account for equal heights and the final flush.
7. For a min queue, preserve FIFO. Transfer the incoming stack only when the outgoing stack is empty. Store a cumulative minimum at each stack depth.
8. For DP, write the unoptimised recurrence first. Verify legal predecessor boundaries and the base state. Then show that the ordering of candidate values cannot reverse when the destination changes within the permitted interval.

To recover a monotonic-stack proof from memory, imagine a discarded older index j replaced by a newer index i. For a future query that can use j, check whether i is at least as suitable and closer. If so, j is unnecessary. Repeat that reasoning for any later replacement. The invariant explains why the top surviving index is the nearest answer.

For complexity, count the number of pushes. Every index enters at most once, and each pop removes an index permanently. An insertion may pop many indices, but that work is paid for by all the previous push operations. This is amortised linear time. For a two-stack queue, count how many times each value moves: once into in, at most once into out, and once out of the queue. That gives a similar total-operation bound.

Check the arithmetic independently. Many histogram heights fit in int while their products with a long width do not. DP scores can sum across many checkpoints. Use a suitable signed wide type and establish a bound.

## Cheat card

| Need | Invariant | Work |
|---|---|---|
| previous smaller, strict | increasing candidate values; pop >= current | O(n) |
| next greater, strict | reverse scan; pop <= current | O(n) |
| histogram area | pop limiting heights; width = right-left-1 | O(n) |
| all-one rectangle | vertical heights per row | O(RC) |
| fixed window min | increasing deque, expiry at front | O(n) |
| full FIFO min queue | two stacks with minimum history | O(1) amortised |
| max DP predecessor window | decreasing deque of dp states | O(n) |

For a window ending at i with width k, expire indices <=i-k. For a DP predecessor window ending before i, keep j in [i-k,i), so expire j<i-k. Query DP predecessors before inserting the new state. If ties require the earliest index, retaining earlier equal values may be necessary.

### Book shelf

[[book:CPH:89|Competitive Programmer's Handbook, PDF pages 89-91]] explains nearest smaller elements and sliding window minimum. [[book:GCP:134|Guide to Competitive Programming, PDF pages 134-135]] gives amortised arguments for the corresponding techniques. [[book:CP4-1:101|Competitive Programming 4 Book 1, PDF pages 101-107]] covers stack, queue and deque applications. [[book:CP4-2:219|Competitive Programming 4 Book 2, PDF pages 219-220]] discusses sliding-window methods. Histogram, grid adaptation and the recurrence examples here are original illustrations of the same data-structure principles.

### Before practice

The four tasks check nearest-neighbour boundaries, histogram area, sliding minima with a full min queue or deque, and a DP predecessor window. Use a direct scan, interval enumeration or O(nk) recurrence as a small independent oracle. Test increasing and decreasing arrays, all-equal values, zero heights, single items, k=1 and k=n. For a DP task with negative values, preserve its required start and end conditions instead of restarting from zero. Write the dominance proof before optimising.


### Practice assignment

#### Task 01: Earlier lower station

Read n and n signed heights. Print the zero-based index of the nearest strictly smaller earlier height for every position, or -1 when absent.

**Constraints.** 1 <= n <= 200000; absolute heights <= 1000000000.

**Output.** Print n space-separated integers.

**Sample input**

```input
6
2 5 3 3 1 4

```

**Sample output**

```output
-1 0 0 0 -1 4
```

For 2,5,3,3,1,4 the answer indexes are -1,0,0,0,-1,4.

<details class="spoiler">
<summary>A hint for task 01</summary>

Remove earlier heights at least as large as the current one.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1
1

```

```output
-1
```

```input
3
2 2 2

```

```output
-1 -1 -1
```

```input
3
1 2 3

```

```output
-1 0 1
```

```input
3
3 2 1

```

```output
-1 -1 -1
```

</details>

<details class="spoiler">
<summary>Task 02: Display panel</summary>

Read n and n nonnegative unit-width histogram heights. Print the largest area of a rectangle lying under the histogram.

**Constraints.** 1 <= n <= 200000; heights <= 1000000000.

**Output.** Print the exact maximum area.

**Sample input**

```input
6
2 1 5 6 2 3

```

**Sample output**

```output
10
```

For 2,1,5,6,2,3 the best area is ten.

<details class="spoiler">
<summary>A hint for task 02</summary>

Process limiting heights with a monotonic stack and final flush.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1
0

```

```output
0
```

```input
3
3 3 3

```

```output
9
```

```input
3
1 2 3

```

```output
4
```

```input
3
3 2 1

```

```output
4
```

</details>

</details>

<details class="spoiler">
<summary>Task 03: Recent request floor</summary>

Read n,k followed by n signed readings. For every contiguous window of length k, print its minimum in order. Implement using either a monotonic deque or a two-stack min queue.

**Constraints.** 1 <= k <= n <= 200000; absolute readings <= 1000000000.

**Output.** Print n-k+1 space-separated minima.

**Sample input**

```input
6 3
4 2 2 5 1 3

```

**Sample output**

```output
2 2 1 1
```

For 4,2,2,5,1,3 and k=3 the minima are 2,2,1,1.

<details class="spoiler">
<summary>A hint for task 03</summary>

Expire earliest indices or pop the oldest item from a full queue.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 1
0

```

```output
0
```

```input
3 2
4 4 4

```

```output
4 4
```

```input
3 3
-1 -2 -3

```

```output
-3
```

```input
3 1
1 2 3

```

```output
1 2 3
```

</details>

</details>

<details class="spoiler">
<summary>Task 04: Checkpoint score</summary>

Read n,k followed by n signed checkpoint scores. A route starts at index zero and ends at index n-1. Each forward jump travels between 1 and k positions. Print the maximum sum of scores of visited checkpoints.

**Constraints.** 1 <= k <= n <= 200000; absolute scores <= 1000000000.

**Output.** Print the maximum score.

**Sample input**

```input
6 2
4 -2 5 -8 3 1

```

**Sample output**

```output
13
```

For 4,-2,5,-8,3,1 and k=2, visit 0,2,4,5 for score thirteen.

<details class="spoiler">
<summary>A hint for task 04</summary>

The best legal predecessor is a moving maximum of DP states.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 1
-5

```

```output
-5
```

```input
3 2
-1 -2 -3

```

```output
-4
```

```input
3 1
3 4 5

```

```output
12
```

```input
3 3
4 -9 8

```

```output
12
```

</details>

</details>

### Where to return if you get stuck

Task 01: see [[DS-12.01]].

Task 02: see [[DS-12.02]].

Task 03: see [[DS-12.03]] and [[DS-12.04]].

Task 04: derive the recurrence in [[DS-12.05]].
