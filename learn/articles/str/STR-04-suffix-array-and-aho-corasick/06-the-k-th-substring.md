---
id: STR-04.06
title: "The k-th substring"
level: L6
hard: false
prereqs: [STR-04.05]
cues: ["k-th smallest substring", "order of distinct substrings", "skip blocks of new substrings", "lexicographic rank", "walk the suffix array"]
---

> [!story] Page 500 of a dictionary nobody has printed
> Somebody makes a dictionary of **all** substrings of a text, in alphabetical order. For a text of 100,000 letters, it would have up to five billion entries. Nobody will ever print it. And yet you can say what stands at place 3,000,000,000, without writing a single page before it.
>
> The trick: skip whole chapters. If you know how many entries a chapter has, you do not have to read it.

### The picture: chapters with known page numbers

> [!picture] Turning over whole chapters
> Each suffix in sorted order is a chapter. It contains exactly the entries that are new with it.
>
> | In the dictionary | In the program |
> |---|---|
> | a chapter | a suffix `sa[r]` |
> | the number of its entries | `fresh` = length minus LCP value with the predecessor |
> | the wanted entry | `k` |
> | turning over a chapter | `k −= fresh` |
> | the entry within the chapter | the beginning with `shared + k` letters |

![The answer is a prefix of one suffix.](img/kth.svg)

### The idea in plain words

From [[STR-04.03]]: in sorted order, each suffix brings new substrings, namely its longer beginnings. These new ones come in the right order: first by suffix, and within a suffix by length. So subtract the numbers until `k` falls into a chapter.

### A tiny example by hand

The 5th different substring of `banana`:

{{trace: STR-04/kth.trace.md}}

Check with the complete list: a, an, ana, anan, **anana**, b, … ✓.

> [!pause] Predict first
> What is the 6th one?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `b`: the chapters `a`, `ana` and `anana` have `1 + 2 + 2 = 5` entries. The next one begins with `b`.
>
> </details>

### The precise version

Go through `r = 0, 1, 2, …`. Let `shared = lcp[r − 1]` (0 for `r = 0`) and `fresh = n − sa[r] − shared`.

- If `k ≤ fresh`: the answer is the piece from `sa[r]` with the length `shared + k`.
- Otherwise `k = k − fresh`, and go on.
- If no suffix is left, there are fewer than `k` different substrings.

{{code: STR-04/kth.teach.cpp region=solve}}

### Why it works

**The order within a chapter.** The beginnings of a word, sorted by length, are in dictionary order.

**The order between chapters.** Let `x` be new in the chapter `r`, and `y` new in a later chapter `r'`. Is `x < y`? The suffix `sa[r]` begins with `x`, and `y` is no beginning of `sa[r]`, or it would not be new later. If `x` is a beginning of `y`, then `x < y`. If not, the two differ at some letter. The suffixes `sa[r] < sa[r']` differ at the same place in the same direction, so `x < y`.

**Nothing is missing, nothing twice:** see [[STR-04.03]].

**In one breath.** Chapters come in order, entries within them too, and all chapter lengths are known.

**Check on the tiny example.** `5 − 1 − 2 = 2`, and `shared + 2 = 5` letters: `anana` ✓.

### What it costs

`O(n)` per question after the suffix array. For many questions: store the running sums of `fresh`, and find the chapter by binary search: `O(log n)` per question, plus the length of the output.

### Example problem E1: the k-th different one

> **Problem.** Print the `k`-th different substring in dictionary order, or `-`.
>
> Limits in the local tests: `n ≤ 9`, `k ≤ 50`.
>
> Example: `a` with `k = 2` prints `-`.

**From first reading to a plan.** Clarify: different ones only, or each occurrence separately? This word changes the algorithm.

**Testing.** A sorted set of all substrings.

{{code: STR-04/kth.contest.cpp region=snippet}}

### Counting with repetitions

Now each occurrence counts: for `banana` the list begins a, a, a, an, an, ana, ana, anan, … The entries of a chapter are no longer enough, since `a` is counted three times before `an` comes.

**Letter by letter.** Keep a block of ranks `[lo, hi)` with the common beginning `w` (at the start, everything and the empty word). In each round:

1. Count how often `w` itself occurs: `hi − lo`. If `k` is at most this number (and `w` is not empty), the answer is `w`. Otherwise subtract it.
2. Split the block by the next letter. The number of entries that begin with `w + c` is the sum of `n − sa[r] − |w|` over its block.
3. Skip letters until `k` fits, and go on with this block.

With prefix sums over `n − sa[r]` and binary searches for the borders, each round costs about `26·log n`. There are as many rounds as the answer has letters.

