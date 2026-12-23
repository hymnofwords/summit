---
id: LNG-17.07
title: "Iterators"
level: L1
hard: false
prereqs: [LNG-17.06, LNG-10.07]
cues: ["iterator", "begin", "end", "rbegin", "rend", "half-open range", "next", "prev", "advance", "distance", "random access", "bidirectional", "invalidation", "erase returns iterator", "reverse iterator", "base"]
---

### Pointing at a place without knowing the container

In [[LNG-10.07]] you met the iterator as a finger on a list. You saw `begin()`, `end()`, and a simple loop. In this section we use iterators as what they are in the toolbox: the **common language** of all containers and algorithms. `sort` does not know about vectors. It knows two places. `find` does not know about sets. It knows how to move from one place to the next. Because of iterators, one `count` serves `vector`, `string`, `set` and `deque`.

This is also where a rule of the toolbox becomes visible: *not every container can move its finger in every way*. A vector can jump `1000` places ahead in one step. A set can only go to the next element, one by one. You have already met the consequence: the general `lower_bound` is fast on a vector and slow on a set ([[LNG-17.04]]). And there is one more rule that crashes programs: when a container changes, some fingers are no longer valid.

> [!picture]
> **Everyday picture: two kinds of streets.** On a **numbered street** every house number is printed on the door, and the houses are evenly spaced. To go to number 57 from number 3, you can walk straight there, because you know the distance. On a **winding lane** the houses are linked by a path. You can only walk from one house to its neighbour, and the way to the 57th house is 56 steps. A finger on either street says "I am at this house". But what you may ask your finger to do depends on the street.
>
> | On the street | In C++ |
> |---|---|
> | Your place | an iterator `it` |
> | The house you stand at | `*it` |
> | Walk to the next house | `++it` or `next(it)` |
> | Walk to the previous house | `--it` or `prev(it)` |
> | Jump 57 houses ahead (numbered street only) | `it + 57`, for `vector`, `string`, `deque` |
> | Walk 57 houses (a lane) | `advance(it, 57)`, 57 steps, for `set`, `map` |
> | The empty lot after the last house | `end()` |
> | Walking the street from the far end | `rbegin()`, `rend()` |
> | A house is demolished: fingers on it are lost | invalidation |

![begin points at the first element, end at the place after the last; rbegin starts from the back](img/range.svg)

### The idea in plain words

An iterator is a small object that stands for a **position** in a container. You can:

- read the element at the position: `*it`;
- move to the next position: `++it`;
- compare two positions: `it == other`, `it != other`.

Some iterators can do more. The kinds, from weak to strong:

| Kind | Moves | Containers |
|---|---|---|
| forward | `++` | `unordered_set`, `unordered_map`, `forward_list` |
| bidirectional | `++`, `--` | `set`, `map`, `multiset`, `list` |
| random access | `++`, `--`, `+ k`, `- k`, `it2 - it1`, `<` | `vector`, `string`, `deque`, arrays |

Every container gives a range with two iterators: `begin()` points at the first element, and `end()` points **one place after the last**. The range is *half-open*: it contains `begin`, and it stops before `end`. It is written `[begin, end)`.

The one-past-the-end place is not an element. Never read it. It is the marker "the walk is over". For an empty container, `begin() == end()`.

### The precise version

A tour of the everyday functions:

{{code: LNG-17/snippets.cpp region=iter-misc}}

- `find(v.begin(), v.end(), 30)` returns the iterator to the first element equal to `30`. The expression `it - v.begin()` is the **index** of that element, `2`. This subtraction works only for random access iterators.
- `distance(v.begin(), it)` also gives `2`. It works for all kinds, but it takes `O(n)` steps on a set.
- `next(it)` and `prev(it)` return the neighbours, without changing `it`. `advance(it, k)` moves `it` itself by `k` steps, where `k` may be negative if the iterator is bidirectional.
- `find(v.rbegin(), v.rend(), 20)` searches from the back. A **reverse iterator** walks backwards, and `++` moves it to the left. `r.base()` turns it into a plain iterator that points one place to the *right* of the element: that off-by-one is the trap of `base()`. In the example, the element `20` is at index `1`, and `r.base() - v.begin()` is `2`.
- `*next(s.begin(), 2)` is the third element of the set. It takes `2` steps.

Every container with iterators supports the loop

```text
for (auto it = c.begin(); it != c.end(); ++it) { … *it … }
```

Always compare with `!=`, not `<`. A set iterator has no `<`.

### Example 1: erasing while walking

You want to remove all even numbers from a set. This is the loop that looks right and is wrong:

```text
for (auto it = s.begin(); it != s.end(); ++it)
    if (*it % 2 == 0) s.erase(it);               // wrong: `it` is dead after the erase
```

After `s.erase(it)`, the element is gone, and `it` points to nothing valid. The `++it` in the loop header then has undefined behaviour. The correct form uses the fact that `erase` **returns an iterator to the next element**:

{{code: LNG-17/snippets.cpp region=iter-erase}}

