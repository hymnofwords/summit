---
id: CPX-01.04
title: "The constraint table"
level: L1
hard: false
prereqs: [CPX-01.03]
cues: ["constraint table", "reading constraints", "limit on n", "intended complexity", "time limit", "sum of n", "number of tests", "q queries", "value limits", "overflow", "which method fits", "setter's hint"]
---

### The statement already tells you the method

Two problems both say: "Given a list of numbers, answer some questions about it." The first has `n ≤ 12`. The second has `n ≤ 200,000`. Before you read a single word of the story, you already know that the two need very different programs. In the first, trying every order of the numbers is fine, since `12! = 479,001,600` is within reach of a patient program. In the second, even a loop over all pairs, `2 · 10¹⁰` steps, is far too slow, and the program must be almost linear.

The people who write problems choose their limits carefully. They want the *intended* solution to pass, and the slower, simpler ones to fail. So the limits are a coded hint. This section teaches you to decode it: read the limits, divide by the budget from [[CPX-01.03]], and name the class of method that is allowed. Do this first, before you think about the story.

> [!picture]
> **Everyday picture: the luggage allowance sign at an airport.** A sign says "cabin bag: up to 7 kg". You do not need to read the airline's life story to know what to pack: a small suitcase, no anvil. The sign was written by someone who weighed the usual bags and made sure the usual bag passes. A problem's limits work in the same way. The sign is the limit on `n`, and the bag is the algorithm.
>
> | At the airport | In the problem |
> |---|---|
> | The weight on the sign | the limit on `n` (and on other sizes) |
> | What fits in the bag | the complexity class that finishes in time |
> | A bag that is far too heavy | a method that is too slow |
> | The person who wrote the sign | the problem setter |
> | The usual bag that passes | the intended solution |
> | A bag so light it is suspicious | a limit so small that exponential search is intended |

![A board that links the limit on n to the method that fits: n up to 10 allows n factorial, up to 20 allows 2 to the n, up to 500 allows n cubed, up to 5000 allows n squared, up to a million allows n log n or n, huge n needs log n or constant time](img/signs.svg)

### The idea in plain words

Look at the largest `n`, take the budget `10⁸`, and find the slowest class whose step count at that `n` stays under the budget. That class (or anything faster) is what the setter expects. The usual table is:

| Limit on `n` | Method that fits | Steps at the limit |
|---|---|---:|
| `n ≤ 10` | `O(n!)`: try every order | `3.6 · 10⁶` |
| `n ≤ 20` | `O(2ⁿ)` or `O(n · 2ⁿ)`: try every subset | `10⁶` to `2 · 10⁷` |
| `n ≤ 500` | `O(n³)`: three nested loops | `1.25 · 10⁸` |
| `n ≤ 5,000` | `O(n²)`: two nested loops | `2.5 · 10⁷` |
| `n ≤ 10⁶` | `O(n log n)` or `O(n)`: sorting, a tree, one pass | `2 · 10⁷` |
| `n` huge (`10⁹` to `10¹⁸`) | `O(√n)`, `O(log n)` or `O(1)`: a formula or a halving loop | tiny |

The numbers are the same as the ones in [[CPX-01.03]], rounded to friendly sizes with a margin of two to three. They are not laws. They are a first guess that works for most problems.

The same table as a small function, which also shows how little there is to it:

{{code: CPX-01/snippets.cpp region=limit-band}}

`methodFor(18)` gives `2^n`, and `methodFor(3000)` gives `n^2`. Compare this with the table of exact limits for `10⁸` steps, which comes from the function in [[CPX-01.03]]:

{{code: CPX-01/snippets.cpp region=largest-n}}

The exact table counts steps under a chosen budget. The rounded bands help shortlist methods. For `n = 3000`, a square loop visits nine million pairs. If each visit scans another 3000 entries, the work jumps to 27 billion. Count the work inside each visit before trusting the band.

### The precise version: what to read, in order

A statement has more than one limit. Read all of them, in this order:

1. **The largest size.** `n`, the length of the string, `n · m` for a grid. This picks the class.
2. **The second size.** The number of queries `q`, the number of edges, the second dimension. If there are `q` queries, each query must usually cost `O(log n)` or `O(1)`, because `q · n` is too slow.
3. **The number of tests** `t`. The budget is for the whole file. Look for a line such as "the sum of `n` over all tests is at most `2 · 10⁵`". If it is missing, each test must be cheap.
4. **The time limit.** 1 second gives `10⁸`. 2 seconds gives `2 · 10⁸`. Unusually long limits hint at a heavy but simple method.
5. **The size of the values.** This does not change the class, but it picks the type. The table below shows the safe choices.
6. **The size of the output.** If the answer is a list of `10⁶` items, any method needs at least `10⁶` steps to print it.

For the values, the usual rule is:

| Values up to | Type for one value | Watch out for |
|---|---|---|
| `10⁹` | `int` (max about `2.1 · 10⁹`) | the sum or product of two values overflows `int` |
| `10¹⁸` | `long long` (max about `9.2 · 10¹⁸`) | the product of two values overflows `long long` |
| `10⁹` per value, `n = 10⁵` values | `long long` for the sum | `10⁵ · 10⁹ = 10¹⁴` |

