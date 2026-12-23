---
id: ALG-03.07
title: "Zeta and Möbius transforms"
level: L6
hard: true
prereqs: [ALG-03.06]
cues: ["exactly this union", "inclusion-exclusion over subsets", "recover exact counts from totals", "Möbius transform on subsets"]
---

> [!story] The bills
> A club books a hall. For each of the 8 possible combinations of three services, the manager has the total of bills from customers whose services are **within** that combination. The auditor asks for the bill total of customers who used **exactly** each combination.
>
> You have the running totals. You want the individual entries.

The first idea: the exact value of `111` is the total of `111` minus the totals of `110`, `101` and `011`. But then the shared parts are removed twice, so add back `100`, `010` and `001`, then subtract `000`. It works for three services. With 20 services that is a sum of up to 2^20 terms per mask. **Is there a rhythm that undoes the sum one bit at a time?**

### The picture: a ledger and its differences

> [!picture] Undo the odometer, one dial at a time
> [[ALG-03.05]] built totals by adding one direction after another. To undo, take each direction away again. Each form with box `i` ticked subtracts the number of its twin without it.
>
> | In the ledger | In the program |
> |---|---|
> | exact entries | `f` |
> | running totals | `F`, the zeta transform |
> | subtract one direction | one round of the Möbius transform |
> | all directions undone | `f` again |
> | the sign of a term | how many bits you removed |
>
> **Where the picture breaks:** you can only undo what was added. A table of maximums cannot be undone this way.

> [!picture] A second view: a committee with objections
> [[CMB-02.04]] counted outcomes with many forbidden conditions: add, subtract pairs, add triples. The Möbius transform computes all those alternating sums at once.
>
> | In inclusion–exclusion | In the transform |
> |---|---|
> | a condition | a bit |
> | a set of conditions | a mask |
> | alternating signs | subtraction in each round |
> | one answer | every mask's answer together |
>
> **Where the picture breaks:** inclusion–exclusion usually gives one number. Here you get the whole table, and it needs all of the 2^n totals.

### The idea in plain words

The **zeta transform** replaces each value by the sum over its subsets. The **Möbius transform** is its inverse: the same loops, but subtracting. Because each round handles one bit, undoing round by round gives back the exact values.

> [!pause] Predict
> Totals of one bit are 3 and 10. What are the exact values?
>
> <details class="answer">
> <summary>Subtract once</summary>
>
> 3 and 7.
>
> </details>

![Exact values on the left and totals on the right. Zeta adds each bit, Möbius subtracts each bit.](img/07.svg)

### Trace example: groups by their union

Here is a case where the two directions work together. Items are masks 1, 2, 3 and 1 with two bits. Count the non-empty groups of items whose OR is **exactly** each mask.

{{trace: ALG-03/07.trace.md}}

The steps are: count items by exact mask, sum over subsets to know how many items fit inside each mask, and turn that into groups. There are 2^k − 1 non-empty groups from `k` items, and their union lies **inside** the mask. Then undo the subset sum to keep only the groups with exactly that union. The column "union exactly" reads 0, 3, 1 and 11. Listing all 15 groups by hand confirms it.

### The precise version

The zeta transform over subsets is $F[m] = \sum_{s \subseteq m} f[s]$. The inverse is

$$f[m] = \sum_{s \subseteq m} (-1)^{|m| - |s|} F[s],$$

where `|m|` means the number of set bits. In words: add the totals of subsets that miss an even number of bits, subtract the others.

```pseudo
for i from 0 to n − 1:
    for mask with bit i:
        F[mask] ← F[mask] − F[mask without bit i]
```

### Two bits by hand

Take exact values `a, b, c, d` on masks 00, 01, 10, 11. The zeta rounds give these entries.

| Mask | Start | After bit 0 | After bit 1 |
|---|---|---|---|
| 00 | a | a | a |
| 01 | b | a + b | a + b |
| 10 | c | c | a + c |
| 11 | d | c + d | a + b + c + d |

Now subtract. Round for bit 0 takes the bit-off entry from the bit-on entry: entry 01 becomes `(a + b) − a = b`, and entry 11 becomes `(a + b + c + d) − (a + c) = b + d`. Round for bit 1 does the same along the other direction: entry 10 becomes `(a + c) − a = c`, and entry 11 becomes `(b + d) − b = d`. All four exact values are back.

Notice that the rounds were undone in the order 0 then 1, the same order they were applied. The order does not matter, since each round touches its own bit.

