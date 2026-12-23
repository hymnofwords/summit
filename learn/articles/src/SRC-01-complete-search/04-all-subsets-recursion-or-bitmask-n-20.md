---
id: SRC-01.04
title: "All subsets (recursion or bitmask, n ≤ 20)"
level: L2
hard: false
prereqs: [SRC-01.03]
cues: ["all subsets", "subset enumeration", "bitmask", "recursion take or leave", "2 to the n", "n at most 20", "choose some of the items", "pruning", "carry the sum", "submask loop", "popcount", "bit i is item i", "backtracking"]
---

### Take it or leave it

A large family of problems has the same shape. You have a list of items, and you must **choose some of them**: items for a bag, people for a team, edges for a network, coins that add up to a sum. Each item is either in or out. When the list is short, the plain solution is to look at every possible choice.

A choice of items is a **subset**, and a list of `n` items has `2ⁿ` subsets, because each item independently is in or out. That number is small for `n` up to about 20 (a million) and out of reach by 30 (a billion), which is why the usual limit in the statement is `n ≤ 20`. This section shows two ways to go through every subset, when to choose which, and how to make the search faster by **pruning**: dropping whole groups of subsets that cannot work.

> [!picture]
> **Everyday picture: packing a suitcase.** You stand in front of the wardrobe with `n` items and one suitcase. For the first item you decide: *take it* or *leave it*. Then the same for the second, and the third. Each decision splits the future in two, so after three items there are `2 × 2 × 2 = 8` complete plans. You could draw them as a tree that forks at every item, with one leaf for each plan. Writing 0 for *leave* and 1 for *take*, each leaf is a string of `n` bits, and each string is a subset.
>
> | At the wardrobe | In the search |
> |---|---|
> | an item | an element `k` of the list |
> | take or leave | include or exclude the element |
> | a fork in the tree | a recursive call that tries both |
> | a complete plan (a leaf) | a subset |
> | the bit string of a plan | the **bitmask**: bit `i` is 1 if item `i` is taken |
> | crossing out a plan early because the suitcase is already too heavy | **pruning** |

![A decision tree for three items. Each level chooses 0 for leave or 1 for take. The eight leaves are labelled with the bit strings 000 to 111, which are the eight subsets.](img/suitcase.svg)

### The idea in plain words

There are two standard ways to visit every subset.

**Method 1: recursion.** Write a function that decides item `k`, then calls itself for item `k + 1`, once with the item left out and once with it taken. When `k` reaches `n`, every item has been decided, and the current choice is one subset. The function keeps the current choice in a vector and **undoes** each change after the call returns, so that the caller sees the same vector it passed down.

**Method 2: bitmask.** Count `mask` from `0` to `2ⁿ − 1`. Each number written in binary has `n` bits, and bit `i` says whether item `i` is in the subset. Counting through all numbers visits all subsets, once each. To look at the items of a subset, test the bits.

Which one to use? A rough guide:

| | Recursion | Bitmask |
|---|---|---|
| Code | a few lines, needs a parameter list | a single `for` loop |
| Carrying a running sum | easy: pass it as a parameter | recompute for each mask, or add tricks |
| Pruning | easy: `return` early | not natural |
| Independent subsets, simple test | fine | **shortest to write** |
| Storing the subset as a number | not natural | built in (useful for later tables) |

For a quick count or maximum with a simple test, the bitmask loop is the shortest. When you can **stop a branch early**, or you want a cheap test by carrying state, use recursion.

### The precise version

Method 1, recursion. The vector `chosen` holds the items taken so far:

{{code: SRC-01/subsets.cpp region=subsets-recursive}}

The first call is `searchSubsets(0, n, chosen, out)`. The line `chosen.pop_back()` is the **undo**. Without it, `chosen` would keep the item after the call returns, and the next branch would start with a wrong set. Forgetting the undo is the most common bug in recursive search.

