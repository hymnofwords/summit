---
id: CMB-04.07
title: "From \"at least\" to \"exactly\": binomial inversion and min-max"
level: L7
hard: false
prereqs: [CMB-04.01, CMB-01.06]
cues: ["exactly k", "at least k", "binomial inversion", "min-max inclusion-exclusion", "expected time until all are collected", "fix j of them and leave the rest free"]
---

> [!story] The tournament with a bet
> Two teams with `n` players each play a tournament of duels. Every player of team A meets one player of team B, and the pairing is drawn by lot. The stronger one always wins. A friend bets that team A will win **exactly** `k` duels. In how many of the `n!` pairings is that so?
>
> You try to fix `k` winning duels. That part is easy. But the other `n - k` duels are now supposed to be lost, all of them, and that is hard to control. If only you were allowed to say "and the rest does not matter".

### The picture

> [!picture] Counting with stickers
> Take a pairing in which team A wins 3 duels. Put stickers on exactly 2 of the winning duels. There are `C(3, 2) = 3` ways to do it. So if you count "pairings with 2 stickers", this pairing appears three times.
>
> | With stickers | In the formula |
> |---|---|
> | choose `j` winning duels, leave the rest free | `atLeast[j]` |
> | a pairing with `k` wins appears several times | the factor `C(k, j)` |
> | peeling the extra copies off again | the signs `(-1)^(j-k)` |
> | the true number with `k` wins | `exactly[k]` |

![A pairing with three wins is counted three times when two stickers are placed](img/exactly.svg)

### The idea in plain words

"Exactly" is hard, "at least these" is easy. So count the easy thing on purpose, although it counts many objects several times. You know **how often** each object is counted: an object with `k` marks is counted `C(k, j)` times. That is a system of equations, and it can be solved with one formula.

The name `atLeast` is common but a little dangerous. It is **not** the number of objects with at least `j` marks. It is the number of pairs "object plus a choice of `j` of its marks".

### A tiny example by hand

Team A has the strengths 2, 4, 6, team B has 1, 3, 5.

Count stickers. A player with 2 can beat only 1. A player with 4 can beat 1 and 3. A player with 6 beats all.

| stickers `j` | ways to choose `j` winning duels | rest free | `atLeast[j]` |
|:---:|---|:---:|:---:|
| 0 | 1 | 3! = 6 | 6 |
| 1 | 1 + 2 + 3 = 6 | 2! = 2 | 12 |
| 2 | 2 and 4: 1, 2 and 6: 2, 4 and 6: 4, together 7 | 1 | 7 |
| 3 | 1 | 1 | 1 |

Now go back from the top:

- exactly 3: `1`.
- exactly 2: `7 - 3 · 1 = 4`.
- exactly 1: `12 - 2 · 7 + 3 · 1 = 1`.
- exactly 0: `6 - 12 + 7 - 1 = 0`.

The sum is `0 + 1 + 4 + 1 = 6 = 3!` ✓.

> [!pause] Why is `atLeast[1] = 12` although there are only 6 pairings?
>
> <details class="answer">
> <summary>Answer</summary>
>
> A pairing with three wins is counted three times, one with two wins twice. `1·1 + 4·2 + 1·3 = 12`.
>
> </details>

### The precise version

Let `exactly[k]` be the number of objects with exactly `k` marks. Define

$$\text{atLeast}[j] = \sum_{k \ge j} \binom{k}{j}\,\text{exactly}[k].$$

Then

$$\text{exactly}[k] = \sum_{j \ge k} (-1)^{j-k} \binom{j}{k}\,\text{atLeast}[j].$$

This is **binomial inversion**. For `k = 0` it is the usual inclusion–exclusion of [[CMB-04.01]].

{{code: CMB-04/exactly.main.cpp region=invert}}

### Why it works

Insert the first formula into the second. An object with `m` marks is counted

$$\sum_{j=k}^{m} (-1)^{j-k} \binom{j}{k}\binom{m}{j}$$

times. Choosing `j` out of `m` and then `k` out of the `j` is the same as choosing the `k` first and then `j - k` out of the other `m - k` ([[CMB-01.06]]). So the sum equals

$$\binom{m}{k} \sum_{i=0}^{m-k} (-1)^i \binom{m-k}{i}.$$

