---
id: CPX-02.05
title: "Solving recurrences (substitution, recursion trees, the master theorem)"
level: L4
hard: false
prereqs: [CPX-01]
cues: ["solve a recurrence", "master theorem", "recursion tree", "substitution method", "T(n) = 2T(n/2) + n", "cost of a recursive function", "divide and conquer complexity"]
---

> [!story] The letter that asks for copies
> A memo goes to one manager, who does an hour of work and sends a copy to each of two deputies. Each deputy does half an hour and sends two copies on, and so on until the work is too small to split. How many hours does the whole firm spend?
>
> The answer depends on two races: how fast the number of people grows, and how fast each person's share shrinks. This section turns that race into three lines you can apply in a minute, and shows where they stop.

A recursive function's running time is described by a **recurrence**: the cost of size `n` written in terms of smaller sizes. `T(n) = 2T(n/2) + n` says "two halves, plus linear work here". This section gives three ways to solve one: draw the tree, guess and prove, or apply the master theorem.

### The picture: an organisation chart

> [!picture] Work by level of the chart
> Draw who sends memos to whom. Every row of the chart is one level of recursion. Add the hours across a row, then add the rows.
>
> | In the firm | In the recurrence |
> |---|---|
> | one employee | one call |
> | the number of deputies each has | `a` |
> | how much smaller their task is | factor `b` |
> | hours spent by one employee | `f(n)`, the work outside recursive calls |
> | a row of the chart | one level: `a^i` calls of size `n / b^i` |
> | the bottom row | the base cases |

![A binary tree with sizes 16, 8, 8, then four 4s, then eight 2s; every level sums to 16.](img/tree.svg)

### The idea in plain words

**Level** `i` **has** `a^i` **calls of size** `n / b^i`**.** The depth is `log_b n`. The total is the sum of the level costs. Three things can happen: the levels grow as you go down, stay equal, or shrink. Growing means the leaves dominate; shrinking means the root dominates; equal means every level matters, giving the extra logarithm.

### A tiny example by hand

> [!pause] Before the table: predict
> With three children per call instead of two, how many times larger is the total for `n = 16`?

{{trace: CPX-02/master.trace.md}}

With two children each level costs 16. With three, each level is half as large again as the one above, and the bottom row alone is `81`.

### The precise version

**Master theorem (the form used in contests).** For `T(n) = a T(n/b) + Θ(n^d)` with `a >= 1`, `b > 1`, `d >= 0`:

| case | condition | result |
|:---|:---|:---|
| leaves win | `a > b^d` | `Θ(n^(log_b a))` |
| balanced | `a = b^d` | `Θ(n^d log n)` |
| root wins | `a < b^d` | `Θ(n^d)` |

**Substitution.** Guess a bound `T(n) <= c g(n)`, assume it for smaller sizes, and prove it for `n` with the same constant `c`.

**Recursion tree.** Write the cost of level `i`, then sum the series.

The program below computes `T(n)` exactly for `T(n) = a T(n/b) + n^d`, so you can compare with the prediction.

{{code: CPX-02/master.teach.cpp region=solve}}

Rules to remember:

1. **Compare** `a` **with** `b^d`**,** not with `d`.
2. **The subproblems must be of the same size,** `n/b` up to rounding.
3. **Floors and ceilings do not change the order** for these forms.
4. **The base case affects the constant,** not the order.

### Why it works

**In one breath.** The level costs form a geometric series with ratio `a / b^d`.

**Proof.** Level `i` costs `a^i * (n / b^i)^d = n^d * (a / b^d)^i`. Let `r = a / b^d` and `L = log_b n`. The total is `n^d (1 + r + ... + r^L)`. If `r < 1` the sum is bounded by `1 / (1 - r)`, giving `Θ(n^d)`. If `r = 1` there are `L + 1` equal terms, giving `Θ(n^d log n)`. If `r > 1` the sum is within a constant of its last term `n^d r^L = a^L = n^(log_b a)`.

**Check on the tiny example.** `a = 2, b = 2, d = 1`: `r = 1`, five levels of 16 give 80. With `a = 3`: `16 (1 + 1.5 + 2.25 + 3.375 + 5.0625) = 211`, matching the column total. ✓

**Substitution on merge sort.** Claim `T(n) <= 2 n log2 n` for `n >= 2`, when `T(n) = 2 T(n/2) + n` and `T(1) = 1`. Base: `T(2) = 4 <= 4`. Step: `T(n) <= 2 * 2 (n/2) log2(n/2) + n = 2 n log2 n - 2n + n <= 2 n log2 n`. The same constant appears on both sides, which is required.

**The trap in substitution.** Guessing `T(n) <= c n` and writing `T(n) <= 2 c (n/2) + n = (c + 1) n = O(n)` is wrong: the constant grew. An induction that needs a larger constant at each level proves nothing.

### What it costs