Method 2, the bitmask. `1 << i` is the number with only bit `i` set, and `mask & (1 << i)` is non-zero exactly when bit `i` of `mask` is 1:

{{code: SRC-01/subsets.cpp region=subsets-bitmask}}

For three items, the table below puts the two methods side by side. Both give the eight subsets, in different orders:

{{trace: SRC-01/subsets.trace.md}}

In the first table, the recursion visits the subsets in the order *leave out first*: `{}`, `{2}`, `{1}`, `{1, 2}`, `{0}` and so on, because the decisions for item 0 are made first and so item 0 changes least often. The mask counts `000, 001, 010, …`, and bit 0 changes fastest, so the subsets come out as `{}`, `{0}`, `{1}`, `{0, 1}`, `{2}`, and so on. The two methods give the same collection and **different orders**. If the problem asks for the *first* subset with some property, or for output in a given order, this matters.

The program also asserts that for every `n` from 0 to 10 the two methods give the same `2ⁿ` subsets.

The useful bit operations, all on a number `mask`:


- is item `i` in the set: `mask >> i & 1`, or `mask & (1 << i)`
- add item `i`: `mask |= 1 << i`
- remove item `i`: `mask &= ~(1 << i)`
- flip item `i`: `mask ^= 1 << i`
- size of the subset: `std::popcount((unsigned)mask)` (C++20)
- the full set of `n` items: `(1 << n) - 1`
- all `2ⁿ` subsets: `for (int mask = 0; mask < (1 << n); ++mask)`

For `n` over 30, `1 << i` overflows `int`. Use `1LL << i` and a `long long` mask, though for subset searches `n` is rarely above 25.

### Example 1 · A best bundle

Items have a weight and a value. You may take any subset whose total weight is at most the limit. What is the best total value? This is a *take-or-leave* problem, and with `n ≤ 20` the bitmask loop is the shortest solution:

{{code: SRC-01/subsets.cpp region=best-bundle}}

For each mask the loop adds up weight and value of the items in it. If the weight fits, it updates the best value. The cost is `2ⁿ × n`, and for `n = 20` that is about `2·10⁷`, comfortable. The program ran it on five items, `(4, 7) (3, 4) (5, 9) (2, 3) (6, 10)`, for six weight limits. With limit 0 the answer is 0 (the empty subset is allowed). With limit 10 the answer is 17, from the items `(4, 7)` and `(6, 10)`, whose weights add to exactly 10. With limit 20, all five items fit, and the value is 33.

Notice that the search is **not** a greedy rule. Taking the item with the best value per weight first would not always give the best total, and the complete search needs no argument to be right.

### Example 2 · Pruning: stopping a branch early

Complete search does not have to visit every leaf. Suppose that all the numbers are positive and you want to count the subsets whose sum is **at most** a limit. If the sum so far is already over the limit, then adding more positive numbers cannot bring it back down, so *every* subset below this node fails. Recursion can stop right there:

{{code: SRC-01/subsets.cpp region=pruned}}

The test `if (sum > limit) return;` is the prune. It cuts a whole subtree, not one subset. The table below the first one in the trace compares the number of calls with and without pruning, on the numbers `1` to `n`:

| n | limit | subsets with sum at most limit | calls with pruning | calls without |
|---:|---:|---:|---:|---:|
| 10 | 10 | 43 | 415 | 2,047 |
| 16 | 20 | 360 | 4,957 | 131,071 |
| 20 | 25 | 886 | 15,975 | 2,097,151 |

At `n = 20` the pruned search makes about 16 thousand calls against more than two million. The answer is the same, and the program asserts it with a plain bitmask loop for each row. A good prune turns a search that was barely feasible into a fast one. It also makes `n` larger than 20 possible in some problems.

Two conditions make a prune **safe**, and you should check both every time. First, the condition must hold for *every* completion of the partial choice, not for most. Here it works because the numbers are positive. With negative numbers, a sum above the limit could come back down, and the prune would drop valid subsets. Second, the prune must not skip a case the problem counts. Test the pruned search against the plain one on small inputs, as the program does ([[SRC-01.07]]).

