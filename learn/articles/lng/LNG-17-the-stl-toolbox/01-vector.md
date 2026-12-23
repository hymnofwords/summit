---
id: LNG-17.01
title: "vector"
level: L1
hard: false
prereqs: [CON-01, LNG-10]
cues: ["vector", "push_back", "pop_back", "insert", "erase", "erase-remove", "erase_if", "reserve", "capacity", "clear", "vector<bool>", "contiguous memory", "amortised O(1)", "element moves"]
---

### A guest list that keeps changing

You keep a guest list for a school party, written as one line of names on a long strip of paper. A new guest arrives: you write the name at the end of the strip. Easy. A guest cancels at the very end: you cross out the last name. Easy again. Now somebody asks to be put at the *front* of the list. You have no room there. To make room, you must rewrite every other name one place to the right.

A `vector` keeps its elements in one unbroken row of memory. You met this row in [[LNG-10.02]]. Here is a puzzle about it. Reading the first guest takes one step. Removing that same guest can make a million others move. What changed?

> [!picture]
> **Everyday picture: a row of seats in a cinema.** The seats are numbered from `0`. A new viewer takes the first free seat at the end of the row. Nobody else moves. If a viewer must sit in the *middle*, every viewer behind that seat stands up and moves one seat to the right. If a viewer leaves from the front, everybody behind moves one seat to the left. Finding "the person in seat 37" is instant, because seats are numbered and equally wide.
>
> | In the cinema | In C++ |
> |---|---|
> | The numbered row | the vector's buffer, one block of memory |
> | Seat `i` | `v[i]`, found in one step |
> | A viewer takes the next free seat | `v.push_back(x)` |
> | The last viewer leaves | `v.pop_back()` |
> | A viewer squeezes in at seat `k` | `v.insert(v.begin() + k, x)`, which shifts `n − k` elements |
> | A viewer leaves from seat `k` | `v.erase(v.begin() + k)`, which shifts `n − k − 1` elements |
> | The row is full, the cinema moves everybody to a bigger hall | the buffer is reallocated and all elements are moved |
> | The number of viewers | `v.size()` |
> | The number of seats in the hall | `v.capacity()` |

![With space for a sixth seat, appending moves nobody. Inserting 7 at index 1 instead shifts four existing values.](img/seats.svg)

### The idea in plain words

A vector holds its elements one after the other in a single block of memory. This has two consequences, and everything else in this section follows from them.

1. **Every position is one step away.** To find `v[i]`, the computer takes the start of the block and adds `i` places. It does not matter whether `i` is 3 or 3,000,000.
2. **Order costs movement.** Because there are no gaps, putting something in the middle means moving the rest, and taking something out of the middle means closing the gap.

Suppose the row holds `4, 8, 15, 16, 23` with one spare seat. Reading `8` leaves the row alone. Replacing `8` with `7` also leaves everyone else in place. **Inserting** `7` before `8` is different. All four values from `8` onwards must shift right to make room.

Now use the spare seat to append instead. Nobody moves. Append once more and the row is full. The vector gets a larger block and moves the existing elements there. This is **reallocation**. One append can cost `O(n)`. Spread the work over a long sequence of appends and the cost per append is `O(1)`. We call this **amortised constant time**.

### The precise version

Here are the operations you use every day, with what they cost for a vector of `n` elements:

| Operation | What it does | Cost |
|---|---|---|
| `v[i]`, `v.front()`, `v.back()` | read or write one element | `O(1)` |
| `v.size()`, `v.empty()` | ask how many | `O(1)` |
| `v.push_back(x)` | add at the end | `O(1)` on average |
| `v.pop_back()` | remove the last | `O(1)` |
| `v.insert(v.begin() + k, x)` | add at position `k` | `O(1 + n − k)` with space, `O(n)` if it reallocates |
| `v.erase(v.begin() + k)` | remove position `k` | `O(n − k)` |
| `v.clear()` | remove everything | `O(n)` for objects, size becomes `0`, memory is kept |
| `v.resize(m)` | change the size to `m` | growing adds `m − n` elements and may move all `n` old ones |
| `v.assign(m, x)` | refill with `m` copies of `x` | `O(m)` |
| `v.reserve(m)` | make room for `m` elements, size unchanged | `O(n)`, once |
| `v == w`, `v < w` | compare element by element | `O(n)` |

{{code: LNG-17/snippets.cpp region=vec-ops}}

