---
id: DP-07.07
title: "Hash maps as memo tables"
level: L5
hard: false
prereqs: [DP-07.06]
cues: ["memo with unordered_map", "state space is huge but only few states are reached", "divide by two recursion up to 1e9", "pair of parameters as a key", "custom hash for unordered_map", "reusing memo across test cases", "memoisation when the array does not fit"]
---
> [!story] Sending a load of parcels
> A courier has n parcels. Sending them in one van costs n·n, because a heavier van costs much more. Or the load is split into two halves, ⌊n/2⌋ and the rest, each handled the same way, and you pay a fee for the extra van. What is the cheapest total for n = 10^9?
>
> An array `cost[1..10^9]` of `long long` would need 8 GB. Yet the recursion visits only a few dozen different loads.

[[DP-01.02]] introduced memoisation: remember answers in a table. A table needs one cell for every possible state. A **hash map** needs cells only for the states you visit.

### The picture: a visitors' book, not a hotel with every room

> [!picture] Write a line only for guests who arrive
> A hotel could build a room for every possible guest number. Instead the desk keeps a book and writes a line only when a guest arrives. To check whether someone is here, you look them up by number.
>
> | At the desk | In the program |
> |---|---|
> | a guest's number | the state |
> | a line in the book | a key with its value |
> | looking up a name | `memo.find(state)` |
> | writing a new line | `memo[state] = answer` |
> | a guest with no line | not computed yet |
>
> The picture has limits. They are listed under "Where the picture breaks".

![A tree of loads starting at 37: 18 and 19, then 9 and 10, then 4 and 5, then 2 and 3, with shared sizes highlighted.](img/07.svg)

### The idea in plain words

Write the recursion as if every answer could be computed freely. Before computing, check the map. After computing, store the result. The map only holds states that were reached, so memory follows the work, not the size of the numbers.

### A tiny example by hand

Fee 20 and load 37. The program recorded every size it stored.

> [!pause] Predict
> Halving 37 gives 18 and 19. Halving those gives which sizes?
>
> <details class="answer">
> <summary>Two halves each</summary>
>
> 18 gives 9 and 9. 19 gives 9 and 10. So only 9 and 10 are new.
>
> </details>

{{trace: DP-07/07.trace.md}}

Only nine sizes were stored. Without the memo, size 9 would be solved three separate times, with all its children again.

### The precise version

$$f(1) = 1, \qquad f(n) = \min\Big(n^2,\; fee + f(\lfloor n/2 \rfloor) + f(n - \lfloor n/2 \rfloor)\Big)$$

In words: either send the load as one van, or pay the fee and solve both halves. A single parcel costs 1.

```pseudo
cheapest(n):
    if n = 1: return 1
    if n in memo: return memo[n]
    result ← min(n·n, fee + cheapest(n/2) + cheapest(n − n/2))
    memo[n] ← result
    return result
```

### Why it works

**The reason in one breath:** each state is computed from strictly smaller states, and once stored it never changes.

**Termination.** Both halves are smaller than n for n ≥ 2, so the recursion reaches 1.

**Correctness.** By induction on n. Assume every load below n is right. The only choices for n are one van or a split into those two halves, so the minimum of the two is right. Storing it keeps the claim.

**Why there are so few states.** At depth d every load is either ⌊n / 2^d⌋ or one more. Halving the two values {m, m + 1} again produces only two values. So there are at most two per level and about 2·log₂ n states in all.

### What it costs

Measured with a fee of 20: load 1,000 stores 15 sizes, load 10^6 stores 32, and load 10^9 stores 49. Each is O(1) expected work in a hash map. Depth is about 30, so recursion is safe.

The value n·n reaches 10^18, which fits in `long long` (about 9.2·10^18). Computing it in `int` is a classic bug.

### The code

{{code: DP-07/07.cpp region=main}}

The `find` call returns an iterator, so a state is looked up once. The result is stored **after** the recursive calls. The fee is read once, before any query, so every stored answer is still valid for later queries.

