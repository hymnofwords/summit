---
id: LNG-18.04
title: "Prev/next"
level: L3
hard: false
prereqs: [LNG-18.03]
cues: ["prev and next iterators", "neighbours of an element in a set", "std::next and std::prev", "advance and distance", "iterator before begin", "dereference end", "closest pair as numbers arrive", "predecessor and successor", "kth element of a set", "rank of an element in a set", "distance on a set is slow", "it++ versus next(it)", "insert returns an iterator", "smallest gap between neighbours", "debug mode iterator error"]
---

> [!story] The train that ran off the end of the line
> A small railway has six stations in a row. A new driver learns two rules from a laminated card: "Next stop: one station on. Previous stop: one station back." On the first run he does well. At the last station he follows the card, takes "next stop", and drives onto the buffer stop at the end of the track. On the way home he reaches the first station, takes "previous stop", and rolls off the other end.
>
> The card was right about every station **in the middle**. It said nothing about the two ends. The line has a first station and a buffer stop after the last one, and a good driver checks which one he is at before he moves.
>
> An iterator in C++ is a driver on a line of elements. `next(it)` and `prev(it)` are the two rules on the card. The two ends are `begin()` and `end()`, and every year contest programs run off them.

You met `next` and `prev` already in [[LNG-18.01]], where the floor of x was the element before `upper_bound(x)`. This section collects the whole family (`++`, `--`, `next`, `prev`, `advance`, `distance`), says exactly what each costs on a set, and shows the one habit that keeps them safe: **decide whether the neighbour exists before you step to it.**

### The picture: a railway with a buffer stop

> [!picture] A railway with a buffer stop
> A line of stations A, B, C, D runs from left to right. Before A there is nothing. After D there is a **buffer stop** that is not a station: you can stand next to it and you can see that you have reached it, but you cannot get off there. The driver may only move to a station that exists. To go forward, he first checks that the next place is not the buffer stop. To go back, he first checks that he is not already at A.
>
> | On the railway | In C++ |
> |---|---|
> | the stations A, B, C, D | the elements of the container |
> | the first station | `begin()` |
> | the buffer stop after the last station | `end()` |
> | one station on, one station back | `next(it)`, `prev(it)` (or `++it`, `--it`) |
> | "the ticket for the next 3 stations" | `next(it, 3)`, which walks 3 steps |
> | "how many stations apart" | `distance(a, b)` |
> | getting off at the buffer stop | `*end()`: not allowed |
> | going back from the first station | `prev(begin())`: not allowed |

![A railway line with stations A, B, C and D and a buffer stop labelled end. Next never goes past the buffer stop, and prev never goes before the first station.](img/railway.svg)

### The idea in plain words

An iterator marks a position. For a `set`, `multiset`, `map` and `multimap` it is a **bidirectional** iterator, which means it can take one step forward or one step back, and no more than one at a time.

- `++it` and `next(it)` give the next position. `--it` and `prev(it)` give the previous one. The functions `next` and `prev` leave `it` unchanged and return a new iterator. `++` and `--` change `it` itself.
- `next(it, k)` and `prev(it, k)` walk k steps. They need k steps of work on a set.
- `distance(a, b)` counts the steps from a to b. On a set that costs one step per element.
- `advance(it, k)` is like `it = next(it, k)`, changing `it` in place.

The two rules from the railway apply every time:

1. **Never read** `end()`. It is not an element.
2. **Never go back from** `begin()` **or forward from** `end()`. There is nothing there.

The safe habit: first test whether the neighbour exists, then step. For the neighbour above, ask whether `next(it) != s.end()`. For the neighbour below, ask whether `it != s.begin()`.

### A tiny example by hand

Take `set<int> s = {10, 20, 30}` and `it = s.find(20)`.

- `*prev(it)` is 10, and `*next(it)` is 30.
- `it` itself is still at 20, because `prev` and `next` only return new iterators.
- `next(it, 2)` is `end()`, because moving two stations on from 20 goes past 30 onto the buffer stop. It is legal to **hold** this iterator, but not to read it.
- `distance(s.begin(), it)` is 1: one step from 10 to 20.

Now the two crashes. A program that asks for `*prev(s.lower_bound(5))` stops with this message in a checking build:

