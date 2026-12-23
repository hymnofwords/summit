---
id: DS-13.05
title: "Wavelet tree (overview)"
level: L6
hard: false
prereqs: [DS-13.04]
cues: ["wavelet tree", "k-th smallest with bits", "split by bits", "range rank queries", "memory light order statistics"]
---

> [!story] The sorting plant
> Letters run on a conveyor belt through a sorting plant. At the first switch, those with a small postcode go to the left, the others to the right. The order within each side remains the same. At the second switch the same happens again with finer groups. After a few switches, everything is sorted.
>
> At each switch stands a counter that says how many of the first `i` letters went left. With these counters alone, one can later answer: "Which was the fourth smallest postcode among the letters 100 to 200?" The letters themselves are no longer needed.

### The picture: switches with counters

> [!picture] Where are my letters now?
> A range of consecutive letters is again a consecutive range on both sides after each switch.
>
> | In the plant | In the program |
> |---|---|
> | a switch | one binary digit of the values, the highest first |
> | to the left or to the right | digit 0 or 1 |
> | "the order on each side remains" | `stable_partition` |
> | the counter at the switch | `zeros[bit][i]`: zeros among the first `i` |
> | following a range through the plant | new borders `l`, `r` from the counters |

![At each level values split by one bit, keeping their order.](img/wavelet.svg)

### The idea in plain words

You want the k-th smallest value among the places `l` to `r`. Look at the highest binary digit. Those with 0 are smaller than those with 1. Count by means of the counters how many zeros there are in the range. If there are at least `k`, the answer begins with 0, and you follow the zeros. Otherwise it begins with 1: subtract the number and follow the ones. So you find the answer digit by digit.

### A tiny example by hand

{{trace: DS-13/wavelet.trace.md}}

The range 2 to 4 contains 1, 7, 2. At the highest digit, two go left (1 and 2) and one goes right (7).

> [!pause] Predict first
> The third smallest in this range: in which direction does one go at the first switch?
>
> <details class="answer">
> <summary>Answer</summary>
>
> To the right: only two zeros are there. `k` becomes 1.
>
> </details>

### The precise version

For each digit from the highest to the lowest:

1. `zeros[bit][i]` = number of zeros of this digit among the first `i` values, in the **present** order.
2. New order for the next digit: first all with 0, then all with 1, each in the old order.

Query `(l, r, k)` with the half-open range `[l, r)`:

- `zl = zeros[bit][l]`, `zr = zeros[bit][r]`, `total` = all zeros of this level.
- `k ≤ zr − zl`: the digit is 0, `l = zl`, `r = zr`.
- Otherwise: the digit is 1, `k −= zr − zl`, `l = total + (l − zl)`, `r = total + (r − zr)`.

{{code: DS-13/wavelet.teach.cpp region=solve}}

This form, with **one** list per level, is also called a wavelet matrix.

### Why it works

**The range stays connected.** The zeros of the range stand one after another in the new order, since the old order is kept. Before them stand exactly the zeros from the places before `l`: these are `zl`. So the range begins at `zl` and ends at `zr`. For the ones, the same holds, shifted by all zeros.

**The right digit.** Among numbers whose higher digits are equal, those with 0 come first. So the comparison of `k` with the number of zeros decides the digit.

**In one breath.** Counting zeros is all one needs in order to follow a range through a stable sorting.

**Check on the tiny example.** The second smallest of 1, 7, 2 must be 2. Calculated in full below ✓.

### What it costs

With `B` binary digits: building `O(n·B)`, each query `O(B)`, memory `n·B` numbers. For `n = 10^5` and 30 digits that is 12 MB. In a local run, building and 100,000 queries took 0.08 seconds, a little less than the persistent tree with 0.09.

### Example problem E1: k-th smallest again

> **Problem.** For each query, print the k-th smallest among positions `l` to `r`, values below `2^30`.
>
> Limits: `n, q ≤ 10` in the tests.
>
> Example: all values 5 answer 5.

**From first reading to a plan.** The same question as in [[DS-13.02]], with another tool. Build the levels once, then walk them per query.

**Testing.** The result was compared with a multiset of the range, including the largest allowed value and zeros.

{{code: DS-13/wavelet.contest.cpp region=snippet}}

### A query in full

