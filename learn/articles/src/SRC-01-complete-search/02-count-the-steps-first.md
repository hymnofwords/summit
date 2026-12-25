---
id: SRC-01.02
title: "Count the steps first"
level: L2
hard: false
prereqs: [SRC-01.01]
cues: ["count the steps first", "number of candidates", "candidates times cost", "time budget", "estimate before coding", "pairs triples subsets orders", "growth of 2 to the n and n factorial", "constraints hint at the method", "n at most 10 means orders", "n at most 20 means subsets", "carry the sum", "shrink the test cost"]
---

### The ten-second estimate that saves an hour

You have a problem with small limits, and a complete search comes to mind. Before you write a line, you do a short calculation: *how many candidates are there, and how long does one test take?* If the answer is a few million steps, you code the search and move on. If it is a few billion, you do not, and you save the hour that you would have spent writing a loop that ends in *Time limit exceeded*.

This habit is the other half of complete search. [[SRC-01.01]] showed how to write the loop. This section shows how to **count first**, so that you only write loops that finish. The counting rules are the same ones that [[CPX-01.03]] and [[CPX-01.04]] introduced, now applied to the shapes of candidates you will meet in this article: pairs, triples, subsets and orders.

> [!picture]
> **Everyday picture: the guard counting rooms.** A night guard has an eight-hour shift. Before walking the building, the guard looks at the plan. *This building has 120 rooms and checking a room takes two minutes. That is four hours: fine. That one has 5,000 rooms. That is almost seven days of checking, and the shift is eight hours.* The guard does not start walking the second building and hope. The guard asks for a different plan: check only the floors with doors that were opened, or split the work among six people.
>
> | In the building | In the search |
> |---|---|
> | the number of rooms | the number of **candidates** `C` |
> | minutes to check one room | the cost of one **test** `T` |
> | the length of the shift | the **budget**: about 10⁸ simple steps per second times the time limit |
> | rooms times minutes against the shift | `C × T` against the budget |
> | asking for a different plan | a smaller candidate, a cheaper test, or another algorithm |

![Two bars against a limit mark. A building with 120 rooms fits inside the shift. A building with 5000 rooms runs far past it.](img/rooms.svg)

### The idea in plain words

Three numbers decide the matter.

1. `C`**, the number of candidates.** Count them with a formula, not by running anything. The common shapes are in the table below.
2. `T`**, the cost of testing one candidate.** Often it is `n` (you look at every item), sometimes `1` (you update a running total), sometimes `n²`.
3. **The budget** `B`. About `10⁸` simple steps per second, times the time limit in seconds. With a limit of one second, `B ≈ 10⁸`. This is a rule of thumb, and it is deliberately cautious. Simple steps such as additions and comparisons are faster, and steps that touch a lot of memory are slower.

If `C × T` is well below `B`, write the search. If it is well above, do not. If it is close, look for a way to reduce `C` or `T` before you decide.

The shapes of `C` that you will meet:

| The candidate is | Count | n = 10 | n = 20 | n = 30 |
|---|---|---:|---:|---:|
| a **pair** of positions `i < j` | `n(n−1)/2` | 45 | 190 | 435 |
| a **triple** of positions `i < j < k` | `n(n−1)(n−2)/6` | 120 | 1,140 | 4,060 |
| a **subset** | `2ⁿ` | 1,024 | about 10⁶ | about 10⁹ |
| an **order** (permutation) | `n!` | 3.6 · 10⁶ | 2.4 · 10¹⁸ | 2.7 · 10³² |

The two growing rows are the ones to respect. Each extra item **doubles** the number of subsets and **multiplies** the number of orders by `n`. That is why the usable `n` for subsets is around 20 to 25 and for orders only about 10 to 11.

### The precise version

Here are the counting functions and the budget check. The code uses `long double` to estimate the scale of the search. Even `21!` exceeds a signed 64-bit integer. A floating-point estimate can help rule out an enormous search without providing an exact count.

{{code: SRC-01/steps.cpp region=count-candidates}}

The function `fits` multiplies candidates by the cost of one test and compares with `10⁸` steps per second. Now the program prints the candidate counts, and then asks the budget question for subsets and for orders when a test costs `n` steps:

{{trace: SRC-01/steps.trace.md}}

Read the third table, the one for orders. At `n = 10` there are 3,628,800 orders, and with a test of `n` steps each the total is about 36 million, which fits. At `n = 11` the total is about 439 million, four times over the budget. This is the origin of the phrase **"n at most 10 for permutations"**: it is not a rule of nature but the point where the count crosses the budget.

The second table says that 2²² subsets with a test of 22 steps still fit (about 92 million) and 2²⁵ do not. The margin is thin near the limit, so treat `n = 22` as borderline and `n = 20` as comfortable.

The last line of the trace is a safety check: the program *measures* 1,048,576 masks for `n = 20`, 40,320 orders for `n = 8` and 435 pairs for `n = 30` by running the loops, and the counts agree with the formulas.

### Example 1 · Four quick estimates

Do the calculation in your head, or on a scrap, in under a minute each.

