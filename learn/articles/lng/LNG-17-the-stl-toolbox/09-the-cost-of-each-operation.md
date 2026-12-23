---
id: LNG-17.09
title: "The cost of each operation"
level: L1
hard: false
prereqs: [LNG-17.08]
cues: ["cost of operations", "time budget", "operations per second", "complexity table", "constant factor", "memory per element", "set versus sorting", "map versus array", "priority_queue versus multiset", "choose a container", "10^8 steps", "memory limit"]
---

### Will it pass before you write it?

You read a problem: `n = 2 · 10^5` numbers, a time limit of one second. You have two ideas, and one uses a `set`, the other a sorted vector. Both are `O(n log n)`. Which one do you write? Do you need to write either to know whether it will pass?

First ask when the numbers arrive. If you get all of them before the questions, sort once and search the vector. If new numbers arrive between questions, inserting into the middle can shift a long row each time. A `set` avoids those shifts. The same input size can point to two different choices.

> [!picture]
> **Everyday picture: price tags in a market.** Every operation has a price tag in coins. A step on a vector costs 1 coin. A step in a tree costs a few coins more, because the shopper has to walk around the market to get it. You have a purse for the contest: the time limit, turned into coins. A good shopper adds up the prices *before* going to the stall, and does not buy what the purse cannot pay for.
>
> | In the market | In the contest |
> |---|---|
> | A coin | one simple step, roughly a nanosecond |
> | The purse | `time limit × steps per second`, about `10^8` to `10^9` |
> | A price tag: 1 coin | `v[i]`, `push_back`, `top()` |
> | A price tag: `log n` coins | `set`, `map`, `priority_queue` operations |
> | A price tag: `n` coins | `insert` in the middle of a vector, `find` in a range |
> | The same price on two tags, one stall farther away | two methods with the same big-O and different constants |
> | Bags to carry | memory: bytes per element times `n` |

![A path for choosing a container: array, sorting, hash table, tree, heap](img/choose.svg)

### The idea in plain words

Two numbers decide whether a solution passes: **how many steps** it takes, and **how much memory** it holds.

- **Steps.** Use `10^8` simple operations in one second as a first estimate. A hundred million additions to nearby array cells and a hundred million searches through a tree can take very different times. Leave a margin and measure close calls.
- **Memory.** The limit is often 256 MB. An `int` takes 4 bytes, so a vector of `10^7` numbers is 40 MB. A `set` of the same numbers does not fit.

The first number comes from the table of complexities. The second from the size of the element times the number of elements, plus the overhead of the container.

### The precise version

Use the largest `n` in the statement. The table gives candidates to check, with rough counts before you account for the work inside each step.

| Input size | Candidate method | Estimated work |
|---:|---|---:|
| 10 | all arrangements, `n!` | `3.6 · 10^6` |
| 20 | all subsets, `2^n` | `10^6` (times `n`) |
| 500 | three nested loops, `n³` | `1.25 · 10^8`, risky in one second |
| 5,000 | two nested loops, `n²` | `2.5 · 10^7` |
| 200,000 | `n log n`: sort, set, heap | `3.5 · 10^6` (times the constant) |
| 10^6 – 10^7 | `n`: one pass, an array | `10^7` |

Next, the operations of the toolbox:

| Container | Add | Find | Remove | Smallest or largest | Memory per element |
|---|---|---|---|---|---:|
| `vector` | `O(1)` amortised at the end, `O(n)` in the middle | `O(n)` or `O(log n)` if sorted | `O(1)` at the end, `O(n)` elsewhere | `O(n)` or `O(1)` if sorted | 4 bytes per `int` slot |
| `deque` | `O(1)` at both ends | `O(n)` | `O(1)` at both ends | `O(n)` | about 4 bytes |
| `string` | `O(1)` amortised per appended character | up to `O(n · m)` for a pattern of length `m` | `O(1)` at the end | `O(n)` | 1 byte per character |
| `set`, `map` | `O(log n)` | `O(log n)` | `O(log n)` | `O(1)` by key | about 40 bytes |
| `multiset` | `O(log n)` | `O(log n)` | `O(log n + k)` by value for `k` copies | `O(1)` | about 40 bytes |
| `unordered_set`, `unordered_map` | `O(1)` average | `O(1)` average | `O(1)` average | `O(n)` | about 43 bytes |
| `priority_queue` | `O(log n)` amortised with a vector | not offered | `O(log n)`, top only | `O(1)` for the chosen end only | about 4 bytes |
| `stack`, `queue` | `O(1)` | not offered | `O(1)`, ends only | not offered | about 4 bytes |
| plain array indexed by the key | `O(1)` | `O(1)` | `O(1)` | `O(U)` for a scan of U slots | 4 bytes per slot (`int`) |

