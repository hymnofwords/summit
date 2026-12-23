## The 60-second version

**What question do you need to answer next?** Use `set` or `map` for a neighbouring key, `multiset` when copies matter and `priority_queue` for repeated access to the top item. If the data stays fixed, a sorted vector and `lower_bound` may be enough.

- `s.lower_bound(x)` is the first element at least `x`, and `s.upper_bound(x)` the first above `x`. Both return `end()` when nothing qualifies. The floor of `x` is the element before `upper_bound(x)`, after a check against `begin()`. Use the member function, never `lower_bound(s.begin(), s.end(), x)` ([[LNG-18.01]]).
- `s.erase(x)` removes all `k` copies of `x` from a multiset. To remove one, find it and check against `end()` before erasing that iterator. Counting or erasing by value costs `O(log n + k)` ([[LNG-18.02]]).
- Ordered keys need a **strict weak ordering**. Comparing fields from left to right is one way to get it. `m[k]` inserts a missing key. Use `find` for a lookup, or `at` if a missing key should throw ([[LNG-18.03]]).
- `prev(begin())` and `*end()` are both undefined. Check the end before you step to it. `next(it, k)` and `distance` cost one step per element on a set ([[LNG-18.04]]).
- A `priority_queue` gives the largest item first by default. With `greater<>` it gives the smallest. To change a priority, push a fresh entry and skip outdated ones when they reach the top ([[LNG-18.05]]).
- Integer hashing and bucket selection depend on the library. Collisions can make lookups slow. Use `reserve` to reduce rehashing, or sort the keys if you have them all in advance ([[LNG-18.06]]).
- Coordinate compression: copy, `sort`, `erase(unique(...))`, then rank with `lower_bound`. It keeps the order and drops the sizes. Compress several arrays together if you compare across them ([[LNG-18.07]]).
- `pb_ds` adds `find_by_order(k)` and `order_of_key(x)` to a set, each in `O(log n)`. It is GCC only. Use a pair with a serial number for duplicates ([[LNG-18.08]]).
- `emplace_back(a, b)` constructs an element in place. `try_emplace` constructs the mapped value only for a new key. `insert_or_assign` also replaces an existing value ([[LNG-18.09]]).

## Use this when

**You are on Ladder day 197.** Read [[LNG-18.01]] and [[LNG-18.02]]. Then do the `lower_bound` drills and run the `bounds` table once. Task 01 (`Next free seat`) fits this day.

**You are on Ladder day 198.** Read [[LNG-18.03]] and [[LNG-18.04]]. Write a struct key with `operator<=>` and run the `prev-begin` program in a checking build.

**You are on Ladder day 199.** Read [[LNG-18.05]], then solve task 02 (`Halving the pile`). Focus on the max-heap and on `long long`.

**You are on Ladder day 200.** Read [[LNG-18.06]]. Run `hash-attack` and compare the three numbers.

**You are on Ladder day 201.** Read [[LNG-18.07]], then solve task 03 (`Earlier and smaller`) with the order-statistics tree of [[LNG-18.08]] or with compression and a counting structure.

**You are on Ladder day 204, the notes day.** Read [[LNG-18.09]], solve task 04 (`Busiest cell`), and write your own one-page STL notes from the cheat card below.

**You need the neighbours of a value in changing data.** Use a `set` with `lower_bound` and `prev`, and check both ends: [[LNG-18.01]] and [[LNG-18.04]].

**You must remove one copy of a number.** Use `multiset` with `erase(find(x))`: [[LNG-18.02]].

**The numbers are huge but there are few of them.** Compress them: [[LNG-18.07]].

**You need the k-th smallest or the rank in changing data.** Use pb_ds ([[LNG-18.08]]) or a Fenwick tree over compressed values ([[DS-07]]).

**A hash table gets time limit exceeded on a judge with hacks.** Use a random-start hash, `reserve`, or sort ([[LNG-18.06]]).

**Not this article:**
- The first tour of the containers and their costs: [[LNG-17]].
- Sorting with comparators and `stable_sort`: [[LNG-15]].
- How heaps and balanced trees work inside: [[DS-04]].
- Range queries on changing data: [[DS-07]] and [[DS-08]].

## When you're stuck on a problem like this

