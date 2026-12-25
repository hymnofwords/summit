---
id: CON-04.02
title: "Constraint signals"
level: L2
hard: false
prereqs: [CON-04.01]
cues: ["constraint signals", "what do the limits tell me", "n up to 10", "n up to 20", "n up to 500", "n up to 5000", "n up to 200000", "10^9 or 10^18", "modulo 10^9 + 7", "sum of n over all test cases", "time limit and memory limit", "can I use two loops", "which complexity fits", "bitmask or permutations", "does it fit in int", "the limits tell the method"]
---

> [!story] Two loops and a coffee
> Priya reads a statement. A row of up to 200,000 numbers. A number *k*. Find the longest stretch whose sum is at most *k*. All the numbers are positive.
>
> She knows an answer at once: for every start, extend the end while the sum is small enough. Two loops, five lines. She tests the samples and they pass. She submits, and the verdict arrives after a long wait: **time limit exceeded**.
>
> She makes a coffee and does the sum she should have done first. Two nested loops over 200,000 numbers is about 200,000 × 200,000 = 4·10^10 steps. At the usual speed of 10^8 simple steps a second, that is 400 seconds. The time limit was one second.
>
> The statement had told her, in a single number, that two loops would not work. The line "up to 200,000" was a sign on the bridge, and she drove across it in a lorry.

Limits are the most honest part of a statement. The story can mislead and the title can tease, but the limits say exactly how much work your program may do. This section teaches you to read them as signals: which method fits, which does not, and which unusual numbers hint at a trick.

### The picture: the weight sign on a bridge

> [!picture] A bridge with a weight sign
> A bridge has a sign at the entrance: *maximum weight 7.5 tonnes*. A driver does not test the bridge by driving a heavy lorry onto it. The sign tells them which vehicles may cross. A bicycle, a car and a van can cross. A loaded lorry cannot, however good the driver is. If a heavy lorry must reach the other side, it takes another road.
>
> | At the bridge | In a problem |
> |---|---|
> | the sign | the limits in the statement |
> | the weight of the vehicle | the number of steps your method needs |
> | the maximum weight | about 10^8 simple steps for a one-second limit |
> | a bicycle, a car, a lorry | a loop, a sort, two nested loops |
> | the other road | a better method for the same question |
> | a sign that says 7.5 on a small village bridge | a small limit that says "the author expects brute force" |

![A table with six rows, each pairing a size limit with the method that fits: n up to 10 allows all orders, 20 allows all subsets, 500 allows three loops, 5000 allows two loops, 200000 allows n log n, and 10 to the 18 needs a formula.](img/bridge.svg)

### The idea in plain words

A judge runs your program for a fixed time. A modern computer does roughly **10^8 simple steps a second**, a figure the complexity articles explain in detail ([[CPX-01.03]]). A "simple step" is an addition, a comparison or an array access. The number of steps your method takes depends on the input size *n*, and that is what the limit says. So the arithmetic is short:

1. Take the largest *n* in the statement.
2. Count the steps of the method you have in mind, as a function of *n*.
3. If the count is below about 10^8, it fits. If it is above 10^9, it does not.

Between 10^8 and 10^9 you are in doubt: a small constant factor decides. Laaksonen gives the same short table for a one-second limit, and says that a computer performs some hundreds of millions of simple operations a second [[book:CPH:31|(p. 21)]] · [[book:GCP:47|(p. 31)]]. He adds a warning that applies throughout: a complexity hides constant factors, so an O(n) method may do n/2 or 5n operations [[book:CPH:31|(p. 21)]]. Laaksonen gives the same short table for a one-second limit, and says that a computer performs some hundreds of millions of simple operations a second [[book:CPH:31|(p. 21)]] · [[book:GCP:47|(p. 31)]]. He adds a warning that applies throughout: a complexity hides constant factors, so an O(n) method may do n/2 or 5n operations [[book:CPH:31|(p. 21)]]. The constraint table of [[CPX-01.04]] has the same idea with more rows.

