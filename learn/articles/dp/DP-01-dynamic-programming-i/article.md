## The 60-second version

Dynamic programming answers a big question by answering smaller questions of the same kind, once each, and storing the answers. Before any code, write down four things: what a **state** is, what its **value** means (one sentence), how a state is built from smaller states (the **transition**), and which states you know without any step (the **base cases**). Then fill the table in an order in which every cell comes after the cells it reads. The answer is the cell that means "the whole problem".

- A state is the few facts about the past that the future depends on. The row number alone is enough for "no two neighbours"; a bit string with a rule on runs needs the last bit and the run length ([[DP-01.01]], [[DP-01.03]]).
- Memoisation is the plain recursion plus a memory; a table is a loop that fills the same answers in dependency order. Both do one real computation per state ([[DP-01.02]]).
- To count, add the ways of the smaller states. To optimise, take the `min` or `max` over every possible last piece ([[DP-01.03]], [[DP-01.04]]).
- Sequences are counted by deciding the last part; sets by deciding one size at a time. The loop order can change one into the other ([[DP-01.05]]).
- A number can be a state (operations on it), and so can a position with the last digit ([[DP-01.06]]). A grid cell is a state with two coordinates ([[DP-01.07]]).
- When what you may do next depends on what you did last, give each situation its own value ([[DP-01.08]]).
- Work out the sentence, the transition, the base case, the order, the answer cell and the cost before you write a loop ([[DP-01.09]]).

## Use this when

**The question has a "last step"** and what is left after it is a smaller problem of the same kind: a count of strings, a best total of a row, a cheapest cover ([[DP-01.01]], [[DP-01.03]], [[DP-01.04]]).

**A plain recursion repeats the same call** many times, so that a table or a memory would answer each question once ([[DP-01.02]]).

**You count or optimise over sequences, cuts, routes in a grid, or operations on a number** ([[DP-01.05]], [[DP-01.06]], [[DP-01.07]]).

**The rule says "not two in a row", "at most one", "after this you must rest"** and so asks for a small memory of the past ([[DP-01.03]], [[DP-01.08]]).

**Not this article:**
- Problems where a greedy choice or a sort is enough: [[ADH-01]].
- Knapsack, longest increasing subsequence and edit distance, the classic states: [[DP-02]].
- Dynamic programming over intervals or over subsets of items: [[DP-03]], [[DP-04]].
- Speeding up a table with data structures or convex hulls: [[DP-07]], [[DP-08]].

## When you're stuck on a problem like this

Walk down these seven checks in order. Stop at the first line that exposes the bug.

