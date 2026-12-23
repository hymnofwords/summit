---
id: LNG-17.04
title: "set/multiset"
level: L1
hard: false
prereqs: [LNG-17.03]
cues: ["set", "multiset", "insert", "erase", "find", "count", "lower_bound", "upper_bound", "begin", "rbegin", "sorted order", "no duplicates", "erase one copy", "nearest value", "sliding window", "O(log n)"]
---

### Which free number is nearest to 10?

A hall has numbered lockers, and some are free: `2`, `5`, `9`, `14`, `20`. A visitor wants a free locker as close to number `10` as possible. With the free numbers in a vector, you have two bad choices. You can scan the whole vector for every visitor, which costs `n` steps each. Or you can keep the vector sorted and use binary search, but then each locker that becomes free or busy needs an insert or an erase in the middle, which moves half the vector.

A `set` solves both problems. It keeps its elements **in order at all times**. It finds a place, inserts and erases in `O(log n)`, and it can answer "what is the first element that is at least `x`?" in the same time. This is the first container in the toolbox that is not only a row. It is a tree inside, and that gives it powers that a vector does not have, and a few it does not have either.

> [!picture]
> **Everyday picture: a library shelf kept in alphabetical order.** The librarian never puts a new book at the end. They look for the right place, and put the book there. To find a book, the librarian jumps along the shelf, closer and closer, and does not read every title. A shelf holds each title only once. For "first book that comes at or after *Marlowe*", the librarian walks to that spot and points. A second shelf, the multiset, allows several copies of the same title.
>
> | At the library | In C++ |
> |---|---|
> | The shelf, always in order | `set<int> s;` |
> | A new book goes to its place | `s.insert(x)` |
> | A book is taken off the shelf | `s.erase(x)` |
> | "Do we have this title?" | `s.count(x)`, or `s.find(x) != s.end()` |
> | The first book at or after a title | `s.lower_bound(x)` |
> | The first book strictly after a title | `s.upper_bound(x)` |
> | The first and the last book | `*s.begin()` and `*s.rbegin()` |
> | The book right before this one | `prev(it)` |
> | The same title may appear many times | `multiset` |

![A set holding 2 5 9 14 20: lower_bound(10) points at 14, and the element before it is 9](img/shelf.svg)

### The idea in plain words

A `set<T>` is a collection of values with three properties.

1. **Sorted.** Walking through it with a loop gives the values from smallest to largest.
2. **No duplicates.** Inserting a value that is already there changes nothing.
3. **Fast.** Insert, erase, find and count take `O(log n)` steps.

A `multiset<T>` is the same, except that equal values may appear several times, side by side.

Inside, the elements sit in a balanced binary search tree. Each step of a search goes left or right and cuts the remaining elements roughly in half, so there are at most about `log₂ n` steps. [[DS-04]] shows how the tree balances itself. For now, treat it as a black box with these costs.

The price is that there is **no position**. A set has no `s[3]`, no "the element at index 3". You can ask for the smallest, the largest, for the neighbours of a value, and you can walk through all of it. That is the whole interface.

### The precise version

The everyday operations in one place:

{{code: LNG-17/snippets.cpp region=set-ops}}

Read the lines in order.

- `s.insert(5)` returns a **pair**: an iterator to the element, and a `bool` that says whether it was new. The structured binding `auto [pos, fresh] = …` names both. The second `insert(5)` returns `false`, and the set is unchanged.
- `s.insert({9, 2, 7})` adds several values at once. The set now holds `2 5 7 9`, in this order, whatever the order of insertion.
- `*s.begin()` is the smallest and `*s.rbegin()` the largest.
- `s.count(7)` is `1` or `0` for a set, and `s.find(8) == s.end()` means "not there". Iterators for `end()` must never be dereferenced.
- `s.upper_bound(5)` is the first element **strictly greater** than `5`, which is `7`.
- `s.erase(7)` removes by value. `s.erase(s.begin())` removes the element an iterator points to. After both, two elements remain: `5` and `9`.
- The multiset `m` holds `4 4 4 6`. `m.erase(m.find(4))` removes **one** copy. `m.erase(4)` removes **all** copies of `4`. This difference is the cause of many bugs.

