## The 60-second version

A constructive problem asks you to build an object: a list, a string, a grid, a permutation. Often several objects are right and the judge accepts any of them. Five habits solve most first-step problems, and each one has a trap that costs wrong answers.

- **Print any valid answer** ([[ADH-03.01]]). Write the rules as a checker first. Start from the laziest candidate, then repair it by changing as little as possible, and put the surplus where it cannot collide, usually on the last and largest item. When the repair fails, decide whether the object is impossible or only your first guess was.
- **Small cases by hand** ([[ADH-03.02]]). Solve sizes 1, 2, 3, 4, put the results in a table, and ask how many answers there are, which is the smallest, and what is symmetric. Fill the table with a brute-force explorer, and test every guess on the next size before you trust it.
- **Generalise a pattern** ([[ADH-03.03]]). Turn the table into one sentence that says where each item goes. The usual moves are wrap-around with `% n`, build the large case from copies of the small one, take items from both ends (`1, n, 2, n − 1, …`), follow a walking rule with a repair step, and split by parity.
- **Prove impossibility** ([[ADH-03.04]]). Print `-1` only with a reason. Find a quantity no move can change (often a parity), count the same objects two ways (`rows · a = columns · b`), or colour the board. These give necessary conditions, so pair them with a construction and a lower bound.
- **Permutation patterns** ([[ADH-03.05]]). A rotation by `r` has `gcd(n, r)` cycles. It moves every item unless `r` is a multiple of `n`. For example, rotating five cards by five puts them all back. Climb `1 … k` then drop `n … k + 1` for exactly `k` ascents. An adjacent swap changes the inversion count by one.

## Use this when

**You are on Ladder days 158 to 164.** These days are the first constructive block. Use the four tasks below on day 164, and for each one write down which habit it needs before you code.

**A statement says "construct", "find any", "print any", or "if there are several answers".** Write the checker, then build the laziest candidate and repair it ([[ADH-03.01]]).

**You cannot see the pattern.** Shrink the problem, make a table, and let a small program list every answer for sizes up to 4 to 6 ([[ADH-03.02]]).

**The table suggests a rule but you cannot code it.** Say the rule in one sentence, with a remainder, a copy of the smaller case, or items taken from both ends ([[ADH-03.03]]).

**A statement allows a minus-one or NO answer.** Look for an invariant, a count that must match, or a colouring before you print it ([[ADH-03.04]]).

**The object is a permutation.** Think rotation, climb then drop, or a greedy with swaps ([[ADH-03.05]]).

**Not this article:**
- Counting how many objects exist: the counting articles in [[CMB-01]].
- Hard constructions with several invariants and long proofs: the later constructive topics ([[ADH-04]]).
- Searching every candidate with pruning: [[SRC-01]].
- Sorting and counting inversions: [[SRT-01.01]].

## When you're stuck on a problem like this

Walk down these eight checks in order. Stop at the first one that explains the failure.

