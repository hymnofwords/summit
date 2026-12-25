---
id: CMB-06.04
title: "Necklaces and Lyndon words"
level: L6
hard: false
prereqs: [CMB-06.03]
cues: ["necklace", "Lyndon word", "FKM algorithm", "de Bruijn sequence", "Duval factorisation", "minimal rotation", "count necklaces"]
---

> [!story] Beads on a ring
> A jeweller strings black and white beads into closed rings. Turning a ring does not make a new design, so the catalogue must hold one picture per ring, not one per starting bead.
>
> While arranging the catalogue the jeweller notices something odd: reading certain entries one after another spells out every possible short pattern exactly once.

A **necklace** is the smallest rotation of a string; a **Lyndon word** is one strictly smaller than all its other rotations. The **FKM** algorithm lists them in order, and their concatenation is a **de Bruijn sequence**.

### The picture: two rings of four beads

> [!picture] Beads on a ring
> Among all the ways of reading a ring, keep the alphabetically first.
>
> | At the bench | In the program |
> |---|---|
> | a ring | a class of rotations |
> | its catalogue picture | the smallest rotation |
> | a ring with no repeating motif | a Lyndon word |
> | a motif repeated | a periodic necklace |
> | pictures read in a row | a de Bruijn sequence |

![One entry per ring.](img/necklace.svg)

### The idea in plain words

Build strings letter by letter, remembering the length `p` of the longest Lyndon prefix. Either copy the letter `p` places back, keeping `p`, or choose a larger letter, which makes the whole prefix a new Lyndon word.

### A tiny example by hand

Binary words of length 4.

> [!pause] Before the table: predict
> How many necklaces?

> [!pause] Predict first
> Is `0101` a Lyndon word?

<details class="answer">
<summary>Then check</summary>

No. It equals one of its own rotations; it is the Lyndon word `01` twice.

</details>

{{trace: CMB-06/necklace.trace.md}}

Six: `0000, 0001, 0011, 0101, 0111, 1111`.

### The precise version

Position `t` receives `a[t-p]` with the same `p`, or any larger letter with `p = t`. At `t > n` the word is a necklace exactly when `n` is divisible by `p`, and then `a[1..p]` is a Lyndon word to append.

{{code: CMB-06/necklace.teach.cpp region=solve}}

Rules to remember:

1. **Never choose a letter smaller than a[t-p].**
2. **A larger letter resets p to t.**
3. **Accept only when p divides n.**
4. **Append the prefix of length p, not the whole word.**

### Why it works

**In one breath.** Every prefix that can still grow into a necklace is a power of a Lyndon word plus part of one more copy, and the two branches preserve that shape.

**In more detail.** Call a string a prenecklace if it is a prefix of some necklace. A prenecklace of length `t - 1` has the form of a Lyndon word of length `p` repeated, cut off somewhere. To extend it, a letter smaller than the one `p` places back would create a rotation smaller than the string, so it is forbidden. The equal letter continues the repetition. A larger letter breaks the repetition upwards, and the whole new string is then strictly smaller than all its rotations, a Lyndon word of length `t`. Finished strings are necklaces when the repetition closes exactly, that is when `p` divides `n`.

**Check on the tiny example.** In the table, `0010` has `p = 3`, which does not divide 4: its rotation `0001` is smaller. ✓

### What it costs

Time proportional to the number of strings produced, about `k^n / n` necklaces, times a small constant amortised. The de Bruijn sequence has length exactly `k^n`.

### Example problem E1: one of each ring

> **Problem.** Print the number of necklaces of length `n` over `k` letters, the necklaces in order, and the de Bruijn sequence.
>
> Limits: `n ≤ 10` for two letters, `n ≤ 6` for up to four, in the tests.
>
> Example: `k = 1` gives the single word of zeros.

**Plan.** One recursion.

**Testing.** Compared with checking every rotation of every string.

**Contest version.**

{{code: CMB-06/necklace.contest.cpp region=snippet}}

### Counting them

Rotating by `r` places fixes a string exactly when the string repeats with period `gcd(r, n)`, so it fixes `k^gcd(r, n)` strings. Burnside's lemma says the number of necklaces is the average number of fixed strings:

`necklaces(n, k) = (1/n) · sum over d dividing n of phi(d) · k^(n/d)`

For `n = 4`, `k = 2`: `(16 + 4 + 2·2) / 4 = 6`. The number of Lyndon words of length `n` uses the Möbius function instead:

