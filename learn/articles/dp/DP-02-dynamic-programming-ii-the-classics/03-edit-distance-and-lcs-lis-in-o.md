---
id: DP-02.03
title: "Edit distance and LCS, and LIS in O(n log n)"
level: L4
hard: false
prereqs: [DP-02.01]
cues: ["edit distance", "Levenshtein distance", "longest common subsequence", "LCS", "dynamic programming on two strings", "table of prefixes", "print the subsequence not only its length", "walk back through the table", "longest increasing subsequence", "LIS in n log n", "tails array", "lower_bound", "patience sorting", "fewest piles", "diff of two files", "minimum edits to turn one word into another", "restore the answer"]
---

> [!story] Two versions of a file
> A teacher keeps two versions of a poem. The second version has a few words changed, one line removed and one added. She wants a tool that shows the *differences*: the smallest list of changes that turns the first version into the second. The first attempt is to try every list of changes. For two words of length 10 that is already millions of lists, and for two files of 5 000 lines it is hopeless.
>
> The fix is to compare *prefixes*. Ask a smaller question first: how different are the first `i` letters of one text from the first `j` letters of the other? There are only `(n + 1)(m + 1)` such questions, and each is answered from three neighbours.

This section covers three classics that share one idea. **Edit distance** counts the fewest edits between two texts. The **longest common subsequence (LCS)** finds the most that two texts have in common. The **longest increasing subsequence (LIS)** finds the longest rising run in one sequence, with a faster method than the obvious one.

### The picture: two rails and string between them

> [!picture] Matching letters on two rails
> Write the first word on a top rail and the second on a bottom rail. You may tie a string from a letter on top to an equal letter on the bottom. Strings may not cross, because the letters must stay in order. The most strings you can tie is the LCS. Every letter without a string has to be deleted from the top word or inserted into the bottom word, which is why the edit distance and the LCS are cousins.
>
> | On the rails | In the program |
> |---|---|
> | the top and bottom words | `a` and `b` |
> | a string from letter `i` to letter `j` | a matched pair `a[i] == b[j]` |
> | strings may not cross | the subsequence keeps the order |
> | the strings tied so far | one cell of the table, `len[i][j]` |
> | untied letters | the deletions and insertions |

![Two rails with the words BANANA on top and ATANA below. Four strings join the matching letters A to A, A to A, N to N and A to A, and they do not cross.](img/lcs.svg)

### The idea in plain words

**A table of prefixes.** Let `len[i][j]` be the LCS length of the first `i` letters of `a` and the first `j` letters of `b`. Look at the last letters, `a[i]` and `b[j]`. If they are equal, tie them: the answer is one more than for the shorter prefixes. If they differ, at least one of them is unmatched, so drop the last letter of `a`, or of `b`, and take the better.

**Edit distance is the same table with a price.** Look at the last letters again. You may delete the last letter of `a`, insert the last letter of `b`, or keep or replace the last letter of `a`. Each choice leaves a smaller question and costs 1, or 0 for a free keep.

**Increasing subsequences without a table.** A rising run is not about two words, but a similar idea applies: for each length `k`, remember the *smallest possible last value* of a rising run of length `k`. Those values stay in order, so one binary search puts a new number in its place.

### A tiny example by hand

Words `BANANA` and `ATANA`. Here is the LCS table. Each cell is filled from the cell diagonally up and left (if the letters match) or from the better of the cell above and the cell to the left.

> [!pause] Before the table: predict
> The last letters are `A` and `A`, and they match. What does that say about the bottom-right cell compared with the cell above and to the left of it?

{{trace: DP-02/lcs.trace.md}}

The bottom-right cell is 4, and walking back from it takes the letters A, N, A and A. To *print* a common subsequence, not only count it, walk from the corner: on a match, take the letter and go diagonally; otherwise move to the neighbour with the larger value.

Here is the edit-distance table for turning FLOUR into FLOWER.

{{trace: DP-02/edit.trace.md}}

The first row and column are the cost of building or removing a whole prefix: `d[0][j] = j` inserts, `d[i][0] = i` deletes. The answer, 2, is in the corner: replace `U` by `W` and insert `E`.