If a map stores player IDs as keys and scores as values, `begin()` gives the smallest ID. Finding the smallest score still takes a scan unless you keep a separate index. Similarly, a max-heap exposes only the largest element directly.

The memory column was measured, not guessed. This program asks for `100,000` numbers in five containers, and counts the bytes requested from the system:

{{trace: LNG-17/memory.trace.md}}

A `set<int>` takes ten times the memory of a `vector<int>`: each element sits in its own node, with three pointers and a colour flag. The system adds its own overhead to every small block, so the real figure is higher. A `deque<int>` is almost as small as a vector. This explains the rule of thumb: **a** `set` **or** `map` **with more than about five million entries is a memory risk under 256 MB.**

### What the same big-O hides

Now the experiments. The program below does three comparisons with a million random numbers, and prints the seconds on this machine:

{{code: LNG-17/costs.run.md}}

Read the three tables.

**1. Common elements of two lists.** Counting how many numbers of list `b` occur in list `a` was done with a `set`, with an `unordered_set`, and by sorting both lists and walking through them. All three are `n log n` or better, and the times differ a great deal. The `set` is the slowest, about ten times slower than the sorted walk. The hash table is about two and a half times slower than the sorted walk. The experiments in the *Competitive Programmer's Handbook* and in *Guide to Competitive Programming* show the same order: sorting first beats a set.

**2. The most frequent value, with values below a million.** The ordered `map` is the slowest, the `unordered_map` about five times faster, and a plain **array** is faster than both by a wide margin: the time rounds to zero. When the keys are small integers, use an array.

**3. Repeatedly "take the smallest, add a new number".** A `multiset` needs more than ten times as long as a `priority_queue`. Both cost `O(log n)` per step. The heap is a flat array that is mostly read in order, and the tree is a chain of separate nodes in scattered memory.

**4. Using the wrong function on the right container.** Section [[LNG-17.04]] showed the general `lower_bound` on a `set`. The same job with the member function and with the free function, for ten thousand queries:

{{code: LNG-17/lower-slow.run.md}}

The free function on a set is thousands of times slower. This is a difference in the *step count*, not only in the constant.

The common cause of the first three differences is **memory access**. A computer is fast when it reads data that lie next to each other, and slow when each step jumps to a faraway place. Sorting walks along arrays. A tree or a hash chain follows pointers, and each pointer may lead to a part of memory that is not in the fast cache.

> [!why]
> **Why a pointer-chasing method loses by a factor of ten.** The processor has a small, very fast memory, the *cache*, and a large, slow one, the main memory. A read from the cache costs a few cycles. A read from main memory costs a hundred or more. When you walk through a vector, the next element is nearly always in the cache already, because the processor fetches a whole *line* of 64 bytes at a time. When you follow a pointer to a tree node, the node was allocated at some earlier time and lies somewhere else, so the read often goes to main memory. A `set` of a million numbers does about 20 such reads for each lookup. Big-O counts steps and gives each step the same weight, so it does not see this. In the model of a *constant factor*, the set has a factor ten times larger than the sorted vector. That does not mean that sets are bad: they do jobs that a sorted vector cannot do, such as keeping the order while elements come and go.

### Example 1: the right container for a lookup problem

*Problem:* you get `2 · 10^5` queries, each of the form "has the number `x` been seen before?", and then you add `x`. The numbers are up to `10^9`.

