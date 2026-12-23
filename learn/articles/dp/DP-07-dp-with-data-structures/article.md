## The 60-second version

**A DP is slow when each new state searches many old states.** This article gives seven ways to make that search cheap, or to shrink the states themselves.

- If the search is over a **prefix** of the last row, keep a running best ([[DP-07.01]]).
- If it is over a **range of values**, index a tree by value and ask for the best in the window ([[DP-07.02]]).
- If states are **events in time**, sort them by end and binary search for the compatible prefix ([[DP-07.03]]).
- If **intervals change costs**, add their fees to a range of candidates when they close ([[DP-07.04]]).
- If a state can be **negative**, shift it by an offset and choose the scan direction by the sign of the step ([[DP-07.05]]).
- If the table is too big because of **one parameter**, recover it, keep it as the value, or keep the best over it ([[DP-07.06]]).
- If the table is huge but **few states are reached**, use a map ([[DP-07.07]]).

The first move is always the same. Write the slow, correct recurrence. Then underline the part that searches. The tool depends on what that part asks.

## Use this when

| The statement or your recurrence shows | Reach for | Section |
|---|---|---|
| "may only move forward" or a minimum over k ≤ j | running minimum | [[DP-07.01]] |
| j < i with a value condition on a[j] | tree indexed by value | [[DP-07.02]] |
| bookings, start and end times, at most k of them | sort and binary search | [[DP-07.03]] |
| many intervals that pay if a chosen point is inside or missing | range add, range min | [[DP-07.04]] |
| balances, differences, signed totals | offset | [[DP-07.05]] |
| table too large, but one parameter looks redundant | drop or move it | [[DP-07.06]] |
| numbers up to 10^9 that shrink by halving | hash map memo | [[DP-07.07]] |

Do not use these when the plain DP already fits the time limit. A quadratic loop over n = 3,000 is about 9·10^6 steps. Writing a segment tree for it costs you time and adds bugs.

## When you're stuck on a problem like this

1. Write the recurrence in words, even if it is far too slow. Name what a cell means.
2. Count the states and the work per state. Multiply. Compare with about 10^8 per second.
3. If the **work per state** is the problem, look at what the inner loop asks. A sum, a minimum, a maximum, a count?
4. Does the set of allowed old states grow by one each step? Keep a running value.
5. Is it a range of values? Compress and use a Fenwick tree for growing maxima and prefix sums, or a segment tree for windows.
6. Do old values change in bulk as you advance? You need a tree with range updates.
7. If the **number of states** is the problem, look at the state. The book's catalogue of usual parameters helps: an index, a pair of indices, a subarray, a vertex, a remaining budget, a small set. Ask which of yours is implied by the others.
8. Are parameter values negative or sparse? Offset, or map.
9. Before coding, write a brute force for tiny inputs. Every method here has one.

### Where the other techniques live

The same pages of CP4 point to other DP ideas that this article does not repeat. Bitmask states are in [[DP-04.01]]. Splitting a range, as in matrix chain multiplication, is in [[DP-03.01]]. Digit states, optimisations such as the convex hull trick, and hard patterns have their own later articles. Egg dropping, the bitonic travelling salesman and the Chinese postman are special problems worth reading in the book once these seven are comfortable.

### Study route

The roadmap gives two weeks (days 647 to 660). Spend two days on each section. On each, read the story, cover the trace table and fill it yourself, then type the program from memory. Keep the last days for the six practice tasks and for the classic AtCoder puzzles Flowers and Intervals, which are left unsolved here on purpose.

## Cheat card

| Technique | Cell means | Update cost | Memory | Watch for |
|---|---|---|---|---|
| running minimum | best ending at dock j | O(1) | O(m) | read old before writing |
| value tree | best chain ending at height | O(log n) | O(n) | query first, then record |
| sorted events | best using first i jobs | O(log n) | O(n) per layer | sort by end |
| range add tree | best with latest post at j | O(log n) | O(n) | add to [0, l − 1] after passing r |
| offset | best for total s at s + offset | O(1) | O(range) | direction depends on sign |
| drop parameter | best value for the rest | as before | smaller | prove smaller is never worse |
| map memo | answer for a reached state | expected O(1) | reached states | memo valid only for the same inputs |