`lyndon(n, k) = (1/n) · sum over d dividing n of mu(d) · k^(n/d)`

For the same values it is `(16 - 4) / 4 = 3`. Every string of length `n` is a rotation of a unique Lyndon word repeated, which gives `k^n = sum over d of d · lyndon(d, k)`, and inverting that yields the formula. These two formulas answer the counting questions for `n` far beyond what listing can reach.

### The de Bruijn sequence

A cyclic string of length `k^n` in which every word of length `n` appears exactly once. For `n = 4`, `k = 2`, joining the Lyndon words whose length divides 4 gives

`0 · 0001 · 0011 · 01 · 0111 · 1 = 0000100110101111`

which has length 16 and contains each of the 16 four-bit words once when read around. It is the shortest possible, and also the lexicographically smallest. The other standard construction is an Euler circuit: take the words of length `n - 1` as vertices and one edge per letter; each edge is a word of length `n`, and every vertex has equal in- and out-degree. That view is better when some words are forbidden or the alphabet is not a simple range.

The typical problem: a lock opens as soon as the last `n` digits typed are correct. Typing the de Bruijn sequence, then repeating its first `n - 1` symbols to unroll the cycle, tries every code with `k^n + n - 1` key presses instead of `n · k^n`.

### Lyndon factorisation

Every string splits uniquely into Lyndon words in non-increasing order. For `cbabaab` it is `c, b, ab, aab`. **Duval's algorithm** finds it in linear time with three indices: extend while the current character is at least the one a period back, resetting the period when it is strictly larger, and emit whole copies of the period when it is smaller. It is the same case analysis as FKM, run over a given string instead of choosing letters.

Running Duval over the string written twice gives the **smallest rotation**: the answer starts at the last factor beginning in the first half. That is the tool for comparing two rings, or for putting many rings into canonical form before counting distinct ones.

### When to use which

To test whether two strings are rotations of each other, search for one inside the other doubled, or compare their smallest rotations. To count rings, use Burnside. To list them, use FKM. To cover every short pattern in one string, use the de Bruijn sequence. To cut a given string into its Lyndon pieces, or to find its smallest rotation or suffix structure, use Duval.

### Symmetry beyond rotation

If a ring may also be flipped over, the classes are **bracelets**: fewer than necklaces once `n` is large. Burnside still works; the reflections add their own fixed strings, `k^ceil(n/2)` for each axis through beads when `n` is odd. To list bracelets, generate necklaces and keep those not larger than the smallest rotation of their reverse.

### Worked example: from one word to the next

Duval's method lists all Lyndon words up to length `n` in dictionary order, and it needs only the last word. To get the next one:

1. Repeat the word until it has length `n`.
2. Remove all largest letters from the end.
3. Raise the last letter that is left by one.

For `n = 4` and the letters 0 and 1, start with `0`:

- `0` becomes `0000`, nothing to remove, raise: `0001`.
- `0001`: remove the 1, raise: `001`.
- `001` becomes `0010`, raise: `0011`.
- `0011`: remove both 1s, raise the 0: `01`.
- `01` becomes `0101`, remove, raise: `011`.
- `011` becomes `0110`, raise: `0111`.
- `0111`: remove three, raise: `1`. After that nothing is left, so the list is complete.

Now keep only the words whose length divides 4, and write them one after the other: `0 · 0001 · 0011 · 01 · 0111 · 1`. That gives `0000100110101111`, 16 digits. Read as a ring, it contains each of the 16 words of length 4 exactly once. ✓

**What is it good for?** A door lock accepts a code of four digits and only looks at the last four that were typed. Trying all codes singly takes 40,000 key presses. With this ring for ten digits it takes 10,003.

### Where the picture breaks

> [!picture] Where the bench differs
> Strings have a written start; rings do not.
>
> | The picture says | What to remember |
> |---|---|
> | a ring can be turned over | that gives bracelets, a smaller family |
> | beads are counted by eye | the formula needs divisors and phi |
> | the catalogue is browsed freely | the order produced is strictly alphabetical |
> | a ring is closed | the de Bruijn string must be unrolled by n minus 1 symbols |

### Mistakes and misconceptions

> [!watch] Accepting every finished word
> The search also reaches `0010` with `p = 3`. Its rotation `0001` is smaller, so it is not a necklace. Count a word only if `p` divides `n`; here 4 is not divisible by 3.

