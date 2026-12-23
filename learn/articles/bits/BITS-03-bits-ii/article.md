## The 60-second version

**A bit mask represents a collection of Boolean facts.** Advanced bit tricks depend on the way those facts change. Numeric order gives high bits greater priority than every lower bit combined. AND and OR along nested ranges form small containment chains. XOR cancels identical values and separates the contribution of each bit. Word-parallel operations process many Boolean states at once.

- To maximise a mask numerically, try bits from high to low using a correct existence test for the whole trial mask.
- To count AND or OR intervals, compress equal results for each right endpoint into groups of mask and count.
- To sum XOR over all pairs, count how many values have each bit and multiply the number of cross-bit pairs by that bit's weight.
- To find Hamming distances or common grid columns, use popcount after XOR or AND. For zero-one subset reachability, shift the bitset then OR with the old state.

Every trick has a proof tied to a particular property. Write that property down before using it. If the problem changes the operation or the meaning of the output, revisit the proof.

## Use this when

You need a numerically largest or smallest bit mask under a set of restrictions. A high-bit-first construction is useful when you can answer whether a prefix of selected bits can belong to a legal solution. A large mask universe makes enumerating all masks infeasible, but there are only W decisions to make.

You need to process all contiguous ranges of AND or OR results. The total number of ranges is quadratic. At a fixed right endpoint, however, the results form a chain as the interval expands left. Count the number of strict bit changes to bound the number of groups.

You need a numeric sum over all pairs of items. Because XOR's numeric value is the sum of weighted indicators at each bit, you can count those indicators directly. For exact XOR targets, the inverse identity turns the problem into a previous-frequency lookup. For interval XOR, use prefix XOR first.

You need many intersections, differences, or a Boolean dynamic program over a moderate-length state array. Pack states into words so that one instruction acts on many states. The time still depends on the number of words and the number of operations.

## When you're stuck on a problem like this

1. Decide what a bit means. Is it a permission, an item, a column, or a reachable sum? Write down the mapping of input indices to bit positions.
2. Identify the operation that combines facts. AND requires both inputs set, OR requires either, XOR requires exactly one. A small truth table can prevent a false equivalence.
3. Check whether the masks represent nested sets. If an OR range expands, bits can only turn on. If an AND range expands, bits can only turn off. XOR has no such one-direction guarantee.
4. If you are designing a high-to-low greedy algorithm, state the feasibility predicate. Does it consider every bit already chosen and every other problem constraint? Could a legal solution still exist with the candidate prefix? Prove the highest-differing-bit argument for the requested objective.
5. For pair problems, decide whether the output is a sum of independent bit contributions or an exact relation between whole masks. Count unordered pairs once by assigning each pair a unique later endpoint or choosing one value from each distinct group.
6. Check maximum counts. A problem with 200,000 values can contain nearly twenty billion unordered pairs and over twenty billion nonempty intervals. Their counts do not fit 32-bit arithmetic. A weighted bit contribution can be much larger.
7. Guard bit operations. Shift an unsigned one, keep the shift count below the word width, and mask unused padding. For a word vector, a shift may carry information into an adjacent word.
8. Verify the transition order in dynamic programming. If each item may be used once, preserve the previous state until its contributions have all been read. Descending updates work for nonnegative subset weights.

Try proving a bound on the number of strict changes before you optimise a range algorithm. If a mask changes only by losing set bits, each strict change consumes one or more bits. A chain with 30 possible bits can have at most 31 distinct masks. If the operation can undo a change, the argument is invalid. This is why OR and AND compression solve a different problem from prefix XOR.

When you use a packed state, write the scalar recurrence first. The packed implementation should evaluate exactly the same recurrence, many positions at a time. A shift-and-OR update for subset reachability comes directly from the two possibilities of excluding or including the new item. Test a weight that crosses a word boundary. Test a weight of zero, a final partial word, and a sum that is impossible unless the program reuses an item.

## Cheat card

| Goal | Technique | Work |
|---|---|---|
| highest feasible mask | high-to-low bit trials | W feasibility tests |
| count target OR/AND intervals | compressed endpoint groups | O(nW) |
| sum XOR pairs | ones times zeros per bit | O(nW) |
| count exact XOR pairs | lookup x XOR target before insertion | O(n log n) with ordered map |
| Hamming distance | XOR and popcount each word | O(ceil(m/64)) |
| corner rectangles | AND two rows, choose 2 common columns | O(n^2 ceil(m/64)) |
| subset reachability | shift and OR old packed state | O(n ceil((S+1)/64)) |

