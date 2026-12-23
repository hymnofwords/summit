---
id: STR-01.04
title: "Substrings vs subsequences"
level: L2
hard: false
prereqs: [STR-01.03]
cues: ["substring", "subsequence", "contiguous", "not contiguous", "is a subsequence", "count occurrences", "overlapping occurrences", "count subsequences", "number of substrings", "distinct substrings", "n(n+1)/2", "2^n subsequences", "greedy matching", "prefix", "suffix"]
---

### Two words that sound alike and mean different things

Take the string `abcde`. Some of its pieces are made of letters that sit **next to each other**: `bcd`, `abc`, `e`. These are **substrings**. Other pieces keep the original order but may skip letters: `ace`, `bd`, `ae`. These are **subsequences**.

Every substring is a subsequence, because taking a block is a way of keeping the order. The reverse is false: `ace` is a subsequence of `abcde` but not a substring.

The two words are easy to mix up, and the mix-up is costly, because the two ideas have very different sizes. A string of length `n` has only `n(n + 1)/2` substrings, but as many as `2ⁿ` subsequences. Questions about substrings are often solved by looking at each start and end. Questions about subsequences usually need a clever **one-pass** trick, because there are far too many to list.

This section makes the difference concrete, and gives four tools: the test for a subsequence, the count of overlapping occurrences of a substring, a one-pass count of subsequences of a given shape, and the set of distinct substrings of a short string.

> [!picture]
> **Everyday picture: cutting a ribbon, and picking beads from it.** A ribbon has letters printed on it in a row. A **substring** is what you get by cutting out one piece with two snips: the letters stay in a solid block. A **subsequence** is what you get by picking letters off the ribbon with tweezers, from left to right, leaving gaps: you may skip any letters, but you may not change their order.
>
> | With the ribbon | In the string |
> |---|---|
> | one piece cut with two snips | a **substring** `s[i..j]` |
> | picking beads left to right, skipping some | a **subsequence** |
> | the two snip positions | the start `i` and the end `j` |
> | a bead you skip | a letter left out |
> | the beads in the same left-to-right order | order preserved |
> | a piece that is also a bead pick | every substring is a subsequence |

![The string abcde shown twice. In the first row the letters c, d and e are highlighted as one block, labelled substring cde. In the second row the letters a, c and e are highlighted with gaps, labelled subsequence ace, skip b and d. A note says every substring is a subsequence, and most subsequences are not substrings.](img/subs.svg)

### The idea in plain words

**How many are there?** A substring is fixed by its start and its end: pick two positions `i ≤ j`. That gives `n(n + 1)/2` substrings if you count by position. A subsequence is fixed by which letters you keep: each of the `n` letters is in or out, giving `2ⁿ` choices (including the empty one). For `n = 20` that is 210 substrings against more than a million subsequences. For `n = 30`, it is 465 against over a billion.

**Is** `t` **a subsequence of** `s`**?** Walk through `s` once. Keep a pointer `k` into `t`, starting at 0. Each time the current letter of `s` equals `t[k]`, advance `k`. If `k` reaches the end of `t`, the answer is yes. This is a **greedy** matching: match each letter of `t` at the *earliest* possible place. Matching early never hurts, because it leaves the longest possible stretch of `s` for the remaining letters.

**Counting subsequences of a given shape.** To count the subsequences of `s` that spell `abc`, you cannot list them. Instead, count how many ways you could have built each *prefix* of the target so far, and extend as you read. When you see an `a`, one more start exists. When you see a `b`, every earlier `a` can pair with it, adding `a`-count to the `ab`-count. When you see a `c`, every earlier `ab` can pair with it, adding the `ab`-count to the answer.

**Counting occurrences of a substring.** Try every start position and compare. Overlaps count: in `aaaa`, the pattern `aa` occurs at positions 0, 1 and 2.

### The precise version

The subsequence test is one loop:

{{code: STR-01/subseq.cpp region=is-subsequence}}

The pointer `k` moves forward only when a letter of `s` matches the next wanted letter. At the end, `k == t.size()` says every letter of `t` was found in order. An empty `t` is a subsequence of anything: `k` starts at 0 which equals `t.size()`, and the answer is `true`.

