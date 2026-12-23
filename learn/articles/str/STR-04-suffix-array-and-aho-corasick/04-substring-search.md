---
id: STR-04.04
title: "Substring search"
level: L6
hard: false
prereqs: [STR-04.03]
cues: ["substring search with suffix array", "count occurrences of pattern", "binary search on suffixes", "many queries one text", "block of the array"]
---

> [!story] The telephone directory
> In a telephone directory, all people named Miller stand together. You open it in the middle, see "Parker", go to the left, and after a few steps you have the first and the last Miller. How many there are you know without counting: the difference of two positions.
>
> The suffix array is a telephone directory of all places in the text. All places at which a pattern begins stand together in one block.

### The picture: a block with two ends

> [!picture] Looking for a name
> Whoever begins with "ana" is neither before all of them nor after them. So look for the two borders.
>
> | In the directory | In the program |
> |---|---|
> | the entries | the suffixes in sorted order |
> | the name | the pattern `p` |
> | the first entry that is not smaller | `lower_bound` |
> | the first entry that is larger, looking only at the beginning | `upper_bound` |
> | the number of entries | `hi − lo` |

![Block length equals the number of occurrences.](img/search.svg)

### The idea in plain words

A pattern occurs at the place `i` exactly when the suffix `i` begins with it. In sorted order, all these suffixes stand side by side. Two binary searches find the beginning and end of the block. The length of the block is the number of occurrences, and the block itself lists the places.

### A tiny example by hand

Looking for `ana` in `banana`:

{{trace: STR-04/search.trace.md}}

The block goes from rank 1 to 2: two occurrences, at the places 3 and 1.

> [!pause] Predict first
> And which block belongs to `n`?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Ranks 4 and 5: `na` and `nana`. So `n` occurs twice.
>
> </details>

### The precise version

Compare only the first `|p|` letters of a suffix with `p`:

- `lo` = the first rank with (beginning of the suffix) ≥ `p`,
- `hi` = the first rank with (beginning of the suffix) > `p`.

{{code: STR-04/search.teach.cpp region=solve}}

`s.compare(i, q.size(), q)` compares at most `q.size()` letters from the place `i` on. If the suffix is shorter, it takes what is there.

### Why it works

**A block.** If the suffixes with the ranks `a < b` begin with `p`, so does each one in between: it is not smaller than the first and not larger than the second.

**Binary search is allowed.** Cut to `|p|` letters, the suffixes are still sorted (equal ones side by side). So "≥ p" is false first and then true.

**In one breath.** Everything that begins with `p` stands together, and two searches find the ends.

**Check on the tiny example.** `a` < `ana` = `ana` = `ana`(na) < `ban` ✓.

### What it costs

`O(|p|·log n)` per pattern, after the suffix array has been built. For `n = 5·10^5` and `q = 10^5` patterns with 20 letters: `10^5·2·19·20 ≈ 8·10^7` letter comparisons at most.

It can be faster: `O(|p| + log n)`, if one uses the LCP values to skip letters that have already been compared. That is rarely necessary.

### Example problem E1: how often?

> **Problem.** Given a text and `q` patterns. Print how often each one occurs.
>
> Limits in the local tests: `n ≤ 12`, `q ≤ 6`.
>
> Example: a pattern that is longer than the text gives 0.

**From first reading to a plan.** One text, many patterns. Are the patterns known in advance? Then Aho–Corasick is possible too. If they come one by one (online), the suffix array is the natural choice.

**Testing.** Check every start place.

{{code: STR-04/search.contest.cpp region=snippet}}

### Both searches by hand

Where does `ss` stand in mississippi? The sorted suffixes, with ranks: 0 i, 1 ippi, 2 issippi, 3 ississippi, 4 mississippi, 5 pi, 6 ppi, 7 sippi, 8 sissippi, 9 ssippi, 10 ssissippi. Only the first two letters are compared.

| search for `lo` | middle | its two letters | result |
|---|:---:|:---:|---|
| 0 to 11 | 5 | pi | smaller: go right |
| 6 to 11 | 8 | si | smaller: go right |
| 9 to 11 | 10 | ss | not smaller: go left |
| 9 to 10 | 9 | ss | not smaller: go left |

So `lo = 9`. The search for `hi` goes the same way to 10 (`ss` is not larger: go right) and ends at 11. The block has 2 entries: the places 5 and 2 ✓.

