## The 60-second version

**Turn an optimisation problem into a yes-or-no question.** Instead of asking for the smallest capacity, ask whether capacity x is enough. If a working capacity stays feasible when increased, search for the first yes. Halving a range of a million integer candidates takes about 20 checks. Multiply by the cost of one check to estimate the total work.

- A check that flips once reads no, no, no, yes, yes, yes (or the reverse). Keep a "no" marker and a "yes" marker, test the middle, and move the marker that agrees with the verdict ([[SRC-05.01]]).
- The smallest `x` that works is the first yes and ends at `hi`. The largest `x` that works is the last yes and ends at `lo` ([[SRC-05.01]]).
- "Minimise the maximum" asks "can everything be at most `x`?" and wants the first yes. "Maximise the minimum" asks "can everything be at least `x`?" and wants the last yes ([[SRC-05.02]]).
- Choose the range with a reason: one marker is a sure yes and the other a sure no. Either may be imaginary, because the loop never tests the markers themselves ([[SRC-05.02]]).
- A greedy walk is a common check. For "cut a line into at most `k` consecutive parts with each part within a limit", walk once, close a part only when the next element breaks the limit, and count the parts ([[SRC-05.03]]).
- The walk is exact when a sub-part of a valid part is valid. The proof is a stays-ahead argument ([[SRC-05.03]]).
- For real-valued answers use a **fixed number of rounds** (60 to 100), never a loop on `hi - lo > eps`. Keep `hi` truly infeasible, and print with 9 decimals ([[SRC-05.04]]).
- A check can be a simulation: run the trip for a given tank size and see whether it reaches the goal ([[SRC-05.04]]).
- Make the check cheap with prefix sums: in two dimensions any rectangle costs four lookups ([[SRC-05.05]]).
- Binary search for every start of a window finds where a monotone window function changes. An OR over a growing window changes at most 16 times for values below `2^16` ([[SRC-05.05]]).
- The check can be a whole algorithm, such as connectivity with union-find ([[SRC-05.05]]).
- **The k-th smallest of very many values** (sums, products, a multiplication table): guess a value, count how many are at most that, and compare with `k` ([[SRC-05.06]]).
- **Averages, ratios and medians:** subtract the guess from every value, or write +1 and -1, and test a sum ([[SRC-05.07]]).

## Use this when

**The statement says "minimise the maximum", "maximise the minimum", or "the smallest time, speed, size or capacity such that ...".** Binary search on the answer ([[SRC-05.01]], [[SRC-05.02]]).

**You can test one guess in one pass, and a larger allowance never hurts.** The verdicts flip once ([[SRC-05.01]]).

**You must cut a sequence into at most** `k` **consecutive parts and the worst part should be as small as possible.** Binary search plus a greedy count of parts ([[SRC-05.03]]).

**The answer is a real number, or you need the longest equal piece.** Halve a real range with a fixed number of rounds ([[SRC-05.04]]).

**The check adds up a range of numbers many times.** Prefix sums first ([[SRC-05.05]]).

**You need, for every start, the first end where a monotone function crosses a limit.** Binary search per start ([[SRC-05.05]]).

**You need the k-th smallest among all pairs, and there are too many pairs to list.** Count instead of listing ([[SRC-05.06]]).

**The goal is the best average, ratio or median of a block, a cycle or a group.** Shift the numbers by the guess ([[SRC-05.07]]).

**Not this article:**
- Binary search in a sorted array, `lower_bound` and the loop shapes: [[SRC-03]].
- Greedy proofs and greedy with a binary search on the side: [[GRD-02]], [[GRD-03.05]].
- Prefix sums themselves, in one and two dimensions: [[DS-02]], [[DS-05]].
- Two pointers on a sorted array or a window: [[SRC-02]].
- Minimum spanning trees and minimax paths: [[GR-05]].
- Ternary search on a function with one peak: [[SRC-08]].

## When you're stuck on a problem like this

Walk down these seven checks in order. Stop at the first line that exposes the bug.

