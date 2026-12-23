---
id: CPX-01.02
title: "Complexity classes"
level: L1
hard: false
prereqs: [CPX-01.01]
cues: ["complexity classes", "O(1)", "O(log n)", "O(sqrt n)", "O(n log n)", "O(n^2)", "O(n^3)", "O(2^n)", "O(n!)", "polynomial", "exponential", "halving", "harmonic sum", "growth table", "recognise the class from code"]
---

### A menu of growth rates

After [[CPX-01.01]] you can count the steps of a loop and write `O(n)` or `O(n²)`. But real programs show more shapes than those two. A binary search takes `O(log n)`. A trial division takes `O(√n)`. A sort takes `O(n log n)`. A program that tries every subset takes `O(2ⁿ)`. Each of these has a name, a typical look in code, and a typical size of input it can handle.

This section is the menu. You will learn the nine classes that cover almost all contest programs, how to recognise each one from the shape of the code, and how much time each takes when `n` grows. The goal is a fast reflex: you read a loop, and a class name appears in your head, along with a feeling for how big `n` may be.

> [!picture]
> **Everyday picture: bars of steps at n = 1000, with a budget line.** Imagine one bar for each class, as long as the number of steps it needs when `n = 1000`. The scale is logarithmic: each tick to the right is a thousand times more. A dashed line marks what a computer can do in about one second, roughly a hundred million steps. Bars that stay on the left of the line are fast enough. Bars that cross it are too slow.
>
> | In the picture | In the program |
> |---|---|
> | One bar | one complexity class |
> | Length of the bar | steps needed at `n = 1000` |
> | One tick to the right | a thousand times more steps |
> | The dashed line | the budget: about `10⁸` steps in one second |
> | A bar that crosses the line | a method that is too slow for this `n` |
> | A bar that runs off the page | a method that is hopeless at this `n` |

![Bars of steps at n = 1000: log n and sqrt n are tiny, n log n is 10 thousand, n squared a million, n cubed a billion, and 2 to the n and n factorial run off the page](img/bars.svg)

### The idea in plain words

Here are the nine classes, from fastest to slowest, with the code shape that usually gives rise to each:

| Class | What it looks like in code | Typical example |
|---|---|---|
| `O(1)` | a formula, no loop | the sum `n(n+1)/2` |
| `O(log n)` | the range is halved or doubled each round | binary search |
| `O(√n)` | a loop that stops when `i * i > n` | trial division |
| `O(n)` | one pass over the input | the sum or the maximum |
| `O(n log n)` | a sort, or `n` operations that each cost `log n` | sorting, `n` inserts into a `set` |
| `O(n²)` | two nested loops over the input | all pairs |
| `O(n³)` | three nested loops over the input | all triples |
| `O(2ⁿ)` | every subset, or a choice repeated `n` times | all subsets |
| `O(n!)` | every order of the items | all permutations |

The first seven are *polynomial*: the exponent is a fixed number. The last two are not. They are called *exponential* and *factorial*, and they behave very differently from the rest, as you will see below.

### The precise version: how fast they grow

Here are the steps for `n` from 10 up to a million, and the time those steps take at `10⁸` steps per second:

{{code: CPX-01/growth.run.md}}

The table assumes `10⁸` steps per second. At `n = 100`, a cubic loop takes an estimated 0.01 seconds, while `2ⁿ` steps would take about `4 · 10¹⁴` years. At `n = 1,000`, the quadratic and cubic estimates are 0.01 seconds and 10 seconds. At `n = 10⁶`, the estimates are 0.2 seconds for `n log₂ n`, 2.8 hours for `n²` and 317 years for `n³`. The point is how the estimates separate as the input grows.

Three habits come out of this table:

1. **Polynomial classes separate by the power of** `n`. Each extra power multiplies the time by `n`.
2. **Exponential classes cannot be rescued by hardware.** A computer ten times faster does not move `2ⁿ` much. It lets you add three to `n`, from 26 to 29, as [[CPX-01.03]] shows.
3. `O(log n)` **is almost free.** Even for `n = 10¹⁸`, a halving loop needs about 60 steps.

### Seeing each class in code

The logarithmic and square-root shapes are loops where the counter moves by multiplication, or stops early:

{{code: CPX-01/snippets.cpp region=count-log-loops}}

For `n = 1000`, `halvingSteps` gives 10: the sequence is `1000, 500, 250, 125, 62, 31, 15, 7, 3, 1`.

{{trace: CPX-01/halving.trace.md}}

`doublingSteps` counts the same number of rounds going up instead of down. `sqrtSteps(1000)` gives 31, and `sqrtSteps(10⁶)` gives 1000. The last function is a trap, and we will meet it in Example 2. First, the three expensive classes, and a sort that is counted:

{{code: CPX-01/snippets.cpp region=class-counters}}

`trialDivisionSteps` tests divisors `2, 3, …` while `d * d <= n`. For a prime such as `1,000,003` it tries all 999 candidates, which is about `√n`. A divisor larger than `√n` always pairs with one smaller than `√n`, so there is no need to look further. `subsetCount(10)` visits 1,024 masks, and `permutationCount(5)` visits 120 orders. `mergeComparisons` sorts by splitting in half and merging, and it counts each comparison. Its count stays near `n log₂ n`. [[CPX-01.07]] shows exactly why.

### Example 1 · Reading the growth table

*Question:* a method takes `2ⁿ` steps. Can it handle `n = 40`?

At `n = 40`, `2⁴⁰ ≈ 1.1 · 10¹²` steps. At `10⁸` steps per second that is about `11,000` seconds, which is three hours. At `n = 50` it takes 130 days. So the answer is "only with a long wait", and "no" for any contest. The usable limit is the largest `n` whose steps fit in about `10⁸`. That is `n = 26`, since `2²⁶ ≈ 6.7 · 10⁷` and `2²⁷ ≈ 1.3 · 10⁸`.

*Question:* a method takes `n log n` steps. Can it handle `n = 10⁶`?

`10⁶ · 20 = 2 · 10⁷` steps, so about 0.2 seconds. Yes, with room to spare.

The pattern is always the same: compute the number of steps, divide by `10⁸`, and look at the time.

### Example 2 · Name the class from the code

Four loops. Give each a class before reading on.

**A.** `for (i = 1; i <= n; i *= 2)`: `i` doubles, so there are `log₂ n` rounds. Class: `O(log n)`.

**B.** `for (i = 1; i * i <= n; ++i)`: stops at `√n`. Class: `O(√n)`.

**C.** `for (i = 1; i <= n; ++i) for (j = 1; j <= n; j *= 2)`: the outer loop runs `n` times, and each time the inner loop runs `log n` times. Multiply: `O(n log n)`.

**D.** `for (i = 1; i <= n; i *= 2) for (j = 1; j <= i; ++j)`: this is the function `doublingNestedSteps`. The inner loop runs `1, 2, 4, 8, …` times. The sum `1 + 2 + 4 + … + 2ᵏ` equals `2ᵏ⁺¹ - 1`, which is less than `2n`. So the class is `O(n)`, not `O(n log n)`. For `n = 1000` it makes 1,023 steps.

The last one shows why "one loop of `log n` rounds with an inner loop" is not automatically `n log n`. You have to check how many rounds the inner loop makes *each time*. When the inner loop grows geometrically, the last round pays for almost everything.

### Example 3 · A loop over multiples

This loop looks quadratic. It is not:

{{code: CPX-01/snippets.cpp region=harmonic}}

For every `i` it visits `i, 2i, 3i, …` up to `n`. That is `n / i` steps for `i`, so the total is `n/1 + n/2 + n/3 + … + n/n`. The sum `1 + 1/2 + 1/3 + …` grows like `ln n` (the *harmonic series*). So the total is about `n ln n`:

{{code: CPX-01/harmonic.run.md}}

The last column settles near 1. The loop is `O(n log n)`. This is the shape of the sieve of Eratosthenes, and it appears in many counting-by-multiples tasks. The cost per `i` shrinks as `i` grows, so the sum is far smaller than `n²`.

> [!why]
> **Why halving gives** `log n` **and why** `n log n` **appears so often.** Start at `n` and keep halving until you reach 1. The number of rounds is the exponent `k` in `2ᵏ ≈ n`, which is `k = log₂ n`. This is the definition of the binary logarithm, and it explains every logarithm in this topic. A structure that cuts the problem in half each round has `log n` levels. Now think of work spread over those levels. If each level does about `n` work in total (merge sort merges `n` items per level), the cost is `n · log n`. If a single operation costs `log n` (a `set` insert walks down `log n` levels) and you do it `n` times, the cost is again `n log n`. That is why `n log n` is the class of sorting and of "`n` operations on a balanced tree".

### What it costs

The classes also decide how much *room* you have. If the budget is `10⁸` steps, the largest `n` each class can handle is about:

- `O(log n)`: any `n` you could write down.
- `O(√n)`: up to `10¹⁶`.
- `O(n)`: up to `10⁸`.
- `O(n log n)`: a few million.
- `O(n²)`: 10,000.
- `O(n³)`: a few hundred.
- `O(2ⁿ)`: about 26.
- `O(n!)`: 11.

[[CPX-01.03]] derives these numbers and [[CPX-01.04]] turns them into a table you can use when reading a problem.

### Where the picture breaks

The bars show the steps at *one* size, `n = 1000`. Growth is about what happens as `n` changes, and a single bar hides that. Three cautions:

- A class with a smaller exponent can lose for small `n`. An `O(n log n)` method whose steps are expensive may be slower than a simple `O(n²)` loop at `n = 50`. The ordering of the bars only holds for large `n`.
- The scale is logarithmic. A bar twice as long means a thousand times more steps, not twice as many. A glance at the page can fool you.
- The line at `10⁸` is not sharp. [[CPX-01.03]] shows that "a step" runs from a billion to a million per second depending on what it does.

### Common mistakes

> [!watch]
> **Confusing** `O(2n)` **with** `O(2ⁿ)`. Symptom: "it is only a factor of two" about a method that tries all subsets. Cause: reading `2ⁿ` as `2 · n`. Fix: the exponent is `n`. `O(2n)` is `O(n)`. `O(2ⁿ)` is the end of the table.

> [!watch]
> **Treating** `log n` **as** `n`. Symptom: a binary search is described as slow, or a halving loop as linear. Cause: not seeing the multiplication. Fix: if the counter is multiplied or divided each round, the number of rounds is `log n`.

> [!watch]
> **Assuming a loop of** `log n` **rounds inside a loop is** `n log n`. Symptom: a wrong class for a growing inner loop. Cause: the inner loop's size changes. Fix: sum the exact rounds, as in Example 2 D.

> [!watch]
> **Thinking** `n log n` **is nearly as bad as** `n²`. Symptom: an `n log n` method is rejected as "too close to quadratic". Cause: only looking at the shape of the names. Fix: at `n = 10⁶`, `n log n` is 20 million steps and `n²` is a million million.

> [!watch]
> **Calling a square-root loop logarithmic.** Symptom: `for (d = 2; d * d <= n; ++d)` called `O(log n)`. Cause: the stop condition looks like a halving. Fix: `d` grows by one each round, so the rounds number `√n`, which is far larger than `log n`.

> [!watch]
> **Ignoring a hidden factor of** `log n`. Symptom: a loop of `n` rounds with a `set` insert inside is called `O(n)`. Cause: not counting the cost of the library call. Fix: `n` inserts of `O(log n)` each give `O(n log n)`.