The code puts `7` into the second place, then removes the first element. Both lines move elements. The row `4 8 15 16` becomes `4 7 8 15 16` after the insert, which moves `8`, `15` and `16`. It becomes `7 8 15 16` after the erase of the front, which moves the other four.

To see the costs, we count how often an element is copied or moved, with a small class that counts its own moves:

{{trace: LNG-17/moves.trace.md}}

Read the table column by column.

- **Buffer moves.** In this run the capacity doubles. Growing to hold `10,000` elements moves `1 + 2 + 4 + … + 8192 = 16,383` old elements. That is fewer than two moves per append on average. The exact growth factor depends on the library. The important point is that each larger block leaves room for many cheap appends.
- **Insert at the front:** the numbers are `n (n − 1) / 2`. For `n = 10,000` that is almost fifty million moves, to build a row of ten thousand numbers. The first insert moves nothing, the second moves one element, the third moves two, and so on.
- **Erase at the front:** the same count, in the other direction.

The lesson is concrete. A loop of `n` pushes at the end costs a few times `n` steps. A loop of `n` inserts at the front costs `n²/2`. For `n = 10^5`, the second is five billion moves, and the program is too slow.

### Example 1: removing values from the middle

Task: remove every `2` from `{1, 2, 3, 2, 4, 2}`, keeping the order of the rest. The first idea is a loop that erases when it sees a `2`:

```text
for (int i = 0; i < v.size(); ++i)
    if (v[i] == 2) v.erase(v.begin() + i);      // two bugs and one slow spot
```

This has two bugs. After an erase, the next element slides into position `i`, and the loop moves on to `i + 1`, so it skips an element. And for a row of many `2`s, each erase moves the whole tail, so the total is `O(n²)`.

The standard answer is the **erase–remove idiom**:

{{code: LNG-17/snippets.cpp region=erase-remove}}

`remove(first, last, x)` does not remove anything from the vector. It walks along the row once, moves the elements that are *not* `x` to the front, in their original order, and returns an iterator to the new end of the kept part. The elements after that point are leftovers, in an unspecified state. Then `erase(newEnd, v.end())` cuts off the leftovers. Both steps are needed. With `remove` alone, the size does not change, and the tail holds values you must not use.

Each element moves at most once, so the whole job is `O(n)`. The C++20 library has a short form for it, `erase_if(v, condition)`, which is the second function in the snippet. It does the same two steps in one call. Use it when your judge compiles with C++20.

Check the result on the example by hand. The kept elements in order are `1, 3, 4`. They move to the front: `1 3 4 | 2 …`. Then `erase` cuts after the third place, and the size becomes `3`.

> [!why]
> **Why** `remove` **is** `O(n)` **and not** `O(n²)`. The loop inside `remove` keeps two positions: a read position that visits every element once, and a write position that marks the next free place at the front. If the element at the read position is to be kept, it is copied to the write position, and the write position moves one step. If it is to be dropped, only the read position moves. Both positions move forward only, and each element is looked at once and copied at most once. The write position never passes the read position, so a copy never destroys a value that is still waiting to be read. The loop version in the text does the opposite: every `erase` closes the gap by shifting the whole tail, so an element can be moved once for each earlier removal.

### Example 2: growing a vector, and `reserve`

When you know about how many elements will come, say `n = 10^6` numbers from the input, you can tell the vector in advance. This avoids all reallocations:

{{code: LNG-17/snippets.cpp region=reserve}}

The function counts how often the capacity changes while pushing `n` numbers. For `n = 1000`, the buffer was replaced `11` times: capacities `1, 2, 4, …, 1024`. For `n = 10^6` it was replaced `21` times. With `reserve(n)` first, it is replaced zero times in the loop.

Is `reserve` worth it? The moves we counted above are not large, about `1.6 n` in total. So `reserve` saves only part of the run time of a pure `push_back` loop, and it rarely decides between accepted and too slow. It matters more for memory: with doubling growth, the peak memory during a reallocation holds the old and the new buffer together, which is `3 n` places for a moment. For a vector of `5 · 10^7` numbers, that is the difference between fitting the limit and not.

Two warnings about names.

- `reserve(m)` **changes the capacity, not the size.** `v.reserve(10); v[3] = 1;` writes outside the vector, which is undefined behaviour. The vector still has `size() == 0`.
- `resize(m)` **changes the size.** Elements added by it get the value `0` (for numbers). `vector<int> v(n)` is the same as creating an empty vector and calling `resize(n)`.

