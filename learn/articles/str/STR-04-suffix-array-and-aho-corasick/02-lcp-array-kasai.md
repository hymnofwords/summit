---
id: STR-04.02
title: "LCP array (Kasai)"
level: L6
hard: false
prereqs: [STR-04.01]
cues: ["LCP array", "Kasai", "longest common prefix of neighbours", "height array", "linear after suffix array"]
---

> [!story] Neighbours in the dictionary
> Open a dictionary at any page. Neighbouring words resemble each other: "summer", "summit", "summon". How many letters do they share at the beginning? In a sorted list, this number says a lot. A long common beginning means that a piece of text occurs twice.
>
> The suffix array brings similar places together. The LCP array measures **how** similar. Only both together are a strong tool.

### The picture: scissors that cut off one letter

> [!picture] One letter less
> If two places agree for 5 letters, their right-hand neighbours agree for 4. So you need not begin at zero.
>
> | With paper strips | In the program |
> |---|---|
> | two neighbours in the sorted list | the suffixes `sa[r]` and `sa[r + 1]` |
> | the common beginning | `lcp[r]` |
> | cutting off the first letter of both | moving from the place `i` to `i + 1` |
> | "at least 4 letters still agree" | `h − 1` |
> | comparing on from there | the inner loop |

![The match length drops by at most one from one text position to the next.](img/lcp.svg)

### The idea in plain words

Do not go through the sorted list, but through the **text** from left to right. For the place `i`, compare with its successor in the sorted list. If they agree for `h` letters, the next place `i + 1` has a successor with which it agrees for at least `h − 1` letters. So continue counting from there.

### A tiny example by hand

`banana`, neighbours in sorted order:

{{trace: STR-04/lcp.trace.md}}

So the LCP array is 1, 3, 0, 0, 2.

> [!pause] Predict first
> What does the 3 mean for the text?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `ana` occurs at the places 3 and 1, that is, at least twice.
>
> </details>

### The precise version

`lcp[r]` is the length of the longest common prefix of the suffixes `sa[r]` and `sa[r + 1]`, for `r = 0 … n − 2`.

Kasai's algorithm:
1. Compute `rank`, the inverse of `sa`. Set `h = 0`.
2. For `i = 0 … n − 1`: if `i` is the last one in the sorted list, set `h = 0` and go on.
3. Let `j` be its successor. While the letters `s[i + h]` and `s[j + h]` agree: increase `h`.
4. Note `lcp[rank[i]] = h`. If `h > 0`, decrease it by 1.

{{code: STR-04/lcp.teach.cpp region=solve}}

### Why it works

**The key.** Let `j` be the successor of `i`, with `h ≥ 1` common letters. Cut off the first letter of both. The suffix `i + 1` still comes before the suffix `j + 1`, and they agree for `h − 1` letters. The direct successor of `i + 1` lies between them or is `j + 1` itself. In a sorted list, everything between two words with a common beginning also has this beginning. So the agreement with the direct successor is at least `h − 1`.

**The cost.** `h` falls by at most 1 per place (and the place that is last resets it once). It never exceeds `n`. So it can rise by at most `2n` in total: `O(n)` comparisons.

**In one breath.** One letter further to the right, at most one letter of the match is lost.

**Check on the tiny example.** `banana` has the successor `na`: 0. `anana` has `banana`: 0. `nana` is last. `ana` has `anana`: 3. `na` has `nana`: 2. `a` has `ana`: 1 ✓.

### What it costs

`O(n)`, much less than sorting. In a local run it took 0.007 seconds for 500,000 random letters, a tenth of the time for the suffix array.

### Example problem E1: the array itself

> **Problem.** Print the LCP array of a string.
>
> Limits in the local tests: `n ≤ 12`.
>
> Example: a single letter has an empty array.

**From first reading to a plan.** The LCP array is almost never the answer, but a step to it. The next sections show five uses.

**Testing.** Compare the sorted suffixes letter by letter.

{{code: STR-04/lcp.contest.cpp region=snippet}}

### Kasai's walk for mississippi

| place `i` | suffix | successor | starts with `h` | ends with `h` |
|:---:|---|---|:---:|:---:|
| 0 | mississippi | pi | 0 | 0 |
| 1 | ississippi | mississippi | 0 | 0 |
| 2 | ssissippi | none | — | — |
| 3 | sissippi | ssippi | 0 | 1 |
| 4 | issippi | ississippi | 0 | 4 |
| 5 | ssippi | ssissippi | 3 | 3 |
| 6 | sippi | sissippi | 2 | 2 |
| 7 | ippi | issippi | 1 | 1 |
| 8 | ppi | sippi | 0 | 0 |
| 9 | pi | ppi | 0 | 1 |
| 10 | i | ippi | 0 | 1 |

