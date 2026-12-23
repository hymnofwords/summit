## The 60-second version

A **greedy** method builds an answer step by step. At each step it takes the choice that looks best right now, and it never takes a choice back. Most of the time the work is *sorting by the right key*, then one loop. It is fast, and it is correct only when you can argue that the best-looking choice is safe.

- **Sort first** ([[GRD-01.01]]). In sorted order the pairs you care about become neighbours: equal values, the closest values, overlapping ranges (sort by start, keep one block, extend with `max`).
- **Take the best choice now** ([[GRD-01.02]]). Order the candidates, take each if allowed, never undo. Examples: coins `25 10 5 1` largest first, a cuttable bag by value per kilo, the hut walk (sleep at the farthest hut in reach).
- **Match smallest with smallest** ([[GRD-01.03]]). For a one-sided "at least as big" rule, sort both lists and give each item the smallest partner that fits. A pointer only moves forward.
- **Or largest with smallest** ([[GRD-01.04]]). To keep the largest pair total low, pair the two ends: position `i` with `n − 1 − i`. The goal decides which rule you want.
- **Choose the key** ([[GRD-01.05]]). For minimum total waiting, do short jobs first. For positive weights, sort by `time / weight`. To minimise the **worst lateness**, put the earliest deadline first. Add an index if ties must keep their input order.
- **Prove it with a swap** ([[GRD-01.06]]). Take any order, swap two neighbours that are out of greedy order, show the cost does not rise. Only the two swapped items change.
- **Break it first** ([[GRD-01.07]]). Write the slow method, compare on thousands of tiny inputs, shrink the failing one. Coins `1 3 4` and the whole-item bag are standard breakers.

## Use this when

**You are on Ladder days 106 to 113.** These days are the sorting and simple greedy block, shared with [[SRT-01]]. Day 111 is a contest day and day 112 is a review day. Use the four tasks below on day 113, and for every greedy task write one swap sentence before you code.

**A statement says "minimise" or "maximise" and the items can be put in an order.** Ask which key puts the best choice first, then test it ([[GRD-01.05]], [[GRD-01.07]]).

**You must pair or match items from two groups.** Like with like for capacity rules ([[GRD-01.03]]), opposites for balance ([[GRD-01.04]]).

**A rule passes the sample.** Stress it against a slow method before you submit ([[GRD-01.07]]).

**Not this article:**
- Choosing events with the earliest finish and other interval selection variants: later greedy articles.
- Dynamic programming for coin sets and whole-item bags where greedy fails: later DP articles.
- How the sorting algorithms work: [[SRT-01]].
- Heaps for "best candidate changes as you go": [[LNG-17.06]].

## When you're stuck on a problem like this

Walk down these eight checks in order. Stop at the first one that explains the failure.