### The precise version

**LCS.** `len[i][j] = len[i-1][j-1] + 1` if `a[i] == b[j]`, otherwise `max(len[i-1][j], len[i][j-1])`. The first row and column are 0.

{{code: DP-02/snippets.cpp region=lcs-restore}}

**Edit distance.** `dist[i][j]` is the minimum of `dist[i-1][j] + 1`, `dist[i][j-1] + 1` and `dist[i-1][j-1] + (a[i] != b[j])`. The first row is `0, 1, 2, ...` and the first column too.

{{code: DP-02/snippets.cpp region=edit-distance}}

**LIS in** `O(n log n)`**.** Keep `tails`, where `tails[k]` is the smallest possible last value of a strictly increasing subsequence with `k + 1` numbers among those seen. For each number `x`, find the first position in `tails` whose value is at least `x` (`lower_bound`). If there is none, append `x`; otherwise replace that value by `x`. The length of `tails` at the end is the LIS length.

{{trace: DP-02/lis.trace.md}}

To recover the subsequence itself, store with every number the position of the number that ended the subsequence one shorter:

{{code: DP-02/snippets.cpp region=lis-restore}}

Rules to remember:

1. **The tables use prefix lengths.** Cell `(i, j)` talks about `i` and `j` letters, so the letter `a[i - 1]` in 0-indexed code.
2. **Fill the first row and column.** They are the base cases. Without them every cell below is wrong.
3. **Strict or not.** For "strictly increasing" use `lower_bound`. For "non-decreasing" use `upper_bound`.
4. `tails` **is not the answer sequence.** Its length is the answer. Its values are only the best endings so far.
5. **Walking back needs the full table.** A two-row table gives the length only.

### Why it works

**In one breath.** Any best answer for two prefixes is a best answer for a smaller pair of prefixes plus one decision about the last letters, so the table can be built from small to large.

**LCS.** Take a longest common subsequence of `a[1..i]` and `b[1..j]`. If `a[i] = b[j]`, there is an optimal one that ties them: if the subsequence did not use `a[i]` or `b[j]`, appending this pair would make it longer, a contradiction; if it used `a[i]` for another letter `b[k]` with `k < j`, we can re-tie `a[i]` to `b[j]` at no loss. Removing the tied pair leaves a common subsequence of the shorter prefixes, so the best has length `len[i-1][j-1] + 1`. If `a[i] != b[j]`, they cannot be tied together, so the last letter of `a` or of `b` is unmatched, and the best is the larger of the two shorter prefixes.

**Edit distance.** Look at the last step of an optimal edit script. It deletes the last letter of `a`, or inserts the last letter of `b`, or handles both last letters (a free keep if equal, a replacement if not). Each leaves an optimal script for a smaller pair of prefixes, which is the recurrence.

**LIS list.** The list `tails` is increasing: if a subsequence of length `k + 1` ends with value `v`, then dropping its last number gives one of length `k` ending below `v`, so `tails[k - 1] < tails[k]`. A new number `x` can extend a subsequence of length `k` exactly when `tails[k - 1] < x`, which gives length `k + 1`. The first position with `tails[k] >= x` is the length for which `x` is a better (smaller or equal) ending, so replacing keeps every entry the smallest possible. If no position has `tails[k] >= x`, `x` extends the longest one.

**Piles.** Place cards on piles so that a card goes on a pile only if its top card is strictly larger. The fewest piles equals the length of the longest *non-decreasing* subsequence. Two cards `a <= b` with `a` earlier cannot share a pile (the later one would have to be strictly smaller), so a non-decreasing run of length `L` needs `L` piles. And the list `tails`, built with `upper_bound`, is exactly the greedy placement on the leftmost pile that accepts the card, which never uses more piles.

**Check on the tiny example.** In `BANANA` and `ATANA`, `len[6][5] = len[5][4] + 1 = 3 + 1 = 4` because the last letters match. ✓

### What it costs

LCS and edit distance: `O(n m)` time and `O(n m)` memory for the full table, `O(m)` for the length only (two rows). LIS: `O(n log n)`. The next table counts the work of the double loop against the `tails` method on random sequences.

