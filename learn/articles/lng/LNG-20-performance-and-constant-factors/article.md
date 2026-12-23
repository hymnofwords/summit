## The 60-second version

Two programs with the same `O(…)` can differ by a factor of 50. This article shows where the factor comes from, and which part of it you get for free.

- **The way to the memory** counts more than the arithmetic: walk along the rows, avoid jumps ([[LNG-20.01]]).
- **Random decisions** in a hot loop are expensive: calculate values in place of jumping ([[LNG-20.02]]).
- **The compiler** already does a lot, if you let it: constants, small functions, no hidden copies ([[LNG-20.03]]).
- **Two pragmas** allow it to use the wide registers of modern processors ([[LNG-20.04]]).
- **Input and output**: two lines, and `'\n'` in place of `endl` ([[LNG-20.05]]).
- **Several numbers per instruction**, if the rounds of the loop are independent ([[LNG-20.06]]).
- **64 yes-or-no answers per step** with bitsets ([[LNG-20.07]]).
- **Measure**, or you will improve the wrong place ([[LNG-20.08]]).

The numbers in these sections were measured on one computer. Yours will be different. The relations are similar.

## Use this when

- **The algorithm has the right order of growth**, but the time limit is missed by a small factor.
- **`n² ` with `n` around 10^5** and a very simple inner loop.
- **Large input or output**, 10^6 numbers and more.
- **Yes-or-no tables** that are combined row by row.

**Not this article:**

- The growth is wrong. No trick turns `n²` into `n·log n`: [[CPX-01]].
- The program gives wrong answers. First right, then fast.
- Bit operations in themselves: [[BITS-01]] and [[BITS-02]].

## When you're stuck on a problem like this

1. **Measure with the largest input.** By which factor is it too slow? Above 5: look for another algorithm.
2. **Double `n`.** Does the ratio agree with your calculation? If not, there is a hidden loop.
3. **Input and output first.** They are the cheapest win.
4. **Find the hot loop.** Everything else is unimportant.
5. **Ask four questions about it:** Does it jump through memory? Does it decide randomly? Does it copy or allocate something? Does it divide by an unknown number?
6. **Can the data be made smaller?** `int`, `char`, bits, compressed coordinates.
7. **Change one thing, and measure again.** Take back what brings nothing.

## Cheat card

| Slow | Fast | Factor in the measurement |
|---|---|:---:|
| sum by columns | sum by rows | 12 |
| matrix product `i, j, k` | `i, k, j` | 2.4 |
| random jumps | neighbours | 56 |
| `set`, then walk | `vector`, `sort`, walk | 1.6 for the walk alone |
| random `if` in a hot loop | mask | 11 |
| `cin` without the two lines | with them | 13 |
| `endl` | `'\n'` | 29 |
| `vector` by value, 1000 strings | `const&` | enormous |
| `map<int, int>`, 2·10^5 keys | `unordered_map` | 2.5 |
| knapsack with `char` | bitset | 11 |
| `% m` with unknown `m` | constant `m` | 1.7 |

**The order of the levels**

| Level | typical factor |
|---|---|
| another algorithm | 10 to 10,000 |
| another data structure or arrangement | 2 to 50 |
| input and output | 2 to 30 |
| loops, types, copies | 2 to 10 |
| pragmas | 1 to 10 |
| tricks in single lines | 1 to 1.5 |

**The mistakes that cost the most time**

1. Improving without measuring.
2. `endl` in a loop.
3. A large object passed by value.
4. A loop measured whose result nobody uses.
5. `-O0` as a basis for decisions.

**An example of the whole process.** "Given 3000 points; count the triples in which …" Your solution takes 6 seconds, the limit is 2. Step 1: factor 3, so small means may be enough. Step 2: 1500 points take 0.75 seconds: ratio 8, `n³` as planned. Step 4: the hot loop asks for each pair `(i, j)` and each `k` whether two conditions hold. Step 5: it decides randomly. Step 6: conditions are yes or no, so a bitset per point is enough, and "both conditions" is an "and". The loop over `k` becomes `(A[i] & A[j]).count()` with 47 words in place of 3000 steps. Now the program takes a small part of a second, and no pragma was necessary.

