---
id: CMB-02.06
title: "Multinomials (arrangements with repeated letters)"
level: L4
hard: false
prereqs: [CMB-01]
cues: ["multinomial", "permutations with repeated letters", "anagrams of a word", "distinct rearrangements", "split n people into labelled groups", "grid paths in three dimensions", "expand (x+y+z)^n"]
---

> [!story] The fruit on the shelf
> A shopkeeper lines up fruit: three apples, one banana and two nectarines. Fruit of a kind look identical. How many different rows are there? If each piece were different there would be `6! = 720`. Swapping two apples changes nothing, so many of those are repeats.
>
> There are 60 rows. The same number counts the rearrangements of the word BANANA.

The **multinomial coefficient** `n! / (k1! k2! ... km!)` counts arrangements of `n` items where `k1` are alike, another `k2` are alike, and so on. It is the binomial coefficient grown to more than two kinds.

### The picture: claiming places

> [!picture] Kinds take turns choosing places
> Draw `n` empty places. The apples pick their places first. From what is left, the banana picks. The nectarines take the rest. Each full claim is one row, and each row comes from exactly one claim.
>
> | On the shelf | In the maths |
> |---|---|
> | an empty place | a position in the word |
> | the apples picking | `C(n, k1)` |
> | the banana picking from what is left | `C(n - k1, k2)` |
> | the last kind taking the rest | a factor of `1` |
> | one full claim | one arrangement |

![Six places filled for BANANA: the three As first, then B, then the two Ns.](img/places.svg)

### The idea in plain words

**Count as if all items were different, then forget the difference.** There are `n!` orders of labelled items. Each distinct row appears once for each way to shuffle identical items among themselves, `k1! k2! ... km!` times. Divide.

Alternatively, choose places for each kind in turn.

### A tiny example by hand

> [!pause] Before the table: predict
> Which choice is the biggest factor for BANANA? Does the order of the kinds change the total?

{{trace: CMB-02/multi.trace.md}}

`20 x 3 x 1 = 60`, and `720 / (6 x 1 x 2) = 60`. Choosing N first gives `C(6, 2) x C(4, 3) x C(1, 1) = 15 x 4 x 1 = 60` too.

Imagine six empty places. Three of them get an A, which can be chosen in 20 ways. Three places are left for the B, so 3 ways. The two N take what remains, without a choice.

The division tells the same story from the other side. Six different tiles would have 720 orders. In BANANA the three A can swap places without changing the word, and so can the two N. So every word was counted `6 x 2 = 12` times.

### The precise version

**Definition.** `multinomial(n; k1, ..., km) = n! / (k1! ... km!)` with `k1 + ... + km = n`.

**As binomials.** `C(n, k1) * C(n - k1, k2) * ... * C(km, km)`.

**Multinomial theorem.** The coefficient of `x1^k1 ... xm^km` in `(x1 + ... + xm)^n` is this number.

{{code: CMB-02/multi.teach.cpp region=solve}}

Rules to remember:

1. **The group sizes must add to** `n`**.**
2. **Kinds of size zero are harmless:** `0! = 1`.
3. **Under a modulus, multiply binomials** or inverse factorials; never divide residues.
4. **Groups are labelled.** Unlabelled groups of equal size need one more division.

### Why it works

**In one breath.** Every distinct row comes from exactly `k1! ... km!` orders of labelled items.

**Proof.** Label each item, so there are `n!` rows. Erasing labels maps a labelled row to an unlabelled one. Two labelled rows give the same result exactly when one is obtained from the other by shuffling labels within kinds, and there are `k1! ... km!` shuffles. Each unlabelled row therefore has that many preimages.

**As a chain of binomials.** `C(n, k1) C(n - k1, k2) = n!/(k1!(n-k1)!) * (n-k1)!/(k2!(n-k1-k2)!)`. The middle factorial cancels, and the chain ends with `n!/(k1!...km!)`.

**Check on the tiny example.** `6!/(3! 1! 2!) = 60`. ✓

### What it costs

After precomputing factorials up to `n`, one coefficient costs `O(m)`. Counting letters of a word of length `n` is `O(n)`. The exact value grows very fast: `20!/(5!)^4` is about `11.7` billion.

### Example problem E1: the shelf

> **Problem.** Count the distinct rearrangements of a word of capital letters, modulo `10^9 + 7`.
>
> Limits: length up to `10^6`.
>
> Example: `BANANA` gives `60`. `MISSISSIPPI` gives `34650`.

**Plan.** Count each letter, then multiply binomials.

**Testing.** The program was compared with a brute force that sorts the word and steps through `next_permutation`.

**Contest version,** with inverse factorials:

{{code: CMB-02/multi.contest.cpp region=snippet}}

**Cost.** `O(n)`.

### Other faces of the same number

**Grid paths in more dimensions.** Moving from `(0,0,0)` to `(a,b,c)` with unit steps is arranging `a` x-steps, `b` y-steps and `c` z-steps: `(a+b+c)! / (a! b! c!)`.

