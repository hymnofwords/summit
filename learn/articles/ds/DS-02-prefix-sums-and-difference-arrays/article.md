## The 60-second version

A sum over positions 3 through 7 is the total through 7 minus the total through 2. **Prefix sums make repeated range queries cheap when the values stay fixed.** If many range additions come first and you only need the final array, record where each change starts and where it stops. One running total then rebuilds all the values.

- **Prefix sums** ([[DS-02.01]]). Build `P[0] = 0`, `P[i + 1] = P[i] + a[i]` once. The sum of `a[l … r − 1]` is `P[r] − P[l]`, in `O(1)`. Use `long long`. The table works for sums, xor and counts, not for maximum or minimum. It is static: an update means a rebuild.
- **Counting with a table** ([[DS-02.02]]). Turn a yes-or-no property into 0 or 1 and take prefix sums. One table per letter answers "how many `c` in this range" in `O(1)`. A running balance, its lowest value and its first dip need only one pass. For non-negative values, the first position that reaches a target is a binary search on `P`.
- **Difference array** ([[DS-02.03]]). To add `x` to every cell in the inclusive range `[l, r]`, write `D[l] += x` and `D[r + 1] -= x`. Give `D` a spare slot. If `D` starts at zero, its running sum gives the amount to add to each original value. For a timeline with inclusive endpoints, count `+1` at the start and `−1` just after the end.
- **Best stretch** ([[DS-02.04]]). Keep the best sum of a stretch that ends here: `ending = max(a[i], ending + a[i])`. The answer is the largest `ending`. Start from `a[0]` when the stretch must be non-empty. One deletion needs a second state.

## Use this when

**You are on Ladder days 135 to 140.** These days are the ranges block. Day 139 is a contest day and day 140 is a review day. Use the four tasks below on day 138, and for each one write down which of the four tools it needs before you code.

**A statement asks for the sum of a range, many times.** Build prefix sums and answer each query with a subtraction ([[DS-02.01]]).

**A statement asks "how many of this kind in a range".** Mark the kind with 0 or 1 and take prefix counts ([[DS-02.02]]).

**A statement applies many range edits and reads the array once.** Use a difference array ([[DS-02.03]]). If reads and edits are mixed, move on to [[DS-08]].

**A statement asks for the best consecutive stretch.** Roll a running best that ends here ([[DS-02.04]]).

**Not this article:**
- Rectangles in a grid: [[DS-05]].
- Maximum or minimum over a range: [[DS-07]].
- Windows with a fixed length: [[SRC-02]].

## When you're stuck on a problem like this

Walk down these eight checks in order. Stop at the first one that explains the failure.

1. **Does the table have a front slot?** `P[0] = 0` and `n + 1` entries ([[DS-02.01]]).
2. **Are the ends half-open or inclusive?** Test a range of one value, and the whole array.
3. **Is every sum 64-bit?** A table of values up to 10⁹ reaches 2 · 10¹⁴ for 2 · 10⁵ values.
4. **Does the operation have an inverse?** Sum, xor and counts do. Maximum and minimum do not.
5. **Is the difference array big enough?** It needs `n + 1` slots, and the down-flag goes at `r + 1` ([[DS-02.03]]).
6. **Did you take the running sum at the end?** `D` holds the changes, not the values.
7. **Is the stretch allowed to be empty?** A non-empty stretch starts from `a[0]`, so an all-negative array gives its largest single value ([[DS-02.04]]).
8. **Do the loops run once?** Build the tables before the query loop, never inside it.

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| prefix table | `vector<long long> P(n + 1); P[i + 1] = P[i] + a[i];` |
| sum of `[l, r)` | `P[r] - P[l]` |
| sum of 1-based `l … r` | `P[r] - P[l - 1]` |
| count of a property | `C[i + 1] = C[i] + (has(a[i]) ? 1 : 0);` |
| count of letter `c` | `L[r][c - 'a'] - L[l - 1][c - 'a']` |
| add `x` on `l … r` | `D[l] += x; D[r + 1] -= x;` |
| read the array back | `run += D[i]; a[i] = run;` |
| intervals open at once | `+1` at the start, `−1` after the end, take the largest running count |
| best stretch | `end = max(a[i], end + a[i]); best = max(best, end);` |
| best stretch with one deletion | keep two numbers: with and without a deletion |

**Sizes to remember.** A `long long` table of `2 · 10⁵` entries is 1.6 MB. A table of 26 `int` rows of the same length is 21 MB. `n · q` with both at `2 · 10⁵` is `4 · 10¹⁰`, far too slow.

**The three most common mistakes.** Using `int` for a sum or a prefix. Mixing half-open and inclusive ends. Starting the best stretch at 0 when the stretch must be non-empty.

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They practise counting a letter in many ranges (01), a running balance (02), many range additions read once (03), and the best stretch with one deletion (04). Plan about an hour and a half for all four. Before you write code, say in a comment which table you build.