1. **Is there a sort that makes pairs into neighbours?** Try it first ([[GRD-01.01]]).
2. **What is the key?** Write the goal as a sentence, then ask which item should go first and why ([[GRD-01.05]]).
3. **Is the limit one-sided or two-sided?** One-sided matching uses a forward pointer ([[GRD-01.03]]).
4. **Is the goal balance?** Then try the two ends ([[GRD-01.04]]).
5. **Can you write the swap sentence?** If the swap can hurt, the rule is wrong ([[GRD-01.06]]).
6. **Did you test a slow method on tiny inputs?** Do it now ([[GRD-01.07]]).
7. **Are ties decided?** If the order is printed, end the comparator with the index ([[GRD-01.05]]).
8. **Is every sum and product in** `long long`**?** Estimate the largest value first ([[LNG-04.03]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| duplicates or closest gap | sort a copy, scan `a[i] - a[i - 1]` |
| merge ranges | sort by start; `if (start <= end) end = max(end, e); else open a new block` |
| smaller ratio first | `a.t * b.w < b.t * a.w` with `long long` |
| fully decided order | chain of `if`s ending with `return x < y;` on the index |
| earliest deadline | sort by deadline, track `clock - deadline` |
| match one-sided "fits" | sort both, `while (k < m && kennels[k] < dog) ++k;` then use and `++k` |
| balance pairs | sort; `a[lo] + a[hi]`, `++lo`, `--hi` |
| farthest reach walk | sort stations, advance a pointer over all in reach, keep the last |
| remove one kennel from a multiset | `s.erase(it)`, never `s.erase(value)` |
| test a rule | greedy function, slow method, 10,000 tiny random inputs, shrink |

**Keys at a glance.**

| Goal | Sort by |
|---|---|
| smallest total of finishing times | time, smallest first |
| smallest sum of weight × finish | time / weight, smallest first |
| smallest worst lateness | deadline, earliest first |
| cuttable bag, most value | value per kilo, largest first |

**The three most common mistakes.** Sorting by the wrong key (time alone when weights exist). A comparator with `<=` or with undecided ties. Trusting a rule that was only checked on the sample.

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They practise a ratio key with a printed tie order (01), a farthest-reach walk (02), pairing the two ends (03), and merging ranges after a sort (04). Plan about an hour and a half for all four. For each, write the swap or exchange sentence in a comment before you run anything.

**Run your code locally.** Open `learn/work/GRD-01/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Cheapest job order

Read `n` (`1 ≤ n ≤ 6 · 10^4`), then `n` lines with a time `t` and a weight `w` (`1 ≤ t, w ≤ 10^4`). The jobs run one after another from time 0, in an order you choose. Job `i` costs `w` times the moment it finishes. Print the smallest total cost on the first line. On the second line print one order that reaches it, as job numbers from 1. If several jobs could go next with the same ratio, print the one with the **smaller job number** first.

**Sample input**

```input
4
4 1
2 3
6 2
3 3
```

**Sample output**

```output
58
2 4 3 1
```

<details class="spoiler">
<summary>Hint for 01</summary>

Sorting by time alone is not enough when weights differ, and sorting by weight alone is not either. Compare two jobs by how much waiting costs per minute of work: job `a` goes before job `b` when `t_a / w_a < t_b / w_b`. Compare without division, `t_a * w_b < t_b * w_a`, which stays exact in `long long` ([[GRD-01.05]]). The swap sentence is in [[GRD-01.06]]. For the printed order, end the comparator with the job number. The cost can pass 32 bits, so keep the clock and the cost in `long long`. In the sample the ratios are `4, 0.67, 3, 1`, so the order is `2 4 3 1`.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — Equal ratios keep the smaller job number first

```input
4
1 1
2 2
3 3
1 1
```

```output
32
1 2 3 4
```

**Test 2** — The weight changes the order

```input
2
5 10
1 1
```

```output
56
1 2
```

**Test 3** — One job

```input
1
7 3
```

```output
21
1
```

**Test 4** — Several ties and a mix

```input
5
2 4
1 2
3 1
6 3
9 6
```

```output
161
1 2 5 4 3
```

</details>

#### 02 · Fewest refuels

Read `n`, `R` and `D` (`0 ≤ n ≤ 2 · 10^5`, `1 ≤ R, D ≤ 10^9`), then, if `n > 0`, `n` positions of stations (`0 < x < D`). A car starts at position 0 with a full tank. A full tank lets it drive `R` units. At a station it can refuel to full. Print the fewest refuels needed to reach `D`, or `-1` if it cannot.

**Sample input**

```input
7 40 140
10 25 40 60 70 85 100
```

**Sample output**

```output
3
```

<details class="spoiler">
<summary>Hint for 02</summary>

This is the hut walk of [[GRD-01.02]]. Sort the stations. From the current position, look at every station within reach, `x <= position + R`, and move to the **last** (farthest) one. If there is none beyond the current position, print `-1`. Stop as soon as `position + R >= D`: arriving exactly at the end needs no refuel. One pointer over the sorted stations is enough, so the whole loop is linear after the sort. With the sample, the stops are 40, 70 and 100, three refuels.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — Reaching the end exactly

```input
1 5 10
5
```

```output
1
```

**Test 2** — A gap that is too wide

```input
1 4 10
5
```

```output
-1
```

**Test 3** — No stations needed

```input
0 10 5

```

```output
0
```

**Test 4** — Unsorted stations

```input
3 4 12
4 8 6
```

```output
2
```

</details>

#### 03 · Balanced pairs

Read `n` (`2 ≤ n ≤ 2 · 10^5`, even), then `n` task sizes (`1 ≤ size ≤ 2 · 10^9`). Put the tasks into `n / 2` pairs. A pair's load is the sum of its two sizes. Print the smallest possible value of the **heaviest** load.

**Sample input**

```input
6
9 2 7 4 8 3
```

**Sample output**

```output
11
```

<details class="spoiler">
<summary>Hint for 03</summary>

Pairing similar sizes piles the big tasks together, so the goal here calls for the opposite rule of [[GRD-01.03]]. Sort, then pair the smallest with the largest, the second smallest with the second largest, and so on ([[GRD-01.04]]). The answer is the largest of those sums. A single sum can reach `4 · 10^9`, so use `long long`, and read the sizes into `long long` too. For the sample `2 3 4 7 8 9` the pairs are `(2,9) (3,8) (4,7)`, all with load 11.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — Two tasks

```input
2
5 9
```

```output
14
```

**Test 2** — One huge task

```input
4
1 2 3 100
```

```output
101
```

**Test 3** — All equal

```input
4
7 7 7 7
```

```output
14
```

**Test 4** — Sums above 32 bits

```input
4
2000000000 2000000000 2000000000 2000000000
```

```output
4000000000
```

</details>

#### 04 · Blocks of time

Read `n` (`1 ≤ n ≤ 10^5`), then `n` closed ranges `s e` (`0 ≤ s ≤ e ≤ 10^9`). Two ranges belong to the same block if they share at least one point, directly or through other ranges. Print the number of blocks and the total length covered by all the ranges, separated by a space. A range with `s = e` has length 0 but still counts as part of a block.

**Sample input**

```input
6
9 12
1 4
3 6
11 15
20 22
5 5
```

**Sample output**

```output
3 13
```

<details class="spoiler">
<summary>Hint for 04</summary>

Sort the ranges by start ([[GRD-01.01]]), then walk through them with one current block. If the next start is at most the block's end, extend the end with `max(end, e)`. Otherwise close the block (add `end - start` to the covered length) and open a new one. Touching ranges such as `1 3` and `3 6` share the point 3, so they join. Do not set the end to the new range's end: a short range inside a long one would shrink the block. The covered length can reach `10^9`, so keep it in `long long`. In the sample the blocks are `[1,6]`, `[9,15]` and `[20,22]`, covering `5 + 6 + 2 = 13`.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — Touching ranges join

```input
2
1 3
3 6
```

```output
1 5
```

**Test 2** — Ranges inside a long one

```input
3
0 10
2 3
4 5
```

```output
1 10
```

**Test 3** — Many identical points

```input
3
5 5
5 5
5 5
```

```output
1 0
```

**Test 4** — Unsorted input

```input
4
7 9
0 2
2 4
12 12
```

```output
3 6
```

</details>