**Splitting into labelled teams.** Ten players into a red team of 5, a blue of 3 and a green of 2: `10!/(5! 3! 2!) = 2520`.

**Unlabelled teams.** Four people into two pairs with no names: `4!/(2! 2!) = 6` labelled ways, divided by `2!` for the swap of the pairs, gives `3`. Equal sizes need that extra division; different sizes do not.

**Restricted arrangements.** Words of BANANA with no two As together: arrange `BNN` in `3` ways, then choose 3 of the 4 gaps, `C(4,3) = 4`, giving `12`. This gap method is the same idea as in stars and bars.

**Forced blocks.** With the As adjacent, glue them into one letter: `AAA B N N` has `4!/2! = 12` arrangements.

### Worked example: no equal neighbours

How many words can be formed from `AABBCC` in which no two equal letters stand side by side? All words: `6! / (2·2·2) = 90`. The bad conditions are "the two As are neighbours", and the same for B and C. Glue the pairs:

- one pair glued: `5! / (2·2) = 30`, three times: 90,
- two pairs glued: `4! / 2 = 12`, three times: 36,
- all glued: `3! = 6`.

`90 - 90 + 36 - 6 = 30`. ✓

With three or more equal letters, gluing gets harder, because `AAA` can fall into the blocks `A|AA`, `AA|A`, `AAA`. Then this helps: decide for every letter into how many blocks its copies fall. There are `C(c - 1, b - 1)` ways to cut `c` copies into `b` blocks, with the sign `(-1)^(c - b)`. Arrange all blocks like a word with repeated letters.

For `AAABBC`:

| blocks of A | blocks of B | sign | cuts | words | contribution |
|:---:|:---:|:---:|:---:|:---:|:---:|
| 3 | 2 | + | 1 · 1 | `6!/(3!·2!) = 60` | 60 |
| 3 | 1 | - | 1 · 1 | `5!/3! = 20` | -20 |
| 2 | 2 | - | 2 · 1 | `5!/(2!·2!) = 30` | -60 |
| 2 | 1 | + | 2 · 1 | `4!/2! = 12` | 24 |
| 1 | 2 | + | 1 · 1 | `4!/2! = 12` | 12 |
| 1 | 1 | - | 1 · 1 | `3! = 6` | -6 |

Total `60 - 20 - 60 + 24 + 12 - 6 = 10`. ✓ A list of all words confirms it.

### Worked example: twelve dice

Twelve dice are thrown. How likely is it that every face appears exactly twice, as one would "expect"? The number of such results is `12! / 2^6 = 7,484,400`. There are `6^12`, about 2.18 billion results. So the chance is 0.34 percent.

The most balanced split is the most frequent single one of all, and yet it is rare. That happens because there are so many slightly uneven ones. Keep this in mind for tests with random data: exact balance would be suspicious.

### Reading the coefficient

In `(a + b + c)^5`, which factor stands before `a² b² c`? Multiply out: from each of the five brackets you pick one letter. The term arises as often as there are words with the letters `a, a, b, b, c`: `5! / (2!·2!·1!) = 30`.

That is the multinomial theorem, and it needs no further proof. It also explains why the sum of all these factors is `3^5 = 243`: put `a = b = c = 1`.

**Modulo a prime** `p`**.** The multinomial number is not divisible by `p` exactly when the counts, written in base `p`, add up without a carry. For `p = 2`: no two counts may share a binary digit 1. For `BANANA` with counts 3, 2 and 1 there are shared digits, so the number is even. ✓ (60.) For counts 4, 2 and 1 it is odd: `7! / (4!·2!) = 105`. ✓

Test your function with a word of one letter, a word of equal letters, and `AB`.

### Where the picture breaks

> [!picture] Where claiming places stops helping
> Claims work when kinds do not interact.
>
> | The picture says | What to remember |
> |---|---|
> | kinds pick independently | neighbour restrictions couple them; use gaps or DP |
> | items of a kind are identical | if they are different, use the plain factorial |
> | the row has ends | circular rows divide by rotations, with care for symmetric words |
> | the word is fixed length | choosing only some letters is a sum over count vectors |

### Mistakes and misconceptions

> [!watch] Using `n!` for repeated letters
> BANANA has six letters, and `6! = 720`. But swapping two As changes nothing you can see. Each visible row was counted `3! · 2! = 12` times, so there are 60.

> [!watch] Dividing by the number of kinds
> BANANA has three kinds of letters, and `720 / 3 = 240`. What counts is how often each kind occurs. Divide by the factorial of **each** count: `3! · 1! · 2! = 12`.

> [!watch] Ordinary division after the remainder
> Modulo 7, `720` is 6 and `12` is 5. `6 / 5` gives 1 in whole numbers, but `60 mod 7 = 4`. Multiply by the inverse of 5, which is 3: `6 · 3 = 18 = 4`.

