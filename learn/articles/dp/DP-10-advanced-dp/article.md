## The 60-second version

You know states and transitions. This topic is about DPs in which one of them causes trouble. It is a collection of tools, and each one answers a particular complaint:

| Complaint | Tool | Section |
|---|---|---|
| "exactly `k`" costs a whole dimension | a price per piece | [[DP-10.01]] |
| the values are too large for a table | store the bends of the function | [[DP-10.02]] |
| a grid, and everything depends on the border | profile, cell by cell | [[DP-10.03]] |
| orders with costs between neighbours | insert by size, count blocks | [[DP-10.04]] |
| orders with `<` and `>` between neighbours | insert by place, store the rank | [[DP-10.05]] |
| conditions such as `x & y = 0` for all pairs | sums over submasks | [[DP-10.06]] |
| only yes or no, but too many entries | bitset | [[DP-10.07]] |
| the states run in a circle | unknowns, elimination | [[DP-10.08]] |
| 10^18 equal steps | matrix powers | [[DP-10.09]] |

Do not learn them all at once. Take one tool, solve two or three problems with it, and explain to yourself which complaint it answers.

**Splitting people into teams with a cost "largest minus smallest":** sweep over the sorted values, store only how many teams are open, and pay each gap at once ([[DP-10.10]]).

## Use this when

**A set is split into groups, and the cost of a group is its spread** ([[DP-10.10]]).

- **You already have a correct DP, and it is too slow.** That is the normal way into this topic.
- **You are counting orders,** and a set of used elements would need `2^n`.
- **A grid has one short side.**
- **A limit seems strange:** 10^18 steps, or values up to 10^9 with `n` up to 10^5.

**Not this article:**

- Lines and hulls: [[DP-08]]. Divide and conquer, Knuth: [[DP-09]].
- Bitmasks from the ground up: [[DP-04]].
- Prefix sums, trees and other data structures inside a DP: [[DP-07]].
- Several of these tools in one problem: [[DP-11]].

## When you're stuck on a problem like this

1. **Write the slow DP completely:** state, transition, answer. Compute its cost. Program it, since you need it for testing in any case.
2. **Which dimension is the expensive one?** The number of pieces, the value, the set, the length?
3. **Print the table for small cases and look at it.** Is a row convex? Do only a few values change? Are many entries equal? Are there only zeros and ones?
4. **Change the order of building.** From left to right, by size, cell by cell, from the inside out. For orders and grids, this is often the whole solution.
5. **What does the future really need to know?** Remove everything else from the state.
6. **Is each step the same?** Then matrix. **Is there a circle?** Then unknowns.
7. **Is only a constant factor missing?** Bitset, smaller types, a better order of the loops.

## Cheat card

| Tool | Condition | Cost |
|---|---|---|
| price per piece | `f(k)` convex | (one DP) · `log` |
| slope trick | convex, straight pieces | `O(n log n)` |
| profile | short side `h` | `O(h·w·2^h)` |
| blocks | insertion by size | `O(n²·L)` |
| ranks | conditions between neighbours | `O(n²)` |
| submask sums | up to about 22 bits | `O(B·2^B)` |
| bitset | yes or no, same shift everywhere | `O(n·S/64)` |
| elimination | linear, with circles | `O(s³)` |
| matrix powers | linear, constant rule | `O(s³ log k)` |

**Numbers for testing**

| Question | Values |
|---|---|
| dominoes on 2 × n | 1, 2, 3, 5, 8, 13 |
| dominoes on 3 × 2, 4, 6 | 3, 11, 41 |
| dominoes on 4 × 4, 8 × 8 | 36; 12,988,816 |
| zigzag orders | 1, 1, 2, 5, 16, 61, 272 |
| inversions for `n = 4` | 1, 3, 5, 6, 5, 3, 1 |
| neighbour differences for `n = 4`, sums 3 to 7 | 2, 4, 12, 4, 2 |
| heads three times in a row | 14 tosses |

**The mistakes that cost the most time**

1. Convexity assumed and never tested.
2. The reported number of pieces subtracted in place of the wanted one.
3. Loops in the wrong order for submask sums.
4. Ordered and unordered blocks mixed up.
5. The long side chosen as the width of the profile.
6. The matrix transposed, or one step too many.

**How the tools can be combined.** A price per piece needs a fast DP inside, and that is often the slope trick or a hull. A profile on a very long board becomes a matrix. Counting blocks can be restricted by ranks at the ends. When you study a new problem with an official solution, note which two tools it joins. After about twenty such notes, you will see the joints yourself.

**Before you submit.** Compare with the slow DP for a thousand small random cases, and the slow DP with pure trying for even smaller ones. Two different programs with the same mistake in the **model** agree with each other; only the third one, without any DP, finds it.

**An example of the whole process.** "Paint `n = 3000` boards in rising order of height as cheaply as possible; raising or lowering by 1 costs 1." The slow DP: `dp[i][value]`, with 10^9 values. Step 2: the expensive dimension is the value. A first improvement: only values from the input matter, so `3000²` states, and with a prefix minimum it is already fast enough. For `n = 3000` you are **finished**: no slope trick needed. If `n = 3·10^5` were given, step 3 helps: print a row, see that it is convex, and store its bends. The better tool is not always the one you need. Take the simplest one that fits the limits.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded.

**Run your code locally.** Open `learn/work/DP-10/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Exactly k vans

Cut a non-negative array into exactly `k` blocks so that the sum of the squared block sums is smallest.

The first line holds `n k`, then the values.

**Sample input**

```input
3 2
1 2 3

