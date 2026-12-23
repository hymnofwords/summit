---
id: SRC-01.05
title: "All permutations (next_permutation, n ≤ 10)"
level: L2
hard: false
prereqs: [SRC-01.04]
cues: ["all permutations", "next_permutation", "orders of items", "n factorial", "n at most 10", "visiting order", "shortest tour", "fix the first element", "used array", "recursion with undo", "duplicates and next_permutation", "seating arrangement", "generate and test"]
---

### When the order is the answer

In a subset problem you choose *which* items. In a permutation problem you choose **the order**: the order to visit towns, the order to run jobs, the order to seat guests in a row. Every item is used exactly once, and the candidates are all the ways to arrange them.

For `n` distinct items the count of arrangements is `n!`, which grows faster than anything else in this article. It is `3,628,800` for `n = 10`, and `479,001,600` for `n = 12`, so complete search over orders is a tool for `n` up to about 10. That small limit is a clue in the statement: when you read `n ≤ 8` or `n ≤ 10` together with a question about an order, a search over permutations is almost certainly what the setter has in mind.

C++ makes the loop easy, since the standard library has a function that steps from one order to the next. This section shows that function, the recursive way to do the same, and the habits that keep the search correct and fast enough.

> [!picture]
> **Everyday picture: lining people up for a photo.** Three friends, A, B and C, stand in front of a camera. The photographer tries every line-up: *A, B, C*, then *A, C, B*, then *B, A, C*, and so on. After the six line-ups, there are no more, because the first place can be filled in three ways, the second in two, and the third in one: `3 × 2 × 1 = 6`. With four friends it would be `4 × 3 × 2 × 1 = 24`. The photographer follows a fixed routine, so that no line-up is missed and none is repeated.
>
> | At the photo | In the search |
> |---|---|
> | a line-up | one **permutation**: an order of all the items |
> | choosing who stands first, second, third | the **recursion**, one place at a time |
> | a friend who is already in the line | an item marked `used` |
> | the photographer's fixed routine | `next_permutation`: the next order in dictionary order |
> | three friends, six line-ups | `n!` for `n = 3` |
> | a rule such as "A and B may not stand together" | the **test**, or a prune |

![Six boxes show the six line-ups of three people A, B and C in the order ABC, ACB, BAC, BCA, CAB, CBA.](img/lineup.svg)

### The idea in plain words

There are two ways to run through all orders, and a third idea for trimming them.

**Method 1: recursion with a** `used` **mark.** Fill the places from left to right. For each place, try every item that is not yet used: mark it used, put it in the place, recurse to fill the next place, then undo both changes. When all places are filled, the order is complete.

**Method 2:** `next_permutation`. Start with the items sorted, and call `next_permutation` in a loop. Each call rearranges the vector into the next order in dictionary order, and after the last one it restores the smallest order and returns `false`. Equal values produce distinct value sequences only. Starting from `1 1 2` gives `112`, `121` and `211`. Permute indices instead if the two copies need separate identities. The standard shape is a `do … while`, because the starting order must be processed before the first call.

**The trimming idea: fix what you can.** If the problem does not care where the cycle starts (a round trip), put one item first and permute the other `n − 1`. That divides the count by `n`, from `n!` to `(n − 1)!`.

### The precise version

Method 1. `order` is the partial arrangement and `used[i]` says whether item `i` is in it:

{{code: SRC-01/perms.cpp region=perms-recursive}}

The structure is the same as for subsets. The two lines after the recursive call are the undo, and each item is tried at the place only if it is not used.

Method 2. Sort first, then loop:

{{code: SRC-01/perms.cpp region=perms-next}}

The sort is **not optional**. `next_permutation` goes from the current order to the next larger one, and returns `false` when the current order is the largest. If you start in the middle, you only see the orders from there to the end, and you miss all the ones before.

Here is the output for three items, side by side:

{{trace: SRC-01/perms.trace.md}}

The two columns agree row by row. This is no accident: the recursion tries the items in increasing order at each place, which is exactly dictionary order. The program asserts that the two methods give identical sequences for every `n` from 0 to 7.

Choose between them by convenience. `next_permutation` is the shortest to write when you only need to *test* each order. Recursion is better when you want to **prune**, or carry a running value, or when the items are not a simple list.

### Example 1 · The shortest round trip

A delivery driver starts at city 0, visits every other city exactly once, and returns to city 0. The distances between cities are known. The question is the shortest total length. The candidates are the orders in which to visit cities `1` to `n − 1`; city 0 is always first, so the count is `(n − 1)!`, not `n!`.

{{code: SRC-01/perms.cpp region=tour}}