**Example.** mississippi, `k = 10`. In total there are 66 entries.

| `w` | block | step |
|---|---|---|
| (empty) | all | `i…` has `1 + 4 + 7 + 10 = 22` entries, 10 fits |
| `i` | ranks 0–3 | `i` itself 4 times: `k = 6`. Then `ip…` with 3 entries: `k = 3`. `is…` has 15 entries |
| `is` | ranks 2–3 | itself 2 times: `k = 1`. Then `iss…` |
| `iss` | ranks 2–3 | itself 2 times, `k = 1 ≤ 2`: **the answer is `iss`** |

Without repetitions, the 10th would be `issippi`.

> [!pause] Quick check
> In `banana` with repetitions: what is the 6th entry?
>
> <details class="answer">
> <summary>Answer</summary>
>
> a, a, a, an, an, **ana**.
>
> </details>

### The two lists side by side

For `banana`, the complete list with repetitions has 21 entries:

`a a a an an ana ana anan anana b ba ban bana banan banana n n na na nan nana`

Without repetitions, 15 are left. Compare some places: number 5 is `an` with repetitions and `anana` without. Number 9 is `anana`, and without repetitions `bana`. Number 15 is `banana`, and without repetitions `nana`.

Find number 12 with repetitions by blocks. All words with `a` have `1 + 3 + 5 = 9` entries: the lengths of the three suffixes. So `k = 3` in the block of `b`. `b` itself: once, `k = 2`. `ba`: once, `k = 1`. `ban`: the answer ✓.

The sum of the suffix lengths in a block, minus the letters already used, is the only quantity needed. Prepare the prefix sums of `n − sa[r]` once, and each group size costs one subtraction.

**The median** of the different substrings has the number `(15 + 1)/2 = 8`: `ban`. Of all 21, the number 11: `ba`.

### Many questions about the same text

For mississippi, the chapters in sorted order have 1, 3, 6, 6, 11, 2, 2, 5, 6, 5, 6 entries. The running sums: 1, 4, 10, 16, 27, 29, 31, 36, 42, 47, 53.

- **`k = 20`:** the first running sum that is at least 20 is 27, the chapter `mississippi`. Before it come 16. So it is the 4th entry there: 0 shared letters + 4: `miss` ✓.
- **`k = 30`:** the sum 31, the chapter `ppi`. Before it come 29, so the first new one. It shares 1 letter with `pi`: length `1 + 1`: `pp` ✓.
- **The other way round:** which number has `sis`? Its block begins with the suffix `sissippi`, the ninth chapter. The chapters before have 36 entries. The predecessor `sippi` shares 2 letters. So `36 + (3 − 2) = 37` ✓.

With binary search, each of these answers costs about `log n` steps. The output itself is often the largest part: print it with `cout.write(s.data() + start, length)` and not by building new strings.

### When the answer is too long to print

Many problems ask for 10^5 answers with up to 10^5 letters each. The output would have 10^10 letters. Then they ask for something shorter: the start and the length, or only one letter, or a hash of the answer. A pair of start and length is what your function finds first anyway. If the smallest start is demanded, take the minimum of `sa` over the block of the answer, since the same word can begin at several places. For number 2 in `banana`, `an`, the block has the ranks 1 and 2 and the places 3 and 1: the smallest start is 1.

### A check for your program

For every `k` from 1 to the total number: compute the answer, and then the number of this answer with the reverse direction. You must get `k` again. This test needs no slow second solution, and it checks both functions, the LCP array and all borders at the same time.

### Related questions

- **Which number does a given substring have?** The other way round: find the block of `w` as in [[STR-04.04]]. The number is the sum of `fresh` of all earlier chapters plus `|w| − lcp` with the predecessor of the block.
- **The k-th substring that begins with `w`.** Start at the block of `w`, and count from there.
- **The smallest substring of the length `L`.** The first suffix in the sorted list with at least `L` letters.
- **The k-th of several texts.** Join them with separators, and let the length end at the separator: use "distance to the next separator" in place of `n − sa[r]`.
- **The median of all substrings.** `k = (number + 1)/2`, where the number comes from [[STR-04.03]].

**With a suffix automaton.** There one counts, for each state, the number of ways to go on, and walks from the start: at each state, skip letters until `k` fits. That is the same thinking as the k-th path in an acyclic graph ([[STR-05.01]]).

### The general pattern

