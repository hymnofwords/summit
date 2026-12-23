## The 60-second version

**Expected values and counts are DPs with one extra habit each.** Expected values solve for self-loops; probabilities mind their digits; counts live under a modulus.

- **Expected steps.** `E = 1 + average of E over the next states`; move self-loops left ([[DP-06.01]]).
- **Probabilities.** Spread mass forward, sum tails directly, avoid subtracting near-equal numbers ([[DP-06.02]]).
- **Huge grid, few obstacles.** Group bad paths by the first obstacle ([[DP-06.03]]).
- **Permutations with signs.** Keep the rank of the last element; prefix sums ([[DP-06.04]]).
- **Large counts.** Sliding windows, rolling arrays, one modular inverse ([[DP-06.05]]).

## Use this when

**A random process repeats until something happens** ([[DP-06.01]]).

**The answer is a probability printed with many digits** ([[DP-06.02]]).

**A grid is too big to fill but has few special cells** ([[DP-06.03]]).

**You count permutations by comparisons between neighbours** ([[DP-06.04]]).

**The statement says modulo a prime** ([[DP-06.05]]).

**Not this article:**
- DP over subsets of items: [[DP-04]].
- Counting numbers by their digits: [[DP-05]].
- Linearity of expectation without any DP: [[PRB-01]].

## When you're stuck on a problem like this

Work down these questions and stop at the first one that gives you something to do.

1. **What can happen in one step?** Write every outcome with its chance.
2. **What is the smallest description of the state?** Counts often replace positions ([[DP-06.01]]).
3. **Does any outcome keep the state the same?** Solve for it before coding.
4. **Is there a cycle beyond self-loops?** Look for a chain you can solve from one end, or plan elimination.
5. **Is the grid too big?** Make the special cells the states ([[DP-06.03]]).
6. **Does only the relative order matter?** Keep a rank, not values ([[DP-06.04]]).
7. **Are the numbers huge?** Ask for the modulus and keep residues ([[DP-06.05]]).
8. **Compare with a brute force** on tiny sizes before trusting any formula. Enumeration of all outcomes, all permutations or every cell of a small grid takes a few minutes to write and settles most doubts about signs, ranges and off-by-one indices.

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Expected steps with idle moves | `(cost + sum of p_i E_i) / (1 - p_stay)` |
| Count of successes | one array, update from high to low |
| Tail probability | add the tail entries, smallest first |
| Paths avoiding cells | `first[i] = free(i) - sum first[j] * free(j to i)` |
| Exactly one marked cell | clean-in times clean-out, summed |
| `<` sign | new rank sums old ranks below it |
| `>` sign | new rank sums old ranks at or above it |
| Window of width `m` | `pre[t] - pre[max(0, t - m)]` |
| Probability as residue | count times `inverse(total)` |

**Numbers to remember.** A `double` has about 16 digits. `998244353` and `10^9 + 7` are prime. `n = 3000` allows an `n^2` loop.

**Before you submit.** Read the required error once more, then check the smallest case by hand, check that the probabilities add to one, and check the array sizes against the largest limits.

**The three most common bugs.** A forgotten self-loop. A negative residue after subtraction. A window that reads before the start of the array.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded. Real answers accept a small relative error.

**Run your code locally.** Open `learn/work/DP-06/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · All lamps on

There are `n ≤ 50` lamps, `k` of them already on. Each press picks one lamp uniformly at random and toggles it. Print the expected number of presses until all `n` are on for the first time. Six decimals; a relative error of `10^-6` is accepted.

One line with `n` and `k`.

**Sample input**

```input
3 0

```

**Sample output**

```output
10.000000
```

<details class="spoiler">
<summary>Hint for 01</summary>

Let `t_i` be the expected presses to go from `i` lamps on to `i+1`. A wrong press costs you a level that you must climb again.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
3 2

```

```output
7.000000
```

**Test 2** — An edge case

```input
1 1

```

```output
0.000000
```

**Test 3** — A small random case

```input
10 0

```

```output
1186.539683
```

**Test 4** — A larger case

```input
18 17

```

```output
262143.000000
```

**Test 5** — Another large case

```input
18 0

```

```output
280075.222660
```

</details>

<details class="spoiler">
<summary>Task 02 · The series</summary>

#### 02 · The series

A and B play until A has `a` wins or B has `b` wins (`a, b ≤ 2000`). A wins each game with probability `p`. Print the probability that A takes the series.

One line with `a`, `b` and `p`.

**Sample input**

```input
1 1 0.3

```

**Sample output**

```output
0.300000000
```

<details class="spoiler">
<summary>Hint for 02</summary>

State: wins still needed by each side. One row is enough; update the needs of B upward.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
2 2 0.6

```

```output
0.648000000
```

**Test 2** — An edge case

```input
1 4 0.5

```

```output
0.937500000
```

**Test 3** — A small random case

```input
12 9 0.45

```

```output
0.130764971
```

**Test 4** — A larger case

```input
200 210 0.5

```

```output
0.689485213
```

**Test 5** — Another large case

```input
300 250 0.47

```

```output
0.000198159
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · Exactly one roadblock</summary>

#### 03 · Exactly one roadblock

