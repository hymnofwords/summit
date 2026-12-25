---
id: DP-02.07
title: "Debugging by printing the table, and sequence alignment in linear space"
level: L4
hard: false
prereqs: [DP-02.03]
cues: ["debug a DP", "print the DP table", "find the first wrong cell", "DP gives wrong answer", "compare with brute force on tiny inputs", "sequence alignment", "Needleman-Wunsch", "global alignment score", "gap penalty", "linear space alignment", "Hirschberg's algorithm", "divide and conquer on the table", "reduce DP memory", "two rows", "restore the answer in linear memory"]
---

> [!story] The DP that is almost right
> You have written an edit-distance program. It passes the samples, and the judge says Wrong Answer on test 7, a big test you cannot see. Staring at the code does not help; the recurrence looks right.
>
> The fast way out is to stop guessing. Find the *smallest* input on which your program and a slow program whose correctness you can check by eye disagree. Then print the table for that input and read it, row by row, until the first cell that is wrong.

This section has two parts. The first is a method: **debugging a DP by printing its table**. The second is a technique that rounds off the string problems: **aligning two sequences in linear memory**, which lets you recover the whole answer when the full table is too big to hold.

### The picture: a ledger with a wrong total

> [!picture] An accountant with a ledger
> An accountant finds that the total at the bottom of a ledger is wrong. She does not recompute everything. She checks the first line, then the second, and so on, until she finds the first line whose figure differs from what she expects. Every later error comes from that one.
>
> | In the office | In the DP |
> |---|---|
> | the ledger | the table |
> | a line | a cell |
> | the first line that is wrong | the first cell, in fill order, that differs from the correct table |
> | where the figure came from | the neighbours in the recurrence |
> | a mistake that carries on | one wrong cell makes later cells wrong |

![Two small tables for turning cat into at, side by side. The left is a buggy table whose first column holds zeros. The right is the correct table whose first column holds 0, 1, 2, 3. The first differing cell, row 1 column 0, is circled.](img/debug.svg)

### The idea in plain words

**Debug with tiny inputs.** A DP bug rarely needs a big input. Run both programs on thousands of random inputs of size 1 to 6 and print the first input where they differ. That input is small enough to work on by hand.

**Print the table.** For that tiny input, print the whole table next to the table you worked out by hand. Read in the order the program fills it, and stop at the first difference. Ask which term of the recurrence made that cell, and why.

**Alignment in little memory.** The full alignment table has `n * m` cells. For two sequences of 50 000 letters that is `2.5 * 10^9` cells, too many to store. Two rows give the *score*. To recover the alignment itself, split one sequence in the middle, find where the best alignment crosses the middle using two rows, and solve the two halves.

### A tiny example by hand

Edit distance from `cat` to `at` should be 1: delete the `c`. A buggy program forgets to fill the first column and leaves it at zero. It prints 0.

> [!pause] Before the table: predict
> The first column of the edit-distance table is the cost of turning `c`, `ca`, `cat` into the empty word. What should it contain? Which row will the first wrong cell be in?

{{trace: DP-02/debug.trace.md}}

Reading the tables row by row, row 0 agrees. Row 1 is the first to differ, and the first different cell is column 0. That cell should hold 1 (one deletion) but holds 0. Every wrong cell below and to the right is a consequence.

### The precise version

**A debugging recipe.**
1. Write the slowest correct solution you can: plain recursion or brute force.
2. Write a generator of random tiny inputs.
3. Run both on many inputs and stop at the first mismatch.
4. Shrink the input by hand if you can.
5. Print the table of your program and write the table by hand.
6. Find the first cell where they differ, in fill order.
7. Look at the three things that make a cell: its recurrence, the cells it reads, and the order it is filled in.
8. Fix, then run the comparison again on more inputs.

The usual causes, in order of how often they appear: a base row or column; an off-by-one between a prefix length and a letter index; the wrong direction of a loop; a missing `max` or `min` term; an "impossible" value that overflows; a forgotten modulus.

**Alignment score.** Match scores +2, a mismatch −1, a letter against a gap −2. `score[i][j]` is the best score for aligning the first `i` letters of `a` and the first `j` of `b`. The first row and column are gap costs: `score[i][0] = -2i`.

{{code: DP-02/align.teach.cpp region=solve}}

**Linear memory: divide and conquer.**
1. Split `a` in the middle into a left half and a right half.
2. Compute, with two rows, the last row of the table for the left half against all of `b`. Entry `j` is the best score for aligning the left half with the first `j` letters of `b`.
3. In the same way, compute the last row for the *reversed* right half against the *reversed* `b`. Entry `j` is the best score for aligning the right half with the last `j` letters of `b`.
4. The best alignment passes the middle of `a` at the column `j` that maximises the sum of the left entry at `j` and the right entry at `|b| - j`.
5. Solve the two halves recursively with the split column as the cut in `b`.