The vector `order` holds the cities `1, 2, …, n − 1` and `next_permutation` runs through all their orders. The length of a trip is the first leg from city 0, the legs between consecutive cities, and the last leg back. For four cities the trace above lists all `3! = 6` trips: the shortest, of length 23, appears twice (once as `0 1 3 2 0` and once as `0 2 3 1 0`, which is the same loop driven the other way round). With `n = 10` the search has `9! = 362,880` trips, each costing about `n` steps to measure: under 4 million steps, instantly.

Two small details. The matrix gives the distance from `i` to `j`, and the code uses `d[order[i]][order[i + 1]]`, so **a position in the order is an index into** `order`**, and the city is** `order[position]`. Mixing the two is a common slip. And the best value starts as `LLONG_MAX`, with `min` as the update, as in [[SRC-01.01]].

### Example 2 · Equal items

What if the items are not all different? Take the three numbers `1, 1, 2`. Written as positions there are `3! = 6` orders, but as *values* only three are different: `1 1 2`, `1 2 1` and `2 1 1`.

`next_permutation` compares values, so it produces each **different** order once and stops after three. The recursive method above treats the two ones as two separate items and produces six orders, with each different order appearing twice. The program prints both counts:

- `next_permutation` on `1 1 2` gives 3 orders, `[1 1 2] [1 2 1] [2 1 1]`.
- The recursion on three distinguishable items gives 6.

Which one you want depends on the question. *How many different words can be made from these letters* wants the distinct orders, and `next_permutation` handles it with no extra code. *How many ways can three distinguishable people be arranged* wants all six. Read the statement, and if you need distinct orders from a recursion, sort the items and skip an item when it equals the previous one at the same place.

### Example 3 · Rules about neighbours, and pruning

An order often has to satisfy rules. Eight guests sit in a row and certain pairs refuse to sit next to each other. How many seatings work?

Version 1 generates every order and tests it. Version 2 builds the row from the left and refuses a neighbour who is disliked, which is a **prune** on partial orders:

{{code: SRC-01/perms.cpp region=seatings}}

For eight people and six disliked pairs, both versions find the same number of good rows: 7,160 out of 40,320. The version that builds the row visits about 25 thousand nodes, and the version that tests complete orders looks at all 40,320, each with its own test. The saving is modest here because only six pairs are forbidden. With more rules the saving grows, since a bad prefix cuts off all the orders that start with it.

The general lesson is the same as for subsets: **if a rule can be checked on a partial order, check it as soon as possible**, and every order that starts with a bad prefix disappears without being generated. Make sure the early check is exact: it must only reject a prefix that no completion can repair. A rule about adjacent people is safe to check as soon as both are placed.

> [!why]
> **Why** `n!` **and why** `next_permutation` **is exact.** The first place can be filled by any of `n` distinct items. For each of those, the second place can be filled by any of the remaining `n − 1`, and so on down to one choice for the last place. The choices multiply: `n × (n − 1) × … × 1 = n!`. `next_permutation` visits them in dictionary order, which means that it finds the rightmost place where the order can be increased, increases it by the smallest possible step, and then arranges the tail in its smallest possible order. Since every order has exactly one next order in this ranking, starting at the smallest and stepping until none is left visits every order once. The same reasoning is why the recursion, trying items in increasing order at each place, gives the same sequence.

### What it costs

The number of orders of distinct items is `n!`, and the cost of the test comes on top:

| `n` | orders | with a test of `n` steps | fits one second |
|---:|---:|---:|:---:|
| 8 | 40,320 | 3·10⁵ | yes |
| 9 | 362,880 | 3·10⁶ | yes |
| 10 | 3,628,800 | 3.6·10⁷ | yes |
| 11 | 39,916,800 | 4.4·10⁸ | no |
| 12 | 479,001,600 | 5.7·10⁹ | no |

These come from the table in [[SRC-01.02]]. The place where a round trip can fix the first city turns `n = 11` into `10!` orders, which fits again. So a statement with `n ≤ 11` and a cycle is often still a permutation search, and a statement with `n ≤ 11` and a path with a free start is borderline.

The memory is small: one vector for the order and one for `used`. Do not store all the orders.

### Where the picture breaks

The photograph is a good picture of the count, and it differs from a search in four ways:

- **Friends are all different.** Values in a vector may repeat, and then `next_permutation` and the recursion disagree about what counts as different.
- **A photographer sees the whole line at once.** A recursive search sees a partial order. That is a feature when you prune, and a trap when a rule needs the whole order.
- **Six line-ups can all be looked at.** `n = 10` has 3.6 million, and `n = 15` has a million million. The picture hides how fast the count grows.
- **A line-up has no direction.** A round trip has a start and a direction, so the order and its reverse can be the same cycle, and fixing the first city does not remove that factor of two.

### Common mistakes