`clear()` removes all the elements and keeps the buffer for reuse. `v.shrink_to_fit()` requests a smaller buffer. The library may decline. When the vector goes out of scope, its buffer is released.

### Example 3: a table of counts, and the vector of booleans

A common job: you have `n` values between `0` and `m − 1` and want to know how often each occurs. A vector of size `m` does this directly:

```text
vector<int> count(m, 0);
for (int x : a) ++count[x];
```

This is the **frequency array** of [[LNG-10.04]]. It is the fastest solution when the values are small, and the toolbox tools in the next sections are the answer when they are not.

For a row of true/false values, you may be tempted to write `vector<bool>`. This type is special: the library packs eight flags into one byte to save memory. The price is that `v[i]` does not return a real `bool&`. It returns a small helper object. Most code works, but `auto x = v[0];` gives the helper, not a `bool`, and `bool& r = v[0];` does not compile. In contests the memory saving is rarely worth it. A `vector<char>` or `vector<int>` is the safer choice, and `bitset` is the choice when the size is fixed and a bit is all you need.

### What it costs

| You do this `n` times | Total cost |
|---|---|
| `push_back` | `O(n)` |
| read `v[i]` for any `i` | `O(n)` |
| `insert` at the front | `O(n²)` |
| `erase` at the front | `O(n²)` |
| `erase`–`remove` once | `O(n)` |
| `sort` once | `O(n log n)` |

Estimate the buffer with `v.capacity() * sizeof(int)` for a `vector<int>`. Ten million four-byte slots take about 40 MB. If you call `clear()` and then add one value, the size is `1` but those ten million slots are still reserved. This is why `size()` alone can give a very low estimate.

Vectors of vectors, the table of rows, have an extra cost per row: the small header of every inner vector, about 24 bytes. A `vector<vector<int>>` with a million rows of two numbers each needs more memory for headers than for numbers. [[LNG-10.05]] treats this case.

### Where the picture breaks

In the cinema, a viewer who has moved one seat to the right is the same person, and a friend who knows where they sit can still find them. In a vector, the *address* of an element is part of its identity for pointers, references and iterators. When the row is moved to a bigger hall, every element gets a new address. A pointer, reference or iterator that was taken before the move now points to freed memory.

Nothing warns you. Even a shift inside the same buffer (after an `insert` or `erase`) changes what is at a given position. The next section on [[LNG-17.07]] shows what the checking build says about this, and the rule is short: **after any operation that changes the size, take your iterators and references again.**

Also, the cinema has seats you can see. A vector has no way to tell you that you wrote past its end. `v[i]` with `i` out of range is undefined behaviour ([[LNG-10.06]]).

### Common mistakes

> [!watch]
> **Erasing inside an index loop.** Symptom: some elements to be removed survive, or the program is slow on large inputs. Cause: after `erase(begin() + i)`, the next element sits at `i`, and `++i` skips it. Each erase also shifts the tail. Fix: use `erase(remove(…), end())`, or build a new vector with the elements you keep.

> [!watch]
> **Why did the size stay the same?** `remove` returns a new logical end. The prefix before it contains the elements that differ from `x`, in their original order. The remaining elements are valid but their values are unspecified. Cut off that tail with `auto last = remove(v.begin(), v.end(), x); v.erase(last, v.end());`

> [!watch]
> `insert` **at the front in a loop.** Symptom: time limit exceeded with `n` around `10^5`. Cause: each insert moves all existing elements, `n²/2` moves in total. Fix: push at the end and reverse at the end, or use a `deque` ([[LNG-17.06]]).

> [!watch]
> `reserve` **mistaken for** `resize`. Symptom: wrong output or a crash after `v.reserve(n); v[0] = …`. Cause: `reserve` leaves the size at `0`. Fix: use `vector<int> v(n)` or `v.resize(n)` when you want to write by index.

> [!watch]
> **Keeping a reference across a** `push_back`. Symptom: the program prints old or strange values, or crashes, only on large inputs. Cause: `int& r = v[0]; v.push_back(1);` may move the buffer, and `r` then points to freed memory. Fix: use the index `v[0]`, or take the reference after the last change.