1. **Can you say the state in one sentence?** If not, write it down before you code ([[DP-01.09]]).
2. **Is anything the future depends on missing from the state?** A count you must hit exactly, the last choice, a flag for "sold today" ([[DP-01.08]], [[DP-01.09]]).
3. **Does the transition cover every last choice once?** A missed case gives too small an answer, a repeated case too large a count ([[DP-01.03]], [[DP-01.05]]).
4. **Are the base cases and the empty case right?** The empty choice is often allowed, and the empty object counts as one way ([[DP-01.01]], [[DP-01.03]]).
5. **Is the loop order safe?** Every cell must be written before it is read; a use-once loop runs downwards ([[DP-01.02]], [[DP-01.05]]).
6. **Is the type wide enough, and is the modulus applied?** Use `long long`; add the modulus before taking a remainder after a subtraction ([[DP-01.03]]).
7. **Have you tested against a brute force on small random inputs?** Most table bugs show up on sizes up to 8 ([[DP-01.09]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Best sum, no two neighbours | `best[i] = max(best[i-1], a[i] + best[i-2])` |
| Count strings with a rule on the last items | one cell per (last item, run) and add the cells that may come before |
| Count cuts of a text into words | `ways[i] += ways[i - len]` for every word that ends at `i` |
| Best over the last piece | `best[len] = max(price[f] + best[len - f])` over `f` |
| Ordered count, no equal neighbours | `ends[s][p] = total[s-p] - ends[s-p][p]` |
| Unordered use-once count | `for part: for (s = n; s >= part; --s) ways[s] += ways[s - part]` |
| Fewest operations to a number | look back: `v-1`, `v/2` if even, `v/3` if divisible |
| Grid route right and down | `best[r][c] = a[r][c] + max(best[r-1][c], best[r][c-1])` |
| Largest free square | `side[r][c] = 1 + min(side[r-1][c], side[r][c-1], side[r-1][c-1])` |
| A rule that depends on the last move | one value per situation, all new values computed from the old ones |
| Exactly `k` blocks | `cost[j][i] = min over cut of cost[j-1][cut] + blockCost(cut, i)` |

**Numbers to remember.** Work is the number of states times the cost of a transition. A table of `n` cells with two lookups each is `O(n)`; a table `n × k` with an inner loop over `n` is `O(k n²)`. A plain recursion that branches twice with no memory is exponential: about `1.6^n` calls for `n` levels of the corridor recurrence. Sums reach `10^14` easily: use `long long`. A table of `10^8` cells of `long long` takes 800 MB.

**The three most common bugs.** A state that leaves out something the future needs (for example the number of blocks). A table cell read before it is written, or a use-once loop that runs upwards. A minimum table that starts at 0, or an infinity that overflows when a price is added to it.

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They practise a state with the last two bits (01), a rod with an extra cost per cut (02), a grid with one extra yes-or-no in the state (03) and a row that is closed into a circle (04).

**Run your code locally.** Open `learn/work/DP-01/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Quiet bits

A radio sends a message of `n` bits (`1 ≤ n ≤ 10^6`). The receiver mistakes the pattern `010`, three neighbouring bits in this order, for an alarm. Count the messages of length `n` that do not contain `010` anywhere. Print the count modulo `10^9 + 7`.

**Sample input**

```input
5

```

**Sample output**

```output
21
```

<details class="spoiler">
<summary>Hint for 01</summary>

Build the message from left to right. To decide whether the next bit is allowed you need to know the last two bits, so the state is the pair of the last two bits: four states. A new bit `c` after the pair `ab` is allowed unless `a = 0`, `b = 1` and `c = 0`. The new pair is `bc`. Start with the four strings of length 2, one for each pair, and repeat the step `n - 2` times, taking the remainder after every addition. For `n = 1` print 2. In the sample, the totals for lengths 1 to 5 are 2, 4, 7, 12 and 21: of the 32 strings of length 5, 11 contain `010`.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A single bit

```input
1

```

```output
2
```

**Test 2** — Two bits: all four messages are allowed

```input
2

```

```output
4
```

**Test 3** — Three bits: only `010` itself is missing

```input
3

```

```output
7
```

**Test 4** — The largest message, a million bits

```input
1000000

```

```output
835902989
```

</details>

#### 02 · Rod with a fee

A rod has length `n` (`1 ≤ n ≤ 2000`). A piece of length `k` sells for `p_k` (`1 ≤ p_k ≤ 10^9`). You may cut the rod into any number of pieces of whole lengths, or not cut it at all. Every cut costs a fixed fee `f` (`0 ≤ f ≤ 10^9`), so a rod cut into `m` pieces costs `m - 1` fees. Print the largest value of the total price of the pieces minus the fees.

The first line holds `n` and `f`, and the second line the prices `p_1 … p_n`.

**Sample input**

```input
5 1
1 5 8 9 10

```

**Sample output**

```output
12
```

<details class="spoiler">
<summary>Hint for 02</summary>

Let `best[len]` be the largest net value of a rod of length `len`. Either you sell it whole, which gives `p_len` and costs no fee, or you cut off a first piece of length `first` (less than `len`), which gives `p_first - f + best[len - first]`: the fee is paid once for that cut, and the rest is the same problem for a shorter rod. Take the maximum over all choices. The table has `n` cells and each tries up to `n` first pieces, which is about two million steps. Use `long long`. In the sample the whole rod sells for 10, but cutting it into pieces of 2 and 3 gives `5 + 8 - 1 = 12`.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A rod of length 1: nothing can be cut

```input
1 7
3

```

```output
3
```

**Test 2** — A fee so large that cutting never pays

```input
3 100
1 5 9

```

```output
9
```

**Test 3** — A rod of length 4 where several ways to sell it tie

```input
4 2
2 5 7 8

```

```output
8
```

**Test 4** — A big input: length 2000, a fee of 7 and prices close to three times the length, with some noise and a few large prices

This case is too long to print here. The local checker runs it as test 4 of this task.

</details>

#### 03 · One lucky step

A grid has `h` rows and `w` columns (`1 ≤ h, w ≤ 500`) of integers, each between `-10^6` and `10^6`. A route starts in the top-left cell and ends in the bottom-right cell, moving one step right or one step down each time. The score of a route is the sum of the numbers in the cells it visits, both ends included, except that **one cell of the route may be waived**: that cell counts 0 instead of its number. You may also choose not to waive any. Print the largest possible score.

**Sample input**

```input
3 3
2 -7 3
-4 5 -6
1 -8 4

```

**Sample output**

```output
7
```

<details class="spoiler">
<summary>Hint for 03</summary>

Use two tables of the same shape. `kept[r][c]` is the best score of a route to the cell `(r, c)` with no waiver used. `waived[r][c]` is the best score of a route to the cell with the waiver already used somewhere on the way. The first one is the usual table of a route right and down. For the second, either the waiver was used earlier, which gives the larger of the two cells before it in `waived`, plus the number of this cell, or you waive this very cell, which gives the larger of the two cells before it in `kept`, plus 0. The start cell has `kept` equal to its number and `waived` equal to 0. The answer is the larger of the two values at the last cell. Use `long long`. In the sample, the route `2, -4, 5, -6, 4` with the `-6` waived scores `2 - 4 + 5 + 4 = 7`.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A single cell with a negative number: waive it

```input
1 1
-5

```

```output
0
```

**Test 2** — A single row of four cells with two negative numbers, only one of which can be waived

```input
1 4
3 -1 -2 4

```

```output
6
```

**Test 3** — A 2 by 2 grid in which every number is negative

```input
2 2
-1 -2
-3 -4

```

```output
-3
```

**Test 4** — A big grid of 500 by 500 with numbers between -10^6 and 10^6

This case is too long to print here. The local checker runs it as test 4 of this task.

</details>

#### 04 · Circle of houses

`n` houses stand on a circle (`1 ≤ n ≤ 10^5`), and house `i` holds `a_i` units of gold (`-10^9 ≤ a_i ≤ 10^9`; a negative number is a fine to pay). A thief visits some of the houses, never two houses that are neighbours on the circle. The last house and the first house are neighbours too (if `n = 1` there is only one house, and if `n = 2` the two houses are neighbours). Visiting no house at all is allowed. Print the largest total of gold the thief can collect.

**Sample input**

```input
5
2 3 2 7 1

```

**Sample output**

```output
10
```

<details class="spoiler">
<summary>Hint for 04</summary>

A row of houses (no wrap-around) is the "no two neighbours" table: `best[i] = max(best[i-1], a[i] + best[i-2])`, with the empty choice allowed. On a circle, the first and the last house cannot both be visited. So the best choice either does not use the first house or does not use the last, and you can solve two rows: houses `1` to `n - 1`, and houses `2` to `n`. Print the larger of the two answers. For `n = 1` the answer is `max(0, a_1)`. In the sample, visiting the houses with 3 and 7 gives 10, and no better choice exists on the circle `2 3 2 7 1`.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — One house with a negative number: visit nothing

```input
1
-4

```

```output
0
```

**Test 2** — Two houses, which are neighbours: only one can be visited

```input
2
5 9

```

```output
9
```

**Test 3** — Four houses where the two largest numbers are neighbours across the wrap-around

```input
4
6 1 1 6

```

```output
7
```

**Test 4** — A big circle of 100,000 houses

This case is too long to print here. The local checker runs it as test 4 of this task.

</details>
