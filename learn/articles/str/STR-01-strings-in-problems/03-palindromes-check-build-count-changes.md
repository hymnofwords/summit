---
id: STR-01.03
title: "Palindromes (check, build, count changes)"
level: L2
hard: false
prereqs: [STR-01.02]
cues: ["palindrome", "check palindrome", "two ends", "mirror", "count changes to palindrome", "fewest changes", "make palindrome", "shortest palindrome by appending", "longest palindromic suffix", "ignore punctuation and case", "pairs i and n-1-i", "smallest palindrome", "middle letter", "even and odd length"]
---

### A word that reads the same both ways

A **palindrome** is a string that reads the same from left to right and from right to left. `level`, `abba` and `x` are palindromes, and so is the empty string. `abca` is not.

Three questions about palindromes come up again and again in contests:

1. **Check:** is this string a palindrome?
2. **Count changes:** how many letters must be changed to make it one?
3. **Build:** how do I extend or repair it so that it becomes one, as cheaply as possible?

All three rest on one picture: look at the string from **both ends at once**. The first letter must equal the last. The second must equal the second from last. A string is a palindrome exactly when every such pair matches. Counting the pairs that do not match answers the second question, and the third question uses the same pairs to decide what to add or change.

> [!picture]
> **Everyday picture: a mirror in the middle of the word.** Imagine putting a small mirror in the exact middle of a word. If the word is a palindrome, the left half and its reflection in the mirror spell the right half. For a word with an odd number of letters, the mirror stands on the middle letter, and that letter has no partner: it is its own reflection. To test the word, you only need to compare each letter of the left half with its mirror partner. To repair the word, you fix the pairs that do not match.
>
> | At the mirror | In the program |
> |---|---|
> | the mirror in the middle | the centre of the string |
> | a letter and its reflection | `s[i]` and `s[n - 1 - i]` |
> | the pairs you must compare | the first `n / 2` positions |
> | a pair that does not match | a **mismatch**, one change needed |
> | the middle letter of an odd word | the letter with no partner |
> | adding letters to the end to match the front | appending a reversed prefix |

![The string abcda with five letters. A green bracket joins the first and last letters, a and a, labelled match. A red bracket joins the second and fourth letters, b and d, labelled differ, one change. The middle letter c is marked as having no partner. A note says changes needed equals the number of differing pairs, here 1.](img/ends.svg)

### The idea in plain words

Number the positions of a string of length `n` from 0 to `n − 1`. The partner of position `i` is position `n − 1 − i`. The string is a palindrome when `s[i] == s[n − 1 − i]` for every `i`. Only the first half needs checking, because the pair `(i, n − 1 − i)` and the pair `(n − 1 − i, i)` are the same pair. For an odd length, the middle position is its own partner and is always fine.

**Counting changes.** Each mismatched pair needs at least one change, because the two letters must become equal and a change touches one position. One change is enough: set one letter equal to the other. Changes to different pairs do not interact, since each position belongs to exactly one pair. So the fewest changes is the **number of mismatched pairs**.

**Choosing which letter to keep.** For a mismatched pair you may copy either letter onto the other. If the result must be the **lexicographically smallest** palindrome, copy the smaller letter onto the larger. The choice for one pair does not affect any other pair, so the smallest overall result takes the smaller letter in every mismatched pair. Section [[STR-01.06]] covers dictionary order.

**Building by appending.** To make the shortest palindrome that **starts with** `s` by adding letters at the end, find the longest suffix of `s` that is already a palindrome. The part of `s` in front of that suffix has no mirror yet. Append its reverse. Nothing shorter can work, because any palindrome that starts with `s` must mirror whatever is left of `s` outside its central palindromic part.

### The precise version

The check walks two indexes inwards:

{{code: STR-01/palin.cpp region=is-palindrome}}

