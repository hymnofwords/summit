## The 60-second version

A moving window can replace a search over every segment if you can explain **why a discarded endpoint will never be needed again**. For a longest window or a count, check whether removing elements preserves validity. For a shortest window, check whether extending it preserves validity. Each endpoint advances at most n times. The cost of updating the window determines what those moves cost.

- To count good segments, fix the right end `r` and add the number of good left ends, `r - l + 1`. This works when every part of a good segment is good ([[SRC-06.01]]).
- The answer of a count can be about `n^2 / 2`, so keep it in a `long long` ([[SRC-06.01]]).
- For the **longest** segment: add `a[r]`, shrink while the window is bad, then take `r - l + 1`. For the **shortest**: add `a[r]`, then while the window is good record its length and drop from the left ([[SRC-06.02]]).
- In the shortest loop, record **before** you drop, use a `while` and not an `if`, and start the best length at `n + 1` ([[SRC-06.02]]).
- A rule such as "sum at least `S`" is closed under growing only when no number is negative ([[SRC-06.02]], [[SRC-06.04]]).
- When the state is a table of counts, keep a second small number that answers the rule: how many values are present, how many are missing, or how many letters differ ([[SRC-06.03]]).
- That counter changes only when a tally crosses between 0 and 1, so each add and drop stays `O(1)` ([[SRC-06.03]]).
- A window of fixed length moves both ends together: the element that leaves in round `r` is the one at `r - m` ([[SRC-06.03]]).
- The proof: the best left end for `r + 1` is never to the left of the best one for `r`, so the left pointer moves at most `n` steps in all ([[SRC-06.04]]).
- For the maximum and minimum of a window use two monotone deques (`O(n)`) or a `multiset` (`O(n log n)`); remove one copy with `erase(find(x))` ([[SRC-06.04]]).

## Use this when

**The question is about contiguous segments and a rule that gets harder as the segment grows.** "Longest", "count", "at most ..." ([[SRC-06.01]], [[SRC-06.02]]).

**The rule gets easier as the segment grows.** "Shortest segment with ..., at least ..." ([[SRC-06.02]]).

**The window needs a table of counts.** "Contains every kind", "has exactly the letters of a word" ([[SRC-06.03]]).

**The window needs its largest and smallest value.** "The gap between the biggest and the smallest is at most ..." ([[SRC-06.04]]).

**You are not sure the loop is allowed.** Look for a good segment with a bad part inside it, or the other way round ([[SRC-06.04]]).

**Not this article:**
- Two pointers from both ends of a sorted array, merging two sorted arrays and 3-sum: [[SRC-02]].
- Binary search on a sorted array or on the answer: [[SRC-03]], [[SRC-05]].
- Prefix sums, which handle negative numbers and exact sums: [[DS-02]].
- Monotone stack and deque in depth (next greater element, window extremes): [[DS-12]].
- Counting with arrays and maps: [[DS-01]].

## When you're stuck on a problem like this

Walk down these seven checks in order. Stop at the first line that exposes the bug.

