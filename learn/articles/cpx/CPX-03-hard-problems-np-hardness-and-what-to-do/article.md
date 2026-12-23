## The 60-second version

**Some problems have answers that are quick to check and, as far as anyone knows, slow to find. When you meet one, stop looking for a clever formula and read the limits.**

- **P and NP.** Finding against checking ([[CPX-03.01]]).
- **Disguises.** Clique, independent set, cover, colouring, subset sum, set cover, salesman ([[CPX-03.02]]).
- **Small n.** DP over subsets, `O(2^n n^2)` ([[CPX-03.03]]).
- **n near 40.** Meet in the middle ([[CPX-03.04]]).
- **Any n, friendly input.** Branch and bound ([[CPX-03.05]]).
- **Small numbers.** Pseudo-polynomial DP ([[CPX-03.06]]).
- **Special shape.** Trees and two-sided graphs ([[CPX-03.07]]).

## Use this when

**The statement reads like a famous hard problem** ([[CPX-03.02]]).

**A limit looks strangely small,** such as `n ≤ 18` or `n ≤ 40` ([[CPX-03.03]], [[CPX-03.04]]).

**The values are small** even though the count of items is not ([[CPX-03.06]]).

**The graph has a promised shape** ([[CPX-03.07]]).

**Not this article:**
- Problems with a greedy or polynomial solution; check for those first.
- Approximation algorithms in depth.
- Flows and matchings beyond the simple two-sided case ([[GR-04]] covers paths only).

## When you're stuck on a problem like this

Work through these in order and stop at the first that gives a next step.

1. **Strip the story.** Vertices and edges, numbers and a target, or sets to cover.
2. **Name the skeleton** and ask whether it is a known hard one.
3. **Read every limit,** including the size of the values.
4. `n ≤ 20`**:** subsets.
5. `n ≤ 40`**:** split in halves, or branch with pruning.
6. **Small total value:** index a table by it.
7. **Look for shape:** tree, two sides, intervals, narrow grid.
8. **Still nothing:** reread; you may have misread a condition that makes it easy.

## Cheat card

**Write it like this.**

| Limits | You write |
|---|---|
| `n ≤ 10` | all permutations |
| `n ≤ 20` | loop over `1 << n` masks |
| `n ≤ 16`, order matters | `best[mask][last]` |
| `n ≤ 40`, big values | two lists of `2^20`, sort, search |
| `n ≤ 40`, graph | branch on highest degree |
| sum `≤ 10^6` | `can[s]`, loop downwards |
| tree | two states per vertex, leaves first |
| two-sided | cover equals maximum matching |

**Numbers to remember.** `2^20` is about a million. `2^40` is about a trillion. `12!` is about 480 million. `3^16` is about 43 million.

**Before you submit.** Check the empty set, a single element, a graph with no edges and a complete graph. Check that bit shifts use a 64-bit one when `n` passes 31. Make sure infinity cannot overflow when added to. Work out the memory of the biggest table before writing it.

Before you submit, run a brute force on tiny inputs and compare the two programs on a few hundred random cases. Exponential methods are full of small mistakes that only show on particular shapes: a forgotten empty set, a mask one bit too short, a bound that cuts too much. Random comparison finds them in minutes. Keep the generator small, because small inputs contain the edge cases and a failing case of size five can be traced by hand on paper. Keep that failing input as a permanent test, and run it again after every change. Also time the program on the largest input the limits allow, since the worst case of a search is often far from the random case.

**The three most common bugs.** A shift of a 32-bit one past bit 31. An upward loop that uses an item twice. A pruning bound that is not really a bound.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded.

**Run your code locally.** Open `learn/work/CPX-03/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Count the good settings

There are `n ≤ 20` switches and `m ≤ 100` rules. A rule lists demands such as "switch 3 on" (written `3`) or "switch 2 off" (written `-2`), and is met when at least one holds. Count the settings that meet every rule.

The first line holds `n m`; each rule is `k` followed by `k` literals.

**Sample input**

```input
3 2
2 1 2
2 -1 3

```

**Sample output**

```output
4
```

<details class="spoiler">
<summary>Hint for 01</summary>

Store each rule as two bit masks and test all `2^n` settings.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
2 0

```

```output
4
```

**Test 2** — An edge case

```input
1 2
1 1
1 -1

```

```output
0
```

**Test 3** — A small random case

```input
5 4
3 2 2 2
1 3
1 -2
3 3 1 -4

```

```output
0
```

**Test 4** — A larger case

```input
4 2
3 1 2 3
1 -4

```

```output
7
```

**Test 5** — Another large case

```input
7 2
2 -7 4
3 -6 -4 -6

```

```output
64
```

</details>

<details class="spoiler">
<summary>Task 02 · The heaviest peaceful table</summary>

#### 02 · The heaviest peaceful table

`n ≤ 40` guests each have a weight up to `10^9`, and `m` pairs quarrel. Print the largest total weight of a group with no quarrelling pair.

Line 1: `n m`. Line 2: the weights. Then `m` pairs.

**Sample input**

```input
4 3
5 6 5 1
1 2
2 3
3 4

```

**Sample output**

```output
10
```

<details class="spoiler">
<summary>Hint for 02</summary>

Branch on the guest with most live quarrels; when none are left, add everyone.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
3 3
1 2 3
1 2
2 3
1 3