```

**Sample output**

```output
18
```

<details class="spoiler">
<summary>Hint for 01</summary>

Charge a penalty per block, search it, and refund it.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
1 1
5

```

```output
25
```

**Test 2** — An edge case

```input
4 4
0 0 0 0

```

```output
0
```

**Test 3** — A small random case

```input
5 1
10 7 6 30 15

```

```output
4624
```

**Test 4** — A larger case

```input
5 2
7 7 7 7 7

```

```output
637
```

**Test 5** — Another large case

```input
10 3
9 14 28 8 6 8 28 22 3 10

```

```output
6326
```

</details>

<details class="spoiler">
<summary>Task 02 · The bent wire</summary>

#### 02 · The bent wire

Find the smallest total absolute change that makes a sequence non-decreasing.

The first line holds `n`, then the values.

**Sample input**

```input
3
3 1 2

```

**Sample output**

```output
2
```

<details class="spoiler">
<summary>Hint for 02</summary>

Keep the bends in a max-heap.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
1
4

```

```output
0
```

**Test 2** — An edge case

```input
4
1000000000 -1000000000 1000000000 -1000000000

```

```output
4000000000
```

**Test 3** — A small random case

```input
11
-2 -4 -2 -3 2 9 7 -3 6 -3 0

```

```output
31
```

**Test 4** — A larger case

```input
5
5 4 3 2 1

```

```output
6
```

**Test 5** — Another large case

```input
7
1 3 -2 3 8 2 9

```

```output
11
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · The tiler</summary>

#### 03 · The tiler

Count the ways to cover all free cells of a grid with dominoes, modulo `10^9+7`. `#` is a wall.

The first line holds `h w`, then `h` rows.

**Sample input**

```input
2 3
...
...

```

**Sample output**

```output
3
```

<details class="spoiler">
<summary>Hint for 03</summary>

Walk cell by cell with one bit per row.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
1 1
.

```

```output
0
```

**Test 2** — An edge case

```input
2 2
##
##

```

```output
1
```

**Test 3** — A small random case

```input
4 4
....
....
....
....

```

```output
36
```

**Test 4** — A larger case

```input
3 4
....
.##.
....

```

```output
2
```

**Test 5** — Another large case

```input
4 5
#....
...#.
....#
.#...

```

```output
0
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · Taller or shorter</summary>

#### 04 · Taller or shorter

Count permutations of `1..n` whose neighbours follow a string of `<` and `>` of length `n-1`, modulo `10^9+7`.

One line holds the string.

**Sample input**

```input
<>

```

**Sample output**

```output
2
```

<details class="spoiler">
<summary>Hint for 04</summary>

Track only the rank of the last element.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A second small case

```input
<

```

```output
1
```

**Test 2** — An edge case

```input
<<<<

```

```output
1
```

**Test 3** — A small random case

```input
><<<>>>

```

```output
125
```

**Test 4** — A larger case

```input
<><><>

```

```output
272
```

**Test 5** — Another large case

```input
>><

```

```output
3
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · Nothing in common</summary>

#### 05 · Nothing in common

For each value, count the array elements that share no 1 bit with it (values below `2^20`).

The first line holds `n`, then the values.

**Sample input**

```input
3
1 2 3

```

**Sample output**

```output
1 1 0
```

<details class="spoiler">
<summary>Hint for 05</summary>

Sum over submasks, then look up the complement.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — A second small case

```input
1
0

```

```output
1
```

**Test 2** — An edge case

```input
4
0 0 5 5

```

```output
4 4 2 2
```

**Test 3** — A small random case

```input
7
832469 756243 301004 703782 709816 632108 264359

```

```output
0 0 0 0 0 0 0
```

**Test 4** — A larger case

```input
3
1048575 0 1

```

```output
1 3 1
```

**Test 5** — Another large case

```input
9
38014 888364 306251 341406 894202 11972 962436 212246 18345

```

```output
0 0 0 0 0 0 0 0 0
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · Exactly k roads</summary>

#### 06 · Exactly k roads

In a directed graph, count walks with exactly `k` edges from vertex `0` to vertex `n-1`, modulo `10^9+7`.

The first line holds `n m k`, then the edges.

**Sample input**

```input
3 6 2
0 1
1 0
1 2
2 1
2 0
0 2

```

**Sample output**

```output
1
```

<details class="spoiler">
<summary>Hint for 06</summary>

Raise the adjacency matrix to the power `k`.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — A second small case

```input
1 0 0

```

```output
1
```

**Test 2** — An edge case

```input
2 3 3
0 1
0 1
1 0

```

```output
4
```

**Test 3** — A small random case

```input
4 9 26
3 3
3 1
1 1
1 2
2 3
0 0
2 1
1 1
2 0

```

```output
0
```

**Test 4** — A larger case

```input
3 3 40
0 1
1 1
1 2

```

```output
1
```

**Test 5** — Another large case

```input
3 6 9
1 0
2 1
0 1
1 0
2 1
1 2

```

```output
0
```

</details>

</details>

### Where to return if you get stuck

- Task 01: penalties in [[DP-10.01]].
- Task 02: the heap in [[DP-10.02]].
- Task 03: the frontier in [[DP-10.03]].
- Task 04: ranks in [[DP-10.05]].
- Task 05: submask sums in [[DP-10.06]].
- Task 06: powers in [[DP-10.09]].

**After the pack.** Return to a problem you once solved with a slower table and ask which of these would have applied. Recognising the shape is the skill; the code for each is short.