- **Array.** `10^9` places is 4 GB for ints or 125 MB as bits. Too large for ints, possible as a `bitset<10^9>` but wasteful.
- **Ordered set.** A rough count is `2 · 10^5 · 20 = 4 · 10^6` comparisons for insertion with a check for an existing key. At about 40 bytes per node, the nodes request around 8 MB before allocator overhead.
- **Hash set.** Expected constant time per insertion makes this attractive for exact matches. Many collisions can slow it down. You do not get a worst-case time guarantee from a mixing hash.
- **Sorting.** If all queries are available together, sort `(value, position)` pairs. In each block of equal values, only the first position gets “no”. Write each answer back to its original position.

Try `7, 2, 7, 7`. Sorting gives `(2, 1), (7, 0), (7, 2), (7, 3)`. The answers in input order are `no, no, yes, yes`. If you have to reply before seeing the next number, this sorting plan is unavailable. Choose a set that you can update as you go.

### Example 2: frequencies of small keys

*Problem:* `n = 10^6` numbers, each between `1` and `10^5`. Print how many times each value occurs.

An array `count[100001]`, and one pass: `10^6` steps, `400 KB`. A `map` also works, with `10^6 · 17` steps and about `4 MB`, ten to a hundred times slower, but it would still pass. The array is shorter, too. When the range of keys is small enough to allocate, the array is the answer.

### Example 3: the smallest, again and again

*Problem:* you hold `n = 10^5` tasks with costs. Repeat `n` times: take the cheapest task, and push a new task whose cost depends on the one you took. Total steps with a `priority_queue`: `n · 2 · log n = 3.4 · 10^6`. With a `multiset`, the same count of steps and a larger constant. With a sorted vector and an insert in each round: `n²/2 = 5 · 10^9` moves. Too slow.

The three options have the prices `log n`, `log n` and `n` per round. Add the constants for the real run, and the heap wins.

### What it costs to be wrong

An estimate that is too hopeful ends in "time limit exceeded", and an estimate that is too careful ends in a solution that is longer than necessary. A few anchor points, from this machine, for one million elements:

- sort: about `0.1` seconds;
- one million `set` inserts and lookups together: about one second;
- one million `unordered_map` updates: about a tenth of a second;
- one million `priority_queue` push/pop pairs: under a tenth of a second.

Another machine will differ by a factor of two or three, but not by ten. Use them as anchors, and remember that the judge may be slower than your laptop.

### Where the picture breaks

A market price is a fixed number. The cost of an operation is not: it depends on the data. A hash table is cheap on random keys and very costly on keys that are chosen to collide ([[LNG-17.05]]). A vector `push_back` is cheap, except for the one that reallocates. And a `find` on a string takes longer when the text and the pattern have long common parts.

Also, the picture counts only time. A method with a small step count can still fail on memory, and the memory is often the stricter limit for trees and maps.

### Common mistakes

> [!watch]
> **Trusting big-O alone.** Symptom: a solution of the right complexity gets time limit exceeded. Cause: a large constant factor (`set`, `map`, `unordered_map` with `10^6` or more operations, heavy string copying). Fix: replace the structure by an array, a sorted vector or a heap, if the problem allows.

> [!watch]
> **A** `map` **or** `set` **of ten million entries.** Symptom: memory limit exceeded, mostly on the largest test. Cause: about 40 bytes plus system overhead per entry. Fix: sort a vector, or use arrays.

> [!watch]
> **Not computing the budget first.** Symptom: you code a method that cannot work, such as `n²` for `n = 2 · 10^5`. Cause: no estimate. Fix: write the estimate next to the constraints before the first line of code.

> [!watch]
> **An** `insert` **or** `erase(begin())` **inside a loop.** Symptom: `n²` behaviour on a vector. Cause: each call shifts the elements. Fix: a deque, a different order of work, or one `erase`–`remove` at the end.

> [!watch]
> **A hash table without the thought of an attack.** Symptom: accepted in practice, time limit in the hack phase. Cause: the identity hash ([[LNG-17.05]]). Fix: a mixing hash or an ordered map.

> [!watch]
> `endl` **or** `cin` **without speed-up in a loop of** `10^6` **lines.** Symptom: a correct program that is slow only in input and output. Cause: flushing and synchronisation, not the container. Fix: `ios::sync_with_stdio(false); cin.tie(nullptr);` and `"\n"` ([[LNG-03]]).