On an `h x w` grid (`h, w ≤ 10^5`), count paths from the top-left to the bottom-right, moving right or down, that pass through **exactly one** of `n ≤ 2000` marked cells. Modulo `10^9 + 7`. The two corners are never marked.

The first line holds `h w n`, then `n` lines `r c`.

**Sample input**

```input
3 3 1
2 2

```

**Sample output**

```output
4
```

<details class="spoiler">
<summary>Hint for 03</summary>

For each marked cell, count clean ways in from the start and clean ways out to the goal, then multiply.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
4 4 2
2 2
3 3

```

```output
8
```

**Test 2** — An edge case

```input
1 5 2
1 2
1 4

```

```output
0
```

**Test 3** — A small random case

```input
7 7 7
7 4
4 6
5 7
4 5
2 2
7 5
4 7

```

```output
278
```

**Test 4** — A larger case

```input
30 40 25
3 4
21 19
20 26
30 6
17 15
16 1
27 34
11 29
20 1
29 16
15 20
5 6
14 36
2 13
18 3
15 18
6 7
22 6
25 30
21 11
23 17
15 40
19 13
11 15
20 2

```

```output
633176681
```

**Test 5** — Another large case

```input
60 60 60
29 17
7 26
26 27
14 1
36 13
54 19
37 9
50 9
56 25
8 9
2 5
18 56
4 30
55 44
2 14
7 1
9 38
46 26
1 27
1 39
40 22
31 25
5 6
20 22
13 47
13 50
16 46
10 14
7 55
33 19
1 14
52 32
37 41
7 3
27 42
37 50
52 38
22 6
42 37
59 4
14 60
5 2
40 30
29 33
27 5
12 26
1 50
41 16
55 39
25 5
19 25
44 18
49 60
25 8
14 38
31 54
12 44
12 41
20 57
24 24

```

```output
413705218
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · Some cards are blank</summary>

#### 04 · Some cards are blank

Count permutations of `1 .. n` (`n ≤ 3000`) that obey a pattern of `n-1` cards: `<`, `>`, or `?` meaning either. Modulo `10^9 + 7`.

The first line holds `n`, the second the pattern (no second line when `n = 1`).

**Sample input**

```input
3
<>

```

**Sample output**

```output
2
```

<details class="spoiler">
<summary>Hint for 04</summary>

A blank card allows every old rank, so it takes the whole previous total.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A second small case

```input
4
???

```

```output
24
```

**Test 2** — An edge case

```input
1

```

```output
1
```

**Test 3** — A small random case

```input
7
<><?<?

```

```output
525
```

**Test 4** — A larger case

```input
8
<?>?<?>

```

```output
2520
```

**Test 5** — Another large case

```input
8
<<???<?

```

```output
3360
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · At most the target</summary>

#### 05 · At most the target

You roll `n ≤ 1000` dice; die `i` has faces `1 .. m_i`. Print the probability that the total is at most `s ≤ 10^4`, as a residue modulo `998244353`.

The first line holds `n s`, the second `m_1 ... m_n`.

**Sample input**

```input
2 4
3 3

```

**Sample output**

```output
665496236
```

<details class="spoiler">
<summary>Hint for 05</summary>

Count with a sliding window, add up the totals up to `s`, and divide once by the product of the face counts.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — A second small case

```input
2 1
6 6

```

```output
0
```

**Test 2** — An edge case

```input
1 9
6

```

```output
1
```

**Test 3** — A small random case

```input
5 1
4 4 5 1 4

```

```output
0
```

**Test 4** — A larger case

```input
4 12
2 8 4 10

```

```output
42113434
```

**Test 5** — Another large case

```input
7 8
1 1 1 5 3 2 4

```

```output
291154603
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · Landing exactly</summary>

#### 06 · Landing exactly

A token starts at square 0 and must land exactly on square `goal ≤ 10^5`. Each turn a die with faces `1 .. m` (`m ≤ 10^5`) is rolled; a roll that would go past the goal is ignored (the turn still counts). Print the expected number of turns, to six decimals.

One line with `goal` and `m`.

**Sample input**

```input
3 2

```

**Sample output**

```output
3.000000
```

<details class="spoiler">
<summary>Hint for 06</summary>

Solve the self-loop first: `F(s) = (m + sum of F over the reachable squares) / (number of useful faces)`. Keep that sum as a window.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — A second small case

```input
1 6

```

```output
6.000000
```

**Test 2** — An edge case

```input
6 1

```

```output
6.000000
```

**Test 3** — A small random case

```input
10 6

```

```output
7.587963
```

**Test 4** — A larger case

```input
100 6

```

```output
33.333333
```

**Test 5** — Another large case

```input
60 25

```

```output
28.301631
```

</details>

</details>

### Where to return if you get stuck

- Task 01: self-loops and ordering in [[DP-06.01]].
- Task 02: safe probability updates in [[DP-06.02]].
- Task 03: first-obstacle grouping in [[DP-06.03]].
- Task 04: ranks and prefixes in [[DP-06.04]].
- Task 05: windows and inverses in [[DP-06.05]].
- Task 06: the board game with a bounce in [[DP-06.01]].