**Three bugs to check first.** Recording a state before querying it. A scan direction that reuses an item. An `int` where totals reach 10^12.

**Snippet names.** `relax`, `MaxTree`, `MaxFenwick`, `AddMin`, `Scramble` with `key`.

### Book shelf

- [[book:CP4-2:148|Competitive Programming 4 Book 2, sections 8.3.2 to 8.3.9]] (p. 412 printed): the parameter catalogue, offsets, dropping parameters, memo choices and binary search.
- [[book:CPH:96|Competitive Programmer's Handbook, ch. 9]] (p. 86 printed): Fenwick and segment trees, compression and range updates.

### Practice assignment

Six tasks. Task 01 is open; the others are folded. Write your own programs in the Practice folder and check them with `node check.mjs 01`.

| Task | Skill it checks |
|---|---|
| 01 | running minimum in both directions |
| 02 | a value tree with a window |
| 03 | sorted events and a limit on the count |
| 04 | range add and range minimum |
| 05 | signed totals |
| 06 | sparse states |

#### Task 01 · Stage spotlight

**Task.** A show has n songs and the light rail has m positions, numbered from 0. Playing song i with the light at position j costs a penalty p[i][j]. Before the first song the light may be anywhere at no cost. Between songs, moving the light left by one position costs L and moving it right by one costs R. Find the smallest total of penalties and moving costs.

**Input.** Line 1: n m L R. Then n lines of m penalties.

**Output.** The smallest total.

**Constraints.** 1 ≤ n ≤ 2000; 1 ≤ m ≤ 500; 0 ≤ L, R, p ≤ 10^9.

```input
3 4 2 5
4 9 7 8
9 6 3 9
8 9 9 1
```

```output
16
```

**Why.** The light sits at position 2 for the first two songs and moves right once for the third. The penalties are 7, 3 and 1, and the move costs 5, a total of 16.

<details class="answer">
<summary>Hint</summary>

Sweep the previous row from the left with cost R, then from the right with cost L.

</details>

<details class="answer">
<summary>Boundary checks</summary>

One position only; a move cost of 0; very large move costs, where the light never moves.

</details>

Return to [[DP-07.01]].

<details class="answer">
<summary>Task 02 · The gentle parade</summary>

**Task.** Lanterns stand in a fixed order, each with a height h and a brightness v. Choose some of them, keeping their order, so that any two neighbours in your choice differ in height by at most D. Get the largest total brightness. Choose at least one.

**Input.** Line 1: n D. Then n lines h v.

**Output.** The largest total.

**Constraints.** 1 ≤ n ≤ 200000; 0 ≤ D ≤ 10^9; 1 ≤ h, v ≤ 10^9.

```input
6 2
4 3
2 4
5 2
6 5
3 6
5 1
```

```output
14
```

**Why.** Heights 4, 2, 3, 5 have steps 2, 1 and 2, all at most 2. Their brightness is 3 + 4 + 6 + 1 = 14.

*Hint:* the window now reaches both above and below the current height. *Boundary checks:* D = 0; equal heights; a single lantern.

Return to [[DP-07.02]].

</details>

<details class="answer">
<summary>Task 03 · Hall hire</summary>

**Task.** A hall gets n booking requests. Request i runs from start s to end e, needs u minutes of setup just before s, and pays p. Two accepted requests must not overlap, and the setup of a later one must not start before the earlier one ends. Setups before the first booking are always possible. Accept at most K requests. Find the largest total pay.

**Input.** Line 1: n K. Then n lines s e u p.

**Output.** The largest total pay.

**Constraints.** 1 ≤ n ≤ 100000; 1 ≤ K ≤ 100; 0 ≤ s < e ≤ 10^9; 0 ≤ u ≤ 10^9; 1 ≤ p ≤ 10^9.

```input
5 2
0 4 0 5
2 6 0 7
5 8 1 4
7 10 1 6
9 12 1 3
```

```output
13
```

**Why.** Take the second request (2 to 6, pay 7) and the fourth (7 to 10, pay 6). The fourth needs one minute of setup, from 6 to 7, which starts just as the second ends. Total 13.

*Hint:* sort by end; the cut for request i is s − u. *Boundary checks:* K = 1; a setup that starts exactly at an end; a setup longer than the start time.

Return to [[DP-07.03]].

</details>

<details class="answer">
<summary>Task 04 · Watch towers in reach</summary>

**Task.** There are n sites in a line. A tower at site i costs c_i. There are m stretches; stretch j covers sites l to r and costs w_j if it contains no tower. Imagine a free tower at site 0 and another at site n + 1. Two neighbouring towers, the free ones included, may be at most D sites apart. Find the smallest total cost.

**Input.** Line 1: n m D. Line 2: c_1 to c_n. Then m lines l r w.

**Output.** The smallest total.

**Constraints.** 1 ≤ n ≤ 200000; 0 ≤ m ≤ 200000; 1 ≤ D ≤ n + 1; 0 ≤ c_i ≤ 10^9; 1 ≤ l ≤ r ≤ n; 1 ≤ w ≤ 10^9.

```input
5 3 3
4 6 3 7 5
1 2 5
2 3 4
4 5 9
```

```output
11
```

**Why.** Towers at sites 2 and 5 cost 6 + 5 = 11. All three stretches contain a tower, and the gaps are 2, 3 and 1.

*Hint:* the same range add as the lesson; the minimum is over the last D positions only. *Boundary checks:* D = 1 forces a tower everywhere; no stretches.

Return to [[DP-07.04]].

</details>

<details class="answer">
<summary>Task 05 · Uneven scales</summary>

**Task.** You have n parcels with weight w and value v. Each parcel goes on the left pan, on the right pan, or stays off. The left total minus the right total must equal d. Find the largest total value of the parcels you place on the pans. Print IMPOSSIBLE if no placement gives d. Placing nothing is allowed when d = 0.

**Input.** Line 1: n d. Then n lines w v.

**Output.** The largest value, or IMPOSSIBLE.

**Constraints.** 1 ≤ n ≤ 200; 1 ≤ w ≤ 1000; 1 ≤ v ≤ 10^9; |d| ≤ 10^9.

```input
4 0
3 4
2 5
1 1
2 1
```

```output
11
```

**Why.** All four parcels can be used: 3 + 1 on one side and 2 + 2 on the other. The value is 4 + 5 + 1 + 1 = 11.

*Hint:* the difference moves up by w, down by w, or not at all, so read from the old row. *Boundary checks:* d larger than the total weight; a negative d; a single parcel.

Return to [[DP-07.05]] and [[DP-07.06]].

</details>

<details class="answer">
<summary>Task 06 · Three vans</summary>

**Task.** A load of n parcels goes in one van for n·n, or is split into three parts of sizes ⌊n/3⌋, ⌊(n+1)/3⌋ and ⌊(n+2)/3⌋, each handled the same way, for an extra fee F. A part with no parcels costs nothing, and a single parcel costs 1. Answer q loads with the same fee.

**Input.** Line 1: q F. Then q lines n.

**Output.** One cost per line.

**Constraints.** 1 ≤ q ≤ 100000; 0 ≤ F ≤ 10^9; 1 ≤ n ≤ 10^9.

```input
4 20
37
1
2
3
```

```output
233
1
4
9
```

**Why.** A load of 2 costs 4 in one van and 22 split, so 4. Loads of 1 and 3 give 1 and 9. The load of 37 is cheaper split into 12, 12 and 13, and the total is 233.

*Hint:* memoise by load size; the same map serves every query. *Boundary checks:* fee 0; a huge fee; n·n needs 64 bits.

Return to [[DP-07.07]].

</details>

### Where to return if you get stuck

If a task fails, find the first wrong state on a tiny input with your brute force. Then go back to the section named under the task and compare your meaning of a cell with the one written there.