> [!watch] Forgetting that the groups have no names
> Split four people into two pairs. `4! / (2! · 2!) = 6` counts "AB, CD" and "CD, AB" separately. If the pairs have no names, divide by `2!` once more: 3. If they are "team red" and "team blue", 6 is right.

> [!watch] Small letters with the index for capitals
> `'b' - 'A'` is 33, outside an array of 26. The program overwrites something else and may even look right. Find out which letters occur, or use an array of 256 and the letter itself as the index.

> [!watch] Overflow before the division
> `21!` no longer fits into 64 bits, although the result for 21 letters may be small. Dividing the wrapped number gives nonsense. Multiply binomials one after the other, or compute modulo a prime.

> [!watch] Still dividing for letters that were glued together
> How many rows of BANANA keep both Ns side by side? Glue them: NN, B, A, A, A are five pieces, so `5! / 3! = 20`. If you divide by `2!` for the Ns as well, you get 10. Inside the block there is nothing left to swap.

### Check yourself

**1. Predict.** Rearrangements of `AABB`?

<details class="answer">
<summary>Two kinds</summary>

`4!/(2! 2!) = 6`.

</details>

**2. True or false.** With two kinds, the multinomial is a binomial.

<details class="answer">
<summary>Compare the formulas</summary>

True: `n!/(k!(n-k)!) = C(n, k)`.

</details>

**3. Find the bug.** `ways = ways * C(n, count)` for each letter.

<details class="answer">
<summary>Which places are free?</summary>

The number of free places shrinks. Use `C(left, count)` and then reduce `left`.

</details>

**4. What changes if...** the letters are on a circular bracelet read clockwise, `AABB`?

<details class="answer">
<summary>Count rotation classes</summary>

The six words fall into two classes: `AABB` (four rotations) and `ABAB` (two). So the answer is `2`, not `6/4`.

</details>

**5. Compute by hand.** Coefficient of `x^2 y z` in `(x+y+z)^4`.

<details class="answer">
<summary>Multinomial theorem</summary>

`4!/(2! 1! 1!) = 12`.

</details>

**6. Explain it back.** Why does dividing by `k!` remove the labels?

<details class="answer">
<summary>Preimages</summary>

Each unlabelled row arises from `k!` labelled rows, one per shuffle of the alike items.

</details>

### Worked example: which anagram comes k-th?

The counts also unrank words. Find the 4th rearrangement of `AABC` in dictionary order. There are `4!/2! = 12`.

Start with an empty word and the letters `A, A, B, C`. Words beginning with `A` use the rest `A, B, C`, which have `6` arrangements. Since `4 <= 6`, the first letter is `A`. The rest is `A, B, C`. Words beginning `AA` have `2` arrangements; `4 > 2`, so skip them and set `k = 2`. Words beginning `AB` have `2`; `2 <= 2`, so take `B`. Left are `A, C`, and `k = 2` picks `CA`. The result is `ABCA`.

Check with the list: `AABC`, `AACB`, `ABAC`, `ABCA`. Yes.

The same method with the multinomial as the block size works for any multiset, in `O(length x alphabet)` steps. The next combinatorics topic uses it in reverse, to find the position of a given word.

### Worked example: a team problem

Nine students are split into three labelled rooms of 3. That is `9!/(3! 3! 3!) = 1680`. If the rooms have no names, divide by `3!`: `280`. If instead one room holds `4`, one `3` and one `2`, the answer is `9!/(4! 3! 2!) = 1260`, and there is nothing further to divide, since the sizes are all different.

### Adding them all up

Summing multinomials over every way to choose the counts gives `m^n`, because every word over `m` letters has exactly one count vector. For `n = 3, m = 3` there are `10` vectors: three like `(3,0,0)` with value `1`, six like `(2,1,0)` with value `3`, and one `(1,1,1)` with value `6`. The total is `3 + 18 + 6 = 27`. ✓

That identity is a cheap test for any multinomial routine: loop over the vectors and compare with the power.

### Change one thing

Change BANANA to have the two Ns first in the row. Predict the count: fix them in the first two places and arrange `AAAB` in the rest, `4!/3! = 4`.

### Variants and extensions

- **Lexicographic rank** of a multiset permutation uses these counts, as CMB-03 shows.
- **Circles.** If turned arrangements count as one, dividing by `n` fails for patterns that repeat. Burnside's lemma repairs this ([[CMB-04.02]]).
- **No two equal neighbours.** Place the other letters first and put the special ones into the gaps. If several letters are restricted, use DP or inclusion–exclusion.
- **All count vectors together.** The multinomials for all `(k₁, …, kₘ)` with sum `n` add up to `mⁿ`: each of the `n` places picks one of `m` letters.

### What to practise next

- Count the arrangements of `PEPPER`.
- Check `sum of multinomials = 3^n` for `n = 3`.
- Continue with blocked grid paths.

### Quick recap

- `n!/(k1! ... km!)`.
- Or multiply binomials with shrinking places.
- Unlabelled equal groups: divide again.
- Use inverse factorials modulo `p`.