> [!watch] **Counting only the outer loop.** Symptom: a "linear" program needs minutes. Cause: a cheap-looking call inside the loop hides another one: `count(v.begin(), v.end(), x)`, `s.substr(i)`, or passing a vector by value copies or walks through everything. Fix: write the cost beside each call in the loop, and multiply.


### Check yourself

1. **Q1:** About how many simple steps fit in a time limit of two seconds?

<details class="answer">
<summary>Show answer</summary>

About `2 · 10^8` simple steps at our rough rate. If each step compares long strings or allocates a node, budget fewer.

</details>

2. **Q2:** Why is a sorted walk faster than a `set` lookup, though both are `O(n log n)` for a million numbers?

<details class="answer">
<summary>Show answer</summary>

Sorting reads neighbouring elements in memory, which the cache serves quickly. A tree follows pointers to nodes scattered in memory, and many reads go to the slow main memory. The big-O does not show this difference.

</details>

3. **Q3:** For `n = 3 · 10^6` numbers, can you keep them in a `set<int>` under 256 MB?

<details class="answer">
<summary>Show answer</summary>

Roughly: `3 · 10^6 · 40 = 120 MB` requested, and the system overhead raises it, perhaps to 180 MB. It fits, but with little room. For `10^7` it does not fit.

</details>

4. **Q4:** The keys are numbers up to `10^6`. Which structure is fastest for counting them?

<details class="answer">
<summary>Show answer</summary>

A plain array of size `10^6 + 1`. It beats `map` and `unordered_map` by a wide margin.

</details>

5. **Q5:** Which is cheaper for repeated "give me the smallest": `multiset` or `priority_queue`?

<details class="answer">
<summary>Show answer</summary>

The `priority_queue`. Both are `O(log n)` per step, but the heap is more than ten times faster in the experiment, and it uses less memory.

</details>

**5.** 6. **Q6:** A loop runs `10^5` times and calls `count(v.begin(), v.end(), x)` on a vector of `10^5` elements. How many steps is that, and how do you avoid it?

<details class="answer">
<summary>Answer</summary>

About `10^10`, because each call walks through the whole vector. Count all values once in a map or a sorted vector. After that each question costs about 17 steps.

</details>

### Variants and extensions

- **More constant-factor work.** Fast input and output, `reserve`, avoiding copies, and the layout of memory are the topic of [[LNG-20]].
- **Bitsets.** `bitset<N>` stores `N` flags in `N/8` bytes and does `64` operations per step. It is the next tool when a boolean array does not fit.
- **Fenwick trees and segment trees.** When a problem needs ranks, prefix sums with updates, or range queries, a `set` is the wrong tool and these are right ([[DS-07]], [[DS-08]]).
- **Offline methods.** If all queries are given at the start, sorting and sweeping often replaces a tree entirely ([[DS-14]]).
- **Measure on your own machine.** The programs in this topic are short. Run them with your own compiler and compare.
- `LNG-18`. STL mastery returns to all of these containers with custom comparators, hashes, and further traps ([[LNG-18]]).

### What to practise next

- **Drill 1:** for each of `n = 10^3, 10^5, 10^6, 10^7`, write down which of the containers of this topic would pass in one second for `n` inserts and `n` lookups.
- **Drill 2:** run `costs.cpp` on your machine, and write the ratios between the three methods in each table.
- **Drill 3:** solve practice problems 01 to 04 and state, for each, the budget you computed before you wrote the code.

### Quick recap

- Use `10^8` simple steps per second as an estimate. Check what each step does, then check the memory separately.
- Reading an array slot or a heap top takes `O(1)`. Changing the heap takes `O(log n)` comparisons. Inserting in the middle of a vector can move `O(n)` elements.
- Memory per element: vector and array 4 bytes, `set` and `map` about 40, `unordered_map` about 43.
- With equal big-O, arrays and sorting beat hash tables, which beat trees, by factors of three to ten each.
- A heap beats a multiset for "smallest again and again".
- A `set` or `map` of ten million entries will not fit in 256 MB.
