---
id: STR-06.04
title: "String constructions and Lyndon words"
level: L8
hard: true
prereqs: [STR-06.03]
cues: ["Lyndon factorisation", "Duval algorithm", "smallest rotation", "de Bruijn sequence", "string construction", "necklaces"]
---

> [!story] The bead necklaces
> A jeweller threads coloured beads into necklaces. A necklace has no start, so two orderings that differ by turning are the same piece. To catalogue them, each is written from the position that reads earliest in the alphabet.
>
> Looking closely, the jeweller notices that any string of beads falls apart naturally into blocks, each smaller than all of its own turnings, and that the blocks never get larger from left to right.

A **Lyndon word** is strictly smaller than all its proper suffixes. Every string splits into Lyndon words in exactly one non-increasing way, and **Duval's algorithm** finds the split in linear time with constant extra memory.

### The picture: blocks that never rise

> [!picture] Blocks that never rise
> Cut where a smaller beginning appears; the blocks shrink or repeat.
>
> | In the workshop | In the program |
> |---|---|
> | a necklace | a cyclic string |
> | a block smaller than its turnings | a Lyndon word |
> | blocks never growing | non-increasing factors |
> | the earliest reading | the smallest rotation |
> | every short pattern once | a de Bruijn sequence |

![The blocks are the bones of many constructions.](img/lyndon.svg)

### The idea in plain words

Scan with two pointers. `j` reads ahead, `k` points into the current repeated word. A larger letter at `j` merges everything into one longer Lyndon word. An equal letter continues the repetition. A smaller letter ends the run, and the completed copies are cut off.

### A tiny example by hand

Duval on `bbab`. The first two letters are equal, then `a` is smaller:

> [!pause] Before the table: predict
> What are the Lyndon factors of `bbab`?

> [!pause] Predict first
> Is `abab` a Lyndon word?

<details class="answer">
<summary>Then check</summary>

No: its suffix `ab` is smaller than the whole. It factors as `ab`, `ab`.

</details>

{{trace: STR-06/lyndon.trace.md}}

They are `b`, `b` and `ab`, which never increase: `b ≥ b ≥ ab`.

### The precise version

`w` is Lyndon when `w` is smaller than every proper suffix of `w`, equivalently strictly smaller than all its other rotations. The factorisation is `s = w1 w2 ... wm` with `w1 ≥ w2 ≥ ... ≥ wm`. For the smallest rotation, factorise `s + s` and take the start of the last factor that begins inside the first copy.

{{code: STR-06/lyndon.teach.cpp region=solve}}

Rules to remember:

1. **Strictly smaller:** a repeated word is not Lyndon.
2. **Cut whole periods** of length `j - k`.
3. **Rotation start** lies in the first half of `s + s`.
4. **Compare unsigned letters** when the alphabet is not plain lower case.

### Why it works

**In one breath.** Duval keeps one repeated Lyndon word open, and a letter can only extend it, continue it or close it.

**In more detail.** Invariant: `s[i..j)` equals a Lyndon word `w` repeated, followed by a proper prefix of `w`. If the next letter is larger than the one at `k`, the whole of `s[i..j]` is a new Lyndon word, because any suffix now loses to the whole at or before that letter. If it is equal, the invariant continues with the same period. If it is smaller, no word starting at `i` can extend past this point while remaining minimal, so the full copies of `w` are final factors, and scanning restarts after them. Each letter is read at most about four times, so the total is linear.

**Check on the tiny example.** For `bbab`, the second `b` continues period 1, the `a` is smaller and closes two factors `b`, then `ab` is one word. ✓

### What it costs

Factorisation is `O(n)` time and `O(1)` memory beyond the output. The de Bruijn generator runs in time proportional to its output, `k^n` letters.

| `k`, `n` | output length |
|:---|:---|
| 2, 20 | about 10^6 |
| 10, 6 | 10^6 |

### Example problem E1: factors and rotation

> **Problem.** Print the Lyndon factors of a string and its smallest rotation.
>
> Limits: `n ≤ 20` in the tests; `10^6` in real problems.
>
> Example: for `bbab` the factors are `b b ab` and the smallest rotation is `abbb`.

**Plan.** Duval on `s`, then on `s + s`.

**Testing.** Compared with choosing the longest Lyndon prefix repeatedly by definition, and with taking the minimum of all rotations.

**Contest version.**

{{code: STR-06/lyndon.contest.cpp region=snippet}}

### Constructing strings

Many hard problems ask to **build** a string with a property. Lyndon words and a few other patterns do much of the work.

**De Bruijn sequences.** A cyclic string over `k` digits containing each word of length `n` exactly once, of length `k^n`. Listing in increasing order all Lyndon words whose length divides `n`, and concatenating them, gives the lexicographically smallest one.