1. **Is the question about contiguous segments?** If the elements may be chosen with gaps, it is a different problem ([[SRC-06.01]]).
2. **Is the rule closed under shrinking, or under growing?** Try to build one counter-example. If you find one, two pointers is the wrong tool ([[SRC-06.04]]).
3. **Which loop?** Longest or count: shrink while bad. Shortest: record and drop while good ([[SRC-06.02]]).
4. **What is the state, and can it add and drop in** `O(1)`**?** A sum, a counter, a table, or two deques ([[SRC-06.03]], [[SRC-06.04]]).
5. **Can you read the rule from the state without scanning?** If not, add a small counter that tracks it ([[SRC-06.03]]).
6. **Are there negative numbers, zeros, or empty windows?** Each one can break the closure or the loop guard ([[SRC-06.02]], [[SRC-06.04]]).
7. **Does the answer or the state overflow?** A count can reach `n^2 / 2` and a product can reach `K · a` ([[SRC-06.01]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Count good segments (closed under shrinking) | `for r: add(r); while (l <= r && bad()) drop(l++); count += r - l + 1;` |
| Longest good segment | the same loop with `best = max(best, r - l + 1)` after the inner loop |
| Shortest good segment (closed under growing) | `for r: add(r); while (l <= r && good()) { best = min(best, r - l + 1); drop(l++); }` with `best = n + 1` at the start |
| Longest window that never shrinks | `if (bad) drop(l++);` and print `n - l` at the end |
| Table of counts and a counter | `if (count[x]++ == 0) ++present;` and `if (--count[x] == 0) --present;` |
| Mismatch counter for a fixed pattern | `diff[x] != 0` toggles `wrong`; the window matches when `wrong == 0` |
| Fixed-length window of length `m` | add `a[r]`, and when `r >= m` drop `a[r - m]` |
| Window maximum and minimum | two deques of indices; pop the back while it is not better, pop the front when its index is below `l` |
| Window extremes, short version | `multiset`; `*rbegin()` and `*begin()`; `erase(find(x))` to drop one copy |
| Compress big values | `sort`, `unique`, then `lower_bound` for each value |

**Numbers to remember.** The sweep makes at most `2n` pointer steps; in a test of 4,000 random arrays it made about 1.8 per element. At `n = 100,000` looking at every segment means five billion looks, and the sweep makes two hundred thousand steps. On arrays with a smallest value of -1 the shortest loop was wrong in about 1 array in 27, and with -3 in about 1 in 8.

**The three most common bugs.** A rule that is not closed under shrinking or growing (often because of negative numbers). An `if` where a `while` belongs, or recording after the drop in the shortest loop. A counter of kinds that is changed on every add and drop instead of only when a tally crosses 0 and 1.

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They practise a counter of odd numbers (01), a count of values with enough copies (02), a rule that gets easier as the window grows (03) and a window whose extremes matter (04). Plan about an hour and a half for all four.

**Run your code locally.** Open `learn/work/SRC-06/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Odd stalls

Read `n` and `k` (`1 ≤ n ≤ 2·10^5`, `0 ≤ k ≤ n`) and then `n` stall numbers (`1 ≤ a_i ≤ 10^9`) in the order that they stand along a market street. A walk along the street passes a contiguous run of stalls. Count the runs (contiguous segments, at least one stall each) that contain **at most** `k` **odd numbers**. Two runs are different if they start or end at different stalls, even when the numbers are the same. Print one integer.

**Sample input**

```input
6 1
2 3 4 5 6 8
```

**Sample output**

```output
15
```

<details class="spoiler">
<summary>Hint for 01</summary>

Any part of a run with at most `k` odd numbers has at most `k` odd numbers too, so the rule is closed under shrinking. Keep the number of odd values in the window. Add `a[r]`, shrink from the left while there are more than `k` odd numbers, and add `r - l + 1`. The answer can be about `n^2 / 2`, so use `long long`.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A single odd number and no odd number allowed

```input
1 0
7
```

```output
0
```

**Test 2** — No odd number allowed, with even numbers between two odd ones

```input
4 0
1 2 2 1
```

```output
3
```

**Test 3** — `k` equal to `n`, so every segment counts

```input
5 5
1 3 5 7 9
```

```output
15
```

**Test 4** — Large values mixed with small ones and one odd number allowed

```input
5 1
1000000000 999999999 2 4 7
```

```output
13
```

</details>

#### 02 · Matching socks

Read `n` and `c` (`1 ≤ c ≤ n ≤ 2·10^5`) and then `n` colours (`1 ≤ colour ≤ 10^9`), the socks in a drawer from left to right. Pull out a stretch of neighbouring socks that holds **at least** `c` **socks of the same colour** (the colour may be any one, and `c` socks of one colour is enough). Print the length of the shortest such stretch, or `-1` if no stretch works.

**Sample input**

```input
8 3
1 2 1 3 1 2 2 1
```

**Sample output**

```output
5
```

<details class="spoiler">
<summary>Hint for 02</summary>

A stretch that has `c` socks of one colour still has them when it grows, so this is a shortest-window problem. Colours go up to `10^9`, so compress them first (sort, unique, `lower_bound`). Keep a tally for each colour and a counter of the colours whose tally has reached `c`. The window is good when that counter is above zero. Record the length before you drop from the left, and drop in a `while` loop.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — One sock, and one sock is enough

```input
1 1
5
```

```output
1
```

**Test 2** — Three different colours but three socks of one colour are needed

```input
3 3
1 2 3
```

```output
-1
```

**Test 3** — Huge colour numbers and a pair side by side

```input
6 2
1000000000 7 1000000000 7 7 3
```

```output
2
```

**Test 4** — Two pairs, one wider than the other

```input
7 2
4 1 4 2 2 1 3
```

```output
2
```

</details>

#### 03 · Heavy trays

Read `n` and `S` (`1 ≤ n ≤ 2·10^5`, `1 ≤ S ≤ 2·10^14`) and then `n` tray weights (`0 ≤ a_i ≤ 10^9`) in a row. A waiter picks up a contiguous run of trays. Count the runs (at least one tray each) whose **total weight is at least** `S`. Two runs are different if they start or end at different trays. Print one integer; it can be larger than `2·10^9`.

**Sample input**

```input
5 6
1 2 3 4 5
```

**Sample output**

```output
8
```

<details class="spoiler">
<summary>Hint for 03</summary>

Making a run longer never lowers its total, because no weight is negative. So for each right end `r`, the good starts are `0, 1, ..., L(r)`, where `L(r)` is the **largest** start that still reaches `S`. Add `L(r) + 1` when the run `[0, r]` reaches `S` at all. The largest good start never moves left as `r` grows, so keep a pointer: add `a[r]`, then move `l` right while the run without `a[l]` is still at least `S`. Use `long long` for the sum.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A single tray of weight zero

```input
1 1
0
```

```output
0
```

**Test 2** — Four trays of 10^9 and a target that needs three of them

```input
4 3000000000
1000000000 1000000000 1000000000 1000000000
```

```output
3
```

**Test 3** — Empty trays around one heavy tray

```input
6 1
0 0 5 0 0 0
```

```output
12
```

**Test 4** — Only the longest runs reach the target

```input
5 10
3 1 4 1 5
```

```output
3
```

</details>

#### 04 · Balanced crates

Read `n` (`1 ≤ n ≤ 2·10^5`) and then `n` crate weights (`1 ≤ a_i ≤ 10^9`) in a row. A stack is a contiguous run of crates. It is **balanced** if the heaviest crate in it weighs at most **twice** the lightest crate in it. Count the balanced stacks (at least one crate each); a single crate is always balanced. Print one integer.

**Sample input**

```input
6
3 6 7 14 2 4
```

**Sample output**

```output
10
```

<details class="spoiler">
<summary>Hint for 04</summary>

Take a part of a balanced stack. Its heaviest crate weighs at most as much as the old heaviest, and its lightest weighs at least as much as the old lightest, so the ratio can only improve. The rule is closed under shrinking. Keep the window in a `multiset`, or use two monotone deques for the largest and smallest values. Shrink while `largest > 2 · smallest`, then add `r - l + 1`. When you drop a crate from a `multiset`, remove **one** copy with `erase(find(x))`.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A single crate

```input
1
5
```

```output
1
```

**Test 2** — Two equal crates of the largest weight

```input
2
1000000000 1000000000
```

```output
3
```

**Test 3** — The heaviest crate is exactly twice the lightest

```input
3
2 4 8
```

```output
5
```

**Test 4** — Repeated weights next to a heavy crate

```input
5
4 4 9 5 5
```

```output
9
```

</details>
