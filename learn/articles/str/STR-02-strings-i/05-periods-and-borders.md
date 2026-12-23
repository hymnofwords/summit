---
id: STR-02.05
title: "Periods and borders"
level: L4
hard: false
prereqs: [STR-02.04]
cues: ["smallest period", "border", "string built by repeating a block", "power string", "rotations that look the same"]
---

> [!story]
> A machine printed a long banner by repeating one short stamp. The ends may be cut off. You see only the result, `abaababaaba`, and want the narrowest stamp that could have produced it.

The first idea is to try every width p, and check each position against the one p places later. That is O(n²) for a string of length n. With 200,000 characters it is about 2 · 10¹⁰ checks. The prefix function from [[STR-02.03]] already holds the answer.

### The picture

> [!picture] A strip of wallpaper
> A wallpaper pattern repeats. Hold a second copy of the strip over the first and slide it sideways. When you have slid by exactly one repeat, the parts that overlap look identical.
>
> | With the wallpaper | In the string |
> |---|---|
> | width of one repeat | a period p |
> | sliding the copy by that width | comparing s[i] with s[i + p] |
> | the overlapping part | the pieces of length n − p |
> | left edge of one equals right edge of the other | a border of length n − p |

### Two periods at once

A string has periods 3 and 5. Must it also have period 1, the greatest common divisor? With 6 letters not yet: `abaaba` repeats after 3, and its first letter equals its last, so 5 is a period too.

With 7 letters it must. The period 3 links places 0, 3, 6, and 1, 4, and 2, 5. The period 5 links 0 with 5 and 1 with 6. So all places are linked to each other, and all letters are equal.

The general rule: periods p and q force the period gcd(p, q) as soon as the length is at least p + q − gcd(p, q). Here 3 + 5 − 1 = 7. ✓

### Where the picture breaks

Wallpaper is assumed to repeat before you look at it. A string may have no period shorter than itself. Also, the last repeat of a string may be cut off part way, which a shop would not sell.

### The idea in plain words

A **period** of a string is a shift p after which every character equals the one p places earlier. A **border** is a piece that is both a beginning and an end. These are the same fact seen two ways: the string has period p exactly when it has a border of length n − p. So the longest border gives the smallest period.

### A tiny example by hand

The banner is `abaababaaba`, with 11 letters. Its borders are found by following the prefix function from the last position.

{{trace: STR-02/05.trace.md}}

The longest border has 6 letters, so the smallest period is 11 − 6 = 5. The stamp is `abaab`. Print it repeatedly and you get `abaababaaba`, cut off after 11 letters.

![The string abaababaaba and its border abaaba shifted five places to the right, lining up with the end.](img/05.svg)

> [!pause] The table lists periods 5, 8 and 10. Is 11 also a period?
> <details class="answer">
> <summary>Answer</summary>
>
> Yes. With p = n there are no pairs s[i], s[i + p] to disagree. It matches the empty border. Every string has period n.
>
> </details>

### The precise version

Let s have length n ≥ 1, and let 1 ≤ p ≤ n. Then p is a **period** if `s[i] = s[i + p]` for every i with i + p < n.

A length b with 0 ≤ b < n is a **border** if `s[0..b−1] = s[n−b..n−1]`.

**Recipe.**

1. Compute the prefix function `pi`.
2. The borders are `pi[n−1]`, then `pi[pi[n−1]−1]`, and so on until 0.
3. The periods are n − b for each border b, plus n itself.
4. The smallest period is `n − pi[n−1]`.
5. The string is a whole number of copies of a shorter block exactly when that p is less than n and divides n.

### Why it works

**The two facts are one.** A border of length b says `s[i] = s[n − b + i]` for all i from 0 to b − 1. Put p = n − b. This reads `s[i] = s[i + p]` for all i with i + p < n. The definition of period is word for word the same list of equalities. So each implies the other.

**Following the chain.** The lesson on [[STR-02.03]] showed that repeating `pi` lists every border from longest to shortest. So the periods come out from smallest to largest.

**The whole-copies rule.** Let p be the smallest period. If p divides n, then cutting s into blocks of length p gives equal blocks, because each letter equals the one a block earlier.

For the other direction, suppose s is made of copies of a block of length d, with d < n. Then d is a period. Also d ≤ n/2, and p ≤ d. So p + d ≤ n. The periodicity lemma below then says that gcd(p, d) is a period. It cannot be smaller than p, so it equals p. So p divides d, and d divides n. Therefore p divides n.

**The periodicity lemma** of Fine and Wilf: if p and q are periods and `p + q − gcd(p, q) ≤ n`, then gcd(p, q) is also a period. We use it here without proof. It needs the length condition: `aabaa` has periods 3 and 4, but 3 + 4 − 1 = 6 is more than 5, and 1 is not a period.

Here is the idea behind the lemma, for the easier case p + q ≤ n with p < q. Take a position i. If i + q < n, compare with s[i + q] and step back by p. Otherwise step back by p first and then forward by q. Either way you reach position i + q − p with the same letter. So q − p is also a period, and repeating this subtraction is Euclid's method for the gcd.

### What it costs

One prefix function, O(n) time and memory. Listing all borders walks a chain that gets shorter each time, so it is at most n steps.

To test many different widths, the direct check costs O(n) per width. Testing only divisors of n costs O(n) times the number of divisors, which for n = 200,000 is small. The prefix function beats both, because one value answers every width.

### C++20 code

The teaching program prints borders, periods and the whole-copy block for four strings.