{{code: DP-02/lis.run.md}}

At 200 000 numbers the double loop would need about `2 * 10^10` comparisons, over ten thousand times more than the list.

### Example problem E1: matching words

> **Problem.** You are given two words. You may delete letters from either word. Print the fewest deletions, in total, that make the two words equal.
>
> Limits: lengths up to 5 000, lowercase letters.
>
> Example: `plumber` and `slumber` give 2 (delete `p` and `s`). `kitten` and `sitting` give 5.

**Key observation.** What remains is a common subsequence of both words. The most letters you can keep is the LCS, so the deletions are `|a| + |b| - 2 * LCS`.

**Plan.** Compute the LCS length with two rows, then print `|a| + |b| - 2 * LCS`.

{{code: DP-02/delonly.teach.cpp region=solve}}

The program was compared with a brute force over all subsequences of the first word. The random inputs have two words of 1 to 9 letters over an alphabet of 2 to 4 letters. The hand-made inputs include equal words (0), different single letters (2), `abc` against its reverse (4), `aaaa` against `aa` (2), words with no letter in common (8), `abab` against `baba` (2), and `abcbdab` against `bdcaba` (5).

**Cost.** `O(n m)` time, `O(m)` memory.

**Contest version.**

{{code: DP-02/delonly.contest.cpp region=snippet}}

### Example problem E2: the fewest piles

> **Problem.** Cards come one at a time. You may place a card on an existing pile if the top card of that pile is strictly larger, or start a new pile. Print the fewest piles you can end with.
>
> Limits: `n ≤ 2 * 10^5`, values up to `10^9`.
>
> Example: `5 2 8 6 3 6 9 7` gives 4. `3 1 4 1 5 9` gives 4. `2 2 2 2` gives 4.

**Key observation.** The fewest piles equals the length of the longest non-decreasing subsequence (see the proof above). Use the `tails` list with `upper_bound`.

{{code: DP-02/piles.teach.cpp region=solve}}

The program was compared with a backtracking search that tries every pile for every card. The random inputs have 1 to 9 cards with values up to 10. The hand-made inputs include one card (1), increasing cards (3), decreasing cards (1), equal cards (4), `3 1 4 1 5` (3), `6 2 5 1 7 3` (3), `1 3 2 4 3 5 4` (4) and `5 4 3 2 1 1 2 3` (4).

**Cost.** `O(n log n)`.

**Contest version.**

