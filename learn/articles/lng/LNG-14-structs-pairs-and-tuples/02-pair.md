---
id: LNG-14.02
title: "pair"
level: L1
hard: false
prereqs: [LNG-14.01]
cues: ["pair", "first", "second", "make_pair", "pair<int,int>", "vector of pairs", "value and index", "structured bindings", "keep original positions", "coordinates as key"]
---

### Where was it before I sorted?

A classic question: "Here are the sizes of `n` files. Print their positions in the list, from the smallest file to the largest." Sorting the sizes is one line. But after the sort, the positions are lost. The `10` that now stands in front could have come from anywhere.

The cure is to write the position next to each size *before* sorting. Then the two travel together. A struct with two members would do, but two values are so common that C++ has a ready-made type for them: `pair`.

A pair needs no definition, it knows how to compare itself, and it works as a key in a `set` or `map`. For quick jobs it is hard to beat.

> [!picture]
> **Everyday picture: a coat-check ticket in two halves.** At the cloakroom desk, a small ticket is fixed to each coat. It has a left half and a right half. The desk decides what goes where: perhaps the colour on the left and the hook number on the right. The halves stay joined. But nothing on the ticket says what they mean. You have to remember it.
>
> | At the desk | In C++ |
> |---|---|
> | The ticket | `pair<string, int> t;` |
> | The left half | `t.first` |
> | The right half | `t.second` |
> | Filling in a ticket | `t = {"red", 17};` |
> | The halves stay joined when coats are rearranged | Sorting a `vector<pair<…>>` |
> | No printed headings | The names `first` and `second` say nothing about the meaning |
> | Reading both halves aloud | `auto [colour, hook] = t;` |

![Values 30, 10, 20, 10 paired with their positions, then sorted: the second half shows where each value came from](img/pair.svg)

### The idea in plain words

`pair<A, B>` is a struct with two members. The first is called `first` and has type `A`. The second is called `second` and has type `B`. The types may differ.

Everything from the last section applies: copying copies both, and a vector of pairs keeps each pair complete. In addition, the library has already defined what `<` and `==` mean for pairs. The first halves are compared, and the second halves only if the first halves are equal.

### The precise version

`pair` lives in the header `<utility>`, and many other headers bring it along. The usual ways to make one:

| You write | Meaning |
|---|---|
| `pair<int, int> p;` | both halves are zero |
| `pair<int, int> p{3, 7};` | `first` is `3`, `second` is `7` |
| `p = {4, 1};` | replace both halves |
| `auto p = make_pair(3, 7);` | the types are worked out from the values |
| `v.push_back({3, 7});` | add a pair to a `vector<pair<int, int>>` |
| `v.emplace_back(3, 7);` | the same, without the inner braces |

The default constructor of `pair<int, int>` value-initialises both members to zero. A local aggregate such as `struct Point { int x, y; };` behaves differently with `Point p;`. Use `Point p{};` to initialise both coordinates to zero.

A function that has two results can return them as a pair:

{{code: LNG-14/snippets.cpp region=pair-basics}}

The caller can write `auto [lo, hi] = minMax(a);`. This form is called a **structured binding**. It splits the pair into two new variables with names that you choose. Good names at this point repair the main weakness of pairs.

### Example 1: positions by size

Back to the opening problem. Build pairs of value and position, sort them, and read off the positions.

{{code: LNG-14/snippets.cpp region=pair-sort-index}}

For the input `30 10 20 10` (positions counted from `0`):

{{trace: LNG-14/positions.trace.md}}

The positions, in order of size, are `1, 3, 2, 0`. Look at the two tens. They have equal `first` parts, so their `second` parts decide, and the smaller position comes first. That is usually what a statement asks for: "if there are ties, print the smaller index first". You get it for free because the position is in the second half.

Which value goes first matters. The sort looks at `first` before anything else. With the position in front, the sort would put everything back in input order.

### Example 2: places on a grid

A robot starts at `(0, 0)` and makes `n` moves. How many different cells does it visit? Each cell is described by two numbers, a row and a column. Put them in a pair, and a `set` can store it:

{{code: LNG-14/snippets.cpp region=pair-key}}

A `set` keeps its elements in order, so it needs `<`. Pairs have it. The same is true for `map<pair<int, int>, int>`, which can count visits per cell. No encoding is needed.

For the moves right, down, left, up, the robot walks round a square. It visits `4` different cells, because the last move leads back to the start.

`unordered_set` and `unordered_map` are different. They need a **hash function**, and the library has none for pairs. The error message is long and does not mention the word "hash" in a helpful place. Use `set` or `map`, or turn the pair into one number: `(long long)r * cols + c`.

### Example 3: the same road written twice

A list of roads contains `5 2` and, further down, `2 5`. Both mean the road between the towns 2 and 5. As pairs they are different, because `first` and `second` do not match. How many different roads are there?