### Example 1 · Five invented statements

Decode each one before reading the answer.

**A.** *"`n ≤ 15` cities. Find the cheapest tour that visits each city once."* `15!` is `1.3 · 10¹²`. Too many. But `2¹⁵ · 15²` is only `7 · 10⁶`. The limit `15` sits in the exponential band, so the intended method tries subsets, with some bookkeeping.

**B.** *"`n ≤ 2 · 10⁵` numbers and `q ≤ 2 · 10⁵` queries. Each query asks how many numbers are smaller than `x`."* Answering a query by scanning costs `n · q = 4 · 10¹⁰`. No. Sort once (`n log n`) and answer each query by binary search (`log n`), for about `(n + q) log n ≈ 7 · 10⁶` steps in total.

**C.** *"`n ≤ 3000`. For every pair of positions, test a property of the two values."* `n²/2 = 4.5 · 10⁶`. A loop over all pairs is the intended method. Writing anything cleverer would be wasted effort.

**D.** *"`n ≤ 10¹⁸`. Count the digits of `n`."* A loop over `1 … n` is impossible. A loop that divides by 10 takes 18 rounds. This is `O(log n)`.

**E.** *"`t ≤ 10⁴` tests. The sum of all `n` is at most `10⁶`."* Each test may cost `O(n log n)`, since the total work is bounded by the sum.

The skill is the same each time: take the largest limit, find the band, name the class.

### Example 2 · The sum-of-n guarantee

Suppose a problem has `t = 10⁵` tests, and each has `n ≤ 10⁵`. If nothing else is said, the input can be `10¹⁰` numbers long, and even reading it would be impossible. A well-posed problem adds "the sum of `n` over all tests is at most `2 · 10⁵`". That sentence changes everything: you may now use an `O(n log n)` method per test, because the *total* is small.

Check the details. If the bound is on the sum of `n` but your method costs `O(maximum n)` per test (say it allocates an array of `10⁵` cells for each test), you pay `t · 10⁵` and fail. The cost per test must depend on that test's `n`, not on the maximum.

### Example 3 · Two limits at once

*"A grid has `n` rows and `m` columns, with `n · m ≤ 10⁶`."* The table speaks of one `n`, but here the product is bounded. A pass over all cells costs `O(nm) ≤ 10⁶`. A method that is quadratic in the *longer* side could cost `10¹²` for a grid of one row and a million columns. Whenever two sizes share a bound, compute the cost with the worst split.

*"`n ≤ 10⁵` and `k ≤ 10`."* A method with `O(n · k)` costs `10⁶`. A method with `O(n · 2ᵏ)` costs `10⁸`. Both fit. A method with `O(n · k!)` does not (`10! = 3.6 · 10⁶`, times `10⁵`). The small second limit tells you the second parameter may appear in an exponent.

> [!why]
> **Why the limits give the method away.** Think about the setter's job. They have an intended solution with some complexity `C`, and a naive solution with a worse complexity `D` that they want to fail. They need a size `n` such that `C(n)` runs in well under the time limit (usually 10 to 30 percent of it), and `D(n)` takes many times longer. If the intended method is `n log n` and the naive one is `n²`, any `n` from about `10⁴` up to a few million does the job, and setters pick round values like `10⁵` or `2 · 10⁵`. If the intended method is `n²` and the naive one is `n³`, they pick `n` around 2,000 to 5,000. The limit is a sharp clue. A limit a little below the band of a slower class says "this class is too slow". A limit a little above the band of the faster class says "that class is the intended one". When the limit seems odd (`n ≤ 1500`, say), work out which class it separates.

### What it costs

Reading limits costs nothing, and the habit saves hours. The cost of the habit is only discipline: you must do it *before* the first line of code, every time. A beginner who starts to code the first idea and reads the limits afterwards often writes the wrong program.

### Where the picture breaks

An airline sign is firm. The table is not:

- The bands depend on the speed of a step. A problem with `n ≤ 10⁵` and heavy steps (a `map` in the inner loop) may be tight at `n log n`, and a problem with `n ≤ 10⁵` and light steps may allow an `O(n √n)` method of `3 · 10⁷` steps.
- Some problems are hard for other reasons. The limit says what runs in time, not what is *correct*.
- Limits can be loose on purpose in easy problems. A setter who wants a quick problem may allow `n ≤ 1000` for a method that is also fine at `10⁵`.
- A tiny limit is not always exponential. `n ≤ 8` may be a graph where the work per item is large.

### Common mistakes

> [!watch]
> **Reading** `10⁵` **as** `10⁶`**, or** `2 · 10⁵` **as** `10⁵`. Symptom: you choose a method one band too slow, or one band too complicated. Cause: skimming the exponent. Fix: copy the limits into a comment at the top of your solution, and read them aloud once.