1. **Can you say what** `x` **is, and its range, in one sentence?** If not, you do not have a search yet ([[SRC-05.01]]).
2. **Do you have a yes/no check** `ok(x)` **that costs about one pass?** If the check is as hard as the problem, this is the wrong tool ([[SRC-05.01]]).
3. **Does the check flip only once?** Prove it: take a solution for one `x` and show that a better `x` works with it. Or test it on small inputs ([[SRC-05.01]]).
4. **Is it the first yes or the last yes?** "Minimise the maximum" is the first yes, "maximise the minimum" is the last ([[SRC-05.02]]).
5. **Is the range right?** One marker must be a sure yes and the other a sure no. Check `k = 1`, `k = n` and the answer 0 ([[SRC-05.02]], [[SRC-05.03]]).
6. **Does the check overflow, or lose precision?** Estimate the largest sum inside the check. For reals use a fixed number of rounds ([[SRC-05.04]]).
7. **Does the check rebuild something that does not depend on** `x`**?** Move prefix sums and sorting out of the loop ([[SRC-05.05]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| The smallest `x` in `(lo, hi]` with `ok(x)` | `while (hi - lo > 1) { ll mid = lo + (hi - lo) / 2; if (ok(mid)) hi = mid; else lo = mid; }` and the answer is `hi` |
| The largest `x` in `[lo, hi)` with `ok(x)` | the same loop with `if (ok(mid)) lo = mid; else hi = mid;` and the answer is `lo` |
| Imaginary markers | `lo = 0` or `-1` as a "no" for the first yes; `hi = max + 1` as a "no" for the last yes |
| A real-valued answer | `for (int i = 0; i < 100; ++i) { double mid = (lo + hi) / 2; (ok(mid) ? lo : hi) = mid; }` |
| Count the parts for a limit | `groups = 1; if (newHigh - newLow > d) { ++groups; low = high = x; }` |
| Pieces of length `L` from ribbons | `pieces += floor(r / L)`, accumulate in a `double` |
| Rectangle sum from prefix sums | `pre[i][j] - pre[i-s][j] - pre[i][j-s] + pre[i-s][j-s]` |
| Build the 2D table | `pre[i][j] = pre[i-1][j] + pre[i][j-1] - pre[i-1][j-1] + cell` |
| First `j` for each start `i` (non-negative values) | `lower_bound(pre.begin() + i + 1, pre.end(), pre[i] + T)` |
| Connectivity as the check | union-find over the roads with `w <= W` and compare `find(a) == find(b)` |

**Numbers to remember.** A range of 10^9 takes 30 checks and a range of 10^18 takes 60. A real range of width 10^9 and accuracy 10^-9 takes 60 rounds. In a test of 20,000 random searches, the loop `while (lo < hi)` with `lo = mid` was stuck in 18,345 of them, and a version that returned `hi` after the loop `while (lo <= hi)` was wrong in all of them. A "takes exactly `H` hours" check flipped 0.4 times per instance on average and a "hours is even" check flipped 11.8 times, so neither can be searched.

**The three most common bugs.** A check that flips more than once. A range whose "yes" marker is not really a yes (or whose "no" marker is not a no). An overflow, or a lost digit, inside the check.

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They practise a greedy check with a "reach" (01), a check with wildcards and large numbers (02), a real-valued search (03) and a check made of connectivity (04). Plan about an hour and a half for all four.

**Run your code locally.** Open `learn/work/SRC-05/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Radio masts

Read `n` and `k` (`1 ≤ k ≤ n ≤ 2·10^5`) and then `n` house positions on a straight road (`0 ≤ position ≤ 10^9`, in any order, repeats allowed). Place `k` radio masts at integer positions of your choice. A mast with reach `r` serves every house whose distance from it is at most `r`. Print the smallest integer `r` for which every house is served. If `k ≥ n` (or all houses can be served by the masts at distance 0), the answer is `0`.

**Sample input**

```input
6 2
1 2 4 9 10 11
```

**Sample output**

```output
2
```

<details class="spoiler">
<summary>Hint for 01</summary>

Ask the yes/no question: with reach `r`, are `k` masts enough? Sort the houses. Take the leftmost house that is not served yet, and put a mast `r` to its right: it serves everything up to that house plus `2r`. Count the masts. The count never grows as `r` grows, so search for the first `r` with a count of at most `k`. The answer can be 0, so start the "no" marker below 0. Positions plus `2r` can pass `2·10^9`, so use `long long`.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A single house, so the reach is zero

```input
1 1
1000
```

```output
0
```

**Test 2** — More masts than houses, with the houses in no particular order

```input
3 3
5 100 7
```

```output
0
```

**Test 3** — Two houses 10^9 apart and one mast

```input
2 1
1 1000000000
```

```output
500000000
```

**Test 4** — Five houses in no particular order, two of them near 10^9

```input
5 2
1000000000 1 999999999 3 5
```

```output
2
```

</details>

#### 02 · Banners

Read a word of at most `10^5` lowercase letters, then 26 integers (the stock of each letter, from `a` to `z`, each between `0` and `10^12`), then an integer `Q` (`0 ≤ Q ≤ 10^12`), the number of wildcard tiles. A banner spells the word with one tile per letter, and a wildcard tile can stand for any letter. Print the largest number of complete banners that can be made at the same time.

**Sample input**

```input
banana
5 2 0 0 0 0 0 0 0 0 0 0 0 3 0 0 0 0 0 0 0 0 0 0 0 0
2
```

**Sample output**

```output
2
```

<details class="spoiler">
<summary>Hint for 02</summary>

Ask: can `k` banners be made? For each letter you need `need[c] · k` tiles. If the stock is smaller, the missing tiles come from the wildcards. Add up the shortfalls over all letters and compare with `Q`. More banners never get easier, so search for the last `k` that works. A range such as `0` to the total number of tiles plus one is safe. The products can reach `10^5 · 3·10^13`, so use `long long`, and stop adding as soon as the shortfall passes `Q`.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — Plenty of every letter and no wildcards

```input
abc
4 3 9 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0
```

```output
3
```

**Test 2** — A letter of the word that is not in stock, and no wildcards

```input
xyz
100 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0
```

```output
0
```

**Test 3** — One-letter word with stock and wildcards of 10^12

```input
a
1000000000000 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
1000000000000
```

```output
2000000000000
```

**Test 4** — No stock at all, so the whole alphabet comes from wildcards

```input
abcdefghijklmnopqrstuvwxyz
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
1000000000000
```

```output
38461538461
```

</details>

#### 03 · Rendezvous

Read `n` (`1 ≤ n ≤ 10^5`) and then `n` travellers, each with a starting position `x_i` (`-10^9 ≤ x_i ≤ 10^9`) and a top speed `v_i` (`1 ≤ v_i ≤ 10^9`), on a straight line. A traveller may walk in either direction at any speed up to the top speed, or stand still. Print the earliest time at which all travellers can stand at one common point. An answer with absolute or relative error at most `10^-6` is accepted. Print it with nine decimals.

**Sample input**

```input
3
0 1
10 2
4 1
```

**Sample output**

```output
3.333333333
```

<details class="spoiler">
<summary>Hint for 03</summary>

At time `T` a traveller can be anywhere in `[x - v·T, x + v·T]`. They can all meet if these intervals have a common point, which means that the largest left end is at most the smallest right end. A longer time only makes the intervals bigger, so search for the first time that works. The answer can be 10^9, so use a fixed number of rounds (100) on a range up to `2·10^9`, not a loop that waits for a tiny difference.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A single traveller

```input
1
5 3
```

```output
0.000000000
```

**Test 2** — Two travellers 2·10^9 apart with the slowest speed

```input
2
-1000000000 1
1000000000 1
```

```output
1000000000.000000000
```

**Test 3** — Everyone starts at the same place

```input
4
3 1
3 5
3 1000000000
3 7
```

```output
0.000000000
```

**Test 4** — Three travellers with very different speeds

```input
3
0 1000000000
1000000000 1
-5 2
```

```output
333333335.000000000
```

</details>

#### 04 · Heavy truck

Read `n` and `m` (`2 ≤ n ≤ 2·10^5`, `0 ≤ m ≤ 2·10^5`) and then `m` two-way roads, each given as two towns `a`, `b` and a weight limit `c` (`1 ≤ c ≤ 10^9`). Several roads may join the same two towns. A truck may drive on a road only if its load is at most the limit of the road. Print the largest load that can be driven from town `1` to town `n`, or `-1` if there is no route at all.

**Sample input**

```input
4 5
1 2 5
2 4 3
1 3 4
3 4 4
2 3 6
```

**Sample output**

```output
4
```

<details class="spoiler">
<summary>Hint for 04</summary>

Ask: can a load `x` get from town 1 to town `n`? It can if town `n` is reachable using only roads with a limit of at least `x`. Test that with union-find or a graph search. A bigger load only removes roads, so the check reads yes, ..., yes, no, ..., no: search for the last yes. First test whether the towns are connected at all, using every road: if not, print `-1`. Then `lo = 1` is a yes and `hi = (largest limit) + 1` is a no.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — The towns are not connected

```input
3 1
1 2 7
```

```output
-1
```

**Test 2** — One road, given with its ends reversed, with the largest limit

```input
2 1
2 1 1000000000
```

```output
1000000000
```

**Test 3** — Three roads between the same two towns

```input
2 3
1 2 4
1 2 9
1 2 5
```

```output
9
```

**Test 4** — A chain of roads with one weak link

```input
5 4
1 2 8
2 3 2
3 4 9
4 5 6
```

```output
2
```

</details>
