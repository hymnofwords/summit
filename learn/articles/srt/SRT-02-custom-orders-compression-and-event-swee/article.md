## The 60-second version

**Decide what should happen when two keys tie.** At a shared time, does a departing guest free a seat before the next guest arrives? For equal scores, does arrival order matter? These decisions determine the comparator or the order of events in a sweep. Write a tied example before you sort.

- A comparator must be a **strict weak order**: `a < a` is false, and "not less than" in both directions means equal. Return `a < b`, never `a - b`, and never `<=`. A broken rule can crash `sort` ([[SRT-02.01]]).
- Take the arguments of a comparator by `const&`. Sorting 500,000 strings with by-value parameters took about 6 times longer in one test ([[SRT-02.01]]).
- `stable_sort` keeps equal elements in their input order. To sort by several keys, sort by the least important key first and the most important last, or put all keys in one comparator ([[SRT-02.02]]).
- A **derived key** puts the whole decision into one number per item. For "exactly `k` items to Alice", sort by `a - b` and take the `k` smallest ([[SRT-02.03]]).
- Compare fractions by cross-multiplication, `p * s < r * q`. Division with `double` can call two different fractions equal ([[SRT-02.03]]).
- **Coordinate compression** replaces huge values by ranks: sort, `unique`, `lower_bound`. Between two neighbouring ends nothing changes, so a difference array over the ranks describes the whole line ([[SRT-02.04]]).
- A **sweep** turns each interval into a start and an end event, sorts them, and keeps a counter. At equal times, departures go first for half-open intervals and arrivals first for closed ones ([[SRT-02.05]]).
- To keep the most events that do not overlap, sort by **end** and take whatever starts at or after the last end. Shortest first and earliest start first are wrong. To pin every interval with the fewest points, sort by right end and pin at the right end ([[SRT-02.06]]).
- For one machine and equal customers, do the shortest job first. With weights, sort by `t / w`, compared by `t_x * w_y < t_y * w_x`. Both are proved by swapping two neighbours ([[SRT-02.07]]).

## Use this when

**The order is not "smallest first".** Write a comparator with a clear tie-break ([[SRT-02.01]]).

**Several keys decide the order, or equal items must stay in input order.** `stable_sort` or one combined comparator ([[SRT-02.02]]).

**You must choose some items out of many and each has two costs.** Look for a difference or a sum that makes one number per item ([[SRT-02.03]]).

**Values go up to 10^9 or more, but only** `n` **of them matter.** Compress them, then use arrays ([[SRT-02.04]]).

**Intervals overlap, and you need a maximum overlap, a covered length, or a count of intervals around a point.** Sort the events and sweep ([[SRT-02.05]]).

**You must choose the most events that fit on one stage, or the fewest points that touch every interval.** Sort by end ([[SRT-02.06]]).

**Jobs run one after another and you must pick the order.** Think of a swap of two neighbours and ask when it helps ([[SRT-02.07]]).

**Not this article:**
- The sorting algorithms themselves, and the `k`-th smallest: [[SRT-01]] and [[SRT-03]].
- Greedy proofs in general, and weighted selection of events: [[GRD-01]] and [[GRD-02]].
- Sets and maps with custom comparators: [[LNG-18]].
- Range structures over the compressed coordinates: [[DS-07]].

## When you're stuck on a problem like this

Walk down these seven checks in order. Stop at the first line that exposes the bug.

