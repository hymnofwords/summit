---
id: STR-02.01
title: "Polynomial hashing: base, modulus and collisions"
level: L4
hard: false
prereqs: [LNG-18]
cues: ["compare many substrings", "polynomial hash", "anti-hash test", "collision probability", "double hashing"]
---

> [!story]
> You have a text of 200,000 letters. Then 200,000 questions arrive. Each one asks whether two stretches of the text are the same. Comparing letter by letter can take 100,000 steps for one question. That is 2 · 10¹⁰ steps in total, far past a one-second limit of about 10⁸.

The letters do not change. Only the question changes. So the useful move is to prepare something once, and then answer every question from the preparation.

### The picture

> [!picture] Fingerprints
> A police officer does not compare two whole people, limb by limb. The officer compares two fingerprints. Different prints prove that the people differ. Equal prints are very strong evidence that they match.
>
> | In the police file | In hashing |
> |---|---|
> | a person | a piece of text |
> | taking the fingerprint | computing one number from the letters |
> | prints differ | the pieces are certainly different |
> | prints agree | the pieces are almost certainly equal |
> | a forger who copies a print | an attacker who builds two texts with one hash |

The last row matters. Real fingerprints are hard to forge. A badly chosen hash is easy to forge, and contest judges contain tests that do exactly that.

### Where the picture breaks

A real fingerprint is taken from one person only. Our hash of a long piece is assembled from prints of prefixes, without reading the piece again. Also, there are far more texts than numbers, so some different texts must share a print. The only question is how likely that is for the texts we meet.

### The idea in plain words

Read the string as one long number written in some base. Each letter is a digit. That number is huge, so keep only its remainder after dividing by a large number called the modulus. Save the remainder for every prefix. The remainder for any piece in the middle can then be rebuilt from two saved values.

The number you get is called a **polynomial hash**. A *hash* is a short number computed from longer data. It is polynomial because the letters are the coefficients of a polynomial, evaluated at the base.

### A tiny example by hand

Take the word `banana`. Give the letters the values a = 1, b = 2, up to n = 14. Use base 10 and modulus 97. These are toy choices, picked so that you can check each row.

{{trace: STR-02/01.trace.md}}

Look at one row. The third letter is `n`. The saved value before it is 21. Multiply by 10, which shifts every earlier digit one place to the left, and add 14. You get 224, and 224 leaves remainder 30 after dividing by 97.

The column of powers holds 10, 10², 10³ and so on, each reduced by 97. You will need those in a moment.

Now find the hash of `nan`, which starts at index 2. The prefix of length 5 is `banan`, with hash 17. The prefix of length 2 is `ba`, with hash 21. The part `ba` sits three places too high inside `banan`. So multiply it by the power for length 3, which is 30. Then subtract:

$$17 - 21 \cdot 30 = -613 \equiv 66 \pmod{97}$$

Compute `nan` directly to check it: the digits are 14, 1, 14, so the value is 1400 + 10 + 14 = 1424, and 1424 leaves remainder 66. The two routes agree.

![The word banana with the prefix of length five and the prefix of length two marked, and the subtraction formula below.](img/01.svg)

> [!pause] What is the hash of `ana` starting at index 1? Use the table and predict before opening the answer.
> <details class="answer">
> <summary>Answer</summary>
>
> The prefix of length 4 has hash 10 and the prefix of length 1 has hash 2. So the result is 10 − 2 · 30 = −50, which is 47 modulo 97. The direct value of the digits 1, 14, 1 is 241, and 241 also leaves 47.
>
> </details>

### The precise version

Let the string be s with n characters, indexed from 0. Choose a base B and a modulus M. Let v(c) be the value of character c. The hash of s is

$$H(s) = \big(v(s_0)B^{n-1} + v(s_1)B^{n-2} + \dots + v(s_{n-1})\big) \bmod M$$

In words: the first character gets the highest power of the base.

Keep two arrays of length n + 1:

1. `pre[0] = 0`, and `pre[i+1] = (pre[i] · B + v(s[i])) mod M`.
2. `pw[0] = 1`, and `pw[i+1] = pw[i] · B mod M`.

The hash of the piece with start l and length len is

$$(\text{pre}[l+len] - \text{pre}[l] \cdot \text{pw}[len]) \bmod M$$

In words: take the longer prefix and cancel the part before the piece, after shifting it up to the right height.

### Why it works

The idea in one breath: a prefix hash is a number written in base B, and cutting a number's leading digits means subtracting them at their height.

Write the first l + len characters as one number. It splits into two groups. The first l characters are followed by len more digit positions, so their total is the value of the first prefix multiplied by B to the power len. The last len characters form exactly the number for the piece. So

$$\text{pre}[l+len] \equiv \text{pre}[l] \cdot B^{len} + H(\text{piece}) \pmod M$$

Remainders respect addition, subtraction and multiplication, so this equation can be rearranged modulo M. That gives the formula. The check above with `nan` is this same equation on real numbers.