When the element is erased, `it` receives the next position, and the loop must **not** move it again. When it is not erased, the `else` branch moves on. This is the most common reason for a loop without the increment in the header.

Test it by hand on `{1, 2, 3, 4, 5, 6}`. Position `1` stays, so `++it`. Position `2` is erased, and `it` becomes `3`. `3` stays. `4` is erased, `it` is `5`. `5` stays. `6` is erased, `it` becomes `end()`. The loop stops. The result is `{1, 3, 5}`.

The same rule holds for `map`, `multiset`, `unordered_map` and `vector`. For a vector, it is better to use erase–remove, because each erase moves the tail ([[LNG-17.01]]).

### Example 2: which fingers survive?

Not every change breaks every finger. The rule depends on the container:

| Container | Iterators lost after an insert | Iterators lost after an erase |
|---|---|---|
| `vector` | all if the buffer moves, otherwise those at or after the insertion, including the old `end()` | those at or after the erased position, including the old `end()` |
| `deque` | all iterators, though references survive pushes at either end | all for a middle erase. At an end, the erased elements and also the old `end()` if you removed the last element |
| `set`, `map`, `multiset` | none | only those pointing at erased elements |
| `unordered_map`, `unordered_set` | all if the table is rebuilt (rehash), otherwise none | only those pointing at erased elements |

A vector's own `insert` and `erase` also **return an iterator**: `insert` returns the position of the new element, `erase` the position of the element that followed the erased one. These return values are the safe way to continue after a change, because they are valid even if the buffer moved. A loop that inserts or erases in the middle of a vector should always carry on with the returned iterator, and not with the one it held before the call. In practice, a plain index loop, or the erase–remove idiom, is simpler and less error-prone.

The checking build catches the vector case:

{{code: LNG-17/invalid.run.md}}

The program takes `v.begin()`, pushes a hundred more numbers, which forces a new buffer, and reads through the old iterator. The message says "attempt to dereference a singular iterator", where *singular* means: not a valid position of any container. Without the checking build, the program would read memory that has been freed. It might print the old value, or garbage, or crash, and a test might pass by luck.

The rule to remember: **after you insert into or erase from a vector, get your iterators again.** A set is more forgiving. Because its elements are separate nodes, only the erased element is lost.

> [!why]
> **Why a range is half-open.** With `[begin, end)`, many things become simple. The number of elements is `end - begin`, with no `+ 1`. An empty range is `begin == end`, without a special case. Two neighbouring ranges `[a, m)` and `[m, b)` share one boundary point and cover `[a, b)` without a gap or an overlap, which is exactly what the splitting of an array in `sort`, `merge` and binary search needs. And there is always a natural "not found" value to return: `end`. If the range were closed, `[first, last]`, an empty range would need a position before `first`, and "not found" would need a value that is not a position. The cost of the choice is the one place that is not an element, and the rule that you must not read it.

### Example 3: the last occurrence

Search from the back with a reverse iterator when you want the **last** match:

```text
auto r = find(v.rbegin(), v.rend(), x);
if (r != v.rend()) { int index = (v.rend() - r) - 1; }
```

Take `v = {5, 7, 5, 9}` and `x = 5`. The reverse search starts at `9`, which is at distance `0` from `rbegin()`. Next it sees the second `5`, at distance `1`. So `r` is `rbegin() + 1`, and the match is the third element, at index `2`. The formula gives `v.rend() - r = 4 − 1 = 3`, and `3 − 1 = 2`. An equivalent form is `r.base() - v.begin() - 1`, because `r.base()` points one place to the right of the element.

For a nonempty `set`, read the largest element with `*s.rbegin()` or `*prev(s.end())`. Test `s.empty()` first if no keys may be present.

### What it costs

One iterator step is constant time for a vector, deque or string. In a typical balanced tree, a single increment may climb `O(log n)` links. During a full forward traversal, each tree edge is crossed at most twice. The walk takes `O(n)` time, giving `O(1)` amortised per step.

| Call | `vector`, `string`, `deque` | `set`, `map` |
|---|---|---|
| `++it`, `--it` | `O(1)` | `O(1)` amortised during traversal |
| `it + k`, `it - it2` | `O(1)` | not offered |
| `advance(it, k)`, `next(it, k)` | `O(1)` | `O(k)` |
| `distance(first, last)` | `O(1)` | `O(n)` |

An iterator takes the same memory as a pointer, and no extra time compared to indexing in an optimised build.

### Where the picture breaks

A house number on a street stays put when a neighbouring house is knocked down. Iterators are not so stable. For a vector, "the house at number 57" can become a different house, because the others move. The street picture suggests that positions are fixed places. In a vector, a position is an *address in the buffer*, and the buffer can be replaced.

And the picture of two kinds of streets simplifies the families of iterators. In reality there are more kinds (input and output iterators, the ones that only read and write once). Contest code rarely needs them.

### Common mistakes

> [!watch]
> **Using an iterator after** `erase`. Symptom: a crash or skipped elements in a loop that erases. Cause: the iterator of the erased element is dead. Fix: `it = c.erase(it);`, and do not increment in that branch.

