---
id: STR-02.03
title: "Prefix function and KMP"
level: L4
hard: false
prereqs: [STR-02.02]
cues: ["prefix function", "KMP", "failure function", "find all occurrences", "longest proper prefix that is also a suffix"]
---

> [!story]
> You search a long recording of letters for the word `aaaab`. The simple method tries every start and compares until something differs. In a text of all `a`, every start matches four letters and then fails on the fifth. Then the method moves one step and reads three of those same letters again.

With a text of 100,000 letters and a pattern of 50,000, the simple method makes 2,500,050,000 comparisons. The method in this lesson makes 150,001. Both numbers were counted by running the two programs, and [[STR-02.07]] shows the table.

The waste is that the simple method forgets. When it fails after matching four letters, it knows what those four letters are. They are the first four letters of the pattern.

### The picture

> [!picture] Sliding a stencil without starting over
> You lay a cut-out stencil of the word over a line of text. Some letters show through correctly, then one is wrong. You do not lift the stencil back to the beginning. You slide it forward to the next place where the letters you already saw still fit the stencil, and carry on reading from the same spot.
>
> | With the stencil | In KMP |
> |---|---|
> | the word cut in the stencil | the pattern |
> | the line underneath | the text |
> | letters already showing through correctly | the matched prefix of the pattern |
> | where the stencil can slide to | the longest border of that prefix |
> | your eye never moving left | the text index never goes back |

### Where the picture breaks

A person would check the letters again after sliding. KMP does not. The border already proves that they match, so it compares only the next unread text letter.

### The idea in plain words

A **border** of a string is a piece that is both its beginning and its end, but not the whole string. The word `abacaba` has borders `aba` and `a`. For every beginning of the pattern, write down the length of its longest border. That list is the **prefix function**. When a match fails, the list says how much of your progress you can keep.

### A tiny example by hand

Take the string `abacabab`. We fill the list from left to right. The value at position i describes the first i + 1 characters.

{{trace: STR-02/03.trace.md}}

The column of attempts is the interesting one. Look at i = 6. The previous border had length 2, which is `ab`. The letter after that border is `a`, the same as the new letter. So the border grows to 3.

Now look at i = 7. The previous border is `aba`, with `c` after it. The new letter is `b`, so it cannot grow. We fall back to the next shorter border of `aba`, which is `a`. The letter after `a` is `b`. That works, so the new length is 2.

> [!pause] At i = 3 the new letter is `c`. Predict which borders are tried and what value is written.
> <details class="answer">
> <summary>Answer</summary>
>
> First the border `a` of `aba`, followed by `b`. That fails. Then the empty border, followed by `a`. That fails too, so the value is 0.
>
> </details>

![The text abacabab against the pattern abacabac, then the pattern slid four places so that its border aba lines up.](img/03.svg)

### The precise version

For a string s of length n, define `pi[i]`, for i from 0 to n − 1, as the length of the longest border of the prefix `s[0..i]`. A border must be shorter than that prefix.

To compute it:

1. `pi[0] = 0`.
2. For each i from 1, set `k = pi[i−1]`.
3. While k > 0 and `s[i] ≠ s[k]`, set `k = pi[k−1]`.
4. If `s[i] = s[k]`, add one to k.
5. Set `pi[i] = k`.

To search a text t for a pattern p of length m, keep k, the number of pattern characters currently matched. For each text character, fall back while it does not fit, then extend if it does. When k reaches m, report a match ending here and set `k = pi[m−1]`, so overlapping matches are still found.

### Why it works

The reason in one breath: all borders of a matched piece form a chain, and `pi` walks that chain from longest to shortest.

**The chain.** Let b be the longest border of a string w. Take any shorter border c of w. It is a beginning of w, so it is also a beginning of b. It is an end of w, so it is also an end of b. So c is a border of b. That means every border of w is b, or a border of b. Repeating `pi` therefore lists every border, in decreasing length.

**The computation.** A border of `s[0..i]` with length L > 0 is a border of `s[0..i−1]` with length L − 1, followed by the letter `s[i]`. To see why, remove the last letter from both copies. So the candidates for L − 1 are exactly the borders of the previous prefix. We try them longest first and stop at the first one whose next letter is `s[i]`. That gives the longest possible L. If none works, the answer is 0.

**The search.** Keep this invariant: after reading a text character, k is the longest beginning of p that ends the text read so far. A longer match ending here must extend a match that ended one character earlier. Those earlier matches are k and its borders. The fallback loop tries them in order, so the first success is the longest.

**Ending.** Each pass of the inner loop makes k strictly smaller, and k is never negative.

### What it costs

The inner loop looks like it could make the method quadratic. It cannot, and the argument is worth learning.

Watch the value k. It goes up by at most 1 for each character. Every fallback makes it go down by at least 1. It never goes below 0. So the total number of fallbacks over the whole run is at most the total number of increases, which is at most n. This style of counting is called **amortised** analysis: one step may be slow, but all steps together are cheap.

So the prefix function costs O(m), and the search costs O(n). The total is O(n + m) time and O(m) extra memory. The text can be read one character at a time and then forgotten.

### C++20 code

The teaching program builds the list for `abacab` and searches `abacabacab`. It prints matches at 0 and 4. The two matches overlap in two letters.

{{code: STR-02/teach03.cpp}}

In the first loop, `matched` starts at the longest border of the previous prefix. The `while` line is step 3 and the `if` line is step 4. The search loop is nearly the same code, comparing text with pattern instead of pattern with itself.

The compact version returns every start position.

