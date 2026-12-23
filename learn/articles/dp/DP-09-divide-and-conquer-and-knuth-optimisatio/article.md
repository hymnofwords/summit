## The 60-second version

**When the best split of a dynamic program only moves one way as the problem grows, you need not try every split.** Two methods use this, and one condition on the cost tells you when they are safe.

- **The fact itself.** Best cuts that never move left ([[DP-09.01]]).
- **Layered partitions.** Solve the middle first and fence the two halves, `O(k n log n)` ([[DP-09.02]]).
- **Interval DP.** Search only between the best splits of the two shorter intervals, `O(n^2)` ([[DP-09.03]]).
- **The condition.** The quadrangle inequality, checked on neighbouring squares ([[DP-09.04]]).

## Use this when

**A partition DP is too slow by a factor near** `n`**,** and the block cost is not a single product that lines could express.

**An interval DP is cubic** and the cost of an interval does not depend on where it is split.

**The cost grows faster for long pieces than for short ones,** as with squares of sums or counts of pairs.

**Not this article:**
- The cost splits into one mixed product: use [[DP-08]].
- `n` of a few hundred: the plain recurrence is enough.
- Neighbours need not stay neighbours: a greedy with a priority queue is likely.

## When you're stuck on a problem like this

Work through these in order and stop at the first that gives a next step.

1. **Write the quadratic or cubic recurrence** and test it on tiny inputs.
2. **Name the shape:** layers of a partition, or splits of an interval.
3. **Record the best split** of every state, smallest on ties.
4. **Assert that it never moves left** on thousands of random inputs.
5. **Check the quadrangle inequality** on the cost table.
6. **For intervals, also check** that the cost never shrinks as the interval grows.
7. **Write the fast version** and compare it with the slow one.
8. **If a check fails,** look for another structure; do not hope the judge is kind.

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Layer by halving | `solve(lo, hi, optLo, optHi)` with the middle first |
| Scan limit for the middle | up to `min(optHi, mid - 1)` |
| Children | left gets `optLo` to `best`, right gets `best` to `optHi` |
| Interval fences | from `opt[i][j-1]` to `opt[i+1][j]`, capped at `j-1` |
| Ties | keep the smallest split |
| Monge check | `w[j][i] + w[j+1][i+1] <= w[j][i+1] + w[j+1][i]` |

**Numbers to remember.** One layer by halving costs about `n log n` cost evaluations. Knuth costs about `n^2` steps and two square tables.

**Before you submit.** Use 64-bit totals, check that the base cases of the split table are set, and make sure the previous layer and the current one are different arrays.

**The three most common bugs.** Passing `best - 1` to a child. Applying Knuth to a cost that depends on the split. Breaking ties in the wrong direction so that the fences no longer contain the answer.

**A habit for these problems.** Keep the slow program. It is a dozen lines, it defines what the right answer is, and it is the only honest witness for the claim that best splits move one way. Print its table of best splits for one small random input and look at it with your own eyes before writing anything faster. A layer should read like a staircase that never goes down, and an interval table should have each entry between its left and lower neighbours. If you see a single step backwards, stop and find out why. It may be a tie broken the wrong way, a negative value that slipped into the input, or a cost that does not have the property, and each of those needs a different answer.

**When the fast version disagrees.** Compare the two tables cell by cell and stop at the first difference, taking the smallest interval or the earliest position. Everything before that cell is right, so the window used for it can be trusted to the extent its inputs can. Check whether the true best split lies inside the window. If it does, the loop limits are wrong by one. If it does not, the property is false for this cost.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded.

**Run your code locally.** Open `learn/work/DP-09/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Two shifts and more

Split `n` non-negative values, kept in order, into exactly `k` blocks. A block costs the square of its sum. Print the smallest total (`n ≤ 10^5`, `k ≤ 20`, total of the values up to `10^9`).

The first line holds `n k`, then the values.

**Sample input**

```input
6 2
4 1 1 3 2 3

```

**Sample output**

```output
100
```

<details class="spoiler">
<summary>Hint for 01</summary>

Best cuts never move left, so solve the middle of each layer first.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
4 4
1 2 3 4

```

```output
30
```

**Test 2** — An edge case

```input
5 1
1 1 1 1 1

```

```output
25
```

**Test 3** — A small random case

```input
4 1
1 1 0 0

```

```output
4
```

**Test 4** — A larger case

```input
5 3
100000 100000 100000 100000 100000

```

```output
90000000000
```

**Test 5** — Another large case

```input
6 3
9 0 0 0 0 9

```

```output
162
```

</details>

<details class="spoiler">
<summary>Task 02 · Tables without pairs</summary>

#### 02 · Tables without pairs

Split the values, kept in order, into exactly `k` blocks. A block costs the number of pairs of positions in it with equal values. Print the smallest total (`n ≤ 10^5`, values from 1 to `n`).

The first line holds `n k`, then the values.

**Sample input**

```input
6 2
1 2 1 1 2 1

```

**Sample output**