1. **"Given** `n ≤ 15` **numbers, choose a subset with sum exactly** `S`**."** Candidates `2¹⁵ = 32,768`. A test that sums the subset costs about `15` steps. Total about `5·10⁵`. Far below `10⁸`. Write it.
2. **"Given** `n ≤ 500` **numbers, count triples with a property."** Candidates `500·499·498/6 ≈ 2·10⁷`. A test of a few steps gives about `10⁸`. It is borderline, so look at how simple the test is before choosing.
3. **"Given** `n ≤ 2000` **numbers, count triples."** Candidates `2000³/6 ≈ 1.3·10⁹`. Over the budget by more than ten times. A pair search plus a lookup, or sorting, is needed instead.
4. **"Visit** `n ≤ 9` **places in the best order."** Candidates `9! = 362,880` (or `8! = 40,320` if the start is fixed). A test of `n` steps gives a few million. Fine.

The same four numbers decide whether to write the loop, and they take less time than writing the loop would.

### Example 2 · Making the test cheaper

Count `T` as carefully as `C`. A test that looks at every item costs `n`, and if you can update it in `O(1)` as you move from one candidate to the next, the total falls by a factor of `n`.

Here is the standard case. You want to count the subsets whose sum is at most a limit. The first method sums each subset from scratch. The second **carries the running sum** down the recursion, so that each subset costs one comparison:

{{code: SRC-01/steps.cpp region=incremental}}

The counts of subsets are the same by construction (the program asserts it). The number of additions is not. With `n = 18`, summing each subset from scratch uses about 2.4 million additions, while carrying the sum uses 262,143, which is exactly `2ⁿ − 1`: one addition for each time a branch takes an item. The saving is a factor of about `n/2` and grows with `n`. The table above, printed by the program, shows the gap for `n = 10`, `14` and `18`.

This is a general trick for searches. When you move from one candidate to the next, do not recompute from nothing. Add the one item that changed, or remove it. Recursion does this for free, since the parameters of each call carry the state of the choices made so far ([[SRC-01.04]]).

### Example 3 · The count is too big: what then

Suppose the count says no. The estimate has still done its job, because it has told you the plain loop will not work, and now you pick one of a short list of moves.

- **Make the candidate smaller.** Instead of all pairs, fix one element and find the other by a lookup. Instead of every price, only the prices that appear in the input ([[SRC-01.06]]).
- **Prune.** Stop extending a partial candidate as soon as it cannot be valid. A subset whose sum already exceeds the limit cannot be repaired by adding more positive numbers.
- **Make the test cheaper.** Carry state, use prefix sums, or precompute a table.
- **Use a different method.** Sorting, a greedy rule, or dynamic programming, which later articles teach. The size of the input is the hint: `n ≤ 2·10⁵` is never a complete search.

The constraints often tell you in advance which kind of method the setter intended. A rough guide from the sizes:

| If the limit on `n` is about | The intended method is probably |
|---|---|
| 8 to 10 | all orders of the items |
| 15 to 25 | all subsets (or meet in the middle, a later topic) |
| 100 to 500 | three nested loops, or `n³` in general |
| 2,000 to 5,000 | two nested loops, `n²` |
| 10⁵ to 10⁶ | `n log n` or `n`: not a complete search |

Reading constraints this way ([[CPX-01.04]]) is the fastest way to choose among methods. It never replaces thinking, but it removes a lot of dead ends.

> [!why]
> **Why counting works before coding.** The running time of a complete search is the number of candidates times the cost of a test, and both can be known from the statement without running anything. The statement gives `n`. The kind of candidate gives the count formula. The test gives the cost. So the time can be predicted to within a factor of two or three, which is all you need: the budget is a rough number too, and the cases you must tell apart are separated by factors of ten, a hundred or a million. The calculation is cheap and the mistake it prevents is expensive: a program that works on every small test and then runs for hours on the large one.

### What it costs

The cost of the habit is under a minute per problem. The cost of the numbers is a table you carry in your head: `2²⁰ ≈ 10⁶`, `10! ≈ 3.6·10⁶`, `n³/6` for triples, `10⁸` steps per second. After a few weeks they are automatic.

The estimate can be wrong in two ways. If it is too **pessimistic**, you reject a search that would have passed, which costs time but not correctness. If it is too **optimistic**, you submit and get a time-limit verdict. The second is more expensive, so round up when in doubt, and for a close call write the simplest version and *measure* it on a generated worst-case input ([[CON-03.07]]).

### Where the picture breaks

The guard's shift is a good picture of the budget. It differs from a program in four ways:

- **Rooms are alike, and steps are not.** A test that looks up a map or a set costs far more than an addition. Count the expensive operations separately.
- **A guard can stop early.** A search with an early exit may be fast on average and slow in the worst case, and only the worst case matters.
- **The shift is fixed.** The time limit changes from problem to problem, and some judges give two or three seconds. Read it.
- **People tire, and computers do not.** On the other hand, a computer's speed depends on memory access, so the 10⁸ rule is a safe estimate and not an exact one ([[CPX-01.06]]).

### Common mistakes

