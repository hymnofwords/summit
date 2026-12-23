---
id: DP-03.01
title: "dp[l][r] filled by interval length"
level: L4
hard: false
prereqs: [DP-02.03]
cues: ["dp[l][r]", "state is a segment of the array", "interval dp", "fill by increasing length", "shrink from both ends", "palindrome by insertions", "minimum insertions to make a palindrome", "answer depends on the inside piece", "loop order for a 2D table", "n squared states"]
---

> [!story] The banner painter
> A sign painter has already painted the word `abcab` on a long banner, and the customer now wants a banner that reads the same from both ends. The painter may add new letters anywhere, but may not erase or move the old ones. How few letters must be added?
>
> Trying every place to add a letter, then every letter, then repeating, grows out of control after a few letters. Yet the answer for this word is just 2, and a table of 15 small numbers finds it.

Many problems ask about a **stretch** of a row: a piece of the word, a run of cards, a block of piles. The answer for the whole row is built from answers for stretches inside it. This section sets up the one tool that handles all of them: a table `dp[l][r]`, one cell for every stretch, filled from short stretches to long ones.

### The picture: peeling a scarf

> [!picture] Peeling a scarf from both ends
> A long scarf lies on a table. To decide whether it is symmetric you look at its two ends. If they show the same colour, fold both away and ask the same question about what is left. If they differ, you must pay to fix one end, and then ask about the scarf with one end taken off.
>
> | On the table | In the program |
> |---|---|
> | the scarf between two fingers | the piece `s[l..r]` |
> | the two ends | `s[l]` and `s[r]` |
> | the cost of fixing the piece | `fix[l][r]` |
> | folding both ends away | `fix[l + 1][r - 1]` |
> | taking off one end | `fix[l + 1][r]` or `fix[l][r - 1]` |
> | a scarf with one thread | a piece of length 1, cost 0 |

![A triangle of cells for the word abcab. Row l and column r hold the fewest insertions for the stretch from l to r. The diagonal is all zeros, the next diagonal all ones, and the corner cell for the whole word holds 2. The corner reads the two cells just below and to its left, both 1.](img/fill.svg)

### The idea in plain words

**One cell for every stretch.** Name each stretch of the word by where it starts (`l`) and where it ends (`r`). There are about `n²/2` stretches. The table `fix[l][r]` holds the answer for the stretch alone, as if the rest of the word did not exist.

**A stretch is answered from smaller stretches inside it.** Look at the two end letters. If they are equal, they can serve as the outer pair of the palindrome, and the stretch costs what the inside costs. If they differ, one of them needs a partner: write a copy of the left letter at the right end, or a copy of the right letter at the left end. That costs one letter and leaves the stretch with one end removed.

**The order of filling matters.** `fix[l][r]` reads cells for *shorter* stretches. If we fill the table in order of **increasing length**, every cell it needs is ready. That is the whole technique: define the stretch, write the recurrence, loop over lengths.

### A tiny example by hand

The word `abcab` has five letters, so there are 15 stretches.

> [!pause] Before the table: predict
> The stretch `abca` (positions 0 to 3) has equal ends. What should its cost be? And what is the cost of `abcab`, whose ends differ?

{{trace: DP-03/fill.trace.md}}

The stretch `abca` costs 1: its ends match, so it costs the same as `bc` inside, and `bc` needs one letter. The whole word `abcab` has differing ends `a` and `b`. Dropping the left end leaves `bcab`, which costs 1; dropping the right end leaves `abca`, which also costs 1. So the whole word costs `1 + 1 = 2`. One palindrome that needs exactly two new letters is `abacaba`: it contains `a b c a b` in order (positions 0, 1, 3, 4, 5), and the letters at positions 2 and 6 are the new ones.

### The precise version

**Minimum insertions to make a word a palindrome.**
1. For every `l`, set `fix[l][l] = 0`.
2. For `len = 2, 3, ..., n` (shortest stretches first), for every `l` with `r = l + len - 1 < n`:
   - if `s[l] == s[r]`: `fix[l][r] = 0` when `len == 2`, otherwise `fix[l + 1][r - 1]`;
   - otherwise: `fix[l][r] = 1 + min(fix[l + 1][r], fix[l][r - 1])`.
3. The answer is `fix[0][n - 1]`.

{{code: DP-03/mend.teach.cpp region=solve}}

Rules to remember:

1. **Fill by length, or fill** `l` **downwards.** Both orders make every needed cell ready. Filling `l` upwards does not.
2. **Pieces of length 1 are the base.** Pieces of length 2 are a special case, because their "inside" is empty.
3. **The table is half empty.** Cells with `l > r` are never read in the main loop, except through the length-2 guard.
4. **Write down the smaller stretches the recurrence reads** before writing any loop. The loops follow from that list.

### Why it works

**In one breath.** A palindrome that contains the stretch as a subsequence either pairs the two end letters with each other, or leaves one of them to be paired with a new letter.

**Proof.** We show `fix[l][r]` is the fewest insertions that make `s[l..r]` a palindrome, by induction on the length.

- *Base case.* A stretch of one letter is already a palindrome, so the cost is 0.
- *Equal ends.* Take any best palindrome built from the stretch. We can arrange that the end letters of the stretch are matched with the two ends of the palindrome (an equal pair can always be moved to the outside without adding letters). Removing that outer pair leaves a palindrome built from the inside stretch, so the cost is at least `fix[l + 1][r - 1]`. And the inside's best palindrome, wrapped in the two end letters, builds one for the whole stretch with the same number of insertions. So the cost is exactly `fix[l + 1][r - 1]`.
- *Different ends.* Some letter must be inserted so that one of the two ends gets a partner. Whichever end it is, taking that end together with its new partner away leaves a palindrome for the stretch with one end removed. So the cost is `1 + ` the cost of one of the two shorter stretches, and the better one of the two is the answer.

**Why the loop order works.** Every cell read by `fix[l][r]` belongs to a stretch of length `len - 1` or `len - 2`. Those lengths were finished in an earlier round.

**Check on the tiny example.** The whole word costs 2 and `abca` costs 1, as in the trace. ✓

### What it costs

There are `n(n + 1)/2` stretches and each costs `O(1)` to fill, so `O(n²)` time and `O(n²)` memory. For `n = 5000` the table has 25 million ints, 100 MB, which is often too much. When a cell reads only the previous two lengths, as here, three diagonals of the table are enough, which brings the memory to `O(n)`. Other interval tables, with a split point, cost `O(n³)` time. Section 03 shows that case.

### Example problem E1: the banner

> **Problem.** Given a word of lower-case letters, find the fewest letters to insert so that it becomes a palindrome.
>
> Limits: `1 ≤ n ≤ 2000`.
>
> Example: `abcab` gives 2. `abca` gives 1. `abcd` gives 3. `aab` gives 1.

**Plan.** The table above, in the fill-by-length order.

The program was compared with a brute force that tries longer and longer palindromes made of the word's own letters and stops at the first one that contains the word as a subsequence. The random inputs have 1 to 7 letters over an alphabet of 1 to 3 letters. The hand-made inputs include a single letter (0), `ab` (1), `aa` (0), `abc` (2), `abcba` (0), `aab` (1), `abca` (1), `abcd` (3), seven equal letters (0) and `abcabca` (2).

**Cost.** `O(n²)` time and memory.

**Contest version.**

