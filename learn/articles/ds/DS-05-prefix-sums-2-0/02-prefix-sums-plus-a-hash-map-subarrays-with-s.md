---
id: DS-05.02
title: "Prefix sums plus a hash map (subarrays with sum k)"
level: L3
hard: false
prereqs: [DS-05.01]
cues: ["prefix sums plus a hash map", "equal prefix sums", "subarray with sum zero", "longest subarray with sum zero", "count subarrays with sum zero", "first occurrence map", "same balance twice", "pairs of equal prefix values", "c times c minus one over two", "balanced stretch", "equal numbers of two kinds", "map from prefix value to index", "look up before inserting", "unordered_map hacking", "sort instead of hash"]
---

> [!story] The passbook
> Pia keeps a passbook. Every line is a deposit (a positive number) or a withdrawal (a negative one), and after every line she writes down the new balance. One evening she wonders: "Was there ever a long time when I ended up exactly where I started?" She does not need to know the balance. She wants a stretch of consecutive lines whose deposits and withdrawals cancel out. She could try every start and every end, but the book has two hundred thousand lines.

Pia can answer from the balances alone. If the balance is 40 after line 12 and again 40 after line 31, then lines 13 to 31 added nothing. This article turns that observation into two programs: one that finds the **longest** quiet stretch, and one that **counts** all of them. The tool is the prefix sum from [[DS-02.01]] and a lookup table that remembers which balances have been seen.

### The picture: equal balances in a passbook

> [!picture] Two dates, one balance
> The passbook lists the balance after each line. Look for two dates with the same balance. Between them, money came in and went out in equal amounts, so the stretch of lines between the dates is quiet. A line that is drawn under the book from one date to the other marks that stretch. Each pair of equal balances draws one line. The longest line is the longest quiet stretch, and the number of lines is the number of quiet stretches.
>
> | In the passbook | In a program |
> |---|---|
> | a line of the book | an element `a[i]` |
> | the balance after line `i` | the prefix sum `P[i]` |
> | the balance before the first line | `P[0] = 0` |
> | two dates with the same balance | two indices `j < i` with `P[j] == P[i]` |
> | the lines between them | the stretch `a[j] ... a[i-1]`, with sum `P[i] - P[j] = 0` |
> | a list of balances already seen | a map from balance to the first date it appeared |
> | drawing a line from today back to the first date | `best = max(best, i - first[P[i]])` |
> | counting every earlier date with today's balance | `count += seen[P[i]]` |

![Nine moments of a passbook with the balances 0, 2, 0, 3, 4, 0, 5, 4 and 3. Three brackets join equal balances: balance 0 at moments 0 and 5 gives a stretch of length 5, balance 4 at moments 4 and 7 gives length 3, and balance 3 at moments 3 and 8 gives length 5.](img/passbook.svg)

Here is the sweep for a book with the entries `2 -2 3 1 -4 5 -1 -1`.

{{trace: DS-05/passbook.trace.md}}

At moment 5 the balance is 0 again, and the first time it was 0 was moment 0, before the book started. So the first five entries cancel. That is why the table must start with the balance 0 at moment 0.

### The idea in plain words

**One identity does the work.** The sum of the stretch from line `j + 1` to line `i` is `P[i] - P[j]`. That is zero exactly when `P[i] == P[j]`. So a quiet stretch is a pair of equal prefix values, and nothing else.

**To find the longest one.** Walk through the moments `i = 0, 1, ..., n`. Keep a map from each balance to the **first** moment it appeared. At moment `i`, look up `P[i]`:

- If it is not in the map, store `first[P[i]] = i`.
- If it is, the stretch from `first[P[i]]` to `i` is quiet. Compare its length `i - first[P[i]]` with the best so far. **Do not overwrite** the stored moment: the earliest one gives the longest stretch.

**To count them all.** Keep a map from each balance to **how many** moments had it. At moment `i`, add the number of earlier moments with the same balance to the answer, and then add one to that number. Every earlier moment with the same balance is the start of exactly one quiet stretch ending at `i`.

**Two ways to count.** Counting by map is `count += seen[P[i]]; ++seen[P[i]]`. Counting by sorting is simpler to see: sort all `n + 1` prefix values, and for every group of `c` equal values add `c(c - 1) / 2`, the number of pairs in the group.

**Why a map and not an array?** The balances can be as large as `10^14` or negative. An array indexed by balance is impossible, so we use `std::map` (a tree, `O(log n)` per step), `std::unordered_map` (a hash table, `O(1)` on average) or a sorted list. [[DS-01.02]] has the basics of maps for large keys.

### A tiny example by hand

For the book `2 -2 3 1 -4 5 -1 -1` the balances are `0, 2, 0, 3, 4, 0, 5, 4, 3` (moments 0 to 8).