The sum on the right is `(1 - 1)^{m-k}`. That is 1 for `m = k` and 0 otherwise. So exactly the objects with `k` marks survive, each once.

**In one breath.** The alternating row of Pascal's triangle is 0, except for the row with a single 1.

### What it costs

`O(n²)` for all `k`, or `O(n)` for one single `k`. If `n` is around `10^5` and all `k` are wanted, write the sum as a convolution: with `j! · atLeast[j]` and `(-1)^i / i!` it has the right form for NTT ([[ALG-04.05]]).

### Example problem E1: the duels

> **Problem.** All `2n` strengths are different. For each `k`, print the number of pairings with exactly `k` wins for team A, modulo `10^9 + 7`.
>
> Limits: `n ≤ 2000`.

**From first reading to a plan.** Fix `j` winning duels and leave the rest free. The free part gives `(n - j)!`. It remains to count the ways to choose `j` winning duels.

Sort both teams and go through team A from weak to strong. Let `weaker` be the number of opponents that this player beats. If `j - 1` duels are fixed already, all their opponents are among the `weaker` ones, since the earlier players were weaker still. So there are `weaker - (j - 1)` left to choose from. That is a clean DP:

`chosen[j] += chosen[j-1] · (weaker - (j - 1))`.

{{code: CMB-04/exactly.main.cpp region=duels}}

The sorting is what makes the count independent of the choices so far. Without it, you would need to know **which** opponents are taken.

> [!pause] Why does the loop over `j` run downwards?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Each player of team A takes part in at most one fixed duel. As in the 0/1 knapsack, a downward loop uses each player at most once ([[DP-02.01]]).
>
> </details>

### Min-max: the last one and the first one

A second tool changes "the last of a group" into "the first of a group". For numbers `t_1 … t_n`:

$$\max(S) = \sum_{\emptyset \ne T \subseteq S} (-1)^{|T|+1} \min(T).$$

For two numbers: `max(a, b) = a + b - min(a, b)` ✓.

Why would anybody want that? Because of expected values. "When has the **last** of the cards arrived?" is hard, since it depends on the whole history. "When has the **first** of the cards in `T` arrived?" is easy: if a card from `T` arrives each day with the probability `p`, it takes `1/p` days on average ([[PRB-01.09]]). The formula is linear, so it holds for the expected values as well, even though the times depend on each other.

### Worked example: collecting all cards

A shop gives one card per day. Card `i` comes with the probability `w_i / W`, where `W` is the sum of the weights. For a set `T` with the weight `s`, the first card of `T` takes `W / s` days on average. So the answer is

$$\sum_{T} (-1)^{|T|+1}\, \frac{W}{s(T)}.$$

For the weights 1 and 3: `4/1 + 4/3 - 4/4 = 13/3 ≈ 4.33` days. For three equal cards: `3 · 3 - 3 · 3/2 + 1 = 5.5`, and the classic formula `3 · (1 + 1/2 + 1/3) = 5.5` agrees ✓.

There are `2^n` sets, but the term depends only on the **weight** of the set. So group by weight with a knapsack that carries the sign: adding a card turns the sign round.

{{code: CMB-04/exactly.main.cpp region=all}}

With a total weight of up to `10^4` and 100 cards, this is a million steps in place of `2^100`.

**The k-th to arrive.** There is a version for the k-th largest instead of the maximum. The coefficient becomes `(-1)^{|T|-k} C(|T| - 1, k - 1)`. If `n - k` is small, the knapsack gets one more dimension of size `n - k + 1`.

### A third example: exactly k colours

How many ways are there to colour a row of `n` posts with exactly `k` out of `m` colours so that neighbours differ? With "at most `j` given colours" it is easy: `j · (j-1)^{n-1}`. Here the easy quantity is a real "at most", and the inversion runs in the other direction:

$$\text{exactly}(k) = \sum_{j} (-1)^{k-j} \binom{k}{j}\, j\,(j-1)^{n-1},$$

then multiply by `C(m, k)` for the choice of the colours. For `n = 3` and `k = 2`: `2 · 1 - 2 · 0 = 2`, namely `aba` and `bab` ✓.

So first write down which easy count you have. "Subsets of a set of size `k`" gives `C(k, j)`; "stickers on `k` marks" gives `C(j, k)`.

### How to recognise it

