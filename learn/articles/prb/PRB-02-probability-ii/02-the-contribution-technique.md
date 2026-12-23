---
id: PRB-02.02
title: "The contribution technique"
level: L5
hard: false
prereqs: [PRB-02.01]
cues: ["sum over all subarrays", "sum over all subsets", "sum over all pairs", "total over every arrangement", "contribution of each element", "answer modulo 10^9+7"]
---

> [!story] Every window of the shop
> A shop records the flavour of each cup sold today, in order. The owner looks at every run of consecutive sales, one by one, and writes down how many different flavours it holds. Then they add all those numbers.
>
> With 200,000 cups there are about 2·10^10 runs. Even a clever sliding window over each one is far too slow.

The first attempt loops over every left end, extends the right end and keeps a set. It is correct and it is O(n² log n). The sample `4 7 4 4 7` has only 15 runs. The real input has billions.

Stop asking what each run contains. Ask what each cup **contributes** to the total.

### The picture: the bill turned sideways

> [!picture] The same receipts, added by dish
> [[PRB-01.06]] added an average restaurant bill dish by dish. Now keep the receipts from every table. You could total each receipt and then add the totals. Or you could take one dish, count the receipts it appears on, and multiply. Both give the same money.
>
> | In the restaurant | In the problem |
> |---|---|
> | one receipt | one subarray, subset or permutation |
> | the total on a receipt | the value of that structure |
> | one dish | one element, pair or value |
> | how many receipts show the dish | the number of structures that count it |
> | grand total | the answer |

**Where the picture breaks.** A dish on a receipt is plain to see. In a maths problem, "which dish does this receipt count" may be a rule you must invent, such as "the first copy of a flavour". A wrong rule counts a dish twice or not at all.

### The idea in plain words

Write the total as a sum over structures of a sum over things inside. Swap the two sums. For each thing, count the structures that pay for it. Choose a rule so that every structure's value equals the number of things that pay. Then each thing's count is a small formula.

Divide the total by the number of structures and you have an expected value. The two ideas are one idea, seen with and without a fraction.

### A tiny example by hand

The value of a run is its number of different flavours. Give each different flavour a single **payer**: its first copy inside the run. So a cup at position `i` pays in a run exactly when it is in the run and no earlier copy of its flavour is.

The run `[l, r]` must contain `i`, so `l ≤ i ≤ r`. It must not contain the previous copy at position `p`, so `l > p`. If there is no earlier copy, `p = −1`.

> [!pause] Predict
> In `4 7 4 4 7`, how many runs does the 4 at index 2 pay in?
>
> <details class="answer">
> <summary>Six</summary>
>
> Its previous copy is at index 0. The left end can be 1 or 2 and the right end 2, 3 or 4. That is 2 × 3 = 6 runs.
>
> </details>

![The array 4 7 4 4 7 with the 4 at index 2 highlighted. Two possible left ends and three possible right ends give six runs.](img/02.svg)

{{trace: PRB-02/02.trace.md}}

The total is 24 over 15 runs, so a random run holds 1.6 different flavours on average.

### The precise version

For element `i` with previous copy at `p` (or `−1`), the runs that credit it are those with left end in `p+1 … i` and right end in `i … n−1`:

$$\text{credit}(i) = (i - p) \cdot (n - i).$$

In words: the choices for the left end times the choices for the right end. The answer is the sum of the credits.

The method has four steps.

1. Write the answer as a sum over structures of a value.
2. Split each value into units, and give each unit one owner.
3. For one owner, count the structures that give it a unit.
4. Add over owners.

{{code: PRB-02/distinct.hpp region=solve}}

A map keeps the latest position of each flavour, so the pass costs O(n log n). The numbers must be `long long`: n² reaches 4·10^10.

### Why it works

> [!why] One payer per flavour per run
> For a fixed run, each different flavour has exactly one first copy inside it. So the number of paying cups equals the number of flavours.

**What is being proved.** The sum of credits equals the sum over runs of the number of distinct values.

**Steps.** Look at the table of all pairs (run, cup), with a 1 when that cup pays in that run. Add along one run: each flavour present has one first copy, so the row sum is its number of flavours. Add down one cup: it pays when the run starts after `p` and at or before `i`, and ends at or after `i`. That is $(i-p)(n-i)$ runs. Both ways add the same ones.

**Check.** For `7 7`, the first cup pays in 2 runs, and the second in 1 run. The total is 3: the runs are `7`, `7` and `77`, each with one flavour. Counting every cup in every run containing it would give 4.

### What it costs

One pass for the sum, one map entry per different value. Compare O(n log n) with the roughly n²/2 runs. At n = 2·10^5 that is about 3.5·10^6 operations against 2·10^10.

### Subsets instead of runs

The owner need not be a position. For subsets, sort the values and let the largest and smallest element pay.

**Sum of max minus min.** For every non-empty subset, take the largest value minus the smallest. Add them all, modulo 10^9 + 7. After sorting, `a[i]` is the largest in the subsets that pick it and any of the `i` smaller items: $2^i$ subsets. It is the smallest in $2^{n-1-i}$ subsets. So

$$\text{total} = \sum_i a_i \left( 2^i - 2^{\,n-1-i} \right).$$

In words: add `a[i]` once per subset where it is on top, and subtract it once per subset where it is at the bottom.

{{code: PRB-02/spread.hpp region=solve}}

For the values 1, 2 and 4, this gives 9. The sum of maxima alone is 21. Equal values cause no trouble: sorting fixes an order, and any order splits ties so that each subset has exactly one owner for its maximum.

The `+ MOD` lines matter. In C++ the remainder of a negative number is negative, so both the count difference and a negative value are moved back into range.

### Example problem E1 · Total difference over all pairs

