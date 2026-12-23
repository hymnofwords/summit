---
id: SRC-06.01
title: "Counting good segments"
level: L3
hard: false
prereqs: [SRC-02.02]
cues: ["counting good segments", "count subarrays with a property", "number of segments", "count windows with product below k", "for every right end count the left ends", "r minus l plus one", "good segments ending at r", "closed under shrinking", "caterpillar window", "counting instead of maximising", "hereditary property", "count segments in linear time", "two pointers counting", "number of contiguous subarrays", "segments whose product is small"]
---

> [!story] The film lights
> Ines runs the lights for a school play. Along the ceiling hang five lamps in a row, and each lamp makes the stage brighter by a **factor**: 2, 5, 3, 1 and 4. Switch on a stretch of neighbouring lamps and the factors multiply. The stage manager says that the audience must not be dazzled, so the combined factor must stay **below 20**. Ines wants to know how many different stretches of neighbouring lamps she is allowed to switch on.

She could write down every stretch and multiply. With five lamps that is 15 stretches and it takes a minute. With 200,000 lamps there are about twenty billion stretches. This article is about counting them in one walk along the row. Earlier we used two pointers to *find* one best window ([[SRC-02.02]]). Now we **count all the good ones**, and the count can be a very large number, so it needs `long long`.

### The picture: a caterpillar on a branch

> [!picture] A caterpillar crawling along a branch of leaves
> A caterpillar crawls along a branch, and each leaf carries a number. Its **body** covers a stretch of leaves: the **head** sits on the newest leaf and the **tail** on the oldest. The caterpillar is only allowed to be as long as the rule permits. Each step, the head moves to the next leaf. If the body now breaks the rule, the tail pulls forward, one leaf at a time, until the body is allowed again. The caterpillar never walks backwards.
>
> | On the branch | In a program |
> |---|---|
> | a leaf with a number | an array element `a[i]` |
> | the caterpillar's body | the window `[l, r]` |
> | the head | the right end `r`, one step forward in each round |
> | the tail | the left end `l`, which moves forward only |
> | "the body is allowed" | the property that makes a segment **good** (the product is below 20) |
> | every shorter stretch inside the body | every segment `[x, r]` with `l <= x <= r`: all good as well |
> | counting the ways to be at rest ending at this leaf | adding `r - l + 1` to the answer |

