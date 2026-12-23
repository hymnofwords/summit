## The 60-second version

Backtracking builds an answer one decision at a time. **Before you try the next choice, restore everything the last choice changed.** If you placed a queen, remove it and free its column and diagonals. If you appended a letter, remove it. Skip a branch only when you can explain why it cannot contain an answer you still need.

- **Choose, explore, undo** ([[SRC-04.01]]). Keep one shared state. For each allowed choice: change the state, call the function for the next step, and change the state back. The undo restores exactly what the call received. Store a copy of the state when you find an answer, never a reference to the shared one. The calls form a tree that is walked depth first, and the call stack is the current path.
- **N queens** ([[SRC-04.02]]). One queen per row, so the state is the column of each earlier queen. Three flags answer "is this square attacked": `column[x]`, `diag1[x + y]` and `diag2[x - y + n - 1]`. Set them, recurse, clear them. To find one solution, return `true` up the chain and leave the queens in place. Bit masks make the same search faster. Fixed queens limit a row to one column.
- **Pruning** ([[SRC-04.03]]). Skip a branch only when you can explain why it cannot change the answer you need. If you want one solution, you may stop at the first. If you want a count, the other solutions still matter.
- **Permutations** ([[SRC-04.04]]). A `used` array and a loop over values give all `n!` orderings in dictionary order. Swapping in place needs no array but changes the order. `next_permutation` is the shortest way to test every ordering. Use the recursion when a rule can cut a partial order early. For repeated values, sort and skip an equal neighbour.
- **Subsets and combinations** ([[SRC-04.05]]). Take or skip each item for `2^n` subsets. For `k` of `n`, call the next level with `v + 1` and stop the loop at `n - need + 1`. A running sum travels as a parameter and needs no undo. Recursion carries cut-offs and early exits that a mask loop cannot.

## Use this when

**You are on Ladder days 170 to 173.** These days are the recursion and backtracking block. Use the four tasks below on day 173, and for each one write down the state, the choices and the cut-off before you code.

**A statement says "find every way", "count all arrangements" or "does any arrangement exist", and the input is small (about 10 to 25 items).** Search by building the solution one choice at a time ([[SRC-04.01]]).

**A statement places pieces on a board so that none attacks another.** Go row by row and keep flags for columns and diagonals ([[SRC-04.02]]).

**A search is correct but too slow, and many partial answers are hopeless.** Add a cut-off at the top of the call ([[SRC-04.03]]).

**A statement asks about orderings of at most ten things.** Use a `used` array or `next_permutation` ([[SRC-04.04]]).

**A statement asks about choosing items, or choosing an exact number of them.** Use take or skip, or the increasing-list recursion ([[SRC-04.05]]).

**Not this article:**
- Plain loops over pairs, triples and masks with no cut-offs: [[SRC-01]].
- Splitting the items into two halves for `n` up to 40: [[SRC-09]].
- Counting with many repeated states: dynamic programming, [[DP-01]].
- Deeper pruning, ordering and bounds: [[SRC-07]].

## When you're stuck on a problem like this

Walk down these eight checks in order. Stop at the first one that explains the failure.

