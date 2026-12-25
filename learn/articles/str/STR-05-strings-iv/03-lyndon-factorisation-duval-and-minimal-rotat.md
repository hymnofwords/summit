---
id: STR-05.03
title: "Lyndon factorisation (Duval) and minimal rotation"
level: L7
hard: false
prereqs: [STR-05.02]
cues: ["Lyndon factorisation", "Duval algorithm", "minimal cyclic shift", "smallest rotation", "necklace canonical form", "lexicographically minimal"]
---

> [!story] The bead necklaces
> A shop catalogues bead necklaces. Two necklaces are the same if one can be turned into the other by rotating it, so the clerk needs one agreed way to write each: start at the bead that makes the word come first in dictionary order.
>
> Trying every starting bead and writing out the whole word each time is wasteful. The clerk finds that the word falls apart naturally into blocks that never rise, and that reading left to right once is enough.

A **Lyndon word** is a non-empty string strictly smaller than every one of its proper suffixes, equivalently smaller than all its other rotations. Every string splits in exactly one way into Lyndon words that never increase from left to right. **Duval's algorithm** finds that split in linear time with constant extra memory.

The same idea, comparing two starting positions and skipping ahead, finds the smallest rotation of a string.

### The picture: blocks that never rise

> [!picture] Cut where a smaller start appears
> The string is read once; whenever it drops below the pattern so far, the finished repetitions are cut off.
>
> | At the shop | In the program |
> |---|---|
> | a bead | a letter |
> | a block that is its own smallest rotation | a Lyndon word |
> | the pattern repeating | period `j - k` |
> | a bead bigger than expected | the block grows |
> | a bead smaller than expected | cut and restart |

![Non-increasing Lyndon blocks, one pass.](img/duval.svg)

### The idea in plain words

Keep three positions. `i` is where the unfinished part begins. `j` is the next letter to read. `k` is the letter that `j` is compared with, one period back.

If the new letter **equals** the letter one period back, the repetition continues. If it is **greater**, everything from `i` to `j` becomes one longer Lyndon word, so `k` returns to `i`. If it is **smaller**, the repetitions read so far are final: write them out, and restart after them.

### A tiny example by hand

Factorise `banana`.

> [!pause] Before the table: predict
> Is `b` the first factor on its own?

> [!pause] Predict first
> What are the remaining factors?

<details class="answer">
<summary>Then check</summary>

`an`, `an`, `a`. They never grow, and together with `b` they give back the word.

</details>

{{trace: STR-05/duval.trace.md}}

Yes: the next letter `a` is smaller, so `b` is cut off at once.

### The precise version

Inside the loop, the text from `i` to `j - 1` is always some Lyndon word repeated, followed by a proper prefix of it. The period is `j - k`.

When reading stops, emit copies of the word of length `j - k` while the start `i` is at most `k`. The leftover prefix is not emitted: it is read again from its beginning.

For the smallest rotation the program compares two candidate starts `i` and `j`, extending a match of length `k`. At the first difference, the candidate with the larger letter is beaten, together with the `k` starts after it, so it jumps forward by `k + 1`.

{{code: STR-05/duval.teach.cpp region=solve}}

Rules to remember:

1. **Lyndon word:** strictly smaller than its proper suffixes.
2. **Factors never increase** from left to right.
3. **Do not emit the leftover prefix;** rescan it.
4. **For rotations, index modulo n** and return the smaller candidate.

### Why it works

**In one breath.** As long as the text follows its own period it can still be extended; the first smaller letter proves the finished periods can never be joined with anything later.

**In more detail.** Invariant: `s[i..j)` equals `w^t w'`, with `w` a Lyndon word and `w'` a proper prefix of `w`. If the next letter equals the corresponding letter of `w`, the form is kept. If it is larger, the whole `s[i..j]` is a Lyndon word: every suffix starts either with a later letter of a copy of `w`, which is already larger than the start, or with a prefix of `w` followed by the larger letter, which beats the whole. If it is smaller, then any word starting at `i` that reached past this letter would have a suffix, starting at the last partial copy, that is smaller than itself. So the factors are exactly the copies of `w`.

For the rotation: if the strings at `i` and `j` agree for `k` letters and then `i` is larger, then every start `i + d` with `d ≤ k` is larger than the start `j + d`, so none of them can be the minimum.

**Check on the tiny example.** `banana` gives `b`, `an`, `an`, `a`, and `b ≥ an ≥ an ≥ a`. ✓

### What it costs

Duval takes at most about `4n` comparisons and `O(1)` memory besides the output. The rotation method takes at most about `3n` comparisons.