You can see here why `n` must be allowed as a result: the block reaches to the very end. A program that searches only up to `n − 1` loses the last occurrence.

### Narrowing letter by letter

There is a second way to find the block: take the letters of the pattern one after another and make the block smaller. For `iss` in mississippi: after `i` the ranks 0 to 3, after `is` 2 to 3, after `iss` 2 to 3. Each step needs two binary searches, but compares only **one** letter per suffix, the one behind the known beginning.

This costs `O(|p|·log n)` as well. Its advantage: it tells you how far the pattern can be found. For `ist`, the block is empty after the third letter. So the longest beginning of `ist` that occurs is `is`. If one does this for every start in the pattern, one gets the **matching statistics**: for each place of `p`, how many letters from there on occur somewhere in the text. For `nabana` against the text `banana`: 2, 1, 4, 3, 2, 1. The longest common substring is the maximum, `bana`.

And one more thing: the smallest number of pieces of the text from which `p` can be put together. Always take the longest piece possible: `na` + `bana`, two pieces. Taking the longest is never wrong, because a shorter one leaves more work for the rest. If a letter does not occur in the text at all, there is no solution: test for a block that is empty after the first letter.

### Which tool for which search?

| Situation | Tool | Cost |
|---|---|---|
| one pattern, one text | prefix function or Z ([[STR-02]]) | `O(n + m)` |
| many patterns, all known | Aho–Corasick ([[STR-04.08]]) | `O(n + total length)` |
| one text, patterns one by one | suffix array | `O(m log n)` each |
| the same, more complicated questions | suffix automaton ([[STR-05.01]]) | `O(m)` each |
| substrings of the text as patterns | suffix array and LCP | `O(log n)` each |
| approximate comparison, 2D | hashing | — |

**The fifth line** deserves a closer look. If the pattern is given as "the substring from `l` to `r`", you do not have to compare letters. Start at the rank of `l` and widen the block to both sides as long as the minimum of the LCP values is at least `r − l + 1`. With a sparse table and binary search, this costs `O(log n)`, however long the pattern is.

> [!pause] Quick check
> How often does the substring from place 1 to 3 (`ana`) occur in `banana`? Use the LCP array 1, 3, 0, 0, 2.
>
> <details class="answer">
> <summary>Answer</summary>
>
> The rank of the place 1 is 2. To the left: `lcp[1] = 3 ≥ 3`, one step, then `lcp[0] = 1 < 3`: stop. To the right: `lcp[2] = 0`: stop. The block has the ranks 1 to 2: twice ✓.
>
> </details>

### Questions about the places in the block

A block of ranks is a range in the array `sa`. So further conditions become range queries:

- **The first occurrence:** the minimum of `sa` in the block (sparse table).
- **The first occurrence from the place `x` on:** the smallest value ≥ `x` in a range (persistent segment tree or merge sort tree, [[DS-13]]).
- **How many occurrences within `[l, r]` of the text?** The number of values between `l` and `r − m + 1` in the block: counting in a rectangle, offline with a Fenwick tree ([[DS-14.01]]).
- **In how many different documents?** With the texts joined and coloured: the number of different colours in the block.
- **Without overlapping:** the largest number of occurrences that do not overlap. Jump greedily from occurrence to occurrence.

**An example with a rectangle.** "How often does `i` occur in mississippi between the places 3 and 9?" The block for `i` has the ranks 0 to 3, with the places 10, 7, 4, 1. Between 3 and 9 lie 7 and 4: twice. For one question one can look at the whole block. If there are 10^5 questions and the blocks are long, sort the questions by their right end in the rank order, insert the places one after another into a Fenwick tree, and take differences.

### A smaller index

For very large texts, 4 bytes per letter for `sa` is much. The **FM index** needs only the Burrows–Wheeler transform and counts: it searches the pattern from back to front. With the block `[lo, hi)` for the ending so far, and a new letter `c` in front, the new block is `[C[c] + occ(c, lo), C[c] + occ(c, hi))`. Here `C[c]` is the number of smaller letters, and `occ(c, i)` the number of `c` among the first `i` letters of the transform. For `banana$` with the transform `annb$aa`, `C` is `$` 0, a 1, b 4, n 5. Searching for `ana` from the back: `a` gives the block 1 to 4, `na` gives 5 to 7, `ana` gives 2 to 4. Two occurrences ✓. Programs that search in genomes work like this. In contests it is hardly needed, but the step "extend to the left" is a pretty use of the same block idea.