{{code: DP-02/piles.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the rails stop helping
> The two-rail picture explains the tables. It leaves out some details.
>
> | The picture says | What to remember |
> |---|---|
> | strings join equal letters | edit distance also allows replacing a letter, which no string shows |
> | the longest set of strings is unique | many longest common subsequences can exist; the table finds one |
> | letters stay in order | a *substring* is a different problem: it must be contiguous |
> | one rail pair | the table is for two words; three words need a three-dimensional table |
> | the list of smallest endings is the answer | the list gives the length; the numbers in it need not form a subsequence |

### Mistakes and misconceptions

> [!watch] Forgetting the first row and column
> For `cat` and `at` the answer is 1 (delete the `c`). If the first column starts at 0 instead of `0, 1, 2, 3`, the program prints 0. The debugging section shows the two tables side by side.

> [!watch] Using the wrong comparison for the boundary
> With `lower_bound` instead of `upper_bound`, equal cards count as extending a run. For `2 2 2 2` the piles program prints 1 instead of 4.

> [!watch] Reading the list as the subsequence
> For the input `2 5 3 1` the final list is `1 3`. The 1 comes after the 3 in the input, so `1 3` is not a subsequence. The length (2) is right; the numbers are not an answer. Use the stored predecessors.

> [!watch] Mixing up deletions-only and edit distance
> `kitten` to `sitting`: with only deletions the cost is 5, with replace and insert it is 3. A deletions-only question needs `|a| + |b| - 2 LCS`; an edit-distance question needs the three-way table.

> [!watch] Off by one in the indices
> The table has `n + 1` rows and `m + 1` columns, and cell `(i, j)` compares `a[i - 1]` with `b[j - 1]`. Comparing `a[i]` with `b[j]` skips the first letters and reads past the end of the word.

> [!watch] Confusing subsequence with substring
> `AGGTAB` and `GXTXAYB` share the subsequence `GTAB` (length 4). A common *substring* would have to be consecutive and is shorter.

> [!watch] Using the double loop for a large sequence
> For 200 000 numbers it needs about `2 * 10^10` comparisons, over ten thousand times more than the list. Use the binary search.

### Check yourself

**1. Predict.** What is the LCS length of `ab` and `ba`?

<details class="answer">
<summary>Can both letters be kept?</summary>

1. Keeping `a` or `b` is possible, but keeping both would need them in the same order in both words.

</details>

**2. True or false.** The final `tails` list is always a longest increasing subsequence of the input.

<details class="answer">
<summary>Try 2 5 3 1</summary>

False. For `2 5 3 1` the list is `1 3`, but the 1 comes after the 3. Only its length is the answer.

</details>

**3. Find the bug.** An edit-distance table is filled with `dist[i][0] = 0` for the first column. What does it print for `cat` and `at`?

<details class="answer">
<summary>What does the first column stand for?</summary>

0 instead of 1. The first column should be `0, 1, 2, 3`: building the empty word from `i` letters costs `i` deletions.

</details>

**4. What changes if...** a replacement costs 2 instead of 1?

<details class="answer">
<summary>Which term of the minimum changes?</summary>

Replace the `+ 1` in the diagonal term by `+ 2`. A replacement is then as dear as a deletion plus an insertion, and the edit distance equals `|a| + |b| - 2 LCS`.

</details>

**5. Compute by hand.** What is the fewest piles for `4 4 3 1`?

<details class="answer">
<summary>Longest non-decreasing run</summary>

2. The longest non-decreasing subsequence is `4 4` (length 2), so 2 piles: one for `4 3 1` and one for the second 4.

</details>

**6. Explain it back.** In three sentences, say why the cell `(i, j)` of the LCS table needs only three neighbours.

<details class="answer">
<summary>What can happen to the last letters?</summary>

Either the last letters are tied, or at least one of them is not in the common subsequence. Tying them leaves the pair of shorter prefixes `(i-1, j-1)`. Not tying them means dropping the last letter of one word, which is `(i-1, j)` or `(i, j-1)`. No other cases exist.

</details>

### Change one thing

Compare the answer to E1 for `kitten` and `sitting` with the edit distance of the same words. Predict first: which is larger, and by how much?

The deletions-only answer is 5 and the edit distance is 3. Allowing a replacement lets you fix a letter in one step where deletion and insertion would take two. For `plumber` and `slumber` the deletions-only answer is 2. Output of `learn/work/DP-02/demos/variations.py`:

```text
kitten/sitting: deletions only 5 edit distance 3
plumber/slumber: 2
```

### Variants and extensions

- **Weighted edits.** Give each of the three moves its own cost; the table stays the same.
- **Printing an edit script.** Walk back through the full table and record which neighbour each cell came from.
- **Longest common substring.** Reset the cell to 0 when letters differ and keep the largest cell.
- **LIS with weights.** Each number has a weight; the best total weight needs a data structure over values (later articles).
- **Longest non-decreasing subsequence.** `upper_bound` instead of `lower_bound`.
- **Memory.** The length needs two rows; the sequence itself can be found in linear memory, as the last section shows.

### What to practise next

- Fill the LCS table of two six-letter words by hand, then walk back from the corner to print one subsequence.
- Change `lower_bound` to `upper_bound` in the LIS list and predict what changes on `2 2 2 2`.
- Continue with the next section: weighted interval scheduling and designing states.

### Quick recap

- Compare prefixes: cell `(i, j)` answers the question for the first `i` and `j` letters.
- LCS ties equal last letters, or drops one letter. Edit distance chooses among delete, insert and keep-or-replace.
- Walk back through the full table to print the answer; two rows give only the length.
- LIS keeps the smallest possible ending for each length and uses a binary search: `O(n log n)`.
- Strict increase uses `lower_bound`; non-decreasing uses `upper_bound`. The fewest piles equals the longest non-decreasing run.