Two equal pieces produce the same digits, so their hashes are equal. There is no doubt in that direction. The other direction can fail. When two different strings have the same hash, we call it a **collision**.

### How likely is a collision?

Here is a promise you can prove. Take two **different** strings of the same length L. Their difference, as a polynomial in the base, is not the zero polynomial and has degree at most L − 1. When M is prime, a nonzero polynomial of degree d has at most d roots modulo M. So at most L − 1 bases out of M make them collide.

If B is picked at random, the chance of a collision for this one pair is at most (L − 1) / M. The randomness is in your choice of base, so the test author cannot plan for it.

Now count your comparisons. If you make q comparisons, the chance that any one of them goes wrong is at most q times that bound. With M = 2⁶¹ − 1, length 10⁶ and 10⁶ comparisons, the bound is below one in a million.

### The birthday trap

A different danger appears when you throw many hashes into one set and look for any two that agree. With k hashes there are about k² / 2 pairs, and each pair gets its own chance. This is the **birthday paradox**: in a room of 23 people, two probably share a birthday, although there are 365 days.

| Hashes compared all against all | Modulus about 10⁹ | Modulus about 2⁶¹ |
|---|---|---|
| 10⁴ | about 5% chance of a false match | about 2 in 10¹¹ |
| 10⁵ | about 99% | about 2 in 10⁹ |
| 10⁶ | practically certain | about 2 in 10⁷ |

The table uses the usual approximation 1 − e^(−k²/2M), which treats hashes as random. The program `birthday.cpp` shows it in action. With a modulus of about one million, random eight-letter words collided after 242, 1715, 1137, 1455 and 984 strings. All of these are near the square root of the modulus, not near the modulus itself.

### Choosing the base and the modulus

Follow these rules.

1. **The modulus is large and prime.** The Mersenne prime 2⁶¹ − 1 is a good default. A *Mersenne* prime is one less than a power of two, which makes the remainder cheap to compute.
2. **The base is larger than the alphabet.** With a base of 26 or less and letter values that reach 26, two short strings can give the same number without any modulus at all.
3. **No letter has value 0.** If `a` were 0, then `a`, `aa` and `aaa` would all hash to 0. The code adds 1 to every character code.
4. **The base is random at runtime.** Pick it once per run and use it for every string, or hashes from different strings cannot be compared.

### Double hashing

**Double hashing** means keeping two hashes with different bases and moduli, and calling two pieces equal only when both agree. With two moduli near 10⁹, one mistake needs two failures at once. That is roughly as safe as one modulus near 10¹⁸. It costs two sets of arrays and twice the arithmetic. One 61-bit modulus gives the same strength with less code.

### Anti-hash tests

An **anti-hash test** is input built to force collisions. The popular target is hashing modulo 2⁶⁴, where you let unsigned overflow do the remainder for you. The strings of the **Thue–Morse sequence** break it. Start with `a`. At each step append a copy of what you have, with `a` and `b` swapped. You get `a`, `ab`, `abba`, `abbabaab`.

The program `anti.cpp` hashes such a string and its swapped copy modulo 2⁶⁴. With bases 131 and 1000003 they differ up to length 512. At length 1024 and beyond they collide for both. For any odd base, length 2048 is already enough. Changing the base does not help, because the weakness is the modulus.

A fixed base and fixed prime are also attackable. The attacker runs the birthday search above against your constants. A random base removes that option.

### What it costs

Preparation is one pass: O(n) time and two arrays of n + 1 numbers. For n = 10⁶ that is about 16 MB. Each piece hash is O(1).

The numbers matter. Two values below 2⁶¹ multiply to about 2¹²², which does not fit in 64 bits. The code uses the 128-bit type `__uint128_t` for the product. It then folds the high bits back down, using the fact that 2⁶¹ leaves remainder 1.

With a modulus near 10⁹, the product of two values is below 10¹⁸. That fits in a `long long`.

### C++20 code

The teaching version uses one small modulus and a fixed base, so that you can print and check values.

{{code: STR-02/teach01.cpp}}

`prefix` holds the saved hashes. `power` holds the powers. In `hash_of`, the older part is shifted up and removed. The `+ MOD` keeps the result from going negative, because C++ `%` keeps the sign of the left side. The program prints 1679124 for both copies of `ana` and a different number for `nan`.

The contest version packs the same work into a small structure.

{{code: STR-02/hash.hpp region=hasher}}

Read it in three parts. `mul` is the safe multiplication. `base` creates one random base the first time it is asked, and returns the same one afterwards. The constructor fills both arrays, and `get` applies the formula.

### A bigger example

#### Example problem E1 · Repeated shelf codes

A depot holds 100,000 parcels. Each carries a code of exactly 100 letters. Report whether any two codes are identical.

**First thought.** Compare every pair. That is 5 · 10⁹ pairs, each up to 100 letters. Too slow.