| task | naive | here |
|:---|:---|:---|
| smallest rotation | `O(n^2)` | `O(n)` |
| factorisation | `O(n^3)` | `O(n)` |
| canonical necklace of length `10^6` | too slow | instant |

### Example problem E1: cutting into blocks

> **Problem.** Print the Lyndon factorisation of a string.
>
> Limits: `n ≤ 14` in the tests; `10^6` or more in contests.
>
> Example: `banana` gives `b an an a`.

**Plan.** Duval with three indices.

**Testing.** Compared with a greedy that repeatedly takes the longest prefix that passes the Lyndon test directly.

**Contest version.**

{{code: STR-05/duval.contest.cpp region=snippet}}

### Example problem E2: the smallest rotation

Print the smallest starting index of the lexicographically smallest rotation.

{{code: STR-05/rotation.teach.cpp region=solve}}

Two candidates race; the loser jumps past everything already proved bad. When the string is periodic, the two candidates match for `n` letters and the loop ends, and the smaller index is the first of the equal answers. The function was stressed against comparing all rotations as strings.

### Worked example: the race on banana

Candidates 0 (`b...`) and 1 (`a...`): first letters differ and 0 is larger, so it jumps to 1, which collides with the other candidate and becomes 2. Candidates 2 (`nanaba`) and 1 (`ananab`): 2 is larger, jumps to 3. Candidates 3 (`anaban`) and 1 (`ananab`): three letters agree, then `b` against `n`; candidate 1 is larger and jumps to 5. Candidates 3 and 5 (`abanan`): one letter agrees, then `n` against `b`; candidate 3 jumps to 5, collides, becomes 6, which is past the end. The answer is `min(6, 5) = 5`.

### Using the factorisation

The smallest rotation can also be found by running Duval on the string written twice and taking the start of the last factor that begins in the first copy. The smallest suffix of a string is its last Lyndon factor. The smallest suffix of every prefix can be tracked during the same scan.

### Necklaces and counting

Taking the smallest rotation gives a canonical form, so two necklaces are equal exactly when their canonical forms match; this groups many strings by rotation with a set or a hash. Lyndon words of length dividing `n`, concatenated in dictionary order, form a **de Bruijn sequence**, a cyclic string containing every word of length `n` exactly once.

### A caution about reflection

If turning the necklace over is also allowed, compute the canonical form of the word and of its reverse and take the smaller. Forgetting the reverse is a mistake about the problem statement, not about the algorithm, but it is very common.

### Checking a Lyndon word quickly

Run Duval: a string is a Lyndon word exactly when the factorisation returns the string itself. This is a one-line test once the function exists, and it is handy when generating such words for a de Bruijn sequence or when checking a hand calculation.

### Worked example: mississippi

The factors are `m`, `iss`, `iss`, `ipp`, `i`. Check the two conditions. Each factor is smaller than all its own later parts: `iss` is smaller than `ss` and `s`. And they do not increase: `m > iss = iss > ipp > i`. ✓

The last factor is the smallest suffix of the word: `i`. Is it also the start of the smallest rotation? Here yes: `imississipp` begins with `im`, and the rival `ippimississ` with `ip`. But do not rely on it. The factors of `baaba` are `b`, `aab`, `a`. From the last factor you get the rotation `abaab`. The smallest one is `aabab`, and it starts at the middle factor. That is why Duval must run on the **doubled** word.

### Where the picture breaks

> [!picture] Where the necklace differs
> The algorithm reads a line, not a ring.
>
> | The picture says | What to remember |
> |---|---|
> | beads form a circle | double the string or index modulo n |
> | any start can be compared | many are skipped without comparing |
> | blocks are chosen freely | the factorisation is unique |
> | a necklace can be flipped | only if the problem says so |

### Mistakes and misconceptions

> [!watch] Ending the period at equal letters
> In `abab` the third letter equals the first. With `s[k] < s[j]` the loop stops there and cuts after `ab`. The result may still be right here, but every repetition is read again, and `aaaa…` loses its linear time. The loop goes on while `s[k] <= s[j]`.

> [!watch] Printing the leftover beginning as a factor
> For `abaac` the loop stops after `aba` and cuts off `ab`. The remaining `a` is no factor yet: the right result is `ab`, `aac`. If you print the `a`, you get `ab`, `a`, `ac`. Set `i` to the start of the leftover and read it again.

> [!watch] Leaving `k` where it is after a larger letter
> In `abac` the letter `c` is larger than `b`. The complete `abac` is now a single Lyndon word, so `k` returns to `i`. If `k` stays, the period seems to be 3, and you cut `aba` and `c`. But `c` is larger than `aba`, and factors must never grow.