The values 5 1 7 2, in binary 101, 001, 111, 010. The range: places 2 to 4, half-open `[1, 4)`. Wanted: the second smallest.

| digit | order at this level | zeros, prefix sums | `zl`, `zr` | decision |
|:---:|---|---|:---:|---|
| 4 | 5 1 7 2 | 0 0 1 1 2 | 0, 2 | `2 ≤ 2`: digit 0, `[0, 2)` |
| 2 | 1 2 5 7 | 0 1 1 2 2 | 0, 1 | `2 > 1`: digit 1, `k = 1`, `[2, 3)` |
| 1 | 1 5 2 7 | 0 0 0 1 1 | 0, 1 | `1 ≤ 1`: digit 0, `[0, 1)` |

In the second row: `total = 2`, so `l = 2 + (0 − 0) = 2` and `r = 2 + (2 − 1) = 3`. At the place 2 of the next order stands the value 2 ✓. The digits 0, 1, 0 give the answer 2.

> [!pause] Quick check
> What does the length `r − l` tell you at the end of the walk?
>
> <details class="answer">
> <summary>Answer</summary>
>
> How often the answer occurs in the range. Here once.
>
> </details>

### More questions

**How many values in the range are smaller than `x`?** Follow the digits of `x`. If the digit of `x` is 1, all zeros in the present range are smaller: add `zr − zl` and go to the ones. If it is 0, go to the zeros. For `x = 5` = 101 and the range 1, 7, 2: digit 1: add 2, go to the ones: {7}. Digit 0: the 7 has a 1 there, so the range of zeros is empty. In total 2 ✓.

**How many are between `x` and `y`?** The difference of two such counts.

**How often does `x` occur?** Follow the digits of `x` to the end. The length of the range is the answer.

**The next smaller or larger value** of `x` in the range: count, and then ask for the k-th smallest.

**The sum of the `k` smallest:** for each level, also store prefix sums of the values in the present order. Whenever one goes to the ones, add the sum of the zeros left behind.

**The most frequent values:** always follow the larger part first, with a priority queue. That is good if few values are wanted.

**The largest value below `x`,** in one example: the range 1, 7, 2 and `x = 5`. Two values are smaller than 5. So ask for the second smallest: 2 ✓. For the smallest value of at least `x`, ask for the third smallest: 7 ✓. If the count is 0, or equal to the length of the range, there is no such value. Test this before the second walk.

**A rectangle question.** Let the places be the x-coordinates of points and the values their y-coordinates. "How many points lie in the rectangle?" is then "how many values between `y1` and `y2` at the places `x1` to `x2`". If several points have the same x-coordinate, sort them by it first, and find the range of places by binary search. So the matrix answers online what [[DS-14.01]] does offline.

### Smaller memory

The counters can be replaced by the binary digits themselves: per level one bit per value, and for each 64 values one number with the zeros so far. Then `zeros[bit][i]` = stored number + `popcount` of a part of one word ([[BITS-02]]). For `n = 10^5`, a level takes `12.5 KB + 6.25 KB` in place of 400 KB. The whole structure becomes about twenty times as small, and it is often even faster, since more of it fits into the cache.

This is the reason why such structures are used in large search programs: they contain the text itself, in hardly more space than the text needs, and can at the same time answer questions about it.

**Compress first.** If there are only 1000 different values, 10 digits are enough in place of 30: three times as fast and as small. For `n` different values, `log2 n` digits are always enough.

### The tree and the matrix

In the original **wavelet tree**, each node stands for a range of values, and has its own list. The root divides all values into halves, its children divide further. For the matrix, all lists of one level are put one behind the other. The tree is easier to imagine, the matrix easier to program: no pointers, and no special cases for empty nodes.

In a tree with nodes `[from, to]`, one can divide by the middle of the values rather than by binary digits. The rules are the same.

### Wavelet or persistent tree?

| | persistent tree | wavelet matrix |
|---|---|---|
| memory for `n = 10^5` | 28 MB | 12 MB, or less than 1 MB with bits |
| k-th smallest | yes | yes |
| number smaller than `x` | yes | yes |
| on paths in a tree | yes, four roots | no |
| new versions at any time | yes | no, built once |
| other node data (minimum, last place) | easy | difficult |