### Top-down or bottom-up?

For this problem, a bottom-up loop over 1 to n is impossible: it would visit a billion loads to use forty-nine. The recursion chooses the states for you. That is the strongest case for memoisation.

You could also list the needed states first. Start at n, add both halves, and continue downwards level by level. Then compute from small to large. It gives the same answers with no recursion, at the cost of more code. When the reachable set is hard to describe, let the recursion find it.

A related trick for array memos uses a **stamp**, so that many test cases need no clearing:

```pseudo
stamp ← array of zeros, value ← array
for test from 1 to T:
    to read state s:   known only if stamp[s] = test
    to write state s:  value[s] ← answer, stamp[s] ← test
```

A cell written by an earlier test has an old stamp, so it counts as empty. Each test then pays only for the states it touches.

### Choosing the container

- `vector` when the state is a small integer. Fastest, no hashing.
- `map` when keys need order, or safety against bad inputs matters. O(log k) per operation.
- `unordered_map` for expected O(1) with integer keys. It has two traps from [[LNG-18.06]]: chosen inputs can make all keys collide, and rehashing costs time. `memo.reserve(expected)` helps with the second.
- A **sorted vector with binary search** when the states are known before you start.

CP4's advice is worth keeping: reach for a map only after the compact state (the previous section) has failed. A large constant factor can turn a correct method into a timeout.

### Two numbers in one key

`unordered_map` has no built-in hash for a pair. Pack the pair into one 64-bit number. Each part must fit in its share of the bits, or two different pairs will collide.

{{code: DP-07/07p.cpp region=hash}}

The scrambling function mixes every input bit into every output bit, so structured keys spread out. The keys (1, 2) and (2, 1) stay different because the item is in the high half.

For three parameters with ranges up to 2,000 each, `idx·2000·2000 + b·2000 + c` is a safe key: it is below 8·10^9 and fits easily in 64 bits.

### Example problem E1: many test cases, different fees

**Statement.** Each test case gives its own fee and a load. Answer all of them.

**The trap.** The memo from one test holds answers for **that** fee. Using it for the next test gives wrong numbers. A small program shows it: the load 8 costs 64 with fee 100. Then with fee 0 and the old memo it still says 64. After `memo.clear()` it says 8, which is right.

**Choices.** (1) Clear the map between tests. It costs only the entries it holds. (2) Add the fee to the key, if fees repeat often. (3) For an array memo, do not refill the whole array for every test. Keep a second array `stamp` with the number of the test that last wrote each cell, and treat a cell as empty when `stamp[s] != test`. Filling a 2,000 × 2,000 table 200 times costs 8·10^8 writes; stamping costs nothing extra.

**The rule to remember:** a memo is valid only while every input the recurrence reads stays unchanged.

### Worked example: why so few states?

Let `T(n)` depend on `T(n/2)`, `T(n/3)` and `T(n/5)`, all rounded down. For `n = 10^12` this looks like a huge tree of calls. But rounding down twice is the same as rounding down once: `(n/2)/3 = n/6`. So every state has the form `n / (2^a · 3^b · 5^c)`, and the order of the divisions does not matter.

For `n = 100` the states are `100, 50, 33, 25, 20, 16, 12, 11, 10, 8, 6, 5, 4, 3, 2, 1, 0`. For example 16 is reached as `100/2/3` and as `100/3/2`.

| `n` | different states |
|:---|---:|
| 100 | 17 |
| `10^6` | 256 |
| `10^12` | 2,013 |
| `10^18` | 7,254 |

So the memo stays tiny, even for `10^18`. **Count the states before you fear them.** Estimate how many different arguments can appear, not how large they are.

The opposite also happens. If a call uses `n - 1` as well as `n/2`, for example `T(n) = min(T(n-1), T(n/2)) + 1`, all numbers from 1 to `n` appear. Then a hash map helps nothing, and you need an idea such as "for even `n` always halve".

### Three questions before you use a hash map