```

```output
3
```

**Test 2** — An edge case

```input
2 0
1000000000 1000000000

```

```output
2000000000
```

**Test 3** — A small random case

```input
2 0
741872549 481441639

```

```output
1223314188
```

**Test 4** — A larger case

```input
5 4
100 30 30 30 30
1 2
1 3
1 4
1 5

```

```output
120
```

**Test 5** — Another large case

```input
3 0
1000000000 1000000000 1000000000

```

```output
3000000000
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · Errands in the right order</summary>

#### 03 · Errands in the right order

You start at city 1 and must visit all `n ≤ 16` cities once, without returning. Some pairs `a b` require `a` to be visited before `b`. Print the cheapest total, or `-1`.

Line 1: `n p`. Then the `n × n` cost matrix, then `p` pairs.

**Sample input**

```input
3 1
0 5 1
5 0 5
1 5 0
2 3

```

**Sample output**

```output
10
```

<details class="spoiler">
<summary>Hint for 03</summary>

Extend a visited set only to cities whose prerequisites are inside it.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
2 1
0 1
1 0
2 1

```

```output
-1
```

**Test 2** — An edge case

```input
3 2
0 1 1
1 0 1
1 1 0
2 3
3 2

```

```output
-1
```

**Test 3** — A small random case

```input
1 0
0

```

```output
0
```

**Test 4** — A larger case

```input
4 2
0 9 1 9
9 0 9 1
9 1 0 9
9 9 9 0
3 2
4 2

```

```output
19
```

**Test 5** — Another large case

```input
4 2
0 1 9 9
9 0 1 9
9 9 0 1
1 9 9 0
4 2
4 3

```

```output
19
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · Baskets under budget</summary>

#### 04 · Baskets under budget

Given `n ≤ 40` non-negative prices (up to `10^9`) and a budget, count the subsets whose total does not exceed the budget. The empty subset counts.

Line 1: `n limit`. Line 2: the prices.

**Sample input**

```input
4 5
1 2 3 4

```

**Sample output**

```output
9
```

<details class="spoiler">
<summary>Hint for 04</summary>

Meet in the middle and count with `upper_bound`.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A second small case

```input
3 0
1 1 1

```

```output
1
```

**Test 2** — An edge case

```input
1 10
10

```

```output
2
```

**Test 3** — A small random case

```input
9 16
3 5 5 3 4 1 2 1 1

```

```output
405
```

**Test 4** — A larger case

```input
40 40000000000
1000000000 1000000000 1000000000 1000000000 1000000000 1000000000 1000000000 1000000000 1000000000 1000000000 1000000000 1000000000 1000000000 1000000000 1000000000 1000000000 1000000000 1000000000 1000000000 1000000000 1000000000 1000000000 1000000000 1000000000 1000000000 1000000000 1000000000 1000000000 1000000000 1000000000 1000000000 1000000000 1000000000 1000000000 1000000000 1000000000 1000000000 1000000000 1000000000 1000000000

```

```output
1099511627776
```

**Test 5** — Another large case

```input
34 17
1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1

```

```output
9756737702
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · Two even teams</summary>

#### 05 · Two even teams

Split `n ≤ 60` players of strength up to 100 into two teams, one with `⌊n/2⌋` players. Print the smallest difference of team totals.

Line 1: `n`. Line 2: the strengths.

**Sample input**

```input
4
3 1 1 3

```

**Sample output**

```output
0
```

<details class="spoiler">
<summary>Hint for 05</summary>

Track the number of players used as well as the total.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — A second small case

```input
2
5 9

```

```output
4
```

**Test 2** — An edge case

```input
5
10 1 1 1 1

```

```output
8
```

**Test 3** — A small random case

```input
7
48 59 34 78 36 51 17

```

```output
1
```

**Test 4** — A larger case

```input
4
100 100 100 1

```

```output
99
```

**Test 5** — Another large case

```input
6
8 8 7 1 1 1

```

```output
6
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · Cameras on the tree</summary>

#### 06 · Cameras on the tree

A tree has `n ≤ 2·10^5` junctions, each with a camera price up to `10^9`. Every corridor needs a camera at one end at least. Print the smallest total price.

Line 1: `n`. Line 2: the prices. Then `n-1` edges.

**Sample input**

```input
3
5 1 5
1 2
2 3

```

**Sample output**

```output
1
```

<details class="spoiler">
<summary>Hint for 06</summary>

Two states per junction; an unguarded junction forces all children to be guarded.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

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
10 1 1 1
1 2
1 3
1 4

```

```output
3
```

**Test 3** — A small random case

```input
4
1 1 100 100
1 2
1 3
2 4

```

```output
2
```

**Test 4** — A larger case

```input
5
1000000000 1000000000 1000000000 1000000000 1000000000
1 2
2 3
3 4
4 5

```

```output
2000000000
```

**Test 5** — Another large case

```input
4
1 10 10 1
1 2
2 3
3 4

```

```output
11
```

</details>

</details>

### Where to return if you get stuck

- Task 01: assignments in [[CPX-03.01]].
- Task 02: branching in [[CPX-03.02]].
- Task 03: visited sets in [[CPX-03.03]].
- Task 04: halves in [[CPX-03.04]].
- Task 05: the lamp row in [[CPX-03.06]].
- Task 06: tree states in [[CPX-03.07]].