**Which section first?** [[LNG-20.05]] and [[LNG-20.08]] are useful from the first contest on. [[LNG-20.01]] and [[LNG-20.03]] change the way you write programs in general. [[LNG-20.07]] is an algorithmic tool in its own right. The rest is for tight limits.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded.

**Run your code locally.** Open `learn/work/LNG-20/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Tables of products

Given two `n x n` integer matrices (`n ≤ 200`, entries up to `10^6` in absolute value), print their product.

The first line holds `n`, then the rows of `A`, then the rows of `B`.

**Sample input**

```input
2
1 2
3 4
5 6
7 8

```

**Sample output**

```output
19 22
43 50
```

<details class="spoiler">
<summary>Hint for 01</summary>

Flat arrays, loop order `i, k, j`, 64-bit entries.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
1
-3
4

```

```output
-12
```

**Test 2** — An edge case

```input
2
1 0
0 1
9 8
7 6

```

```output
9 8
7 6
```

**Test 3** — A small random case

```input
3
-4 -2 -5
-2 -4 -5
-7 8 -3
0 -9 4
-5 -9 -1
-5 -7 -1

```

```output
35 89 -9
45 89 1
-25 12 -33
```

**Test 4** — A larger case

```input
2
1000000 1000000
1000000 1000000
1000000 1000000
1000000 1000000

```

```output
2000000000000 2000000000000
2000000000000 2000000000000
```

**Test 5** — Another large case

```input
4
-84038 990875 -707433 664657
839233 -461645 -253966 782451
-509209 20863 883747 583357
152810 183084 -99111 406619
-236212 863590 -98598 339334
-341995 374163 -753879 -274429
718917 247124 674069 329142
-448681 448969 -59685 162296

```

```output
-1125828089047 421761102146 -1255242583323 -425416526081
-574007995574 840557897570 47386580032 454866856851
486745774505 48362664920 595367605403 207037423713
-352404170626 358535065639 -244166650890 34981113966
```

</details>

<details class="spoiler">
<summary>Task 02 · Everything above the bar</summary>

#### 02 · Everything above the bar

Given `n` values and `q` thresholds (`n, q ≤ 2·10^5`), print for each threshold the sum of the values that are at least it.

The first line holds `n q`, then the values, then one threshold per line.

**Sample input**

```input
4 3
7 2 9 4
5
2
10

```

**Sample output**

```output
16
22
0
```

<details class="spoiler">
<summary>Hint for 02</summary>

A faster loop is not enough here: sort once and use prefix sums.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
1 1
5
5

```

```output
5
```

**Test 2** — An edge case

```input
3 2
-1 -2 -3
-2
0

```

```output
-3
0
```

**Test 3** — A small random case

```input
3 4
150999571 -620681920 -370126736
-620681920
-370126736
-370126736
-370126736

```

```output
-839809085
-219127165
-219127165
-219127165
```

**Test 4** — A larger case

```input
3 1
1000000000 1000000000 1000000000
1

```

```output
3000000000
```

**Test 5** — Another large case

```input
5 4
9 6 8 -2 9
6
6
-2
-2

```

```output
32
32
30
30
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · Switches in a range</summary>

#### 03 · Switches in a range

Given `n` unsigned 64-bit numbers and `q` ranges (`n, q ≤ 2·10^5`), print the number of one bits in each range.

The first line holds `n q`, then the numbers, then `l r` per line.

**Sample input**

```input
3 2
255 256 1023
1 3
2 2

```

**Sample output**

```output
19
1
```

<details class="spoiler">
<summary>Hint for 03</summary>

Count each number once with the builtin, then prefix sums.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
1 1
0
1 1

```

```output
0
```

**Test 2** — An edge case

```input
2 2
18446744073709551615 4294967296
1 2
2 2