Counting occurrences of a pattern as a substring:

{{code: STR-01/subseq.cpp region=count-occurrences}}

For each start, `text.compare(start, m, pattern)` compares the next `m` letters with the pattern and returns 0 when they are equal. The loop condition `start + pattern.size() <= text.size()` keeps the window inside the text. The worst case is about `n · m` steps; for short patterns that is fine.

The one-pass count of subsequences spelling `abc`:

{{code: STR-01/subseq.cpp region=count-abc}}

Each of the three variables counts the ways to have built one prefix of `abc` using the letters read so far. The order of the `if` branches matters: the update for `c` uses the old value of `ab`, and the update for `b` uses the old value of `a`. Because each letter is only one of the three, there is no clash within a step. The counts can be large, so they are `long long`.

For a short string, the set of distinct substrings is easy to collect:

{{code: STR-01/subseq.cpp region=distinct-substrings}}

All `n(n + 1)/2` substrings are put in a `set`, which drops duplicates, and the answer is the set's size. Each substring costs up to `n` letters to build and compare, so the total is about `n³ log n`. That is fine for `n` up to a couple of hundred, and hopeless beyond a few thousand.

Here are the counts and a table of tests for the string `abcab`:

{{trace: STR-01/subseq.trace.md}}

The first table counts the pieces of `abcab`. By position there are 15 substrings and 32 subsequences (every subset of the five positions). By content there are only 12 **distinct** substrings, because `a`, `b` and `ab` each occur twice. The second table tests four pairs: `ace` is a subsequence of `abcde` but not a substring; `cde` is both; `aec` is neither (the `e` comes before the `c`); `bd` is a subsequence only. The program checked the one-pass `abc` count against a list of all subsequences on 400 random strings. The last table shows the gap between `n(n + 1)/2` and `2ⁿ`: for `n = 30`, 465 against 1,073,741,824.

### Example 1 · Is `t` a subsequence of `s`?

Is `ace` a subsequence of `abcde`? Walk through `abcde` with `k = 0` (waiting for `a`):

- `a` matches `t[0]`. Now `k = 1` (waiting for `c`).
- `b` does not match `c`. Stay.
- `c` matches. `k = 2` (waiting for `e`).
- `d` does not match. Stay.
- `e` matches. `k = 3`, the end of `t`. Answer: yes.

Is `aec` a subsequence of `abcde`? `a` matches, then we wait for `e`. We pass `b`, `c`, `d`, and `e` matches. Now we wait for `c`, but the string has ended. `k = 2 < 3`: no.

Why is greedy matching correct? Suppose some selection of positions spells `t`. Replace the first chosen position by the earliest position where `t[0]` occurs; this is no later than the old choice. Do the same for the second letter, taking the earliest occurrence after the new first position, and so on. Each step keeps all choices valid, and the greedy walk makes exactly these choices. So if any match exists, the greedy walk finds one.

### Example 2 · Overlapping occurrences

How many times does `aa` occur in `aaaa`? Starts 0, 1 and 2 all match, so the answer is 3, not 2. A tempting but wrong approach is to find one occurrence and **skip past it**, which counts only non-overlapping copies and gives 2. If the statement says "non-overlapping", then skipping is right. Read which one is asked.

For `abcab` and the pattern `ab`: positions 0 and 3 match, so 2.

The loop compares at most `n − m + 1` starts, each in up to `m` letters. For `n = 10⁵` and a pattern of length 1,000 that is about 10⁸ steps in the worst case, which is on the border. Faster methods exist (hashing, the prefix function), and they are covered in later string topics. For short patterns, the plain loop is the right tool.

`std::string::find` also finds one occurrence at a time: call it repeatedly with `pos + 1` to find overlapping ones ([[LNG-11.06]]).

### Example 3 · Counting subsequences without listing them

Count the subsequences of `aabbcc` that spell `abc`. The letters can be chosen as: one of the two `a`s, one of the two `b`s, one of the two `c`s, giving `2 · 2 · 2 = 8`. Check with the one-pass method:

| letter read | `a` | `ab` | `abc` |
|:---:|---:|---:|---:|
| a | 1 | 0 | 0 |
| a | 2 | 0 | 0 |
| b | 2 | 2 | 0 |
| b | 2 | 4 | 0 |
| c | 2 | 4 | 4 |
| c | 2 | 4 | 8 |

The final column is 8. Each `b` can use either earlier `a`, so `ab` grows by 2 per `b`; each `c` can use any `ab` so far, adding 4 per `c`.

This is the first taste of **dynamic programming**: a table of "how many ways to build each prefix". It is much cheaper than listing the `2ⁿ` subsequences, and it is correct because the choices for the later letters only depend on how many ways the earlier prefix was built, not on which positions were used.

A related fact for the beginner: the number of distinct *substrings* needs different tools (a suffix array or automaton) once `n` is large, and the number of distinct *subsequences* needs a DP with a correction for repeated letters. Both come later. Here we stay with the one-pass counts.

> [!why]
> **Why a one-pass count beats listing.** The number of subsequences that spell `abc` is a sum over triples of positions `(i, j, k)` with `i < j < k` and the right letters. That is a lot of triples, but they share structure: the choices for `k` do not depend on which `i` was used, only on how many `(i, j)` pairs exist before `k`. Grouping by the last letter turns a triple loop into a single scan with three counters. Whenever a count has this "extend what you already have" shape, a running table replaces enumeration.

### What it costs

| Task | Time | Memory |
|---|---|---|
| subsequence test | `n` | none |
| count overlapping occurrences (simple loop) | `n · m` worst case | none |
| one-pass count of a fixed 3-letter subsequence | `n` | three counters |
| distinct substrings by a set (short strings) | `n³ log n` | `n²` strings |
| listing all subsequences | `2ⁿ · n` | too much for `n > 25` |

Counts of subsequences grow fast. For a string of length `n`, the number of subsequences spelling a short fixed word can reach about `(n/3)³`, so for `n = 2 · 10⁵` it is around `3 · 10¹⁴`, which needs `long long`. If the statement asks for the answer **modulo** a prime such as `10⁹ + 7`, take the remainder at every addition ([[LNG-04.03]]).

### Where the picture breaks

- **A ribbon can be cut anywhere.** In a string there are only `n + 1` cut positions, and the "tweezers" can pick only existing letters.
- **Picking beads suggests an unlimited number of picks.** Subsequences that look different (different positions) may spell the same text. Whether they count as one or many depends on the statement: "by position" counts both, "distinct" counts once.
- **The picture suggests substrings are rare.** For long strings, `n(n + 1)/2` is already huge: 5 · 10⁹ for `n = 10⁵`. Even substrings cannot be listed.
- **A cut is free in life.** In a program, extracting a substring costs its length, which is why many substring loops are `n²` or `n³` without care ([[LNG-11.06]]).
- **Greedy matching works for one pattern.** If you need the longest subsequence common to two strings, greedy is no longer enough, and you need dynamic programming.

### Common mistakes

> [!watch]
> **Using "substring" and "subsequence" as if they were the same.** Symptom: a solution that checks adjacent letters for a problem that allows gaps, or the reverse. Cause: a misread statement. Fix: underline the word, and test `aec` against `abcde`.

> [!watch]
> **Skipping past an occurrence when overlaps count.** Symptom: `aa` in `aaaa` gives 2. Cause: the loop jumps by `m` after a match. Fix: advance the start by 1.

> [!watch]
> **Looping the start one too far.** Symptom: an out-of-range read or a false match. Cause: `start <= n` instead of `start + m <= n`. Fix: stop when the pattern no longer fits.

> [!watch]
> **Updating the counters in the wrong order.** Symptom: wrong counts when the target letters repeat. Cause: for a target like `aa`, updating `a` before reading it counts a letter with itself. Fix: update the longer prefixes first (`abc`, then `ab`, then `a`) when letters can repeat in the target.