From the place 4 on, one sees the scissors at work: 4, 3, 2, 1. No letter is compared twice there. In sorted order: 1, 1, 4, 0, 0, 1, 0, 2, 1, 3.

### Any two suffixes

What do two suffixes share that are **not** neighbours? Let their ranks be `a < b`. The answer is the **minimum** of `lcp[a], …, lcp[b − 1]`.

Reason: going from word to word in the sorted list, the common beginning with the first word can only become shorter. After a gap with the value `m`, at most `m` letters are left. And if all values are at least `m`, all words share the first `m` letters.

With a sparse table ([[DS-07.01]]), the minimum of a range costs `O(1)`. So you have a function `common(i, j)` in `O(1)` after `O(n log n)` preparation. It is exact, in contrast to hashing.

**What `common` can do:**

- Compare two substrings in `O(1)`: look at the letter behind the common beginning, or at the lengths.
- Search with up to `k` errors: jump from error to error, `O(k)` per starting place.
- Palindromes: put the text and its reverse one behind the other; the arm length around a centre is a common beginning ([[STR-03.03]]).
- Repetitions `ww`: the places `i` and `i + |w|` must agree for at least `|w|` letters.

> [!pause] Quick check
> What do the suffixes 7 (`ippi`) and 1 (`ississippi`) of mississippi share?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The ranks 1 and 3: the minimum of 1 and 4 is 1. Indeed only `i`.
>
> </details>

**Search with errors, step by step.** The pattern `miss?` is not known exactly: you allow one wrong letter. Where in `mississippi` does `sisss` fit with at most one error? Join pattern and text with a separator. For the start 3, `common` says how far they agree: `siss` against `siss`, 4 letters. Jump over the wrong letter (`s` against `i`): one error. The pattern is finished: it fits ✓. For the start 0: `s` against `m` is the first error. Behind it, `isss` against `issi` agrees for 3 letters, then the second error: it does not fit. So each start costs at most (errors + 1) questions, not the length of the pattern.

### All pairs at once

"Sum of the common beginnings over **all** pairs of suffixes." There are `n²/2` pairs, each with a minimum over a range. So you need the sum of the minima of all ranges of the LCP array. For `banana`: the ranges of 1, 3, 0, 0, 2 have the minima 1, 3, 0, 0, 2 for one element, `min(1, 3) = 1` for the first two, and 0 for all others. The sum is 7.

For a long array, count for each value in how many ranges it is the smallest one. The nearest smaller value on the left and on the right limits these ranges, and a stack finds both in `O(n)` ([[DS-12.01]]). For equal values, use "smaller" on one side and "smaller or equal" on the other, so that no range is counted twice.

There is a check by a completely different way: a substring that occurs `c` times is shared by `c(c − 1)/2` pairs. In `banana`, `a` occurs three times: 3 pairs. `an`, `ana`, `n` and `na` occur twice: 1 pair each. `3 + 4 = 7` ✓. Such double counts are the best tests for programs about strings, since they are calculated without any suffix array.

### The tree that is hidden in the array

Look at the LCP array of mississippi, 1 1 4 0 0 1 0 2 1 3, as a landscape. Every maximal range in which all values are at least `L` is a group of suffixes with `L` common letters:

- `L = 1`: ranks 0–3 (`i`), 5–6 (`p`), 7–10 (`s`).
- `L = 2`: ranks 2–3 (`is`), 7–8 (`si`), 9–10 (`ss`).
- `L = 3`: ranks 2–3 (`iss`), 9–10 (`ssi`).
- `L = 4`: ranks 2–3 (`issi`).

The groups lie inside one another: they form a tree. This tree is the **suffix tree** without its text ([[STR-05.04]]). One finds all groups with a stack in a single pass, as for the largest rectangle ([[DS-12.02]]): there are at most `n − 1`. Many problems about "all substrings" become a DP over this tree: combine the data of the places from the leaves to the root.

### Several texts in one array

Join them with separators: `banana#bandana`. The separator must not occur in the texts. For several texts, use **different** separators; otherwise the matches can run across them: in `ab#ab#`, the agreement of both `ab#` would be 3 in place of 2. Then each suffix gets a colour: the text in which it begins. Many questions turn into "find a range in the sorted list that contains all colours and has a large minimum" ([[STR-04.05]]).

