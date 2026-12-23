---
id: STR-04.05
title: "The longest repeated substring"
level: L6
hard: false
prereqs: [STR-04.04]
cues: ["longest repeated substring", "maximum LCP", "appears at least twice", "duplicate fragment", "repeat with overlap"]
---

> [!story] The refrain
> In a song, some lines return. What is the longest passage that occurs at least twice, word for word? Two listeners with highlighters would compare for hours. With a sorted list of all places, a single look at neighbours is enough.
>
> The longest repeated passage stands, so to speak, twice in the dictionary, and its two entries are neighbours.

### The picture: the most similar neighbours

> [!picture] Two neighbours with the longest common beginning
> Whoever is most similar to another stands directly beside it in a sorted list.
>
> | In the song | In the program |
> |---|---|
> | a passage that occurs twice | a common beginning of two suffixes |
> | the two places | two suffixes |
> | "most similar" | the largest common beginning |
> | looking only at neighbours | the maximum of the LCP array |
> | the passage itself | the first `best` letters from `sa[r]` |

![Scan n - 1 values.](img/repeated.svg)

### The idea in plain words

A string occurs twice exactly when it is a common beginning of two different suffixes. The longest one belongs to the pair with the longest common beginning. This pair can be found among the neighbours, since the value for distant pairs is a minimum of the neighbouring values.

### A tiny example by hand

{{trace: STR-04/repeated.trace.md}}

The maximum is 3: `ana`, at the places 3 and 1. The two occurrences overlap in the middle `a`.

> [!pause] Predict first
> What is the longest repeated substring of `abcabcab`?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `abcab`, at the places 0 and 3.
>
> </details>

### The precise version

`best = max lcp[r]`. If it is 0, no letter occurs twice. Otherwise the answer is the piece of the length `best` from `sa[r]` on. If one goes through the array from left to right and only accepts larger values, one gets the smallest in dictionary order among the longest.

{{code: STR-04/repeated.teach.cpp region=solve}}

### Why it works

**Neighbours are enough.** For the ranks `a < b`, the common beginning is `min(lcp[a], …, lcp[b − 1]) ≤ lcp[a]`. So no pair is better than the best neighbouring pair.

**The smallest one.** Substrings of the same length appear in the suffix array in dictionary order. The first maximum belongs to the smallest.

**In one breath.** Distant pairs share at most what neighbours on the way share.

**Check on the tiny example.** `max(1, 3, 0, 0, 2) = 3` ✓.

### What it costs

After suffix array and LCP array only one pass: `O(n)`.

An alternative without a suffix array: binary search on the length `L`. "Is there a repeated substring of the length `L`?" is monotonic, for if one of the length `L` exists, so does one of `L − 1`. Test with a set of hashes in `O(n)`. Together `O(n log n)`, with the small risk of equal hashes.

### Example problem E1: the longest passage

> **Problem.** Print the longest substring that occurs at least twice, or `-`.
>
> Limits in the local tests: `n ≤ 12`.
>
> Example: `a` gives `-`.

**From first reading to a plan.** May the occurrences overlap? How often must it occur? What happens in a tie? These three questions decide about the variant.

**Testing.** Try all lengths from long to short.

{{code: STR-04/repeated.contest.cpp region=snippet}}

### At least k times

`k` occurrences are `k` suffixes with this beginning. In sorted order, they are part of a block. So take each window of `k` neighbouring suffixes: its common beginning is the minimum of `k − 1` LCP values. The best window wins: a sliding minimum ([[DS-12.03]] shows the deque), `O(n)`.

**Example.** mississippi with `k = 3`: the LCP array is 1, 1, 4, 0, 0, 1, 0, 2, 1, 3. The minima of 2 neighbours: 1, 1, 0, 0, 0, 0, 0, 1, 1. The best is 1: `i` occurs at least three times (or `s`).

### Without overlap

The two places `i < j` must satisfy `j − i ≥ L`. The largest agreement alone does not decide now: `ana` in `banana` overlaps, and so the answer is `an` or `na` with the length 2.

Binary search on `L`: cut the sorted list wherever `lcp < L`. In each piece, all suffixes share `L` letters. Look at the smallest and the largest place in it. If their distance is at least `L`, `L` is possible. That costs `O(n)` per step.