{{code: STR-02/teach05.cpp}}

It shows `abcabcabcab` with borders 8, 5 and 2, and periods 3, 6, 9 and 11. That string has 11 letters, and 3 does not divide 11, so the block is the whole string. The string `abcabcabc` has 9 letters and block 3.

The reusable functions follow the recipe.

{{code: STR-02/strings.hpp region=periods}}

`borders` returns the chain, longest first. `smallest_period` needs a non-empty string, because it reads the last value. `primitive_block` applies rule 5.

### Periods of a piece

For a substring you do not need a new prefix function. A stretch from l to r, not including r, has period k exactly when the stretch from l to r − k equals the stretch from l + k to r. That is one hash comparison, using [[STR-02.01]].

To find the smallest whole block of a piece of length L, note that the block length divides L. For each prime factor q of L, try L / q as long as the property holds. That takes only a few hash tests per query.

### A bigger example

#### Example problem E1 · The bead loop

A bracelet is a closed loop of beads, written as `rgbrgbrgb`. Turning it by one bead moves every letter one place around. How many different strings can you read from it?

**Rotations.** A turn by t gives the string that starts at position t and wraps around. There are n = 9 turns.

**When do two turns look the same?** Turn t gives the original exactly when the loop repeats every t beads, counting around the circle. Going around the circle enough times then shows that it also repeats every gcd(t, n) beads. That number divides n, so it describes whole copies of a block. So the turns that change nothing are the multiples of the smallest whole block.

**The answer.** Find the smallest block d whose copies make the whole string. The distinct readings are the first d rotations. Here `rgb` repeats three times, so d = 3 and there are 3 readings.

**Check.** The readings are `rgbrgbrgb`, `gbrgbrgbr` and `brgbrgbrg`. The next turn repeats the first.

**The trap.** Using the smallest period without the divisibility check gives the wrong count. For `aba` as a loop, the smallest period is 2. But 2 does not divide 3, and all three rotations `aba`, `baa`, `aab` differ. The block is the whole string.

### Variants

**Power strings.** Ask how many times the smallest block is repeated: n / block.

**Shortest string containing s twice.** Overlap by the longest border: length n + (n − `pi[n−1]`).

**Borders that also appear inside.** For each border length, check whether that value occurs somewhere in `pi` before the last position, or use the Z-function and require a match that does not reach the end.

**Fewest characters to append** so that s becomes at least two whole copies of a block. Let p be the smallest period. If p divides n and p < n, the answer is 0. Otherwise it is p − (n mod p). When p = n, this says: append a full second copy.

### Mistakes and misconceptions

> [!watch] Claiming the smallest period divides n
> `abaab` has smallest period 3, which does not divide 5. It is a period, not a whole-copy block.

> [!watch] Counting the complete string as a border
> Every string equals itself. If that counts as a border of length `n`, the smallest period is `n - n = 0`, and dividing by it crashes the program. A border must be shorter than the string. The prefix function already leaves out this case.

> [!watch] Taking the longest border as the period
> The period is n minus the border. For `aaaa` the border is 3 and the period is 1.

> [!watch] Taking one border for all of them
> For `abaababaaba` the last value is 6, and you may report only the period 5. But the border of 6 letters has a border of its own, with 3 letters, and that one has one of 1 letter. Follow the chain 6, 3, 1: the periods are 5, 8, 10 and 11.

> [!watch] Assuming the gcd of two periods is a period
> It needs the length condition. `aabaa` with periods 3 and 4 is the counterexample.

> [!watch] Using a rotation test on a line
> `abcab` has the period 3, although its last copy is cut off. If you turn it by 3 places, you get `ababc`, not the same word. On a circle the end meets the beginning, and there is no cut-off copy. Read whether the letters stand on a line or on a loop. For a loop, the period must divide `n`.

> [!watch] An empty string
> `pi.back()` on an empty list reads memory that does not exist. The program may crash or print a random period. If the statement allows an empty line, test the length first and decide what to print.

### Check yourself

**1. What is the smallest period of** `abcabcab`**?**

<details class="answer">
<summary>Answer</summary>

3. The longest border is `abcab`, length 5, and 8 − 5 = 3.

</details>

**2. Is** `abcabcab` **a whole number of copies of a shorter block?**

<details class="answer">
<summary>Answer</summary>

No. Its smallest period is 3, and 3 does not divide 8.

</details>

**3. A string of length 12 has borders 9, 6 and 3. List its periods.**

<details class="answer">
<summary>Answer</summary>

3, 6, 9 and 12: subtract each border from 12, and the complete length is always a period.

</details>

**4. Why does a border of length b imply period n − b?**

<details class="answer">
<summary>Answer</summary>

The border compares position `i` with position `n − b + i`. With `p = n − b`, this is the rule `s[i] = s[i + p]` of a period.

</details>

**5. How would you test whether the stretch from 10 to 30 of a long text has period 4?**

<details class="answer">
<summary>Answer</summary>

Compare the hashes of the stretch from 10 to 26 with the stretch from 14 to 30, both of length 16.

</details>

**6. In a string of length 2000 with smallest period 700, is 1400 a period?**

<details class="answer">
<summary>Answer</summary>

Yes. Twice a period is a period, since each step of 700 preserves the letter. The other periods need checking in the border chain.

</details>

### Change one thing

Remove the last letter of the banner, giving `abaababaab`. Predict the smallest period. The longest border becomes `abaab`, of length 5, so the period stays 5, and now 5 divides 10. The banner is two whole stamps.
