---
id: STR-04.01
title: "Suffix array by prefix doubling"
level: L6
hard: false
prereqs: [DS-09]
cues: ["suffix array", "sort all suffixes", "prefix doubling", "rank pairs", "string index"]
---

> [!story] The index at the end of the book
> A good textbook has an index at the back: all important words in alphabetical order, each with its page. Without it you would have to leaf through the whole book for every word. Now imagine an index that does not contain chosen words but **every** position of the text, sorted by what stands from there to the end.
>
> That is a suffix array. It is only a list of numbers. But with it many questions about substrings become questions about a sorted list, and for those you know good tools.

### The picture: sort by two known halves

> [!picture] The librarian with the numbered slips
> On each position lies a slip with its rank by the first letters. To compare twice as many letters, one looks at two slips.
>
> | In the library | In the program |
> |---|---|
> | the text from place `i` to the end | the **suffix** `i` |
> | the finished index | `sa`, the start places in sorted order |
> | the slip on place `i` | `rk[i]`, the rank by the first `k` letters |
> | "compare the next `k` letters too" | the slip at the place `i + k` |
> | the text ends before that | the value −1, smaller than any rank |

![The first 2k letters of a suffix are two blocks of k, each already ranked.](img/sa.svg)

### The idea in plain words

Sorting the suffixes as strings would be slow, since a single comparison can take `n` steps. So sort in rounds. In round 1 only the first letter counts, then the first 2, 4, 8 letters. If all pieces of the length `k` have a rank, a piece of the length `2k` is a **pair** of two ranks. Pairs of numbers are compared in one step.

### A tiny example by hand

The word `banana`, with the places 0 to 5:

{{trace: STR-04/sa.trace.md}}

The result: 5 (`a`), 3 (`ana`), 1 (`anana`), 0 (`banana`), 4 (`na`), 2 (`nana`).

> [!pause] Predict first
> Why does `ana` come before `anana`?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The first three letters are equal. Then one word ends. As in a dictionary, the shorter one comes first.
>
> </details>

### The precise version

The suffix `i` of `s` is `s[i] s[i+1] … s[n−1]`. The suffix array `sa` is the order of the places in which the suffixes are sorted: suffix `sa[0]` < suffix `sa[1]` < …

1. `rk[i]` = the letter at the place `i`, `k = 1`.
2. Sort the places by the pair `(rk[i], rk[i + k])`, with −1 if `i + k` lies behind the end.
3. Give new ranks: equal pairs get equal ranks.
4. If all ranks are different, stop. Otherwise double `k`.

{{code: STR-04/sa.teach.cpp region=solve}}

### Why it works

**What a rank says.** After the round with `k`, `rk[i] < rk[j]` holds exactly when the first `2k` letters of the suffix `i` come before those of the suffix `j`. Reason: the first `k` letters are compared by the first number. If they are equal, the letters `k + 1` to `2k` decide, and those are the first `k` letters of the suffix `i + k`.

**The end.** Different suffixes have different lengths. So as soon as `2k ≥ n`, all are different. At most `log2 n + 1` rounds are needed.

**Why −1?** A missing letter counts as smaller than any existing one. That is the rule "the shorter one first".

**In one breath.** Two known halves make a known whole of double length.

**Check on the tiny example.** After round `k = 1`, `anana` and `ana` are equal by two letters (`an`). By four letters, `anan` and `ana` differ ✓.

### What it costs

`O(log n)` rounds with one sort each: `O(n·log² n)`. In a local run, 500,000 random letters took 0.08 seconds, and 500,000 equal letters, the worst case for the number of rounds, took 0.16 seconds. With counting sort in place of `std::sort` it becomes `O(n·log n)`. There are also linear methods; the AtCoder Library contains one ([[STR-04.10]]).

### Example problem E1: the array itself

> **Problem.** Print the suffix array of a string.
>
> Limits in the local tests: `n ≤ 12`; in contests up to `4·10^5`.
>
> Example: a single letter gives `0`.

**From first reading to a plan.** The word "suffix array" rarely appears. Look for: "all substrings", "in alphabetical order", "repeated", "common to several texts", with `n` up to about 5·10^5.

**Testing.** Sort the real suffixes as strings.