> [!watch]
> **Keeping an iterator across** `push_back` **on a vector.** Symptom: wrong values or a crash, mostly with large inputs. Cause: the buffer moved. Fix: take the iterator after the last change, or use an index.

> [!watch]
> **Dereferencing** `end()`. Symptom: garbage or a crash. Cause: `*v.end()`, `*s.find(x)` for a missing `x`. Fix: compare with `end()` first.

> [!watch]
> `it + 1` **or** `it < end` **on a set.** Symptom: a compile error about `operator+` or `operator<`. Cause: bidirectional iterators have only `++` and `--`. Fix: `next(it)`, and `it != end`.

> [!watch] Mixing iterators of two containers
> `find(a.begin(), b.end(), x)` starts in `a` and runs until it meets the end of `b`, straight through foreign memory. It compiles, since both have the same type. Both ends must belong to the same container. Copy the line only with care.

> [!watch]
> **An off-by-one with** `base()`. Symptom: the index of a match from a reverse search is one too large. Cause: `r.base()` points one place to the right of the element `r` stands on. Fix: subtract one, as in the example.

> [!watch] **Walking backwards past the beginning.** Symptom: a crash after the last element was printed. Cause: `for (auto it = prev(v.end()); it >= v.begin(); --it)` steps in front of `begin()` before it stops, which is not allowed. Fix: use the reverse iterators: `for (auto it = v.rbegin(); it != v.rend(); ++it)`.


### Check yourself

1. **Q1:** What is `end()` of a vector with `4` elements?

<details class="answer">
<summary>Show answer</summary>

The place after the 4th element. It is not an element, and it must not be read. `end() - begin()` is `4`.

</details>

2. **Q2:** Which of `vector`, `set` and `deque` allow `it + 5`?

<details class="answer">
<summary>Show answer</summary>

`vector` and `deque`. A `set` has only `++`, `--`, and `next`/`advance` (which cost 5 steps).

</details>

3. **Q3:** After `s.erase(it)` in a `set`, which iterators are still valid?

<details class="answer">
<summary>Show answer</summary>

All except `it`, which pointed to the erased element. Other elements are separate nodes and stay where they are.

</details>

4. **Q4:** Write the loop that erases all odd numbers from a `multiset<int> m`.

<details class="answer">
<summary>Show answer</summary>

`for (auto it = m.begin(); it != m.end();) { if (*it % 2) it = m.erase(it); else ++it; }`

</details>

5. **Q5:** Why does `distance(s.begin(), s.lower_bound(x))` not give a fast "rank" of `x` in a `set`?

<details class="answer">
<summary>Show answer</summary>

Set iterators are bidirectional, so `distance` counts the steps one by one: `O(n)`. A fast rank needs a different structure.

</details>

6. **Q6:** `v = {4, 8, 15, 16}`. What are `*v.rbegin()` and `*next(v.begin(), 2)`, and what is `v.end() - v.begin()`?

<details class="answer">
<summary>Answer</summary>

16, 15 and 4. `rbegin()` stands on the last element. `next` moves two places on from the first. The difference of the two ends is the number of elements.

</details>

### Variants and extensions

- **Constant iterators.** `cbegin()` and `cend()` give iterators that cannot change the elements. Range-for with `const auto&` does the same.
- **Ranges in C++20.** `ranges::sort(v)` takes the container itself, and views such as `v | views::reverse` give lazy reversed or filtered ranges, without copies.
- **Inserters.** `back_inserter(v)` makes an iterator that appends. `copy(a.begin(), a.end(), back_inserter(v))` appends all of `a` to `v`.
- **Stream iterators.** `istream_iterator<int>(cin)` reads numbers as a range, so `vector<int> v((istream_iterator<int>(cin)), istream_iterator<int>())` reads until the end of the input.
- **Pointers are iterators.** For a plain array `a`, `a` and `a + n` serve as `begin` and `end`, which is why `sort(a, a + n)` works.
- `std::iter_swap` swaps the elements two iterators point at.

### What to practise next

- **Drill 1:** write a loop that removes every element equal to `x` from a `multiset` with `erase(it)`, and compare with `erase(x)`.
- **Drill 2:** use `find` with reverse iterators on `{5, 7, 5, 9}` to find the index of the last `5`, and check against a plain loop from the back.
- **Drill 3:** run the `invalid` program in the normal release build, without the checking flags, and see what it prints. Why is that not proof that the code is right?

### Quick recap

- An iterator is a position. `begin()` is the first element, `end()` one place after the last. The range `[begin, end)` is half-open.
- Vector, string and deque iterators jump (`it + k`, `it2 - it1`). Set and map iterators only step.
- `erase` returns the next iterator. Use it in loops, and do not increment in that branch.
- A vector's iterators die when the buffer moves or the tail shifts. A set's iterators survive everything except their own erase.
- Reverse iterators walk backwards. `base()` is one place to the right.
- Never read `end()`.
