## The 60-second version

**When a transition looks like "cheapest over all earlier states" and the cost has one product of an old quantity and a new one, each old state is a straight line.** The next value is the lowest line at one point, and there are fast structures for that.

- **Recognise it** by expanding the formula ([[DP-08.01]]).
- **Sorted slopes and queries:** a deque in linear time ([[DP-08.02]]).
- **Any order:** a Li Chao tree ([[DP-08.03]]).
- **Spot it in stories** about blocks and batches ([[DP-08.04]]).
- **On trees:** insert on the way down, undo on the way up ([[DP-08.05]]).

## Use this when

**A quadratic DP is too slow** and the state count is large.

**The cost contains** `(P_i - P_j)^2`, `a_j · b_i`, or `(i - j) · w_j`.

**You need the minimum or maximum of many linear functions** at given points.

**Not this article:**
- `n` of a few thousand: the double loop is enough.
- Two mixed products: a line cannot express them.
- Range minima with no products: use [[DS-09]] or a sliding window.

## When you're stuck on a problem like this

Work through these in order and stop at the first that gives a next step.

1. **Write the slow recurrence** and test it on small cases.
2. **Expand the cost** and mark terms with `j` only, `i` only, both.
3. **Exactly one mixed product?** Then name the slope and the point.
4. **Are slopes sorted?** Check the signs of the data.
5. **Are queries sorted?** If both, use the deque.
6. **Otherwise, Li Chao** over the range of query points.
7. **Is it a tree?** Add an undo log.
8. **Compare with the slow version** on random data.

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Line for `j` | slope from the mixed term, intercept from `j` only |
| Useless middle line | cross products in 128 bits |
| Front pop | while the next line is no worse at `x` |
| Li Chao insert | keep the winner at mid, push the loser one way |
| Maximum | negate lines and answer |
| Tree path | record changes, undo to a mark |

**Numbers to remember.** A range of `2·10^6` gives about 21 levels. A hull does each line at most one push and one pop.

**Before you submit.** Check that dp values and squared prefix sums fit in 64 bits, that the Li Chao range covers every query point, and that the line for the current index is added after its query, never before.

**The three most common bugs.** A wrong inequality in the hull test. Unsorted queries fed to the deque. An intercept that still depends on `i`.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded.

**Run your code locally.** Open `learn/work/DP-08/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Stepping stones

Stones have heights. Jumping forward from stone `j` to stone `i` costs `(h_i - h_j)^2 + c`. Print the cheapest total from the first to the last stone (`n ≤ 2·10^5`, `|h| ≤ 10^6`).

The first line holds `n c`, then the heights.

**Sample input**

```input
3 2
1 3 6

```

**Sample output**

```output
17
```

<details class="spoiler">
<summary>Hint for 01</summary>

Lines of slope `-2 h_j`; the heights are unsorted, so use a Li Chao tree.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
4 2
1 3 6 2

```

```output
3
```

**Test 2** — An edge case

```input
1 5
7

```

```output
0
```

**Test 3** — A small random case

```input
2 17
-2 -1

```

```output
18
```

**Test 4** — A larger case

```input
3 1000000
-1000000 0 1000000

```

```output
2000002000000
```

**Test 5** — Another large case

```input
4 0
-5 -9 -1 -5

```

```output
0
```

</details>

<details class="spoiler">
<summary>Task 02 · Lowest price on the rise</summary>

#### 02 · Lowest price on the rise

Lines are given with non-increasing slopes, then query points in non-decreasing order. Print the minimum at each point (`n, q ≤ 2·10^5`).

The first line holds `n q`, then `m b` per line, then the points.

**Sample input**

```input
3 4
2 0
0 4
-1 9
0
2
4
6

```

**Sample output**

```output
0
4
4
3
```

<details class="spoiler">
<summary>Hint for 02</summary>

The deque hull.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
1 1
3 4
5

```

```output
19
```

**Test 2** — An edge case

```input
3 3
1 5
1 2
1 9
-1
0
1

```

```output
1
2
3
```

**Test 3** — A small random case

```input
2 6
6 25
1 27
-13
-6
-4
5
5
9

```

```output
-53
-11
1
32
32
36
```

**Test 4** — A larger case

```input
2 2
1000000 1000000000000
-1000000 1000000000000
-1000000
1000000

```

```output
0
0
```

**Test 5** — Another large case

```input
3 2
100000 -10000000000
0 0
-100000 10000000000
0
200000

```

```output
-10000000000
-10000000000
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · Highest line</summary>

#### 03 · Highest line

Given `n` lines and `q` points in any order (`|x| ≤ 10^6`), print the **largest** value at each point.

The first line holds `n q`, then the lines, then the points.

**Sample input**

```input
3 3
1 0
-1 6
0 2
1
3
7

```

**Sample output**

```output
5
3
7
```

<details class="spoiler">
<summary>Hint for 03</summary>

Negate the lines and negate the answer.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
1 1
0 0
0

```

```output
0
```

**Test 2** — An edge case

```input
2 3
1 0
-1 0
-5
0
5