> [!watch]
> **Looking only at** `n`. Symptom: a good `O(n log n)` precomputation, then a loop of `O(n)` per query, and time limit exceeded. Cause: `q` was ignored. Fix: write the cost per query next to `q`, and multiply.

> [!watch]
> **Ignoring the number of tests.** Symptom: correct and fast on one test, slow on the real file. Cause: `t` tests, each allocating or resetting `10⁵` cells. Fix: reset only what the test used, and read the sum-of-`n` rule.

> [!watch]
> **Picking the first class that fits instead of the simplest.** Symptom: a segment tree for a problem where `n ≤ 3000`. Cause: pride, or habit. Fix: if `n²` fits, write the two loops. The most reliable method that passes is the best one.

> [!watch]
> **Forgetting the value limits.** Symptom: wrong answers only on big tests. Cause: a sum of `10⁵` values up to `10⁹` stored in an `int`. Fix: check each value limit, then each sum and product, and use `long long` where needed.

> [!watch]
> **Believing the table is a law.** Symptom: you reject a method that would pass, or accept one that does not. Cause: the table has a margin of 2 to 3 built in, and some steps are heavier. Fix: compute the real step count against `10⁸`, and test if it is close.

> [!watch] **Missing the small number among the large ones.** Symptom: you search for a method in `O(n log n)` and find none. Cause: `n` is up to `10⁵`, but the statement also says that all values are at most `100`, or that `k ≤ 10`. Fix: write down **every** limit. A small one often is the key: `O(n · 100)` steps are only `10⁷`.


### Check yourself

1. **Q1:** `n ≤ 5,000`, 1 second. Does an `O(n²)` method fit? How many steps?

<details class="answer">
<summary>Show answer</summary>

Yes. `5,000² = 2.5 · 10⁷` steps, well under `10⁸`, so about a quarter of a second.

</details>

2. **Q2:** `n ≤ 10⁵`, `q ≤ 10⁵`. A solution answers each query in `O(n)`. Does it pass?

<details class="answer">
<summary>Show answer</summary>

No. `n · q = 10¹⁰` steps, about 100 seconds. Each query must cost about `O(log n)` or `O(1)`.

</details>

3. **Q3:** `n ≤ 18`. Which class is intended?

<details class="answer">
<summary>Show answer</summary>

Exponential, such as `O(2ⁿ)` or `O(n · 2ⁿ)`. The `2¹⁸ = 262,144` subsets are easy to try, while `18!` is `6.4 · 10¹⁵`, far too many.

</details>

4. **Q4:** The statement has `t = 10⁴` tests and says "the sum of `n` is at most `10⁵`". Can each test use an array of size `10⁵`?

<details class="answer">
<summary>Show answer</summary>

Not if you reset the whole array per test: `10⁴ · 10⁵ = 10⁹` steps. Use arrays of size `n` for each test, or reset only the cells used.

</details>

5. **Q5:** The values are up to `10⁹` and `n = 10⁵`. What type should hold the sum of all values?

<details class="answer">
<summary>Show answer</summary>

`long long`. The sum can reach `10¹⁴`, and `int` stops near `2.1 · 10⁹`.

</details>

6. **Q6:** `n ≤ 40`, and you must choose a subset. `2⁴⁰` is too much. What does the limit hint at?

<details class="answer">
<summary>Answer</summary>

At splitting into two halves of `20`. Each half has `2²⁰`, about a million subsets, and the two lists are joined by sorting and searching. `40` is a typical limit for "meet in the middle".

</details>

### Variants and extensions

- **Sum-of-sizes limits** (sum of `n`, sum of string lengths) bound the total over all tests and are the main case where `t` can be large.
- **Meet in the middle.** For `n ≤ 40`, `2ⁿ` is too large, but two halves of `2²⁰` each are fine. The limit `40` is the cue.
- **Memory limits** are a second table of the same kind ([[CPX-01.05]]).
- **Interactive and offline problems** have limits on the number of questions asked, and the budget is measured in questions rather than steps.
- **Hard problems on easy limits.** `n ≤ 10⁵` does not mean the problem is easy. It means the intended method is `O(n log n)` or `O(n)`, and finding it can still take thought.

### What to practise next

- **Drill 1:** take five problems from any list, and write for each: largest `n`, second size, `t`, time limit, and the class you expect before you read the editorial.
- **Drill 2:** for each row of the table, make up a one-sentence problem statement with a limit in that band.
- **Drill 3:** pick a problem you solved earlier. Was the method you used the simplest class that fits its limits?

### Quick recap

- The limits are a hint from the setter. Read them first.
- `n ≤ 10`: `n!`. `n ≤ 20`: `2ⁿ`. `n ≤ 500`: `n³`. `n ≤ 5,000`: `n²`. `n ≤ 10⁶`: `n log n` or `n`. Huge `n`: `log n` or a formula.
- Read the second size, the number of tests, the time limit, the value limits and the output size too.
- With `q` queries, each query must usually be `O(log n)` or `O(1)`.
- A sum-of-`n` bound lets you spend `O(n log n)` per test.
- Choose the simplest class that fits, and check the value limits for overflow.
