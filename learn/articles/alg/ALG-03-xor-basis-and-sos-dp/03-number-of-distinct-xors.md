---
id: ALG-03.03
title: "Number of distinct XORs"
level: L6
hard: true
prereqs: [ALG-03.02]
cues: ["how many different XOR values", "count subsets with XOR equal to x", "number of ways modulo a prime", "sum of XOR over all subsets"]
---

> [!story] The raffle
> A raffle prints one ticket for every subset of 100,000 numbered cards, and the ticket number is the XOR of the chosen cards. The organiser asks: how many different ticket numbers exist, and how often does each one appear?
>
> There are 2^100000 tickets. Nobody can print them.

The first idea is to build the set of values while adding cards, as in [[ALG-03.01]]. The set can reach 2^60 entries. Counting the tickets one by one is worse.

The basis already knows the answer. **If only** `r` **cards matter, what do the other** `n − r` **do?**

### The picture: a club of spare switches

> [!picture] Spare switches that change the recipe, not the result
> Keep `r` useful buttons. Every other button is **spare**: whatever it does, the useful ones could do it too. So press any set of spare buttons you like. Then correct the lamps using useful buttons, and there is exactly one way to correct.
>
> | On the desk | In the program |
> |---|---|
> | a useful button | a kept number, `r` of them |
> | a spare button | a rejected number, `n − r` of them |
> | pressing spares freely | any of 2^(n−r) choices |
> | correcting with useful buttons | a unique subset of the basis |
> | the lamp pattern you end with | the ticket number |
>
> **Where the picture breaks:** real spare buttons might break something. In XOR land, pressing extra buttons has no side effect except the lamps, and the lamps can always be put back.

> [!picture] A second view: seats on a full coach
> A coach has 2^r seats, one per reachable value, and every ticket sits in one. All seats fill to the same height, 2^(n−r).
>
> | On the coach | In the count |
> |---|---|
> | a seat | a reachable value |
> | a passenger | a subset |
> | passengers per seat | 2^(n−r) |
> | number of seats | 2^r |
> | total passengers | 2^n |
>
> **Where the picture breaks:** real passengers choose seats unevenly. Here the arithmetic forces them to be exactly even.

### The idea in plain words

A basis of rank `r` produces exactly 2^r different values. Each of those values comes from exactly 2^(n−r) subsets. Values outside the span come from 0 subsets. All counting questions about subset XOR reduce to these two facts.

> [!pause] Predict
> The five numbers 22, 9, 31, 20, 11 have rank 3. How many of the 32 subsets give 0?
>
> <details class="answer">
> <summary>Spare choices</summary>
>
> Four: 2^(5−3). One of them is the empty subset.
>
> </details>

### Trace example: every value, four times

{{trace: ALG-03/03.trace.md}}

![Thirty-two subsets sit in eight columns of four. Each column is one value: 0, 2, 9, 11, 20, 22, 29 and 31.](img/03.svg)

The table was built by running through all 32 subsets. It shows eight values and four subsets for each, as promised.

### The precise statement

Let `n` numbers have rank `r`. Let `V` be their span.

1. `|V| = 2^r`.
2. Each `v` in `V` is the XOR of exactly 2^(n−r) subsets.
3. Each `v` outside `V` is the XOR of none.

For **non-empty** subsets, 0 is special. It is reached by some non-empty subset exactly when `r < n`. So the number of different values from non-empty subsets is 2^r when `r < n`, and 2^r − 1 when `r = n`.

### Why it works

> [!why] Two independent choices
> First pick which spare numbers to include. Then the basis part is forced.

**What is being proved.** For each `v` in `V`, exactly 2^(n−r) subsets XOR to `v`.

**Setup.** Split the inputs into the `r` numbers that entered a drawer (the originals) and the `n − r` that did not. The originals that entered are independent: each added something new when it arrived. And they span `V`.

