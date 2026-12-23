## The 60-second version

Two pointers save work when one comparison rules out **a whole group of candidates**. In a sorted array, if the smallest value plus the largest falls short, the smallest cannot reach the target with any partner. Discard it. Each end moves at most n times, giving a linear scan. Include sorting in your cost if the input starts unordered. For three-sum, repeating that scan for each first value takes quadratic time.

- **Pointers closing in** ([[SRC-02.01]]). Sort, put `i` at the left end and `j` at the right end. Total too small: `++i`. Too big: `--j`. When `a[i] + a[j]` fits under a limit, add `j − i` pairs at once. Skip equal values after a match to list each pair once. Use `i < j`, and `long long` for counts.
- **A sliding window** ([[SRC-02.02]]). For non-negative values and a sum **at most** `S`, shrink while the sum is too large. Once valid, `r − l + 1` gives both the length and the number of valid nonempty windows ending at `r`. For the shortest sum **at least** a positive `S`, record each valid length before shrinking. Negative values can break both rules.
- **Merging two sorted lists** ([[SRC-02.03]]). One pointer in each list, take the smaller front (strict `b[j] < a[i]` keeps it stable), copy the rest. Swallow all copies of a value to get union, intersection and difference. Pair counts across the lists grow with one pointer.
- **Fix one, then two pointers** ([[SRC-02.04]]). Sort, fix `a[i]`, and run the pair search on the positions after `i`. Cost `O(n²)`. Count triples under a limit with `k − j` at once, and count triangles by fixing the longest side with a strict `>`.

## Use this when

**You are on Ladder days 141 to 144.** These days are the two pointers block. Use the four tasks below on day 144, and for each one write down which shape it needs before you code.

**A statement mentions a sorted array and a pair, or "two numbers that add up".** Think about pointers from both ends ([[SRC-02.01]]).

**A statement asks for the longest, shortest or number of consecutive stretches that satisfy a rule.** Try a sliding window, and check that the rule is monotone ([[SRC-02.02]]).

**A statement gives two sorted lists, or asks what two lists have in common.** Merge them with one pointer each ([[SRC-02.03]]).

**A statement asks for three values with a total, or a triangle.** Fix one and use two pointers on the rest ([[SRC-02.04]]).

**Not this article:**
- Searching a sorted array for one value, or for the answer of a yes-or-no question: [[SRC-03]].
- Largest and smallest in a window in `O(1)`: [[SRC-06]].
- Range sums with many queries: [[DS-02]].

## When you're stuck on a problem like this

Walk down these eight checks in order. Stop at the first one that explains the failure.

1. **Is the array sorted?** Closing pointers and merges need it ([[SRC-02.01]]).
2. **Did you move the correct pointer?** Total too small, the left one moves right. Total too big, the right one moves left.
3. **Is the rule monotone for windows?** If a good window can turn bad when it gets shorter, the window method fails ([[SRC-02.02]]).
4. **Is the window repaired before you record it?** Shrink first, then compute `r − l + 1`.
5. **Are ties handled as the statement says?** `<` versus `<=` changes pair counts and the stability of a merge.
6. **Are duplicates skipped or swallowed?** Listing distinct pairs and set operations need it ([[SRC-02.03]]).
7. **Is every sum and count 64-bit?** Pair counts reach `2 · 10¹⁰`, and three values of `10⁹` overflow `int`.
8. **Does a failure end the search too early?** For triples, a failed fixed value only moves on to the next one.

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| pair with a given sum | `while (i < j) { s = a[i] + a[j]; if (s == t) ...; if (s < t) ++i; else --j; }` |
| pairs with total at most `L` | `if (a[i] + a[j] <= L) { cnt += j - i; ++i; } else --j;` |
| longest good window | `add(a[r]); while (bad) remove(a[l++]); best = max(best, r - l + 1);` |
| shortest good window | `add(a[r]); while (good) { best = min(best, r - l + 1); remove(a[l++]); }` |
| number of good windows | `cnt += r - l + 1;` after repairing the window |
| fixed window of size `k` | `sum += a[r]; if (r >= k) sum -= a[r - k];` |
| merge | `if (b[j] < a[i]) take b else take a`, then copy the rest |
| all copies of a value | `while (i < n && a[i] == x) ++i;` |
| triples with total at most `L` | for each `i`: `j = i + 1`, `k = n - 1`, add `k - j` when it fits |
| triangle count | fix the longest `a[k]`, count pairs with `a[i] + a[j] > a[k]` |