### Example 3 · Subsets of a subset

Sometimes the items to choose from are themselves a subset of a bigger set. A neat loop visits **every subset of a given mask** without looking at the other numbers:

{{code: SRC-01/snippets.cpp region=submasks}}

The expression `(sub - 1) & mask` steps to the next smaller submask. Start from `mask` itself, and the loop goes down through all submasks and ends at `0`. A mask with `b` bits set has `2ᵇ` submasks, and the assert in the program checks that count for five masks. This is useful when a problem asks for a split of a chosen group into two parts: for each mask you try each submask. The total over all masks is `3ⁿ`, which is fine for `n` up to about 15.

> [!why]
> **Why** `2ⁿ` **and why counting in binary visits each subset once.** A subset is a yes-or-no answer for every one of the `n` items. There are two answers for the first item, two for the second, and so on, and the answers are independent, so the number of different complete answers is `2 × 2 × … × 2 = 2ⁿ`. A binary number with `n` digits is exactly a list of `n` yes-or-no answers, and the numbers from `0` to `2ⁿ − 1` are all the lists of that length, each once. So the loop over masks is a loop over all subsets with no repeats and no gaps. Recursion reaches the same set of answers by a different route: at each level it makes both choices, so it produces every list, once.

### What it costs

Enumerating the subsets costs `2ⁿ`. The test adds a factor: `n` if you sum each subset again (bitmask version), and `1` if you carry the sum in a recursion. With `n = 20`:

| Method | Steps | Fits one second |
|---|---:|:---:|
| bitmask, test costs `n` | `2²⁰ × 20 ≈ 2·10⁷` | yes |
| recursion, carried sum | `2²¹ ≈ 2·10⁶` | yes |
| recursion with a good prune | often much less | yes |
| bitmask at `n = 25` | `2²⁵ × 25 ≈ 8·10⁸` | no |

The recursion uses depth `n`, which is tiny, so the stack is not a concern. Storing all the subsets, as the demonstration programs do for small `n`, needs memory proportional to `2ⁿ × n`, so for real searches process each subset when you reach it instead of collecting them.

### Where the picture breaks

The suitcase is a fair picture of the tree. It differs from a search in four ways:

- **A traveller would not pack the same way for each plan.** A program keeps *one* current choice and changes it as it moves from plan to plan. The undo step is what makes that work.
- **A suitcase has a weight limit that you feel.** A program must test it. Forgetting to test validity is a quiet bug: the search then reports the best of *all* subsets.
- **A real person prunes by common sense.** A program prunes only where you wrote the condition, and only when it is provably safe.
- **The empty suitcase is an odd plan.** The empty subset is a candidate, and the statement decides whether it counts. Count it when it should, and skip it (start the mask at 1) when it should not.

### Common mistakes

> [!watch]
> **Forgetting the undo.** Symptom: the subsets contain items they should not, or later branches carry earlier choices. Cause: `push_back` without the matching `pop_back`. Fix: every change before a recursive call has its reversal right after it.

> [!watch]
> `1 << i` **with** `i` **too large.** Symptom: wrong subsets or undefined behaviour for `n` above 30. Cause: `int` overflow. Fix: use `1LL << i`, and a `long long` mask.

> [!watch]
> **Counting or skipping the empty subset by accident.** Symptom: the answer is off by exactly one. Cause: the loop starts at `0` when the empty subset is not allowed, or at `1` when it is. Fix: decide from the statement, and test the case `n = 0` or `n = 1`.

> [!watch]
> **A prune that is not safe.** Symptom: the pruned search gives a smaller count than the plain one. Cause: the prune assumes positive numbers or a monotone test that the problem does not give. Fix: argue that the condition holds for *all* completions, and compare with the plain search on small inputs.

> [!watch]
> **Operator precedence in bit tests.** Symptom: the test is always true or always false. Cause: `mask & 1 << i == 0` is read as `mask & ((1 << i) == 0)`. Fix: put parentheses around each bit test, or use `mask >> i & 1`.