Why is it monotonic? From two occurrences of the length `L` without overlap, cut off the last letter: two of the length `L − 1`.

> [!pause] Quick check
> The longest repeated piece of `aaaaaa` without overlap?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `aaa`, at 0 and 3.
>
> </details>

### The longest common substring of two texts

Join them with a separator: `banana#bandana`. Look for the largest LCP value between neighbours that begin in **different** texts. Among the sorted suffixes stand `anana#…` (from the first) and `andana` (from the second) with 2 common letters, `ana#…` and `ana` with 3, and `banana#…` and `bandana` with 3. So the length is 3: `ana` or `ban`.

**Why are neighbours enough here?** Take the best pair of different colours. Somewhere between them, the colour changes from one neighbour to the next. That pair shares at least as much.

**For `k` texts:** look for a window that contains all `k` colours and whose minimum is as large as possible. Two pointers and a sliding minimum: `O(total length)`. If only `t` of `k` texts are demanded, count the colours in the window.

**For two short texts** (up to about 5000 letters), the simple table is enough: `f[i][j]` = length of the common ending of the first `i` and `j` letters. `f[i][j] = f[i−1][j−1] + 1` if the letters are equal, otherwise 0. Do not confuse this with the longest common **subsequence** ([[DP-02.03]]).

### Groups by length: one pattern for many questions

Choose a length `L` and cut the sorted list wherever `lcp < L`. For mississippi, with only the groups of at least two:

| `L` | groups of places | smallest and largest place | without overlap? |
|:---:|---|---|---|
| 2 | {4, 1}, {6, 3}, {5, 2} | distance 3 | yes |
| 3 | {4, 1}, {5, 2} | distance 3 | yes, 3 ≥ 3 |
| 4 | {4, 1} | distance 3 | no, 3 < 4 |

So the longest passage without overlap has 3 letters. The same scheme answers many other questions; only the test per group changes:

- at least `k` times: the size of the group;
- in all `k` texts: the number of colours in the group;
- twice in **each** of the texts, without overlap: smallest and largest place per colour;
- at most a distance `D` between two occurrences: sort the places of the group and compare neighbours.

Whenever the property gets harder with growing `L`, use binary search: about `log n` passes with `O(n)` or `O(n log n)` each. This is less elegant than a direct solution, but short, safe, and fast enough in nearly all cases.

### Three texts by hand

`abcd`, `bcde` and `cdab`: what do all three have in common? The sorted suffixes with the number of their text, and the common letters with the line before:

| suffix | text | shared |
|---|:---:|:---:|
| ab | 3 | — |
| abcd | 1 | 2 |
| b | 3 | 0 |
| bcd | 1 | 1 |
| bcde | 2 | 3 |
| cd | 1 | 0 |
| cdab | 3 | 2 |
| cde | 2 | 2 |
| d | 1 | 0 |
| dab | 3 | 1 |
| de | 2 | 1 |
| e | 2 | 0 |

Move a window with two pointers: enlarge it until it contains all three texts, then shorten it from the left as long as this remains true. The window `b`, `bcd`, `bcde` has all three, with the minimum `min(1, 3) = 1`. The window `cd`, `cdab`, `cde` has the minimum 2. The one with `d` has 1. So the answer is 2: `cd` ✓.

Note that the longest agreement of all, `bcd` with 3 letters, belongs to only two texts. If you search for a piece common to at least two of the three, the answer would be that one. So write down beforehand how many colours the window must contain: all, or a given number `t`. The program stays the same; only the comparison `colours == k` becomes `colours >= t`.

### Repetitions directly one after another

"Is there a `w` with `ww` in the text?" (a **square**). For a fixed length `L = |w|`, look at the places 0, L, 2L, … Each square of this length contains two neighbouring ones. For `i` and `i + L`, compute the common beginning to the right and the common ending to the left. If together they reach at least `L`, there is a square. The places for all `L` together are `n/1 + n/2 + … = O(n log n)`, each with `O(1)` questions. An example: mississippi with `L = 3` and the places 3 and 6. To the right, `sissippi` and `sippi` share 2 letters. To the left, before them, `mis` and `missis` share the ending `is`: 2 letters. `2 + 2 ≥ 3`, so there are squares: `ississ` from the place 1 and `ssissi` from the place 2. More about this in [[STR-06.06]].