The word "exactly" is the signal, together with a choice that becomes easy as soon as the rest is free. If fixing `j` marks gives a product, a factorial or a power, the inversion is the last line of the solution.

### Where the picture breaks

> [!picture] Where the stickers mislead
>
> | The picture suggests | What is true |
> |---|---|
> | `atLeast[j]` counts objects | it counts objects with a choice; it can be larger than the number of all objects |
> | any overcount can be repaired | only if each object with `k` marks is counted the same number of times, here `C(k, j)` |
> | min-max works for probabilities of single events | it works for numbers and their expected values, not for "the most likely last card" |

### Mistakes and misconceptions

> [!watch] Reading `atLeast[j]` as a real "at least"
> The true number of objects with at least `j` marks is the sum of `exactly[k]` for `k ≥ j`. In the example that is 5 for `j = 2`, while `atLeast[2] = 7`.

> [!watch] The wrong binomial
> For stickers the factor is `C(j, k)` with `j` on top. With `C(k, j)` all terms for `j > k` are 0.

> [!watch] Forgetting the free rest
> Fixing `j` duels leaves `(n - j)!` ways for the others. Without this factor, only the choices are counted.

> [!watch] A negative number of choices
> `weaker - (j - 1)` can drop below 0. Then the state is impossible and must stay 0.

> [!watch] The empty set in min-max
> The sum runs over non-empty sets. The empty set has the weight 0 and would divide by 0.

> [!watch] Precision with alternating signs
> For 50 cards the terms are huge and cancel each other. `double` returns nonsense. Work modulo a prime or with a DP without signs.

> [!watch] Forgetting to test the total
> The sum over all `k` of `exactly[k]` must be the number of all objects. This is one line of code.

### Check yourself

**1. Compute by hand.** Permutations of 3 with exactly 1 fixed point.

<details class="answer">
<summary>Answer</summary>

`atLeast[j] = C(3, j) · (3 - j)!`: 6, 6, 3, 1. Exactly 1: `6 - 2 · 3 + 3 · 1 = 3` ✓ (123 with one place fixed and the other two swapped).

</details>

**2. Predict.** All players of team A are stronger than all of team B. What is the result for `n = 3`?

<details class="answer">
<summary>Answer</summary>

`0 0 0 6`. Every pairing has three wins.

</details>

**3. True or false.** `exactly[n] = atLeast[n]`.

<details class="answer">
<summary>Answer</summary>

True. The sum has one term, for `j = n`.

</details>

**4. Find the bug.** The total of all `exactly[k]` is `n!`, but some entries are negative before the reduction modulo `p`.

<details class="answer">
<summary>Answer</summary>

A count is never negative, so some `atLeast[j]` is wrong. The total uses only `exactly` summed with all `C`s and equals `atLeast[0]`, so it does not reveal errors in the others. Compare with a brute force for `n = 4`.

</details>

**5. Explain it back.** Why may min-max be used although the arrival times depend on each other?

<details class="answer">
<summary>Answer</summary>

The formula is true for every single run, as an identity between numbers. The expected value of a sum is the sum of the expected values, with or without dependence.

</details>

**6. What changes if.** you want the number of pairings with an **even** number of wins?

<details class="answer">
<summary>Answer</summary>

Sum `exactly[k]` over even `k`. Or directly: `(A + B)/2`, where `A` is the number of all pairings and `B` is the sum of `(-1)^k exactly[k]`, which equals `Σ (-2)^j atLeast[j]`.

</details>

**7. Estimate.** `n = 2000`, all `k`. How many steps does the inversion need?

<details class="answer">
<summary>Answer</summary>

About `n²/2 = 2` million multiplications, plus the binomials. If memory is tight, use factorials in place of the table.

</details>

### Change one thing

In the card shop, each day brings no card at all with the probability 1/2. Predict the new formula.

The first card of `T` now arrives with the probability `s / (2W)` per day. Every term doubles, so the whole answer doubles.

### Quick recap

- Count "`j` fixed, the rest free", then invert with `(-1)^{j-k} C(j, k)`.
- `atLeast[j]` counts objects together with a choice of `j` marks.
- Sort first, so that the number of free choices depends only on `j`.
- Min-max turns the last arrival into a signed sum of first arrivals, also for expected values.
- Group subsets by their weight with a signed knapsack.
- Test: the results must add up to the number of all objects.