**Step 1: independent means unique.** Suppose two different subsets of those originals gave the same value. XOR the two subsets together. The result is a non-empty subset with XOR 0. Its last member would then be in the span of the earlier ones, which contradicts that it added something new. So the 2^r subsets give 2^r different values.

**Step 2: they cover V.** The span of the originals is `V`, so those 2^r values are all of `V`.

**Step 3: count.** Fix any subset `S` of spare numbers. Its XOR is some `s` in `V`. To reach `v`, the original part must XOR to `v XOR s`, which is in `V`. By steps 1 and 2 there is exactly one such part. So each `S` gives one subset, and there are 2^(n−r) choices of `S`.

**Check.** For `3, 3` we have `n = 2`, `r = 1`. There are 2 values, 0 and 3, each from 2 subsets.

> [!pause] One quick question
> Why is the number of distinct values never more than 2^B for B-bit inputs?
>
> <details class="answer">
> <summary>Rank cap</summary>
>
> The rank is at most B, because each kept number owns a different highest bit.
>
> </details>

### What it costs

One basis build, O(nB), plus one modular exponentiation for 2^(n−r), O(log n). Memory is B words.

### Sum over all subsets

Ask for the sum of the XOR of every subset. Bits are independent here, as in [[BITS-02.05]].

Take bit `b`. If no number has bit `b`, it is 0 in every XOR. If at least one has it, that bit of the XOR is 1 in exactly half the subsets. Pick one such number `x`. Pair each subset with the same subset with `x` toggled. The pair differs in bit `b`, so one of them has it set.

So the sum is the OR of all numbers, times 2^(n−1). For `3, 1`, the subsets give 0, 3, 1 and 2, summing to 6, and OR times 2 is 6. Using the XOR of all numbers instead would give 4.

### The code

{{code: ALG-03/count.hpp region=solve}}

`power_mod` is fast exponentiation. The exponent is `n − r`, which may be up to 10^5, and it is never reduced modulo anything.

{{code: ALG-03/count.hpp region=power}}

`c.distinct_any` is a `uint64_t`, so this form expects values below 2^60. A rank of 64 would overflow the shift.

### Example problem E1: how often does the target come up?

> Given `n ≤ 10^5` numbers and a target `t`, count subsets with XOR equal to `t`, modulo 998244353.

**Observation.** If `reduce(t)` is not 0, the answer is 0. Otherwise it is 2^(n − r).

**Trap.** The empty subset counts when `t = 0`. If the statement demands non-empty subsets, subtract 1 for `t = 0`.

**Example numbers.** For the five numbers above and `t = 20`, the answer is 4. For `t = 13` the answer is 0, because 13 reduces to 4.

### Example problem E2: two groups

> Split the numbers into group A and group B, where B may be empty. How many different pairs (XOR of A, XOR of B) are there?

The XOR of B is the total `T` XOR the XOR of A. So the pair is decided by A's value. There are 2^r pairs.

### Variant: the k-th value of all subsets

The sorted list of all `2^n` subset XORs repeats each value 2^(n−r) times. So the `k`-th entry, counting from 1, is the value numbered `(k − 1) / 2^(n−r)` among the distinct ones, rounding down. [[ALG-03.04]] shows how to find a distinct value by number. When 2^(n−r) is larger than `k` can be, the index is 0. So check the shift before doing it.

### A second route to the same count: build it card by card

You can also see the two facts grow one input at a time. Keep a table of how many subsets reach each value. Start with only 0, reached once.

Add a number `x`. Every old subset now has two children: one without `x` and one with it. The child with `x` lands at the old value XOR `x`.

- If `x` is **outside** the current span, those new values are all fresh. The number of values doubles, and each still has the same number of subsets.
- If `x` is **inside** the span, the new values are the old ones, shuffled. The number of values stays, and each collects twice as many subsets.

So after every card, all reachable values are tied. A new card either doubles the seats or doubles the height. After `n` cards with `r` of the first kind, there are 2^r values with 2^(n−r) subsets each. This is the same theorem, proved by induction.

