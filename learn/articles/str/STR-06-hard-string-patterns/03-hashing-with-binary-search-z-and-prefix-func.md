---
id: STR-06.03
title: "Hashing with binary search, and prefix functions on hard problems"
level: L8
hard: true
prereqs: [STR-06.02]
cues: ["hashing with binary search", "compare substrings", "Z function on hard problems", "prefix function on s#reverse", "shortest palindrome by adding in front"]
---

> [!story] The two manuscripts
> A scholar must say which of two long quotations comes first in alphabetical order, thousands of times a day. Reading both from the start is slow when they agree for pages. Instead the scholar stamps every page with a fingerprint and asks: do the first half match? Then the next quarter? A few questions find the first differing letter.
>
> The same scholar, asked to turn a sentence into a mirrored one by writing in front of it, only needs to know how much of its beginning already reads the same backwards.

**Hashing with binary search** finds the common length of any two substrings in `O(log n)` with almost no code. The **prefix function and Z function**, applied to a cleverly joined string, solve problems that look unrelated to matching.

### The picture: halving the doubt

> [!picture] Halve the doubt
> Equal fingerprints mean the parts agree; search for the longest agreeing length.
>
> | In the library | In the program |
> |---|---|
> | a fingerprint of a passage | a substring hash |
> | do the first ten letters match? | compare two hashes |
> | narrowing the question | binary search |
> | the first differing letter | position `lo` in both |
> | gluing text to its mirror | `s # reversed s` |

![Fingerprints are compared, not letters.](img/hash.svg)

### The idea in plain words

Agreement is monotone: if the first `L` letters match, so do the first `L - 1`. So binary search the largest matching `L`, then one letter decides the order.

For the palindrome task, we want the longest prefix of `s` that is a palindrome. A palindromic prefix of `s` is exactly a string that is both a prefix of `s` and a suffix of the reversed `s`, which is what the prefix function finds on the joined string.

### A tiny example by hand

In `abcabd`, compare the substring at 0 of length 3 with the one at 3 of length 3, then find where `abc` and `abd` first differ:

> [!pause] Before the table: predict
> What length do they share?

> [!pause] Predict first
> For `aacecaaa`, how many letters must be written in front?

<details class="answer">
<summary>Then check</summary>

One: the longest palindromic prefix is `aacecaa`, of length 7.

</details>

{{trace: STR-06/hash.trace.md}}

Two letters, `ab`. The third letters `c` and `d` decide: the first is smaller.

### The precise version

With `h[i+1] = h[i]·b + s[i]` modulo `2^61 - 1`, the hash of `s[l, l+len)` is `h[l+len] - h[l]·b^len`. For two substrings, search `lo ≤ min(la, lb)`; if `lo` reaches that bound, the shorter is smaller. The shortest palindrome is the reversed tail of length `n - keep` followed by `s`, where `keep` is the last prefix-function value of `s + "#" + reverse(s)`.

{{code: STR-06/hash.teach.cpp region=solve}}

Rules to remember:

1. **Random base** chosen at run time.
2. **Large modulus** such as `2^61 - 1`.
3. **Separator outside the alphabet** in joined strings.
4. **Compare lengths** when one substring is a prefix of the other.

### Why it works

**In one breath.** A monotone property can be searched, and a joined string turns a question about mirrors into a question about borders.

**In more detail.** **Binary search.** The set of lengths at which the two substrings agree is an initial segment of the integers, so binary search finds its largest member. Equal strings always have equal hashes; unequal strings of length `L` collide only if the base is a root of a polynomial of degree below `L`, which happens with probability at most about `L / 2^61` for a random base.

**Joined string.** The separator stops any border from being longer than `n`. A border of length `k` of the joined string is a prefix of `s` of length `k` equal to a suffix of the reverse of `s`, which is the reverse of the prefix of `s` of length `k`. So that prefix equals its own reverse. The prefix function returns the longest border.

**Check on the tiny example.** `abc` against `abd`: agreement lengths 0, 1, 2 succeed and 3 fails, giving 2. ✓

### What it costs

Hashing: `O(n)` setup, `O(log n)` per comparison. The prefix function on the joined string is `O(n)`.

| task | suffix array | hashing |
|:---|:---|:---|
| compare two substrings | `O(1)` after `O(n log n)` | `O(log n)` after `O(n)` |
| code length | long | short |
| exact | yes | with high probability |

### Example problem E1: substring order

> **Problem.** For each query print -1, 0 or 1 as the first substring is smaller than, equal to or larger than the second.
>
> Limits: `n ≤ 20`, `q ≤ 8` in the tests.
>
> Example: for `aaaa`, starts 0 and 1 with lengths 2 and 3, the answer is -1.

**Plan.** Binary search the common length with hashes.

