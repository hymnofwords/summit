## The 60-second version

**What can the greedy choice take away from a later step?** An exchange proof starts with an optimal answer and makes it use your choice without losing value. A stays-ahead proof compares partial answers after each step. If an argument breaks, try to build a small input around the step that failed. A gap in your proof is a reason to investigate the rule.

- Activity selection: sort by **end time** and take whatever starts at or after the last end. The proof is "greedy stays ahead": the `k`-th chosen event finishes no later than the `k`-th event of any other valid list ([[GRD-02.01]]).
- The same proof covers covering a road with the fewest intervals: keep the reach, and among the intervals that start at or before it, take the one that ends farthest ([[GRD-02.01]]).
- An exchange argument takes any best solution and swaps two neighbours that are in the wrong order. Only those two change, so the swap is a short calculation ([[GRD-02.02]]).
- The goal decides the key. Smallest sum of finishing times: shortest first. Smallest weighted sum: smallest `t / w` first. Smallest largest lateness: earliest due date first. Least slack first is a tempting wrong key ([[GRD-02.02]]).
- "Add the new candidate, drop the worst while the set is invalid" uses a min-heap. For unit jobs with due slots and pays, go by due slot and keep at most `d` pays in the heap ([[GRD-02.03]]).
- Smallest string in dictionary order: delete with a stack that pops larger characters, and merge two strings by comparing the whole remaining texts with a sentinel ([[GRD-02.03]]).
- Two machines in a row: jobs with `a <= b` first, by `a` ascending, then jobs with `a > b`, by `b` descending (Johnson's rule). The rule comes from `min(a_i, b_j) <= min(a_j, b_i)` ([[GRD-02.04]]).
- Huffman coding: join the two rarest letters under a new node, repeat. The code of a letter is its path from the root. The encoded length is the sum of frequency times depth ([[GRD-02.04]]).
- A sum of absolute distances is smallest at the median, and a sum of squares at the mean. With the whole request list known, a cache should evict the page requested farthest in the future ([[GRD-02.05]]).
- Greedy fails on coins `1, 3, 4`, on whole-item bags by density, and on weighted events. One small counterexample proves a rule wrong, and a bounded check decides whether a coin set is safe ([[GRD-02.06]]).

## Use this when

**You have a greedy rule and need to know that it is right.** Choose stays-ahead for a sequence built in one direction, exchange for an order or a set ([[GRD-02.01]], [[GRD-02.02]]).

**You must cover a line, or choose events that fit one stage.** Reach and earliest end ([[GRD-02.01]]).

**Jobs run one after another and you must pick the order.** Pick the key from the goal ([[GRD-02.02]]).

**The set of chosen items must stay valid and the worst one can be dropped.** A heap of the chosen items ([[GRD-02.03]]).

**You build the smallest string by deleting or merging.** The stack rule, or compare the whole remaining texts ([[GRD-02.03]]).

**Items pass through two stations in the same order, or a text needs a short code.** Johnson's rule, Huffman's rule ([[GRD-02.04]]).

**A total of distances or a cache with a known request list.** Median and mean, farthest in the future ([[GRD-02.05]]).

**A greedy rule passes the samples but you doubt it.** Search for a small counterexample ([[GRD-02.06]]).

**Not this article:**
- Sorting keys, compression and event sweeps: [[SRT-02]].
- Simple greedy patterns and one-line swap proofs: [[GRD-01]].
- Greedy on trees, matroids, regret and binary search: [[GRD-03]].
- Heaps themselves and balanced trees: [[DS-04]].
- Tables for problems where greedy fails: [[DP-01]].

## When you're stuck on a problem like this

Walk down these seven checks in order. Stop at the first line that exposes the bug.

1. **Can you say the greedy rule in one sentence?** If not, you do not have a rule yet ([[GRD-02.01]]).
2. **Can you name the measure of progress, or the pair of neighbours to swap?** If not, you have no proof ([[GRD-02.01]], [[GRD-02.02]]).
3. **Did you take the key from the goal?** End time, due date, duration and ratio are for different goals ([[GRD-02.02]]).
4. **Is the heap a min-heap when you drop the cheapest?** `priority_queue<ll>` is a max-heap ([[GRD-02.03]]).
5. **Did you compare the whole remaining texts when two front letters are equal?** And is there a sentinel ([[GRD-02.03]])?
6. **Does the total fit in** `long long`**?** Estimate the largest sum before you write the code ([[GRD-02.04]]).
7. **Did you try to break the rule on all small inputs?** A slow method and a stress test find the counterexample in minutes ([[GRD-02.06]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Most events that do not overlap | sort by end; `if (s >= lastEnd) { ++count; lastEnd = e; }` |
| Fewest intervals to cover a road | sort by left end; while `l <= reach`, keep the largest `r`; then `reach = best` |
| Largest lateness, earliest due date first | sort by due; `worst = max(worst, (clock += t) - d);` |
| Weighted sum of finishing times | sort by `t / w` with `t_x * w_y < t_y * w_x` |
| Drop the cheapest when the set is too big | `priority_queue<ll, vector<ll>, greater<ll>> pq; pq.push(p); if ((ll)pq.size() > d) pq.pop();` |
| Smallest string after deleting `k` | stack: `while (k && !st.empty() && st.back() > c) { st.pop_back(); --k; }`, then cut the tail |
| Smallest merge of two strings | add `'~'` to both; take from the string whose remaining text is smaller |
| Two machines in a row | `a <= b` by `a` ascending, then `a > b` by `b` descending; `endB = max(endB, endA) + b` |
| Huffman | min-heap of `(weight, id)`; pop two, push their sum; the code is the path from the root |
| Best `x` for `Σ|a_i - x|` | the median: `nth_element(a.begin(), a.begin() + n / 2, a.end())` |
| Best whole `x` for `Σ(a_i - x)^2` | test `floor(mean)` and `floor(mean) + 1` |
| Which cache page to evict | the one whose next request is the latest (or never) |
| Is the cashier safe? | check every amount up to the sum of the two largest coins |

**Numbers to remember.** A set of `n` unit jobs with a heap costs `O(n log n)`. A Huffman tree on `n` letters needs `n - 1` merges. In one test on 5000 random job sets, least slack first was best for the largest lateness in only 71% of them. On 3000 random sets of four coins, the cashier was always optimal in only 20%. A cache that sees the request list misses about a third less often than least recently used (14.5 against 21.0 misses in 40 requests, on average).

**The three most common bugs.** A greedy key that does not match the goal. A comparison of front letters only, with no look at what follows. A sum that needs `long long`, kept in an `int`.

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They practise a "stays ahead" reach (01), an exchange of two neighbours with a derived key (02), a heap of passed stations (03), and a merge by comparing whole texts (04). Plan about an hour and a half for all four.

**Run your code locally.** Open `learn/work/GRD-02/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Frog jumps

Read `n` (`1 ≤ n ≤ 2·10^5`) and then `n` integers `a_1, ..., a_n` (`0 ≤ a_i ≤ 10^9`). A frog sits on cell `1` of a row of `n` cells. From cell `i` it can jump to any cell from `i + 1` to `i + a_i` (cells past `n` do not exist). Print the fewest jumps needed to reach cell `n`, or `-1` if it cannot get there. If `n = 1`, the answer is `0`.

**Sample input**

```input
5
2 3 1 1 4
```

**Sample output**

```output
2
```

<details class="spoiler">
<summary>Hint for 01</summary>

Keep two numbers while you walk along the cells: the farthest cell you can reach with the jumps used so far, and the farthest cell you could reach with one more jump (the largest `i + a_i` seen so far). When you arrive at the end of the first range, you must take a jump, and the second number becomes the new range. If the second number has not moved past the current cell, the frog is stuck. Use `long long`, or be careful that `i + a_i` fits.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A single cell, so no jump is needed

```input
1
0
```

```output
0
```

**Test 2** — A cell with a jump length of zero blocks the way

```input
4
1 0 5 5
```

```output
-1
```

**Test 3** — Cells where the longest jump does not lead the farthest

```input
8
3 4 1 3 1 1 1 1
```

```output
3
```

**Test 4** — Three cells, every jump of length one

```input
3
1 1 1
```

```output
2
```

</details>

#### 02 · Crate tower

Read `n` (`1 ≤ n ≤ 2·10^5`) and then `n` crates, each with a weight `w_i` and a strength `s_i` (`1 ≤ w_i, s_i ≤ 10^9`). All crates go into one tower, in an order that you choose. The **load** on a crate is the total weight of the crates above it. The **overload** of a crate is its load minus its strength, which can be negative. Print the smallest possible value of the largest overload. The loads can reach `2·10^14`, and the answer can be negative.

**Sample input**

```input
3
3 10
2 2
1 4
```

**Sample output**

```output
-2
```

<details class="spoiler">
<summary>Hint for 02</summary>

Look at two crates that stand next to each other, `i` above `j`, with the same load `L` above them. Compare the larger of the two overloads in this order with the larger in the other order. Two of the four numbers can never be the largest, so the comparison comes down to `w_i - s_j` against `w_j - s_i`. That gives a key for each crate. Sort by it, keep a running load, and use `long long`. Start the answer at the smallest possible `long long`, so that a negative answer is not lost.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — One crate, so its overload is minus its strength

```input
1
5 3
```

```output
-3
```

**Test 2** — Four heavy crates, so the loads pass the `int` limit

```input
4
1000000000 1
1000000000 1
1000000000 1
1000000000 1
```

```output
2999999999
```

**Test 3** — A heavy weak crate and a light strong one

```input
2
100 1
1 3
```

```output
0
```

**Test 4** — A light strong crate and a heavy weak one, in the other order of input

```input
2
1 100
5 2
```

```output
-2
```

</details>

#### 03 · Fuel stops

Read `D`, `F` and `n` (`1 ≤ D ≤ 10^9`, `1 ≤ F ≤ 10^9`, `0 ≤ n ≤ 2·10^5`), then `n` fuel stations, each with a position `p_i` (`1 ≤ p_i < D`) and an amount of fuel `g_i` (`1 ≤ g_i ≤ 10^9`). A truck starts at position `0` with `F` units of fuel and uses one unit per unit of distance. It must reach position `D`. At a station it may take all of the fuel there, once, and the tank has no limit. Print the fewest stops needed, or `-1` if it cannot reach `D`.

**Sample input**

```input
20 7 4
4 3
6 5
9 9
15 6
```

**Sample output**

```output
2
```

<details class="spoiler">
<summary>Hint for 03</summary>

Drive as far as the fuel allows without stopping. Every station you drive past goes into a **max**-heap. When you cannot go on and have not reached `D`, you should have stopped at the richest station you passed: take it from the heap, add its fuel, and count a stop. If the heap is empty at that moment, print `-1`. A station that lies exactly at the farthest point you can reach is still in reach.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — No stations, and the starting fuel is enough

```input
10 10 0
```

```output
0
```

**Test 2** — The only station is beyond the first tank

```input
10 3 1
5 10
```

```output
-1
```

**Test 3** — Three stations in reach at the same time, with very different fuel

```input
30 10 3
5 2
8 20
10 1
```

```output
1
```

**Test 4** — A station exactly at the farthest point of the first tank

```input
10 5 2
5 5
9 3
```

```output
1
```

</details>

#### 04 · Merge the stacks

Read two strings of lowercase letters, one per line, each with length between `1` and `2000`. Build a new string by repeatedly removing the first letter of one of the two strings and adding it to the end of the new string, until both strings are empty. Print the smallest string, in dictionary order, that can be built.

**Sample input**

```input
jack
daniel
```

**Sample output**

```output
dajackniel
```

<details class="spoiler">
<summary>Hint for 04</summary>

Comparing the two front letters is not enough when they are equal. Compare the **whole remaining texts** instead, and take the first letter of the one that is smaller. Put a character that is larger than every letter (for example `'~'`) at the end of both strings, so that a text that is the beginning of the other one is treated as the larger one. That is right, because after its letters are used up it has nothing left to offer.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — One string is the beginning of the other

```input
ba
b
```

```output
bab
```

**Test 2** — Two equal strings

```input
abacaba
abacaba
```

```output
aababacabacaba
```

**Test 3** — Equal front letters, and the next letters decide

```input
bc
ba
```

```output
babc
```

**Test 4** — A shorter string that matches the start of the longer one

```input
caa
ca
```

```output
caaca
```

</details>
