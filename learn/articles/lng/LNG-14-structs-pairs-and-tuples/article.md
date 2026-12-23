## The 60-second version

Values that belong together should travel together. **Use a struct when the parts deserve names, a pair for two values in a short job, and a tuple for a few values you will unpack soon.** Pairs and tuples compare left to right. For a plain struct, you supply the order. Should a parcel come first because it is lighter, or because it arrived earlier? Both are reasonable, so the compiler needs your rule.

- A struct is your own type. Its members have names and can have default values ([[LNG-14.01]]).
- `pair` has `first` and `second`. Pair a value with its position, and the position survives a sort ([[LNG-14.02]]).
- `tuple` has as many places as you like. `auto [a, b, c] = t;` takes it apart ([[LNG-14.03]]).
- The first place that differs decides. A minus sign reverses one numeric place ([[LNG-14.04]]).
- `operator<` gives your struct an order. For each field: if different, return the answer ([[LNG-14.05]]).
- `auto operator<=>(const T&) const = default;` creates all six comparisons, member by member ([[LNG-14.06]]).

## Use this when

**You are on Ladder day 57.** Read [[LNG-14.01]] and [[LNG-14.02]], then solve task 01 (`Points on a map`). Focus on what goes into `first` and on the type of the squared distance.

**You are on Ladder day 58.** Read [[LNG-14.03]], [[LNG-14.04]] and [[LNG-14.05]], then solve tasks 02 (`Final table`) and 03 (`Fractions in a row`). Focus on ties and on comparing without division. Sorting itself is the subject of [[LNG-15]].

**You want to go one step further.** Solve task 04 (`Busiest moment`) with events as pairs or tuples. [[LNG-14.06]] is L3 material. Skim it now and return when you use structs as keys.

**The statement gives several facts per line.** One line is one object: [[LNG-14.01]].

**You must print original positions after sorting.** Sort pairs (value, position): [[LNG-14.02]].

**The statement says "if there are several, take the one with the smallest …".** Turn the wish into a tuple: [[LNG-14.04]].

**The question is "how many at the same time?".** Make events and choose the order at equal times with care: [[LNG-14.03]].

**The compiler says "no match for** `operator<`**".** Your type has no order yet: [[LNG-14.05]].

**Not this article:**
- How `sort` works, comparators as lambdas, and rules that crash it: [[LNG-15]].
- Passing structs to functions without copies: [[LNG-09.02]].
- `set`, `map` and `priority_queue`, which use these orders: [[LNG-17]].

## When you're stuck on a problem like this

Walk down these eight checks in order. Stop at the first line that exposes the bug.