Here is the table that comes out of this arithmetic.

| The limit on *n* | What it allows | Steps at the limit |
|---|---|---|
| up to about 10 | all orders (permutations) | 10! = 3,628,800 |
| up to about 20 | all subsets (2^n) | 2^20 = 1,048,576, times about 20 steps each |
| up to about 500 | three nested loops | 500^3 = 125,000,000, close to the edge |
| up to about 5,000 | two nested loops | 5,000^2 = 25,000,000 |
| up to about 10^5 or 2·10^5 | sorting, a tree, two pointers (n log n) | 2·10^5 × 17.6 = 3.5 million |
| up to about 10^6 | one or two passes (n or n log n) | 10^6 × 20 = 20 million |
| a value up to 10^18 | a formula, or a loop of about 60 steps | log₂ 10^18 ≈ 59.8 |

If you read only one row of the table, read the **gap**. The authors of a problem pick the limit a little above what the intended method handles, and below what the simple method handles. A limit of 2·10^5 means "n log n is fine and n squared is not". A limit of 5,000 means "n squared is fine and n cubed is not". When the limit says "no" to your first idea, the author already knows a better idea.

### The value limits tell a different story

The limit on *n* is not the only number. The **size of the values** says what type to use and which kind of problem you are in.

- **Values up to about 10^9.** A single value fits in a 32-bit `int` (largest 2,147,483,647). A sum of 200,000 such values is up to 2·10^14, and it does **not** fit. Use `long long` (largest about 9.2·10^18) for sums.
- **Values up to 10^18.** One value fits in a `long long`. A product of two of them does not: 10^18 × 10^18 = 10^36. Products of two values up to 10^9 do fit, because 10^9 × 10^9 = 10^18.
- **"Print the answer modulo 998,244,353" or "modulo 10^9 + 7".** The true answer is huge, so the problem is almost certainly about **counting** ways, most often with combinatorics or dynamic programming. The modulus is also a hint that you will multiply, so write `long long` and take the remainder after each product.
- **A tiny n and a huge value, such as n ≤ 5 and a ≤ 10^18.** The method must not loop over the value. It uses number theory, a formula, or a binary search on the answer, which takes about 60 steps.

### More signals in the statement

- **The number of queries q.** If both *n* and *q* are 2·10^5, a full scan per query visits `4 · 10^10` entries. Choose the preprocessing to match the question. For static range sums, build prefix sums in `O(n)` and answer in `O(1)`. For membership queries, sort once and use `O(log n)` binary search.
- **"The sum of n over all test cases does not exceed ..."** The limit for one test is the same as the limit for the whole file. Without this line, 10^4 tests each of size 2·10^5 would mean 2·10^9 numbers, and no judge could read them. With it, the total work is the total *n* times a small factor.
- **The time limit.** Two seconds allow about twice the steps. Four seconds are a sign that the intended method is heavy, or that the judge machine is slow.
- **The memory limit.** A table of 5,000 × 5,000 integers needs 4 bytes × 25 million = 100 MB. A table of 10^4 × 10^4 needs 400 MB, which exceeds the usual 256 MB. If your table is too big, you may need a method that keeps only one row.
- **A small number of distinct values.** "Each number is at most 100" or "the string uses only the letters a to c" opens counting tables indexed by value, which are cheap and often the whole trick.
- **A small number of something unusual**, such as "k ≤ 10 colours" or "at most 20 special towns". That small number is the exponent: the method probably runs 2^k or k! on top of the main work.

### Reading limits in the right order

1. Write the limits down in one line each: *n*, *q*, the values, the number of tests, the time and the memory.
2. Find the largest *n* and look it up in the table above. That is your **budget**.
3. Look at the values and choose the integer type.
4. Look for the **small, odd limit** (20, 10, 60, a small alphabet). It is nearly always the key.
5. Only then match the statement to a family, using [[CON-04.01]]. The family must fit inside the budget. If it does not, look for a better method in the same family or for the next family on your list.