{{code: STR-06/debruijn.teach.cpp region=solve}}

It is also an Euler circuit: vertices are words of length `n - 1`, edges are words of length `n`, and every vertex has equal in and out degree. Either view solves "shortest string containing all codes".

**Unbordered and square-free words.** The Thue–Morse word, the parity of the number of one bits in `i`, contains no cube. Fibonacci words, built by `F(k) = F(k-1) F(k-2)`, contain extremely many repetitions and are the standard stress input for string algorithms.

**Strings with a given prefix function.** Walk the positions: if the required value is positive, the letter must copy the one at that position; otherwise choose a letter different from those at every border. Then verify by computing the function again. The same pattern, build greedily and check by computing forward, works for Z arrays and suffix arrays.

**Given suffix array.** Assign letters in order of rank, increasing the letter only when the ranks of the following suffixes force it. This gives the string with the fewest distinct letters.

### Counting necklaces

The number of necklaces of length `n` over `k` colours, up to rotation, is `(1/n)` times the sum of `phi(d) k^(n/d)` over divisors `d` of `n`. The number of Lyndon words of length `n` is `(1/n)` times the sum of `mu(d) k^(n/d)`. These two formulas appear whenever objects are counted up to rotation.

### Where the factorisation helps

The smallest suffix of a string is its last Lyndon factor. The smallest rotation comes from the doubled string. In the Burrows–Wheeler transform and its relatives, factors give a sorting order. The theory of runs, in the last section, is built on Lyndon words: each repetition contains a Lyndon word as long as its period.

### Testing constructions

A construction is only trusted after a checker: build, then verify the property directly. For the de Bruijn sequence, collect every window of length `n` from the doubled string and count the distinct ones. Write the checker first; it is nearly always shorter than the construction.

### Worked example: a string for a given prefix function

Construct a string with the prefix function 0, 0, 1, 2, 0, 1.

Go from left to right. Where the value is `k > 0`, there is no choice: the letter must equal the one at place `k - 1`. Where the value is 0, the letter must differ from everything that would continue a border.

- Place 0: `a`.
- Place 1, value 0: not `a`, so `b`.
- Place 2, value 1: copy place 0, `a`.
- Place 3, value 2: copy place 1, `b`.
- Place 4, value 0: the current borders have lengths 2 and 0. Either of them would be continued by `a`. So take the smallest letter other than `a`: `b`.
- Place 5, value 1: `a`.

The result is `ababba`. Then compute its prefix function and compare. ✓ That last step is not optional: a list such as 0, 2 belongs to no string at all, and only the check notices it.

### Worked example: exactly so many palindromes

Print a string with exactly `k` palindromic substrings, counted by position.

A block of `L` equal letters contains `L(L + 1) / 2` of them. If no palindrome crosses the border between blocks, the numbers add up. Use the letters `a, b, c, a, b, c, …` for the blocks. Then the two neighbours of each block differ, and no palindrome can grow beyond a block.

Now take greedily the largest triangular number that fits. For `k = 8`: 6, then 1, then 1. The string is `aaabc`. Count: `a` three times, `aa` twice, `aaa` once, and `b`, `c`. Together 8. ✓

For `k = 10^9` the first block has 44,720 letters, and the remainder is smaller than 44,721. The next is below 300. So the string stays short.

The pattern behind it: **find a building block whose contribution you can calculate, and a separator that stops the blocks from influencing one another.**

### Where the picture breaks

> [!picture] Where the necklace differs
> The program fixes a direction.
>
> | The picture says | What to remember |
> |---|---|
> | a necklace can be flipped over | rotations only, not reversals |
> | beads have no order | letters are compared |
> | blocks are chosen by eye | the split is unique |
> | a necklace has no seam | doubling the string handles the wrap |

### Mistakes and misconceptions

> [!watch] Accepting equality in the word test
> `abab` turned by two places is `abab` again. If your test asks whether the word is **at most** as large as its rotations, it passes as a Lyndon word. It must be strictly smaller than all of them. `abab` splits into `ab`, `ab`.

> [!watch] Cutting by the wrong length
> At the end of `ababab`, `j = 6` and `k = 4`. The period is `j - k = 2`, so three factors `ab` come out. If you cut pieces of length `k`, the first factor is `abab`, which is no Lyndon word.

> [!watch] Taking the last factor of the doubled string
> For the smallest rotation of `ba`, Duval runs over `baba` with the factors `b`, `ab`, `a`. The last one starts at 3, outside the first copy, and is only a cut-off piece. Take the last factor that **starts** in the first half: position 1, rotation `ab`.