Choose one standard way to write each road: the smaller number first. Then equal roads become equal pairs, and a `set` removes the repetitions.

{{code: LNG-14/snippets.cpp region=edge-key}}

The roads `5 2`, `2 5` and `2 3` give two different pairs, `(2, 5)` and `(2, 3)`. This idea is worth remembering beyond pairs: **if several forms mean the same thing, convert them all to one form before you compare.** It works for roads, for reduced fractions and for words with the letters sorted.

### Lists of neighbours

In graph problems, each place has a list of neighbours with distances. The usual type is `vector<vector<pair<int, int>>> adj(n);`. There `adj[u]` is a list of pairs `{v, w}`: the neighbour and the length of the road. A loop reads them by name:

```text
for (auto [v, w] : adj[u]) ...
```

Decide once which half is which, and write a comment next to the declaration. Swapping the halves compiles without a warning, since both are `int`. It is one of the most common bugs in shortest-path programs.

> [!why]
> **Why sorting pairs (value, position) always lists equal values by position.** Sorted order means that for neighbours `p` and `q` in the result, `q < p` is false. Take two pairs with the same value `x` and positions `i < j`. Their `first` parts are equal, so the comparison goes on to the `second` parts. There `i < j` holds, so `(x, i) < (x, j)`. In the sorted list `(x, i)` must stand before `(x, j)`. No two pairs are completely equal, because positions are different. So the order is fixed completely, and every correct sorting method gives the same result.

### A pair as "answer and reason"

A search often needs two results: was something found, and where? A `pair<bool, int>` carries both. The library does the same. Calling `insert` on a `set` returns a pair, whose `second` half is `true` if the element was new. So `if (s.insert(x).second)` means "if `x` was not there before". Without it, you would look the value up and then insert it, and walk through the set twice.

### Pair or struct?

| Situation | Better choice |
|---|---|
| Two values, used within a few lines | `pair` |
| Value with its position, for one sort | `pair` |
| Cell coordinates as a key in `set` or `map` | `pair` |
| Values used all over the program | `struct`, for the names |
| Three or more values | `struct`, or a tuple ([[LNG-14.03]]) |
| An order other than "first, then second" | `struct` with its own `operator<`, or a comparator |

A test for yourself: can you say what `p.second` means, without looking at the declaration? If not, write a struct. Expressions such as `a[i].second.first` are a sign that the moment has passed.

### Printing pairs

There is no built-in output for pairs, so `cout << p` does not compile. Print the halves: `cout << p.first << " " << p.second << "\n";`. While debugging, a small helper is handy, but remove its calls before you submit. A forgotten debugging line gives Wrong answer, even if the algorithm is right.

Reading works in the same way, half by half: `for (auto& [x, y] : points) cin >> x >> y;`. The `&` makes the names refer to the stored pair.

### Nested pairs

A pair may contain pairs: `pair<int, pair<int, int>>` holds three numbers. You will see it in older programs, for example for edges as `{weight, {u, v}}`. Comparing works from the outside in. Reading works with `auto [w, uv] = e;` and then `auto [u, v] = uv;`. A structured binding cannot open both levels at once. In new code a tuple or a struct is easier to read.

### Example problem: earliest place to sit

A cinema has `n` free seats. Seat `i` has a distance `d` to the screen and a number `s`. You want the seat whose distance to the screen is closest to `K`. If several are equally close, take the one with the lowest seat number.

The quantity to minimise is `|d − K|`. The tie-breaker is `s`. So each seat becomes the pair `(|d − K|, s)`, and the answer is the smallest pair:

```text
pair<int, int> best{INT_MAX, 0};
for each seat (d, s): best = min(best, {abs(d - K), s});
```

The answer is `best.second`. There is no sort and no `if` with three conditions. Whenever a statement says "smallest A, and among those the smallest B", the pair `(A, B)` with `min` does it in one line.

With `K = 10` and the seats `(7, 4)`, `(13, 2)`, `(15, 1)`, the pairs are `(3, 4)`, `(3, 2)` and `(5, 1)`. The smallest is `(3, 2)`, so the answer is seat `2`.

What if the *largest* B is wanted among ties? Store `−B` and turn the sign back at the end. [[LNG-14.04]] shows this trick in full.

### What it costs

A `pair<int, int>` takes 8 bytes, as much as its two parts. A `pair<int, long long>` takes 16, because of padding. Comparing two pairs takes at most three simple comparisons. Sorting a million pairs of `int` takes a small fraction of a second.

With strings inside, copying is the cost to watch. Use `const auto& [name, points]` in loops, so that no string is copied.

### Where the picture breaks

A ticket has a left and a right half, and both are equally important. For the order of pairs they are not. `first` decides nearly always, and `second` only breaks ties.

