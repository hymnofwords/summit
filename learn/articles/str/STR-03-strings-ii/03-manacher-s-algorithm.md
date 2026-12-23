---
id: STR-03.03
title: "Manacher's algorithm"
level: L5
hard: false
prereqs: [STR-03.02, STR-02]
cues: ["longest palindromic substring", "count palindromic substrings", "palindrome at every centre", "Manacher"]
---

> [!story]
> A museum digitises a scroll of 200,000 letters and wants the longest stretch that reads the same both ways. The natural plan tries every middle point and grows outwards. On ordinary text it is quick. On a scroll of 200,000 copies of `a`, each middle grows almost to an edge, about 10¹⁰ comparisons in total.

A **palindrome** reads the same forwards and backwards, such as `abba` or `racecar`. Its middle point is its **centre**. In `racecar` the centre is a letter. In `abba` it is the gap between the two letters. The **radius** of a centre is how far the palindrome reaches each way.

### The picture

> [!picture] Notes on a mirrored copy
> In STR-02 you copied margin notes from the opening pages onto a photocopy. Now imagine a page that shows its own mirror image: the right half is a reflection of the left half. Every note you made on the left side can be reflected onto the right, as far as the mirror reaches. Beyond the edge of the mirror you must read for yourself.
>
> | With the mirrored page | In the method |
> |---|---|
> | the reflected region | the longest palindrome reaching furthest right |
> | the middle of the mirror | its centre |
> | your note on the matching spot | the radius already found at the mirrored centre |
> | the edge of the mirror | the right end r of that palindrome |
> | reading new letters | comparing outwards one by one |

### Where the picture breaks

A mirror image reverses the letters' shapes. Here the letters do not flip, only their order. And the mirror is not placed in advance. It is discovered, and replaced whenever a palindrome reaches further.

### Odd and even in one pass

Odd and even palindromes look like two cases. A small change merges them. Write a separator between every two letters, and at both ends:

`abaaba` becomes `#a#b#a#a#b#a#`

Every palindrome of the old word, odd or even, is now centred **on a symbol** of the new one. An even palindrome is centred on a `#`. The new string has length 2n + 1. A neat bonus: the radius in the new string equals the **length** of the palindrome in the old one.

The separator does not have to be a new letter. Positions that are compared are the same distance from the centre, so both are separators or both are letters. They are never mixed.

### The idea in plain words

Scan the centres from left to right. Remember the palindrome that reaches furthest right. A centre inside it has a twin on the other side, and the twin's radius is already known. Start from that radius, cut off at the edge, then keep comparing.

### A tiny example by hand

Take `abaaba`.

{{trace: STR-03/03.trace.md}}

Read centre 9, the `b` near the right. The palindrome reaching furthest right covers the whole string. Its twin is centre 3, which had radius 3. The room up to the edge is also 3, so centre 9 starts at 3 and cannot grow. Centre 9 got its answer without any new comparison succeeding.