{{code: LNG-18/prev-begin.run.md}}

The message names the problem exactly: "attempt to decrement a dereferenceable (start-of-sequence) iterator." The iterator was at the first element, and you cannot step back from there. Reading a past-the-end iterator is reported in the same way:

{{code: LNG-18/end-deref.run.md}}

Without the checking flags (`-D_GLIBCXX_DEBUG`), the same programs usually print a random number or crash later, in a place far from the mistake. That is why the **checking build** earns its place while you practise.

### The precise version

**One function for both neighbours.** This function returns the largest element below x and the smallest element above x, with a flag for each saying whether it exists.

{{code: LNG-18/snippets.cpp region=prev-next}}

Read it as a railway timetable. `upper_bound(x)` is the first station past x, so it is the upper neighbour if it is not the buffer stop. `lower_bound(x)` is the first station not below x, so the station **before** it is the lower neighbour, but only if it is not the first station. The two calls are different because x itself may be in the set, and the **strict** neighbours must skip x.

**What** `next(it, k)` **costs.** On a vector, `it + k` is one step. On a set, `next(it, k)` loops k times, one step each. The two small functions below look innocent and are the classic slow ones.

{{code: LNG-18/snippets.cpp region=iter-distance}}

`kthSmallestSlow` returns the k-th smallest in O(k). `rankSlow` returns how many elements are below x, in O(n), because `distance` has to walk from `begin()` to the answer. If you call either of them 10^5 times on a set of 10^5 elements, you do about 10^10 steps. Two ways out: keep a sorted `vector` if the data does not change, or use the order-statistics tree of [[LNG-18.08]], which answers both in O(log n).

`insert` **hands back an iterator.** For a multiset, `auto it = s.insert(x);` returns an iterator to the new element. For a set or a map, `insert` returns a pair `(iterator, bool)`, where the bool says whether the element was new. The iterator is useful: it sits **exactly where the new element is**, so its two neighbours are one step away. You need no extra search.

**Iterator validity.** An insert into a set or a map does not invalidate any iterator. An erase invalidates only the iterators that point at the erased element. This is different from a `vector`, where any insert may move everything. If you hold `it` and erase `*it`, take the iterator that `erase` returns.

### Why it works

A set is stored as a balanced tree, and the elements are linked in order. Every node can find its **successor** (the next larger value) and its **predecessor**. The successor of a node is the leftmost node of its right part, or, if it has no right part, the first ancestor of which the node lies in the left part. Finding it takes a few steps and never more than the height of the tree, and on average the cost over a whole walk is O(1) per step.

The tree stores a hidden **header** node. Its left side points to the smallest element, its right side to the largest, and it stands for `end()`. This is the buffer stop: the iterator `end()` is a real position in memory, so you can compare to it, but it holds no value to read. And `begin()` has no predecessor, because nothing comes before the smallest value. This is why "one back from `begin()`" has no meaning, and the checking build refuses it.

**Why** `distance` **is slow.** The tree knows how to go from one node to the next, but it does not know how many nodes lie between two positions. To count, `distance` takes the steps one by one. A vector knows the answer by subtraction, since its positions are numbers in an array.

**Check on the tiny example.** `s = {10, 20, 30}`, `it` at 20. `next(it, 2)` takes step 1 to 30 and step 2 to the header, `end()`. `distance(s.begin(), it)` takes one step to go from 10 to 20, and returns 1. Both match the counts above.

### What it costs

| Operation | On a `set` or `map` | On a `vector` |
|---|---|---|
| `++it`, `--it`, `next(it)`, `prev(it)` | O(1) amortised | O(1) |
| `next(it, k)`, `prev(it, k)`, `advance` | O(k) | O(1) |
| `distance(a, b)` | O(steps between a and b) | O(1) |
| `*it` | O(1) | O(1) |
| `lower_bound`, `upper_bound` | O(log n) | O(log n) |

A single step on a set is quick, but not as quick as on a vector: the next node may be anywhere in memory. Walking a set of 10^6 elements from end to end takes a few milliseconds more than walking a vector of the same size.

### Example problem E1: the closest pair so far