> [!watch]
> **Counting candidates and forgetting the test.** Symptom: "only 2²⁰ subsets, that is fast" and then a time limit. Cause: each test costs `n` or `n²`. Fix: always multiply `C` by `T`.

> [!watch]
> **Check the count before multiplying.** For a signed 32-bit counter, `12!` fits but `13!` does not. For a signed 64-bit counter the boundary is `20!` versus `21!`. If you only need to know whether the next positive factor would exceed a budget, test `count > budget / factor` before multiplying.

> [!watch]
> **Confusing ordered and unordered pairs.** Symptom: the estimate is twice what it should be, or the answer is. Cause: `n²` against `n(n−1)/2`. Fix: decide whether `(i, j)` and `(j, i)` are the same candidate.

> [!watch]
> **Believing the budget is a law.** Symptom: rejecting a search at `1.2·10⁸` or accepting one at `3·10⁸`. Cause: treating a rule of thumb as a threshold. Fix: use it to separate cases that differ by ten times or more, and test the close ones.

> [!watch]
> **Recomputing from scratch for each candidate.** Symptom: the search is `n` times slower than needed. Cause: summing, counting or copying in every test. Fix: carry the state from one candidate to the next.

> [!watch]
> **Ignoring the number of test cases.** Symptom: a fast search for one input becomes too slow over 10⁴ test cases. Cause: the limit on `n` applies per case, and the total across cases may also be bounded. Fix: read whether the statement bounds the sum of `n` over all cases ([[LNG-03.03]]).

> [!watch]
> **Taking the sample for the limit.** Symptom: "n is 5, so trying all orders is fine", and the judge says *Time limit exceeded*. Cause: 5 is the size of the example, but the statement allows `n ≤ 200`. Fix: write the largest allowed `n` at the top of your notes, and calculate with it.

### Check yourself

1. **Q1:** What are the three numbers that decide whether a search fits?

<details class="answer">
<summary>Show answer</summary>

The number of candidates `C`, the cost of one test `T`, and the budget `B`, about 10⁸ simple steps per second times the time limit. The search fits if `C × T` is well under `B`.

</details>

2. **Q2:** How many orders are there of 10 items, and roughly how long does a search with a 10-step test take?

<details class="answer">
<summary>Show answer</summary>

`10! = 3,628,800` orders, and about `3.6·10⁷` steps with a 10-step test. That fits in one second.

</details>

3. **Q3:** Each extra item in a subset search does what to the number of candidates?

<details class="answer">
<summary>Show answer</summary>

It doubles it, because each old subset now exists with and without the new item. For orders, the count is multiplied by the new `n`.

</details>

4. **Q4:** Why does carrying the running sum cut the work by about a factor of `n/2`?

<details class="answer">
<summary>Show answer</summary>

Each subset no longer adds up its own items. The recursion adds one item when it takes a branch, and every subset below that branch shares that one addition.

</details>

5. **Q5:** The limit is `n ≤ 2·10⁵`. Is a complete search over pairs plausible?

<details class="answer">
<summary>Show answer</summary>

No. There would be about `2·10¹⁰` pairs, far over the budget. The setter intends something near `n log n` or `n`.

</details>

6. **Q6:** `n ≤ 20`, and you test all subsets with 20 steps each. Does it fit in one second?

<details class="answer">
<summary>Answer</summary>

Yes. There are `2²⁰ ≈ 10⁶` subsets, which makes about `2·10⁷` steps. The limit is around `10⁸`.

</details>

### Variants and extensions

- **Sum of** `n` **over test cases.** When the statement bounds the total, the estimate is for the total, not for each case.
- **Memory estimates.** The same counting applies to memory: a list of all subsets of 20 items is a million vectors ([[CPX-01.05]]).
- **Meet in the middle.** For `n` around 40, split the items in two halves and search each, which turns `2⁴⁰` into about `2²¹` (a later article).
- **Branching with pruning.** The count `2ⁿ` is an upper bound. A search that prunes well may visit far fewer nodes, but you cannot count on it without an argument.
- **Measuring.** For a close estimate, generate the worst input with a small program and time the search on it.
- **Counting with a different unit.** For recursion, count the number of calls, not the number of leaves.

### What to practise next

- **Drill 1:** write down `C`, `T` and `C × T` for five old problems with small limits, then check each against what the editorial used.
- **Drill 2:** learn the table of `2ⁿ` for `n` up to 25 and `n!` up to 12 until you can quote it.
- **Drill 3:** take the subset-sum search and measure the time for `n = 18, 20, 22, 24` with and without the carried sum.

### Quick recap

- Count before coding: candidates `C`, test cost `T`, budget `B ≈ 10⁸` steps a second.
- Subsets double with each item, orders multiply by `n`, so the usable `n` is about 20 to 25 and about 10.
- Pairs are about `n²/2` and triples about `n³/6`.
- Carry the state from one candidate to the next to make the test cheap.
- If the count is too big: shrink the candidate, prune, cheapen the test, or change the method.
- Constraints hint at the intended method: `n ≤ 10` suggests orders, `n ≤ 20` subsets.