```output
2
```

<details class="spoiler">
<summary>Hint for 02</summary>

Divide and conquer with a window whose ends move one step at a time.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
5 1
1 1 1 1 1

```

```output
10
```

**Test 2** — An edge case

```input
5 5
1 1 1 1 1

```

```output
0
```

**Test 3** — A small random case

```input
11 3
3 2 1 3 4 3 3 4 3 3 2

```

```output
3
```

**Test 4** — A larger case

```input
7 3
1 1 2 2 1 1 2

```

```output
1
```

**Test 5** — Another large case

```input
4 3
3 2 3 4

```

```output
0
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · The hay stacks</summary>

#### 03 · The hay stacks

Merge neighbouring piles until one is left; a merge costs the size of the new pile. Print the smallest total (`n ≤ 3000`, sizes up to `10^9`).

The first line holds `n`, then the sizes.

**Sample input**

```input
4
4 2 3 5

```

**Sample output**

```output
28
```

<details class="spoiler">
<summary>Hint for 03</summary>

Interval DP with the split fenced by the two shorter intervals.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
1
7

```

```output
0
```

**Test 2** — An edge case

```input
4
1 1 1 1

```

```output
8
```

**Test 3** — A small random case

```input
4
860 429 501 80

```

```output
3461
```

**Test 4** — A larger case

```input
4
1000000000 1000000000 1000000000 1000000000

```

```output
8000000000
```

**Test 5** — Another large case

```input
6
9 1 1 1 1 9

```

```output
43
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · The index of keys</summary>

#### 04 · The index of keys

Keys are in sorted order and key `i` is looked up `f_i` times. Arrange them in a binary search tree so that the total of `f_i` times the depth of key `i` is smallest; the root has depth 1 (`n ≤ 3000`).

The first line holds `n`, then the frequencies.

**Sample input**

```input
4
4 2 3 5

```

**Sample output**

```output
27
```

<details class="spoiler">
<summary>Hint for 04</summary>

The same fences, applied to the choice of root.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A second small case

```input
1
7

```

```output
7
```

**Test 2** — An edge case

```input
3
0 0 0

```

```output
0
```

**Test 3** — A small random case

```input
8
449 583 322 952 710 661 461 414

```

```output
10922
```

**Test 4** — A larger case

```input
3
1000000000 1000000000 1000000000

```

```output
5000000000
```

**Test 5** — Another large case

```input
5
1 1 1 1 100

```

```output
112
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · The courier charges</summary>

#### 05 · The courier charges

You are given `w(j,i)` for `0 ≤ j ≤ i < n`. Print `YES` if `w(a,c) + w(b,d) ≤ w(a,d) + w(b,c)` for every `a ≤ b ≤ c ≤ d`, otherwise `NO` (`n ≤ 2000`).

The first line holds `n`, then `w(0,0..n-1)`, `w(1,1..n-1)` and so on.

**Sample input**

```input
4
0 4 9 36 0 1 16 0 9 0

```

**Sample output**

```output
YES
```

<details class="spoiler">
<summary>Hint for 05</summary>

Checking neighbouring squares is enough.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — A second small case

```input
1
0

```

```output
YES
```

**Test 2** — An edge case

```input
3
0 1 4 0 1 0

```

```output
YES
```

**Test 3** — A small random case

```input
1
-1

```

```output
YES
```

**Test 4** — A larger case

```input
3
0 1 0 0 1 0

```

```output
NO
```

**Test 5** — Another large case

```input
4
0 9 9 9 0 0 0 0 0 0

```

```output
YES
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · Cheapest in every row</summary>

#### 06 · Cheapest in every row

The given `n × m` matrix is Monge. Print the sum of the smallest entry of every row (`n, m ≤ 2000`, entries up to about `4·10^9` in absolute value).

The first line holds `n m`, then the rows.

**Sample input**

```input
3 3
0 5 9
5 0 4
9 4 0

```

**Sample output**

```output
0
```

<details class="spoiler">
<summary>Hint for 06</summary>

The column of the leftmost minimum never moves left.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — A second small case

```input
1 4
3 1 1 2

```

```output
1
```

**Test 2** — An edge case

```input
4 1
1
2
3
4

```

```output
10
```

**Test 3** — A small random case

```input
2 5
-28 -11 4 2 -20
0 16 31 28 6

```

```output
-28
```

**Test 4** — A larger case

```input
3 2
2000000000 2000000000
2000000000 2000000000
2000000000 2000000000

```

```output
6000000000
```

**Test 5** — Another large case

```input
2 3
5 4 3
3 2 1

```

```output
4
```

</details>

</details>

### Where to return if you get stuck

- Task 01: halving in [[DP-09.02]] and the proof in [[DP-09.01]].
- Task 02: the two pointers in [[DP-09.02]].
- Task 03: the fences in [[DP-09.03]].
- Task 04: search trees in [[DP-09.03]].
- Task 05: the local check in [[DP-09.04]].
- Task 06: row minima in [[DP-09.04]].