For the five numbers, the cards 22 and 9 and 20 doubled the seats. The cards 31 and 11 doubled the height. Three doublings of seats give 8 values, and two doublings of height give 4 each.

This view is handy when a problem adds numbers online and asks for the counts after each one. Keep the rank and the number of cards, nothing else.

### Where the picture breaks

The coach seats everyone evenly, but only because XOR is reversible. Try OR instead: OR of subsets does not spread evenly. With 1 and 1, the OR values are 0 once and 1 three times. So no "rank" counts OR values; that needs the tools of [[ALG-03.07]].

### Mistakes and misconceptions

> [!watch] Answering `2^n`
> For `3, 3` there are four subsets, but only the values 0 and 3. The second 3 brings nothing new. What counts is the rank: here 1, so `2^1 = 2` values.

> [!watch] Always subtracting 1
> `5, 5` has a non-empty subset with XOR 0. The non-empty values are 0 and 5: two, not one.

> [!watch] `1 << r` in 32 bits
> With rank 40, `1 << 40` is undefined. Use `1ULL << r`, and note that rank 64 needs special care.

> [!watch] Ways for an unreachable value
> `2^(n−r)` is only for values in the span. A target outside it has 0 subsets.

> [!watch] Removing duplicates first
> Deduplicating changes `n`. For `3, 3` there are 2 subsets giving 0. After deduplication there is 1.

> [!watch] XOR instead of OR in the formula for the sum
> For the array `5 5` the XOR of all is 0, so you print 0. The subsets have the values 0, 5, 5, 0, with the sum 10. What matters is whether a bit occurs **somewhere**: `(5 | 5) · 2^(2−1) = 10`.

> [!watch] Reducing inputs modulo a prime first
> XOR acts on bits, and residues have different bits. For `8, 1`, the residues modulo 7 are 1 and 1, giving values 0 and 1. The true values modulo 7 are 0, 1 and 2.

### Check yourself

**1. Compute.** How many distinct values do `1, 2, 3, 4` give?

<details class="answer">
<summary>Find the rank</summary>

8. 3 is 1 XOR 2, so the rank is 3.

</details>

**2. Compute.** In that list, how many subsets give 5?

<details class="answer">
<summary>Spare factor</summary>

2, since `n − r = 1` and 5 = 4 XOR 1 is reachable.

</details>

**3. Predict.** Sum of XOR over all subsets of `2, 2, 4`.

<details class="answer">
<summary>OR times</summary>

OR is 6 and 2^(3−1) = 4, so 24.

</details>

**4. True or false.** Adding a number can lower the number of distinct values.

<details class="answer">
<summary>Span only grows</summary>

False. The span only grows.

</details>

**5. Find the bug.** `ways = power_mod(2, r)`.

<details class="answer">
<summary>Which exponent</summary>

It should be `n − r`. There are `2^n` subsets and `2^r` values, each reached equally often. So each value has `2^n / 2^r` subsets.

</details>

**6. Which technique?** "Choose a subset of numbers with XOR 0 and non-empty; count them."

<details class="answer">
<summary>Ways for 0 minus one</summary>

`2^(n−r) − 1`. Every buildable value, 0 included, is reached by `2^(n−r)` subsets. For 0 one of them is the empty set, which is not allowed here.

</details>

**7. Explain it back.** Why does each value appear the same number of times?

<details class="answer">
<summary>Free spares</summary>

Every choice of spare numbers can be completed in exactly one way by the independent ones. So each value collects one subset per spare choice.

</details>

### Change one thing

Append another copy of 22 to the five numbers. Predict the rank, the number of values and the ways per value. The rank stays 3, so there are still 8 values, but each now comes from 8 subsets.

### Book shelf for this lesson

[[book:SHP:390|Shoup §13.5 (from p. 372 printed)]] gives the counting law for finite fields: a space of dimension `m` over a field of size `q` has q^m elements. The rank–nullity statement is [[book:SHP:393|Theorem 13.28 (p. 375 printed)]].
