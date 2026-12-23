## The 60-second version

**What should share a counter?** To count equal values, use the value as the key. To group words by length, use the length. A small range of nonnegative keys fits in an array. For a handful of large or negative keys, a map stores only the keys you encounter. Check whether the question counts values, positions or pairs of positions.

- **Frequency array** ([[DS-01.01]]). If values are small (up to a few million), keep `cnt[v]` and do `++cnt[x]` per element. Read the mode, the mex or the "exactly once" count in one pass over the counters. Scan from small to large with a strict `>` for the smallest value on a tie. Negative values need an offset. Many test cases need a reset of only the touched slots.
- **Map for big values** ([[DS-01.02]]). Use `++cnt[x]` to count a key. Use `find` for a lookup that must leave the map unchanged. A `map` keeps keys sorted with `O(log n)` lookup. An `unordered_map` offers average `O(1)` lookup, but collisions can slow it down. If you know all the keys in advance, you can compress them to array indices.
- **Equal pairs** ([[DS-01.03]]). A group of `c` equal items holds `c(c − 1)/2` pairs. Group first, then add up, or add `seen[key]++` while scanning. Rewrite the condition so each item has its own key (`a[i] − i`, `a mod k`). The answer needs `long long`.
- **Grouping by a key** ([[DS-01.04]]). `groups[key].push_back(i)` puts items together. The key must be canonical: equal for items that belong together, different for the rest. Sorted letters, a fraction in lowest terms with a positive denominator, a direction divided by the gcd.

## Use this when

**You are on Ladder days 129 to 134.** These days are the counting block. Day 132 is a contest day and day 133 is a review day. Use the four tasks below on day 134, and for each one write down which of the four tools it needs before you code.

**A statement asks "how many times", "which value is most common", or "which value is missing".** Use a frequency array when the values are small ([[DS-01.01]]) and a map when they are large ([[DS-01.02]]).

**A statement asks to count pairs with a property.** Look for a key that both items of a pair share, then add `c(c − 1)/2` per group ([[DS-01.03]]).

**A statement asks to put items into "kinds", "classes" or "teams".** Design a canonical key and group by it ([[DS-01.04]]).

**A statement gives huge values but few of them.** Count with a map, or sort and compress ([[DS-01.02]]).

**Not this article:**
- Ranges of an array and sums over ranges: [[DS-02]].
- Joining groups as facts arrive: [[DS-06]].
- Windows that slide over the list: [[SRC-02]].

## When you're stuck on a problem like this

Walk down these eight checks in order. Stop at the first one that explains the failure.

1. **Is the array big enough?** It needs `maxValue + 1` slots, and one more for a mex ([[DS-01.01]]).
2. **Can a value be negative or huge?** Shift negative values, or switch to a map or compression.
3. **Did a read insert a key?** `cnt[x]` on a missing key adds it. Use `find` or `count` for lookups ([[DS-01.02]]).
4. **Is the key type big enough?** Values up to 10¹⁸ need `long long`, not `int`.
5. **Is the tie rule written into the comparison?** Strict `>` from small to large keeps the smallest.
6. **Does the answer overflow?** Pair counts reach `2 · 10¹⁰`. Use `long long` ([[DS-01.03]]).
7. **Is the key canonical?** Test it on one pair that belongs together and one that does not ([[DS-01.04]]).
8. **Is something reset between test cases?** Clear a map, or undo the touched slots of an array.

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| count small values | `vector<int> cnt(maxV + 1); ++cnt[x];` |
| negative values | `++cnt[x - low];` |
| mode, smallest on a tie | scan `v` upward, `if (cnt[v] > best) { best = cnt[v]; mode = v; }` |
| mex | first `v` with `cnt[v] == 0`, else `size` |
| count big values | `map<long long, int> cnt; ++cnt[x];` |
| look up without inserting | `auto it = cnt.find(x); int c = it == cnt.end() ? 0 : it->second;` |
| equal pairs, one scan | `pairs += seen[key]++;` |
| pairs inside a group | `c * (c - 1) / 2` in `long long` |
| key for `a[j] - a[i] == j - i` | `a[i] - i` |
| remainder key, any sign | `((x % k) + k) % k` |
| group by key | `groups[key].push_back(i);` |
| anagram key | sort the letters of the word |
| fraction key | make `q > 0`, divide both by `gcd(abs(p), q)` |

**Sizes to remember.** An `int` array of `10⁶` slots is 4 MB, of `10⁷` slots is 40 MB. A `map` entry costs about 40 to 50 bytes. `n(n − 1)/2` passes `2 · 10¹⁰` at `n = 2 · 10⁵`.

**The three most common mistakes.** Reading a map with `[]`. Using `int` for a pair count or a big key. Writing a key that is not canonical, such as the sum of letters.

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They practise a frequency array with a tie rule (01), a map with queries on huge values (02), equal pairs after rewriting the condition (03), and grouping by a normalised fraction (04). Plan about an hour and a half for all four. Before you write code, say in a comment what the key is.