A bitwise expression that appears compact can hide an indexing or overflow bug. Keep width, count bounds and shift preconditions explicit. For numeric masks, the highest set bit's weight dominates all lower bits. For number-of-bits objectives, that dominance proof does not apply.

### Book shelf

[[book:GCP:128|Guide to Competitive Programming, PDF pages 128-132]] develops word-parallel Hamming distance, intersections and related techniques. [[book:CPH:109|Competitive Programmer's Handbook, PDF pages 109-110]] covers bit optimisations. [[book:ARN:30|Matters Computational, PDF pages 30-37]] explains bit counts and sparse bit operations. The lessons extend those ideas to greedy construction, compressed ranges and pair counting with original examples.

### Before practice

Test the selected mask, its feasibility and whether no greater feasible mask exists. For range counts, compare against all intervals on tiny arrays with duplicates. For pair XOR sum, enumerate all pairs as an independent oracle. For reachability, use a scalar or set-based dynamic program on small limits. These independent checks are especially helpful because several incorrect bit expressions still produce plausible-looking masks. Keep the largest fixtures local and explain the arithmetic bounds before relying on a numeric type.


### Practice assignment

#### Task 01: Server features

Read n,k then n nonnegative feature masks. Choose exactly k masks to maximise their bitwise AND. Print that maximum.

**Constraints.** 1 <= k <= n <= 200000; 0 <= mask < 2^20.

**Output.** Print one decimal integer.

**Sample input**

```input
4 2
13 11 10 7

```

**Sample output**

```output
10
```

Masks 13,11,10,7 with k=2 have maximum AND ten.

<details class="spoiler">
<summary>A hint for task 01</summary>

Test each high bit against the full candidate mask.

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
3 3
5 5 5

```

```output
5
```

```input
2 1
1 2

```

```output
2
```

```input
3 2
6 5 3

```

```output
4
```

</details>

<details class="spoiler">
<summary>Task 02: Alarm ranges</summary>

Read n,t then n masks. Count nonempty contiguous subarrays whose bitwise OR equals t.

**Constraints.** 1 <= n <= 200000; 0 <= t, mask < 2^20.

**Output.** Print the number of intervals.

**Sample input**

```input
4 2
1 2 2 4

```

**Sample output**

```output
3
```

The sequence 1,2,2,4 contains three intervals with OR two.

<details class="spoiler">
<summary>A hint for task 02</summary>

Group equal OR values for each right endpoint.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 0
0

```

```output
1
```

```input
3 0
0 0 0

```

```output
6
```

```input
3 7
1 2 4

```

```output
1
```

```input
3 5
5 5 5

```

```output
6
```

</details>

</details>

<details class="spoiler">
<summary>Task 03: Pair score</summary>

Read n followed by n nonnegative masks. Print the sum of XOR over unordered pairs of positions with distinct indices.

**Constraints.** 1 <= n <= 200000; 0 <= mask < 2^20.

**Output.** Print the exact sum in decimal.

**Sample input**

```input
3
1 2 3

```

**Sample output**

```output
6
```

For 1,2,3 the XOR scores are three, two and one, summing to six.

<details class="spoiler">
<summary>A hint for task 03</summary>

Count values with each bit set.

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
2
0 1048575

```

```output
1048575
```

```input
3
7 7 7

```

```output
0
```

```input
5
0 1 1 2 3

```

```output
18
```

</details>

</details>

<details class="spoiler">
<summary>Task 04: Reach the weight</summary>

Read n and S followed by n nonnegative weights. Print YES if some subset of the indexed items has total weight exactly S, otherwise NO. Each item may be used at most once.

**Constraints.** 1 <= n <= 2000; 0 <= S <= 100000; 0 <= weight <= 100000.

**Output.** Print YES or NO.

**Sample input**

```input
3 10
3 5 6

```

**Sample output**

```output
NO
```

Weights 3,5,6 cannot form ten without reusing an item.

<details class="spoiler">
<summary>A hint for task 04</summary>

Shift the old reachability state and OR it into itself in descending word order.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 0
0

```

```output
YES
```

```input
1 6
3

```

```output
NO
```

```input
2 65
63 2

```

```output
YES
```

```input
2 129
64 65

```

```output
YES
```

</details>

</details>

### Where to return if you get stuck

Task 01: see [[BITS-03.01]].

Task 02: see [[BITS-03.02]].

Task 03: see [[BITS-03.03]].

Task 04: see [[BITS-03.04]].