{{code: STR-04/sa.contest.cpp region=snippet}}

### A longer example: mississippi

The ranks after each round, place by place:

| letters | m | i | s | s | i | s | s | i | p | p | i |
|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| 1 | 1 | 0 | 3 | 3 | 0 | 3 | 3 | 0 | 2 | 2 | 0 |
| 2 | 3 | 2 | 7 | 6 | 2 | 7 | 6 | 1 | 5 | 4 | 0 |
| 4 | 3 | 2 | 9 | 7 | 2 | 8 | 6 | 1 | 5 | 4 | 0 |
| 8 | 4 | 3 | 10 | 8 | 2 | 9 | 7 | 1 | 6 | 5 | 0 |

Look at the places 1 and 4: `issi…` twice. They stay equal until four letters. Only with eight letters the place 4 wins, since `issippi` comes before `ississip`. The array itself: 10, 7, 4, 1, 0, 9, 8, 6, 3, 5, 2.

> [!pause] Quick check
> What does the last row of the table tell you about `sa`?
>
> <details class="answer">
> <summary>Answer</summary>
>
> It is the inverse: the place 0 has the rank 4, so `sa[4] = 0`.
>
> </details>

### Rotations in place of suffixes

"Sort all rotations of a string": write the text as a circle. Then in the pair, use `(i + k) mod n` in place of −1 behind the end. Everything else stays the same. Equal rotations keep equal ranks for ever, so stop at `k ≥ n` at the latest.

The other way: attach a character that is smaller than all others, for example `$`. Then the sorted rotations of `s$` are exactly the sorted suffixes.

**The Burrows–Wheeler transform** writes down, for each sorted rotation, the letter in front of it: the last column. For `banana$` that is `annb$aa`. Equal letters stand together, since they often have the same right-hand neighbours. Compression programs use this. And the transform can be reversed: the `t`-th `a` in the last column is the `t`-th `a` in the first one.

### Sorting pairs with counting

The ranks lie between 0 and `n − 1`. So the sort by pairs can be replaced by two passes of counting sort: first by the second number, then stably by the first ([[SRT-01.05]]). The first pass is even free: the order by the second number is the old array, moved by `k`: the places `sa[j] − k` in the order of `j`, and before them the last `k` places, whose second number is −1. A well-written version with this trick is several times faster and is found in most templates.

**One pass by hand.** `banana` after round 1: the ranks by one letter are b 1, a 0, n 2, a 0, n 2, a 0, and the array is 1 3 5 0 2 4. Now `k = 1`.

- The order by the **second** number: first the place 5, which has none. Then each entry moved by one to the left, as far as possible: `1−1, 3−1, 5−1, 2−1, 4−1`, that is 0, 2, 4, 1, 3. Together 5 0 2 4 1 3.
- Now sort stably by the **first** number, in three boxes. Box a: 5, 1, 3. Box b: 0. Box n: 2, 4.
- The result is 5 1 3 0 2 4, as in the table at the beginning ✓. No comparison of pairs was needed.

### What you can do with the array alone

Even without the LCP array, some questions are already answered:

- **The smallest and the largest suffix:** `sa[0]` and `sa[n − 1]`.
- **Compare two suffixes:** compare their ranks. `O(1)`.
- **Compare two substrings of the same length `L`** if `L` is a power of two: keep the ranks of every round. For any `L`, use two overlapping pieces of the length `2^j ≤ L`: the pairs `(rk_j[i], rk_j[i + L − 2^j])` are equal exactly when the pieces are equal. That is a comparison without hashing and without any risk, with `n log n` memory.
- **The smallest rotation:** the first entry below `n` in the array of the doubled text.
- **The smallest letter sequence by taking from both ends.** "Take a letter from the front or the back in each step, so that the result becomes as small as possible." Compare the remaining text with its reverse: a comparison of a suffix of `s` with a suffix of the reversed `s`. Join both with a separator, and each decision costs one comparison of ranks.

A run with `bcab`: its reverse `bacb` is smaller, so take `b` from the back. Left is `bca`, with the reverse `acb`: take `a` from the back. Left is `bc`: take `b` from the front, then `c`. The result `babc` is the smallest possible. If you look only at the two end letters, `b` and `b` in the first step, you cannot decide.

