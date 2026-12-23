---
id: STR-02.04
title: "Z-function"
level: L4
hard: false
prereqs: [STR-02.03]
cues: ["Z-function", "Z-algorithm", "match with the beginning of the string", "prefix at every position"]
---

> [!story]
> A company stamps every report with the same header. Some pages were pasted into the middle of other pages. For each position in one long file, you want to know how many characters from there on agree with the start of the file.

Checking each position by walking forward works on ordinary text. On a file of 200,000 copies of `a`, position 1 walks 199,999 characters, position 2 walks 199,998, and the total is about 2 · 10¹⁰.

### The picture

> [!picture] Margin notes on a photocopied passage
> You have carefully annotated the opening pages of a manual. Later you notice that lines 40 to 60 are a photocopy of lines 1 to 21. You do not annotate them again. You copy your old notes across, as far as the copy goes. Past the bottom edge of the copy you know nothing and must read for yourself.
>
> | With the manual | In the method |
> |---|---|
> | the opening pages | the beginning of the string |
> | a photocopied stretch later on | the box from l to r |
> | your old note on line 3 | the value already computed at i − l |
> | the bottom edge of the copy | the position r |
> | reading new lines yourself | comparing characters one by one |

### What else the list tells you

For `abacaba` the values are 0, 0, 1, 0, 3, 0, 1.

**The period.** Find the smallest k with k + z[k] = n. Here 4 + 3 = 7, so the smallest period is 4. ✓

**How often does each beginning occur?** A beginning of length L occurs at every position with z ≥ L, and once more at the start. For L = 1: positions 2, 4 and 6, plus the start, so 4 times. For L = 3: position 4 and the start, so twice. Count how often each value occurs and add from the top down. One pass answers it for all lengths.

### Where the picture breaks

A photocopy is made on purpose and stays fixed. Our box is discovered as we go, and we always keep the one that reaches furthest to the right.

### The idea in plain words

For every position, the **Z value** is the number of characters starting there that match the start of the whole string. While scanning, remember the matched stretch that reaches furthest right. Inside it, the text is a copy of the beginning, so an earlier answer can be reused. Only characters beyond that stretch need to be compared.

### A tiny example by hand

Take `aabxaabxcaab`. The box is written `[l, r)`: it includes position l and stops before r.

{{trace: STR-02/04.trace.md}}

At i = 4 there is no box to use, so we compare. Four letters match, `aabx`, and the fifth, `c` against `a`, does not. The box becomes [4, 8).

At i = 5 we are inside the box. Position 5 is a copy of position 1, because 5 − 4 = 1. The answer at position 1 was 1. That is less than the room left in the box, so it can be taken as it stands, and one more comparison confirms it cannot grow.

At i = 9 the box is behind us. We compare from scratch and find 3. The box becomes [9, 12), which reaches the end of the string.

![The string with the box from 4 to 8 highlighted and an arrow from position 5 back to position 1.](img/04.svg)

> [!pause] At i = 10, predict how many characters are copied for free.
> <details class="answer">
> <summary>Answer</summary>
>
> One. Position 10 is inside [9, 12) and copies position 10 − 9 = 1, whose value is 1. The room left is 2, so the whole value 1 is copied.
>
> </details>

### The precise version

Let s have length n. Define `z[i]` as the largest length L with `s[0..L−1] = s[i..i+L−1]`. By convention `z[0] = n`. Some books leave it undefined or set it to 0, so check before borrowing code.

Keep a box `[l, r)` with l ≥ 1, the stretch with the largest right end among those found so far. For each i from 1:

1. If i < r, set `z[i] = min(r − i, z[i − l])`. Otherwise start at 0.
2. While `i + z[i] < n` and `s[z[i]] = s[i + z[i]]`, add one to `z[i]`.
3. If `i + z[i] > r`, set `l = i` and `r = i + z[i]`.

When nothing matches and i is at or past r, step 3 makes an empty box such as [3, 3). It does no harm, since the next i is not inside it.

### Why it works

**Claim.** After step 2, `z[i]` is correct.

**Idea.** The box says that a later stretch equals the beginning, so the answer at the matching early position transfers, up to the edge of the box.

1. **The box fact.** `s[l..r−1]` equals `s[0..r−l−1]`. That is what the box means.
2. **The twin.** For i inside the box, the characters from i to r − 1 equal the characters from i − l to r − l − 1.
3. **Twin shorter than the room.** Say the twin matches the beginning for `z[i−l] < r − i` characters. The next character of the twin differs from the beginning. That character lies inside the box, so its copy at position i differs in the same way. The value is exactly `z[i−l]`, and the `while` loop fails at once.
4. **Twin reaches the edge.** If `z[i−l] ≥ r − i`, we know only that r − i characters match. The text past r has not been examined. The `while` loop finds out.
5. **Outside the box.** Nothing is assumed, and the loop computes the value directly.

In every case the starting value is a true lower bound, and the loop raises it to the true maximum. In the trace, row 5 is case 3.

### What it costs

Count the successful comparisons in the `while` loop. In case 3 there are none. In the other cases the loop starts at or beyond r. Each success therefore moves r one step to the right. Since r never moves left and ends at most at n, there are at most n successes in total. Each position also has at most one failed comparison. The whole method is O(n) time.

Memory is one array of n numbers.

### C++20 code

The teaching program computes the list for `aabxaabxcaabxaab`.

{{code: STR-02/teach04.cpp}}