The code below does this for the longest common subsequence, which has the same structure:

{{code: DP-02/snippets.cpp region=hirschberg}}

Rules to remember:

1. **Compare on tiny inputs, not big ones.** The smallest failing input is easy to read.
2. **Print in fill order.** The first difference in that order is the cause.
3. **Check the base row and column first.** They are the most common bug.
4. **The reversed half needs the reversed** `b`**.** Both reversed, or the right half answers a different question.
5. **Two rows give a score, not a path.** The path needs the divide-and-conquer or the full table.

### Why it works

**In one breath.** The best alignment of the whole must cross the middle of `a` somewhere in `b`, and the best score to the left of that crossing and the best score to the right add up independently.

**The split.** An alignment of `a` and `b` pairs each letter of `a` with a letter of `b` or a gap. Cut `a` in the middle. The part of the alignment for the left half of `a` uses some prefix `b[1..j]` of `b`, and the part for the right half uses the rest. Their scores add. For a fixed `j` the best left part is the entry of the left row, and the best right part is the entry of the reversed row. The best whole alignment is the best `j`. That is why the two halves can be solved independently once `j` is known.

**The work doubles at most.** The first level computes `(n / 2) m` cells for the left half and `(n / 2) m` for the right half, so `n m` in total. The next level has two subproblems with `(n / 2)` letters and lengths `j` and `m - j` of `b`, which together cost `n m / 2`. Then `n m / 4`, and so on. The total is `n m (1 + 1/2 + 1/4 + ...) = 2 n m`, so about twice the work of the plain table, with memory `O(n + m)`.

**Check on the tiny example.** In the table above, the first differing cell is the first column of row 1, and fixing it makes every cell below match. ✓

### What it costs

The plain table: `O(n m)` time and memory. Two rows: `O(n m)` time and `O(m)` memory, but only the score. Divide and conquer: about `2 n m` time and `O(n + m)` memory, and the path. The table below runs the three methods on random words and counts the cells.

{{code: DP-02/align.run.md}}

The divide-and-conquer version stores at most about `4 (m + 1)` numbers at a time and does twice the work of the two-row version, and the lengths agree in every case.

### Example problem E1: matching DNA

> **Problem.** Two words are aligned by lining up letters. A matching pair scores +2, a mismatching pair −1, and a letter against a gap −2. Print the largest total score.
>
> Limits: lengths up to 5 000.
>
> Example: `gattaca` and `gtca` give 2. `ab` and `ab` give 4. `abc` and `cba` give 0.

**Plan.** The table of prefixes, with the three moves: line the letters up, a gap in `b`, a gap in `a`. Only two rows are needed for the score.

The program was compared with a brute force that tries every alignment recursively, with no table. The random inputs have two words of 1 to 7 letters over 2 to 4 letters. The hand-made inputs include the same letter twice (2), two different letters (−1), equal words (6), `abc` against its reverse (0), `aaaa` against `a` (−4), `ab` against `ba` (−2), `acgtac` against `acttac` (9) and two words with no letter in common (−7).

**Cost.** `O(n m)` time, `O(m)` memory.

**Contest version.**