`i` starts at the front and `j` at the back. The loop continues while `i < j`. When `i` and `j` meet or cross, every pair was compared. For an odd length they meet on the middle letter, and for an even length they cross; in both cases the loop ends. The empty string and a single letter pass without a single comparison, which is the right answer.

Counting changes is the same loop with a counter:

{{code: STR-01/palin.cpp region=changes}}

Every mismatched pair adds one. The middle letter of an odd string is never compared with itself, because `i < j` stops before they are equal.

To build the shortest palindrome by appending, look for the first position `start` such that the suffix from there is a palindrome:

{{code: STR-01/palin.cpp region=shortest-by-appending}}

The loop tries suffixes from the longest (`start = 0`, the whole string) to the shortest (a single letter, which is always a palindrome). The first palindromic suffix found is the longest one. The prefix in front of it is reversed and appended. For `aab`, the longest palindromic suffix is `b` (start 2), the prefix `aa` reversed is `aa`, and the result is `aabaa`.

Many statements say to ignore spaces, punctuation and case. Then the two indexes must **skip** characters that do not count:

{{code: STR-01/palin.cpp region=letters-only}}

Each index moves past non-letters by itself. When both point at letters, the letters are compared after folding the case. The test `isalpha` is for letters only; digits would need `isalnum` ([[LNG-11.04]]).

The trace shows the three helpers on seven strings:

{{trace: STR-01/palin.trace.md}}

Look at a few rows. `level` and `abcba` are palindromes and need 0 changes. `abca` is not a palindrome: one pair, `(b, c)`, differs, so 1 change, and appending the reverse of the part before the palindromic suffix `a` gives `abcacba`. `abcd` has two mismatched pairs, so 2 changes, and its longest palindromic suffix is only `d`, giving `abcdcba`. `racecars` looks promising but needs 4 changes, since `r/s`, `a/r`, `c/a` and `e/c` all differ. The last line says the changes matched a search over all flips, and that no shorter palindrome starting with `s` exists, on 400 random strings.

### Example 1 · Checking a palindrome

Take `abcba`. The pairs are `(a, a)` at positions 0 and 4, and `(b, b)` at positions 1 and 3. The middle letter `c` is alone. Both pairs match, so the string is a palindrome.

Take `abca`. The pair `(a, a)` matches. The pair `(b, c)` at positions 1 and 2 does not. The string is not a palindrome.

Take the phrase `A man, a plan, a canal: Panama`. Ignoring case and non-letters, it reads `amanaplanacanalpanama`, which is a palindrome. The letters-only version finds this by skipping spaces, commas and the colon from both ends.

Two shortcuts you might be tempted to use, and why they fail:

- *Compare the first half with the second half directly.* The second half must be **reversed** first. `abab` has equal halves `ab` and `ab`, but it is not a palindrome.
- *Compare the letter counts.* Counts ignore order. `aab` and `aba` have the same counts, and only one is a palindrome ([[STR-01.02]]).

Using `std::reverse` is also correct: copy the string, reverse the copy, compare with the original. It costs `n` extra memory and does the work twice. The two-index loop is the version to know ([[LNG-11.08]]).

### Example 2 · The fewest changes, and the smallest result

For `abcd`, the pairs are `(a, d)` and `(b, c)`. Both differ, so two changes are needed. The result `abba` changes `c` into `b` and `d` into `a`: that is two changes, and it uses the smaller letter in each pair, so it is the smallest palindrome reachable in two changes. The smaller letter wins in each pair, and different pairs are independent.

For `abcda`, the pair `(a, a)` matches, `(b, d)` differs, and `c` is the middle. One change is needed. The smaller letter is `b`, so the result is `abcba`.

For `dcba` the pairs are `(d, a)` and `(c, b)`. Taking the smaller letter in each gives `abba`, with 2 changes.

The middle letter of an odd string is not touched. Changing it would cost a change and fix nothing.

Why does one change per pair suffice and no fewer? Each change alters a single letter, which belongs to one pair. A mismatched pair needs at least one of its two letters altered, and altering one letter to match the other fixes the pair completely. So the minimum equals the number of mismatched pairs. A brute-force search over every set of changes in the program found the same minimum.

