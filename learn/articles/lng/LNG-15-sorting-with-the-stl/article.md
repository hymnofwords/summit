## The 60-second version

`std::sort` orders a range using `O(n log n)` comparisons. **Decide what wins a tie before writing the comparator.** An item must never come before itself. If equal keys must keep their current order, use `std::stable_sort`. When scanning equal groups after sorting, remember that the last group has no following key to signal its end.

- `sort(v.begin(), v.end())` sorts the range from the first iterator up to, but not including, the second. It sorts in place and returns nothing ([[LNG-15.01]]).
- Decreasing order: `greater<>()`. With several keys, `greater<>()` flips all of them, so negate one numeric key or write a comparator ([[LNG-15.02]]).
- A comparator answers one question. Should `a` come strictly before `b`? A lambda such as `[](int a, int b) { return a > b; }` puts larger values first ([[LNG-15.03]]).
- The rule must give a strict weak ordering. Test a value against itself and try three values in a chain. `<=` fails the first test. A tolerance can make the ties inconsistent ([[LNG-15.04]]).
- `stable_sort` preserves the order of ties. To rank by grade, then by points, sort stably by points first and stably by grade last ([[LNG-15.05]]).
- Sorting brings equal values together. One scan can count the blocks or find the smallest gap between neighbours ([[LNG-15.06]]).

## Use this when

**You are on Ladder day 57.** Read [[LNG-15.01]] and [[LNG-15.02]], then solve task 01 (`Nearest first`) with a sort of pairs. Focus on the end iterator and on `long long` distances.

**You are on Ladder day 58.** Read [[LNG-15.03]] and [[LNG-15.04]], then solve task 02 (`Biggest number`). Focus on a comparator that compares `a + b` with `b + a`.

**You are on Ladder day 59.** Read [[LNG-15.05]] and [[LNG-15.06]], then solve tasks 03 (`Class lists`) and 04 (`Word families`). Focus on stability and on the walk through blocks.

**The answer must show original positions.** Sort pairs of (value, position): [[LNG-14.02]].

**The statement says "keep the input order for ties".** Use `stable_sort`, or finish the rule with the position: [[LNG-15.05]].

**You get Runtime error only on large tests with many equal values.** Check the comparator for `<=`: [[LNG-15.04]].

**The question is about duplicates, counts or the closest pair.** Sort first, then scan the neighbours: [[LNG-15.06]].

**Not this article:**
- How the sorting methods work inside, and recursion: [[LNG-16]].
- `set`, `map` and `priority_queue`, which keep their own order: [[LNG-17]].
- Binary search on a sorted array: [[SRC-03]].

## When you're stuck on a problem like this

Walk down these eight checks in order. Stop at the first line that exposes the bug.

