## The 60-second version

**Which part of the total do you need to remove?** In one dimension, subtract the prefix before the range from the prefix through its end. In two dimensions, subtract the strips above and to the left, then add back the corner you removed twice. A rectangle needs four table entries. For a different question, such as how many ranges sum to a multiple of k, count pairs of prefixes with equal remainders.

- In a grid, `P[i][j]` holds the sum of the rectangle from the corner to `(i, j)`. A rectangle sum is `P[r2][c2] - P[r1-1][c2] - P[r2][c1-1] + P[r1-1][c1-1]`: plus, minus, minus, plus ([[DS-05.01]]).
- A table of `(n + 1) × (m + 1)` entries, with a row and a column of zeros, removes every edge case. Sums need `long long` ([[DS-05.01]]).
- A stretch has sum zero exactly when its two end prefix sums are equal. For the **longest** one keep the first moment of each value, and start the map with `0 → 0` ([[DS-05.02]]).
- To **count** stretches, add the number of earlier equal values, **then** insert the new one. Or sort the prefix sums and add `c(c-1)/2` for each group of `c` equal values ([[DS-05.02]]).
- A stretch has a sum that is a multiple of `m` exactly when its two end prefix sums have equal remainders. In C++ the remainder of a negative number is negative, so write `((x % m) + m) % m` ([[DS-05.03]]).
- With `n >= m` entries a stretch with a sum that is a multiple of `m` always exists (pigeonhole) ([[DS-05.03]]).
- A rectangle update is four writes into a difference table, `+v`, `-v`, `-v`, `+v`, exactly **past** the rectangle's far edges. One 2D running total at the end gives the grid ([[DS-05.04]]).
- XOR is its own inverse, so the XOR of `a[l..r]` is `P[r+1] ^ P[l]`, and flipping a range is two XOR tags ([[DS-05.05]]).
- For the best rectangle, fix the top and bottom row, add the column totals into one row, and solve a one-dimensional problem on it, in `O(n² m)` in all ([[DS-05.06]]).

## Use this when

**Many sums of rectangles or stretches are needed, and the data does not change in between.** One table, then `O(1)` per question ([[DS-05.01]]).

**The question asks about stretches that add to zero, or two stretches that add to the same value.** Equal prefix values, plus a map ([[DS-05.02]]).

**The rule is "a multiple of** `m`**" or "has remainder** `r`**".** Prefix remainders, always non-negative ([[DS-05.03]]).

**Many updates to rectangles come first and the questions come afterwards.** A 2D difference array ([[DS-05.04]]).

**The operation is XOR, or "flip a range".** Prefix XOR and XOR tags ([[DS-05.05]]).

**The task asks for the best rectangle of any size.** Pairs of rows and a one-dimensional scan ([[DS-05.06]]).

**Not this article:**
- One-dimensional prefix sums and the plain difference array: [[DS-02]].
- Updates mixed with questions (a binary indexed tree, a segment tree): later chapters on trees.
- Two pointers on stretches with non-negative numbers: [[SRC-02]], [[SRC-06]].
- Counting with arrays and maps: [[DS-01]].

## When you're stuck on a problem like this

Walk down these seven checks in order. Stop at the first line that exposes the bug.