![The thirteen symbols of #a#b#a#a#b#a# with centre 3 and its mirror at centre 9 marked, inside a window covering the whole string.](img/03.svg)

> [!pause] Centre 6 is the middle of the whole word. What is its radius?
> <details class="answer">
> <summary>Count the letters of the word</summary>
>
> 6, the whole word `abaaba` is a palindrome. The radius equals the length in the original string.
>
> </details>

### The precise version

Let t be the string with separators, of length m = 2n + 1. `p[i]` is the largest k with `t[i−j] = t[i+j]` for all j ≤ k, staying inside t. Keep the window `[l, r]` of the palindrome with the largest r.

For each i from 0 to m − 1:

1. If i ≤ r, set the start `p[i] = min(r − i, p[l + r − i])`. The point `l + r − i` is the mirror of i.
2. While the next pair of symbols outside the radius match, add one to `p[i]`.
3. If `i + p[i] > r`, set the window to `[i − p[i], i + p[i]]`.

The window is inclusive here, unlike the half-open box of STR-02.04.

### Why it works

**Claim.** After step 2, `p[i]` is the true radius.

**Idea.** A palindrome is its own reflection, so the two halves agree around every point and its mirror.

1. **The window fact.** `t[l..r]` reads the same both ways. So the symbol at `l + j` equals the symbol at `r − j`.
2. **Twin radius smaller than the room.** The mirror centre i' has radius `p[i'] < r − i`. The palindrome around i' lies well inside the window, so it reflects to i. The next pair around i' differs, and that pair is also inside the window, so the pair around i differs too. The value is exactly `p[i']`, and the loop stops at once.
3. **Twin reaches the edge or further.** Up to `r − i` symbols reflect. Beyond r nothing is known, so the loop compares.
4. **Outside the window.** The start is 0 and the loop computes the radius directly.

In every case the start is a true lower bound, and the loop raises it to the maximum.

### What it costs

Count the successful comparisons in the loop. In case 2 there are none. In the others the loop starts at the edge r or beyond. So each success pushes r one step right. r only grows and ends at most at m − 1. So there are at most m successes, plus at most one failure per centre. Time is O(n), memory is one array of 2n + 1 integers.

Without the window, every centre grows from 0. On 1,000 copies of `a` the normal program makes 1,999 successful extensions. The version that never moves the window makes a million, the quadratic case.

### C++20 code

{{code: STR-03/str3.hpp region=manacher}}

The teaching program prints the radius array of `abaaba`, the number of palindromic substrings and the longest length.

{{code: STR-03/teach03.cpp}}

It prints `0 1 0 3 0 1 6 1 0 3 0 1 0`, then `11 6`. The last line, `10`, says that `aa` is a palindrome and `baa` is not.

### Reading answers from the array

- **Longest palindrome.** It has length `max p`. If the best centre is i, it starts at index `(i − p[i]) / 2` of the original string.
- **Counting palindromic substrings.** A centre with radius k has palindromes of lengths k, k − 2, k − 4 and so on. There are `(k + 1) / 2` of them, using integer division. Add this over all centres.
- **Is** `s[l..r)` **a palindrome?** Its centre in t is at `l + r`, and it needs radius `r − l`. So the test is `p[l + r] ≥ r − l`. One look-up, after one O(n) pass.

The last one deserves a second look. In t, letter j sits at position 2j + 1. The piece from l to r − 1 covers positions 2l + 1 to 2r − 1. Their middle is l + r. Adding the two outer separators gives a radius of r − l.

### A bigger example

#### Example problem E1 · Finish the chant

You may only add letters at the **end** of a word so that it becomes a palindrome. What is the fewest you must add?

**Read it.** A palindrome that begins with s must end with the reverse of some prefix of s. If `s[l..n)` is already a palindrome, we only need to add `s[0..l)` reversed. That is l letters.

**The tool.** We want the longest palindromic ending, so the smallest l with `is_palindrome(l, n)`.

{{code: STR-03/03.cpp}}

For `abacaba`, l = 0 and nothing is added. For `aab`, the endings are `aab`, `ab` and `b`. Only `b` is a palindrome, at l = 2, so two letters are needed: `aabaa`.

**Why the answer is optimal.** Adding fewer than l letters would need a longer palindromic ending than the longest one. That does not exist.

**Another way.** The same length is the longest border of `reverse(s) + '#' + s`, via the prefix function of STR-02. Manacher is the direct route when you already have the array.

#### Palindromes that start or end at a given place

The array is organised by centre, but many problems ask about ends. A centre with radius k covers palindromes of lengths k, k − 2 and so on. So one centre serves many left ends at once.

To find the longest palindrome **starting** at each position, note this. The palindrome of length len starting at i has its centre at `2i + len` in the new string. So you want the largest centre whose longest palindrome still reaches back to position 2i. As i moves left, that centre can only move left. One pointer covers all positions in linear time. Task 03 of this article asks you to write it.

To find the longest palindrome **ending** at each position, reverse the string, solve the starting question and reverse the answers.

### When Manacher is not the tool

The array describes a string that does not change. For letters that change, or for questions such as "is it a palindrome after one edit?", you need hashing, the next lesson. Palindromic substrings counted as **distinct words** need a palindromic tree, which belongs to STR-05.

### Mistakes and misconceptions

> [!watch] Copying the twin radius without the edge
> On `abacab` the twin of the last centre has radius 3, but only 1 symbol remains before the edge. Skipping `min(r − i, ...)` reports 3 at position 11. The right value is 1.

> [!watch] Mirroring with i − l
> The mirror of i is `l + r − i`, not `i − l`. On `baaabaa` the wrong index puts 4 at position 10, where the right value is 0.

> [!watch] Never moving the window
> Answers stay right, but the running time is quadratic. On 1,000 copies of `a` the extensions jump from 1,999 to 1,000,000.

> [!watch] Looking only at letters as centres
> In `abba` the longest palindrome has 4 letters, and its centre lies **between** the two b's. A search with letter centres alone finds length 1. The separators in `#a#b#b#a#` give every gap a place of its own.

> [!watch] Counting with p/2
> In `aba` there are 4 palindromic substrings. Summing `p/2` gives 1. The formula is `(p + 1) / 2`.

> [!watch] The wrong index in the palindrome test
> For `s[l..r)` use `l + r`, not `l + r − 1`. On `ab`, the piece `a` is a palindrome. The shifted index reads position 0, finds radius 0 and answers no.

> [!watch] Counting in 32 bits
> A string of 100,000 copies of `a` has 5,000,050,000 palindromic substrings. An `int` holds 705,082,704 instead.

### Check yourself

**1. What are the radius values of** `aaa` **in the separator string?**

<details class="answer">
<summary>Seven positions</summary>

0 1 2 3 2 1 0, for the seven symbols of `#a#a#a#`.

</details>

**2. How many palindromic substrings does** `aaa` **have?**

<details class="answer">
<summary>Use the formula on your answer</summary>

6: three of length 1, two of length 2 and one of length 3.

</details>

**3. Why do the separators never need to differ from the letters?**

<details class="answer">
<summary>Think about parity</summary>

The two symbols compared around a centre are both at even or both at odd positions.

</details>

**4. How does the running time depend on the alphabet?**

<details class="answer">
<summary>Look at the comparisons</summary>

Not at all. The method only asks whether two symbols are equal.

</details>

**5. Where does the longest palindrome start, if p[9] = 5 is the maximum?**

<details class="answer">
<summary>Turn the position back</summary>

At `(9 − 5) / 2 = 2`, and it has the length 5.

</details>

**6. A string is read one letter at a time. Can this scan answer as letters arrive?**

<details class="answer">
<summary>Ask what a new letter can change</summary>

Not directly. A radius that touched the end can grow when letters arrive, so the final array needs the whole string.

</details>

### Change one thing

Change the word to `abaabb`. The centre of `abaaba` in the middle of the old word no longer spans the whole string. Work out which centres still copy a twin, then run the teaching program with the new word.