```

```output
5
0
5
```

**Test 3** — A small random case

```input
6 3
-1 -7
7 -61
-4 42
-1 -57
-9 67
-7 -68
18
-15
-153431

```

```output
65
202
1380946
```

**Test 4** — A larger case

```input
2 2
1000000 1000000
-1000000 -1000000
1000000
-1000000

```

```output
1000001000000
999999000000
```

**Test 5** — Another large case

```input
2 6
-6 49
9 64
20
566580
12
-3
674034
12

```

```output
244
5099284
172
67
6066370
172
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · Loading vans</summary>

#### 04 · Loading vans

Split the values, kept in order, into consecutive blocks. A block costs the square of its sum plus `c`. Print the smallest total (`n ≤ 2·10^5`, values non-negative).

The first line holds `n c`, then the values.

**Sample input**

```input
3 5
2 2 3

```

**Sample output**

```output
32
```

<details class="spoiler">
<summary>Hint for 04</summary>

Prefix sums are sorted query points.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A second small case

```input
1 0
0

```

```output
0
```

**Test 2** — An edge case

```input
4 1000000
1 2 3 4

```

```output
1000100
```

**Test 3** — A small random case

```input
2 71
4 1

```

```output
96
```

**Test 4** — A larger case

```input
3 0
1000000 1000000 1000000

```

```output
3000000000000
```

**Test 5** — Another large case

```input
1 189
6

```

```output
225
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · Printing in batches</summary>

#### 05 · Printing in batches

Page `i` uses `a_i` ink and has weight `t_i`. A batch that ends at page `i` and starts after page `j` costs `s` plus `t_i` times the ink of the batch. Print the cheapest way to print all pages (ink total and `t_i` up to `10^6`).

The first line holds `n s`, then the inks, then the weights.

**Sample input**

```input
3 10
2 3 1
1 2 3

```

**Sample output**

```output
28
```

<details class="spoiler">
<summary>Hint for 05</summary>

Slope is minus the ink total at `j`; the weights come in any order.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — A second small case

```input
1 7
0
5

```

```output
7
```

**Test 2** — An edge case

```input
4 0
5 5 5 5
4 3 2 1

```

```output
20
```

**Test 3** — A small random case

```input
2 87
16 18
2 13

```

```output
440
```

**Test 4** — A larger case

```input
3 1000
10 20 30
1000000 1 500000

```

```output
15002030
```

**Test 5** — Another large case

```input
8 87
5 17 12 14 9 15 14 13
13 19 26 3 8 15 12 7

```

```output
675
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · Guests on the trail</summary>

#### 06 · Guests on the trail

A rooted tree gives each vertex a line and a point. For each vertex, print the minimum, at its own point, over the lines on the path from the root to it (`n ≤ 10^5`, `|x| ≤ 10^6`).

The first line holds `n`, then the parents of vertices 2 to `n`, then `m b x` per vertex.

**Sample input**

```input
3
1 1
0 10 3
1 0 3
-1 0 3

```

**Sample output**

```output
10 3 -3
```

<details class="spoiler">
<summary>Hint for 06</summary>

Depth-first walk with an undo log.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — A second small case

```input
1

2 3 4

```

```output
11
```

**Test 2** — An edge case

```input
3
1 2
5 0 100
-5 0 -100
0 -1000 0

```

```output
500 -500 -1000
```

**Test 3** — A small random case

```input
8
1 1 3 2 4 6 3
9 16 -10
3 14 -10
2 32 1
6 -7 1
0 27 -4
-8 40 7
6 -8 -7
3 -28 -9

```

```output
-74 -74 25 -1 -20 -16 -50 -65
```

**Test 4** — A larger case

```input
4
1 2 3
0 9 0
0 8 0
0 7 0
0 6 0

```

```output
9 8 7 6
```

**Test 5** — Another large case

```input
4
1 1 1
9 24 -1
7 5 -2
-6 -36 -6
-3 -40 -3

```

```output
15 -9 -30 -31
```

</details>

</details>

### Where to return if you get stuck

- Task 01: the expansion in [[DP-08.01]] and the tree in [[DP-08.03]].
- Task 02: the deque in [[DP-08.02]].
- Task 03: maximum by negation in [[DP-08.03]].
- Task 04: prefix sums in [[DP-08.04]].
- Task 05: the printer example in [[DP-08.04]].
- Task 06: rollback in [[DP-08.05]].

**A habit worth forming.** Before writing any hull, write on paper the three piles for your own recurrence and name the slope, the intercept and the point in words. If one of the three needs the word "and", or depends on both indices, the separation is not finished. Then write the slow version anyway: it is ten lines, it is the oracle for your random test, and it often reveals an off-by-one in the recurrence that no hull would have shown.

**If the fast version disagrees with the slow one,** swap the hull for a plain list that stores every line and takes the minimum by looping. When that list agrees with the slow recurrence, the algebra is right and the bug is in the structure. When it does not, the fault is in the slopes, the intercepts or the order in which lines are added. This one step halves the search.
