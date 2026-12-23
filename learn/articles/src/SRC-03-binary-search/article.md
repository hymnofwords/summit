## The 60-second version

**Binary search** finds what you want in sorted data by always looking at the middle and throwing away the half that cannot contain it. Every look halves what is left, so a million items need at most 20 looks and a billion need at most 30. That is O(log n) per search, against O(n) for looking at everything.

It answers three kinds of question:
- **Is x there?** The classic search in a sorted array, with three cases at the middle: found, go right, go left.
- **Where would x go?** `lower_bound(x)` gives the first element ≥ x and `upper_bound(x)` the first element > x. Their difference counts the copies of x, and `upper_bound(R) − lower_bound(L)` counts the values in [L, R].
- **Where does a yes-or-no question flip?** If the answers go no … no yes … yes as a position or a number grows, the boundary is found in O(log n) questions. This is the most powerful form. It finds integer square roots, the smallest number of rows that holds N cans, and, in SRC-05, the best answer to whole optimisation problems.

Write it with the **two-marker template**: lo on a known "no" (or the wall −1), hi on a known "yes" (or the wall n), loop while hi − lo > 1, move whichever marker matches the answer at the middle. At the end hi is the first "yes" and lo the last "no". It never reads outside the array and never loops forever.

On **real numbers** there is no "next number", so run a fixed 100 rounds instead of waiting for a small gap. A loop like `while (hi - lo > 1e-9)` can run forever once the numbers are large.

## Use this when

**The data is sorted, or you can sort it once and search it many times.**
- "n up to 2·10^5 values, then q up to 2·10^5 queries, each asking about a value": sort once, O(n log n), then each query is O(log n). The slow way, O(n · q), is about 4·10^10 steps.
- "The input is given in increasing order": you can search it without sorting.
- Running totals of positive numbers are sorted for free, so "which chapter holds page p?" and "which time slot holds minute t?" are one `lower_bound` each.

**The question is about positions, not values.**
- "How many values are smaller than x?", "at most x?", "between L and R?": `lower_bound` and `upper_bound` as indices.
- "The first and last occurrence of x": `lower_bound(x)` and `upper_bound(x) − 1`, when x is present.
- "The value closest to x": compare the element at `lower_bound(x)` with the one just before it.
- "How many pairs have a total of at most S?": sort, then for each item count the partners after it with `upper_bound(S − a[i])`.

**A yes-or-no question flips exactly once as a number grows.**
- "The smallest k such that…", "the largest x such that…", "the minimum number of…" where checking one candidate is easy: the two-marker template on that number.
- Answers up to 10^18 that you cannot reach by counting up: about 60 questions are enough.
- Square roots and other inverses, computed exactly with integers instead of `sqrt`.

**The answer is a real number.**
- "Print the answer with an absolute or relative error of at most 10^-6", where the answer is the point at which something becomes true or crosses a target: bisection with 100 rounds.

**The structure is not plainly sorted, but a promise still holds.**
- The peak of a list that rises and then falls, the smallest value of a rotated sorted list, the first value ≥ x in a list with no known end, the words that start with a prefix, and a local minimum of an unsorted list that starts by going down.

## When you're stuck on a problem like this

Ask these in order. Each one has caught a real bug or opened a real idea.

1. **What is the yes-or-no question, exactly?** Write it as a sentence: "is a[i] ≥ x?", "do k rows hold at least N cans?", "is this payment enough?". If you cannot write it, you do not have a binary search yet.
2. **Does it flip exactly once?** Check that a "yes" at some point means "yes" everywhere after it. Equal neighbours, repeated values and non-monotone functions are where this fails. "Is a[i] equal to x?" never flips once.
3. **Do I want the first "yes" or the last "no"?** In the template they are hi and lo at the end. Write in a comment which one answers your question.
4. **Are my walls really sure?** lo must be a "no" and hi a "yes", proved, not hoped. For numbers, check that the question can be computed at every middle below hi without overflow.
5. **Which marker moves?** While `hi - lo > 1`, set `hi = mid` for a yes or `lo = mid` for a no. Keep the other marker where it is.
6. **Does the gap fit?** Use `lo + (hi - lo) / 2` when `hi - lo` fits. For very wide signed bounds, use `std::midpoint(lo, hi)` from `<numeric>` and avoid subtracting the endpoints in the loop test too.
7. **Should equality count?** In ascending order, `lower_bound` finds the first value at least x and `upper_bound` the first strictly greater. Test a repeated x to see both boundaries.
8. **Did I check before reading at the result?** `lower_bound` may return n. Test `k < n` before `a[k]`.
9. **Is the range sorted by the same rule I search with?** A vector sorted with `greater` needs `greater` in the search too.
10. **On real numbers: am I using a fixed number of rounds?** Use 100 rounds and `double`, and print with `fixed << setprecision(9)`.
11. **Is the answer really a whole number?** Cents, seconds and items should be searched as integers, not as reals that are rounded at the end.
12. **Does a slow version agree?** Compare with a linear scan on small random tests. Binary search bugs live in the edge cases: an empty array, one element, all equal, x smaller than everything and x bigger than everything.