> [!watch] Treating a mirror image as a rotation
> `abc` can be turned into `bca` and `cab`, but never into `cba`. As necklaces, `abc` and `acb` are different. If the statement also allows flipping, compute the smallest rotation of the word and of its reverse, and take the smaller one.

> [!watch] Signed characters
> A byte such as 0xE9 is stored in a `char` as -23 on many machines, so it counts as smaller than `a`. The factors come out in a different order than the judge expects. Compare as `unsigned char`.

> [!watch] Choosing a size whose output does not fit
> A De Bruijn sequence for ten digits and length `n` has 10^n digits. For `n = 6` that is a million, for `n = 9` a billion. The recursion is only `n` deep and harmless; the output is what limits you. Compute its length before you start.

> [!watch] Trusting a construction without a test
> A greedy construction may work for length 2 and miss one word at length 4. The sample shows only the small case. Write a checker that collects all windows and counts the different ones, and run it on all small sizes.

### Check yourself

**1. Predict.** Factors of `cba`.

<details class="answer">
<summary>Decreasing</summary>

`c`, `b`, `a`. Each letter is smaller than the one before, so nothing can be joined.

</details>

**2. True or false.** Every Lyndon word of length above 1 ends with a letter larger than its first.

<details class="answer">
<summary>Suffix</summary>

True. Otherwise the last letter alone would be a suffix that is not larger than the whole word.

</details>

**3. Find the bug.** `while (j < n && s[k] < s[j])`

<details class="answer">
<summary>Equal letters</summary>

The equal case is missing, so a repetition such as `abab` ends after two letters. The condition must be `s[k] <= s[j]`.

</details>

**4. What changes if....** the smallest rotation start is needed, not the string?

<details class="answer">
<summary>Index</summary>

Return the start position instead of the string. The algorithm on the doubled word knows it anyway; cutting out the string is only the last step.

</details>

**5. Compute by hand.** De Bruijn sequence for two digits, length 2.

<details class="answer">
<summary>Words 0, 01, 1</summary>

`0011`. Read in a circle, it contains 00, 01, 11 and 10.

</details>

**6. Explain it back.** Why is the factorisation non-increasing?

<details class="answer">
<summary>Merge</summary>

Two words in increasing order would merge into one Lyndon word.

</details>

**7. Cost.** Duval on `10^6` letters?

<details class="answer">
<summary>Linear</summary>

A few million comparisons. Duval's algorithm looks at each letter only a few times, so the time is linear.

</details>

### Worked example: a longer factorisation

Duval on `cbabbaba`. The scan starting at `c` meets the smaller `b` immediately, so `c` is a factor. Starting at `b`, the next letter `a` is smaller, so `b` is a factor. Starting at `a`: `b` is larger than `a`, so the open word becomes `ab`; the next `b` is larger than the letter at `k`, which is `a`, so it becomes `abb`; then `a` equals the letter at `k`, continuing the repetition; `b` equals the next; and `a` is smaller than `b`. The complete copy `abb` is cut off. Scanning restarts at the remaining `aba`, which yields `ab` and then `a`. The factors are `c`, `b`, `abb`, `ab`, `a`, never increasing.

### Worked example: de Bruijn for three letters

With digits 0, 1, 2 and words of length 2, the Lyndon words whose length divides 2, in order, are `0`, `01`, `02`, `1`, `12`, `2`. Joined they read `001021122`, nine letters for nine words. Reading it cyclically, the windows are 00, 01, 10, 02, 21, 11, 12, 22, 20, each exactly once.

### A construction habit

When a statement says "print any string such that", look for a tiny alphabet first, often two or three letters suffice. Then search all short strings by brute force, print the valid ones for small lengths, and look for the pattern. Lyndon words, Thue–Morse and simple periodic blocks cover a surprising share of what appears.

### Change one thing

Find the largest rotation instead. Predict. Reverse the letter order and apply the same method, then take care with ties between a word and its prefix.

### Variants and extensions

- **Smallest suffix.** It is the last factor of the Lyndon factorisation ([[STR-05.03]]).
- **All words of length `n` in one string.** Walk an Euler circuit in the graph of words of length `n − 1` ([[GR-09.03]]).
- **How many necklaces?** Burnside's lemma counts them ([[CMB-04.04]]).
- **Strings with special habits.** Thue–Morse (0110 1001 …) never contains the same block three times in a row. Fibonacci words (01001010…) have many repetitions. Both are good test inputs.

### What to practise next

- Factorise a short word by hand.
- Generate a de Bruijn sequence for k = 2, n = 3.
- Continue with FFT matching.

### Quick recap

- Lyndon words are smaller than their suffixes.
- Unique non-increasing split.
- Duval is linear.
- Check every construction.