1. **Do you sort one array while its partners stay behind?** Combine them into one vector first ([[LNG-14.01]]).
2. **Is the deciding value in the first place?** The order of the input is often not the order of importance ([[LNG-14.04]]).
3. **What happens with two equal values?** Write down the tie rule from the statement and test it ([[LNG-14.02]]).
4. **Should one field run the other way?** Negate it, or swap its sides. Do not reverse the whole sort ([[LNG-14.04]]).
5. **Does your comparison contain a plain "or"?** The second field counts only when the first ones are equal ([[LNG-14.05]]).
6. **Does comparing an object with itself give false?** If not, you wrote `<=` ([[LNG-14.05]]).
7. **Is there a missing** `&` **in a range loop?** Then you read into copies ([[LNG-14.01]]).
8. **Does a** `set` **hold fewer elements than you expect?** Two different objects compare as equivalent ([[LNG-14.05]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| A record with defaults | `struct P { int id = 0; string name; };` |
| Read a list of records | `for (P& p : v) cin >> p.id >> p.name;` |
| Keep positions through a sort | `v.push_back({a[i], i});` then `sort` |
| Give names to the parts | `auto [value, pos] = v[0];` |
| Change the parts in place | `for (auto& [x, y] : v)` |
| Return two results | `return {lo, hi};` from a `pair<int, int>` function |
| Smallest A, then smallest B | `best = min(best, {a, b});` |
| Largest A, then first position | `best = max(best, {a, -i});` |
| Most points, then name | the key `(-points, name)` |
| Order for a struct | `bool operator<(const P& o) const` |
| Compare several fields | `tie(x, y) < tie(o.x, o.y)` |
| One field in decreasing order | `tie(o.points, name) < tie(points, o.name)` |
| Compare fractions, positive denominators | `a * d < c * b` in `long long` |
| All six comparisons | `auto operator<=>(const P&) const = default;` |
| The same road in both directions | `{min(u, v), max(u, v)}` |

**Numbers to remember.** A `pair<int, int>` takes 8 bytes, a `pair<int, long long>` takes 16. Two numbers up to `10^9` have a product up to `10^18`, which fits into `long long`.

**The three most common bugs.** Pairs built as (position, value). A range loop without `&` while reading. `<=` in the last line of a comparison.

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They practise pairs in a `set` with a tie rule (01), an order with three fields (02), comparing fractions exactly (03) and sorted events (04). Plan about an hour and a half for all four.

**Run your code locally.** Open `learn/work/LNG-14/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Points on a map

Read `n` (`1 ≤ n ≤ 10^5`), then `n` points `x y` with coordinates between `−10^9` and `10^9`. Print three numbers on one line: how many different points there are, then `x` and `y` of the point that is farthest from `(0, 0)`. If several points are equally far away, take the one with the smallest `x`, and among those the smallest `y`.

**Sample input**

```input
5
1 2
-3 4
1 2
4 -3
0 0
```

**Sample output**

```output
4 -3 4
```

<details class="spoiler">
<summary>Hint for 01</summary>

A `set<pair<long long, long long>>` counts the different points. Its elements come out by `x`, then by `y`. So walk through the set and replace the best point only if the new one is strictly farther. Compare `x*x + y*y`, without a square root.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A single point at the origin

```input
1
0 0
```

```output
1 0 0
```

**Test 2** — Squares far beyond the range of `int`

```input
3
1000000000 999999999
-1000000000 1000000000
1 1
```

```output
3 -1000000000 1000000000
```

**Test 3** — Four points at the same distance

```input
4
0 5
5 0
-5 0
0 -5
```

```output
4 -5 0
```

**Test 4** — A square that becomes `0` in 32 bits

```input
3
65536 0
1 1
0 3
```

```output
3 65536 0
```

</details>

#### 02 · Final table

Read `n` (`1 ≤ n ≤ 10^5`), then `n` lines `name solved penalty`. The names are different and consist of lower-case letters. Print the final table, one line per player: the place and the name. More solved problems are better. With equal solved, less penalty is better. Players who agree in both share a place and are listed in alphabetical order. The next place skips as many numbers as players shared the one before, for example `1 1 3`.

**Sample input**

```input
4
mia 3 50
ben 4 90
ada 3 50
zoe 3 40
```

**Sample output**

```output
1 ben
2 zoe
3 ada
3 mia
```

<details class="spoiler">
<summary>Hint for 02</summary>

Sort with solved decreasing, then penalty, then name. Walk through the list. If a player has the same solved and the same penalty as the one before, the place stays. Otherwise it is the position in the list, counted from `1`.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — One player

```input
1
solo 0 0
```

```output
1 solo
```

**Test 2** — Three players share the first place

```input
4
d 2 10
c 2 10
b 2 10
a 1 5
```

```output
1 b
1 c
1 d
4 a
```

**Test 3** — Solved counts before penalty

```input
3
kim 5 100
lee 5 99
ann 6 500
```

```output
1 ann
2 lee
3 kim
```

**Test 4** — Two groups, and a name that is the beginning of another

```input
5
bo 1 7
bob 1 7
al 1 7
cy 0 0
di 0 0
```

```output
1 al
1 bo
1 bob
4 cy
4 di
```

</details>

#### 03 · Fractions in a row

Read `n` (`1 ≤ n ≤ 10^5`), then `n` fractions as pairs `a b`, with `|a|` and `|b|` at most `10^9` and `b ≠ 0`. The denominator may be negative. Print the fractions from the smallest to the largest on one line, reduced and with a positive denominator, in the form `num/den`. Print fractions of equal value only once.

**Sample input**

```input
4
1 2
-1 3
2 4
1 3
```

**Sample output**

```output
-1/3 1/3 1/2
```

<details class="spoiler">
<summary>Hint for 03</summary>

First bring every fraction into standard form: move the sign to the numerator and divide both parts by their gcd. Then equal values are equal pairs. Sort by cross-multiplication and remove neighbours that are equal.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — Negative denominators

```input
2
1 -2
-1 -2
```

```output
-1/2 1/2
```

**Test 2** — Two fractions that a `double` cannot tell apart

```input
2
999999999 1000000000
999999998 999999999
```

```output
999999998/999999999 999999999/1000000000
```

**Test 3** — Zero in two forms

```input
3
0 5
0 -7
-4 2
```

```output
-2/1 0/1
```

**Test 4** — The largest numbers

```input
3
1000000000 1
-1000000000 1
1000000000 -999999999
```

```output
-1000000000/1 -1000000000/999999999 1000000000/1
```

</details>

#### 04 · Busiest moment

Read `n` (`1 ≤ n ≤ 2 · 10^5`), then `n` visits `enter leave` with `0 ≤ enter < leave ≤ 10^9`. A visitor is inside from the time `enter` up to, but not including, the time `leave`. Print the largest number of visitors inside at the same time, and the first moment at which that number is reached.

**Sample input**

```input
3
1 5
5 9
4 6
```

**Sample output**

```output
2 4
```

<details class="spoiler">
<summary>Hint for 04</summary>

Turn each visit into the events `(enter, +1)` and `(leave, −1)`, and sort them. At equal times the departures come first by themselves. Remember the time whenever the count becomes strictly larger than the best so far.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — One leaves as the other arrives

```input
2
1 5
5 9
```

```output
1 1
```

**Test 2** — Input that is not sorted

```input
3
7 9
1 3
2 4
```

```output
2 2
```

**Test 3** — One very long visit

```input
1
0 1000000000
```

```output
1 0
```

**Test 4** — Several arrivals at the same time

```input
4
3 8
3 4
3 8
4 8
```

```output
3 3
```

</details>