## Cheat card

**When.** Sorted data searched many times; "where would x go" and "how many in [L, R]"; the first point where a yes-or-no question flips; a real number found to a given precision.

**Steps, the two-marker template.**
1. Write the question ok(i), whose answers go no … no yes … yes.
2. Set lo = a sure "no" (−1 for an array) and hi = a sure "yes" (n for an array).
3. While `lo + 1 < hi`, take `mid = std::midpoint(lo, hi)` in C++20. If `ok(mid)`, set `hi = mid`. Otherwise set `lo = mid`.
4. hi is the first "yes", lo is the last "no".
5. Real numbers: the same loop, but 100 fixed rounds instead of the `while`.

**Costs.**

| Operation | Time |
|---|---|
| One search in n sorted values | O(log n), at most ⌈log₂(n + 1)⌉ looks |
| `lower_bound`, `upper_bound`, `equal_range` on a vector | O(log n) |
| Sort once, then q searches | O(n log n + q log n) |
| Boundary of a question over a range of size z | O(log z) calls of the question |
| Real-number bisection | 100 calls of the question |

**Snippets.** `search.contest.cpp` (is x present), `firsttrue.contest.cpp` (`firstTrue(lo, hi, ok)`), `loan.contest.cpp` (`firstTrueReal(lo, hi, ok)`), and the library calls `lower_bound(a.begin(), a.end(), x) - a.begin()` and `upper_bound(…)`.

**The three most common bugs.**
1. **A loop that never ends.** `lo = mid` with a middle rounded down, or loop parts from two different shapes. Fix: use the two-marker template, or round the middle up when you keep lo.
2. **A wall that is not sure, or that overflows.** hi = 10^9 for a square root up to 10^18, or hi = 10^18 when the question multiplies. Fix: prove each wall, and check the biggest value the question computes.
3. **A precision loop on doubles.** `while (hi - lo > 1e-9)` never ends near 10^9. Fix: 100 fixed rounds.

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They practise counting with two bounds (01), the first point where a question flips (02 and 03) and a real-valued search (04). Plan about an hour and a quarter for all four.