1. **Is the undo written, and does it sit directly after the recursive call?** No `return` or `continue` may jump over it ([[SRC-04.01]]).
2. **Does the first answer come out right and the rest go wrong?** That is the signature of a missing undo ([[SRC-04.01]]).
3. **Do you store a copy of the state when you find an answer?** A stored reference ends up empty ([[SRC-04.01]]).
4. **Is the base case the first thing the function checks?** Otherwise the recursion never stops.
5. **Are the diagonal indices inside the arrays?** Use `x - y + n - 1` and size the arrays at `2n` ([[SRC-04.02]]).
6. **Is the cut-off safe?** Write why no leaf below it can be an answer, and test against a brute force on small inputs ([[SRC-04.03]]).
7. **Do equal values or zeros break the cut-off or the count?** Use `>` and not `>=`, and skip equal neighbours after sorting ([[SRC-04.03]], [[SRC-04.04]]).
8. **Is every count and sum a 64-bit number?** Use `long long` ([[SRC-04.05]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| the three-line core | `state.push_back(c); go(next); state.pop_back();` |
| record an answer | `answers.push_back(state);` (this copies) |
| stop at the first answer | `if (go(next)) return true;` and undo only after a `false` |
| queens attack flags | `column[x]`, `diag1[x + y]`, `diag2[x - y + n - 1]` |
| queens with bit masks | `free = ~(cols \| d1 \| d2) & full; bit = free & -free;` then `d1 << 1`, `d2 >> 1` |
| all permutations of a vector | `sort(v.begin(), v.end()); do { ... } while (next_permutation(v.begin(), v.end()));` |
| permutations by `used` | loop `v`, skip if `used[v]`, mark, `push_back`, recurse, `pop_back`, unmark |
| skip an equal neighbour | `if (i > 0 && s[i] == s[i - 1] && !used[i - 1]) continue;` |
| all subsets | `go(i + 1);` then `chosen.push_back(i); go(i + 1); chosen.pop_back();` |
| choose `k` of `n` | `for (v = next; v <= n - need + 1; ++v)` with `need = k - chosen.size()` |
| suffix sums | `rest[i] = rest[i + 1] + a[i];` and cut when `sum + rest[i] < target` |

**Sizes to remember.** `2^20` is about a million subsets and `2^25` about 33 million. `10!` is 3,628,800 and `12!` is 479,001,600. `C(26, 13)` is about 10 million. Eight queens have 92 solutions and twelve have 14,200. A search should make at most about `10^8` simple calls.

**The three most common mistakes.** Forgetting the undo. Storing the shared state instead of a copy. Writing a cut-off that removes branches containing answers.

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They practise completing a board of queens (01), counting subsets with an exact sum using cut-offs (02), counting orderings under a budget (03), and choosing exactly `k` numbers under a sum rule (04). Plan about an hour and a half for all four. Before you write code, say in a comment what the state is, what the choices are and which cut-off you use.

**Run your code locally.** Open `learn/work/SRC-04/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Fixed queens

Read `n` (`1 ≤ n ≤ 12`), then `n` lines of `n` characters each. A `.` is an empty square and a `Q` is a queen that is already standing there and must stay. Count the ways to add queens so that the board holds exactly `n` queens and no two of them attack each other (queens attack along rows, columns and both diagonals). Print the count. It is 0 if the queens already on the board attack each other.

**Sample input**

```input
4
.Q..
....
....
....
```

**Sample output**

```output
1
```

<details class="spoiler">
<summary>Hint for 01</summary>

Go row by row ([[SRC-04.02]]). If a row has a fixed queen, the loop over columns tries only that column; otherwise it tries every column. Keep one flag per column and per diagonal, set them before the recursive call and clear them after it. Two fixed queens in one row can never fit, so print 0 for them before searching (two in one column are caught by the column flag). In the sample, the queen in column 1 of row 0 leaves one completion, the board with columns `1 3 0 2`.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — An empty board

```input
4
....
....
....
....
```

```output
2
```

**Test 2** — Two fixed queens in one row

```input
4
Q.Q.
....
....
....
```

```output
0
```

**Test 3** — A queen in the middle of the board

```input
5
.....
.....
..Q..
.....
.....
```

```output
2
```

**Test 4** — A board that is already complete

```input
4
.Q..
...Q
Q...
..Q.
```

```output
1
```

</details>

#### 02 · Exact sum

Read `n` (`1 ≤ n ≤ 24`) and `S` (`1 ≤ S ≤ 10^10`), then `n` positive integers `a_i` (`1 ≤ a_i ≤ 10^9`). A subset is chosen by position, so equal values at different positions count as different items. Print how many subsets (the empty set excluded, since `S ≥ 1`) have a sum exactly equal to `S`.

**Sample input**

```input
5 10
2 3 5 5 7
```

**Sample output**

```output
4
```

<details class="spoiler">
<summary>Hint for 02</summary>

Decide the items one by one: take or skip ([[SRC-04.05]]). Cut a branch when the sum is already above `S`, and when the sum plus everything still undecided is below `S` ([[SRC-04.03]]). A suffix sum array makes the second test cheap. After both tests, a call that has decided every item has a sum of exactly `S`. Use `long long`: the sums pass `2^31`. Do not return when the sum equals `S` while items are left, because skipping all the rest is one more valid subset. In the sample, `{3, 7}`, `{5, 5}` and the two ways to take `2, 3, 5` with either `5` give 4.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — One item equal to the target

```input
1 5
5
```

```output
1
```

**Test 2** — Sums past 32 bits

```input
3 2000000000
1000000000 1000000000 1000000000
```

```output
3
```

**Test 3** — Equal values count separately

```input
3 1
1 1 1
```

```output
3
```

**Test 4** — A target out of reach

```input
5 100
1 2 3 4 5
```

```output
0
```

</details>

#### 03 · Close to home

Read `n` (`1 ≤ n ≤ 10`) and `M` (`0 ≤ M ≤ 100`). Consider every ordering `p_1, p_2, …, p_n` of the numbers `1 … n`. Its distance is `|p_1 − 1| + |p_2 − 2| + … + |p_n − n|`. Print how many orderings have a distance of at most `M`.

**Sample input**

```input
3 2
```

**Sample output**

```output
3
```

<details class="spoiler">
<summary>Hint for 03</summary>

Fill the positions from 1 to `n` with a `used` array ([[SRC-04.04]]). Carry the distance so far as a parameter, and skip a value as soon as the new total would pass `M` ([[SRC-04.03]]). Use `abs`, and cut only when the total is strictly above `M`, because a total equal to `M` is allowed. Unmark the value after the recursive call. In the sample, `1 2 3` has distance 0, and `1 3 2` and `2 1 3` have distance 2; the other three orderings have distance 4.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A single number

```input
1 0
```

```output
1
```

**Test 2** — No budget at all

```input
4 0
```

```output
1
```

**Test 3** — A budget above every distance

```input
4 100
```

```output
24
```

**Test 4** — A middle budget

```input
5 8
```

```output
76
```

</details>

#### 04 · Sum rule

Read `n`, `k` and `m` (`1 ≤ k ≤ n ≤ 26`, `1 ≤ m ≤ 100`). Look at the subsets of `{1, 2, …, n}` that have exactly `k` elements and whose sum is divisible by `m`. Print how many there are. On the next line print the first such subset in dictionary order, with its numbers in increasing order separated by spaces, or `-1` if there is none.

**Sample input**

```input
5 2 3
```

**Sample output**

```output
4
1 2
```

<details class="spoiler">
<summary>Hint for 04</summary>

Build each subset as an increasing list ([[SRC-04.05]]). The recursion takes the smallest value still allowed, and the loop over `v` stops at `n - need + 1`, where `need` is how many elements are still missing. Carry the sum as a parameter and test `sum % m == 0` when the list has `k` elements. The first subset found is the first in dictionary order, so copy it only when the count is still zero. Print `0` and then `-1` when nothing was found. The count can reach about 10 million, which fits easily in `long long`. In the sample the pairs are `{1, 2}`, `{1, 5}`, `{2, 4}` and `{4, 5}`.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — No subset works

```input
2 1 5
```

```output
0
-1
```

**Test 2** — Triples with a sum divisible by 5

```input
10 3 5
```

```output
24
1 2 7
```

**Test 3** — All numbers in one subset

```input
6 6 7
```

```output
1
1 2 3 4 5 6
```

**Test 4** — Modulus 1

```input
12 6 1
```

```output
924
1 2 3 4 5 6
```

</details>