The costs:

| Operation | Cost |
|---|---|
| `insert(x)`, `find`, `lower_bound`, `upper_bound` | `O(log n)` |
| `count(x)` and `erase(x)` on a `set` | `O(log n)` |
| `erase(iterator)` | `O(1)` amortised for a valid element iterator |
| `begin()`, `rbegin()`, `size()`, `empty()` | `O(1)` |
| walk through the whole set | `O(n)` |
| `count(x)` and `erase(x)` on a `multiset` with `k` copies of `x` | `O(log n + k)` |

There is one trap in this table that has no row. The **general** function `lower_bound(s.begin(), s.end(), x)` from `<algorithm>` also works on a set, but it takes `O(n)` steps, not `O(log n)`. The member `s.lower_bound(x)` is the one you want. The program below measures it with `10,000` queries:

{{code: LNG-17/lower-slow.run.md}}

The member answers all the queries in well under a millisecond. The general function needs close to a second for the same queries, and the gap grows with `n`.

> [!why]
> **Why the general** `lower_bound` **is slow on a set.** The general function does a binary search by jumping to the middle of the range, then to the middle of the half, and so on. A jump to the middle needs **random access**: moving an iterator by `k` places in one step. A vector or an array gives this. The iterators of a set can only move one element at a time, with `++` and `--`, because the elements are nodes linked by pointers. To jump to the middle, the function has to step `n / 2` times. The member function knows about the tree and goes down it, using the structure that the set already has. So: use the member functions of `set`, `map`, `multiset`: `find`, `count`, `lower_bound`, `upper_bound`, `erase`.

### Example 1: the closest value

Back to the lockers `2, 5, 9, 14, 20`. The first free number at least `10` is `14`, four doors away. Step back once to `9`, one door away. **Choose locker 9.** Why stop there? Everything left of `9` is even farther below `10`. Everything right of `14` is even farther above it. So only the two numbers beside the gap can win.

{{code: LNG-17/snippets.cpp region=set-nearest}}

For the set `{1, 5, 9}`, consider four queries.

- `x = 0`: `lower_bound` returns `1`, which is `begin()`. There is nothing before it, so the answer is `1`.
- `x = 4`: `lower_bound` returns `5`. The one before it is `1`. The distances are `3` and `1`, so the answer is `5`.
- `x = 7`: `lower_bound` returns `9`, the one before is `5`. The distances are `2` and `2`. A tie goes to the smaller one, `5`, because of `<=`.
- `x = 100`: `lower_bound` returns `end()`. All elements are smaller, so the answer is the last one, `9`. The code reaches it with `*prev(it)`, and never dereferences `end()`.

Three cases, three branches: before the first, after the last, and in between. Write them in this order, and test each with a small set.

### Example 2: a sliding window of numbers

You have a row of numbers and a window of width `k`. For each position of the window, you want the largest number minus the smallest. A multiset can keep the numbers in the window in order. As the window moves one step, the new number enters and the old one leaves.

{{code: LNG-17/snippets.cpp region=window-multiset}}

The window is the multiset `w`. After the number `a[i]` enters, if the window now holds `k + 1` numbers, the number `a[i − k]` leaves. The window's largest number is `*w.rbegin()` and its smallest is `*w.begin()`. Each step costs `O(log k)`, and the whole job `O(n log k)`.

The key point is `w.erase(w.find(a[i - k]))`. It removes **one copy**. With `w.erase(a[i - k])`, all copies of this value leave the window, and with duplicates in the window the result is wrong. Here is a trace of the window for the row `4 9 4 1 7 1` and `k = 3`:

{{trace: LNG-17/window.trace.md}}