**Testing.** Compared with building both substrings and comparing them.

**Contest version.**

{{code: STR-06/hash.contest.cpp region=snippet}}

### Problems that hashing plus search solves

**Longest common substring of two strings.** Binary search the answer `L`: put the hashes of all length-`L` substrings of the first into a set and probe with those of the second. `O(n log n)`.

**Longest repeated substring.** The same search within one string.

**Longest palindrome.** With hashes of the string and its reverse, binary search the radius at each centre.

**Sorting all rotations or suffixes.** Use the comparison above inside a sort: `O(n log² n)` with very little code.

**Dynamic strings.** Store the hashes in a segment tree or Fenwick tree, and a changed letter costs `O(log n)`.

### Problems that joined strings solve

The second program is the palindrome task:

{{code: STR-06/palin.teach.cpp region=solve}}

**Overlap of two strings.** The longest suffix of `a` that is a prefix of `b` is the last prefix-function value of `b + "#" + a`. Merging a list of words greedily or checking a chain of overlaps uses exactly this.

**Matching with one mistake.** Compute the Z function of pattern joined with text, and the same for both reversed. At each start, the matched prefix length plus the matched suffix length is at least `m - 1` exactly when at most one letter differs.

**Smallest period and full repetitions.** `n - pi[n-1]` is the smallest period, and the string is a whole repetition when it divides `n`.

**Counting how often every prefix occurs.** Add one for each value of the prefix function and push counts along the borders from long to short.

### Honest limits of hashing

A hash answers correctly with high probability, not certainty. Fixed bases and the natural modulus `2^64` can be broken by crafted tests: the Thue–Morse string defeats every base modulo `2^64`. Use a random base and a large prime, and the chance of a collision over a whole contest is negligible. When a problem is small enough for an exact method, the prefix and Z functions are deterministic and often shorter.

### Choosing quickly

Two arbitrary substrings compared: hashing or the suffix array. One pattern inside a text: prefix function. Agreement of every suffix with the start: Z function. Mirrors: reverse and join, or Manacher.

### Worked example: jumping over mistakes

Does the pattern `abcabc` fit onto the piece `abxabd` with at most two wrong letters? Comparing letter by letter takes six steps. With a fast "length of the common beginning" you can jump:

1. From place 0 they agree for 2 letters. Place 2 is wrong: first mistake.
2. From place 3 they agree for 2 letters. Place 5 is wrong: second mistake.
3. The end is reached. Two mistakes, so it fits.

For at most `k` mistakes there are at most `k + 1` jumps per start. With hashing and binary search a jump costs `O(log n)`. So all starts together need `O(n k log n)`, and it does not matter how long the pattern is. For `k = 5` and `n = 10^5` that is about 10 million steps.

If `k` is large, change the tool: count agreeing letters by convolution, as in [[STR-06.05]].

### Worked example: how many different rotations?

`abcabc` has six rotations but only three different ones. `abcab` also has period 3, yet all five rotations are different.

So the smallest period alone is not enough. It must **divide the length**. The rule: let `p` be the smallest period, from the prefix function. If `n` is divisible by `p`, there are `p` different rotations, otherwise `n`.

Why? If two rotations are equal, the string agrees with itself shifted **around the ring**. Such shifts form a group, so the smallest one divides `n`. In `abcab` the period 3 only works as long as the end does not have to join the beginning.

### Where the picture breaks

> [!picture] Where the fingerprints differ
> Fingerprints can coincide.
>
> | The picture says | What to remember |
> |---|---|
> | different pages, different stamps | collisions are possible but very unlikely |
> | the scholar reads one letter at the end | yes, to decide the order |
> | any mark can separate | it must not occur in the text |
> | write anywhere | letters are added only in front |

### Mistakes and misconceptions

> [!watch] Binary search on a property that goes up and down
> "The prefix of length `L` is a palindrome" holds for `aba` at 1 and 3, but not at 2. The search asks at 2, hears no, and answers 1. Agreement from the start is different: once it breaks, it stays broken. Search only for such properties.

> [!watch] Overflow in the multiplication
> With a modulus near 2^61 the product of two hashes has 122 bits. In 64 bits the upper half is lost, and equal substrings at different places get different hashes. The program says "different" for equal text. Multiply in `__int128` and reduce.

> [!watch] A negative value after subtracting
> A substring hash is `h[r] - h[l] · pow`. If the result is -5 for one copy and `mod - 5` for another, equal words compare as unequal. Add the modulus whenever the difference is below 0.

> [!watch] A fixed base
> With base 31 and a known modulus, somebody can compute two different words with the same hash and put them into the tests. Your program passes all samples and fails there. Choose the base at random when the program starts.

