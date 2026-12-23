---
id: ALG-03.04
title: "The k-th smallest"
level: L6
hard: true
prereqs: [ALG-03.03]
cues: ["k-th smallest XOR", "k-th largest subset XOR", "rank of a value among all XORs", "count XOR values below x"]
---

> [!story] The thousandth ticket
> The raffle of [[ALG-03.03]] now wants the winners sorted. Which value is the 1,000th smallest among all reachable ones? There may be 2^60 values.

The first idea is to generate the span and sort it. That needs 2^r numbers, far too many when `r` is large. The second idea is to guess from the basis: perhaps the `k`-th value is the XOR of the kept numbers chosen by the bits of `k`.

Try it on the kept numbers 2, 9 and 22. `k = 4` picks 22. `k = 5` picks 22 XOR 2 = 20. So number 5 is smaller than number 4, and the list is out of order.

**What property must the kept numbers have for the bits of** `k` **to work?**

### The picture: an odometer with private wheels

> [!picture] Each row owns one digit
> Clean the drawers so that each pivot bit appears in exactly one kept number. Now row `i` is the only thing that touches its pivot column. Reading `k` in binary and pressing the matching rows behaves like an odometer: a higher digit always outweighs the lower ones.
>
> | On the odometer | In the program |
> |---|---|
> | a wheel | a reduced row |
> | its visible digit | that row's pivot bit |
> | turning higher wheels | choosing rows with higher pivots |
> | reading number `k` | XOR the rows picked by the bits of `k` |
> | wheels never sharing a digit | every pivot bit set in one row only |
>
> **Where the picture breaks:** odometer digits are the whole number. Here each row also drags lower, non-pivot bits along. They never decide a comparison between different `k`.

> [!picture] A second view: a phone book with tidy headings
> Names are sorted by the first letter that differs. If each chosen row owns its heading letter alone, choosing headings in order gives sorted names.
>
> | In the book | In the span |
> |---|---|
> | a heading letter | a pivot bit |
> | the text after it | the free bits |
> | alphabetical order | numeric order |
> | page number | `k` |
>
> **Where the picture breaks:** a phone book stores every name. You compute only the one you ask for.

### The idea in plain words

First clean the basis. For every pivot bit, XOR it out of all the other kept numbers. Then sort the rows by pivot. Number `k` is the XOR of the rows chosen by the bits of `k`, and `k = 0` gives 0.

> [!pause] Predict
> The drawers hold 10110, 01001 and 00010. Which row has to change?
>
> <details class="answer">
> <summary>Look at bit 1</summary>
>
> 10110 has bit 1, which belongs to 00010. So 10110 becomes 10100. The row 01001 has no bit 1.
>
> </details>

### Trace example: clean, then count

{{trace: ALG-03/04.trace.md}}

![Three rows 10100, 01001 and 00010. Each pivot column has a single 1. The number 5 in binary picks rows 10100 and 00010, giving 22.](img/04.svg)

The values come out in increasing order: 0, 2, 9, 11, 20, 22, 29, 31. These are exactly the eight values of [[ALG-03.03]].

### The precise method

1. Insert all numbers into a basis.
2. For `low` from 0 to 63, for every `high > low`: if `pivot[high]` has bit `low`, set `pivot[high] ← pivot[high] XOR pivot[low]`.
3. Collect the non-zero slots from low to high as `rows`.
4. For `0 ≤ k < 2^r`, the answer is the XOR of `rows[i]` over the set bits `i` of `k`.

This is called **reduced row echelon form**. "Echelon" means the pivots step down; "reduced" means each pivot column is otherwise empty.

### Why it works

> [!why] The first differing row decides
> If two values differ in which rows they use, the highest such row's pivot bit differs, and no other row touches that bit.

**What is being proved.** If `k < m`, then `value(k) < value(m)`.

**Step 1.** Cleaning uses XOR of kept rows, so the span is unchanged. Each row keeps its own highest bit, because we only XOR a lower row into a higher one.