The last example is typical: the suffix array serves as a **judge** that compares long pieces in one step, while the rest of the solution is an ordinary greedy method.

### Where the picture breaks

> [!picture] Where the library differs
> An index has chosen words. A suffix array has everything, and nothing explains itself.
>
> | The picture suggests | What is true |
> |---|---|
> | the entries are words | they are only numbers; the text must stay available |
> | similar places stand side by side | similar **beginnings** stand side by side; similar endings are scattered |
> | one can insert something later | a change in the text can move all entries |
> | capital letters are sorted as in a book | by character codes: `Z` (90) before `a` (97) |

### Mistakes and misconceptions

> [!watch] 0 in place of −1 behind the end
> 0 is a real rank. For `aa`, both places would have the pair (0, 0) and stay equal for ever.

> [!watch] Comparing with `rk` while it is being changed
> For `aaa` the sorted suffixes are 2, 1, 0. If the new ranks are written directly into `rk`, later comparisons mix old and new values, and the program gives 2, 0, 1. The new rank of one suffix needs the **old** ranks of others. Write into `tmp`, and copy at the end.

> [!watch] Stopping after a fixed number of rounds
> For `n = 100,000`, 17 rounds are needed. A loop up to 16 fails only for texts such as `aaaa…`, and those are missing in random tests.

> [!watch] `sa` and `rank` mixed up
> `sa[r]` is a place, `rank[i]` a position in the order. `rank[sa[r]] = r`.

> [!watch] Sorting with `s.substr(i)`
> Each call copies up to `n` letters. For `n = 10^5` equal letters these are 10^10 steps and just as many bytes.

> [!watch] Letters with negative codes
> On many systems `char` runs from -128 to 127. The letter `é` in an old encoding has the code 233, which becomes -23 and sorts before `a`. As an index it even leaves the array. Convert with `(unsigned char) s[i]` before you use the value.

> [!watch] Expecting `O(n log n)` with `std::sort`
> A sort per round gives one more factor `log n`. For `n = 10^6` that can matter.

### Check yourself

**1. Compute by hand.** The suffix array of `abab`?

<details class="answer">
<summary>Answer</summary>

`ab` (2), `abab` (0), `b` (3), `bab` (1): 2 0 3 1.

</details>

**2. Compute by hand.** And that of `aaaa`?

<details class="answer">
<summary>Answer</summary>

3 2 1 0. Each shorter suffix is a beginning of the longer ones, so it comes first.

</details>

**3. Predict.** How many rounds does `aaaaaaaa` (8 letters) need?

<details class="answer">
<summary>Answer</summary>

Three: `k = 1, 2, 4`. After `k = 4`, eight letters have been compared.

</details>

**4. True or false.** The first entry is always a place with the smallest letter.

<details class="answer">
<summary>Answer</summary>

True. The first suffix in sorted order must begin with the smallest letter of the text.

</details>

**5. Find the bug.** New ranks are given by `tmp[sa[i]] = i`.

<details class="answer">
<summary>Answer</summary>

Equal pairs then get different ranks. The next round would take a random order as given.

</details>

**6. What changes if.** the "text" is a list of numbers up to 10^9?

<details class="answer">
<summary>Answer</summary>

Nothing, except that −1 must be smaller than all values: compress the numbers or use the smallest possible one, as in [[STR-04.10]].

</details>

**7. Explain it back.** Why are two numbers enough to compare 1000 letters?

<details class="answer">
<summary>Answer</summary>

Each of them stands for a block of 500 letters, whose order is already known.

</details>

### Change one thing

Suffixes are to be sorted in **falling** order, with the shorter one still first among equals. Predict whether reversing the array is enough.

No. Reversing would put the longer one first. Replace each letter by its mirror image (`a` by `z`, and so on) and sort as usual.

### Quick recap

- `sa`: the starting places of all suffixes in dictionary order.
- Rounds with `k = 1, 2, 4, …`: pairs of ranks.
- Behind the end: −1.
- `O(n log² n)` with `std::sort`, `O(n log n)` with counting.
- Rotations: calculate `i + k` modulo `n`.