### Where the picture breaks

> [!picture] Where the refrain differs
> A singer repeats a line after it has ended. Text pieces may slide into one another.
>
> | The picture suggests | What is true |
> |---|---|
> | two occurrences are separate | without a further condition they may overlap |
> | the refrain is unique | there may be several of the same length |
> | what sounds similar counts | only exact agreement, letter by letter |
> | the longest passage occurs most often | usually the opposite: long passages are rare |

### Mistakes and misconceptions

> [!watch] Overlap not considered
> For `aaaa` the answer is `aaa`, not `aa`. If the statement forbids it, the maximum of the LCP array is wrong.

> [!watch] In joined texts, the maximum over all neighbours
> Two neighbours from the **same** text do not count. For `aaaa#b`, the maximum would be 3, but there is nothing in common.

> [!watch] Using the same separator between all texts
> In `ab$ab$` the longest repeated substring is `ab$`, with three characters, but the texts share only `ab`. The agreement runs into the separator, and with longer texts across it. Use `ab#ab$`, a different one for each text.

> [!watch] A window that is one too long
> For "occurs at least 2 times" one LCP value between two neighbours is enough. A window of two values joins **three** suffixes. For `banana` with `k = 2` you would get 1 instead of 3. For `k` occurrences take `k - 1` values.

> [!watch] Extending some match as far as it goes
> In `abxabcdybcd` you find `ab` twice and cannot extend it: `x` and `c` differ. So you answer 2. The longest is `bcd` with 3 letters. A match that cannot grow is not yet the longest. Compare all neighbours in the sorted order.

> [!watch] Hash search without checking
> Take `a = 1, b = 2, …`, base 31 and modulus 101. Then `ab` and `dj` both have the hash 33, and the program reports a repetition that does not exist. Large moduli make this rare, but not impossible. Compare the letters before you print, or use two moduli.

> [!watch] No output rule for "nothing repeated"
> If `best = 0`, `s.substr(sa[0], 0)` is empty. The statement asks for `-`.

### Check yourself

**1. Compute by hand.** mississippi: the longest repeated substring?

<details class="answer">
<summary>Answer</summary>

The maximum 4: `issi`, at the places 4 and 1 (they overlap in one `i`).

</details>

**2. Compute by hand.** And without overlap?

<details class="answer">
<summary>Answer</summary>

Length 3, for example `iss` at 1 and 4 or `ssi` at 2 and 5.

</details>

**3. Predict.** Can the longest repeated substring have the length `n − 1`?

<details class="answer">
<summary>Answer</summary>

Yes, for `aaaa…`: the places 0 and 1 share `n - 1` letters.

</details>

**4. True or false.** If the longest repeated substring has the length `L`, there is a repeated one for each smaller length.

<details class="answer">
<summary>Answer</summary>

True. Cut letters off at the end: both occurrences lose the same ones and stay equal.

</details>

**5. Find the bug.** For the longest common substring of `s` and `t`, the texts are joined without a separator.

<details class="answer">
<summary>Answer</summary>

For `ab` and `ba`, one gets `abba`. A common piece could reach over the seam, such as `bb`.

</details>

**6. What changes if.** the passage should occur **exactly** twice?

<details class="answer">
<summary>Answer</summary>

Look for ranks with `lcp[r]` larger than both neighbours `lcp[r − 1]` and `lcp[r + 1]`. Then the beginnings of the lengths between the larger neighbour (plus 1) and `lcp[r]` occur exactly twice.

</details>

**7. Explain it back.** Why must the best pair be neighbours?

<details class="answer">
<summary>Answer</summary>

Between two distant suffixes, each step can only lose letters. So one of the steps between them has at least the same value.

</details>

### Change one thing

You want the **shortest** substring that occurs exactly once. Predict the solution.

For the suffix with the rank `r`, the beginning of the length `max(lcp[r − 1], lcp[r]) + 1` is the shortest one that no neighbour shares, provided the suffix is long enough. The minimum over all `r` is the answer.

### Quick recap

- Twice = common beginning of two suffixes; the best pair are neighbours.
- `max lcp`; for `k` times, a window of `k − 1` values.
- Without overlap: binary search and the distance between smallest and largest place.
- Two texts: separator, colours, neighbours of different colours.
- `k` texts: a window with all colours.