### Where the picture breaks

> [!picture] Where the directory differs
> Names are short. Suffixes are as long as the rest of the text.
>
> | The picture suggests | What is true |
> |---|---|
> | an entry equals the name | the entry only **begins** with it |
> | the entries in the block are sorted by page | they are sorted by what follows; the places are in a jumbled order |
> | one look is enough to compare | each comparison costs up to `|p|` letters |
> | an empty name does not exist | the empty pattern "occurs" at every place |

### Mistakes and misconceptions

> [!watch] `upper_bound` with full suffixes
> `anana` is larger than `ana` as a word. If the whole suffixes are compared, the block contains only the suffix that is exactly equal. Cut to `|p|` letters.

> [!watch] The arguments of the comparison function
> `lower_bound` calls it as (element, value), `upper_bound` as (value, element). That is why the two lambdas in the code differ.

> [!watch] Copying in every comparison
> `s.substr(i, m) < p` creates a new string of `m` letters each time. For 10^5 searches with patterns of 1,000 letters and about 34 comparisons each, that is 3.4·10^9 copied letters. `s.compare(i, m, p)` compares in place and stops at the first difference.

> [!watch] Counting with an exact `find` in a loop
> For `aaaa…` and `a…a`, `find` costs up to `n·m` in total.

> [!watch] Expecting the places in rising order
> The block for `ana` gives the places 3 and 1. The order is that of the suffixes, not that of the text. If the statement wants the places from left to right, copy the block and sort it. For "the first place" you need a range minimum.

> [!watch] Building the array for a single pattern
> One search needs one pass with the prefix function, about `n + m` steps. The suffix array takes a sort in many rounds first, perhaps fifty times as long. It pays off when many patterns come for the same text.

> [!watch] Upper and lower case
> A search for `the` does not find `The`, because the codes 116 and 84 are different. In sorted order the two blocks are even far apart. If case does not matter, convert text and patterns to lower case before you build the array.

### Check yourself

**1. Compute by hand.** The block for `iss` in mississippi (4: `issippi` with the rank 2, 1 with the rank 3)?

<details class="answer">
<summary>Answer</summary>

Ranks 2 and 3: two occurrences, at 4 and 1.

</details>

**2. Compute by hand.** `lo` and `hi` for `c` in `banana`?

<details class="answer">
<summary>Answer</summary>

Both are 4. All suffixes with `a` and `b` stand before, those with `n` after. The block is empty: 0 occurrences.

</details>

**3. Predict.** How many comparisons of strings are made per search for `n = 10^6`?

<details class="answer">
<summary>Answer</summary>

About 40: two binary searches with about 20 steps each, since `2^20` is about `10^6`.

</details>

**4. True or false.** If `p` occurs, `sa[lo]` is a place where it begins.

<details class="answer">
<summary>Answer</summary>

True. If it does not occur, `lo` is only the place where it would have to stand.

</details>

**5. Find the bug.** A program checks "occurs?" with `lo < n`.

<details class="answer">
<summary>Answer</summary>

`lo < n` only says that something larger exists. The beginning must be compared, or `hi > lo`.

</details>

**6. What changes if.** the pattern contains a joker at the **end**, such as `ana*`?

<details class="answer">
<summary>Answer</summary>

Nothing: that is the block for `ana`. A joker in the middle breaks the method.

</details>

**7. Explain it back.** Why do occurrences and ranks fit together so well?

<details class="answer">
<summary>Answer</summary>

Each place is the beginning of one suffix. The suffixes with the same beginning form a block in sorted order.

</details>

### Change one thing

Each question asks: "How many suffixes are **smaller** than `p`?" Predict the answer in one word.

`lo`. The first binary search delivers exactly this number.

### Quick recap

- Occurrences = suffixes that begin with the pattern = a block of ranks.
- Two binary searches, comparing only `|p|` letters.
- `O(|p|·log n)` per pattern, online.
- Patterns that are substrings: widen the block with the LCP array in `O(log n)`.
- Conditions on the places: range queries over `sa`.