### Example 3 · Building a palindrome by appending

Given `aab`, find the shortest palindrome that starts with `aab` and is made by adding letters only at the end.

The suffixes are `aab`, `ab`, `b`. The first that is a palindrome is `b`. The part in front of it is `aa`. Its reverse is `aa`. Append it: `aab` + `aa` = `aabaa`. Check: `aabaa` reads the same both ways and starts with `aab`.

Given `abcd`, the only palindromic suffix is `d`. The prefix `abc` reversed is `cba`, so the result is `abcdcba`, seven letters.

Given `level`, the whole string is a palindrome, so nothing is added.

Why can nothing shorter work? Suppose a palindrome `P` starts with `s` and has length `n + k`. The last `k` letters of `P` mirror the first `k` letters of `P`, which are the first `k` letters of `s`. The middle part of `P`, from position `k` to position `n − 1`, is a palindrome by itself and is a suffix of `s`. So `s` has a palindromic suffix of length `n − k`. The longest such suffix gives the smallest `k`, which is what the loop finds.

The loop tries up to `n` suffixes and checks each in up to `n` steps, so it is about `n²` for the worst case. That is fine for `n` up to a few thousand. For larger `n`, faster string tools are needed, and they appear later in the course.

> [!why]
> **Why the pairs can be treated one by one.** A palindrome is a list of conditions, one per pair: `s[i] = s[n − 1 − i]`. Each position takes part in exactly one such condition. So the conditions do not share any positions, and fixing one cannot break another. That independence is what makes the count of changes a plain sum and lets us choose the smaller letter pair by pair. When conditions do share positions, as in many other problems, the counting is harder.

### What it costs

| Task | Time | Memory |
|---|---|---|
| check a palindrome | `n / 2` comparisons | none |
| count changes | `n / 2` | none |
| smallest palindrome with that many changes | `n` | one string |
| shortest palindrome by appending, simple loop | up to `n²` | a few strings |
| phrase check with skipping | `n` | none |

The `n²` loop for appending copies a suffix at each step. For `n = 3000` that is under ten million steps. If `n` is 200,000, the simple loop is too slow, and you would use the prefix function or hashing, which come later.

Numbers fit in `int`: the answer for changes is at most `n / 2`.

### Where the picture breaks

- **A word has a real middle you can see.** The program finds the middle by arithmetic, and the two cases (odd and even length) behave differently at the centre.
- **A mirror shows everything at once.** The loop compares one pair at a time. A reflection also shows letter shapes, but a program sees only equal or not equal.
- **A changed letter in real life may break a word.** In a contest, any letter may be put anywhere, so a change is free to pick the letter that helps.
- **The picture suggests the middle can be ignored.** For *building* by appending, the middle matters a lot: the longest palindromic suffix may start anywhere.
- **Palindromes in a larger text.** A string may contain many palindromic substrings. The mirror shows one centre; finding all of them needs a loop over centres, which is a different task.

### Common mistakes

> [!watch]
> **Comparing the whole string with its reverse by looping to** `n`. Symptom: correct but twice the work, and sometimes an out-of-range index. Cause: the loop runs past the middle. Fix: stop when `i >= j`.

> [!watch]
> **Looping** `i < n / 2` **with the wrong partner.** Symptom: a failure on tests with one letter or odd length. Cause: the partner index is written as `n - i` instead of `n - 1 - i`. Fix: write `j = n - 1 - i`, and test a length-1 string.

> [!watch] Counting each pair twice
> For `ab` the loop finds a difference at `i = 0` and again at `i = 1`: 2 changes, although one is enough. The answer is always twice the right one. Let `i` run only while `i < n − 1 − i`.

> [!watch]
> **Odd-length strings.** A middle character matches itself, so it contributes zero changes. In `abcde`, the pairs `a/e` and `b/d` need one change each. Leave `c` alone. Loop while `i < n / 2` to visit each distinct pair exactly once.

