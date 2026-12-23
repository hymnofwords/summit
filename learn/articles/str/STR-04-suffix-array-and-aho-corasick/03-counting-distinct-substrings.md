---
id: STR-04.03
title: "Counting distinct substrings"
level: L6
hard: false
prereqs: [STR-04.02]
cues: ["number of distinct substrings", "count unique substrings", "subtract LCP", "each prefix of each suffix", "quadratic answer"]
---

> [!story] The stamp collector's rule
> A stamp collector gets one parcel after another. He counts only stamps he does not have yet. If the parcels are sorted so that similar ones come one after another, he needs to compare each parcel only with the one before. Whatever was in an earlier parcel is also in this one, or not at all.
>
> This is how to count all different substrings of a text, although there can be `n²/2` of them.

### The picture: each suffix brings its beginnings

> [!picture] Parcels and stamps
> Each substring is the beginning of some suffix. So go through the suffixes in sorted order and count what is new.
>
> | For the collector | In the text |
> |---|---|
> | a parcel | a suffix |
> | the stamps in it | its beginnings: one for each length |
> | "I have it already" | the beginnings shared with the suffix before |
> | new stamps | length of the suffix minus the LCP value |
> | the whole collection | all different substrings |

![Total substrings minus the sum of the LCP array.](img/distinct.svg)

### The idea in plain words

A text of the length `n` has `n(n + 1)/2` substrings if equal ones are counted repeatedly. In sorted order, each suffix repeats exactly as many beginnings as it shares with its predecessor. Subtract these repetitions. What is left are the different ones.

### A tiny example by hand

{{trace: STR-04/distinct.trace.md}}

`1 + 2 + 2 + 6 + 2 + 2 = 15`. With the formula: `6·7/2 − (1 + 3 + 0 + 0 + 2) = 21 − 6 = 15` ✓.

> [!pause] Predict first
> How many different substrings has `aaaa`?
>
> <details class="answer">
> <summary>Answer</summary>
>
> 4: one per length. `10 − (1 + 2 + 3) = 4` ✓.
>
> </details>

Every substring is the beginning of some suffix. So let the suffixes report one after the other. `a` brings `a`. `ana` brings `a`, `an`, `ana`, but `a` is already known, so 2 are new. `anana` starts with the known `a`, `an`, `ana`, so again 2 are new: `anan` and `anana`.

Why is it enough to look at the suffix just before? In sorted order, suffixes with the same beginning stand next to each other. If a beginning was seen anywhere before, the direct neighbour has it too.

### The precise version

Let `lcp[r]` be the number of letters that the suffix at place `r` shares with the suffix just before it in sorted order. All suffixes together have `n(n + 1)/2` beginnings. The suffix at place `r` repeats exactly `lcp[r]` of them. So:

`number of different non-empty substrings = n(n + 1)/2 − Σ lcp[r]`.

{{code: STR-04/distinct.teach.cpp region=solve}}

The result needs `long long`: for 200,000 letters it can reach about 2·10^10.

### Why it works

**Every substring is a beginning.** The substring from `i` to `j` is the beginning of the suffix `i` with `j − i + 1` letters.

**When is a beginning new?** Look at the suffix of the rank `r` and its beginning of the length `L`. If `L ≤ lcp[r − 1]`, its predecessor has it as well: not new. If `L > lcp[r − 1]`, the predecessor does not have it. Could an even earlier one have it? Then all suffixes in between would have it too, since words with the same beginning stand together in a sorted list. So no: it is new.

So the suffix `sa[r]` brings `n − sa[r] − lcp[r − 1]` new ones. The sum over all `r` is the formula.

**In one breath.** Words with a common beginning stand together, so the direct predecessor is the only witness you need.

**Check on the tiny example.** The 15 substrings: a, an, ana, anan, anana, b, ba, ban, bana, banan, banana, n, na, nan, nana ✓.

### What it costs

`O(n log² n)` for the suffix array, `O(n)` for the rest. For `n = 10^5` the result can be `5·10^9`: `long long`.

### Example problem E1: the number

> **Problem.** Print the number of different non-empty substrings.
>
> Limits in the local tests: `n ≤ 12`; in contests up to `10^5`.
>
> Example: a single letter gives 1.

**From first reading to a plan.** "Different substrings" and `n` larger than about 2000. For small `n`, put hashes of all substrings into a set.

**Testing.** Insert every substring into a set.

{{code: STR-04/distinct.contest.cpp region=snippet}}