A real ticket can be torn, with one half for the customer. A pair cannot be taken apart. You can only copy its parts.

### Common mistakes

> [!watch]
> **The halves the wrong way round.** Symptom: sorting has no visible effect, or sorts by the wrong thing. Cause: the position was put in `first`. Fix: the value that decides goes into `first`.

> [!watch]
> **Missing inner braces.** Symptom: `v.push_back(3, 7)` does not compile. Cause: `push_back` takes one element. Fix: `v.push_back({3, 7})` or `v.emplace_back(3, 7)`.

> [!watch]
> **Brackets after** `first`. Symptom: `p.first()` gives "expression cannot be used as a function". Cause: `first` is a member, not a function. Fix: `p.first`.

> [!watch]
> **A pair in an** `unordered_map`. Symptom: a page of errors, often with "use of deleted function". Cause: there is no hash for pairs. Fix: use `map`, or encode the pair as one `long long`.

> [!watch]
> **Changing a copy.** Symptom: `for (auto [x, y] : v) x = 0;` leaves `v` as it was. Cause: the names belong to a copy of the pair. Fix: `for (auto& [x, y] : v)`.

> [!watch]
> **Types from** `make_pair` **that are too small.** Symptom: an overflow although the vector holds `long long`. Cause: `make_pair(a * b, i)` with `int` values computes in `int`. Fix: convert before multiplying, `(long long)a * b`.

> [!watch] **Asking for a pair with only one half.** Symptom: `lower_bound(v.begin(), v.end(), make_pair(5, 0))` skips entries such as `(5, −3)`. Cause: the second half takes part in the comparison, and `−3` is smaller than `0`. Fix: to find the first entry with the first half `5`, use the smallest possible second value, for example `INT_MIN`.


### Check yourself

1. **Q1:** Sort these pairs: `(2, 5)`, `(1, 9)`, `(2, 3)`, `(1, 0)`.

<details class="answer">
<summary>Show answer</summary>

`(1, 0)`, `(1, 9)`, `(2, 3)`, `(2, 5)`. The first halves decide, then the second halves.

</details>

2. **Q2:** You want file positions from the largest file to the smallest, with ties by smaller position. Which pair do you sort in increasing order?

<details class="answer">
<summary>Show answer</summary>

`(−size, position)`. The minus sign reverses the order of the sizes only. Sorting `(size, position)` in reverse would also reverse the positions.

</details>

3. **Q3:** What is the value of `pair<int, int> p;` inside a function?

<details class="answer">
<summary>Show answer</summary>

The pair contains `(0, 0)`. The default constructor value-initialises each member, which gives zero for `int`. In contrast, the ordinary local declaration `int x;` leaves `x` uninitialised. Write `int x{};` when you want zero.

</details>

4. **Q4:** Is `pair{3, 4} == pair{4, 3}` true?

<details class="answer">
<summary>Show answer</summary>

No. Both halves must match in their places. If the order should not matter, store the smaller number first every time.

</details>

5. **Q5:** A `set<pair<int, int>>` holds `(5, 2)`, `(5, 1)` and `(4, 9)`. What does `*s.begin()` give?

<details class="answer">
<summary>Show answer</summary>

`(4, 9)`, the smallest pair. The `4` beats both fives, whatever the second halves are.

</details>

6. **Q6:** `v` holds the sorted pairs `(1, 7)`, `(3, 2)`, `(3, 9)`, `(6, 0)`. To which pair does `lower_bound` with `(3, 5)` point?

<details class="answer">
<summary>Answer</summary>

To `(3, 9)`. It is the first pair that is not smaller than `(3, 5)`: the first halves are equal, and `9 ≥ 5`. `(3, 2)` is smaller, because `2 < 5`.

</details>

### Variants and extensions

- **Intervals.** A pair `{left, right}` sorts by the left end. Many interval problems begin with exactly that sort.
- **Short names.** Some people write `using pii = pair<int, int>;`. One such line is fine. A whole list of them makes a program hard to read ([[LNG-02.06]]).
- **Minimum with position.** `min_element` on a vector returns an iterator, and subtracting `begin()` gives the position of the first minimum. That replaces a pair for a single search.

### What to practise next

- **Drill 1:** read `n` numbers and print the positions of the three largest, with ties by smaller position.
- **Drill 2:** count how often each cell of a grid is visited by a walk, with `map<pair<int, int>, int>`.
- **Drill 3:** solve practice problem 01, "Points on a map".

### Quick recap

- `pair<A, B>` bundles two values, named `first` and `second`.
- Pairs compare by `first`, then by `second`.
- Put each value with its position before sorting, and the positions survive.
- Pairs work as keys in `set` and `map`, but not in the unordered versions.
- Use structured bindings for good names. With more than two values, or for long-lived data, write a struct.