> [!watch]
> **Assuming both methods give the same order.** Symptom: the output order differs from what the problem expects. Cause: recursion and mask counting enumerate in different orders. Fix: read the output rule, and sort if needed.

> [!watch]
> **Leaving out the full set.** Symptom: the answer is wrong exactly when all items should be taken. Cause: the loop runs while `mask < (1 << n) - 1`, but the last mask, with all bits set, is this number itself. Fix: write `mask < (1 << n)`. For `n = 3` the masks are 0 to 7.

### Check yourself

1. **Q1:** How many subsets does a list of 10 items have, including the empty one?

<details class="answer">
<summary>Show answer</summary>

Each of the ten positions offers two choices, include it or leave it out. Multiplying gives `2^10 = 1024`. The all-zero mask already counts the empty subset.

</details>

2. **Q2:** In the mask `101` (binary) for items `0, 1, 2`, which items are in the subset?

<details class="answer">
<summary>Show answer</summary>

Bit 0 and bit 2 are 1, so items 0 and 2: the subset `{0, 2}`.

</details>

3. **Q3:** Why does the recursion call `pop_back` after the call that takes the item?

<details class="answer">
<summary>Show answer</summary>

It undoes the `push_back`, so that when the function returns, the shared vector is the same as when it was entered. Otherwise the item would leak into later branches.

</details>

4. **Q4:** When is pruning at `sum > limit` safe?

<details class="answer">
<summary>Show answer</summary>

When all the remaining numbers are non-negative (here, positive), so that adding them can never reduce the sum. Then every completion of a partial choice over the limit is also over the limit.

</details>

5. **Q5:** A search over all subsets has `n = 24` and a test that costs `n` steps. Does it fit one second?

<details class="answer">
<summary>Show answer</summary>

`2²⁴ × 24 ≈ 4·10⁸` steps: over the `10⁸` budget, so no. A carried sum (`2²⁴ ≈ 1.7·10⁷`) would fit.

</details>

6. **Q6:** Which mask stands for the items 0 and 3?

<details class="answer">
<summary>Answer</summary>

`1001` in binary, that is `2⁰ + 2³ = 9`. The bits are counted from the right, starting at 0.

</details>

### Variants and extensions

- **Subsets of a fixed size** `k`. Add a parameter that counts how many were taken, and prune when it exceeds `k`. Or filter masks with `popcount == k`.
- **Gray code order.** Visiting masks so that neighbours differ in one bit lets you update the sum by one addition per step (a later topic).
- **Meet in the middle.** For `n` up to about 40, split the items in halves, list the subsets of each half, and combine (a later article).
- **Subsets as graph vertices.** A bitmask as a state in a later technique, dynamic programming over subsets.
- **Choosing which of two groups.** Give each item one of three states (left, right, none), and the count is `3ⁿ`.
- **Equal items.** If many items are the same, choose how many of each kind, which has far fewer candidates than `2ⁿ`.

### What to practise next

- **Drill 1:** write both methods for `n = 4` and print the subsets in both orders. Check that you can predict the order before running.
- **Drill 2:** solve the best bundle for `n = 20` with random values and time it. Then try carrying the weight in a recursion and compare.
- **Drill 3:** add a pruning rule to a subset search of your own, and prove that it never drops a valid subset.

### Quick recap

- A list of `n` items has `2ⁿ` subsets, so complete search is for `n` up to about 20 to 25.
- Recursion decides each item in turn (leave out, take) and undoes the change after each call.
- A bitmask loop `0 … 2ⁿ − 1` visits every subset once, with bit `i` for item `i`.
- Carry the running state in a recursion to make the test cheap, and prune branches that cannot succeed.
- A prune must be valid for every completion. Compare it with the plain search on small inputs.
- Decide whether the empty subset counts, and use `1LL <<` when `n` can pass 30.