> [!watch] Two candidates on the same place
> In the search for the smallest rotation, a jump can put `i` onto `j`. From then on you compare a rotation with itself, all letters agree, and the loop ends too early. After each jump, test `i == j` and move one of them by 1.

> [!watch] Watching only one of the three positions
> `i`, `j` and the matched length `k` all grow. If the loop checks only `i < n`, `j` can pass the end, and starts beyond `n` are compared. The condition is `i < n && j < n && k < n`. The answer is the smaller of `i` and `j`.

> [!watch] Building every rotation
> For 10^5 letters there are 10^5 rotations of 10^5 letters, 10^10 in total. Neither memory nor time allows it. Compare on the original text with indices modulo `n`, or on the text written twice.

> [!watch] Forgetting that rotations can be equal
> `abab` has the smallest rotation at the starts 0 and 2. Statements usually want the smallest start. If your loop returns the larger of `i` and `j`, or searches the text written twice from the right, you print 2. Test with `aaaa`: the answer is 0.

### Check yourself

**1. Predict.** Factorisation of `aaa`.

<details class="answer">
<summary>Equal words are allowed</summary>

`a a a`. The word `aa` is no Lyndon word, because it is a repetition.

</details>

**2. True or false.** `abab` is a Lyndon word.

<details class="answer">
<summary>Strictly smaller than suffixes</summary>

False: its ending `ab` is smaller than the word itself. A Lyndon word must be smaller than all its proper endings.

</details>

**3. Find the bug.** `while (j < n && s[k] < s[j])`

<details class="answer">
<summary>Equality</summary>

It must be `<=`. For equal letters the repetition goes on, and `<` would cut `abab` before the second `ab` is complete.

</details>

**4. What changes if....** you want the largest rotation?

<details class="answer">
<summary>Order</summary>

Turn the comparison of letters around: take the larger one where you took the smaller.

</details>

**5. Compute by hand.** Smallest rotation start of `cab`.

<details class="answer">
<summary>abc</summary>

1: the rotation `abc`, which starts at the letter `a`.

</details>

**6. Explain it back.** Why can a beaten candidate jump k plus one?

<details class="answer">
<summary>Matched prefix</summary>

Each of those starts is beaten by the matching start of the other candidate.

</details>

**7. Cost.** Extra memory of Duval?

<details class="answer">
<summary>Three indices</summary>

Constant, three positions, apart from the output. The text itself is only read.

</details>

### Worked example: a longer factorisation

Run Duval on `abaab`. Start with `i = 0`. The letter `b` is larger than `a`, so `ab` is one growing word and `k` returns to 0. The next `a` equals the letter at `k`, so the pattern `ab` begins to repeat. The following `a` is smaller than the letter `b` expected there. The reading stops: the finished repetition `ab` is written, and the leftover `a` is read again from position 2.

From position 2 the text is `aab`. The second `a` equals the first, then `b` is larger than `a`, so the whole of `aab` is one Lyndon word. The text ends and it is written. The factorisation is `ab`, `aab`, and indeed `ab` is larger than `aab` in dictionary order, so the factors do not rise.

Notice that the leftover `a` was not written on its own. Had it been, the answer would have been `ab`, `a`, `ab`, in which the last factor is larger than the one before, breaking the rule. This is the most instructive single test for an implementation.

### Why each letter is read only a few times

The index `j` moves forward one step at a time. It jumps back only after factors are written, and then only as far as the start of the leftover, which is shorter than one period of what was just written. So the letters read twice are fewer than the letters already finished, and the total work stays within a small multiple of `n`.

### Change one thing

The string is given in pieces too large to hold twice. Predict. Index modulo n instead of doubling, as the rotation function does.

### Variants and extensions

- **Smallest suffix of each prefix.** Duval's scan gives them on the way: copy the answer from the period, or restart.
- **De Bruijn sequences.** Write down all Lyndon words whose length divides `n`, in order ([[CMB-06.04]]).
- **Counting necklaces.** The number follows from Burnside's lemma ([[CMB-04.04]]).
- **Runs.** Lyndon words also find every maximal repetition in a string ([[STR-06.06]]).

### What to practise next

- Run Duval on `abaababaab` by hand.
- Group a list of words by rotation.
- Then read the suffix tree overview.

### Quick recap

- Lyndon means smaller than all suffixes.
- Factors never increase.
- Three indices, one pass.
- Smallest rotation by two racing starts.