- Moment 1: balance 2 is new. Store `first[2] = 1`.
- Moment 2: balance 0 was first seen at moment 0. The stretch is lines 1 to 2, length 2.
- Moments 3 and 4: balances 3 and 4 are new.
- Moment 5: balance 0 again, first seen at moment 0. Lines 1 to 5 are quiet, length 5.
- Moment 6: balance 5 is new.
- Moment 7: balance 4 was first seen at moment 4. Lines 5 to 7, length 3.
- Moment 8: balance 3 was first seen at moment 3. Lines 4 to 8, length 5.

The longest quiet stretch has length 5. It is found twice (lines 1 to 5 and lines 4 to 8), and the answer is the length, so either is fine.

For counting, take the book `2 -1 -1 2 -2 0`. The next trace shows how many earlier moments share each new balance.

{{trace: DS-05/countzero.trace.md}}

At moment 6 the balance is 0, and three earlier moments (0, 3 and 5) had balance 0. So three quiet stretches end at line 6.

### The precise version

The longest-stretch program:

{{code: DS-05/longzero.teach.cpp region=solve}}

The counting program:

{{code: DS-05/countzero.teach.cpp region=solve}}

Two details matter in both.

1. **The map starts with the empty prefix.** `first[0] = 0` (and `seen[0] = 1` in the counting version) stands for the moment before the first line. Without it, a stretch that starts at line 1 is never found.
2. **Look up before you insert.** In the counting version the line `count += seen[balance]` must come before `++seen[balance]`. If you insert first, every moment pairs with itself, and the count is too big by the number of moments.

The sorting version of the counting step is exactly three lines, and it needs no map at all:

{{code: DS-05/snippets.cpp region=pairs}}

If you do want a hash table, protect it. Contest judges sometimes include inputs built to make the standard `unordered_map` very slow. A hash that mixes the bits with a random salt is the usual defence:

{{code: DS-05/snippets.cpp region=safe-hash}}

### Why it works

**In one breath.** A quiet stretch is a pair of equal prefix sums, so finding the longest is finding the pair of equal values that are furthest apart, and counting is counting pairs.

**The full argument.** We prove two things.

*Claim 1: the stretch between moment `j` and moment `i`, with `j < i`, is quiet if and only if `P[j] == P[i]`.* The stretch holds the lines `j + 1, ..., i`, and its sum is `P[i] - P[j]`, because both prefix sums contain the first `j` lines and the second also has the lines from `j + 1` to `i`. A difference of two integers is zero exactly when they are equal.

*Claim 2: the programs find the right answers.* For the longest stretch: for a fixed `i`, the quiet stretches ending at `i` start at the moments `j < i` with `P[j] = P[i]`. The longest of them starts at the smallest such `j`, which is the first time the value `P[i]` appeared. The map holds exactly that, because we only store a value the first time we see it. For the count: every quiet stretch corresponds to exactly one pair `(j, i)` with `j < i` and equal prefix values, and every such pair gives one stretch. So the number of stretches is the number of such pairs, and the counting loop adds, for each `i`, the number of earlier equal values.

**Check on the tiny example.** The balance 0 appears at moments 0, 2 and 5. The pairs are `(0, 2)`, `(0, 5)` and `(2, 5)`, which are the stretches of lines 1 to 2, 1 to 5 and 3 to 5. Check the last: lines 3, 4 and 5 are `3 1 -4`, which add up to zero.

### What it costs

Computing the balances is `O(n)`. With a `std::map` each step costs `O(log n)`, so the whole program is `O(n log n)`. With a hash table it is `O(n)` on average. The sort-based versions in the contest files are `O(n log n)` and deterministic: they cannot be slowed down by clever input.

Two sizes to remember. The balances can reach `n · max|a|`, which is `2 · 10^14` for `n = 2 · 10^5` and values of `10^9`. That needs a `long long`. The number of quiet stretches can reach about `n^2 / 2` when all values are zero, which is `2 · 10^10`. That needs a `long long` too.

### Example problem E1: the longest quiet stretch

> **Problem.** A passbook has `n` lines, each an integer (a deposit or a withdrawal). Print the length of the longest block of consecutive lines whose total is exactly zero, or `0` if there is none.
>
> Limits: `1 <= n <= 2 · 10^5`, each line between `-10^9` and `10^9`.
>
> Sample input: `8` and `2 -2 3 1 -4 5 -1 -1`. Sample output: `5`.

**Plan.**
1. **Balances.** The prefix sums, as `long long`.
2. **Map.** Balance to first moment, with `first[0] = 0`.
3. **Sweep.** For each moment, either store the balance or compare the stretch to the best.
4. **Answer.** The best length, or 0 if no balance ever repeated.