> [!watch]
> **Not sorting before** `next_permutation`. Symptom: some orders are never visited and the answer is wrong. Cause: the vector started in the middle of the sequence. Fix: sort first, or start from `iota`.

> [!watch]
> **Using** `while` **instead of** `do … while`. Symptom: the first order is skipped. Cause: `while (next_permutation(...))` moves on before the first test. Fix: process the order, then call `next_permutation` in the condition of a `do … while`.

> [!watch]
> **Forgetting the undo in the recursion.** Symptom: `used` stays set, and later branches find fewer items than they should. Cause: no reset after the recursive call. Fix: pair every `used[i] = true` with `used[i] = false`, and every `push_back` with `pop_back`.

> [!watch]
> **Mixing up position and item.** Symptom: wrong distances or wrong rule checks. Cause: indexing a matrix with the place number instead of the item in that place. Fix: write `order[i]` every time you mean the item, and name the loop variable `place`.

> [!watch]
> **Counting rotations of the same tour.** For a round trip with no preferred starting city, each cycle appears `n` times among the `n!` orders. Fix one city first to leave `(n − 1)!` orders. Reversing the direction can change the cost, so keep both directions unless symmetry is guaranteed.

> [!watch]
> **Large** `n` **by habit.** Symptom: *Time limit exceeded* at `n = 12`. Cause: not counting first ([[SRC-01.02]]). Fix: `n!` times the test cost, against `10⁸`.

> [!watch]
> **Permuting the values when you need the positions.** Symptom: you know the best order of the values, but the task wants the numbers of the people. Cause: `next_permutation` moves the values themselves, and the original places are lost. Fix: permute the list `0, 1, …, n − 1`, and look up the values with it.

### Check yourself

1. **Q1:** How many orders do four items have, and how many if the first is fixed?

<details class="answer">
<summary>Show answer</summary>

`4! = 24`. With the first one fixed, three items are left, and that makes `3! = 6`.

</details>

2. **Q2:** What does `next_permutation` return, and when?

<details class="answer">
<summary>Show answer</summary>

It returns `true` and rearranges the vector into the next order in dictionary order. It returns `false` when the vector was already the last (largest) order, and the vector is then reset to the smallest order.

</details>

3. **Q3:** For the items `2 2 3`, how many orders does `next_permutation` produce starting from sorted order?

<details class="answer">
<summary>Show answer</summary>

Three: `2 2 3`, `2 3 2`, `3 2 2`. It treats equal values as the same, so each different order appears once.

</details>

4. **Q4:** Why must the vector be sorted before the first call?

<details class="answer">
<summary>Show answer</summary>

`next_permutation` only moves forward in dictionary order. From a middle order, it would never visit the orders that come earlier.

</details>

5. **Q5:** In the seating problem, why is checking the neighbour as soon as a person is placed a safe prune?

<details class="answer">
<summary>Show answer</summary>

The rule is about two people sitting next to each other. Once both are placed and they dislike each other, no way of seating the rest can change that, so every completion of this prefix is bad.

</details>

6. **Q6:** What does `next_permutation` make of `1 3 2`?

<details class="answer">
<summary>Answer</summary>

`2 1 3`. No order that starts with 1 is left, so the first place grows to 2, and the rest starts again in the smallest order.

</details>

### Variants and extensions

- **Assignment of jobs to workers.** Each order is a matching: place `i` of the permutation is the job given to worker `i`.
- **Permutations of part of the items.** Choose `k` of `n` in order: stop the recursion at depth `k` (count `n!/(n−k)!`).
- **The previous order.** `prev_permutation` goes backwards, and can visit the orders from the largest down.
- **Ranking and unranking.** Finding the `k`-th order directly, without generating the earlier ones (a later article).
- **Cycles in a permutation.** A permutation as a function and its cycles is a different topic from enumerating them.
- **Dynamic programming over subsets.** When `n` is 15 to 20, the Travelling Salesman problem can be solved with a table over subsets instead of all orders (a later article).

### What to practise next

- **Drill 1:** write both methods for `n = 4` and print the 24 orders. Check that they agree.
- **Drill 2:** solve the shortest round trip for `n = 9` random cities and time it, then fix the first city and compare.
- **Drill 3:** count the seatings of 8 people with 10 disliked pairs by both versions, and compare the number of nodes visited.

### Quick recap

- Permutations are the candidates when the **order** is the answer. There are `n!` of them, so `n` is about 10 at most.
- `next_permutation` on a sorted vector, in a `do … while`, visits each different order once.
- The recursion with `used` and an undo visits the same orders in the same sequence, and can prune.
- Equal items: `next_permutation` skips repeats, the plain recursion does not.
- Fix the first item of a cycle to turn `n!` into `(n − 1)!`.
- Check rules on a partial order as early as it is safe to do so.