`inside` is the room left in the box and `mirror` is the twin's value. The program takes the smaller one. The `while` line reads only characters that were not yet known. The output begins 16 1 0 0 4 and contains a 7 at index 9.

The compact version handles the empty string too.

{{code: STR-02/strings.hpp region=z}}

### Finding a pattern

Glue the pattern, a separator and the text: `p + '#' + t`. Compute the Z-function. Every position in the text part whose value is at least m is the start of an occurrence. The separator stops any value from passing m, so "at least" means "exactly". The cost is O(n + m).

The test with `main.cpp` in this topic runs this search, KMP, hashing and the automaton on 4,000 random inputs and checks all four against a direct comparison.

### A bigger example

#### Example problem E1 · Torn copies

A file starts with a header of 3 characters, `log`. The file is `logXlogYlo`. Report every place where the header appears again, whether whole or cut off by the end of the file.

**Read it.** A whole copy at position i means at least 3 characters match the start. A torn copy means the match runs to the very end of the file and is shorter than 3.

**The tool.** Both questions are about the match with the beginning, so compute `z` for the file.

**Values.** Position 4 has `z = 3`, a whole copy. Position 8 has `z = 2`, and 8 + 2 = 10 is the length of the file, so this is a torn copy. Positions inside a word, such as 1, give 0.

**The rule.** Report i as whole when `z[i] ≥ h`, and as torn when `i + z[i] = n` with `0 < z[i] < h`, where h is the header length.

**A trap.** A header that overlaps itself, such as `aaa`, would report overlapping copies. Decide what the statement wants before writing the loop.

**Cost.** O(n) for any header length, because h never enters the loop.

### Z or prefix function?

They carry the same information, arranged differently. `pi[i]` looks backwards: the longest beginning that ends at i. `z[i]` looks forwards: the longest beginning that starts at i. Use `z` when the question is "what starts here?". Use `pi` when the text arrives one letter at a time, because `z` of an earlier position can grow when letters are appended.

**Counting new pieces.** Suppose you add a letter c to a string. Which new substrings appear? Every new one ends at c. Reverse the string, so they all begin at the front. A substring of the front of length L is old if it also appears later, which means some `z` value is at least L. So the number of new ones is the length minus the largest `z` value. Repeating for every letter counts all distinct substrings in O(n²).

### Mistakes and misconceptions

> [!watch] Forgetting the minimum
> Copying `z[i−l]` without capping it by `r − i` claims matches past the box. On `aaa` it writes 2 at index 2, although only one letter is left.

> [!watch] Reading the twin at the wrong place
> Position `i` in the box is a copy of position `i − l` at the start. If you write `z[r − i]` instead, `ababa` gives 3, 2, 1 for the last three places. The right values are 3, 0, 1: place 3 begins with `b`. Count from the **left** end of the box, and test with this word.

> [!watch] Computing z[0] with the loop
> Starting at i = 0 makes the box the whole string, and later values copy from themselves. Start at i = 1.

> [!watch] No separator
> The pattern is `aa` and the text `aaa`. Without `#`, the joined string is `aaaaa`, and the value at the first text position is 3, not 2. The test `z == m` misses this match. With `#`, no value can be larger than the pattern. Choose a sign that occurs in neither string.

> [!watch] Inclusive box code mixed with half-open code
> In GCP, `r` is the last place **inside** the box, and the cap is `r − i + 1`. Here `r` is the first place outside, and the cap is `r − i`. If you mix the two, `aaa` gives 0, 2, 2 instead of 0, 2, 1. Choose one form, and take all lines from it.

> [!watch] Assuming every match is whole
> A value of 2 for a header of length 3 is not an occurrence, unless the question asks for torn copies.

> [!watch] Comparing from zero every time
> The values are right, so all small tests pass. But for `aaa…a` with `n = 10^5`, position `i` compares `n − i` letters again: about `5·10^9` steps in total. The box remembers what is already known. Start with `min(r − i, z[i − l])`, and compare only behind it.

### Check yourself

**1. Compute the Z-function of** `aaaaa`**.**

<details class="answer">
<summary>Answer</summary>

5, 4, 3, 2, 1. Position i matches the start until the string ends.

</details>

**2. In** `abab`**, which positions have value above zero besides 0?**

<details class="answer">
<summary>Answer</summary>

Position 2, with the value 2: `ab` stands there again. Position 3 starts with `b`, so it has 0.

</details>

**3. Why does case 3 never need the** `while` **loop?**

<details class="answer">
<summary>Answer</summary>

The mismatch that ended the twin's value lies inside the box, so it is copied too.

</details>

**4. How do you test whether position i starts a suffix that is also a beginning?**

<details class="answer">
<summary>Answer</summary>

Check `i + z[i] == n`: the match with the beginning then reaches the end of the string.

</details>

**5. The text has length n and pattern length m. How long is the glued string?**

<details class="answer">
<summary>Answer</summary>

`n + m + 1`: the pattern, one separator, and the text.

</details>

**6. Which tool would you pick to report matches while characters are still arriving?**

<details class="answer">
<summary>Answer</summary>

The prefix function, because each text letter only needs the current state.

</details>

### Change one thing

Change the string in the table to `aabxaabxaab`. Now position 4 matches 7 letters, up to the end, and the box becomes [4, 11). Position 8 is inside it. It copies position 4, whose value is 4, but only 3 characters remain in the box. So it starts at 3 and cannot grow.
