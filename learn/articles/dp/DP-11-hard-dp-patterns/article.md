## The 60-second version

**Six sections, eleven techniques** for dynamic programming that is too slow or too large in its plain form.

- **Meet in the middle and hull trick** ([[DP-11.01]]).
- **Divide and conquer optimisation and the Aliens trick** ([[DP-11.02]]).
- **Slope trick and tree merging** ([[DP-11.03]]).
- **Inclusion–exclusion counting and insertion DP** ([[DP-11.04]]).
- **Digit DP and SMAWK** ([[DP-11.05]]).
- **Plug DP** ([[DP-11.06]]).

## Use this when

**The obvious DP is correct but too slow,** because of too many states or too many transitions.

**The state would need a huge dimension,** such as a weight up to a trillion or a set of used values.

**The grid is narrow** but long, or the bound is a huge number written in digits.

**Not this article:**
- Basic optimisations and the hull trick from the ground up: [[ALG-04]].
- Bitmask and interval DP: earlier DP articles.

## When you're stuck on a problem like this

Work through these in order and stop at the first that gives a next step.

1. **Write the slow DP first** and confirm it on the samples.
2. **What is large?** Items, values, positions, or the number of blocks.
3. **Expand the transition.** A product of a source term and a target term means lines.
4. **Print the best split.** If it only moves right, divide and conquer applies.
5. **Print the answer against k.** Shrinking differences invite the fee search.
6. **Plot the DP function.** A convex shape invites slope trick.
7. **Ask what the future needs to know.** Ranks, a boundary, a remainder.

## Cheat card

| You see | Think of |
|---|---|
| `n ≤ 40`, huge weights | two halves |
| `dp[j] + a(j)·b(i)` | hull trick or Li Chao |
| `k` blocks, monotone cut | divide and conquer |
| exactly `k`, convex | Aliens trick |
| sum of absolute values, one state | slope trick |
| choose k vertices of a tree | merge by size |
| few forbidden points on a huge grid | first hit |
| up-down pattern of a permutation | rank insertion |
| count numbers up to N | digit DP |
| row minima, Monge | SMAWK |
| narrow grid, loops or tiles | broken profile |

**Numbers to remember.** Forty items give about a million states per half. A width of twelve gives 4096 masks. A list of 3000 blocked points gives 4.5 million pairs. A digit DP over nineteen digits has only thousands of states.

**Before you submit.** Compare with the slow DP on thousands of tiny random inputs. Test the smallest sizes, ties, zeros, and the largest values for overflow. State out loud which property the optimisation relies on, and check that the problem gives it.

**The three most common bugs.** An optimisation applied where its condition does not hold. A tie broken the wrong way in a binary search or a hull. A sentinel infinity that overflows when a cost is added to it.

**How these appear in contests.** The statement rarely names the technique. It gives limits that rule out the obvious loop, and a cost with a shape. Reading the limits first tells which factor must disappear, and the cost tells which tool can remove it. If the limit allows the obvious DP, write the obvious DP.

**A worked approach.** Suppose an array of 200,000 numbers must be cut into exactly 500 blocks with a cost of the squared block sum. The plain table has a hundred million states and each tries up to 200,000 cuts. The cost is a square of a sum of non-negative numbers, so cuts are monotone: divide and conquer gives about 500 layers of 200,000 times 18 steps, near two billion, too slow. The answer is convex in the number of blocks, so charge a fee and use a hull trick inside: forty fee values times a linear pass, a few million steps. The order of thought is to write the plain DP, count the factors, and ask which property removes which factor.

**Learning order.** Learn the hull trick and divide and conquer first, then the fee search, which builds on them. Slope trick and digit DP are independent. Leave plug DP for last: it asks for patience more than for new ideas.

**Keeping the slow version.** Keep the plain DP in the file while writing the fast one, and switch between them with a small script that generates tiny inputs. Most optimisations fail silently: they produce a number close to the right one. Only a comparison reveals it, and the comparison takes five minutes to set up.

**When nothing fits.** Re-read the limits for an unusually small quantity: a small alphabet, a small maximum value, a bounded degree. A small quantity can usually be moved into the state, and then an ordinary DP is enough. Also consider swapping what is indexed and what is stored: instead of the best value for each weight, store the least weight for each value.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded.

**Run your code locally.** Open `learn/work/DP-11/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · The museum bag

Choose items of total weight at most `cap` with the largest total value.

First line `n cap`, then `n` lines `weight value`.

**Sample input**

```input
4 10
3 4
5 6
4 5
6 9