### Example 1: six limit lines

Look at six lines and say what each one allows.

| Limit line | What it says |
|---|---|
| n ≤ 12, print the best order | 12! = 479 million orders is too many for plain brute force; dynamic programming on subsets (2^12 × 12 = 49,152 steps) fits easily |
| n ≤ 200,000 and q ≤ 200,000 | sort or build a structure; each query in about log n |
| n ≤ 5,000, all pairs wanted | two nested loops, 25 million steps, fits |
| n ≤ 500, all triples wanted | three nested loops, 125 million steps, the edge |
| a ≤ 10^18, one number | no loop over the value; a formula or 60 steps |
| the answer modulo 10^9 + 7 | counting; use `long long` and reduce after every product |

The first line shows why you read the *gap*. A limit of 12 is not on the clean list of 10 and 20. It is a signal that the author wants something between brute force and a clever method, and you decide from the details of the statement. A limit that is not on the clean list means "look closer", not "give up".

### Example 2: the same question at four sizes

Take one question: *how many pairs of numbers in a row add up to exactly k?* The answer to what you should write changes with the limit.

| Limit on *n* | The method that fits | Steps |
|---|---|---|
| n ≤ 5,000 | two nested loops over all pairs | 25 million |
| n ≤ 200,000 | sort, then two pointers; or a map of the numbers seen so far | 3.5 million |
| n ≤ 10^6, values up to 100 | count how many times each value appears, then pair the counts | 10^6 plus 100 |
| n ≤ 10^6, values up to 10^9 | sort and two pointers, or a hash map | 20 million |

The question did not change. The limit chose the method each time. The two loops that pass at n = 5,000 would take 400 seconds at n = 200,000, and 2.8 hours at n = 10^6. This is what it means to say that the limits "pick the algorithm".

> [!why] Why limits come before cleverness
> It is cheaper to read a number than to have an idea. The limit costs you ten seconds and removes whole families from the list. If n is 2·10^5, you do not need to think about two nested loops, and you do not need to try them. The same happens in reverse: if n is 15, a clever method is a waste, because trying everything is fast and hard to get wrong. Contest authors choose limits on purpose. Reading them is the cheapest hint in the statement.

### What it costs

| Step | Time |
|---|---|
| writing the limits down | 20 seconds |
| computing the budget | 10 seconds |
| checking the integer type | 10 seconds |
| matching to a family | 1 minute |

The cost of skipping this is a wrong submission, which in an ICPC-style contest costs 10 or 20 minutes of penalty.

### Where the picture breaks

- **A bridge has a hard weight limit.** A program has a soft one. The same method can pass at 1.2·10^8 steps with a tight loop and fail at 5·10^7 with a slow one, such as a map in the inner loop.
- **A sign is exact.** The 10^8 figure is rough. Judges differ, and the cost of a "step" differs between an array access and a division.
- **A lorry has no other way to cross.** A program does: you can often change the method, not the machine.
- **The sign never lies.** A limit can be loose, so that a method well above the budget still passes on the real tests. Do not count on it.

### Common mistakes

> [!watch] Reading only the first limit
> You see `n ≤ 2000` and plan `n²` steps, 4 million. Two lines later stands `t ≤ 1000` tests, and together that is 4 billion. The method was right for one test only. Copy **all** limits to your paper before you choose: `n`, `q`, the values and the number of tests.

> [!watch] Using int for a sum
> Values up to 10^9 are fine in an `int`, but 200,000 of them added together are not. Use `long long` for sums.

> [!watch] Forgetting the sum-of-n line
> There are 10^4 tests with `n` up to 10^5. That looks like 10^9 numbers, and you search for something impossible. The last line says: "the sum of `n` is at most 2·10^5". So `n log n` is easily enough. The other way round, if this line is missing, multiply by the number of tests.