At step 4, the number `4` (the first one) leaves, and `1` enters. The window was `4 4 9`, and it becomes `1 4 9`. Only one `4` is gone: the second `4` stays, as it should. With `erase(4)`, both `4`s would vanish. At step 6, the second `4` leaves and the new `1` joins the old `1`. The window holds `1 1 7`, and the multiset keeps both `1`s.

### Example 3: have I been here before?

A walker starts at `(0, 0)` and follows moves `R`, `L`, `U`, `D`. On which step does it first stand on a cell it has already visited? A set of visited cells answers this. The cell is a pair of integers ([[LNG-17.03]]).

{{code: LNG-17/snippets.cpp region=first-repeat}}

The call `seen.insert({x, y})` does two jobs: it adds the cell and tells you whether it was new. If `second` is `false`, the cell was there before, and the step is the answer. For `"RRULLD"` the walker visits `(0,0)`, `(1,0)`, `(2,0)`, `(2,1)`, `(1,1)`, `(0,1)`, and then `(0,0)` again. The answer is step `6`. For `"RRR"` no cell repeats, and the function returns `-1`.

This is the "visited" pattern. It appears in every search through a state space. When the states are small integers, a boolean array is faster ([[LNG-17.09]]). When they are pairs, strings or large numbers, a set does the job.

### What it costs

A set with `n` elements takes `O(log n)` per operation and `O(n)` memory. The memory per element is large: for `int` elements, about 40 bytes requested per element in our measurement (see [[LNG-17.09]]), ten times the 4 bytes of a vector. A set of `10^7` numbers is far too large for a 256 MB limit.

The constant factor is large too. A tree walk jumps around in memory, and each step may need a new memory page. For `10^6` operations, a set takes about one second, while sorting the same numbers once takes `0.1` seconds. If you do not need the order *while* inserting, sort once instead.

### Where the picture breaks

The librarian can say: "the third book from the left". A set cannot. There is no index, no `s[k]`. `*next(s.begin(), k)` gives the `k`-th element, but it walks `k` steps. A question like "how many elements are smaller than `x`?" has no quick answer in a standard set, because `distance(s.begin(), s.lower_bound(x))` also walks. For these questions a different structure is needed: a Fenwick tree ([[DS-07]]), or the ordered-set extension of GCC ([[DS-15]]).

Also, the librarian pulls a book out, and the other books stay where they are. In a set, inserting and erasing never invalidate the iterators to the **other** elements. This is a big difference from a vector, and it is useful: you may keep an iterator and use it after other changes. Only the iterator to the erased element itself is dead.

### Common mistakes

> [!watch]
> `std::lower_bound` **on a set.** Symptom: the program is correct and far too slow. Cause: the general function walks element by element on a set. Fix: call the member, `s.lower_bound(x)`.

> [!watch]
> `multiset::erase(value)` **for one copy.** Symptom: a counter or a window loses more elements than expected. Cause: `erase(value)` removes all copies. Fix: `m.erase(m.find(value))`.

> [!watch]
> **Dereferencing** `end()`. Symptom: a crash or garbage, usually when no element is large enough. Cause: `*s.lower_bound(x)` where `x` is larger than everything. Fix: compare with `s.end()` before you dereference.

> [!watch]
> `s.erase(it)` **and then using** `it`. Symptom: undefined behaviour after an erase inside a loop. Cause: the iterator died with the element. Fix: take the return value: `it = s.erase(it);` ([[LNG-17.07]]).

> [!watch]
> **Indexing a set.** Symptom: a compile error: no match for `operator[]`. Cause: a set has no positions. Fix: iterate, use `next(s.begin(), k)` if `k` is small, or choose another structure.

> [!watch]
> **A set where only counts are needed.** Symptom: slow, though the idea is right. Cause: a tree for a job that needs no order. Fix: sort a vector and scan, or use an array or `unordered_set` ([[LNG-17.09]]).