> [!watch]
> **Storing subsequence counts in** `int`. Symptom: a negative or wrong answer on long strings. Cause: the count exceeds 2 · 10⁹. Fix: `long long`, or take the remainder if the statement asks.

> [!watch]
> **Listing all subsequences for** `n` **above 25.** Symptom: time limit exceeded or out of memory. Cause: `2ⁿ` growth. Fix: look for a one-pass count, as in Example 3.

> [!watch] **Counting equal substrings twice.** Symptom: for `aaa` you answer 6 where 3 was expected. Cause: there are 6 **positions**, but only 3 **different** texts: `a`, `aa`, `aaa`. Fix: read whether the task means positions or different texts. For the second, collect them in a set (small `n`), or use a suffix structure.


### Check yourself

1. **Q1:** How many substrings (by position) does a string of length 6 have? How many subsequences?

<details class="answer">
<summary>Show answer</summary>

Substrings: `6 · 7 / 2 = 21`. Subsequences: `2⁶ = 64` (counting the empty one).

</details>

2. **Q2:** Is `bd` a substring of `abcde`? Is it a subsequence?

<details class="answer">
<summary>Show answer</summary>

Not a substring, because `b` and `d` are not next to each other. Yes, a subsequence: `b` comes before `d`.

</details>

3. **Q3:** How many times does `aba` occur in `ababa`, counting overlaps?

<details class="answer">
<summary>Show answer</summary>

There are two matches, beginning at zero-based positions 0 and 2. Both use the middle `a` at position 2. After finding the first match, advance the candidate start by one character. Skipping the full match length would miss the second occurrence.

</details>

4. **Q4:** Run the one-pass count of `abc` on `abcc`. What is the result?

<details class="answer">
<summary>Show answer</summary>

After `a`: a=1. After `b`: ab=1. After the first `c`: abc=1. After the second `c`: abc = 1 + 1 = 2. The answer is 2.

</details>

5. **Q5:** Why does the greedy subsequence test never miss a match?

<details class="answer">
<summary>Show answer</summary>

If a match exists, replacing each chosen position by the earliest valid one keeps the match valid, since earlier positions leave at least as much of the string for the remaining letters. The greedy walk picks exactly these earliest positions.

</details>

6. **Q6:** How often does `ab` occur in `aabb` as a substring, and how often as a subsequence?

<details class="answer">
<summary>Answer</summary>

Once as a substring, in the middle. Four times as a subsequence, because each of the two `a`s can be paired with each of the two `b`s.

</details>

### Variants and extensions

- **Longest common subsequence.** The longest subsequence shared by two strings. It needs a table over both strings, and it is a standard dynamic programming problem.
- **Subsequence automaton.** Precompute, for each position and letter, where the next occurrence is. Then each subsequence test costs only `|t|`.
- **Counting distinct subsequences.** A DP with a correction so that a repeated letter does not count the same text twice.
- **Counting occurrences of a pattern as a subsequence.** A DP over the pattern's prefixes, like the `abc` count but for any pattern.
- **Longest repeated substring, longest common substring.** Suffix structures solve these for large inputs.
- **Using** `find`. `text.find(pattern, pos)` returns the next occurrence at or after `pos`, or `npos`.

### What to practise next

- **Drill 1:** by hand, list all 12 distinct substrings of `abcab` and mark which ones occur twice.
- **Drill 2:** change `countAbc` into a function that counts subsequences spelling `ab` and test it against a brute force on 500 random strings ([[CON-03.07]]).
- **Drill 3:** write `isSubsequence` and time it on a text of a million letters and a pattern of ten letters. Then write the same test with all start positions compared as substrings and see the difference.

### Quick recap

- A **substring** is a contiguous block, `n(n + 1)/2` of them by position. A **subsequence** keeps order but may skip letters, up to `2ⁿ`.
- Every substring is a subsequence, but not the other way round.
- Test a subsequence with one pass and a pointer into `t`: match each letter as early as possible.
- Overlapping occurrences count unless the statement says otherwise. Advance the start by one.
- Count subsequences of a fixed shape with running counters, updated in the right order. Use `long long`.
- Never list all subsequences when `n` is more than about 25.