Applying the theorem is arithmetic. The exact program visits one child per level, `O(log n)`, because all children are identical. A real recursion of that shape would visit all of them.

{{code: CPX-02/master.contest.cpp region=snippet}}

### Example problem E1: the memo count

> **Problem.** `T(n) = n^d` for `n < b`, else `a T(floor(n/b)) + n^d`. Compute `T(n)`.
>
> Limits: `1 ≤ a ≤ 4`, `2 ≤ b ≤ 5`, `0 ≤ d ≤ 2`, `1 ≤ n ≤ 10^6`.
>
> Example: `2 2 1 8` gives `32`.

**Plan.** Recurse, or loop over levels keeping the number of calls.

**Testing.** Compared with a bottom-up table that computes every `T(m)` up to `n`.

### Worked classifications

| recurrence | `a`, `b^d` | answer | where seen |
|:---|:---|:---|:---|
| `T(n/2) + 1` | 1, 1 | `log n` | binary search |
| `2T(n/2) + 1` | 2, 1 | `n` | visiting a balanced tree |
| `T(n/2) + n` | 1, 2 | `n` | keep one half after a scan |
| `2T(n/2) + n` | 2, 2 | `n log n` | merge sort |
| `4T(n/2) + n` | 4, 2 | `n^2` | naive splitting multiplication |
| `3T(n/2) + n` | 3, 2 | `n^1.585` | Karatsuba |
| `2T(n/2) + n^2` | 2, 4 | `n^2` | heavy combine |

**When the theorem does not apply.** `T(n) = 2T(n/2) + n log n` falls between cases; the tree gives level costs `n (log n - i)`, summing to `Θ(n log^2 n)`. Unequal parts such as `T(n/3) + T(2n/3) + n` also need the tree: every full level costs at most `n`, and the depth is between `log_3 n` and `log_{3/2} n`, so the total is `Θ(n log n)`. Subtracting sizes, such as `T(n - 1) + n`, is a plain sum: `Θ(n^2)`.

### Worked example: parts that do not add up to the whole

Take `T(n) = T(n/2) + T(n/4) + n`. The children together have size `3n/4`. So each level costs at most three quarters of the one above:

`n · (1 + 3/4 + 9/16 + …) = 4n`.

The answer is `Θ(n)`, without a logarithm. The same reasoning explains finding the median in guaranteed linear time. There the recurrence is `T(n) = T(n/5) + T(7n/10) + n`, with parts that add up to `9/10`, and so at most `10n`.

Remember the test: add up the fractions. Below 1, the root dominates. Exactly 1, every level costs the same, and a logarithm appears. Above 1, the leaves win.

### Where the picture breaks

> [!picture] Where the chart stops helping
> The chart assumes everyone in a row is alike.
>
> | The picture says | What to remember |
> |---|---|
> | all deputies get equal work | quick sort's split varies; use expectations or worst case |
> | nobody repeats another's task | overlapping subproblems need memoisation and count distinct states instead |
> | work depends on size only | early exit or pruning makes the bound loose |
> | the chart is shallow | depth `n` overflows the call stack even when time is fine |

### Mistakes and misconceptions

> [!watch] Matching the shape instead of the numbers
> `3T(n/2) + n` looks like merge sort but is `n^1.585`.

> [!watch] Forgetting the leaves
> `4T(n/2) + 1` has `n^2` leaves. Adding only the root's work misses almost everything.

> [!watch] Using the theorem on T(n-1)
> `b` must be greater than 1. Subtracting is a different kind of recurrence.

> [!watch] A constant that grows during the proof
> You assume `T(n/2) <= c·n/2` and arrive at `(c + 1)·n`. "That is still linear" is wrong, because the constant grows by 1 on each of the `log n` levels. The step must give back **the same** `c`. If it does not, the guess is too small.

> [!watch] Counting work twice
> In merge sort `f(n)` is only the merging: `n` steps. If you write `f(n) = n log n`, "because sorting costs that much", you count the children again and get `n log² n`. Ask what the function does itself, without what its calls do.

> [!watch] Ignoring hidden copies
> Binary search on `n = 10^5` elements needs 17 calls. If the vector is passed **by value**, each call copies all 100,000 elements, and the search costs more than a plain loop. The recurrence is no longer `T(n/2) + 1`. Pass `const vector<int>&`, and give the borders as numbers.

> [!watch] Taking `n` levels instead of `log n`
> With halving, 1,024 becomes 1 after 10 steps. If you draw one level for each element, you get `n · n` for merge sort instead of `n · log n`. Only a call on `n - 1` has `n` levels. Write down the sizes of the first levels: 1024, 512, 256 …

### Check yourself

**1. Predict.** Order of `T(n) = 4T(n/2) + n^2`?

<details class="answer">
<summary>Compare 4 with 2^2</summary>