> **Problem.** Numbers arrive one at a time. After each arrival, print the smallest difference between any two numbers that have arrived so far. Print 0 if some value has arrived twice. Print -1 while only one number has arrived.
>
> Limits: up to 2·10^5 numbers, values between −10^9 and 10^9.

**Plan.**
1. A minimum gap occurs between neighbours in sorted order. For `a ≤ b ≤ c`, both `b − a` and `c − b` are at most `c − a`. If several copies tie, two adjacent copies already give gap zero.
2. When a new number x arrives, it creates at most two new neighbour pairs: (the element below x, x) and (x, the element above x). Every other neighbour pair was already there, and the running minimum has already seen it.
3. The running minimum can only go down when numbers are added, because we are adding pairs and never removing any. So keep one variable `best` and lower it with the two new gaps.
4. A repeated value gives gap 0, and then `best` is 0 from then on.
5. Both neighbours may be missing: for the first number, `best` stays -1.

{{code: LNG-18/closest.teach.cpp region=solve}}

The two checks are the whole lesson. `hi != seen.end()` guards the read of `*hi`. `hi != seen.begin()` guards the `prev(hi)`. Take them away and the program fails on the very first number, which has no neighbours at all.

The program was checked against a brute-force program that tries every pair after every arrival, on 1,000 random small inputs and 7 hand-made inputs. The random ones included a mode with many repeated values and a mode with values at plus and minus 10^9. The hand-made ones covered one number, two equal numbers, the two extremes, an increasing run, a decreasing run, a mix that needs both neighbours, and a repeat that arrives later.

**Cost.** Each arrival calls `seen.count(x)`. A new value also needs `lower_bound` and insertion. Each operation costs at most `O(log n)`, so processing all `n` arrivals takes `O(n log n)` time and `O(n)` space including the answers.

**Contest version.** It uses a `multiset` and the iterator that `insert` returns, so no separate search is needed, and repeats need no special case: an equal neighbour gives a gap of 0 by itself.

{{code: LNG-18/closest.contest.cpp region=snippet}}

The same 1,000 random inputs and 7 hand-made ones passed for this version.

### Where the picture breaks

- **A railway has two ends. A set has two ends and a hidden header.** The buffer stop is at the end only. There is no buffer stop before `begin()`, so `prev(begin())` is not "the buffer stop", it is nothing.
- **A driver sees the buffer stop. A program does not.** Most compilers do not complain about `*end()`. The error shows up as a wrong answer or a crash later. The checking flags turn it into an immediate stop.
- **Trains move in steps. Iterators on a vector can jump.** A tour of the whole line by `next(it, k)` is fine on a vector and slow on a set, with the same code.
- **A railway never changes under the driver.** A container does. After an erase, the iterator for the erased element is dead, even though it looks like any other.

### Mistakes and misconceptions

> [!watch] Reading end()
> `*s.lower_bound(x)` when every element is smaller than x reads the buffer stop. Check `it != s.end()` before you read.

> [!watch] Stepping back from begin()
> `*prev(s.begin())` is undefined. Smallest case: a set with one element and x smaller than it. Check `it != s.begin()` before `prev(it)`.

> [!watch] Calling distance or next(it, k) on a set in a loop
> Each call costs O(k) or O(n). A loop of 10^5 calls on 10^5 elements does 10^10 steps. If you need the rank or the k-th element often, use a sorted vector or the tree in [[LNG-18.08]].

> [!watch] Expecting next(it) to move it
> `next(it)` returns a new iterator and leaves `it` where it was. A line like `next(it);` on its own does nothing. Write `it = next(it);` or `++it;`.

> [!watch] Using an iterator after erase
> After `s.erase(it)`, `it` is dead. Use the iterator that `erase` returns, or find the element again.

> [!watch] Mixing up strict and non-strict neighbours
> For "the element below x", step back from `lower_bound(x)`. If you step back from `upper_bound(x)`, you get x itself whenever x is in the set. A check with x equal to an element tells the two apart.

> [!watch] Forgetting that the first element has no neighbour below
> A program that updates a running minimum with both neighbours must still handle the first insert. In the closest-pair program the first number has neither neighbour, and `best` stays -1.

### Check yourself