**Run your code locally.** Open `learn/work/SRC-03/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Parcels in a range

Read `n` and `q` (`1 ≤ n, q ≤ 2·10^5`), then `n` parcel weights in any order (`-10^9 ≤ weight ≤ 10^9`, because the scale is badly set), then `q` lines with two integers `L R` (`-10^9 ≤ L, R ≤ 10^9`). For each line print how many parcels weigh at least `L` and at most `R`. If `L > R`, the answer is `0`.

**Sample input**

```input
6 3
5 1 8 3 3 9
3 8
4 4
9 2
```

**Sample output**

```output
4
0
0
```

<details class="spoiler">
<summary>Hint for 01</summary>

Sort once. The number of weights at most `R` is what `upper_bound` for `R` returns as an index. The number below `L` comes from `lower_bound` for `L`. Subtract. Then think about `L > R`: the difference could become negative.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — One parcel, hit exactly

```input
1 2
7
7 7
8 9
```

```output
1
0
```

**Test 2** — All weights equal

```input
4 3
2 2 2 2
2 2
1 3
3 5
```

```output
4
4
0
```

**Test 3** — Negative weights

```input
5 2
-5 -1 0 -5 4
-5 -1
-10 10
```

```output
3
5
```

**Test 4** — The extreme limits

```input
2 1
-1000000000 1000000000
-1000000000 1000000000
```

```output
2
```

</details>

#### 02 · The largest cube

Read `t` (`1 ≤ t ≤ 1000`) and then `t` integers `x` (`0 ≤ x ≤ 10^18`), one per line. You have `x` small cubes and want to build one large solid cube from some of them. For each `x` print its largest possible side length, that is, the largest integer `r` with `r·r·r ≤ x`.

**Sample input**

```input
4
27
26
0
1000
```

**Sample output**

```output
3
2
0
10
```

<details class="spoiler">
<summary>Hint for 02</summary>

The question "is `r·r·r > x`?" goes from no to yes exactly once. A sure "no" is `r = 0`, and a sure "yes" is 1,000,001, whose cube is just above `10^18` and still fits into `long long`. A wall such as `10^9` would overflow. Do not trust `cbrt`: it may return 2.9999999 for 27.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — The upper limit and one below it

```input
2
1000000000000000000
999999999999999999
```

```output
1000000
999999
```

**Test 2** — The smallest values

```input
3
1
7
8
```

```output
1
1
2
```

**Test 3** — Around a large cube

```input
3
999997000002999999
999997000002999998
999997000003000000
```

```output
999999
999998
999999
```

**Test 4** — A middle size

```input
1
123456789012345678
```

```output
497933
```

</details>

#### 03 · The k-th free number

Phone numbers `1, 2, 3, …` are given out. Read `n` and `q` (`1 ≤ n, q ≤ 2·10^5`), then `n` numbers that are already taken, all different and in increasing order (`1 ≤ number ≤ 10^18`). Then read `q` integers `k` (`1 ≤ k ≤ 10^17`), one per line. For each, print the `k`-th smallest number that is still free.

**Sample input**

```input
4 4
2 3 7 9
1
2
5
6
```

**Sample output**

```output
1
4
8
10
```

<details class="spoiler">
<summary>Hint for 03</summary>

Count from 0. Before the taken number `a[i]` there are `a[i] - 1 - i` free ones. This count never falls as `i` grows. So look for the first `i` with at least `k` free numbers before it. Exactly `i` taken numbers then lie before the answer, so it is `k + i`. If there is no such `i`, the right wall `n` gives the correct answer too.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — The very first number is taken

```input
1 2
1
1
10
```

```output
2
11
```

**Test 2** — The taken numbers start at 1 without a gap

```input
3 2
1 2 3
1
5
```

```output
4
8
```

**Test 3** — Everything asked for lies before the first taken one

```input
2 2
100 200
99
100
```

```output
99
101
```

**Test 4** — Huge values

```input
2 1
5 1000000000000000000
100000000000000000
```

```output
100000000000000001
```

</details>

#### 04 · A box and a post

A box with side `x` has volume `x·x·x`, and a post of length `x` and cross-section 1 has volume `x`. Together they should hold exactly `c` litres. Read `c` (`0 ≤ c ≤ 10^9`, a whole number) and print the `x ≥ 0` with `x·x·x + x = c`, with 9 digits after the point. An error of `10^-6` is accepted.

**Sample input**

```input
10
```

**Sample output**

```output
2.000000000
```

<details class="spoiler">
<summary>Hint for 04</summary>

The left side grows with `x`, so "is `x·x·x + x ≥ c`?" flips once. Walls: 0 and 1000, because 1000 cubed is already `10^9`. Use 100 fixed rounds, not a loop that waits for a small difference. Print with `fixed` and `setprecision(9)`.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — Nothing to hold

```input
0
```

```output
0.000000000
```

**Test 2** — The answer lies between 0 and 1

```input
1
```

```output
0.682327804
```

**Test 3** — A whole-number answer

```input
1010
```

```output
10.000000000
```

**Test 4** — The upper limit

```input
1000000000
```

```output
999.999666667
```

</details>

#### Where to return if you get stuck

For 01, return to [[SRC-03.02]]. For 02 and 03, write down the question and the two walls as in [[SRC-03.03]]. For 04, reread [[SRC-03.04]].