> [!watch] Trusting a limit that is not on the clean list
> A limit of 12, 30 or 100 is a signal to look closer, not to guess. Read the statement again for the small number that drives the method.

> [!watch] Ignoring memory
> A 10^4 × 10^4 table is 400 MB. Check the memory limit before you declare a table.

> [!watch] Counting steps and forgetting the constant
> A loop that runs 10^8 times with a division inside is slower than one with an addition. When you are at the edge of the budget, measure.

> [!watch] Taking the size of the values for the number of steps
> "`n ≤ 100`, `a_i ≤ 10^9`" does not mean that you need `10^9` steps. Only 100 numbers are read, and even `n³` is one million. The large values tell you something else: sums may need `long long`, and an array indexed by value is impossible. Write next to each limit whether it is a **count** or a **value**.

### Check yourself

**The same limits, a different question** Two problems give 200,000 integers and 200,000 requests. One asks for the sum between two positions. The other asks how many times a given value occurs in the whole list. Should the same limits lead you to the same method?

<details class="answer">
<summary>Show the reasoning</summary>

Both budgets rule out scanning the full list for each request. The first question fixes two positions, so store totals up to each position. The second fixes a value, so store a count per value. Constraints eliminate slow ideas. The information requested tells you what to keep.

</details>

1. **Q1:** *n* is up to 200,000. Does a method with two nested loops over all pairs fit in one second? Show the number.

<details class="answer">
<summary>Show answer</summary>

No. 200,000 × 200,000 = 4·10^10 steps. At 10^8 steps a second that is 400 seconds.

</details>

2. **Q2:** *n* is up to 20 and you try every subset, doing about 20 steps for each. How many steps is that, and does it fit?

<details class="answer">
<summary>Show answer</summary>

2^20 = 1,048,576 subsets, times 20 is 20,971,520 steps. It fits easily.

</details>

3. **Q3:** The values are up to 10^9, there are 200,000 of them, and you add them all. Which type do you need?

<details class="answer">
<summary>Show answer</summary>

`long long`. The sum is up to 2·10^14, above the `int` limit of 2,147,483,647.

</details>

4. **Q4:** A statement says "print the answer modulo 998,244,353". What kind of problem is this likely to be?

<details class="answer">
<summary>Show answer</summary>

A counting problem. The true count is huge, so the author asks for the remainder. Expect combinatorics or dynamic programming, and reduce after every multiplication.

</details>

5. **Q5:** A statement has *t* up to 10^4 test cases, *n* up to 2·10^5, and a line saying the sum of *n* over all tests is at most 2·10^5. What is the total number of elements you have to handle?

<details class="answer">
<summary>Show answer</summary>

At most 200,000 in total, not 10^4 × 2·10^5 = 2·10^9. The sum line is what makes the problem feasible.

</details>

### Variants and extensions

- **Build your own budget table.** Time a loop of 10^8 additions on your machine and note how long it takes.
- **Add a row for memory.** For each limit, write how big a table of that size is.
- **Collect odd limits.** Whenever you see a limit that is not on the clean list, write it in your log with the trick behind it.
- **Try the same question at two sizes**, as in Example 2, and write which method you would pick for each.

### What to practise next

- **Drill 1:** for the next five problems, write the budget line before reading the story.
- **Drill 2:** for each problem, write the integer type you need and why.
- **Drill 3:** collect three problems with a small, odd limit and find what the small number controlled ([[CON-04.03]]).

### Quick recap

- A judge allows about 10^8 simple steps a second, so the limits tell you which methods fit.
- n ≤ 10 allows all orders, n ≤ 20 all subsets, n ≤ 500 three loops, n ≤ 5,000 two loops, n ≤ 2·10^5 n log n, and a value up to 10^18 a formula.
- The limit sits a little above what the author's method handles: the gap is the hint.
- Values choose the type: sums of many 10^9 values need `long long`.
- "Modulo a prime" says counting; "sum of n over all tests" is a per-file budget.
- A small, odd limit is usually the key to the method.