### Refinements with the same idea

Each suffix `r` brings exactly the lengths from `lcp[r − 1] + 1` to `n − sa[r]`. That is an **interval** of lengths. With it you can answer more:

**How many of each length?** Add 1 for each interval, with a difference array, and form prefix sums. For mississippi: 4, 7, 7, 7, 7, 6, 5, 4, 3, 2, 1 for the lengths 1 to 11, together 53. Check for the length 1: m, i, s, p ✓.

**The total length of all different substrings.** Sum the numbers in each interval: `Σ (from + to)·(count)/2`. For mississippi that is 263.

**Only lengths from `a` to `b`.** Cut each interval to this range.

**Substrings with a property that grows with the length.** Example: "at least 3 vowels". For each place, the property holds from a certain length `L_i` on. Then the suffix brings `n − sa[r] − max(lcp[r − 1], L_i − 1)` new ones, if this is positive.

**Common to two texts.** The number of different substrings that occur in both is `D(s) + D(t) − D(s#t restricted)`, where the last one counts the different substrings of both together, without those that contain the separator. In general: (different in `s`) + (different in `t`) = (in at least one) + (in both).

> [!pause] Quick check
> `D(ab) = 3`, `D(ba) = 3`. How many are common?
>
> <details class="answer">
> <summary>Answer</summary>
>
> a and b: 2. In at least one: a, b, ab, ba: 4. `3 + 3 = 4 + 2` ✓.
>
> </details>

**Two examples in numbers.**

"How many different substrings of mississippi contain **at least two** `s`?" For each suffix: the length `L_i` from which on the condition holds, and the value shared with the predecessor.

| suffix | shared | `L_i` | new ones |
|---|:---:|:---:|:---:|
| issippi (length 7) | 1 | 3 | 5 |
| ississippi (10) | 4 | 3 | 6 |
| mississippi (11) | 0 | 4 | 8 |
| sissippi (8) | 2 | 3 | 6 |
| ssippi (6) | 1 | 2 | 5 |
| ssissippi (9) | 3 | 2 | 6 |

All other suffixes have fewer than two `s`. The sum is 36. Look at the second row: the condition holds from 3 letters on, but up to 4 letters everything has already been counted. So 5 to 10 letters are new.

"How many different substrings do `banana` and `bandana` have in common?" `D(banana) = 15`, `D(bandana) = 24`. Together they have 31 different ones. So `15 + 24 − 31 = 8`: a, an, ana, b, ba, ban, n, na ✓.

**By number of occurrences.** How many different substrings occur exactly `c` times? For `banana`: once 10, twice 4, three times 1. Check: `10 + 4 + 1 = 15` different ones, and `10·1 + 4·2 + 1·3 = 21` in total ✓. For mississippi: once 44, twice 7, four times 2 (`i` and `s`). `44 + 7 + 2 = 53` and `44 + 14 + 8 = 66` ✓. To compute this, use the groups from [[STR-04.02]]: a group of `c` suffixes whose common length is `L`, inside a larger group with the common length `L'`, contributes `L − L'` substrings that occur exactly `c` times.

**Weights.** If each letter has a value and the sum of the values over all different substrings is wanted, use prefix sums twice. For one suffix, the substrings of the lengths `x` to `y` have the total value `Σ (P[i + L] − P[i])`, and that is a difference in the prefix sums of `P`. So each suffix costs `O(1)`.

### A text that grows

"After each new letter: how many different substrings?" If a letter is attached at the **end**, all suffixes change, and the suffix array is of no use. Two ways out:

**Reverse the text.** Then the new letter is attached at the front, and only one new suffix is added. The number of different substrings is the same for a text and its reverse. The new suffix brings its length minus the larger one of its two agreements with the neighbours in the sorted list. If the whole text is known in advance, compute the suffix array of the full reverse, insert the ranks one after another into a set, and ask for the neighbours: `O(n log n)`.

**The suffix automaton** ([[STR-05.01]]) is built letter by letter and gives the number after each step directly.

For banana, the numbers are 1, 3, 6, 9, 12, 15. The third letter still brings 3 new ones, `n`, `an`, `ban`. The fourth letter brings `na`, `ana` and `bana`, but not `a`, which is already there. So it is 3 again.

### How large is the number usually?

In a random text over 26 letters, nearly everything is different. For 20,000 random letters, the average LCP value in a local run was 2.4 and the largest one 5. So only about 48,000 of the 200 million substrings are repetitions. In a text of equal letters it is the other way round: of 200 million only 20,000 are different.