1. **How many states are really reached?** If more than about a tenth of all possible ones, an array is faster and needs less memory. An entry in `unordered_map` costs about 40 to 60 bytes, one in an array 8.
2. **Can the key be built without collisions?** Two different states with the same key give wrong answers that no small test shows.
3. **Is the state in its simplest form?** If the order of three piles does not matter, sort them first. That can cut the number of states by a factor of six.

### Where the picture breaks

- **A guest book finds a line in one step on average, not always.** Bad keys can make lookups slow.
- **A book keeps its order.** A hash map does not. Use `map` if you need the next larger state.
- **Writing is free at a desk.** In C++ `memo[key]` creates an entry even when you only wanted to read. Use `find` or `count` to look.
- **The book has no limit.** A problem with 10^7 distinct states will still run out of memory.

### Mistakes and misconceptions

> [!watch] Storing only one option
> Writing `memo[n] = split` while returning the minimum makes the second request wrong. With fee 100 and query 2 asked twice, the answers are 4 then 102.

> [!watch] Halving twice
> Using `n/2` for both halves loses a parcel. Load 3 with fee 0 gives 2 instead of 3.

> [!watch] The square in an `int`
> For 10^5 parcels and a fee of 10^9, the program printed −2589934592 instead of 5500000000. Already 50,000² = 2.5·10^9 turns negative in an `int`, and such a "cheap" half wins the minimum. Make `n` a `long long` before multiplying.

> [!watch] A base case that is too wide
> Returning n for n ≤ 2 gives 2 for load 2 with fee 100, but the true cost is 4.

> [!watch] Forgetting the single van
> For 2 parcels and a fee of 50, always splitting costs `50 + 1 + 1 = 52`. One van costs `2 · 2 = 4`. The recursion must compare both ways at **every** size, not only at the bottom.

> [!watch] Reusing a memo after the fee changes
> As above: 64 where 8 is right. Clear the map or key by fee.

> [!watch] Reading with `[]`
> `if (memo[n] != 0)` inserts a zero for every state you ask about. The map grows with questions, and a state whose true value is 0 is recomputed forever.

### Check yourself

**1. Count the states.**
How many distinct loads can appear below n = 64 when halving?

<details class="answer">
<summary>Halves of a power of two are equal</summary>

64, 32, 16, 8, 4, 2, 1: seven. Every split is exact.

</details>

**2. Predict.**
Fee 0, load 5.

<details class="answer">
<summary>Free splitting</summary>

5. Splitting is free, so go down to single parcels, and each costs `1 · 1`.

</details>

**3. Why** `find` **rather than** `count` **then** `[]`**?**

<details class="answer">
<summary>Count the lookups</summary>

`find` does one lookup and gives the value. The other does two.

</details>

**4. Pack a key.**
State (row, column) with both below 10^6.

<details class="answer">
<summary>Multiply by a number above the column range</summary>

`row · 1,000,000 + column`, stored in a 64-bit integer. The largest key is almost 10^12, too much for an `int`.

</details>

**5. Find the bug.**
A key is `item * 1000 + room` with room up to 5,000.

<details class="answer">
<summary>Two states, one key</summary>

(1, 0) and (0, 1000) collide. The multiplier must exceed the largest room.

</details>

**6. Explain it back.**
When is a hash map a better memo than an array?

<details class="answer">
<summary>Compare visited with possible</summary>

When the range of possible states is far larger than the number visited, and each lookup cost is affordable.

</details>

### Change one thing

Let the halves be three thirds instead: ⌊n/3⌋, ⌊(n + 1)/3⌋ and ⌊(n + 2)/3⌋. The memo still works. Count how many distinct loads now appear at one depth. They are still a handful of neighbouring numbers, so the map stays small. Now try splitting into ⌊n/2⌋ and ⌊n/3⌋ at once. The states become all the values ⌊n / (2^a · 3^b)⌋, about the square of the old count. It is still tiny for 10^9, but no longer a straight line.

You now have the whole toolbox of this topic. The frame page gathers it into a single route: [[DP-07]].