> [!watch] No separator in the middle
> For `aaa` you compute the prefix function of `aaa` + `aaa`. The last value is 5, longer than the word itself, and `3 - 5` letters are to be added. The border crossed the middle. Put a character such as `#` between the two parts.

> [!watch] Reading past the shorter word
> When `ab` and `abc` are compared, the search may ask for length 3. The hash of `ab` then uses the letter behind it, which belongs to something else. Limit the search to the shorter length. If everything agrees, the shorter word is the smaller one.

> [!watch] Comparing hashes of different lengths
> The hashes of `ab` and `abc` differ, but that does not tell you whether one is the beginning of the other. Hashes answer only "equal or not" for the **same** length. Cut both to the common length first.

### Check yourself

**1. Predict.** Compare `ab` with `abc`.

<details class="answer">
<summary>Prefix</summary>

-1. `ab` is the beginning of `abc`, and then the shorter word is smaller.

</details>

**2. True or false.** Equal hashes prove equal strings.

<details class="answer">
<summary>Probability</summary>

False. Different strings can share a hash; it is only very unlikely with a large modulus and a random base. Different hashes do prove different strings.

</details>

**3. Find the bug.** The search uses `mid = (lo + hi) / 2` with `lo = mid`.

<details class="answer">
<summary>Loop</summary>

With `lo = 2` and `hi = 3`, `mid` is 2 again and again. Round up: `mid = (lo + hi + 1) / 2`.

</details>

**4. What changes if....** letters may be appended behind instead?

<details class="answer">
<summary>Mirror</summary>

Then you need the longest palindrome at the **end**. Reverse the word, solve the known problem, and append the missing letters behind.

</details>

**5. Compute by hand.** Letters to add before `abcd`.

<details class="answer">
<summary>One letter palindrome</summary>

3, giving `dcbabcd`.

</details>

**6. Explain it back.** Why does the border mean palindrome?

<details class="answer">
<summary>Reverse</summary>

A border of `s # reverse(s)` is a beginning of `s` and at the same time an end of the reversed word, which is this beginning read backwards. Both are equal, so it is a palindrome.

</details>

**7. Cost.** `10^6` comparisons on `n = 10^6`?

<details class="answer">
<summary>Twenty steps</summary>

About `2 · 10^7` hash comparisons: each of the 10^6 comparisons is a binary search over up to 10^6 lengths, so 20 steps.

</details>

### Worked example: the joined string

Take `s = aacecaaa`. The reverse is `aaacecaa`, and the joined string is `aacecaaa#aaacecaa`. The prefix function at its last position is 7: the first seven letters `aacecaa` equal the last seven. So the longest palindromic prefix has length 7, one letter is left over, and writing that letter, `a`, in front gives `aaacecaaa`.

Without the separator, the string `aaaa` joined with its reverse would report a border of length 7, longer than the word itself, and the program would cut a negative amount.

### Worked example: a comparison

In `abcabd` compare the piece at 0 of length 6 with the piece at 3 of length 3. The search asks about lengths 2, then 3. Length 2 gives equal hashes, length 3 does not, so the common length is 2. The letters there are `c` and `d`, and the first piece is smaller. The first piece is much longer, yet length played no part, because the difference came before either piece ended.

### Harder uses of the same two ideas

**Lexicographically smallest after one deletion.** To compare two candidates, each a string with one letter removed, split each into at most two pieces of the original and compare piece by piece with binary search. This sorts all candidates in `O(n log² n)` without building them.

**Counting squares at one length.** With agreement forward and backward from two marks a fixed distance apart, both found by binary search, the number of squares covering the pair follows from their sum.

**Matching a pattern in a changing text.** A segment tree of hashes supports updates, and each test of one start position is a single query.

### Change one thing

Allow one letter of `s` to be changed before mirroring. Predict what helps. Hash both directions and test each candidate prefix with at most one mismatch, found by binary search.

### Variants and extensions

- **Letters that change.** Each node of a segment tree stores hash and length. Two nodes join by `h = h₁·B^(len₂) + h₂` ([[DS-08.02]]).
- **A small picture in a large one.** Hash each row with base `B`, then the row hashes with another base `C`. The hash of an `a × b` window follows from four prefix values, as with 2D prefix sums ([[DS-05.01]]). So all `n·m` windows can be compared in constant time each.
- **Suffixes instead of prefixes.** Turn both strings round and use the Z-function. It then tells how far they agree from the end.
- **Without any risk.** A suffix array with LCP and a sparse table compares two substrings exactly in constant time ([[STR-06.01]]).

### What to practise next

- Trace a binary search by hand.
- Compute a prefix function for `aab#baa`.
- Continue with Lyndon words.

### Quick recap

- Agreement is monotone.
- Random base, big modulus.
- Join to the reverse for mirrors.
- Borders give periods.