{{code: DP-02/align.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the ledger stops helping
> The ledger explains debugging. It leaves out some details.
>
> | The picture says | What to remember |
> |---|---|
> | find the first wrong line | the first wrong cell in *fill order*, not necessarily the first you notice |
> | one wrong cell causes the rest | several independent bugs can show different first cells in different tests |
> | the accountant knows the right figure | you need a correct table, by hand or from a brute force |
> | recomputing is a waste | for a tiny input, recomputing by hand is the fastest tool |
> | memory is the only issue | divide and conquer doubles the time to save memory |

### Mistakes and misconceptions

> [!watch] Testing only on big inputs
> Your alignment is wrong for two words of 1000 letters. The table has a million cells, and nobody reads them. Shorten the words as long as the error stays. Often three or four letters are enough, and that is a table of 5 × 5 which you can fill in by hand and compare.

> [!watch] Believing the recurrence before the base cases
> For `cat` and `at` the buggy program prints 0 although the answer is 1. The recurrence was right. The first column was wrong.

> [!watch] Printing in the wrong order
> The program fills row by row, but your debug loop prints column by column. The first wrong number on the screen is then not the first wrong cell. You repair a place that only inherited the error. Print in the order of filling, with row and column labels, and look at the **first** difference.

> [!watch] Forgetting to reverse `b` for the right half
> Aligning the reversed right half of `a` against the unreversed `b` answers a different question. Both must be reversed so that the entries mean "the last `j` letters".

> [!watch] Keeping only the left row
> The cut column is the maximum of *left plus right* at each column. For the common subsequence the left row never decreases along `b`, so its maximum alone always sits at the last column and the cut would always be at the end of `b`.

> [!watch] Expecting the path from two rows
> You keep only two rows to save memory, and the score is right. Then you want to print the aligned letters. But the way back leads through all rows, and they are overwritten. For the letters you need the full table, or the divide-and-conquer version, which works in linear space.

> [!watch] Zeros where the gap costs belong
> Alignment scores can be negative. A first row and column of zeros make gaps at the start free: `aaaa` against `a` scores 2 instead of −4. Use the gap costs as the base row and column.

### Check yourself

**1. Predict.** For `a` and `a`, what is the alignment score with match +2?

<details class="answer">
<summary>Line the two letters up</summary>

2. The two letters match, and no gap is needed.

</details>

**2. True or false.** If your DP and the brute force disagree only on large inputs, the bug cannot be in the base cases.

<details class="answer">
<summary>When does a base case show?</summary>

False. A base case is used by the first row and column of every input, but its error may only matter for inputs where the best path goes through it. Try many tiny inputs first.

</details>

**3. Find the bug.** An alignment program initialises the first row and column with 0. What does it print for `aaaa` and `a`?

<details class="answer">
<summary>What should the first column hold?</summary>

It prints 2 instead of the right answer −4. The first column should hold the gap costs `0, -2, -4, ...`: aligning `i` letters against nothing costs `-2i`. With zeros there, the gaps are free.

</details>

**4. What changes if...** the gap penalty is −1 instead of −2?

<details class="answer">
<summary>Is a gap cheaper than a mismatch?</summary>

Gaps become cheaper, so alignments use more of them. For `gattaca` and `gtca` the score is 5 with penalty −1 and 2 with penalty −2.

</details>

**5. Compute by hand.** For the words `ab` and `ba`, what is the alignment score with match +2, mismatch −1, gap −2?

<details class="answer">
<summary>Compare two ways to align</summary>

−2. Aligning letter to letter gives two mismatches, −2. Using gaps gives one match and two gaps, `2 - 2 - 2 = -2`. Either way −2.

</details>

**6. Explain it back.** In three sentences, say why divide and conquer finds the alignment in linear memory.

<details class="answer">
<summary>What does the middle row tell you?</summary>

The last rows of the left and right halves tell where the best alignment crosses the middle of `a`. That fixes a point in `b`, and the two halves become independent smaller problems of the same kind. Each level needs only two rows, so the memory stays linear while the time at most doubles.

</details>

### Change one thing

Align `gattaca` with `gtca` for different gap penalties. Predict first: does a cheaper gap raise or lower the best score?

The best scores are 5, 2, −1 and −7 for penalties −1, −2, −3 and −5. A cheaper gap raises the score, because the alignment of the two words needs three gaps. Output of `learn/work/DP-02/demos/variations.py`:

```text
gattaca/gtca score for gap penalty -1,-2,-3,-5: [5, 2, -1, -7]
```

### Variants and extensions

- **Affine gaps.** A gap costs an opening fee plus a price per letter; the table keeps three values per cell.
- **Local alignment.** Allow the score to restart at 0 and take the best cell; this finds similar parts rather than aligning the whole.
- **Banded alignment.** When the words are known to be close, fill only a band around the diagonal.
- **The path from the full table.** Walk back from the corner, as for LCS.
- **Memory limits in contests.** The same two-row trick works for any DP whose rows depend only on the previous row.
- **Stress testing.** The debugging recipe is the same as the stress-test pipeline of the contest-craft articles.

### What to practise next

- Take a DP of your own that gave a wrong answer once, and find the smallest input on which it fails.
- Write the left and right rows for a small pair of words by hand and find the cut column.
- You have finished the classics of dynamic programming. The next article, interval DP, works on a table of ranges.

### Quick recap

- To debug a DP: compare with a brute force on tiny random inputs, print both tables, and find the first differing cell in fill order.
- Check base rows and columns, index shifts, loop direction and missing terms first.
- Two rows give the score of an alignment in `O(m)` memory.
- Divide and conquer finds the cut in `b` from two rows (left half forward, right half reversed) and solves both halves; the time at most doubles and the memory is linear.
- A larger gap penalty lowers the alignment score.