Written out for entry 11, the formula is `F[11] − F[10] − F[01] + F[00]`. It is the two-dimensional prefix sum correction from [[DS-05]], and `n` bits make an `n`-dimensional version.

### Why it works

> [!why] Each round is its own undo
> Round `i` adds the bit-off value to the bit-on value. The reverse round subtracts that same value, which has not changed.

**What is being proved.** The loops above turn `F` back into `f`.

**Step 1.** Round `i` of zeta maps each pair `(x, y)`, where `x` is the bit-off value and `y` the bit-on value, to `(x, x + y)`. The matching inverse maps `(x, x + y)` to `(x, y)`.

**Step 2.** Rounds for different bits commute, as each moves values in its own direction. So undoing them one by one, in any order, restores `f`.

**Step 3, the formula.** Expanding `n` rounds of subtraction, each bit of `m` is either kept (taking `F`) or removed (with a minus sign). Removing a set of `j` bits gives sign `(−1)^j`.

**Check.** With totals 3 and 10, one round gives 10 − 3 = 7.

> [!pause] One quick question
> Would running the zeta loop twice undo itself?
>
> <details class="answer">
> <summary>Signs matter</summary>
>
> No. Adding again adds more. The table 3, 1, 4, 1 becomes 3, 4, 7, 9, then 3, 7, 10, 23. Only subtraction returns.
>
> </details>

### What it costs

The same n·2^n as the forward direction. With a modulus, subtract and then add MOD if the result is negative.

### The code

{{code: ALG-03/mobius.hpp region=inverse}}

The counting example uses both directions:

{{code: ALG-03/mobius.hpp region=unions}}

The `+ MOD` handling is needed twice: `power_mod − 1` could be −1 only when the power is 0, and the differences can go negative.

### Example problem E1: the hall audit

> Given the totals within each of 2^n combinations, print the exact totals.

Run `subset_diff` once. If the totals were over **supersets**, use the mirrored `superset_diff` from [[ALG-03.08]]. Using the wrong direction on 3, 4, 7, 9 gives 1, −5, −2, 9 instead of 3, 1, 4, 1.

### Example problem E2: the groups with a union

> `m ≤ 200,000` items with `n ≤ 20` bits. For each mask, count the non-empty groups whose OR is exactly the mask, modulo 998244353.

That is the code above. The exponent `inside[m]` can be 200,000. Do not reduce it modulo MOD: exponents live modulo MOD − 1, so leave them as they are.

### Variant: maximum instead of sum

{{code: ALG-03/mobius.hpp region=best}}

Maximum has no inverse. Totals 5 and 5 could come from 1 and 5, or from 5 and 5. So you can spread maxima, but never recover exact values. The same is true for minimum, gcd, OR and AND.

This still solves real tasks. For each item, the best partner that shares no bit is the maximum over subsets of the complement. Run `best_below` once and read at `full ^ item`.

To get the **two** best distinct values, store a pair in every cell and merge pairs. Merging is associative, so the same rounds work.

### Example problem E3: how many groups cover everything

> Given items as masks of `n` features, count the non-empty groups whose union is the full mask.

One answer is enough, so you do not need the whole table. The full union is the entry at `full` after inversion, which is a signed sum:

$$\text{answer} = \sum_{m} (-1)^{n - |m|} \left( 2^{\text{inside}[m]} - 1 \right).$$

In words: take every mask, count the groups that stay inside it, and add or subtract by how many features the mask is missing. You still need `inside` from one subset sum, but not the inverse rounds. This is [[CMB-02.04]] applied to features as conditions.

### Worked example: the same idea with divisors

How many numbers from 1 to 30 share no factor with 30? The primes of 30 are 2, 3 and 5. Let each number be a mask that says which of the three divide it.

For a mask `m` it is easy to count the numbers that are divisible **at least** by its primes: 30 divided by their product.

| primes | none | 2 | 3 | 5 | 2, 3 | 2, 5 | 3, 5 | all |
|---|---|---|---|---|---|---|---|---|
| at least | 30 | 15 | 10 | 6 | 5 | 3 | 2 | 1 |

The Möbius transform turns "at least" into "exactly". For the empty mask it adds everything with alternating signs: `30 − 15 − 10 − 6 + 5 + 3 + 2 − 1 = 8`. And the numbers are 1, 7, 11, 13, 17, 19, 23, 29. ✓

