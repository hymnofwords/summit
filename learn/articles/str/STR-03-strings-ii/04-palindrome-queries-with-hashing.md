---
id: STR-03.04
title: "Palindrome queries with hashing"
level: L5
hard: false
prereqs: [STR-03.03, STR-02]
cues: ["is substring a palindrome with updates", "palindrome after one change", "forward and reverse hash", "palindrome queries"]
---

> [!story]
> A sign maker stores a long line of letters. Customers change one letter and then ask whether a certain stretch now reads the same both ways. Manacher's array was built for the old line. After one change, much of it may be wrong, and rebuilding costs O(n) every time.

With 100,000 changes and 100,000 questions on a line of 100,000 letters, rebuilding costs 10¹⁰ steps. You need something that is cheap to **patch**.

### The picture

> [!picture] Two fingerprints of one stamp
> In STR-02 a fingerprint identified a piece of text. A palindrome has a special property: reading it backwards gives the same piece. So take two prints, one reading left to right and one reading right to left. Equal prints mean a palindrome, with the same tiny chance of a false match as before.
>
> | In the police file | In hashing |
> |---|---|
> | print of a hand | hash of a piece read forwards |
> | print of its mirror image | hash of the same piece read backwards |
> | the two prints agree | the piece is a palindrome |
> | a forger | a string built to collide with a fixed base |

A changed letter costs two updates, one in each reading direction, so never forget the second one.

### Where the picture breaks

A print of a mirrored hand is not normally the same as the original. Here the mirror image being equal is exactly the thing we test. And the two prints are numbers, built from prefix numbers without reading the piece.

### The idea in plain words

Keep a hash of every prefix of the string, and a second set for the **reversed** string. A piece read backwards is an ordinary piece of the reversed string. Compare the two hashes. To allow one wrong letter, binary search for the first pair that disagrees.

### The static version

The modulus is 2⁶¹ − 1 and the base is random, as in STR-02.01. In STR-02 the first letter had the highest power. The same rule is used here.

- `forward(l, len)` is the hash of `s[l], s[l+1], …`, len letters.
- `backward(r, len)` is the hash of `s[r−1], s[r−2], …`, len letters.

The piece from l to r − 1 is a palindrome exactly when the two readings are equal: `forward(l, r − l) == backward(r, r − l)`. The index n − r converts a right end of s into a start in the reversed string.

{{code: STR-03/str3.hpp region=palhash}}

The multiplication uses a 128-bit product, then folds it using the shape of 2⁶¹ − 1:

{{code: STR-03/str3.hpp region=modmul}}

### Why binary search works

Compare the piece with its own reading backwards. Pair the first letter with the last, the second with the second to last, and so on. There are `half = len / 2` pairs.

"The first k pairs all match" is true for k = 0, and once false it stays false. That is a **monotone** question, the kind you binary search. So we can find the number of matching outer pairs with O(log n) hash tests.

### A tiny example by hand

The word is `abcdecba`, with 4 pairs.

{{trace: STR-03/04.trace.md}}

Three pairs match. The fourth pair is `d` and `e`. Inside it there is nothing left, an empty piece, which is a palindrome. So one change of `d` or `e` is enough.

![The word abcdecba with forward and backward readings agreeing for three letters and the fourth pair highlighted.](img/04.svg)

> [!pause] In `abcba`, how many outer pairs does the search report?
> <details class="answer">
> <summary>Count the pairs, not the letters</summary>
>
> 2, which equals half. The middle letter has no partner.
>
> </details>

### Editable strings

Now the letters change. Prefix hashes would need rewriting from the changed place to the end. Instead, think of the hash as a **sum**, and keep it in Fenwick trees, which you met for sums in an earlier topic.

Define two sums over a piece:

- F = sum of `s[i] · B^i`, over the letters in the piece.
- G = sum of `s[i] · B^(n−1−i)`, over the same letters.

F is a forward reading. G is a backward reading. Changing letter i adds `difference · B^i` to F and `difference · B^(n−1−i)` to G. Both are single point updates.

**Comparing them.** Say the piece `[l, r)` is a palindrome. Then `s[i] = s[l + r − 1 − i]`. Substituting gives `G = F · B^(n−l−r)`. The exponent can be negative, so multiply both sides by `B^(l+r)` and test

$$G \cdot B^{l+r} = F \cdot B^{n}$$

In words: shift both sums to the same height, then compare. All exponents are between 0 and 2n, so the table of powers has 2n + 1 entries.

**A check with small numbers.** Take `xaba` and the piece from 1 to 4, which is `aba`. Use base 10, no modulus, and values a = 1, b = 2, x = 3. Here n = 4.

| Sum | Terms | Value |
|---|---|---|
| F | 1·10¹ + 2·10² + 1·10³ | 1210 |
| G | 1·10² + 2·10¹ + 1·10⁰ | 121 |
| G · 10^(l+r) = G · 10⁵ | | 12100000 |
| F · 10ⁿ = F · 10⁴ | | 12100000 |

The two sides agree, so the piece is a palindrome. F and G on their own differ by a factor of 10, exactly `B^(n−l−r)` = 10⁻¹.

{{code: STR-03/str3.hpp region=editable}}

The teaching program:

{{code: STR-03/teach04.cpp}}

It prints `10`, then `101`. After changing the second letter of `racecars` to `o`, the first seven letters read `rocecar`, which is not a palindrome. Setting index 5 to `o` gives `rocecor`, which is.

### What it costs

Building the static version is O(n). Each test is O(1). The one-change question takes O(log n). The editable version takes O(log n) per change and per question. Both use O(n) memory, a few arrays of 64-bit numbers.