`Θ(n² log n)`. Four calls of half size cost `4 · (n/2)² = n²` again, so all `log n` levels are equal.

</details>

**2. True or false.** `T(n) = 8T(n/2) + n^2` is `Θ(n^3)`.

<details class="answer">
<summary>8 against 4</summary>

True. There are `n^(log2 8) = n³` leaves, and they outweigh the `n²` at the root.

</details>

**3. Find the flaw.** "`T(n) = 2T(n/2) + n <= cn` because `2c(n/2) + n = O(n)`."

<details class="answer">
<summary>Look at the constant</summary>

It becomes `c + 1`. The claim is false: the answer is `n log n`.

</details>

**4. What changes if...** merge sort split into three parts, merging in `O(n)`?

<details class="answer">
<summary>a = 3, b = 3</summary>

Still balanced: `Θ(n log n)`, with a different base of logarithm, which is only a constant.

</details>

**5. Compute by hand.** `T(8)` for `T(n) = 2T(n/2) + n`, `T(1) = 1`.

<details class="answer">
<summary>Build upwards</summary>

32. Step by step: `T(2) = 4`, `T(4) = 12`, `T(8) = 24 + 8`.

</details>

**6. Explain it back.** Why is it `a` against `b^d`?

<details class="answer">
<summary>One level to the next</summary>

Going down multiplies the number of calls by `a` and divides each cost by `b^d`.

</details>

### Worked example: a tree with unequal branches

Take `T(n) = T(n/3) + T(2n/3) + n` with `n = 81`.

| level | call sizes | work on level |
|:---:|:---|:---:|
| 0 | 81 | 81 |
| 1 | 27, 54 | 81 |
| 2 | 9, 18, 18, 36 | 81 |
| 3 | 3, 6, 6, 12, 6, 12, 12, 24 | 81 |

As long as no branch has ended, each level costs exactly `n`, because the two children's sizes add to the parent's. The shortest branch, always taking a third, ends after about `log_3 n` levels. The longest, always taking two thirds, ends after `log_{1.5} n` levels. Below the first of these, levels cost less than `n`. So the total lies between `n log_3 n` and `n log_{1.5} n`, and both are `Θ(n log n)`.

The same picture shows why quick sort with a split of one tenth and nine tenths is still `n log n`. Only the base of the logarithm changes.

### Worked example: substitution for a lower bound

To show `Θ`, prove both sides. For `T(n) = 2 T(n/2) + n` with `n` a power of two, claim `T(n) >= n log2 n`. The step is `T(n) >= 2 (n/2) (log2 n - 1) + n = n log2 n`. The base `T(1) = 1 >= 0` holds. Together with the upper bound, the order is `Θ(n log n)`.

### Worked example: substitution that needs a stronger claim

Claim `T(n) <= c n` for `T(n) = 2 T(n/2) + 1`. The step gives `c n + 1`, which is not below `c n`. The claim is true in order but too weak to carry the induction. Strengthen it to `T(n) <= c n - 1`. Then `2 (c n/2 - 1) + 1 = c n - 1`, and the step closes. Subtracting a lower-order term from the guess is the standard repair.

### Changing the variable

`T(n) = 2 T(sqrt n) + log2 n` looks strange. Put `m = log2 n` and `S(m) = T(2^m)`. Then `S(m) = 2 S(m/2) + m`, the merge sort recurrence, so `S(m) = m log m` and `T(n) = log n x log log n`.

### A two-minute checklist

1. Write the recurrence from the code, including hidden copies.
2. Are all children the same size, `n/b`? If not, draw the tree.
3. Compute `b^d` and compare with `a`.
4. Sanity check with a small value computed by hand or by a program.

### Change one thing

Make the combine step `Θ(1)` but keep two halves and add `Θ(n)` work only at the root. Predict the order. The recursion costs `Θ(n)` from its leaves, the root adds `Θ(n)`, total `Θ(n)`.

### Variants and extensions

- **Akra–Bazzi.** It solves recurrences with unequal parts, such as `T(n) = T(n/3) + T(2n/3) + n`. Find `p` with `(1/3)ᵖ + (2/3)ᵖ = 1`. Here `p = 1`, and the result is `n log n`.
- **Linear recurrences** such as Fibonacci have exponential solutions.
- **Recurrences with** `sqrt(n)` become ordinary ones after substituting `m = log n`.
- **In practice.** The next section reads such recurrences off real programs ([[CPX-02.06]]).

### What to practise next

- Draw the tree for `T(n/3) + T(2n/3) + n` for `n = 81`.
- Prove `T(n) = T(n-1) + n` is `n(n+1)/2` by induction.
- Continue with divide-and-conquer recurrences.

### Quick recap

- Level `i`: `a^i` calls of size `n/b^i`.
- Compare `a` with `b^d`.
- Substitution needs the same constant.
- Unequal or subtracting recurrences: draw the tree.