> [!watch]
> `v.size() - 1` **on an empty vector.** Symptom: a loop runs billions of times or crashes. Cause: `size()` is unsigned, so `0 - 1` is a huge number. Fix: compare `i + 1 < v.size()`, or convert with `(int)v.size() - 1`.

> [!watch] **Two brackets that mean different things.** Symptom: a vector has 5 elements where you wanted one, or the other way round. Cause: `vector<int> v(5, 1)` makes five ones, `vector<int> v{5, 1}` makes the two elements 5 and 1. Fix: round brackets for "how many", curly ones for "these elements". Print `v.size()` once if you are unsure.


### Check yourself

1. **Q1:** What does `v.size()` return after `v.reserve(100)` on an empty vector?

<details class="answer">
<summary>Show answer</summary>

`0`. Reserving changes the capacity only. The vector still holds no elements.

</details>

2. **Q2:** How many moves does inserting `n` numbers at the front of an empty vector need, one after the other?

<details class="answer">
<summary>Show answer</summary>

About `n (n − 1) / 2`, since the `k`-th insert moves the `k − 1` elements that are already there.

</details>

3. **Q3:** After `v = {5, 1, 5, 2}`, what do `v.erase(remove(v.begin(), v.end(), 5), v.end())` leave in `v`?

<details class="answer">
<summary>Show answer</summary>

`{1, 2}`. The two `5`s are dropped, the others keep their order, and the size becomes `2`.

</details>

4. **Q4:** Why is `vector<bool>` not a good choice for a plain table of flags?

<details class="answer">
<summary>Show answer</summary>

It packs bits, so `v[i]` returns a helper object instead of a real `bool&`. Some code does not compile, and `auto` gives the wrong type. A `vector<char>` has none of these troubles.

</details>

5. **Q5:** A vector holds `10^6` numbers. You push one more, and the capacity was exactly `10^6`. What happens to a pointer to `v[0]` that you took earlier?

<details class="answer">
<summary>Show answer</summary>

The buffer is replaced by a bigger one, so the pointer points to freed memory. Reading or writing through it is undefined behaviour.

</details>

6. **Q6:** What are the sizes of `vector<int> a(4);` and `vector<int> b{4};`, and what is in them?

<details class="answer">
<summary>Answer</summary>

`a` has size 4 and holds four zeros, because round brackets give a count. `b` has size 1 and holds the number 4, because curly brackets give a list of elements.

</details>

### Variants and extensions

- `emplace_back`. `v.emplace_back(a, b)` builds the element in place from its constructor arguments. For `vector<pair<int,int>>`, it is a short form of `push_back({a, b})`. The speed difference for small types is not measurable.
- `array<T, N>`. A fixed-size row whose size is part of its type. Its elements live inside the array object. It never reallocates, so a reference to an element stays valid for the lifetime of that array.
- `swap` **and move.** `a.swap(b)` and `a = move(b)` exchange or steal buffers in `O(1)`. Passing a vector by value to a function copies it in `O(n)`, so pass it by reference ([[LNG-13.02]]).
- `data()`. `v.data()` is a pointer to the first element, useful for old C-style functions.
- `vector<vector<int>>`. The table, with its own care for row lengths ([[LNG-10.05]]). For a fixed-width grid, one flat vector with the index `i * w + j` is faster.
- `list`. A linked list inserts in the middle in `O(1)` once you hold the position, but it is slow to walk and rarely wins in contests. We do not use it in this course.

### What to practise next

- **Drill 1:** write `dropValue` yourself, without `remove`, with two positions `read` and `write`. Check it against the library on random vectors.
- **Drill 2:** build a vector of `10^5` numbers by inserting each new number at the front. Then do it with `push_back` and one `reverse`. Compare the times.
- **Drill 3:** write a program that reads `n` and a list, and prints the list without all multiples of `k`, as in the practice problem for the whole topic.

### Quick recap

- Reading any valid index and removing the last element take `O(1)`. Appending costs `O(1)` amortised, with an occasional `O(n)` reallocation.
- `insert` and `erase` anywhere else move the elements behind the spot: `O(n)` each, `O(n²)` in a loop.
- When you erase an element, its neighbour slides into the same index. Advancing immediately can skip it. For bulk removal, prefer `erase_if` or erase–remove.
- `reserve(n)` avoids reallocations and saves peak memory. It does not change the size.
- Pointers, references and iterators into a vector are invalid after the buffer moves.
- Prefer `vector<char>` or `vector<int>` to `vector<bool>`.