> [!watch] **Mixing up `2ⁿ` and `n²`.** Symptom: a method is judged by its values for small `n`: at `n = 4` both give `16`. Cause: they agree at `2` and at `4`, and then they part. At `n = 30` it is `900` against about a billion. Fix: always compare two classes at the size of the task, not at a size that is easy to compute.


### Check yourself

1. **Q1:** What class is `for (i = n; i > 0; i /= 3)`?

<details class="answer">
<summary>Show answer</summary>

`O(log n)`. The base of the logarithm (here 3) only changes a constant factor.

</details>

2. **Q2:** How many subsets does a set of 20 items have, and how many steps is that at one step per subset?

<details class="answer">
<summary>Show answer</summary>

`2²⁰ = 1,048,576`, about a million. If each subset also costs `O(20)` to check, it is about twenty million, still fine.

</details>

3. **Q3:** Which is larger for `n = 1,000,000`: `n log n` or `n √n`?

<details class="answer">
<summary>Show answer</summary>

`n √n = 10⁹` is much larger than `n log n ≈ 2 · 10⁷`. The square root grows far faster than the logarithm.

</details>

4. **Q4:** The loop `for (i = 1; i <= n; ++i) for (j = i; j <= n; j += i)` runs about how many steps for `n = 1000`?

<details class="answer">
<summary>Show answer</summary>

About `n ln n ≈ 6,900`, in fact 7,069. It is the harmonic loop from Example 3.

</details>

5. **Q5:** Why can a computer ten times faster not rescue a `2ⁿ` method?

<details class="answer">
<summary>Show answer</summary>

With ten times the budget you can afford `n` larger by only about `log₂ 10 ≈ 3.3`. Doubling the budget adds only 1 to `n`.

</details>

6. **Q6:** A method in `O(n³)` needs one second for `n = 500`. About how long does it need for `n = 1000`?

<details class="answer">
<summary>Answer</summary>

About eight seconds, because `2³ = 8`. Doubling `n` multiplies the steps by `2` for `O(n)`, by `4` for `O(n²)`, and by `8` for `O(n³)`.

</details>

### Variants and extensions

- **Mixed classes.** `O(n √n)` appears in square-root decomposition. `O(n² log n)` appears when each of `n²` pairs costs a `log`. `O(n · 2ⁿ)` is typical of subset methods that also scan the items.
- `O(n log log n)` is the real cost of the sieve of Eratosthenes. In practice it behaves like a linear method.
- **Polynomial versus exponential.** Problems for which nobody knows a polynomial method are called NP-hard. Contest problems that look like them have small `n` limits (20 to 40), which is the cue to use `2ⁿ` or `n!` search.
- **Memory classes.** The same names apply to memory: a table with `n²` cells is `O(n²)` memory ([[CPX-01.05]]).
- **The inverse Ackermann function** `α(n)` appears for union-find. It is below 5 for every `n` that fits in the universe, so treat it as constant.

### What to practise next

- **Drill 1:** for each of the nine classes, write one loop of your own with that shape, and check the step count with a counter at `n = 100` and `n = 1000`.
- **Drill 2:** use `growth.cpp`'s idea to print the time at `10⁸` steps per second for `n = 10⁵` for every class.
- **Drill 3:** write the harmonic loop for `n = 10⁷`, and time it. Does it stay close to the `n ln n` prediction?

### Quick recap

- The nine classes are `1`, `log n`, `√n`, `n`, `n log n`, `n²`, `n³`, `2ⁿ` and `n!`.
- Multiplication or division of the counter gives `log n`. A stop at `i * i > n` gives `√n`.
- `n log n` is a sort, or `n` operations that each cost `log n`.
- A loop that visits multiples `i, 2i, 3i, …` costs `n ln n`, not `n²`.
- Exponential and factorial methods work only for `n` up to about 25 and 11.
- Compare the step count to `10⁸` to decide if a class is fast enough.