```

**Sample output**

```output
14
```

<details class="spoiler">
<summary>Hint for 01</summary>

Split the items into halves and prune.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
1 0
0 7

```

```output
7
```

**Test 2** — An edge case

```input
2 5
5 3
5 9

```

```output
9
```

**Test 3** — A random case

```input
3 35
3 24
12 4
1 4

```

```output
32
```

**Test 4** — A larger case

```input
3 7
4 10
3 7
3 7

```

```output
17
```

**Test 5** — Another case

```input
4 39
7 22
4 4
1 21
1 4

```

```output
51
```

</details>

<details class="spoiler">
<summary>Task 02 · Rest stops</summary>

#### 02 · Rest stops

Stops may be placed at any of the given positions, the last one must be a stop. Minimise the sum of squared stretches from position 0 plus `C` per stop.

First line `n C`, then the increasing positions.

**Sample input**

```input
3 8
2 3 9

```

**Sample output**

```output
61
```

<details class="spoiler">
<summary>Hint for 02</summary>

Lines in a deque.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
1 0
5

```

```output
25
```

**Test 2** — An edge case

```input
3 1000
1 2 3

```

```output
1009
```

**Test 3** — A random case

```input
5 37
9 17 26 33 37

```

```output
476
```

**Test 4** — A larger case

```input
5 8
2 3 9 10 15

```

```output
103
```

**Test 5** — Another case

```input
3 21
2 3 10

```

```output
100
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · Terraces</summary>

#### 03 · Terraces

Print the fewest unit changes that make the array non-decreasing.

First line `n`, then the array.

**Sample input**

```input
4
5 3 4 1

```

**Sample output**

```output
5
```

<details class="spoiler">
<summary>Hint for 03</summary>

A max-heap of corners.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
2
5 3

```

```output
2
```

**Test 2** — An edge case

```input
4
1 2 3 4

```

```output
0
```

**Test 3** — A random case

```input
5
13 21 25 23 38

```

```output
2
```

**Test 4** — A larger case

```input
6
9 1 9 1 9 1

```

```output
24
```

**Test 5** — Another case

```input
5
13 13 26 37 35

```

```output
2
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · Closed corners</summary>

#### 04 · Closed corners

Count right and down paths from the top left to the bottom right avoiding blocked cells, modulo `10^9+7`.

First line `h w n`, then the blocked cells `row column` from 0.

**Sample input**

```input
3 3 1
1 1

```

**Sample output**

```output
2
```

<details class="spoiler">
<summary>Hint for 04</summary>

Count bad paths by their first blocked cell.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A second small case

```input
4 4 2
2 2
1 1

```

```output
4
```

**Test 2** — An edge case

```input
2 2 2
0 1
1 0

```

```output
0
```

**Test 3** — A random case

```input
2 2 1
1 0

```

```output
1
```

**Test 4** — A larger case

```input
5 5 3
3 3
1 1
2 2

```

```output
10
```

**Test 5** — Another case

```input
5 2 0

```

```output
5
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · Lucky tickets</summary>

#### 05 · Lucky tickets

Count `x` from 0 to `N` with no two equal neighbouring digits and digit sum divisible by `m`.

Two integers `N m`.

**Sample input**

```input
25 4

```

**Sample output**

```output
5
```

<details class="spoiler">
<summary>Hint for 05</summary>

Digit DP; skip leading zeros.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — A second small case

```input
9 1

```

```output
10
```

**Test 2** — An edge case

```input
100 1

```

```output
91
```

**Test 3** — A random case

```input
1000 9

```

```output
94
```

**Test 4** — A larger case

```input
11111 3

```

```output
2713
```

**Test 5** — Another case

```input
1788 4

```

```output
347
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · Paving</summary>

#### 06 · Paving

Count the ways to cover all free cells with dominoes.

First line `h w`, then the grid with `.` free and `#` blocked.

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
<summary>Hint for 06</summary>

One bit per column.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — A second small case

```input
2 2
..
..

```

```output
2
```

**Test 2** — An edge case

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

**Test 3** — A random case

```input
1 2
..

```

```output
1
```

**Test 4** — A larger case

```input
3 3
...
.#.
...

```

```output
2
```

**Test 5** — Another case

```input
3 4
....
.#..
....

```

```output
0
```

</details>

</details>

### Where to return if you get stuck

- Task 01: the two halves in [[DP-11.01]].
- Task 02: the lines in [[DP-11.01]].
- Task 03: the heap in [[DP-11.03]].
- Task 04: the first hit in [[DP-11.04]].
- Task 05: the tight flag in [[DP-11.05]].
- Task 06: the profile in [[DP-11.06]].