{{code: DS-05/longzero.teach.cpp region=solve}}

The sample gives 5, as in the trace.

The program was compared with a brute-force program that adds up every stretch. The 1,000 random inputs have 1 to 14 lines. They come in three kinds: values between -2 and 2, between -6 and 6, and values around `10^9` where many pairs cancel exactly. The hand-made inputs include a single zero (answer 1), a single non-zero number (answer 0), a pair that cancels, four equal numbers (answer 0), a row that alternates `10^9` and `-10^9`, a row that alternates `-1` and `1`, the start of the book from the trace, and two numbers of `-10^9` that a single `2 · 10^9` cancels.

**Cost.** `O(n log n)` with a `std::map`, `O(n)` memory.

**Contest version.** Sort the indices `0, ..., n` by balance (and by index within one balance). In every group of equal balances, the best length is the largest index minus the smallest. It is deterministic and needs no map. It passed the same tests.

{{code: DS-05/longzero.contest.cpp region=snippet}}

### Example problem E2: counting the quiet stretches

> **Problem.** The same book. Print the **number** of blocks of consecutive lines (at least one line each) whose total is exactly zero. Two blocks are different if they start or end at different lines.
>
> Limits: as above.
>
> Sample input: `6` and `2 -1 -1 2 -2 0`. Sample output: `7`.

The sweep from the trace gives 7. It does not list the stretches; it counts them. The table shows how many are added at each moment: 1 at moment 3, 1 at moment 4, 2 at moment 5 and 3 at moment 6.

{{code: DS-05/countzero.teach.cpp region=solve}}

The program was compared with a brute-force program that adds up every stretch. The 1,000 random inputs have 1 to 14 lines with values between -1 and 1, between -4 and 4, and around `10^9`. The hand-made inputs include a single zero, four zeros (answer 10), a row `1 -1 1 -1 1` (answer 6), a row of three cancelling pairs `3 -3 3 -3 3 -3`, the row `2 -1 -1 2`, and a row where `10^9`, `-10^9` and `0` follow each other.

**Contest version.** Sort the prefix sums and add `c(c-1)/2` for every group of `c` equal values. It passed the same tests.

{{code: DS-05/countzero.contest.cpp region=snippet}}

### Where the picture breaks

- **A passbook balance is a number you can see.** In a program, the balance can be huge and it is exact. Two balances are the same only if the integers are equal. This is why the trick works with integers and not with floating-point sums, where rounding can make equal sums look different.
- **A real passbook has a first line.** The program must add the balance before the first line, moment 0, to the map. The book does not show it, because it is zero, but without it the first line's stretch is lost.
- **A line drawn between two dates is easy to see.** A program has to find the partner date, and that is the job of the map. If the keys are not integers (for example a pair of counts), the key must be something the map can compare.
- **The picture is about "equal".** It does not show what to do for "differs by a fixed amount". That variation uses the same tools but needs a different partner value.

### Mistakes and misconceptions

> [!watch] Forgetting the empty prefix
> Without `first[0] = 0` the stretch that starts at line 1 is missed. On the book `3 -3` the answer should be 2. The balance after line 2 is 0, and without the initial entry it looks new, so the program prints 0.

> [!watch] Overwriting the first occurrence
> The longest stretch needs the **earliest** moment with a balance. If you write `first[balance] = i` every time, you keep the latest one and find the shortest stretches. On `0 0 0` the balances are 0, 0, 0, 0 and the answer is 3. The overwriting program prints 1.

> [!watch] Inserting before looking up
> In the counting loop, `++seen[balance]` before `count += seen[balance]` counts a moment as its own partner. On the book `5` (balances 0 and 5) it would add 1 at moment 1, giving a wrong count of 1 instead of 0.

> [!watch] Using `int` for balances or counts
> The balance can reach `2 · 10^14` and the count `2 · 10^10`. Both need `long long`. The pair count `c * (c - 1) / 2` is computed in `long long` too: for `c = 2 · 10^5` the product is `4 · 10^10`.

> [!watch] Trusting `unordered_map` on adversarial tests
> Standard hash tables can be pushed to quadratic time by inputs built for them. On a judge with hacking, or on a known-hard test set, use `std::map`, a sorted vector or a hash with a random salt.

> [!watch] Mixing up moments and lines
> There are `n` lines and `n + 1` moments (the starting balance counts). Loops that run `i = 1, ..., n` with the balance of moment `i` are the cleanest. A mix of 0-based and 1-based indices is the usual cause of an off-by-one length.

> [!watch] Reading a zero-sum idea into every sum problem
> This trick finds stretches whose sum **equals** the starting balance of another moment. It does not apply to "the sum is at most `S`", which is not about equality. Check what your question says about the sum before you reach for the map.

### Check yourself