**Sizes to remember.** After one sort, pointer walks cost `O(n)`, and triples cost `O(n²)`: `4.5 · 10⁶` steps for `n = 3000`. The pair count for `n = 2 · 10⁵` is `2 · 10¹⁰`.

**The three most common mistakes.** Forgetting to sort. Using `int` for counts and totals. Moving the wrong pointer, or stopping a search on the first failure.

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They practise pointers from both ends with a count (01), a sliding window with a counted result (02), a merge of two sorted lists (03), and a fixed value with two pointers (04). Plan about an hour and a half for all four. Before you write code, say in a comment which shape you use and why it is fast enough.

**Run your code locally.** Open `learn/work/SRC-02/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Gift pairs

Read `n` and `T` (`1 ≤ n ≤ 2 · 10^5`, `|T| ≤ 2 · 10^9`), then `n` prices `a_i` with `|a_i| ≤ 10^9`. A gift is a pair of two different items. Print two things separated by a space: the number of pairs whose prices add up to at most `T`, and the largest such total. If no pair fits, print `0 none`.

**Sample input**

```input
7 10
7 2 9 4 4 1 8
```

**Sample output**

```output
11 10
```

<details class="spoiler">
<summary>Hint for 01</summary>

A double loop makes `2 · 10^10` checks, so sort the prices and put one pointer at each end ([[SRC-02.01]]). When `a[i] + a[j] ≤ T`, the item `i` also fits with every position from `i + 1` to `j`, so add `j − i` pairs, remember the total as a candidate for the largest, and move `i` right. Otherwise move `j` left. The count can be about `2 · 10^10`, so use `long long`. When the count is 0, print the word `none`. In the sample the sorted prices are `1 2 4 4 7 8 9`: the pair `1 + 9` gives the largest fitting total, 10, and there are 11 pairs.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A single item

```input
1 5
3
```

```output
0 none
```

**Test 2** — Two items over budget by one

```input
2 5
3 3
```

```output
0 none
```

**Test 3** — Everything is free

```input
4 0
0 0 0 0
```

```output
6 0
```

**Test 4** — Totals that overflow `int`

```input
3 2000000000
1000000000 1000000000 1000000000
```

```output
3 2000000000
```

</details>

#### 02 · Calm stretches

Read `n` and `D` (`1 ≤ n ≤ 2 · 10^5`, `0 ≤ D ≤ 3 · 10^9`), then `n` readings `a_i` with `|a_i| ≤ 10^9`. A stretch of consecutive readings is calm if its largest reading minus its smallest is at most `D`. Print two numbers separated by a space: the length of the longest calm stretch, and the number of calm stretches (a single reading counts as a stretch).

**Sample input**

```input
8 3
5 6 4 9 10 3 4 8
```

**Sample output**

```output
3 13
```

<details class="spoiler">
<summary>Hint for 02</summary>

If a stretch is calm, every stretch inside it is calm too, so a sliding window works ([[SRC-02.02]]). Walk the right end `r`, add `a[r]` to a `multiset`, and while the largest minus the smallest is more than `D`, erase `a[l]` (one copy, with `erase(find(...))`) and move `l` right. After repairing the window, every start from `l` to `r` is calm, so add `r − l + 1` to the count and update the longest length. The count can reach `2 · 10^10`, so use `long long`. In the sample, the longest calm stretch has length 3, and the stretches ending at each position number `1, 2, 3, 1, 2, 1, 2, 1`, for 13.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A single reading

```input
1 0
5
```

```output
1 1
```

**Test 2** — All readings equal

```input
3 0
4 4 4
```

```output
3 6
```

**Test 3** — Every neighbour differs

```input
3 0
1 2 3
```

```output
1 3
```

**Test 4** — The widest allowed spread

```input
4 2000000000
-1000000000 1000000000 -1000000000 1000000000
```

```output
4 10
```

</details>

#### 03 · Two sorted lists

Read `n` and `m` (`1 ≤ n, m ≤ 2 · 10^5`), then a list `a` of `n` integers and a list `b` of `m` integers. Both lists are sorted from smallest to largest, repeats are allowed, and every value has absolute value at most `10^9`. Print four numbers separated by spaces: how many distinct values occur in at least one list, how many distinct values occur in both, the smallest `|a_i − b_j|` over all pairs, and the number of pairs `(i, j)` with `a_i < b_j`.

**Sample input**

```input
5 6
1 4 4 9 12
2 4 7 12 15 20
```

**Sample output**

```output
8 2 0 19
```

<details class="spoiler">
<summary>Hint for 03</summary>

Use one pointer in each list ([[SRC-02.03]]). For the distinct counts, each round takes the smallest value still waiting and swallows every copy of it from both lists, remembering whether it was in `a`, in `b`, or in both. For the smallest gap, compare the two fronts, record the difference, and move the pointer at the smaller front. For the pairs with `a_i < b_j`, walk `b` upwards, keep `i` as the number of values of `a` below `b[j]`, and add `i` for each `j`. The pair count can reach `4 · 10^10`, so use `long long`. In the sample, 8 distinct values occur in all, `4` and `12` are in both, the gap is 0 (a shared 4) and 19 pairs have `a_i < b_j`.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — Equal single values

```input
1 1
5
5
```

```output
1 1 0 0
```

**Test 2** — Values at the two limits

```input
1 1
-1000000000
1000000000
```

```output
2 0 2000000000 1
```

**Test 3** — All values equal

```input
3 3
2 2 2
2 2 2
```

```output
1 1 0 0
```

**Test 4** — Repeated values only in one list

```input
2 4
1 1
3 3 4 4
```

```output
3 0 2 8
```

</details>

#### 04 · Triples under a limit

Read `n` and `S` (`3 ≤ n ≤ 3000`, `|S| ≤ 3 · 10^9`), then `n` values `a_i` with `|a_i| ≤ 10^9`. A triple is three values at different positions. Print two numbers separated by a space: how many triples have a total of at most `S`, and the smallest possible `|total − S|` over all triples.

**Sample input**

```input
7 13
6 1 5 3 3 8 2
```

**Sample output**

```output
23 0
```

<details class="spoiler">
<summary>Hint for 04</summary>

A triple loop makes about `4.5 · 10^9` steps for `n = 3000`, so sort and fix the first value `a[i]` ([[SRC-02.04]]). Then run two pointers `j = i + 1` and `k = n − 1` on the rest: when the total fits, add `k − j` triples at once and move `j` right, otherwise move `k` left. Update the smallest gap at every look, whether the total is above or below `S`. The total of three values and the count both need `long long`, since the count can be about `4.5 · 10^9`. In the sample the sorted values are `1 2 3 3 5 6 8` and the limit is 13: 23 triples fit, and one triple has a total of exactly 13, so the gap is 0.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — All zeros

```input
3 0
0 0 0
```

```output
1 0
```

**Test 2** — One triple over the limit by one

```input
3 5
1 2 3
```

```output
0 1
```

**Test 3** — One triple exactly on the limit

```input
3 6
1 2 3
```

```output
1 0
```

**Test 4** — The most negative values

```input
3 -3000000000
-1000000000 -1000000000 -1000000000
```

```output
1 0
```

</details>