1. **Does the comparator return** `a < b`**?** Not `a - b`, not `<=` ([[SRT-02.01]]).
2. **Are all ties settled?** If the problem prints the order, add the index as the last key ([[SRT-02.01]]).
3. **Is the order of the sort passes right?** The least important key goes first, and only with `stable_sort` ([[SRT-02.02]]).
4. **Do the differences or products fit?** Use `long long`, and cross-multiply instead of dividing ([[SRT-02.03]]).
5. **Is every value that you look up in the compressed list?** Both ends of each interval, and `r + 1` for closed ones ([[SRT-02.04]]).
6. **Which event goes first at the same time?** Decide from the words half-open or closed ([[SRT-02.05]]).
7. **Was the greedy sorted by the right key?** End time for selection, right end for pins, duration or ratio for jobs ([[SRT-02.06]], [[SRT-02.07]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Sort by a key, biggest first | `sort(v.begin(), v.end(), [](const T& a, const T& b) { return a.key > b.key; });` |
| Several keys at once | `tie(a.x, a.y) < tie(b.x, b.y)` |
| Keep equal items in input order | `stable_sort(v.begin(), v.end(), cmp);` |
| Sort indices by a key | `sort(id.begin(), id.end(), [&](int i, int j) { return key[i] < key[j]; });` |
| The `k` smallest, unsorted | `nth_element(d.begin(), d.begin() + k, d.end());` |
| Compare `p/q` with `r/s` | `p * s < r * q` with positive `q` and `s` |
| Compress values | `sort(xs.begin(), xs.end()); xs.erase(unique(xs.begin(), xs.end()), xs.end());` |
| The rank of `x` | `lower_bound(xs.begin(), xs.end(), x) - xs.begin()` |
| Closed segment `[l, r]` as half-open | `[l, r + 1)` |
| Events, departures first | pairs `(time, -1)` for the end and `(time, +1)` for the start |
| Closed intervals, a query at `x` | order at one coordinate: starts, queries, ends |
| Most events that do not overlap | sort by end, take if `start >= lastEnd` |
| Fewest pins | sort by right end, pin at `r` when `l > lastPin` |
| Shortest job first | sort by duration, running clock |
| Weighted jobs | sort so that `t_x * w_y < t_y * w_x` |

**Numbers to remember.** Sorting `10^6` numbers takes well under a second. Sorting `2·10^5` events with a comparator is not a problem. The product of two numbers up to `10^9` fits in `long long`, and the product of two up to `10^18` needs `__int128`. A closed segment with ends up to `10^9` has `r + 1` up to `10^9 + 1`, which still fits in `int`.

**The three most common bugs.** A comparator that returns `a - b`. The wrong event first at equal times. A greedy sorted by the wrong key (shortest or earliest start instead of earliest end).

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They practise a comparator on strings (01), compression with `lower_bound` (02), a sweep over intervals with huge coordinates (03), and the shortest-first exchange rule (04). Plan about an hour and a half for all four.

**Run your code locally.** Open `learn/work/SRT-02/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Largest number

Read `n` (`1 ≤ n ≤ 10^5`), then `n` integers between `0` and `10^9`. Join them one after another, each used exactly once and in any order you like, to make one long decimal number. Print the largest number that can be made. If every integer is `0`, print a single `0`.

**Sample input**

```input
3
3 30 34
```

**Sample output**

```output
34330
```

<details class="spoiler">
<summary>Hint for 01</summary>

Order the numbers as **text**, not as values. Put `x` before `y` when `x + y` is larger than `y + x` as strings. That rule is a strict weak order, so `sort` accepts it. Take the strings by `const&`. If the first string after sorting is `"0"`, every number is zero and the answer is `0`.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — One number, which is zero

```input
1
0
```

```output
0
```

**Test 2** — Three zeros, so the answer is a single `0`

```input
3
0 0 0
```

```output
0
```

**Test 3** — Two numbers where one is the start of the other

```input
2
12 121
```

```output
12121
```

**Test 4** — Five numbers that share leading digits

```input
5
9 91 5 56 54
```

```output
99156554
```

</details>

#### 02 · Distinct below

Read `n` and `q` (`1 ≤ n, q ≤ 2·10^5`), then `n` integers, then `q` query values. All numbers are between `−10^18` and `10^18`. For each query `x`, print how many **different** values in the array are strictly smaller than `x`, one answer per line.

**Sample input**

```input
5 4
7 3 7 10 3
3 4 8 11
```

**Sample output**

```output
0
1
2
3
```

<details class="spoiler">
<summary>Hint for 02</summary>

Sort a copy of the array and remove the duplicates. Then the answer for `x` is the number of kept values below `x`, which is the position that `lower_bound` returns. The values do not fit in `int`, so use `long long` for the array and for the queries.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — One value, queried at itself and above it

```input
1 2
5
5 6
```

```output
0
1
```

**Test 2** — The two extreme values and zero

```input
3 3
-1000000000000000000 1000000000000000000 0
-1000000000000000000 0 1000000000000000000
```

```output
0
1
2
```

**Test 3** — The same value four times

```input
4 2
2 2 2 2
2 3
```

```output
0
1
```

**Test 4** — Three values that are next to each other near the top of the range

```input
3 3
1000000000000000000 999999999999999999 999999999999999998
999999999999999999 1000000000000000000 5
```

```output
1
2
0
```

</details>

#### 03 · Lonely moments

Read `n` (`1 ≤ n ≤ 2·10^5`) and then `n` half-open intervals `[l, r)` with `0 ≤ l < r ≤ 10^12`. Print the total length of the line that lies inside **exactly one** interval.

**Sample input**

```input
3
0 10
5 15
12 20
```

**Sample output**

```output
12
```

<details class="spoiler">
<summary>Hint for 03</summary>

Make an event `+1` at every `l` and an event `-1` at every `r`, and sort them. Walk through them with a counter and the time of the previous event. Before you apply an event, add the gap `t − prev` to the answer if the counter is exactly `1`. The coordinates need `long long`.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — One interval

```input
1
3 9
```

```output
6
```

**Test 2** — Two intervals that touch at one point

```input
2
0 5
5 9
```

```output
9
```

**Test 3** — Two intervals that reach the largest coordinate, so the numbers pass the `int` limit

```input
2
0 1000000000000
5 1000000000000
```

```output
5
```

**Test 4** — Three intervals that overlap in a staircase

```input
3
1 4
2 5
3 6
```

```output
2
```

</details>

#### 04 · Delivery round

Read `n` (`1 ≤ n ≤ 2·10^5`) and then `n` parcels. Parcel `i` has a delivery time `t_i` (`1 ≤ t_i ≤ 10^6`) and a promised time `P_i` (`0 ≤ P_i ≤ 10^9`). The parcels are delivered one after another from time `0`, with no breaks, in an order that you choose. A parcel delivered at time `x` earns `P_i − x` points, and the points can be negative. Print the largest possible total.

**Sample input**

```input
4
3 9
1 4
2 12
4 6
```

**Sample output**

```output
11
```

<details class="spoiler">
<summary>Hint for 04</summary>

The sum of the promised times does not depend on the order, so you need the smallest possible sum of finishing times. Deliver the shortest parcels first. Keep a clock, add `t` to it for each parcel, and add `P − clock` to the total. The total can reach about `2·10^14`, so use `long long`.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — One parcel

```input
1
5 3
```

```output
-2
```

**Test 2** — Three parcels of the largest time, so the total passes the `int` limit

```input
3
1000000 1000000000
1000000 1000000000
1000000 1000000000
```

```output
2994000000
```

**Test 3** — Three parcels with the same time and different promises

```input
3
2 100
2 1
2 50
```

```output
139
```

**Test 4** — Three parcels with promise zero, so every score is negative

```input
3
5 0
1 0
3 0
```

```output
-14
```

</details>