![Five leaves with the numbers 2, 5, 3, 1 and 4. For each position of the head a bar shows the caterpillar's body. The tail moves right from leaf 0 to leaf 1 and then to leaf 2 and never moves left.](img/caterpillar.svg)

Here is the caterpillar at work on Ines's lamps. The program prints one line for each position of the head.

{{trace: SRC-06/product.trace.md}}

Look at the last column of the table. At the end the answer is 11, and no line needed more than a glance at the previous line. The tail moved only twice. That is the whole algorithm.

### The idea in plain words

**Think about segments that end at the same place.** Fix a right end `r`. Some segments `[x, r]` are good and some are not. Suppose the rule is "the product is below `K`", and all numbers are at least 1. If `[x, r]` is good, then so is `[x + 1, r]`: it contains fewer factors, so the product cannot be larger. So for a fixed `r` the good left ends form an unbroken run `l, l + 1, ..., r` ending at `r`. There is a smallest good left end, and everything from there to `r` is good.

**Count the run, not the segments.** If the smallest good left end for `r` is `l`, there are exactly `r - l + 1` good segments that end at `r`. Add that number to the answer and move on to `r + 1`. Every good segment ends somewhere, so every one of them gets counted exactly once, at its right end.

**Finding** `l` **for every** `r` **quickly.** Starting again from zero for each `r` would be slow. The caterpillar uses one more fact: the smallest good left end for `r + 1` is **never smaller** than the one for `r`. (A segment `[x, r + 1]` that is good has `[x, r]` inside it, which is good too. So the best start for `r + 1` cannot be to the left of the best start for `r`.) So `l` only ever moves right, and we can keep it from one round to the next.

**The loop in words.**

1. Move the head to `r` and update the state of the window (here: multiply the product by `a[r]`).
2. While the window is **not** good, drop `a[l]` from the state and move `l` one step right.
3. Add `r - l + 1` to the answer.

The property that makes this work has a name: it must be **closed under shrinking**. If a segment is good, every segment inside it is good as well. Products of numbers at least 1 below a limit have this property. Sums of non-negative numbers below a limit do too. "At most `k` odd numbers" does too. "The numbers are all different" does too, which is the idea behind [[SRC-06.03]]. A rule like "the sum is exactly 8" does **not**: a bigger window can be good while a smaller one inside it is not.

### A tiny example by hand

Take the lamps `2 5 3 1 4` with limit `K = 20`. The trace above reads like this:

- `r = 0`: product 2. Good. One segment (`[2]`).
- `r = 1`: product 10. Good. Two segments end here (`[5]` and `[2 5]`).
- `r = 2`: the product would be 30, which is at least 20. Drop the 2 from the left. Product 15. Two segments end here (`[3]` and `[5 3]`).
- `r = 3`: the product stays 15, because `a[3] = 1`. Three segments end here.
- `r = 4`: the product would be 60. Drop the 5: product 12. Three segments end here (`[4]`, `[1 4]`, `[3 1 4]`).

The total is 1 + 2 + 2 + 3 + 3 = 11. At `r = 4` the loop dropped the 5 and the product became 12, which is below 20, so it stopped there. It did not drop the 3 as well, even though that would also give a good window. That detail matters: we want `l` as **small** as possible, because the smaller `l` is, the more good segments end at `r`. So we stop shrinking the moment the window becomes good.

### The precise version

Define a window as `[l, r]`, the elements `a[l], ..., a[r]`, and let `good(l, r)` be the property. We need one fact about it:

> If `good(l, r)` holds and `l <= x <= y <= r`, then `good(x, y)` holds.

Then for each `r` let `L(r)` be the smallest `l <= r + 1` such that `good(l, r)` holds (with the empty window `l = r + 1` always counted as good). The answer is the sum of `r - L(r) + 1` over all `r`. The sweep computes every `L(r)` in order. Here is the same idea written as a small function that returns the whole list, for a sum limit instead of a product, which shows what the sweep produces:

{{code: SRC-06/snippets.cpp region=left-ends}}

It returns the list `L(0), L(1), ...`. This list never goes down, and the tests in the snippet file check both that and the definition. In a contest, you rarely store the list. You add `r - l + 1` as you go, as in the template below, which works for any property that is closed under shrinking.

{{code: SRC-06/product.contest.cpp region=snippet}}

The three small functions describe the window: `add` puts `a[r]` in, `drop` takes `a[l]` out, and `bad` says whether the window breaks the rule. The loop itself is always the same.

### Why it works

**In one breath.** For each right end the good left ends form a run that stops at `r`, and the start of that run never moves left as `r` grows, so one pass with a pointer that only moves right finds every run.

**The full argument.** We prove two things.

*Claim 1: the loop finds `L(r)` correctly.* Suppose, as an induction, that at the start of round `r` the pointer `l` equals `L(r - 1)` (or `0` at the start). Every segment `[x, r]` with `x < L(r - 1)` contains `[x, r - 1]`, which is bad by the definition of `L(r - 1)`, so `[x, r]` is bad because the property is closed under shrinking. So `L(r) >= L(r - 1) = l`: nothing to the left of `l` can be good. The loop then moves `l` to the right while the window is bad. It stops at the first `l` where `[l, r]` is good, which is exactly the smallest good left end at or after the old `l`, and so it is `L(r)`. The loop always stops, because at `l = r + 1` the window is empty and the empty window is good.

*Claim 2: the sum is the right count.* A good segment `[x, y]` is counted in round `y` if and only if `L(y) <= x <= y`. By the definition of `L(y)`, `x >= L(y)` and `[x, y]` good are equivalent for `x <= y`: if `x >= L(y)`, then `[x, y]` is inside the good window `[L(y), y]`, and if `x < L(y)` then it is not good. So every good segment is counted once.

**Check on the tiny example.** In round `r = 2` the old `l` is 0. The window `[0, 2]` has product 30, which is bad, so `l` moves to 1; `[1, 2]` has product 15, which is good, so it stops. Claim 1 says every segment starting at 0 and ending at 2 or later is bad. Indeed `[0, 3]` has product 30 and `[0, 4]` has product 120.

### What it costs

The head visits each index once. The tail also visits each index at most once, because it only moves right and cannot pass the head by more than one step. So the loop does at most `2n` steps in all, plus the work of `add` and `drop`. For products and sums that is `O(1)` each, so the total time is `O(n)`.

The table below was produced by a program. It counts what the naive method has to look at, which is every segment, next to the pointer steps of the sweep.

{{code: SRC-06/work.run.md}}

The naive count grows with the square of `n`. The sweep grows with `n`. At `n = 100,000` that is five billion against two hundred thousand.

The answer itself can be large: with `n` numbers all equal to 1, every segment is good, so the answer is `n(n + 1) / 2`. For `n = 2 · 10^5` that is about 2 · 10^10, which does not fit in a 32-bit `int`. Use `long long` for the count.

### Example problem E1: small products

> **Problem.** You are given `n` integers `a_1, ..., a_n`, each at least 1, and a limit `K`. Count the contiguous segments whose **product** is strictly less than `K`.
>
> Limits: `1 <= n <= 2 · 10^5`, `1 <= a_i <= 10^9`, `1 <= K <= 10^9`.
>
> Sample input: `5 20` and `2 5 3 1 4`. Sample output: `11`.

**Plan.**
1. **Is the property closed under shrinking?** Removing a factor from the end of a segment divides the product by a number that is at least 1, so the product cannot grow. Yes.
2. **State.** One number: the product of the current window.
3. **Loop.** Multiply in `a[r]`. While the product is at least `K` and the window is not empty, divide by `a[l]` and move `l`. Add `r - l + 1`.
4. **Overflow.** Before multiplying, the product is below `K <= 10^9`. After multiplying by `a[r] <= 10^9`, it is below `10^18`, which fits in `long long` (largest value about 9.2 · 10^18).
5. **Division is exact.** The product is made of the very numbers in the window, so dividing by `a[l]` gives back the product of what remains. No fractions appear.

{{code: SRC-06/product.teach.cpp region=solve}}

The sample runs the same way as the table above, and the answer is 11.

The program was compared with a brute-force program that, for each left end, extends the segment one element at a time and stops as soon as the product reaches `K`. The 1,000 random inputs have 1 to 10 numbers and come in three kinds: numbers up to 3 with a limit up to 40, numbers up to 9 with a limit up to 40, and numbers up to `10^9` with a limit up to `10^9`. The hand-made inputs include a single element equal to 1 with limit 1 (answer 0) and limit 2 (answer 1), five ones with limit 2 (every segment is good, answer 15), three huge numbers (`10^9` each, limit `10^9`: nothing is good), and a case with a number equal to the limit in the middle of small ones.

**Cost.** `O(n)` time and `O(1)` extra space.

**Contest version.** The template from the "precise version" part does the same job with the three small functions. It passed the same tests. The version above is easier to read; the template is easier to reuse when the property changes.

### Where the picture breaks

- **A caterpillar is a single body; a window is a pair of numbers.** The caterpillar picture makes the "two ends, both moving forward" idea clear. It does not show the **state** that the program keeps: the product, the sum or the counters. If you forget to update the state when the tail moves, the picture still looks right but the program is wrong.
- **A caterpillar can pause; the loop cannot start the head without finishing the tail.** In the program, one round is "head moves, then tail moves as far as needed". The order matters: the tail only moves after the new leaf is in.
- **A real caterpillar may eat leaves behind it.** A window only *removes* what the tail passes if you write the code that does so. Dropping `a[l]` from the state is a line of code, not a free side effect.
- **Not every rule lets the tail follow.** The caterpillar works because shorter bodies are always allowed when a longer one is. A rule like "the product is exactly `K`" breaks that, and so does "the sum is positive" when negative numbers are allowed. We return to this in [[SRC-06.04]].

### Mistakes and misconceptions

> [!watch] Adding `1` instead of `r - l + 1`
> It is tempting to add one for each round, as if each round found one good segment. A round finds **all** good segments ending at `r`, and there are `r - l + 1` of them. On `1 1 1` with limit 2 every segment is good and the answer is 6, but adding one per round gives 3.

> [!watch] Forgetting that the window can become empty
> If a single element is already too big (for example `a[r] = 10^9` with `K = 5`), the loop must drop it, and the window is empty with `l = r + 1`. Without the guard `l <= r` the loop would walk off the end of the array or divide by the wrong number. The empty window adds `r - l + 1 = 0`, which is correct.

> [!watch] Shrinking too far
> The loop must stop the moment the window is good. Running it "one more time to be safe" loses good segments from the count. The smallest good `l` is the whole point.

> [!watch] Using `int` for the answer
> The count can be about `n^2 / 2`. For `n = 2 · 10^5` that is about `2 · 10^10`, far above the limit of a 32-bit `int` (about `2.1 · 10^9`). Declare the counter as `long long`. The single term `r - l + 1` is at most `n`, so it is safe as an `int`; only the running total needs the wider type.

> [!watch] Applying the loop to a property that is not closed under shrinking
> "The sum is exactly `x`" is not closed under shrinking, because removing an element changes the sum in the wrong way. The loop still runs, but it counts the wrong things. Always test: if a long segment is good, is every segment inside it good?

> [!watch] Overflowing the product
> The product of the window can be as large as `K · a[r]` right before the check. With `K` and `a_i` both up to `10^9`, that is `10^18`, which fits. With limits of `10^12` it does not. Check the bound before you pick the type, or use division in the loop instead (`product > (K - 1) / a[r]`).

> [!watch] Dividing by a zero
> Products need numbers that are at least 1 for this trick. A zero makes every product zero, and dividing it back out is impossible. If zeros are allowed, treat them separately (a zero cuts the array into pieces), or use a different state.

### Check yourself

**One right endpoint, several answers** For [1, 2, 1] count nonempty contiguous ranges with sum at most 3. When the last 1 arrives, which ranges ending there can you count in one step?

<details class="answer">
<summary>Show the reasoning</summary>

The whole window totals 4. Remove the first 1 and the sum becomes 3. Both [2, 1] and [1] now fit. A shorter suffix cannot cost more because all entries are nonnegative. The three right endpoints contribute 1, 2 and 2 ranges, making 5. Counting only the longest at each endpoint gives 3.

</details>

**1. Predict.**
On the lamps `2 5 3 1 4` with limit 20, what is the product of the window at the end of round `r = 3`, and how many good segments end there?

<details class="answer">
<summary>Show answer</summary>

The window is `[5 3 1]` with product 15, and three good segments end at `r = 3`: `[1]`, `[3 1]` and `[5 3 1]`. The row `r = 3` of the table says the same.

</details>

**2. Find the bug.**
A student replaces `count += r - l + 1;` with `++count;`. On `1 1 1` with `K = 2`, what does the program print, and what should it print?

<details class="answer">
<summary>Show answer</summary>

It prints 3 and the right answer is 6. All six segments have product 1, which is below 2, but the student counts only one per round. Each round should add the number of left ends that work, which is `r - l + 1`: 1, 2 and 3.

</details>

**3. Why the guard?**
The loop is `while (l <= r && product >= K)`. What happens with `K = 1` and the array `5` if the guard `l <= r` is removed?

<details class="answer">
<summary>Show answer</summary>

Every product is at least 1, so with `K = 1` nothing is good. After dividing by 5 the product is 1, which is still not below 1, and the loop would continue with `a[1]`, which is outside the array. With the guard the loop stops at `l = 1 = r + 1`, the window is empty and `r - l + 1 = 0` is added. The answer is 0.

</details>

**4. Count by hand.**
For the array `3 1 2` with `K = 7`, what does the sweep add in each round, and what is the total?

<details class="answer">
<summary>Show answer</summary>

The products of all segments are 3, 1, 2, 3, 2 and 6, all below 7. Round `r = 0` adds 1, round `r = 1` adds 2 and round `r = 2` adds 3: the product stays 6 and the window stays `[0, 2]`. The total is 6, which is all six segments.

</details>

**5. How many steps?**
For `n = 10^5`, how many times can the body of the `while` loop run in total over the whole sweep?

<details class="answer">
<summary>Show answer</summary>

At most `10^5` times. Each run of the body moves `l` one step to the right, and `l` never moves left and never goes beyond `n`. So the body runs at most `n` times in total, even if one single round runs it many times. With the `n` steps of the head, the loop makes at most `2 · 10^5` steps.

</details>

**6. Change the rule.**
How do you change the program to count segments whose product is **at most** `K`? Is the property still closed under shrinking?

<details class="answer">
<summary>Show answer</summary>

Change `product >= K` to `product > K`. The property "product at most `K`" is still closed under shrinking, for the same reason: removing a factor that is at least 1 cannot make the product bigger. The overflow bound is unchanged: before multiplying, the product is at most `K`, so after multiplying it is at most `K · a[r]`.

</details>

### Variants and extensions

- **A sum limit** instead of a product limit: keep a running sum and subtract `a[l]` when the tail moves. The numbers must be non-negative; see [[SRC-06.04]] for what goes wrong otherwise.
- **At least instead of at most.** For "the sum is at least `S`" (non-negative numbers), growing a segment keeps it good, so the roles flip: for each `r`, the good left ends are `0, 1, ..., L'(r)`, a run that **starts** at 0. Count `L'(r) + 1` in each round. [[SRC-06.02]] shows the shortest and longest versions of this shape.
- **Counting windows of fixed length** that satisfy a rule: no pointer logic is needed; slide a window of length `m` and update the state in `O(1)` ([[SRC-06.03]] has an example with letters).
- **A property with a different state.** Counters of odd numbers, a count of zeros, a table of letter counts. The loop is the same; only the state changes. [[SRC-06.03]] works out the table version.
- **A set structure as the state.** Sometimes the state is a `multiset` and the property is its range; then `add` and `drop` cost `O(log n)` and the sweep costs `O(n log n)` ([[SRC-06.04]]).

### What to practise next

- **Drill 1:** change the program to count segments with sum at most `S` for non-negative numbers, and check it against a double loop on 50 random arrays.
- **Drill 2:** write the "at most `k` odd numbers" version. What is the state, and what do `add` and `drop` do?
- **Drill 3:** on paper, find `L(r)` for every `r` for the array `1 4 2 3 1` with sum limit 5, then check that the list never goes down.

### Quick recap

- To count good segments, fix the right end `r` and count the good left ends: `r - l + 1` of them.
- The rule must be **closed under shrinking**: every segment inside a good segment is good.
- Then the smallest good left end never moves left as `r` grows, so `l` is a pointer that moves right only.
- Each round: add `a[r]` to the state, drop from the left while the window is bad, add `r - l + 1`.
- The total number of steps is at most `2n`, so the sweep is `O(n)` plus the cost of the state.
- The answer can reach `n^2 / 2`, so the counter is a `long long`.
- If the rule is not closed under shrinking, the sweep gives wrong answers and does not warn you.