1. **Do the updates come before the questions, or are they mixed?** A table works only when the data stops changing ([[DS-05.04]]).
2. **Is the table one row and one column bigger than the grid?** Index 0 should be a row and a column of zeros ([[DS-05.01]]).
3. **Is every sum in** `long long`**?** A rectangle sum can reach `10^6 · 10^9 = 10^15` ([[DS-05.01]]).
4. **Is the empty prefix in the map?** `0 → 0` for the longest stretch and `0 → 1` for counting ([[DS-05.02]]).
5. **Do you look up before you insert?** Counting must not pair a moment with itself ([[DS-05.02]]).
6. **Can a remainder be negative?** Use `((x % m) + m) % m` every time ([[DS-05.03]]).
7. **Do the marks of a rectangle go right past its far edges?** The minus marks sit at `c2 + 1` and `r2 + 1` ([[DS-05.04]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| 2D prefix table | `P[i][j] = a[i][j] + P[i-1][j] + P[i][j-1] - P[i-1][j-1]` with row 0 and column 0 zero |
| Rectangle sum (1-based, inclusive) | `P[r2][c2] - P[r1-1][c2] - P[r2][c1-1] + P[r1-1][c1-1]` |
| Longest stretch with sum zero | `first[0] = 0;` then `if (first.count(p)) best = max(best, i - first[p]); else first[p] = i;` |
| Count stretches with sum zero | `ans += seen[p]++;` with `seen[0] = 1` at the start |
| Count by sorting | sort the `n + 1` prefix values, add `c * (c - 1) / 2` for every group of `c` equal values |
| Positive remainder | `((x % m) + m) % m` |
| Shortest stretch, sum a multiple of `m` | keep `last[r]`, take `i - last[r]` **before** you update it |
| Add `v` to a rectangle | `d[r1][c1] += v; d[r1][c2+1] -= v; d[r2+1][c1] -= v; d[r2+1][c2+1] += v;` |
| Grid from the difference table | the 2D running total, in place |
| Range XOR | `P[r+1] ^ P[l]` |
| Flip a range | `tag[l] ^= 1; tag[r+1] ^= 1;` and a running XOR |
| Best rectangle | `for top: col = 0; for bottom: col += row[bottom]; scan col` |

**Numbers to remember.** In a test of 1,000 rectangle questions on a 100 by 100 table, reading the cells one by one took about a hundred million reads, and the table took 4,000 look-ups. With the plain `%` and negative numbers allowed, the remainder search was wrong on about 1 input in 46 with one negative value, and about 1 in 12 with values from -9 to 9. For a 400 by 400 grid, pairs of rows give 80,200 pairs and about thirty-two million steps, while the number of rectangles is above six billion.

**The three most common bugs.** The empty prefix is missing from the map. The minus marks sit on the rectangle's own last row and column instead of one past it. A plain `%` is used on a negative number.

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They practise a 2D prefix table (01), equal prefix values over a pair of differences (02), prefix remainders (03) and a 2D difference array (04). Plan about an hour and a half for all four.

**Run your code locally.** Open `learn/work/DS-05/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Sunny patches

Read `n`, `m`, `a` and `b` (`1 ≤ a ≤ n ≤ 1000`, `1 ≤ b ≤ m ≤ 1000`) and then a grid of `n` rows and `m` columns of integers (`-10^9 ≤ v ≤ 10^9`): the sunshine that each plot of a field receives, positive or negative. A patch is a block of exactly `a` rows and `b` columns of neighbouring plots. Print two integers: the largest total over all patches, and the number of patches (positions of the top-left corner) that reach that total.

**Sample input**

```input
3 4 2 2
1 2 3 4
5 6 7 8
9 10 11 12
```

**Sample output**

```output
38 1
```

<details class="spoiler">
<summary>Hint for 01</summary>

Build the 2D prefix table with a row and a column of zeros. Every patch is four look-ups, so there are at most `10^6` patches and each costs `O(1)`. Run the corner over `i = a..n` and `j = b..m`. Keep the best sum and a count: reset the count to 1 on a new best, and add 1 on a tie. The sums can reach `10^15`, so use `long long` for the table.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A single negative plot, so the best sum is negative

```input
1 1 1 1
-5
```

```output
-5 1
```

**Test 2** — Every plot is 1, so every patch ties

```input
3 3 2 2
1 1 1
1 1 1
1 1 1
```

```output
4 4
```

**Test 3** — A patch that is wider than it is tall

```input
2 5 1 3
1 2 3 4 5
5 4 3 2 1
```

```output
12 2
```

**Test 4** — Four plots of 10^9, so the sum does not fit in 32 bits

```input
2 2 2 2
1000000000 1000000000
1000000000 1000000000
```

```output
4000000000 1
```

</details>

#### 02 · Equal rations

Read `n` (`1 ≤ n ≤ 2·10^5`) and then a string of `n` letters, each `A`, `B` or `C`: the kind of ration that each of `n` hikers carries, in the order they walk. A stretch of neighbouring hikers is **fair** if it holds the same number of `A`, of `B` and of `C` rations. A fair stretch has at least three hikers. Print the length of the longest fair stretch, or `0` if there is none.

**Sample input**

```input
10
AABCCBABCA
```

**Sample output**

```output
9
```

<details class="spoiler">
<summary>Hint for 02</summary>

Count the letters as you walk: `a`, `b` and `c`. A stretch is fair when `a - b` and `b - c` are the same at its two ends, because then the differences cancel and all three counts grew by the same amount. So the key of a moment is the **pair** `(a - b, b - c)`. Keep a map from key to the first moment with that key, and start it with `(0, 0) → 0`. The answer is the largest `i - first[key]`.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A single hiker

```input
1
A
```

```output
0
```

**Test 2** — The whole line is fair

```input
3
ABC
```

```output
3
```

**Test 3** — Only two kinds of ration

```input
6
AAABBB
```

```output
0
```

**Test 4** — The fair stretch is not the whole line

```input
7
ABCCABC
```

```output
6
```

</details>

#### 03 · Shortest round trip

Read `n` and `m` (`1 ≤ n ≤ 2·10^5`, `1 ≤ m ≤ 10^9`) and then `n` integers (`-10^9 ≤ a_i ≤ 10^9`): the distances, forward or backward, of the stages of a day on a circular track that is `m` metres long. Find the shortest stretch of neighbouring stages after which the runner is back at the starting point of the stretch, which means the total of the stretch is a multiple of `m`. Print its length (number of stages), or `-1` if no stretch works.

**Sample input**

```input
5 6
2 4 1 5 3
```

**Sample output**

```output
2
```

<details class="spoiler">
<summary>Hint for 03</summary>

A stretch is good exactly when its two end prefix sums have the same remainder modulo `m`. Keep the remainder of the running total, written as `((x % m) + m) % m` so that it is never negative. Store the **last** moment of each remainder in a map, starting with remainder 0 at moment 0. At each moment, first compare with the stored moment (if there is one), and then update it. The answer is the smallest difference found.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A single stage that is not a multiple of `m`

```input
1 3
4
```

```output
-1
```

**Test 2** — The only good stretch starts at the first stage

```input
3 5
2 3 1
```

```output
2
```

**Test 3** — A negative stage, so the remainder needs fixing

```input
3 5
3 -4 5
```

```output
1
```

**Test 4** — The same remainder appears three times and the last two are closest

```input
5 10
1 2 3 5 0
```

```output
1
```

</details>

#### 04 · Sticker layers

Read `n`, `m` and `q` (`1 ≤ n, m ≤ 1000`, `0 ≤ q ≤ 2·10^5`) and then `q` stickers. Each sticker is four integers `r1 c1 r2 c2` (`1 ≤ r1 ≤ r2 ≤ n`, `1 ≤ c1 ≤ c2 ≤ m`) and covers every cell from row `r1` to `r2` and from column `c1` to `c2` of a board with `n` rows and `m` columns, in every layer that it adds. Stickers may overlap. Print two integers: the largest number of layers on any cell, and the number of cells that have that many layers. With no stickers, the largest number is `0` and every cell has it.

**Sample input**

```input
3 4 3
1 1 2 3
2 2 3 4
2 3 2 3
```

**Sample output**

```output
3 1
```

<details class="spoiler">
<summary>Hint for 04</summary>

Use a difference table of `(n + 2) × (m + 2)` entries. For each sticker write `+1` at `(r1, c1)`, `-1` at `(r1, c2 + 1)`, `-1` at `(r2 + 1, c1)` and `+1` at `(r2 + 1, c2 + 1)`. Then make one 2D running total, `d[i][j] += d[i-1][j] + d[i][j-1] - d[i-1][j-1]`, and read the layers off the table. Track the best value and how many cells reach it.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — No stickers at all

```input
2 2 0
```

```output
0 4
```

**Test 2** — Two one-cell stickers in opposite corners

```input
3 3 2
1 1 1 1
3 3 3 3
```

```output
1 2
```

**Test 3** — A sticker over the whole board and one on the last cell

```input
3 3 2
1 1 3 3
3 3 3 3
```

```output
2 1
```

**Test 4** — The same sticker over a large board, twice

```input
1000 1000 2
1 1 1000 1000
1 1 1000 1000
```

```output
2 1000000
```

</details>