{{code: DP-03/mend.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the scarf stops helping
> A scarf can be peeled from its two ends only. Interval problems in general can cut a stretch anywhere in the middle.
>
> | The picture says | What to remember |
> |---|---|
> | the answer depends only on the two ends | for many interval problems it depends on a **split point** inside, and the loop over the split costs another factor `n` |
> | only one piece is left after peeling | with a split point there are two pieces, both smaller |
> | a scarf has a natural end | on a **circle** there is no end; section 04 doubles the row to cut it open |
> | the stretch is a piece of the *input* | sometimes the stretch is a piece of a derived row, such as the piles after merges |

### Mistakes and misconceptions

> [!watch] Looping with l upwards
> With `for l in 0..n-1` and `for r in l+1..n-1`, the cell `fix[l+1][r-1]` has not been computed when it is read, because row `l + 1` comes later. On `abcab` this order gives 1 instead of 2. Filling `l` downwards from `n - 1`, or filling by length, gives the right 2.

> [!watch] Matching the ends greedily
> A greedy two-pointer program inserts a letter at one fixed side whenever the ends differ. On `abb` it inserts at the right end and prints 2, but the right answer is 1: the letter `a` goes at the end, `abba`. Both options must be tried, and the table does it.

> [!watch] Forgetting the length-2 case
> For two equal letters, the "inside" is empty. Reading `fix[l + 1][r - 1]` there reads a cell with `l + 1 > r - 1`. In a zero-filled table it happens to be 0, but in a table filled with a sentinel such as a large number it gives a huge answer.

> [!watch] Using the whole table for a long word
> At `n = 5000` a table of ints is 100 MB. Check the memory limit first, and keep only the diagonals you need if it is tight.

> [!watch] Mixing up pieces of the word and pieces of the answer
> `fix[l][r]` is about the stretch `s[l..r]` alone. It is not the cost of a palindrome that has the whole word inside it.

> [!watch] Moving both ends when they differ
> For `abc` the ends `a` and `c` differ. If you pay 1 and go on with the inside `b`, you get 1, but two letters are needed, as in `cabac`. One insertion repairs only **one** end. The other one is still open, so go to `fix[l+1][r]` or `fix[l][r-1]`.

> [!watch] Printing the wrong cell
> The answer for the complete word stands in `fix[0][n-1]`, the last cell that is filled. Some programs print `fix[n-1][n-1]` out of habit, as in tables that go from left to right. That is the stretch with one letter, and it is always 0.

### Check yourself

**1. Predict.** What is `fix` for the stretch `bcab` (positions 1 to 4 of `abcab`)?

<details class="answer">
<summary>Look at the ends</summary>

1. The ends are `b` and `b`, so the cost is that of the inside `ca`, which is 1.

</details>

**2. True or false.** If the first and last letters are equal, they can be ignored.

<details class="answer">
<summary>What does the recurrence do in that case?</summary>

True for this problem: the cost of the stretch is the cost of the inside. It is not true for every interval problem. Where the cost depends on the ends themselves, they cannot be dropped.

</details>

**3. Find the bug.** A program loops `for l in 0..n-1`, `for r in l+1..n-1` and prints 1 on `abcab`. What is wrong?

<details class="answer">
<summary>Which cell is read before it is written?</summary>

`fix[l + 1][r - 1]` and `fix[l + 1][r]` belong to row `l + 1`, which is filled after row `l`. The loop reads zeros. Fill by length or loop `l` downwards.

</details>

**4. What changes if...** you want the *longest palindromic subsequence* of the word instead?

<details class="answer">
<summary>How are the two problems related?</summary>

The longest palindromic subsequence has length `n - fix[0][n - 1]`: the letters that stay form the palindrome, and each insertion pays for one letter without a partner. For `abcab` that is `5 - 2 = 3`, for example `aba`.

</details>

**5. Compute by hand.** What is `fix` for `abca` and `abcab` in the trace?

<details class="answer">
<summary>Use the table</summary>

`abca` is 1 and `abcab` is 2. In `abca` the outer letters match, and only `bc` needs an insertion.

</details>

**6. Explain it back.** In three sentences, say why we fill the table by increasing length.

<details class="answer">
<summary>Which cells does one cell read?</summary>

A cell reads cells of shorter stretches. If shorter stretches are finished first, each cell finds its inputs ready. Any order with this property works, and by length is the simplest to remember.

</details>

### Change one thing

Change the table so that the two equal-end case also takes the minimum with the other two options. Predict first: does any answer change?

No answer changes. The program in `learn/work/DP-03/demos/v01.py` compares the three variants over all words of length 1 to 7 over three letters: the right order, `l` downwards (0 differences), and `l` upwards (differences on most words, 180 of the 243 words of length 5). On `abcab` the right order, the `l`-upwards order and the `l`-downwards order print 2, 1 and 2.

```text
abcab: right 2, l-upwards 1, l-downwards 2
```

### Variants and extensions

- **Longest palindromic subsequence.** `n` minus the minimum insertions gives the same table seen from the other side.
- **Counting palindromic substrings.** Another `l..r` table, `is[l][r] = s[l] == s[r] && is[l + 1][r - 1]`.
- **Cost on the ends.** If an inserted letter costs differently depending on the letter, the table is the same with different costs.
- **Splits inside.** When the stretch can be cut in two, the table has a third loop. Sections 03 to 06.
- **Top-down form.** The same recurrence with memoisation, as in [[DP-02.06]], fills only the stretches that are reached.

### What to practise next

- Fill the `abcab` table by hand with `l` downwards and check it matches the trace.
- Change the problem to "fewest deletions" and compare the table with the one for insertions.
- Continue with the next section: games on an interval.

### Quick recap

- `dp[l][r]` has one cell per stretch of the row.
- A cell reads cells of shorter stretches, so fill by increasing length or with `l` downwards.
- Two end letters: equal means copy the inside, different means pay and drop an end.
- `O(n²)` states, `O(1)` each: `O(n²)` time and memory.
- A loop over a split point adds another factor `n`.