This section contains a pattern you will need elsewhere as well: **find the k-th object without listing.** You need two things: an order in which the objects fall into groups, and a function that gives the size of a group. Then skip groups until `k` fits, and go on inside. The k-th permutation, the k-th number with a digit rule ([[DP-05]]) and the k-th smallest element in a tree with sizes ([[DS-10]]) all work like this.

### Where the picture breaks

> [!picture] Where the dictionary differs
> A printed dictionary has chapters of similar length. Here one can be empty and the next enormous.
>
> | The picture suggests | What is true |
> |---|---|
> | each chapter has an entry | `fresh` can be 0: with several texts, equal suffixes occur |
> | entries are explained at one place | with repetitions, one word stands several times in succession |
> | the page number is small | `k` can be up to about `n²/2` |
> | the answer is short | it can have up to `n` letters; for many questions, limit the total length of the output |

### Mistakes and misconceptions

> [!watch] Reading `k` into an `int`
> A text of 10^5 different-looking letters has up to 5·10^9 substrings, and `k` may be that large. An `int` ends at about 2·10^9; the input operation fails and the program works with a wrong `k`. Use `long long` for `k` and for the sums.

> [!watch] `k` letters in place of `shared + k`
> The first `shared` beginnings are not new. For the 5th in `banana`, one would get `an` in place of `anana`.

> [!watch] Mixing up "different" and "with repetitions"
> For `banana` and `k = 2` the answer is `an` if equal substrings count once. If each occurrence counts, the list starts a, a, a, an, and the answer is `a`. The two questions need different sums. Look for the words "distinct" or "not necessarily distinct".

> [!watch] Counting from 0
> With `k = 1` meant as the first substring, a program that counts from 0 gives `an` for `banana` instead of `a`. For the largest `k` it even runs past the end. Test the first and the last possible `k`.

> [!watch] Forgetting the word itself
> In the version with repetitions you extend a word letter by letter. When you stand on `an`, the two copies of `an` itself come **before** `ana` and the others. If you skip them, all later answers move forward by two. Subtract `hi - lo` first.

> [!watch] Saying "impossible" one too early
> `banana` has 15 different substrings, so `k = 15` has an answer, `nana`. A test `k >= total` prints -1 instead. Only `k > total` has none.

> [!watch] Building the complete list
> For `n = 5000` there are 12.5 million substrings, with about 2·10^10 letters together. Neither memory nor time allows the list. Even a set of hashes only counts; it gives no order. Subtract whole chapters and cut out one substring at the end.

### Check yourself

**1. Compute by hand.** The 7th different substring of `banana`?

<details class="answer">
<summary>Answer</summary>

The chapter `banana` has 6 entries: b, ba, … The 7th in total is the second one there: `ba`.

</details>

**2. Compute by hand.** The 3rd of `abab` (a, ab, aba, abab, b, ba, bab)?

<details class="answer">
<summary>Answer</summary>

`aba`. The first chapter, suffix `ab`, brings `a` and `ab`. The next one, `abab`, starts with `aba`.

</details>

**3. Predict.** Which `k` gives the last one in `banana`?

<details class="answer">
<summary>Answer</summary>

15, the total number of different substrings. It is `nana`, because the last suffix in the order is `nana`, and its full length comes last.

</details>

**4. True or false.** The k-th different substring is always at least as large as the k-th with repetitions.

<details class="answer">
<summary>Answer</summary>

True. In the list with repetitions, each one comes at the same place or later.

</details>

**5. Find the bug.** A program uses `lcp[r]` for the chapter `r`.

<details class="answer">
<summary>Answer</summary>

`lcp[r]` is the agreement with the **next** suffix. New substrings are those that the suffix **before** did not have, so take `lcp[r - 1]`.

</details>

**6. What changes if.** only substrings with at least 3 letters count?

<details class="answer">
<summary>Answer</summary>

In each chapter: lengths from `max(shared + 1, 3)` on. Everything else stays.

</details>

**7. Explain it back.** Why may whole chapters be skipped?

<details class="answer">
<summary>Answer</summary>

All their entries come before those of the later chapters, and their number is known from length and LCP. So subtract the number and go on.

</details>

### Change one thing

You want the k-th different substring in the order "**first by length**, then alphabetically". Predict the plan.

First find the length `L`: count the different ones per length with a difference array and subtract. Then the j-th with exactly this length: go through the suffixes with at least `L` letters and `lcp < L`, and take the j-th one.

### Quick recap

- Each suffix is a chapter with length minus LCP entries.
- Skip chapters; inside, the answer has `shared + k` letters.
- Many questions: running sums and binary search.
- With repetitions: letter by letter with blocks.
- General pattern: groups with known sizes, skip and descend.