So the Möbius function of number theory is this transform with primes in the role of bits: +1 for an even number of different primes and −1 for an odd one. What is new there is only that a prime can occur several times. The rounds "for every bit, for every mask" become "for every prime, for every multiple", as in [[NT-06]].

Say the direction aloud before you run it: from "at least" to "exactly".

### Where the picture breaks

A ledger can be undone because addition has subtraction. A structure with only "combine" cannot. The other break: the inverse needs every subset's total. If you only know totals for a few masks, there is nothing to invert.

### Mistakes and misconceptions

> [!watch] Adding in the inverse
> Using `+=` for the inverse doubles instead of undoing. 3, 4, 7, 9 becomes 3, 7, 10, 23.

> [!watch] Running forward twice
> From the exact values 1, 0 one round gives the sums 1, 1, and a second one 1, 2. You are further away than before. The way back needs subtractions. (The Walsh transform in [[ALG-03.08]] is different: there, twice forward and a division does it.)

> [!watch] Counting exact unions from exact counts
> `2^exact[m] − 1` counts groups made only of copies of `m`. On the trace it gives 1 for mask 11 instead of 11.

> [!watch] A negative value after subtracting
> Modulo 7 the sums 2 and 5 give -3 in C++. If you go on with it, it may still come out right in the end, but as an index or in the output it is wrong. Add `MOD` after each subtraction.

> [!watch] Undoing a maximum
> From "the largest value in all subsets is 9" you cannot get back to the single values: 9 may come from any of them. The way back needs a subtraction, and `max` has none. Keep a copy of the original table.

> [!watch] Reducing an exponent with the same modulus
> For `2^k - 1` with a large `k`, somebody writes `k % MOD` first. Modulo 5: `2^5 = 32 = 2`, but `2^(5 % 5) = 1`. Leave `k` as it is; fast exponentiation needs only 40 steps for it.

> [!watch] Undoing with the wrong direction
> You have summed over subsets, and undo with the loop for supersets. Then each mask subtracts values that were never added to it. In the pair, the condition must be the same: "bit is on" forward and "bit is on" back.

### Check yourself

**1. Compute.** Totals 1, 3, 4, 10 over two bits. What are the exact values?

<details class="answer">
<summary>Subtract in two rounds</summary>

1, 2, 3, 4. Undo the first bit: `3 − 1 = 2` and `10 − 4 = 6`. Undo the second: `4 − 1 = 3` and `6 − 2 = 4`.

</details>

**2. Predict.** Apply the subset zeta to 1, 0, 0, 0 with two bits, then the inverse.

<details class="answer">
<summary>Round trip</summary>

It becomes 1, 1, 1, 1, because the empty set is a subset of all four masks. The inverse subtracts exactly what was added and returns 1, 0, 0, 0.

</details>

**3. True or false.** The inverse works modulo a prime.

<details class="answer">
<summary>Only add and subtract</summary>

True. It only subtracts, so nothing has to be divided.

</details>

**4. Find the bug.** `ways[m] = power_mod(2, inside[m]) - 1;` then the answer is printed directly.

<details class="answer">
<summary>Which union</summary>

That counts unions **inside** `m`. Run the inverse to keep exact unions.

</details>

**5. Which technique?** "Count pairs of numbers whose OR is exactly `k`, for every `k`."

<details class="answer">
<summary>Square then undo</summary>

Sum over subsets, square each count, then invert. That is the OR convolution of [[ALG-03.08]].

</details>

**6. What changes if** the sum is over supersets?

<details class="answer">
<summary>Mirror the loop</summary>

The receiver is the mask without the bit: `f[mask] -= f[mask | bit]`.

</details>

**7. Explain it back.** Why can a max table not be inverted?

<details class="answer">
<summary>Information is lost</summary>

Different exact tables give the same maxima, so no rule can tell them apart.

</details>

### Change one thing

In the trace, add one more item 3. Which column changes? The groups with union exactly 11 rise, while 01 and 10 stay the same. Mask 11 then has 5 items inside it and 31 groups, of which 31 − 3 − 1 = 27 have union exactly 11.

### Book shelf for this lesson

[[book:ARN:495|Arndt calls these the arithmetic transforms Y⁺ and Y⁻ (p. 483 printed)]]. Number theory has its own Möbius function on divisibility, in the article on Möbius inversion (NT-06). The idea is the same: sum over a partial order, then undo.