{{code: STR-02/strings.hpp region=prefix}}

{{code: STR-02/strings.hpp region=kmp}}

`kmp_find` requires a non-empty pattern. An empty one would read `p[0]`, which does not exist.

### The one-string trick

You can search without writing the second loop. Build the string `p + '#' + t`, where `#` appears in neither. Compute its prefix function. A value equal to m means an occurrence ends there. The separator stops any border from being longer than m. The price is memory for the whole combined string.

### A bigger example

#### Example problem E1 · Back-to-back announcements

A station plays the jingle `abcab` three times. To save air time, each new copy may start while the previous one is still finishing, as long as the overlapping letters agree. What is the shortest broadcast that contains all three copies?

**Read it again.** Two copies can overlap by L letters exactly when the last L letters of the jingle equal its first L letters, with L smaller than its length. That is a border.

**Choose the longest one.** The longer the overlap, the shorter the broadcast. So take the last value of the prefix function. For `abcab` it is 2.

**Count.** The first copy takes 5 letters. Each later copy adds only 5 − 2 = 3 new letters. The total is 5 + 2 · 3 = 11, giving `abcabcabcab`.

**Check.** The jingle starts at 0, 3 and 6 in that string, and position 6 plus 5 letters ends exactly at 11.

**Why not more overlap?** An overlap of 4 would need `bcab` to equal `abca`. It does not.

**Cost.** O(m) for the prefix function. The number of copies can be 10⁹, since the length is a formula: m + (k − 1)(m − pi[m−1]). Use 64-bit arithmetic for that.

### Where else the list helps

**Counting every prefix.** To count how often each beginning of s appears inside s, count how many times each value occurs in `pi`. Then walk lengths from long to short, adding each count to the count of its own border. Add one for the beginning itself.

**Growing a string.** `pi` for a longer string does not change the earlier values. You can append characters one at a time, and also remove them again by dropping the last value. The lesson [[STR-02.06]] uses this.

**Comparing numbers, not letters.** KMP needs only an equality test. It works on lists of integers, for example on the gaps between successive notes, to find a tune played in another key.

### Mistakes and misconceptions

> [!watch] Allowing the whole string as its own border
> For `aba` the last value would be 3, and for every other string the length as well. The list then says nothing. When the match fails, the fallback leads to the same length again, and the loop does not end. A border must be **shorter** than the string: here it is 1.

> [!watch] Falling back by one
> Writing `k = k − 1` instead of `k = pi[k−1]` tries lengths that are not borders. On `ababb` it writes 2 as the last value, although the string ends in `bb` and begins `ab`.

> [!watch] Using an `if` where a `while` is needed
> For `aaab` the list is 0, 1, 2, 0. At the `b`, the candidates 2 and 1 both fail. With `if` you try only one fallback, stop at 1, and store 1, as if `b` were a border. Fall back until the letter fits or the length is 0.

> [!watch] Forgetting to fall back after a full match
> The pattern is `aa` and the text `aaa`. After two letters, `k = 2`, a full match. For the next letter, `p[2]` is read, one place behind the pattern. The second match, at position 1, can be missed. Set `k = pi[m−1]` after each match, here 1.

> [!watch] Starting from zero after a complete match
> In the text `aaaa` the pattern `aa` begins at the places 0, 1 and 2. If you set the length to 0 after each match, you find only 0 and 2. The end of one match can be the beginning of the next. Continue with the longest border: `k = pi[k - 1]`.

> [!watch] A separator that appears in the data
> If `#` can occur in the input, borders can cross the boundary. Pick a character the statement forbids, or use a number outside the range.

> [!watch] Calling `std::string::find` and hoping
> For normal text, `find` is fast. But for `aaa…a` with the pattern `aaa…ab`, it may compare nearly the whole pattern at every place. The standard promises no linear time. Such inputs are typical tests in a problem about matching. If `n · m` is above `10^8`, use KMP or the Z-function.

### Check yourself

**1. Compute the prefix function of** `aaaa`**.**

<details class="answer">
<summary>Answer</summary>

0, 1, 2, 3. Each prefix of length L has a border of length L − 1.

</details>

**2. All borders of a string have longest length 5, and** `pi[4]` **is 2. What can you say?**

<details class="answer">
<summary>Answer</summary>

The borders of the whole string are 5, then 2, then whatever `pi[1]` gives. Each next one is found from the previous one.

</details>

**3. Why is the inner loop not O(n) on every character?**

<details class="answer">
<summary>Answer</summary>

It can be long once, but every step of it lowers k, and k was raised at most once per character. The long run is paid for by earlier matches.

</details>

**4. The pattern is** `abab` **and you have matched** `aba`**. The next text letter is** `a`**. What is k afterwards?**

<details class="answer">
<summary>Answer</summary>

It falls back from 3 to 1, the border `a` of `aba`. The next wanted letter is `b`, not `a`, so it falls to 0. Then `a` matches the first letter and k becomes 1.

</details>

**5. Find the overlap: the longest end of** `xyzab` **that is a beginning of** `abxyz`**.**

<details class="answer">
<summary>Answer</summary>

`ab`, length 2. Compute the prefix function of `abxyz#xyzab` and read the last value.

</details>

**6. Does KMP need the whole text in memory?**

<details class="answer">
<summary>Answer</summary>

No. It needs only the pattern, its list and the number `k`. The text is read letter by letter and never looked at again.

</details>

### Change one thing

Change the string in the table to `abacabac`. Only the last row changes. At i = 7 the previous border is `aba` with `c` after it, which now matches. The value becomes 4, and the border is `abac`.