**Run your code locally.** Open `learn/work/DS-01/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Exam score summary

Read `n` (`1 ≤ n ≤ 2 · 10^5`) and then `n` integers, each between `0` and `10^6`. Print four numbers separated by spaces: the most common score (the smallest one if several tie), how many times it occurs, the smallest non-negative integer that is not among the scores, and how many different scores occur exactly once.

**Sample input**

```input
10
3 7 3 0 7 3 1 5 7 2
```

**Sample output**

```output
3 3 4 4
```

<details class="spoiler">
<summary>Hint for 01</summary>

The scores are small, so keep one counter for each value from 0 to `10^6 + 1` ([[DS-01.01]]). One pass over the counters gives all four answers. Scan from 0 upwards and replace the mode only on a strictly larger count, so the smallest score wins a tie. The smallest absent value is the first counter equal to 0. The array needs one slot more than the largest score, so that a full set `0 … 10^6` still has an absent value. In the sample, 3 and 7 both occur three times, so the answer is 3; the value 4 is the first missing one; and 0, 1, 2 and 5 occur once.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A single zero

```input
1
0
```

```output
0 1 1 1
```

**Test 2** — The largest score

```input
1
1000000
```

```output
1000000 1 0 1
```

**Test 3** — All scores equal

```input
5
3 3 3 3 3
```

```output
3 5 0 0
```

**Test 4** — Every score from 0 up

```input
6
0 1 2 3 4 5
```

```output
0 1 6 6
```

</details>

#### 02 · Account log queries

Read `n` and `q` (`1 ≤ n, q ≤ 2 · 10^5`), then `n` account numbers, then `q` query numbers. Every number is between `0` and `10^18`. For each query, print on its own line how many times that number appears among the `n` account numbers.

**Sample input**

```input
7 4
4000000000000 17 4000000000000 999999999999999999 17 4000000000000 5
17 4000000000000 18 5
```

**Sample output**

```output
2
3
0
1
```

<details class="spoiler">
<summary>Hint for 02</summary>

An array of `10^18` slots is impossible, but only `n` different numbers can appear, so use `map<long long,int>` ([[DS-01.02]]). Count with `++cnt[x]`. For a query, use `find` and print 0 when the key is missing, so the queries do not add keys. The key type must be `long long`, because numbers above `2^31` do not fit in an `int`. A sorted vector with `equal_range` works too. In the sample, 17 appears twice, `4000000000000` three times, 18 never and 5 once.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — The largest number

```input
1 1
1000000000000000000
1000000000000000000
```

```output
1
```

**Test 2** — Queries that include a missing number

```input
3 3
5 5 5
5 6 4
```

```output
3
0
0
```

**Test 3** — Numbers close to 10^18

```input
4 4
1000000000000000000 999999999999999999 1000000000000000000 0
999999999999999999 1000000000000000000 1 0
```

```output
1
2
0
1
```

**Test 4** — Numbers that collide when cut to 32 bits

```input
2 2
4294967296 1
0 4294967297
```

```output
0
0
```

</details>

#### 03 · Value grows with position

Read `n` (`1 ≤ n ≤ 2 · 10^5`) and then `n` integers `a₁ … a_n` with `|a_i| ≤ 10^9`. Count the pairs of positions `i < j` for which `a_j − a_i = j − i`. Print the count.

**Sample input**

```input
6
5 6 2 8 4 9
```

**Sample output**

```output
4
```

<details class="spoiler">
<summary>Hint for 03</summary>

Rewrite the condition as `a_j − j = a_i − i` ([[DS-01.03]]). Two positions form a pair exactly when they share the key `a − index`. Count the keys with a `map<long long,long long>`. When item `i` arrives, it forms `seen[key]` new pairs, so add that and then increase it. A group of `c` positions holds `c(c − 1)/2` pairs, and the total can reach about `2 · 10^10`, so use `long long`. In the sample, the keys are 5, 5, 0, 5, 0, 4: three equal and two equal give 3 + 1 pairs.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A single element

```input
1
5
```

```output
0
```

**Test 2** — Everything on one line

```input
5
1 2 3 4 5
```

```output
10
```

**Test 3** — Falling values

```input
5
5 4 3 2 1
```

```output
0
```

**Test 4** — Large negative values

```input
6
-1000000000 -999999999 -999999998 7 8 9
```

```output
6
```

</details>

#### 04 · Equal fractions

Read `n` (`1 ≤ n ≤ 2 · 10^5`), then `n` lines each with two integers `p` and `q` (`|p| ≤ 10^9`, `1 ≤ |q| ≤ 10^9`), the fraction `p / q`. Two fractions are equal when they have the same value. Print two numbers separated by a space: how many different values occur, and how many fractions share the most common value.

**Sample input**

```input
8
1 2
2 4
-3 -6
3 -6
0 5
0 -9
6 9
2 3
```

**Sample output**

```output
4 3
```

<details class="spoiler">
<summary>Hint for 04</summary>

Give each fraction a canonical key ([[DS-01.04]]): move the sign to the numerator so that the denominator is positive, then divide both numbers by `gcd(|p|, q)`. The fraction `0/q` becomes `0/1` because `gcd(0, q) = q`. Do not use floating point: two different fractions near 1 can round to the same `double`. Count the keys with a `map<pair<long long,long long>,int>`, and read the number of groups and the largest count. In the sample, `1/2`, `2/4` and `−3/−6` share the key `1/2`, and `0/5` and `0/−9` share `0/1`.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A single zero

```input
1
0 5
```

```output
1 1
```

**Test 2** — A fraction equal to minus one

```input
1
1000000000 -1000000000
```

```output
1 1
```

**Test 3** — Two fractions that are close but different

```input
4
999999999 1000000000
999999998 999999999
1 2
-1 -2
```

```output
3 2
```

**Test 4** — Opposite signs

```input
3
1 3
-1 3
2 -6
```

```output
2 2
```

</details>