> [!watch] **Stepping back from** `begin()`. Symptom: a crash or an endless walk when the wanted value is smaller than all others. Cause: for `{5, 9}` and the question "largest value below 3", `lower_bound(3)` is `begin()`, and `prev(begin())` does not exist. Fix: test `it == s.begin()` first. Then the answer is "none".


### Check yourself

1. **Q1:** What does `set<int> s = {3, 1, 3, 2};` contain?

<details class="answer">
<summary>Show answer</summary>

`{1, 2, 3}`, in this order. The second `3` is ignored, and the set sorts its elements.

</details>

2. **Q2:** For `s = {2, 5, 9, 14, 20}`, what are `*s.lower_bound(9)` and `*s.upper_bound(9)`?

<details class="answer">
<summary>Show answer</summary>

`9` and `14`. `lower_bound` finds the first element that is at least `9`, `upper_bound` the first that is strictly greater.

</details>

3. **Q3:** Start with two identical multisets `1 1 2`. On the first call `m.erase(1)`. On the second call `m.erase(m.find(1))`. What remains in each?

<details class="answer">
<summary>Show answer</summary>

After `erase(1)`: `{2}`. After `erase(find(1))`: `{1, 2}`. The first removes all copies, the second only one.

</details>

4. **Q4:** Why can `nearestTo` use `*prev(it)` when `it == s.end()`?

<details class="answer">
<summary>Show answer</summary>

`end()` is one place after the last element, so `prev(end())` is the last element. The set is not empty, so the last element exists.

</details>

5. **Q5:** How would you get the second smallest element of a `set` named `s`, which has at least two elements?

<details class="answer">
<summary>Show answer</summary>

`*next(s.begin())`. It moves one step from the smallest element and reads it.

</details>

6. **Q6:** For `s = {2, 5, 9}`, how do you find the largest element that is at most 5, and when is there none?

<details class="answer">
<summary>Answer</summary>

Take `it = s.upper_bound(5)`, which points to 9, and step back once: 5. If `it == s.begin()`, no element is small enough, so there is no answer, and you must not step back.

</details>

### Variants and extensions

- `unordered_set`. The same interface with no order, and `O(1)` on average, using a hash table ([[LNG-17.05]]). It has no `lower_bound`, `begin`/`rbegin` order or `prev`.
- **A different order.** `set<int, greater<>> s;` keeps the elements in decreasing order, and `s.begin()` is then the largest.
- **Sets of pairs.** `set<pair<int,int>>` is sorted by `first`, then `second`. To find the first pair with `first ≥ x`, use `s.lower_bound({x, INT_MIN})`.
- **Order statistics.** To ask for the `k`-th element or the rank of a value in `O(log n)`, you need the policy-based tree of GCC ([[DS-15]]), which the book CPH shows on page 44.
- **Balanced trees.** The container is usually a red-black tree. [[DS-04]] explains the idea of balancing, and [[LNG-18]] returns to `set` with custom comparators.
- `extract` **and** `merge`. C++17 added ways to move nodes between sets without copying. They are rarely needed.

### What to practise next

- **Drill 1:** insert `5 3 8 1` into a set, then write down the output of the loop `for (int x : s)`, and of `*s.rbegin()`, before running.
- **Drill 2:** write `nearestTo` for a `multiset`, and test it with equal elements.
- **Drill 3:** solve practice problem 04, "Window spread", and check it against a brute force that scans each window.

### Quick recap

- A `set` is a sorted collection without duplicates. A `multiset` allows copies.
- Finding a key or inserting one takes `O(log n)`. Removing all `k` copies by value takes `O(log n + k)`.
- Use the member `s.lower_bound(x)`. The general function is `O(n)` on a set.
- `set::insert(x)` returns an iterator and a flag saying whether the key was new. `multiset::insert(x)` returns an iterator. To erase one copy, check `it = m.find(x)` against `m.end()` before calling `m.erase(it)`.
- Never dereference `end()`. Never use an iterator after you erased its element.
- There is no `s[k]`. For ranks, use a different structure.