Walk down these eight checks in order. Stop at the first line that exposes the bug.

1. **Can an iterator be** `end()` **where you read it, or** `begin()` **where you step back?** Add the test ([[LNG-18.01]], [[LNG-18.04]]).
2. **Is a free** `lower_bound` **or** `distance` **called on a** `set`**?** Use the member, or switch to a sorted vector ([[LNG-18.01]], [[LNG-18.04]]).
3. **Does** `erase(x)` **run on a** `multiset` **where you meant one copy?** Erase `find(x)` ([[LNG-18.02]]).
4. **Does a key type compare every field with** `<` **and not with** `||`**?** Use `tie` or `<=>` ([[LNG-18.03]]).
5. **Does a lookup use** `m[key]`**?** It adds the key. Use `find` ([[LNG-18.03]]).
6. **Is the comparator** `<=` **or** `>=` **anywhere?** Change it to a strict one ([[LNG-18.05]]).
7. **Does the program use** `unordered_map` **with integer keys on a judge with hacks?** Add a random-start hash, or sort ([[LNG-18.06]]).
8. **Is a value used as an array index when it can reach** `10^9`**?** Compress it ([[LNG-18.07]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Smallest element at least `x` | `auto it = s.lower_bound(x); if (it != s.end()) ...` |
| Smallest element above `x` | `s.upper_bound(x)` |
| Largest element at most `x` | `auto it = s.upper_bound(x); if (it != s.begin()) *prev(it)` |
| Largest element below `x` | `auto it = s.lower_bound(x); if (it != s.begin()) *prev(it)` |
| Remove one copy from a multiset | `m.erase(m.find(x));` |
| Remove every copy | `m.erase(x);` |
| Struct key, C++20 | `auto operator<=>(const T&) const = default;` |
| Look without adding | `m.find(k)`, `m.count(k)` or `m.at(k)` |
| Insert only if new | `auto [it, fresh] = m.try_emplace(k, v);` |
| Overwrite | `m.insert_or_assign(k, v);` |
| Min-heap | `priority_queue<T, vector<T>, greater<T>> pq;` |
| Hash with a random start | `unordered_map<long long, int, SplitMix64> m;` |
| Make room first | `m.reserve(n); m.max_load_factor(0.5);` |
| Distinct sorted values | `sort(v.begin(), v.end()); v.erase(unique(v.begin(), v.end()), v.end());` |
| Rank of `x` among them | `lower_bound(v.begin(), v.end(), x) - v.begin()` |
| `k`-th smallest and rank in a changing set | `*s.find_by_order(k)` and `s.order_of_key(x)` with pb_ds |
| Add an element built from arguments | `v.emplace_back(a, b);` (no braces) |

**Numbers to remember.** A `set` of `n` numbers needs about `18` comparisons per query at `n = 2·10^5`. A `priority_queue` is about five times faster than a `multiset` when you need only the front. A plain array is almost a hundred times faster than a `map` for counting. In the attack run, `20,000` hostile keys cost `347 million` comparisons with the plain hash and `44 thousand` with a mixed one.

**The three most common bugs.** `*end()` or `prev(begin())`. `erase(value)` on a multiset when you meant one copy. A comparator with `<=`.

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They practise a `set` that gives away seats with `lower_bound` and `erase` (01), a max-heap with `long long` totals (02), the rank of a number among earlier ones with pb_ds or compression (03), and a map with pair keys and a tie rule (04). Plan about an hour and a half for all four.

**Run your code locally.** Open `learn/work/LNG-18/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Next free seat

Read `n` and `q` (`1 ≤ n, q ≤ 2·10^5`), then `q` requests `x`, each between `1` and `n + 1`. Seats `1` to `n` are free at the start. For each request, give the person the smallest free seat numbered at least `x`, and print its number. Print `-1` if there is no such seat. A seat that has been given away is not free again.

**Sample input**

```input
5 4
2
2
2
5
```

**Sample output**

```output
2
3
4
5
```

<details class="spoiler">
<summary>Hint for 01</summary>

Keep the free seats in a `set<int>`. `s.lower_bound(x)` is the smallest free seat at least `x`. If it equals `s.end()`, print `-1`. Otherwise print it and `erase` the iterator. Use the member `lower_bound`, not the free function.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — One seat, asked for three times

```input
1 3
1
1
1
```

```output
1
-1
-1
```

**Test 2** — Requests above the last seat, then from the bottom

```input
6 6
7
6
6
1
1
1
```

```output
-1
6
-1
1
2
3
```

**Test 3** — A repeated request runs past the last seat

```input
4 5
3
1
3
3
1
```

```output
3
1
4
-1
2
```

**Test 4** — One request repeated pushes upward, another sits far away

```input
10 4
4
9
4
4
```

```output
4
9
5
6
```

</details>

#### 02 · Halving the pile

Read `n` and `k` (`1 ≤ n ≤ 10^5`, `0 ≤ k ≤ 10^5`), then `n` numbers between `1` and `10^9`. Do `k` steps. In each step, take a largest number and replace it by half of itself, rounded down. After the `k` steps, print the sum of all `n` numbers.

**Sample input**

```input
3 2
10 4 7
```

**Sample output**

```output
12
```

<details class="spoiler">
<summary>Hint for 02</summary>

A `priority_queue<long long>` is a max-heap, which is what you need. Pop the top, push its half. Keep a running sum, and subtract what each step removes: `top - top / 2`. The sum reaches about `10^14`, so use `long long`.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — No steps at all

```input
1 0
9
```

```output
9
```

**Test 2** — One number halved five times

```input
1 5
1000000000
```

```output
31250000
```

**Test 3** — Numbers equal to `1`, which become `0`

```input
4 3
1 1 1 1
```

```output
1
```

**Test 4** — Five numbers of the largest size, with a sum beyond `int`

```input
5 2
1000000000 1000000000 1000000000 1000000000 1000000000
```

```output
4000000000
```

</details>

#### 03 · Earlier and smaller

Read `n` (`1 ≤ n ≤ 10^5`), then `n` numbers between `1` and `10^9`. For every position, print how many **earlier** numbers are **strictly smaller** than the number at that position. Print the `n` answers on one line, separated by spaces.

**Sample input**

```input
6
5 2 5 7 1 5
```

**Sample output**

```output
0 0 1 3 0 2
```

<details class="spoiler">
<summary>Hint for 03</summary>

Walk from left to right. Before you add a number, ask the structure how many numbers it already holds that are smaller. With pb_ds, keep a tree of pairs `(value, position)` so that equal values stay distinct, and use `order_of_key({x, -1})`. Without pb_ds, compress the values and count with a Fenwick tree ([[DS-07]]).

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — One number

```input
1
42
```

```output
0
```

**Test 2** — All numbers equal

```input
5
3 3 3 3 3
```

```output
0 0 0 0 0
```

**Test 3** — A decreasing run

```input
5
5 4 3 2 1
```

```output
0 0 0 0 0
```

**Test 4** — An increasing run

```input
5
1 2 3 4 5
```

```output
0 1 2 3 4
```

</details>

#### 04 · Busiest cell

Read `n` (`1 ≤ n ≤ 2·10^5`), then a string of `n` moves, each one of `U`, `D`, `L`, `R`. A robot starts on the cell `(0, 0)`. `U` adds `1` to `y`, `D` subtracts `1` from `y`, `R` adds `1` to `x` and `L` subtracts `1` from `x`. Print four numbers: how many different cells it stood on (the start cell included), then the cell it stood on most often as `x y`, then how many times it stood there. If several cells tie, take the one with the smaller `x`, and among those the smaller `y`.

**Sample input**

```input
8
RRULLDRR
```

**Sample output**

```output
6 0 0 2
```

<details class="spoiler">
<summary>Hint for 04</summary>

Use `map<pair<int, int>, int>` and count the start cell too. A `map` walks its keys in increasing order, so if you update the best cell only when a count is **strictly** larger, the first cell to reach the maximum is the smallest one.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — One move

```input
1
U
```

```output
2 0 0 1
```

**Test 2** — Up and down again, so the start cell is visited most

```input
4
UDUD
```

```output
2 0 0 3
```

**Test 3** — Right and left again and again, so the start cell wins

```input
6
RLRLRL
```

```output
2 0 0 4
```

**Test 4** — A straight line, every cell once, so the start cell wins the tie

```input
5
UUUUU
```

```output
6 0 0 1
```

</details>