```

```output
65
1
```

**Test 3** — A small random case

```input
1 6
13
1 1
1 1
1 1
1 1
1 1
1 1

```

```output
3
3
3
3
3
3
```

**Test 4** — A larger case

```input
3 1
9223372036854775808 1099511627775 1
1 3

```

```output
42
```

**Test 5** — Another large case

```input
8 2
712925489472898384 5 7 14 7527085415469920106 12894420508755752367 105441223932196584 4
5 8
4 6

```

```output
98
73
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · The long ledger</summary>

#### 04 · The long ledger

Read integers until the end of input, at most `10^6` of them, each up to `10^12` in absolute value. Print how many there are, their sum and the largest.

Integers separated by whitespace.

**Sample input**

```input
3 1 4 1 5

```

**Sample output**

```output
5 14 5
```

<details class="spoiler">
<summary>Hint for 04</summary>

Untie `cin`, or use a block reader; start the maximum very low.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A second small case

```input
-5 -2 -9

```

```output
3 -16 -2
```

**Test 2** — An edge case

```input
4 0 7

```

```output
3 11 7
```

**Test 3** — A small random case

```input
0 0 0 0 -897959538285 -50 58492563053

```

```output
7 -839466975282 58492563053
```

**Test 4** — A larger case

```input
2000000000 2000000000 2000000000

```

```output
3 6000000000 2000000000
```

**Test 5** — Another large case

```input
-364081566788 0 0 -332957412312 -1 -34 926658921928

```

```output
7 229619942793 926658921928
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · All the reachable totals</summary>

#### 05 · All the reachable totals

Given `n ≤ 1000` item sizes, each up to `10^5`, print how many totals from 1 to `10^5` can be formed by choosing a subset.

The first line holds `n`, then the sizes.

**Sample input**

```input
3
2 4 6

```

**Sample output**

```output
6
```

<details class="spoiler">
<summary>Hint for 05</summary>

A bitset of size 100001 and one shift-or per item.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — A second small case

```input
1
100000

```

```output
1
```

**Test 2** — An edge case

```input
2
100000 100000

```

```output
1
```

**Test 3** — A small random case

```input
7
1 51841 62521 12 2 61169 4

```

```output
63
```

**Test 4** — A larger case

```input
4
99999 1 2 3

```

```output
8
```

**Test 5** — Another large case

```input
10
37107 47978 69 70 2 3 9 6 5 40

```

```output
567
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · Trios of friends</summary>

#### 06 · Trios of friends

A graph has `n ≤ 1500` people and `m ≤ 2·10^5` friendship lines, which may repeat or join a person to themself. Count the trios who are all friends with each other.

The first line holds `n m`, then `m` pairs.

**Sample input**

```input
3 6
1 2
2 3
3 1
1 2
2 3
3 1

```

**Sample output**

```output
1
```

<details class="spoiler">
<summary>Hint for 06</summary>

Adjacency bitsets; the common friends of each distinct edge, divided by three.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — A second small case

```input
3 3
1 2
2 3
3 1

```

```output
1
```

**Test 2** — An edge case

```input
3 6
1 2
2 1
2 3
1 3
3 3
1 1

```

```output
1
```

**Test 3** — A small random case

```input
8 12
5 3
3 8
5 1
1 5
5 6
4 4
6 7
3 8
7 5
3 8
8 4
7 8

```

```output
1
```

**Test 4** — A larger case

```input
2 2
1 1
1 2

```

```output
0
```

**Test 5** — Another large case

```input
4 0

```

```output
0
```

</details>

</details>

### Where to return if you get stuck

- Task 01: loop order in [[LNG-20.01]].
- Task 02: choosing the algorithm before tuning, then [[LNG-20.02]].
- Task 03: builtins in [[LNG-20.03]].
- Task 04: fast input in [[LNG-20.05]].
- Task 05: bitsets in [[LNG-20.07]].
- Task 06: adjacency bitsets in [[LNG-20.07]].