### Where the picture breaks

> [!picture] Where the dictionary differs
> In a dictionary neighbours are different words. Here they are pieces of the same text and may overlap.
>
> | The picture suggests | What is true |
> |---|---|
> | two similar neighbours are two different places without contact | they may overlap: `ana` in `banana` |
> | distant words share nothing | they share the minimum of all values in between |
> | the numbers belong to words | they belong to **gaps** between words; there are only `n − 1` |
> | long matches are rare | in `aaaa…`, the values are 1, 2, 3, … |

### Mistakes and misconceptions

> [!watch] Two different conventions
> For `abab` the sorted suffixes are 2, 0, 3, 1. With "agreement with the successor", the list is `2 0 1`, and with "agreement with the predecessor" it is `– 2 0 1`. If you mix them, every range minimum is taken one place too early or too late. Test a library with this word first.

> [!watch] The minimum over `a … b` in place of `a … b − 1`
> The value `lcp[b]` belongs to the gap behind `b`. For the suffixes 7 and 1 it would be 0 in place of 1.

> [!watch] Asking for the same suffix twice
> For `a = b` there are no neighbouring values between them, and the minimum of an empty range is infinite or garbage. But a suffix agrees with itself over its whole length. Return `n - i` before you ask the table.

> [!watch] The last suffix has no successor
> For the place with `rank[i] = n - 1` the program reads `sa[n]`, behind the end. In `banana` this is place 2, `nana`. Test for the last rank first, set `h = 0`, and go on with the next place.

> [!watch] Starting each comparison at 0
> The result is the same, so no test on small texts complains. But for `aaaa…` with `n` letters it makes about `n²/2` steps, 5·10^9 for 10^5. Keep `h` and lower it by 1 only. Then the whole loop is linear.

> [!watch] Comparing beyond the end
> In `aaaa` all letters agree, so only the end of the text stops the loop. `s[i + h] == s[j + h]` alone runs on. Check `i + h < n && j + h < n` first, in this order, because `&&` stops at the first false part.

> [!watch] Letting the separator count as a letter
> In `ab#ab#` the suffixes at 0 and 3 share `ab#`, three letters, although the texts share only two. The separator belongs to no text. Use a different separator for each text, so that no agreement can cross it.

### Check yourself

**1. Compute by hand.** The LCP array of `abab` (suffix array 2 0 3 1)?

<details class="answer">
<summary>Answer</summary>

2, 0, 1. `ab` and `abab` share two letters, `abab` and `b` none, `b` and `bab` one.

</details>

**2. Compute by hand.** And that of `aaaa`?

<details class="answer">
<summary>Answer</summary>

1, 2, 3. Each suffix is a beginning of the next longer one, so its full length counts.

</details>

**3. Predict.** What does it mean if all LCP values are 0?

<details class="answer">
<summary>Answer</summary>

All letters are different. If a letter occurred twice, two suffixes would begin with it, and they would stand in one block.

</details>

**4. True or false.** The largest LCP value belongs to the suffixes that share the most among **all** pairs.

<details class="answer">
<summary>Answer</summary>

True. The value of a distant pair is a minimum and so at most the value of a neighbouring pair.

</details>

**5. Find the bug.** A program decreases `h` also when it is 0.

<details class="answer">
<summary>Answer</summary>

Then `h` becomes -1, and the next comparison reads `s[i - 1]`. Lower it only if it is positive.

</details>

**6. What changes if.** you need the largest agreement of the suffix `i` with any **other** suffix?

<details class="answer">
<summary>Answer</summary>

Only its two neighbours in the sorted list matter: the maximum of two LCP values.

</details>

**7. Explain it back.** Why does the algorithm go through the text and not through the sorted list?

<details class="answer">
<summary>Answer</summary>

In the text, the next place is the present one without its first letter. That is why the knowledge can be carried over. In the sorted list, neighbours have no such relation.

</details>

### Change one thing

You need the LCP values, but the memory for `rank` is too much. Predict whether it works without it.

`rank` is needed to find the successor. But one can store the predecessor of each place directly: `phi[sa[r]] = sa[r − 1]`, calculate the values in the order of the text and bring them into the sorted order at the end. That is the same algorithm with other arrays and better use of the cache.

### Quick recap

- `lcp[r]`: common beginning of neighbours in the suffix array.
- Kasai: through the text, `h` falls by at most 1 per step: `O(n)`.
- Any two suffixes: the minimum over the gaps between them.
- With a sparse table, `O(1)` per question, and exact.
- Several texts: different separators and colours.