**Step 2.** Let `i` be the highest bit where `k` and `m` differ. Since `k < m`, bit `i` is 0 in `k` and 1 in `m`. Above `i` the chosen rows are the same, so those bits cancel out.

**Step 3.** Look at the pivot bit `p` of row `i`. Only row `i` has it. So `value(m)` has bit `p` set and `value(k)` does not, apart from the shared higher rows, which lack bit `p` too.

**Step 4.** Above `p`, both values agree. Rows below `i` have their highest bits below `p`. So the first differing bit is `p`, where `value(m)` has the 1. Hence `value(k) < value(m)`.

**Check.** `k = 4` picks 20 and `k = 5` picks 20 XOR 2 = 22. Indeed 20 < 22.

Because the values are strictly increasing and there are 2^r of them, they are the whole span in order.

> [!pause] One quick question
> Why did the unclean rows 2, 9, 22 fail?
>
> <details class="answer">
> <summary>A shared column</summary>
>
> 22 has bit 1, which row 2 owns. Adding row 2 to 22 turns that bit off, so a larger `k` can give a smaller value.
>
> </details>

### What it costs

Cleaning is at most 64 × 63 / 2 steps, a constant. Each query is O(B). Building remains O(nB).

### The code

{{code: ALG-03/kth.hpp region=reduced}}

The outer loop goes from low to high. When row `low` is used, it has already been cleaned by every row below it.

{{code: ALG-03/kth.hpp region=kth}}

`count_below` answers the reverse question: how many buildable values are smaller than `x`. It builds the index bit by bit from the top, keeping a bit while the value stays below `x`. This is the binary search of [[BITS-02.04]] on the index. It is O(B^2), and a linear version exists: walk the rows from the top and read the pivot bits of `x` when `x` itself is in the span.

### Example problem E1: k-th from non-empty subsets

> Queries ask for the `k`-th smallest value among the XORs of non-empty subsets, `k ≥ 1`, or −1 if it does not exist.

Two cases, decided once:

- If `rank < n`, then 0 is produced by a non-empty subset. The list is 0, then the rest. The answer for `k` is value number `k − 1`.
- If `rank = n`, then 0 comes only from the empty set. The list starts at value number 1, so the answer is value number `k`.

The count of values is 2^r, or 2^r − 1 in the second case. If `k` exceeds it, print −1. Check this **before** computing, since bits above `r` are silently ignored: on the rows above, `k = 8` returns 0.

### Example problem E2: k-th largest

Number the values from the top: the `k`-th largest is value number `2^r − k`. The maximum of [[ALG-03.02]] is number `2^r − 1`, which picks every cleaned row. So in reduced form, the maximum needs no greedy.

### Variant: with repetition of values

If the problem sorts all 2^n subset XORs including repeats, value number `j` among the distinct ones appears `2^(n−r)` times. Use `j = (k − 1) >> (n − r)`, and treat a shift of 64 or more as `j = 0`. For the five numbers above, the 6th smallest of all 32 results is 2, while the 6th smallest distinct value is 22.

### Walking the answer bit by bit

There is a second way to find value number `k` that does not need you to remember the formula. It is a decision tree over the cleaned rows, from the largest pivot down.

At the top row, half of the span does not use it and half does. The half without it is entirely smaller, by the proof above. That half has 2^(r−1) values. So if `k < 2^(r−1)`, skip the row. Otherwise take it and subtract 2^(r−1) from `k`. Repeat with the next row.

For rows 2, 9, 20 and `k = 5`: the half without 20 has 4 values, and 5 is not below 4. Take 20 and keep `k = 1`. The half without 9 has 2 values, and 1 is below 2, so skip 9. At row 2, the half has 1 value, so take it. The result is 20 XOR 2 = 22.

The same walk answers the rank question in reverse. Given a value `x` in the span, look at the pivot bit of each row. Those bits of `x`, read in pivot order, **are** the index of `x`. In the example, 22 is 10110. Its bits at positions 4, 3 and 1 are 1, 0, 1, so the index is 5.

This explains why the cleaned form is worth the extra step. After cleaning, a value's pivot bits are a direct receipt of which rows built it.