1. **Did you write down every rule as a checker?** One forgotten rule makes a valid-looking object wrong ([[ADH-03.01]]).
2. **Does the output format match to the letter?** The first line may need `YES`, a count, or `-1` ([[ADH-03.01]]).
3. **Is every minus-one answer backed by a proof?** Test the claim against a brute force on small inputs ([[ADH-03.04]]).
4. **Did you try sizes 1 to 4 by program, not by hand?** One wrong hand entry can invent a pattern ([[ADH-03.02]]).
5. **Does the rule work for both parities and for the edge sizes?** Try `n = 1`, `n = 2`, and one odd and one even value ([[ADH-03.03]]).
6. **Does every position wrap round the edge?** Use the remainder `% n`. The last row or column is where it breaks ([[ADH-03.03]]).
7. **Is the surplus on the right item?** Extra weight on a middle value collides with a neighbour ([[ADH-03.01]]).
8. **Do the totals fit?** Sums such as `k(k + 1)/2` and `S` need `long long` ([[ADH-03.01]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| least total of `k` different positive numbers | `k * (k + 1) / 2` |
| greatest total with every value at most `M` | `k * M - k * (k - 1) / 2` |
| wrap a position | `(i + j) % n` |
| zigzag `1, n, 2, n − 1, …` | two pointers `lo`, `hi`, write `lo++` then `hi--` |
| rotate left by `r` | `p[i] = (i + r) % n + 1` for zero-based `i` |
| cycles of that rotation | `gcd(n, r)` |
| exactly `k` ascents, smallest | `1 … k`, then `n … k + 1` |
| necessary marks count | `n * a == m * b`, `a <= m`, `b <= n` |
| flip neighbour pairs to all zero | `-1` if the count of ones is odd, else pair the ones in order and add the distances |
| colour of a cell | `(row + column) % 2` |

**Sizes to remember.** A brute force over all permutations stops at `n = 8` or `9`. A search over all grids stops at 16 to 20 cells. Output of `2000 × 2000` cells needs one string per row, not one print per cell.

**The three most common mistakes.** Printing `-1` without a proof. Trusting a pattern seen on two or three sizes. Leaving out `% n` on the last row.

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They practise the repair of a laziest candidate (01), a letter-by-letter build with a forced start (02), an impossibility argument with an exact count (03), and a permutation with a given number of ascents (04). Every task asks for the smallest valid answer in dictionary order, so that the answer is unique and the local checker can compare text. Plan about an hour and a half for all four. Before you write code, say in a comment which habit you use and why it is fast enough.

**Run your code locally.** Open `learn/work/ADH-03/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Distinct prizes

Read three numbers `S`, `k` and `M` (`1 ≤ k ≤ 5 · 10^4`, `1 ≤ M ≤ 10^9`, `1 ≤ S ≤ 10^18`). Choose `k` different whole numbers from 1 to `M` whose sum is exactly `S`. Among all such choices, print the smallest list in dictionary order, written in increasing order and separated by spaces. If no choice exists, print `-1`.

**Sample input**

```input
30 5 12
```

**Sample output**

```output
1 2 4 11 12
```

<details class="spoiler">
<summary>Hint for 01</summary>

Two bounds decide whether an answer exists ([[ADH-03.01]]): the least total is `1 + 2 + … + k`, and the greatest is `M + (M − 1) + … + (M − k + 1)`. Print `-1` outside them. Otherwise build the list from the left. At each place pick the smallest value that is larger than the previous one and still lets the later values reach the remaining sum, which is `max(previous + 1, remaining − (most the later values can add up to))`. Use `long long` everywhere. In the sample, the least total is 15 and the greatest is 50, so 30 is reachable: the list begins `1 2 4` and the two largest values `11 12` take the rest.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — Total above the greatest

```input
40 4 9
```

```output
-1
```

**Test 2** — Total below the least

```input
5 3 10
```

```output
-1
```

**Test 3** — The only list is `1 2 3`

```input
6 3 3
```

```output
1 2 3
```

**Test 4** — The top four values

```input
30 4 9
```

```output
6 7 8 9
```

</details>

#### 02 · Tiles

Read `n` and `k` (`1 ≤ n ≤ 2 · 10^5`, `1 ≤ k ≤ 26`), then a word `p`, which is `-` when empty and otherwise has at most `n` letters. A string over the first `k` letters of the alphabet (`a` is the first) is called calm if no two neighbouring letters are equal and no letter equals the one two places before it. Print the smallest calm string of length `n` that starts with `p`, in dictionary order. If there is none, print `-1`.

**Sample input**

```input
7 3
ca
```

**Sample output**

```output
cabcabc
```

<details class="spoiler">
<summary>Hint for 02</summary>

First check the given start: every letter must be among the first `k`, and the start must already be calm ([[ADH-03.01]]). Then add letters one at a time, each time the smallest letter that differs from the last two. With three letters you are never stuck, because at most two letters are forbidden. With two letters you are stuck as soon as the string reaches length 3, and with one letter as soon as it reaches length 2, so print `-1` in those cases. In the sample the start is `ca`, the next letter must differ from `a` and `c`, so it is `b`, and the string continues `cabcabc`.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — One letter, one place

```input
1 1
-
```

```output
a
```

**Test 2** — Two letters, length three

```input
3 2
-
```

```output
-1
```

**Test 3** — Two letters fit length two

```input
2 2
-
```

```output
ab
```

**Test 4** — A start that already breaks the rule

```input
4 3
aa
```

```output
-1
```

</details>

#### 03 · Flip strip

Read a word of `0` and `1`, with `1 ≤ length ≤ 2 · 10^5`. It is a strip of cells. One move picks two neighbouring cells and flips both. Print the fewest moves that make every cell `0`, or `-1` if that is impossible.

**Sample input**

```input
01011010
```

**Sample output**

```output
4
```

<details class="spoiler">
<summary>Hint for 03</summary>

A move changes the number of ones by 2, 0 or −2, so an odd number of ones is impossible ([[ADH-03.04]]). Otherwise each boundary between cells where the prefix has an odd number of ones needs a move, and a scan from the left reaches that bound. In terms of positions, pair the first one with the second, the third with the fourth, and so on, and add up the distances in each pair. In the sample the ones are at positions 2, 4, 5, 7 (counting from 1), so the answer is `(4 − 2) + (7 − 5) = 4`.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — No ones at all

```input
0
```

```output
0
```

**Test 2** — A single one

```input
1
```

```output
-1
```

**Test 3** — Two ones three apart

```input
1001
```

```output
3
```

**Test 4** — Two ones at the far ends

```input
10000001
```

```output
7
```

</details>

#### 04 · Few climbs

Read `n` and `k` (`1 ≤ n ≤ 5 · 10^4`, `0 ≤ k ≤ n − 1`). A climb is a place where a number is followed by a larger one. Among all permutations of `1 … n` with exactly `k` climbs, print the smallest one in dictionary order, with numbers separated by spaces.

**Sample input**

```input
6 3
```

**Sample output**

```output
1 2 3 6 5 4
```

<details class="spoiler">
<summary>Hint for 04</summary>

The identity has `n − 1` climbs and the reverse has none ([[ADH-03.05]]). Write `1, 2, …, k`, which is `k − 1` climbs, then `n, n − 1, …, k + 1`. The step from `k` up to `n` is the `k`-th climb, and the falling run adds none. This is also the smallest list: each early place holds the smallest number still unused, and a longer climb would add one too many. Print with one `printf` per number or build one string, since `n` is up to `5 · 10^4`. In the sample, `n = 6` and `k = 3`, so the list is `1 2 3`, then `6 5 4`.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — One number

```input
1 0
```

```output
1
```

**Test 2** — Two numbers, no climb

```input
2 0
```

```output
2 1
```

**Test 3** — The identity

```input
5 4
```

```output
1 2 3 4 5
```

**Test 4** — The reverse

```input
5 0
```

```output
5 4 3 2 1
```

</details>