**Second thought.** Sort the codes, then compare neighbours. This works and is exact. It costs about 100,000 · 17 comparisons of 100 letters, which is fine. Keep it in mind: sorting is often the honest answer.

**With hashing.** Hash each code once, 10⁷ letter steps in total. Insert the numbers into a set and report a repeat.

**Is it safe?** This is an all-against-all test, so the birthday trap applies. With a modulus near 10⁹ and an ideal hash, the chance of a false report is about 99%. With 2⁶¹ − 1 it is about 2 · 10⁻⁹ by the same estimate. The guaranteed bound, using (L − 1) / M for each of the 5 · 10⁹ pairs, is about 2 · 10⁻⁷. Either way, use the large modulus.

**Change the question.** If the answer must be certain, verify each hash match by comparing the two codes. A match is then real, and a false match costs one extra comparison.

### Variants and extensions

**Rolling window.** To hash every window of length m, you can update one number as the window moves. Multiply by B, add the new character, and subtract the old character times B^m. This needs no prefix array. It is the heart of the **Rabin–Karp** search: hash the pattern once, then compare it with every window.

**Order of powers.** Some books give the first character the lowest power. Then pieces from different positions carry different powers of B, and you must divide by B^l. Division modulo M needs a modular inverse. The order used here avoids that.

**Hashing other things.** The same method works on lists of numbers. Shift every value to be positive, and use a base above the largest value or a large random base.

> [!booknote] Notation in the books
> CPH and GCP call the base A and the modulus B, and save `h[k]` for the prefix ending at index k. CP4 gives index i the power pⁱ. PAPS indexes strings from 1. The idea is identical.

### Mistakes and misconceptions

> [!watch] Letter value zero
> Using `c - 'a'` maps `a` to 0. Then `a` and `aa` collide. Use `c - 'a' + 1` or the character code plus one.

> [!watch] A negative remainder
> `(pre[r] - pre[l] * pw[len]) % MOD` can be negative in C++. Test with pieces near the end of a long string. Add MOD before the final remainder.

> [!watch] Overflow before the remainder
> With a modulus near 10¹⁸, `a * b % MOD` in `long long` overflows silently. Use a 128-bit product.

> [!watch] Comparing hashes without the lengths
> A hash says something about pieces of **equal** length only. If the letter values may be 0, `a` and `aa` even have the same hash, 0. And in a table of all pieces, a short one can meet a long one by chance. Compare the lengths first, or store the pair (length, hash).

> [!watch] A new base for every string
> A random base protects you. But if each string gets its own, `banana` has two different hashes, and equal strings are reported as different. Choose the base once at the start of the program, and use it for all strings, prefixes and patterns.

> [!watch] Trusting overflow as the modulus
> Letting `unsigned long long` overflow is hashing modulo 2^64, and it looks free. But there are two different strings of 1,024 letters, built from the Thue–Morse sequence, with the same hash for **every** odd base. Judges have this test. Use a large prime such as `2^61 - 1`.

> [!watch] Calling a match a proof
> With base 31 and modulus 101, `ab` and `dj` both have the hash 33. Large moduli make such pairs rare, but they still exist: there are more strings than hash values. If a wrong "equal" is not acceptable, compare the letters after a match, or use the prefix function, which makes no such mistake.

### Check yourself

**1. True or false: different hashes prove different strings.**

<details class="answer">
<summary>Answer</summary>

True. Equal strings always give equal hashes, so a difference can only come from different strings.

</details>

**2. With base 10 and modulus 97, what goes wrong if the letter values are 0 to 25?**

<details class="answer">
<summary>Answer</summary>

`a` has value 0. The strings `a`, `aa` and `aaaa` all hash to 0.

</details>

**3. Why does the formula multiply the older prefix by a power of the base?**

<details class="answer">
<summary>Answer</summary>

Inside the longer prefix, the older characters sit len places higher. Multiplying puts the shorter prefix at the same height before subtracting.

</details>

**4. You compare one pattern with 10⁵ windows, modulus 2⁶¹ − 1. Is the birthday table the right tool?**

<details class="answer">
<summary>Answer</summary>

No. This is one against many, so the chance grows with 10⁵, not with its square. Use q · (L − 1) / M.

</details>

**5. Find the bug: a program hashes with base** `rand() % 100 + 1` **and modulus 10⁹ + 7.**

<details class="answer">
<summary>Answer</summary>

The base can be as small as 1, and it has only 100 choices. With base 1 the hash is the sum of the letters, so any anagram collides.

</details>

**6. What changes if the alphabet has 1000 symbols?**

<details class="answer">
<summary>Answer</summary>

Values run from 1 to 1000, so the base must exceed 1000. A random base in a range starting at 1000 does this, and the arrays and formula stay the same.

</details>

### Change one thing

In the hand example, change the last letter of `banana` to `n`. Predict which rows of the table change. Only the last row changes, because earlier prefixes never see that letter. This is why appending a letter is cheap, while editing the first letter would change every saved value.