**1. Predict the output.**
`set<int> s = {4, 8, 15, 16};` What do `*next(s.begin(), 2)` and `distance(s.begin(), s.find(16))` give?

<details class="answer">
<summary>Show answer</summary>

15 and 3. Moving 2 steps from 4 passes 8 and lands on 15. From 4 to 16 is 3 steps (to 8, to 15, to 16).

</details>

**2. Find the bug.**
A student writes this to print the element below x: `cout << *prev(s.lower_bound(x));`. For which x does it crash, and how is it fixed?

<details class="answer">
<summary>Show answer</summary>

It crashes when `lower_bound(x)` is `begin()`, that is, when no element is smaller than x. Fix: `auto it = s.lower_bound(x); if (it != s.begin()) cout << *prev(it); else cout << "none";`.

</details>

**3. True or false, with a reason.**
`next(it);` on a line by itself advances `it` by one.

<details class="answer">
<summary>Show answer</summary>

False. `next(it)` returns a new iterator and leaves `it` unchanged. To advance, write `++it;` or `it = next(it);`.

</details>

**4. Complexity.**
A program holds a `set<int>` with 2·10^5 elements and answers 2·10^5 queries "how many elements are below x?" by `distance(s.begin(), s.lower_bound(x))`. Estimate the number of steps, and say what to use instead.

<details class="answer">
<summary>Show answer</summary>

Each `distance` walks up to 2·10^5 steps, so up to 4·10^10 steps in all, which is far too slow. If the elements do not change between queries, copy them into a sorted vector and use `lower_bound(v.begin(), v.end(), x) - v.begin()`. If they change, use the order-statistics tree in [[LNG-18.08]].

</details>

**5. Choose the neighbour.**
With `s = {10, 20, 30}` and x = 20, what are the strict neighbour below and above x?

<details class="answer">
<summary>Show answer</summary>

Below: 10 (the element before `lower_bound(20)`, which is 20). Above: 30 (`upper_bound(20)`). Stepping back from `upper_bound(20)` would give 20 itself, which is not strictly below.

</details>

**6. Design.**
Explain why the closest-pair program updates `best` with only two new gaps and not with every pair of the new number and the old numbers.

<details class="answer">
<summary>Show answer</summary>

The closest pair in a sorted set is always a pair of neighbours: if some value sat between two others, the outer pair could not be closest. After x is inserted, the only new neighbour pairs are (below, x) and (x, above). All other neighbour pairs existed before and have already been counted in `best`.

</details>

### Variants and extensions

- **Largest gap instead of smallest.** The largest gap among sorted values changes in both directions when you add a number (an insert splits one gap into two). Keep the gaps in a `multiset` and update it with `erase(find(...))`, as in [[LNG-18.02]].
- **Reverse iteration.** `rbegin()` and `rend()` walk from the largest down. `*s.rbegin()` is the largest. A reverse iterator `r` has `r.base()` pointing one element on, which confuses everybody once: test it on a small set before you use it.
- **Walking while erasing.** The pattern `it = s.erase(it)` returns the next iterator and keeps the loop going.
- **Vectors.** Everything on a vector is O(1) and `it + k` works. Only `end()` and `begin()` limits still apply.

### What to practise next

- **Drill 1:** write `around(s, x)` from memory and test it on x below, equal to and above all elements, and on an empty set.
- **Drill 2:** change the closest-pair program to print the **index** (the arrival number) of the neighbour that gave the best gap.
- **Drill 3:** run `prev-begin` and `end-deref` yourself with and without `-D_GLIBCXX_DEBUG` and write down what each prints.

### Quick recap

- A set's iterators step one element at a time. `++`, `--`, `next(it)` and `prev(it)` are cheap. `next(it, k)` and `distance` cost one step per element.
- `end()` is a buffer stop: do not read it. `begin()` has nothing before it: do not step back from it.
- Check `it != s.end()` before reading, and `it != s.begin()` before stepping back.
- For the strict neighbours of x: above is `upper_bound(x)`, below is the element before `lower_bound(x)`.
- `insert` hands back an iterator to the new element, so its neighbours are one step away.
- Add `-D_GLIBCXX_DEBUG` while practising: it turns silent iterator errors into clear messages.