> [!watch] Appending the whole word to the sequence
> For length 4, `0101` consists of the Lyndon word `01` twice. In the De Bruijn sequence you append only `01`. If you append all four letters, and `0000` and `1111` in full, the sequence has 24 letters instead of 16.

> [!watch] Calling a repeated word a Lyndon word
> `0101` turned by two is `0101` again. A Lyndon word must be **strictly** smaller than all its rotations. Test `p == n`, not only "p divides n".

> [!watch] A slip of one in the index
> The method reads `a[t - p]`, and at the first letter that is `a[0]`. The array begins with a pretend 0 there, and the word starts at 1. If you store the word from 0, you compare with the wrong letter, and words are missing.

> [!watch] Forgetting that the sequence is a ring
> In `0011` the word `10` appears only when you read from the end to the beginning. If the task wants a plain string that contains all words, append the first `n - 1` letters: `00110`.

> [!watch] Ordinary division by `n` after the remainder
> The sum of Burnside's formula is divisible by `n`, but its remainder is not. `16 % 7 = 2`, and `2 / 4` is 0. Multiply by the inverse of `n`. If the modulus and `n` share a factor, work modulo `n · mod` and divide exactly.

> [!watch] Taking necklaces for bracelets
> For six binary beads there are 14 necklaces and 13 bracelets: `001011` and its mirror image are two necklaces but one bracelet. If the ring may be turned over, compare with the reverse as well.

### Check yourself

**1. Predict.** Necklaces of length 3 over two letters.

<details class="answer">
<summary>List them</summary>

Four: `000, 001, 011, 111`.

</details>

**2. True or false.** Every Lyndon word is a necklace.

<details class="answer">
<summary>Definitions</summary>

True. It is the smallest among its rotations, which is what a necklace needs. The reverse is false: `0101`.

</details>

**3. Find the bug.** `for (int c = a[t - p]; c < k; ++c)` in the second branch.

<details class="answer">
<summary>Start</summary>

The second branch is for **larger** letters, so it must start at `a[t - p] + 1`. As written, the equal letter is used twice.

</details>

**4. What changes if....** `n` is prime?

<details class="answer">
<summary>Divisors</summary>

Then a necklace that repeats can only consist of one letter, since the period must divide `n`. So there are the Lyndon words plus `k` constant ones.

</details>

**5. Compute by hand.** Lyndon words of length 3 over two letters.

<details class="answer">
<summary>Formula</summary>

`(8 - 2)/3 = 2`.

</details>

**6. Explain it back.** Why is the de Bruijn length k to the n?

<details class="answer">
<summary>Each start</summary>

Each of the `k^n` words begins at exactly one place of the ring, so the ring has `k^n` places.

</details>

**7. Cost.** Testing all rotations of every string for n = 20?

<details class="answer">
<summary>Product</summary>

About 20 million comparisons of length 20, versus about 50 thousand outputs with FKM.

</details>

### A second worked example: the smallest rotation

Which rotation of `cab` comes first? Write the string twice, `cabcab`. Duval's factorisation gives `c`, then `abc`, then `ab`. The last factor that begins inside the first half starts at position 1, so the smallest rotation is `abc`. Checking by hand, the rotations are `cab`, `abc` and `bca`, and `abc` is indeed first.

For a short string, trying all rotations is `O(n^2)` and perfectly adequate. For a string of length `10^6`, the linear method is required.

### Common shapes of problems

Counting designs on a ring asks for Burnside. Printing the shortest key sequence that opens any lock asks for de Bruijn. Deciding whether two cyclic strings match asks for canonical rotations. Splitting a string into pieces that are each smaller than their suffixes asks for Lyndon factorisation. Recognising which of the four is being asked saves the time of building the wrong machine.

### Change one thing

Forbid two adjacent ones around the ring. Predict. Count with a transfer matrix for each period and average by Burnside.

### Variants and extensions

- **Bracelets.** If a necklace may also be turned over, keep only those that are not larger than their mirror image.
- **De Bruijn sequences by Euler circuits.** The same sequences come from walking every edge of a graph of words once ([[GR-09.03]]).
- **Factorisation.** Duval's algorithm cuts any string into Lyndon words that do not increase ([[STR-05.03]]).
- **Counting only.** If you need the number and not the list, use Burnside's lemma ([[CMB-04.04]]).

### What to practise next

- Run the recursion for length 4 by hand.
- Check the sequence contains all words.
- Then take the practice pack.

### Quick recap

- Smallest rotation is the label.
- Track the period p.
- p divides n.
- Joined prefixes give de Bruijn.