**Run your code locally.** Open `learn/work/DS-02/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Letters in a range

Read `n` and `q` (`1 ≤ n ≤ 2 · 10^5`, `1 ≤ q ≤ 10^5`), then a string of `n` lowercase letters. Then read `q` queries `l r c` (`1 ≤ l ≤ r ≤ n`, `c` a lowercase letter). For each query, print on its own line how many times the letter `c` occurs among positions `l` to `r` of the string (positions start at 1).

**Sample input**

```input
8 4
bananaba
1 8 a
2 5 n
3 3 b
1 4 z
```

**Sample output**

```output
4
2
0
0
```

<details class="spoiler">
<summary>Hint for 01</summary>

Each query would cost up to `n` steps with a loop, and `n · q` is too slow. Build one prefix row per letter ([[DS-02.02]]): `L[i][c]` is how many `c` are among the first `i` letters, so a query is `L[r][c] − L[l − 1][c]`. Copy row `i` into row `i + 1` and add one to the letter at position `i + 1`. Position lists with two binary searches also work. A letter that never occurs gives 0 for every range. In the sample, the string `bananaba` has four `a` in the whole range and two `n` in positions 2 to 5.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — One letter, one query

```input
1 1
a
1 1 a
```

```output
1
```

**Test 2** — A letter that never occurs

```input
1 1
z
1 1 a
```

```output
0
```

**Test 3** — One letter repeated

```input
5 3
aaaaa
1 5 a
2 4 a
3 3 b
```

```output
5
3
0
```

**Test 4** — A repeating pattern

```input
9 4
zyxzyxzyx
1 9 z
4 6 x
9 9 x
2 2 y
```

```output
3
1
1
1
```

</details>

#### 02 · Account balance

Read `n` (`1 ≤ n ≤ 2 · 10^5`) and then `n` moves, each an integer between `−10^9` and `10^9`. The balance starts at 0 and the moves are applied in order. Print three numbers separated by spaces: the number of the first move (counting from 1) after which the balance is below zero, or `−1` if that never happens; the lowest balance after any move; and how many moves leave the balance at exactly zero.

**Sample input**

```input
7
4 -2 -3 1 3 -5 2
```

**Sample output**

```output
3 -2 2
```

<details class="spoiler">
<summary>Hint for 02</summary>

Keep a running balance and update it with each move ([[DS-02.02]]). After adding a move, test whether the balance is below zero and no earlier dip has been recorded. Keep the minimum of the balances, starting from a very large value (the opening 0 is not a move). Count the moves after which the balance equals 0. The balance can reach `2 · 10^14`, so use `long long`. In the sample the balances are `4 2 −1 0 3 −2 0`: the first dip is move 3, the lowest is −2, and zero appears twice.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A single zero move

```input
1
0
```

```output
-1 0 1
```

**Test 2** — A balance that only grows

```input
3
5 5 5
```

```output
-1 5 0
```

**Test 3** — A dip at the very first move

```input
4
-1000000000 -1000000000 1000000000 1000000000
```

```output
1 -2000000000 1
```

**Test 4** — Big moves that cancel

```input
6
1000000000 1000000000 1000000000 -1000000000 -1000000000 -1000000000
```

```output
-1 0 1
```

</details>

#### 03 · Strokes on a roof

Read `n` and `m` (`1 ≤ n ≤ 2 · 10^5`, `0 ≤ m ≤ 2 · 10^5`). A roof has `n` cells numbered from 1, all at level 0. Then `m` strokes follow, each `l r x` (`1 ≤ l ≤ r ≤ n`, `|x| ≤ 10^6`), which add `x` to every cell from `l` to `r`. After all strokes, print three numbers separated by spaces: the largest level, the smallest number of a cell that has that level, and the sum of the levels of all cells.

**Sample input**

```input
8 3
2 5 4
4 7 3
1 8 -1
```

**Sample output**

```output
6 4 20
```

<details class="spoiler">
<summary>Hint for 03</summary>

Doing each stroke with a loop costs `n · m` steps. Use a difference array ([[DS-02.03]]): add `x` at `D[l]` and subtract `x` at `D[r + 1]`, with `n + 2` slots so that `r + 1` always has a place. Then walk the cells once, keep a running sum, and track the largest level (replace it only when strictly larger, so the first cell wins), and add each level to a total. The levels reach about `2 · 10^11`, so use `long long`. In the sample the levels are `−1 3 3 6 6 2 2 −1`: the maximum 6 first appears in cell 4, and the sum is 20.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — No strokes at all

```input
1 0
```

```output
0 1 0
```

**Test 2** — Every cell goes down

```input
3 1
1 3 -2
```

```output
-2 1 -6
```

**Test 3** — Overlapping strokes with large values

```input
4 3
1 2 1000000
2 3 1000000
3 4 -1000000
```

```output
2000000 2 2000000
```

**Test 4** — Two strokes that cancel

```input
6 2
1 6 1
1 6 -1
```

```output
0 1 0
```

</details>

#### 04 · Best stretch, one deletion

Read `n` (`1 ≤ n ≤ 2 · 10^5`) and then `n` integers `a_i` with `|a_i| ≤ 10^9`. Choose a non-empty stretch of consecutive values. You may delete at most one value from inside it, as long as at least one value stays. Print the largest sum that the remaining values can have.

**Sample input**

```input
8
4 -6 3 5 -4 2 -9 1
```

**Sample output**

```output
12
```

<details class="spoiler">
<summary>Hint for 04</summary>

Start from the one-pass scan of [[DS-02.04]]: `ending = max(a[i], ending + a[i])`. Keep a second number for the best stretch that ends here and has used its deletion: either delete `a[i]` (the stretch before it must exist, so use the previous plain `ending`), or add `a[i]` to a stretch that already deleted something. The answer is the largest of all these values. Do not start any number at 0, because a stretch may not be empty. An array of only negative values has an answer equal to its largest value. Sums reach `2 · 10^14`, so use `long long`. In the sample, the stretch `4 −6 3 5` with the −6 removed gives 12.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — One negative value

```input
1
-7
```

```output
-7
```

**Test 2** — A big loss in the middle

```input
3
5 -100 5
```

```output
10
```

**Test 3** — Only negative values

```input
4
-3 -1 -2 -4
```

```output
-1
```

**Test 4** — The largest values

```input
3
1000000000 -1000000000 1000000000
```

```output
2000000000
```

</details>