**The chance of a wrong answer.** A false "yes" needs two different strings with equal hashes. With modulus near 2⁶¹ and a random base, the chance for one comparison is at most about n divided by 2⁶¹. Even a million comparisons on strings of length 200,000 stay around 10⁻⁷. A false "no" cannot happen, since equal pieces always have equal hashes.

**Do not fix the base.** A base chosen in your source file can be attacked in contests with a test built against it. Draw it at random, as the example program does.

### A bigger example

#### Example problem E1 · One typo allowed

A proofreader accepts a stretch as a palindrome if **at most one letter** could be changed to make it one. Answer many questions.

**Read it.** Each mismatched pair needs one change. So the answer is yes exactly when there are zero or one mismatched pairs.

**The tool.** Binary search finds the first mismatch. Skip that pair. The rest must be a palindrome with no changes at all, and one hash test checks it.

{{code: STR-03/04.cpp}}

**Why it is right.** Every pair before the first mismatch matches. If the inner part is a palindrome, the only bad pair is the one we skipped. If it is not, there are two bad pairs, and one change cannot fix both.

**Not the same as deleting.** "Delete at most one letter" is a different question. For `abcb` one change is not enough, but deleting `a` leaves `bcb`. Read the statement.

**The baseline.** A test that compares letters directly is O(len) per question. That is fine for small inputs, and it is how the brute-force checker for this program works.

### The longest palindrome around a changing centre

A sign maker may also ask: "how wide is the palindrome centred here, right now?" The radius has the same monotone shape as before. If radius k works, every smaller radius works too. So binary search the radius, testing each guess with `is_palindrome`.

For an odd centre at letter c, radius k means the piece `[c − k, c + k + 1)`. The largest possible k is `min(c, n − 1 − c)`. For an even centre in the gap before letter c, radius k means `[c − k, c + k)`, and k is at most `min(c, n − c)`.

```pseudo
lo ← 0, hi ← largest possible radius
while lo < hi
    mid ← (lo + hi + 1) / 2
    if the piece with radius mid is a palindrome: lo ← mid
    else: hi ← mid − 1
```

Each test costs O(log n) on the Fenwick version, so one centre costs O(log² n). On the static version it is O(log n). Doing this for every centre of a fixed string gives the longest palindrome in O(n log n). That is slower than Manacher, but it is easy to remember.

**Why the search is safe.** A palindrome stays a palindrome when you strip one letter from each end. So the radii that work form a block starting at 0. This holds for one centre at a time. Across a whole string it can fail for lengths: `abba` has a palindrome of length 4 and none of length 3. Always search per centre, and keep odd and even apart.

### Manacher or hashing?

| Need | Use |
|---|---|
| fixed string, many exact tests | Manacher, O(1) each, no chance of error |
| longest palindrome at every centre | Manacher |
| string changes | hashing with Fenwick trees |
| at most one change, or matching with a limit on errors | hashing with binary search |
| compare palindromic pieces for equality or order | hashing |

Manacher is exact and fast. Hashing is flexible. Choose hashing when the question has a twist that the radius array cannot answer.

### Mistakes and misconceptions

> [!watch] Comparing two forward pieces
> For `abab` the halves `ab` and `ab` are equal, so a test that compares forward with forward says palindrome. It is not one. One reading must be backwards.

> [!watch] Off by one in the backward start
> Reading backwards from r − 1 instead of from r shifts the window one place left. For the piece `aba` inside `xaba` the right test says yes and the shifted one says no.

> [!watch] Comparing F and G without alignment
> On `xaa`, the piece `aa` is a palindrome, but its F and G differ. They sit at different heights. Multiply by the powers first.

> [!watch] Adding the new letter instead of the difference
> Starting from `ab` and setting letter 1 to `a`, the new word is `aa`. Adding the value of `a` on top of `b` gives a wrong hash and answers no.

> [!watch] A base of 1
> With base 1 the hash is a sum of letters. It claims that `ab` is a palindrome.

> [!watch] Rounding the binary search down
> With `lo = 0` and `hi = 1`, `mid = (lo+hi)/2` is 0. Setting `lo = mid` then repeats forever. Round up, with `+1`.

> [!watch] A power table of size n
> The editable test uses exponents up to 2n. A table of n + 1 entries is read out of range.

### Check yourself

**1. How many pairs does a piece of length 7 have?**

<details class="answer">
<summary>Use integer division</summary>

3. The fourth letter stands in the middle and is its own partner.

</details>

**2. Why does a hash of the reversed string answer "backwards" questions?**

<details class="answer">
<summary>Where is the piece in the reversed string?</summary>

A piece of `s` read backwards is a normal piece of `reverse(s)`, starting at `n − r`. So its hash comes from prefix hashes too.

</details>

**3. For "at most two changes", how would you adapt E1?**

<details class="answer">
<summary>Repeat the search</summary>

Find the first mismatch, skip it, search again inside for the second, then require the rest to match exactly.

</details>

**4. Can a hash test say "not a palindrome" for a real palindrome?**

<details class="answer">
<summary>Equal pieces</summary>

No. Equal strings always have equal hashes. Only the opposite mistake is possible.

</details>

**5. Why is the Fenwick tree a good fit here?**

<details class="answer">
<summary>What kind of update is a letter change?</summary>

A changed letter changes one term of a sum, and each question asks for the sum over a range. A Fenwick tree does both in `O(log n)`.

</details>

**6. The string never changes and there are 10⁶ tests. Which tool?**

<details class="answer">
<summary>Speed and certainty</summary>

Manacher. Each test is one look-up and it can never be wrong.

</details>

### Change one thing

Change the word in the trace to `abcdecbb`. Predict the number of matching outer pairs before running anything. The last letter differs from the first, so the search reports 0, and then the piece inside, `bcdecb`, is not a palindrome. The answer for one change is no.