1. **Are both iterators right?** The end is one past the last element: `a + n`, `v.end()` ([[LNG-15.01]]).
2. **Do positions matter after the sort?** Store them with the values ([[LNG-15.01]]).
3. **Is the order decreasing in only some keys?** Negate the key or write a comparator ([[LNG-15.02]]).
4. **Is there a** `<=` **or** `>=` **in the rule?** Make the last comparison strict ([[LNG-15.04]]).
5. **Does the rule use a tolerance for real numbers?** Sort with plain `<`, and merge close values afterwards ([[LNG-15.04]]).
6. **Must ties keep the input order?** Use `stable_sort`, or add the position as the last key ([[LNG-15.05]]).
7. **Do you compare every pair?** After sorting, only neighbours need a look ([[LNG-15.06]]).
8. **Is the last block counted?** Use two positions, `i` and `j`, and set `i = j` ([[LNG-15.06]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Increasing order | `sort(v.begin(), v.end());` |
| An array of `n` elements | `sort(a, a + n);` |
| Decreasing order | `sort(v.begin(), v.end(), greater<>());` |
| Only the first `k` elements sorted | `sort(v.begin(), v.begin() + k);` |
| Keep positions | `v.push_back({value, i});` then `sort(v.begin(), v.end());` |
| Largest first, ties by smaller position | sort `(−value, position)` |
| Custom order | `sort(v.begin(), v.end(), [](const T& a, const T& b) { … });` |
| Use outside data in the rule | `[&]` |
| Sort positions by their values | `iota(id.begin(), id.end(), 0);` then sort `id` with `[&](int i, int j) { … }` |
| Ties keep the input order | `stable_sort(…)` |
| Distinct values | `sort(…); a.erase(unique(a.begin(), a.end()), a.end());` |
| Smallest difference | `min` over `a[i] − a[i − 1]` after sorting |
| Rank of a value | `lower_bound` on the sorted distinct values |
| Sum of the `k` largest | sort decreasing, `accumulate(a.begin(), a.begin() + k, 0LL)` |

**Numbers to remember.** Sorting `10^6` numbers takes about `2.4 · 10^7` comparisons. `sort` is not stable, but short ranges (about 16 elements) can look stable. Two values at distance up to `4 · 10^9` need `long long`.

**The three most common bugs.** `<=` in a comparator. `unique` without `erase`. A multi-key sort with the keys in the wrong order.

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They practise sorting with a computed key (01), a comparator that compares joined texts (02), stability and two keys (03) and sort-then-scan (04). Plan about an hour and a half for all four.

**Run your code locally.** Open `learn/work/LNG-15/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Nearest first

Read `n` and `T` (`1 ≤ n ≤ 10^5`), then `n` integers `a₁ … aₙ`. All numbers have an absolute value of at most `2 · 10^9`. Print the positions `1 … n`, one per number, so that the number nearest to `T` comes first. The distance of `a` is `|a − T|`. Numbers at the same distance: the smaller position first. Print the positions on one line, separated by spaces.

**Sample input**

```input
4 6
10 3 7 5
```

**Sample output**

```output
3 4 2 1
```

<details class="spoiler">
<summary>Hint for 01</summary>

Make a pair `(distance, position)` for each number and sort the pairs. The distance can be as large as `4 · 10^9`, so use `long long` for the numbers and for the pair.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — One number, and it is the target

```input
1 0
0
```

```output
1
```

**Test 2** — Differences beyond the range of `int`

```input
3 2000000000
-2000000000 2000000000 0
```

```output
2 3 1
```

**Test 3** — Several numbers at equal distances

```input
5 100
90 110 100 95 105
```

```output
3 4 5 1 2
```

**Test 4** — The extremes, on both sides of the target

```input
4 1000000000
-2000000000 2000000000 1999999999 0
```

```output
3 2 4 1
```

</details>

#### 02 · Biggest number

Read `n` (`1 ≤ n ≤ 10^5`), then `n` non-negative whole numbers written as text. They have no leading zeros, and each has at most 18 digits. Join all of them, in the best order, into one number so that it is as large as possible. Print it. If every part is `0`, print `0`.

**Sample input**

```input
5
3 30 34 5 9
```

**Sample output**

```output
9534330
```

<details class="spoiler">
<summary>Hint for 02</summary>

Read the numbers as strings. Sort them with the rule "`a` goes first if `a + b` is larger than `b + a`", where `+` joins the texts. Joins of two parts have the same length, so comparing them as text works. If the first part after sorting is `"0"`, print `0`.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — Only zeros

```input
3
0 0 0
```

```output
0
```

**Test 2** — A part that begins another one

```input
4
12 121 1212 1
```

```output
1212121211
```

**Test 3** — Two parts that tie

```input
2
7 77
```

```output
777
```

**Test 4** — The longest parts

```input
3
99999999999999999 9 999999999999999998
```

```output
999999999999999999999999999999999998
```

</details>

#### 03 · Class lists

Read `n` (`1 ≤ n ≤ 10^5`), then `n` lines `name grade points`. The names are different words, and the grade and the points are whole numbers from `0` to `10^9`. Print the names, one per line. The lowest grade comes first. Inside a grade, the most points first. Students that agree in grade and points keep their order from the input.

**Sample input**

```input
5
ann 2 7
bob 1 5
cid 2 9
dee 1 7
eve 1 5
```

**Sample output**

```output
dee
bob
eve
cid
ann
```

<details class="spoiler">
<summary>Hint for 03</summary>

Use `stable_sort` with a rule on the grade and then on the points. Or sort with the position as a last key. A plain `sort` without the position may pass small tests and fail large ones.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — One student

```input
1
x 3 0
```

```output
x
```

**Test 2** — Everyone is tied

```input
3
c 1 2
b 1 2
a 1 2
```

```output
c
b
a
```

**Test 3** — Thirty students in two tied groups

```input
30
p00 1 5
p01 2 5
p02 1 5
p03 2 5
p04 1 5
p05 2 5
p06 1 5
p07 2 5
p08 1 5
p09 2 5
p10 1 5
p11 2 5
p12 1 5
p13 2 5
p14 1 5
p15 2 5
p16 1 5
p17 2 5
p18 1 5
p19 2 5
p20 1 5
p21 2 5
p22 1 5
p23 2 5
p24 1 5
p25 2 5
p26 1 5
p27 2 5
p28 1 5
p29 2 5
```

```output
p00
p02
p04
p06
p08
p10
p12
p14
p16
p18
p20
p22
p24
p26
p28
p01
p03
p05
p07
p09
p11
p13
p15
p17
p19
p21
p23
p25
p27
p29
```

**Test 4** — Same grade, different points

```input
4
w 1 1
x 1 9
y 2 9
z 1 9
```

```output
x
z
w
y
```

</details>

#### 04 · Word families

Read `n` (`1 ≤ n ≤ 10^5`), then `n` words of lower-case letters. The total length of all words is at most `10^6`. Two words belong to the same family if they have the same letters, each the same number of times. Print two numbers: how many families there are, and the size of the largest family.

**Sample input**

```input
6
listen tea silent eat enlist ate
```

**Sample output**

```output
2 3
```

<details class="spoiler">
<summary>Hint for 04</summary>

Sort the letters inside each word, so every family has one key. Sort the list of keys. Then walk through the blocks of equal keys, counting the blocks and the longest one.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — One word

```input
1
q
```

```output
1 1
```

**Test 2** — A word that occurs twice, and its reversal

```input
4
ab ba ab cd
```

```output
2 3
```

**Test 3** — Two families that are not next to each other

```input
5
abc bca xyz zyx cab
```

```output
2 3
```

**Test 4** — Two families of the same size and one lone word

```input
5
ab cd ba dc ef
```

```output
3 2
```

</details>