> [!watch]
> **Choosing the larger letter when the smallest result is asked for.** Symptom: a correct count but a wrong string. Cause: `max` instead of `min` when copying one letter to the other. Fix: copy the smaller letter to both positions.

> [!watch]
> **Forgetting to skip non-letters in a phrase check.** Symptom: `A man, a plan` is reported as not a palindrome. Cause: spaces and commas are compared. Fix: move each index past non-letters first, and fold the case.

> [!watch] **Testing after changing.** Symptom: the number of changes is always 0. Cause: the loop first sets `s[i] = s[j]` and then compares them. Fix: compare first and count, then change. Or work on a copy, and compare it with the original at the end.


### Check yourself

1. **Q1:** Is `racecar` a palindrome? What is the partner of position 1 in a string of length 7?

<details class="answer">
<summary>Show answer</summary>

Yes. The partner of position `i` is `n − 1 − i`, so the partner of position 1 is `7 − 1 − 1 = 5`.

</details>

2. **Q2:** How many changes does `abcdef` need to become a palindrome?

<details class="answer">
<summary>Show answer</summary>

Three pairs: `(a, f)`, `(b, e)`, `(c, d)`. All differ, so 3 changes.

</details>

3. **Q3:** What is the smallest palindrome reachable from `dcba` with the fewest changes?

<details class="answer">
<summary>Show answer</summary>

The pairs are `(d, a)` and `(c, b)`. Take the smaller letter of each: `a` and `b`. The result is `abba`, with 2 changes.

</details>

4. **Q4:** What does the append rule give for `abab`?

<details class="answer">
<summary>Show answer</summary>

The suffixes are `abab`, `bab`, `ab`, `b`. The first palindrome is `bab`, at start 1. The prefix in front of it is `a`, reversed `a`. The result is `ababa`.

</details>

5. **Q5:** Why can the check stop at the middle?

<details class="answer">
<summary>Show answer</summary>

The pair `(i, n − 1 − i)` and the pair `(n − 1 − i, i)` are the same comparison. After the first half, every pair has been compared once, and the middle letter of an odd string is its own partner.

</details>

6. **Q6:** How many palindromes of length 5 can be written with the letters a and b?

<details class="answer">
<summary>Answer</summary>

`2³ = 8`. The first three letters are free, and the last two repeat the first two in reverse.

</details>

### Variants and extensions

- **Palindromic numbers.** Convert the number to a string, then check. Mind negative numbers and trailing zeros.
- **Almost palindrome.** Allow at most one deletion: on the first mismatch, try skipping the left letter or the right letter, and check the rest.
- **Prepending instead of appending.** The same idea with the longest palindromic **prefix**.
- **All palindromic substrings.** Take each centre, then expand outwards while the two sides match. This is a later topic.
- **Palindrome with changes at positions that cost different amounts.** Each pair picks the cheaper change. The pairs are still independent.

### What to practise next

- **Drill 1:** for the string `xabcbay`, write the pairs, the number of changes, and the smallest result.
- **Drill 2:** write the shortest-by-appending function and test it against a brute force that tries all appended strings of length up to 4 on the alphabet `{a, b}` ([[CON-03.07]]).
- **Drill 3:** write the phrase check, then test it on `Was it a car or a cat I saw?`, on an empty string and on a string of only punctuation. State what each answer should be.

### Quick recap

- A palindrome equals its reverse. Compare position `i` with position `n − 1 − i`, for the first half only.
- The fewest changes is the number of mismatched pairs. Pairs do not share positions, so they are independent.
- For the smallest resulting palindrome, copy the smaller letter of each mismatched pair onto both positions.
- To extend by appending, find the longest palindromic suffix and append the reverse of what is in front of it.
- For phrases, move each index past non-letters and fold the case.
- The middle letter of an odd string has no partner and needs no work.