> Given `n` temperatures, print the sum of `|a[i] − a[j]|` over all pairs `i < j`.

**Plan.** Sort first: the absolute value then disappears, since the later element is never smaller. The element at sorted position `k` is added `k` times as the larger and subtracted `n−1−k` times as the smaller.

$$\text{total} = \sum_k a_k \cdot (k - (n - 1 - k)) = \sum_k a_k (2k - n + 1).$$

For temperatures 3, 8, 10, the weights are −2, 0, 2 and the total is 14. By hand: 5 + 7 + 2 = 14.

**A second view: by gaps.** After sorting, the gap between neighbours `k` and `k+1` lies inside every pair with one end on each side. So it is counted `(k+1)(n−1−k)` times. For 3, 8, 10 that is 5·2 + 2·2 = 14. Owners can be elements or gaps. Pick the one whose count is easiest.

**Bits are owners too.** For the sum of `a[i] XOR a[j]`, treat each bit position as separate. If `ones` numbers have bit `b` set, then `ones · (n − ones)` pairs differ in it. Each such pair pays $2^b$.

### When contributions fail

The trick needs the value of a structure to **add** over owners. The maximum of a subset does, because one owner gets the whole value. "The square of the number of flavours" does not split into single units; it splits into **pairs** of flavours, and you must count runs that contain both. "The median of a subset" has one owner, but counting the subsets where an element is the median needs a choose-formula. If no count of structures comes out easily, look for a different split.

### Expected values from the same sums

Pick a run, a subset or a permutation uniformly at random. Then the expected value of the structure is the total divided by the number of structures. The sum of maxima over the 7 non-empty subsets of 1, 2 and 4 is 21, so a random non-empty subset has expected maximum 3.

Over permutations the same swap reads "count the permutations where this unit exists". That is often easier as a probability, as in [[PRB-02.05]].

Write the owner rule next to the loop.

### Where the picture breaks

A receipt lists dishes you can see. In counting, the owner rule is your invention, and two rules can both look right. "The last copy pays" also works for distinct values, with `n − next` instead. But mixing the rules, such as "no copy before and no copy after", counts only values that appear **once** in the run. That answers a different question.

### Mistakes and misconceptions

> [!watch] Counting every copy
> Using `(i+1)·(n−i)` for each element sums lengths, not distinct values. On `7 7` it gives 4 instead of 3.

> [!watch] No rule for ties
> For maxima over subarrays, two equal values may both claim a run. Break ties with "strictly greater on one side, greater or equal on the other".

> [!watch] Contributions in 32 bits
> In a row of 200,000 cups, one in the middle counts for `100,000 · 100,000 = 10^10` runs. In `int` the product overflows before it reaches the `long long` sum. Convert the first factor.

> [!watch] A remainder that turns negative
> For "largest minus smallest" the difference `pow2[i] - pow2[n-1-i]` is negative for the first half of the numbers. In C++ the remainder keeps the minus sign, and the answer may end below 0. Add `MOD` before the next step.

> [!watch] Sorting although the order matters
> For "sum of the maximum over all stretches", `1 3 2` has the stretch `1 3 2` with 3, `1 3` with 3 and `3 2` with 3. After sorting to `1 2 3`, the stretch `1 2` with the maximum 2 appears, which did not exist before. Sorting is allowed for subsets and pairs, since places play no role there.

> [!watch] Not deciding about the empty choice
> For three numbers there are 8 subsets, but only 7 have a maximum. If you divide the sum by 8, the average is too small when the task speaks of non-empty subsets. Read the sentence, and divide by the right number.

> [!watch] Dividing by the wrong number of structures
> For four cups there are `4 · 5 / 2 = 10` runs, not `2^4 = 16`. The sum of all contributions is right, but the average is not. Write down what is chosen at random, a run, a subset or a permutation, and count exactly that.

### Check yourself

**1. Compute.** What does `sum_distinct` return for `5 5 5`?

<details class="answer">
<summary>One flavour in every run</summary>

6. There are 6 runs, each with one value.

</details>

**2. Predict.** In sorted `1 2 4 8`, how many subsets have 4 as their maximum?

<details class="answer">
<summary>Subsets of the smaller ones</summary>

4: the set {4} with any of the four subsets of {1, 2}.

</details>

**3. Work it out.** Sum of `a[i] XOR a[j]` over pairs of `1 2 3`.

<details class="answer">
<summary>Bit by bit</summary>

Bit 0 is set in two of three numbers, so 2 pairs differ: 2. Bit 1 is set in two: 2 pairs differ: 4. Total 6.

</details>

**4. Find the bug.** A solution adds `a[i] * (pow2[i] − pow2[n − i])`.

<details class="answer">
<summary>Exponent</summary>

The number of larger items is `n − 1 − i`, not `n − i`. Test `i = 0`: it asks for `pow2[n]`, outside the array.

</details>

**5. Which technique?** "Add the number of peaks over every permutation of n values."

<details class="answer">
<summary>Owner = position</summary>

One indicator per position: it is a peak. Its chance is 1/3 inside the row. Multiply the expected count by n!.

</details>

**6. Explain it back.** Why can the sum be swapped?

<details class="answer">
<summary>Finite table</summary>

The total adds one finite table of zeros and ones. Rows or columns give the same sum.

</details>

**Change one thing.** Make the **last** copy inside a run the payer. Which formula changes? The answer: `credit = (i + 1) · (nx − i)`, where `nx` is the next copy or `n`. The total stays 24 for `4 7 4 4 7`.

### Book shelf for this lesson

[[book:MCS:893|MCS §19.5.3]] proves a binomial identity by adding indicators two ways. Peaks, maxima and pairs appear again in [[PRB-02.03]] and [[PRB-02.05]].