### Where the picture breaks

The odometer suggests that `k` in binary is the value. It is not. It is an **index** of the value. The cleaned rows may drag non-pivot bits, so value number 3 need not be 3. Only when the pivots are 0 to `r − 1` with nothing else does the index equal the value.

### Mistakes and misconceptions

> [!watch] Skipping the cleaning
> With rows 2, 9, 22 the list is 0, 2, 9, 11, 22, 20, 31, 29. It is not sorted.

> [!watch] Forgetting that 0 is a value too
> In the ordered list 0, 2, 9, 11, … the number 0 has the index 0. "The first smallest" is therefore 0, not 2. If the task counts from 1, use `k - 1`. If it allows only non-empty subsets, check first whether 0 can be reached.

> [!watch] Dropping 0 when a subset is dependent
> If `r < n`, 0 is a real non-empty result and takes the first place.

> [!watch] No range check
> Bits of `k` above `r` are ignored by the loop, so `k = 2^r` looks like `k = 0`.

> [!watch] Cleaning the rows in the wrong direction
> The rows are 2 (10) and 5 (101). If you mix the 5 into the 2, `2 ^ 5 = 7` stands in the row for bit 1, although its highest bit is bit 2. The order of the values is then wrong. Mix only rows with a lower highest bit into those above.

> [!watch] Mixing up subsets and values
> For `3 3 5` there are 8 subsets, but only 4 values: 0, 3, 5, 6. The third smallest **value** is 5. Counted with repeats, 0 0 3 3 5 5 6 6, the third is 3. Each value occurs `2^(n−r)` times: divide `k` accordingly.

> [!watch] Comparing with a sign
> With bit 63 set, a `long long` is negative, and the largest values are sorted to the front. The rows then have the wrong order. Use `uint64_t` for all numbers and for `k`.

### Check yourself

**1. Compute.** Rows 1, 2, 4. What is value number 6?

<details class="answer">
<summary>Binary of 6</summary>

6. Binary 110 picks rows 2 and 4.

</details>

**2. Compute.** Numbers `5, 6`. Clean the basis.

<details class="answer">
<summary>Cancel bit 2</summary>

5 goes to slot 2, 6 reduces to 3 and goes to slot 1. Row 5 has bit 0, but no slot 0 exists. It has no bit 1, so the rows are 3 and 5, giving 0, 3, 5, 6.

</details>

**3. Predict.** For `5` alone, what is the 1st smallest non-empty value?

<details class="answer">
<summary>Independent case</summary>

5. The rank equals `n`, so 0 is not listed.

</details>

**4. Find the bug.** `rows` collected from the top slot down.

<details class="answer">
<summary>Order of bits</summary>

Bit 0 of `k` must choose the smallest pivot. With the order reversed the values are not sorted.

</details>

**5. What changes if** `k` can be as large as 10^18 and `r = 10`?

<details class="answer">
<summary>Range check</summary>

Only 1,024 values exist, so print −1 for `k > 1024`, or `> 1023` in the independent case.

</details>

**6. Which technique?** "How many buildable values are at most `x`?"

<details class="answer">
<summary>Index search</summary>

Find how many buildable values lie below `x + 1`: walk down from the highest bit. Where `x + 1` has a 1, all values with a 0 there are smaller. In a reduced basis their number is a power of two.

</details>

**7. Explain it back.** Why are values strictly increasing in `k`?

<details class="answer">
<summary>Highest differing row</summary>

The highest row where two indices differ owns a pivot bit nobody else touches. All higher bits agree, so that bit decides.

</details>

### Change one thing

Add the number 1. Which rows change? Bit 0 gets its own drawer. Cleaning then removes bit 0 from row 9, and the list has 16 entries. The values below 8 become 0, 1, 2 and 3.

### Book shelf for this lesson

[[book:SHP:386|Shoup Theorem 13.17 and 13.18 (from p. 368 printed)]] show how to build a basis by adding one vector at a time. Reduced row echelon form itself is standard Gaussian elimination, used again in [[ALG-03.09]].