This has a practical side. If your program is wrong by one for each repetition, a random test over 26 letters hardly shows it. Take two letters and short texts. With 8 to 12 random letters `a` and `b`, about a third of all substrings are repetitions, and every mistake becomes visible at once.

### Where the picture breaks

> [!picture] Where the collector differs
> The collector sees stamps. The program sees only lengths.
>
> | The picture suggests | What is true |
> |---|---|
> | he must keep all stamps | only the number of common letters with the last parcel |
> | the order of the parcels does not matter | it is essential: only in sorted order one predecessor is enough |
> | the empty envelope is a stamp | the empty string is usually not counted; read the statement |
> | more parcels mean more stamps | a parcel can bring nothing new: `a` after `a…` in several texts |

### Mistakes and misconceptions

> [!watch] Overflow in the total
> `n * (n + 1) / 2` multiplies first. In `int` that fails from `n = 46,341` on, although the half would still fit. For `n = 100,000` the result, 5,000,050,000, does not fit either. Write `1LL * n * (n + 1) / 2`.

> [!watch] Pairs of indices in place of strings
> "Number of substrings" may mean all pairs of start and end. Then it is just `n(n + 1)/2`. The word "different" makes the difference.

> [!watch] Joining texts without a separator
> `ab` and `ba` together have the substrings a, b, ab, ba. Joined as `abba` you also count `bb`, `abb`, `bba` and `abba`, which belong to neither text. Put a separator between them, and subtract the substrings that contain it.

> [!watch] Substrings with a separator counted
> For `s#t`, subtract all that contain `#`: each start before it with each end behind it.

> [!watch] The property test with `max` forgotten
> If a suffix brings lengths from 5 on, but the property already holds from 3 on, only those from 5 on are new.

> [!watch] Hashes with 32 bits in a set
> With `2·10^6` substrings, equal hashes of different strings are practically certain ([[STR-02.01]]).

> [!watch] The suffix array recalculated after each letter
> `n` times `O(n log² n)` is too slow from about `n = 3000` on.

### Check yourself

**1. Compute by hand.** `abab`?

<details class="answer">
<summary>Answer</summary>

`10 − (2 + 0 + 1) = 7`: a, ab, aba, abab, b, ba, bab.

</details>

**2. Predict.** For which texts of the length `n` is the number largest?

<details class="answer">
<summary>Answer</summary>

If all letters are different: then nothing repeats, and all `n(n + 1)/2` count.

</details>

**3. Compute by hand.** How many different substrings of the length 2 has `banana`?

<details class="answer">
<summary>Answer</summary>

3: an, na and ba. From the five places, an and na occur twice each.

</details>

**4. True or false.** The text and its reverse have the same number.

<details class="answer">
<summary>Answer</summary>

True. Reversing turns each substring of the text into one of the reversed text, and different ones stay different.

</details>

**5. Find the bug.** A program for "new letters of each suffix" uses `lcp[r]` in place of `lcp[r − 1]`, and 0 for the last one.

<details class="answer">
<summary>Answer</summary>

The **sum** is right, but the single numbers belong to the wrong suffixes. For the refinements with intervals, the result is wrong.

</details>

**6. What changes if.** only substrings that occur **at least twice** are to be counted?

<details class="answer">
<summary>Answer</summary>

Count for each `r` the increase: `Σ max(0, lcp[r] − lcp[r − 1])`. For banana: `1 + 2 + 0 + 0 + 2 = 5`: a, an, ana, n, na ✓.

</details>

**7. Explain it back.** Why is one predecessor enough as a witness?

<details class="answer">
<summary>Answer</summary>

In a sorted list, all words with the same beginning are neighbours. If the direct predecessor does not have it, nobody before has it.

</details>

### Change one thing

You want the number of different substrings that are **not** substrings of a second text `t`. Predict the plan.

For each suffix of `s`: the longest beginning that occurs in `t`, call it `m`. New and not in `t` are the lengths above `max(lcp, m)`. The values `m` come from the common suffix array: the minimum down to the nearest suffix of `t` in both directions. Two passes are enough.

### Quick recap

- Every substring is a beginning of a suffix.
- New ones per suffix: length minus LCP value with the predecessor.
- Total: `n(n + 1)/2 − Σ lcp`.
- Each suffix brings an interval of lengths: useful for counts per length and for properties.
- Growing text: reverse it, or use a suffix automaton.