**1. Predict.**
In the passbook trace, what is the balance after entry 6, and has it been seen before?

<details class="answer">
<summary>Show answer</summary>

The balance after entry 6 is 5 (the previous balance 0 plus 5). It has not been seen before, so the table stores `first[5] = 6` and no stretch is found at this moment.

</details>

**2. Find the bug.**
A program starts with an empty map and does not store the balance 0 at moment 0. What does it print for the book `3 -3`?

<details class="answer">
<summary>Show answer</summary>

It prints 0 instead of 2. After line 1 the balance is 3 (new), and after line 2 it is 0, which also looks new because the starting 0 was never stored. The map never sees a repeat. With `first[0] = 0` the second moment finds the balance 0 at moment 0 and reports the length 2.

</details>

**3. Another bug.**
A student writes `first[balance] = i;` on every step, even when the balance is already in the map. What does the program print for the book `0 0 0`, and what should it print?

<details class="answer">
<summary>Show answer</summary>

The balances are 0, 0, 0, 0. At moment 1 the stored moment is 0, so the length is 1, and then the program overwrites it with 1. At moment 2 it finds 1 and reports 1 again, and so on: the answer is 1. The right answer is 3, the whole book, found by keeping the first moment 0.

</details>

**4. Count by hand.**
How many quiet stretches does the book `1 -1 1 -1` have?

<details class="answer">
<summary>Show answer</summary>

The balances are 0, 1, 0, 1, 0. The value 0 appears three times, which gives `3 · 2 / 2 = 3` pairs. The value 1 appears twice, which gives 1 pair. The total is 4. The stretches are lines 1 to 2, 2 to 3, 3 to 4 and 1 to 4.

</details>

**5. Sizes.**
For `n = 2 · 10^5` lines of value `10^9`, how large can a balance be, and how many quiet stretches can a book have at most?

<details class="answer">
<summary>Show answer</summary>

A balance can be `2 · 10^5 · 10^9 = 2 · 10^14`, far beyond `int`. The number of quiet stretches is largest for a book of zeros: every stretch is quiet, and there are `n(n + 1) / 2`, which is about `2 · 10^10`. Both need `long long`.

</details>

**6. Hash or sort?**
Why does the sorted version of the counting step not need a hash table, and when would you prefer it?

<details class="answer">
<summary>Show answer</summary>

When counting zero-sum subarrays, equal prefix sums form runs after sorting. A run of `c` positions gives `c(c − 1)/2` pairs because the earlier position is always the start. Sorting uses `O(n log n)` comparisons and avoids hash collisions. For a nonzero target, the order of the prefix positions matters. A difference between two values alone cannot tell you which occurred first.

</details>

### Variants and extensions

- **Equal counts of two kinds.** Replace each line by `+1` for one kind and `-1` for the other. A stretch with equal numbers of both kinds is a quiet stretch. This is the usual way a "balanced string" problem is solved.
- **Equal counts of three kinds.** The key is a pair: the number of kind A minus the number of kind B, and kind A minus kind C. A stretch is balanced when the pair of differences is equal at its two ends. The map needs a pair as the key (`std::map<pair<int,int>, int>`).
- **The shortest stretch.** Store the **last** moment instead of the first and take the minimum.
- **Other targets.** The identity is `sum = P[i] - P[j]`. If the stretch sum has to be a given value, ask which earlier prefix value would make the difference right. You now have all the pieces to write that program yourself.
- **Remainders.** If the stretch sum only has to be a multiple of `m`, compare the prefix sums modulo `m` ([[DS-05.03]]).
- **XOR.** The same idea works for XOR, where equal prefix values give a stretch with XOR zero ([[DS-05.05]]).
- **Grids.** Fix the top and bottom rows of a rectangle and the problem becomes this one ([[DS-05.06]]).

### What to practise next

- **Drill 1:** write the longest balanced stretch for a string of two kinds of letters, and test it against a double loop on 100 random strings.
- **Drill 2:** change E2 to print the number of quiet stretches with an even length. (Hint: what extra information does the key need?)
- **Drill 3:** give an input that makes `unordered_map` slow on your machine, then run the sort-based version on it.

### Quick recap

- A stretch sum is `P[i] - P[j]`, which is zero exactly when the two prefix sums are equal.
- Longest quiet stretch: keep the **first** moment of each balance, start with `first[0] = 0`, and take `i - first[P[i]]`.
- Counting quiet stretches: add the number of earlier moments with the same balance, **then** add this moment.
- Sorting the prefix sums gives the same answer: every group of `c` equal values contributes `c(c-1)/2`.
- Balances and counts need `long long`.
- Hash tables can be attacked; `std::map` and sorting cannot.
- The trick is about **equality** of prefix values. Other questions about the sum need a different partner value.