For the pure questions about values in a range, the wavelet matrix is the smaller tool. As soon as versions branch or nodes contain other data, the persistent tree wins. A change of single values is hard for both.

### Where the picture breaks

> [!picture] Where the plant differs
> In the plant, the letters lie sorted at the end. Our program does not need them any more.
>
> | The picture suggests | What is true |
> |---|---|
> | one must send the letters through again for each question | only two numbers, `l` and `r`, go through the plant |
> | the first switch decides by the first letter | by the highest **binary digit**, also for numbers with leading zeros |
> | at the end, all is sorted in the usual way | in the matrix form, the last order is sorted by reversed binary digits |
> | a new letter can be pushed in | this would change all counters behind it |

### Mistakes and misconceptions

> [!watch] `partition` instead of `stable_partition`
> The places 2 to 4 are to become one range at the next level. If the order gets lost, their elements lie scattered, and the counters belong to other elements. The word "stable" is what carries the whole structure.

> [!watch] Forgetting to jump over the zeros
> At each level the zeros stand in front, the ones behind. If you go right and set only `l = l - zeros(l)`, you land among the zeros and count foreign numbers. Add the total number of zeros of this level.

> [!watch] Negative values
> -1 consists of 32 ones, so it looks larger than every positive number, and "the smallest" comes out wrong. Add a fixed amount so that all values are at least 0, or replace them by their ranks.

> [!watch] Too few digits
> With `BITS = 20`, a value of 2·10^6 loses its highest digit. The answer is then too small, without any message.

> [!watch] Closed and half-open ranges mixed
> The code expects `[l, r)`. For places 2 to 4, counted from 1, that is `[1, 4)`.

> [!watch] `1 << 31` for the highest digit
> With `int` this is the sign bit, and a comparison such as `(x & bit) > 0` is false although the digit is set. Use `(x >> 31) & 1` with an `unsigned` number.

> [!watch] Beginning with the lowest digit
> 6 (110) ends with 0 and 1 (001) with 1. If the lowest digit decides first, 6 counts as smaller than 1. The highest digit is worth more than all others together, so it must come first.

### Check yourself

**1. Compute by hand.** The values 3 0 2 1 (two digits). The order after the first level?

<details class="answer">
<summary>Answer</summary>

Highest digit: 3 and 2 have 1; 0 and 1 have 0. So 0 1 3 2.

</details>

**2. Compute by hand.** The counters of the first level for this array?

<details class="answer">
<summary>Answer</summary>

0 0 1 1 2: after each place, the number of zeros so far.

</details>

**3. Predict.** All values are equal. How do the ranges develop?

<details class="answer">
<summary>Answer</summary>

Their length stays the same, because all elements go the same way at each level.

</details>

**4. True or false.** The answer to a k-th smallest query needs a look at the original array.

<details class="answer">
<summary>Answer</summary>

False. The digits of the answer are the decisions on the way.

</details>

**5. Find the bug.** A program computes `zl` for the next level with the already changed `r`.

<details class="answer">
<summary>Answer</summary>

Both counters must be read before `l` and `r` are changed. Otherwise the second one uses a border of the **new** level in the table of the old one.

</details>

**6. What changes if.** you want the k-th **largest**?

<details class="answer">
<summary>Answer</summary>

Ask for the `(length − k + 1)`-th smallest. The largest is the last of all, so `k = 1` gives the number `length`. Or go to the ones first and compare `k` with their number.

</details>

**7. Explain it back.** Why do two numbers per level suffice to follow a whole range?

<details class="answer">
<summary>Answer</summary>

Stable sorting keeps the elements of the range that go to one side next to one another. So the range on this side is again described by its two ends.

</details>

### Change one thing

You want the largest value of `(a[i] xor x)` in the range. Predict which rule changes.

Only the decision. At each digit, one prefers the side **opposite** to the digit of `x`, if it is not empty (`zr − zl > 0` or the same for the ones). That is the walk through a binary trie ([[STR-03]]), but for any range of the array.

### Quick recap

- Digit by digit from the highest; stable division into zeros and ones.
- Only the counters of the zeros are stored.
- A range remains a range; two numbers follow it.
- `O(B)` per query for k-th smallest, count, frequency.
- Small and fast, but without versions and without changes.
