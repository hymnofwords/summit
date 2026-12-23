---
id: ADH-03.02
title: "Building small cases by hand"
level: L2
hard: false
prereqs: [ADH-03.01]
cues: ["building small cases by hand", "small cases", "try n = 1, 2, 3", "make a table", "experiment and conjecture", "brute force to see the pattern", "enumerate all answers for small n", "smallest valid answer", "wishful thinking", "make it easier", "pattern that breaks for odd n", "complement symmetry", "count the answers", "explorer program", "look at the answers before coding"]
---

### Make it small enough to see

A constructive problem usually arrives with big limits: `n` up to `2·10^5`, a grid of a million cells. You cannot see anything at that size. The cure is old and simple: **shrink the problem until you can see all of it**, solve that, and look at what your solutions have in common.

Shrinking is not a trick for beginners. Strong contestants do it on almost every constructive problem. The routine is:

1. Set the size to 1, then 2, then 3, then 4. Work each case out **by hand**, on paper.
2. Put the results in a **table**, one row per size, so you can look down the columns.
3. Ask the table questions. How many answers are there? Does the number follow a rule? What is the simplest answer for each size? What changes from one size to the next?
4. State a **guess** (mathematicians say *conjecture*) and test it on the next size, by hand or by a short program.
5. Keep the guess only if it survives. When it fails, the failure is the most useful thing you have learned.

This section applies the routine to one problem throughout, so you can see each step. The problem: *put marks in an `n` by `n` grid so that every row and every column holds exactly `k` marks.* It is not a famous problem. It was chosen because the small cases are easy to draw, but the pattern behind them is hard to guess at first.

Two warnings come with the routine, and they decide whether it works. First, small cases can **mislead**: a pattern that holds for `n = 2, 3, 4` may break at `n = 5`. Second, a table is only as good as its entries: a single wrong entry, written by hand, sends you chasing a rule that does not exist. So the best explorers have a **program** that fills the table for them, tested against the cases they did by hand.

> [!picture]
> **Everyday picture: small swatches before the whole quilt.** A quilter who wants a giant pattern does not start sewing the big thing. They cut a few small squares first, lay them side by side, and see how the colours play. A swatch costs ten minutes. A wrong decision found in the finished quilt costs a week. Small cases are the swatches of a constructive problem.
>
> | At the quilting table | In the problem |
> |---|---|
> | a swatch | the problem at a small size such as `n = 3` |
> | laying swatches side by side | a table of sizes and their answers |
> | noticing which swatches repeat | spotting symmetry or a common shape |
> | a sample board of every possible swatch | a brute-force program that lists all answers |
> | "will it still look right when it is large?" | testing the guess on a bigger case |
> | a pattern that looks right on three swatches but fails on the fourth | a conjecture that breaks at the next size |

![Three small grids with two marks in every row and column: the 2 by 2 grid is all marks, the smallest 3 by 3 grid is 011, 101, 110, and the smallest 4 by 4 grid is 0011, 0011, 1100, 1100. A dashed square for a large unknown n sits at the right with a question mark.](img/swatches.svg)

### The idea in plain words

**Do the smallest cases by hand, even if they look silly.** For `n = 1`, the grid has one cell. With `k = 1` the cell holds a mark. With `k = 2` it is impossible: a row of length 1 cannot hold 2 marks. With `k = 0` the grid is empty. Writing these down fixes the rules in your head, including the boundaries: `k = 0` and `k = n` are always possible (empty and full), and `k > n` never is.

**Tables answer questions before you ask them.** Make columns for the size and for each thing you can measure: how many answers exist, what the smallest one looks like. You do not know yet which column will matter. For this problem a column for `k = 1` and a column for `k = 2` already show something.

**A count is a clue.** For `k = 1`, each row has one mark and each column has one mark, so the marks form a **permutation**: row `i` has its mark in column `p_i`, and no two rows share a column. The number of answers is `n!`: 1, 2, 6, 24, 120. For `k = 2` the counts are 0, 1, 6, 90, 2040. These numbers look unrelated until you put `k = 1` and `k = 2` side by side at `n = 3`: both are 6. That is no accident. Take any answer for `k = 1` and **swap marks and blanks** (draw a mark where there was none, and the reverse). Every row now has `n − 1` marks and so does every column. In general, swapping gives a pairing between the answers for `k` and for `n − k`. So the table has a **symmetry**: `count(n, k) = count(n, n − k)`. Once you see it, you only need to explore half of the table.

**A brute-force explorer.** Write a short program that tries everything for small `n`, rejects every candidate that fails the checker, and counts or lists the survivors. For this problem, fill the grid row by row, choose each row among the bit patterns with exactly `k` ones, and skip any choice that puts more than `k` marks in some column. Three habits make it trustworthy:

- Test the explorer on the cases you did by hand. If it says there is one grid for `n = 2, k = 2`, and you drew one, good.
- Test it against a still simpler explorer where you can. Here, for `n ≤ 4`, a loop over all `2^(n·n)` grids is quick, and the two must agree.
- Print the answers in a **fixed order** (here, rows compared as text). That makes "the smallest answer" meaningful, and the smallest answer is often the easiest one to read patterns from.

**Look at the smallest answers.** For `k = 2` they are `11 / 11` for `n = 2`, then `011 / 101 / 110` for `n = 3`, then `0011 / 0011 / 1100 / 1100` for `n = 4`. The third looks like a clear rule: **blocks of two identical rows**, with the marks moving to the left as you go down. That is a guess worth testing.

**Test the guess on the next size.** Run the explorer for `n = 5`: the smallest grid is `00011 / 00011 / 01100 / 10100 / 11000`. The first two rows are still a pair, then the pairs stop. The rule "pairs of identical rows" works only when `n` is even; for odd `n` something else has to give. At `n = 6` the pairs come back (`000011 / 000011 / 001100 / 001100 / 110000 / 110000`). So the correct description of this particular family has to treat odd `n` differently, and a rule built only from `n = 2, 3, 4` would have been wrong at 5. That is exactly the kind of failure the table is there to find.

**What to do with a failed guess.** Do not throw it away. Ask *why* it failed. Here the reason is clear: rows come in identical pairs only if you can split `n` rows into pairs. A cleaner idea, that works for any `n`, will be the subject of the next section: put the marks on neighbouring diagonals that wrap round the edge.

**Know when to stop exploring.** Small cases tell you what to try. They do not prove anything. When a guess has survived all sizes you can reach, move on to a construction you can describe in one sentence, and to a reason why it works for every size ([[ADH-03.03]]).

### The precise version

A checker for the grid, a row-by-row search that counts the answers and keeps the first one, and a function that returns the smallest answer:

{{code: ADH-03/smallcases.cpp region=check-grid}}

{{code: ADH-03/smallcases.cpp region=count-and-list}}

{{code: ADH-03/smallcases.cpp region=smallest-grid}}

{{trace: ADH-03/smallcases.trace.md}}

The first table counts the answers for `k = 1` and `k = 2` and for `n` from 1 to 5. The next lines print the smallest grid for `n = 2, 3, 4` with `k = 2`. The last line reports that the search agreed with a loop over every possible grid for all `n ≤ 4` and every `k`, and that the smallest grids pass the checker.

### Example 1 · The first sizes by hand

Draw the grids for `k = 2`.

- `n = 1`: a row of length 1 cannot hold 2 marks. **No answer.**
- `n = 2`: each row has two cells and needs two marks, so every cell is marked. The columns then have two marks each. **One answer**: the full grid.
- `n = 3`: each row has one blank. The three blanks must be in three different columns, otherwise some column would have fewer than two marks. So the blanks form a permutation, and there are `3! = 6` ways. The smallest, as text, has the blanks on the main diagonal: `011 / 101 / 110`.

The table so far: `n = 1: 0 ways, n = 2: 1 way, n = 3: 6 ways`. The hand work already shows the idea behind the symmetry: with `n = 3` and `k = 2`, the **blanks** play the role that the marks play when `k = 1`. That is the complement argument, found by looking at one drawing, before any program.

For `n = 3, k = 1` the marks form a permutation matrix. Flip every cell of `011 / 101 / 110` and you get `100 / 010 / 001`, which is one of them. The same flip turns every `k = 2` grid into a `k = 1` grid, and back.

### Example 2 · Letting the program fill the table

By hand, `n = 4, k = 2` is already tiring: 90 grids. This is where a program earns its keep.

The explorer places rows one at a time. For each row, it tries every bit pattern with exactly `k` ones. It keeps a count of how many marks each column has received so far, and rejects a pattern that would push a column above `k`. At the bottom, every column must have exactly `k`. The search looks heavy, but the pruning cuts most branches early, and it finishes at once for `n` up to 5 or 6.

The counts it prints:

| `n` | `k = 1` | `k = 2` |
|---:|---:|---:|
| 1 | 1 | 0 |
| 2 | 2 | 1 |
| 3 | 6 | 6 |
| 4 | 24 | 90 |
| 5 | 120 | 2040 |

The `k = 1` column is `n!`, as predicted by the permutation argument. The `k = 2` column starts 0, 1, 6, then jumps to 90 and 2040. At `n = 3`, `count(3, 1) = count(3, 2) = 6`, exactly as the complement symmetry says.

Two checks make the table trustworthy. The program agreed with the full loop over all `2^(n·n)` grids for `n ≤ 4`, which is 65,536 grids at `n = 4`. And the values at `n = 2` and `n = 3` match the ones you drew by hand. If either check had failed, the first thing to suspect would be the explorer, not the problem.

### Example 3 · A pattern that fails at the next size

The smallest `k = 2` grids, read as text:

| `n` | smallest grid |
|---:|---|
| 2 | `11 / 11` |
| 3 | `011 / 101 / 110` |
| 4 | `0011 / 0011 / 1100 / 1100` |

A tempting rule from the last row: *"rows come in identical pairs, and each pair has its two marks in a block that moves left as you go down."* Test it on `n = 5` by running the explorer. The answer is `00011 / 00011 / 01100 / 10100 / 11000`. The first pair appears, then the third row `01100` is alone and the next two rows `10100`, `11000` are different. The rule fails.

What did the failure teach? The pairing of rows cannot go on forever when `n` is odd, since an odd number of rows cannot be cut into pairs. Run `n = 6` and the pairs return: `000011 / 000011 / 001100 / 001100 / 110000 / 110000`. A rule that fits all of `n = 4, 5, 6` would have to treat even and odd `n` separately, and it would be hard to state. That is a signal to **stop describing the smallest answer** and look for *any* answer with a rule that works for every `n`. The smallest answer was a good tool for exploring, and a poor target for the final solution.

This move, **using the smallest answer to explore and then switching to a cleaner construction**, is typical. The explorer showed what is possible. The clean rule is what you will code.

> [!why]
> **Why small cases are worth the time.** A constructive problem asks for a rule that works for every size. Evidence for a rule has to come from somewhere, and small cases are the only evidence you can inspect completely. If the rule fails at size 4, you learn it for the price of a few drawings. If you skip them and build the rule from an idea alone, the same failure shows up as a wrong answer on the judge, with no information about where it broke. There is also a deeper reason: a rule that works for sizes 1 to 6, every one checked by an independent program, is unlikely to be an accident. It is not a proof, but it is a strong filter, and it makes the proof that follows much easier to find.

### What it costs

| Task | Time | Notes |
|---|---|---|
| a table for `n ≤ 4` by hand | a few minutes | enough to spot symmetries |
| the row-by-row explorer | exponential, tiny `n` only | `n ≤ 6` or 7 is comfortable |
| a loop over all `2^(n·n)` grids | `O(2^(n·n))` | `n ≤ 4` only, a cross-check |
| the final construction | `O(n²)` to print the grid | output size is the limit |

The explorer's job is to be **right**, not fast. It runs once, on sizes where speed does not matter. The solution you submit is the construction, and its running time is the size of the output.

### Where the picture breaks

- **A swatch is a copy of the quilt.** A small case is only a copy of the big problem if the rules do not change with size. Some rules do (for example, "even versus odd `n`"), and then the swatch is a different problem.
- **Swatches do not tell you what is on the other side of the wall.** There may be behaviour that only appears at size 10 or 100, for example once a number has two digits. Test the final rule on at least one medium size by program.
- **Quilters can see the whole swatch.** You see only what you print. A table with the wrong columns can hide the very pattern you need.
- **A swatch has no wrong entries, a table does.** One slip in a hand-made entry makes a ghost pattern. Check every hand entry against the program.
- **A quilt is made once.** A constructive solution runs on many inputs. The final construction has to be tested on random sizes, not on the few you used to find it.

### Common mistakes

> [!watch]
> **Trusting a pattern after two or three sizes.** Symptom: a rule that works for `n = 2, 3, 4` and fails at 5. Cause: too few data points, or a property such as even versus odd that only shows up later. Fix: test every guess on the next two sizes with a program.

> [!watch]
> **Filling the table by hand only.** Symptom: a strange pattern that turns out to come from one wrong entry. Cause: tired arithmetic on a case with 90 answers. Fix: write the explorer, and use hand work only to check it on the first few sizes.

> [!watch]
> **Looking at an arbitrary answer, not a canonical one.** Symptom: the answers for different sizes look unrelated. Cause: each was picked by a different habit. Fix: print the first answer in a fixed order, so changes between sizes are changes in the problem.

> [!watch]
> **Skipping the boundary cases.** Symptom: wrong answers on `k = 0`, `k = n`, or `n = 1`. Cause: the table started at the interesting middle. Fix: always write the rows for the smallest sizes and the extreme values of every parameter.

> [!watch]
> **Exploring only the sizes that are easy to draw.** Symptom: a rule that fails on all odd inputs. Cause: the cases examined were all even. Fix: include both parities, and sizes that are prime, a power of two and one less than a power of two.

> [!watch]
> **Never checking the explorer.** Symptom: confident nonsense. Cause: the helper program has the same misreading as your hand work. Fix: check it against a second, independent method on the sizes where that is possible.

> [!watch] **Changing two things at a time.** Symptom: a table of answers in which no pattern shows up. Cause: from one row to the next both `n` and `k` changed. Fix: fix `k`, and let `n` run from 1 to 6. Then fix `n` and change `k`. Put both into a grid, and look along rows, columns and diagonals.


### Check yourself

1. **Q1:** For an `n` by `n` grid with `k = 1`, how many valid grids are there for `n = 4`?

<details class="answer">
<summary>Show answer</summary>

Choose the marked column in the first row in four ways. That column is now full, so the next row has three choices, then two, then one. Each choice sequence determines one valid grid. The count is `4 · 3 · 2 · 1 = 24`.

</details>

2. **Q2:** Using the complement symmetry, how many grids are there for `n = 5`, `k = 4`?

<details class="answer">
<summary>Show answer</summary>

`count(5, 4) = count(5, 1) = 5! = 120`: swap marks and blanks in each `k = 1` grid.

</details>

3. **Q3:** Why does the explorer reject a row pattern that puts a column above `k` marks, instead of waiting until the end?

<details class="answer">
<summary>Show answer</summary>

Once a column has more than `k` marks, it can never come back down, so every completion fails. Rejecting early prunes all of them at once and makes the search much faster.

</details>

4. **Q4:** The smallest `k = 2` grids are `11 / 11` and `011 / 101 / 110` for `n = 2` and `3`. Is that enough to guess the grid for `n = 4`?

<details class="answer">
<summary>Show answer</summary>

No. Two data points can fit many rules. The `n = 4` grid is `0011 / 0011 / 1100 / 1100`, and nothing in the first two grids predicts it. Always get one more size from a program before trusting a guess.

</details>

5. **Q5:** Which three values of `k` should you always test, whatever the problem?

<details class="answer">
<summary>Show answer</summary>

`k = 0` (empty), `k = n` (full), and the smallest nontrivial value `k = 1`. Boundaries are where a rule most often fails.

</details>

6. **Q6:** For `n = 1, 2, 3, 4, 5` the explorer reports "yes, no, no, yes, yes". What do you do before you guess a rule?

<details class="answer">
<summary>Answer</summary>

Compute more values, at least up to 9 or 10. "Remainder 0 or 1 modulo 4" would fit, and it predicts no, no, yes, yes for 6 to 9. If that comes true, look for the reason.

</details>

### Variants and extensions

- **Other parameters.** Do the same for an `n` by `m` grid with `a` marks per row and `b` per column. The counting argument for when it is possible comes in [[ADH-03.04]].
- **A solver that counts, not lists.** Replace the list by a counter and the same search gives the number of answers, which can be a useful check on a formula.
- **Exploring permutations.** For problems about permutations, `next_permutation` lists every one for `n ≤ 8` ([[SRC-01.05]]).
- **Exploring subsets.** For problems about subsets, loop over all `2^n` masks ([[SRC-01.04]], [[BITS-01.07]]).
- **Writing the explorer first.** On a new problem, the explorer is often the first thing worth writing, since it also becomes your brute force for stress tests ([[CON-03.07]]).
- **Reading editorials.** Many editorials of constructive problems start with "consider small cases", and it is worth finding which sizes they print ([[ADH-01]]).

### What to practise next

- **Drill 1:** by hand, list every grid for `n = 3` and `k = 1`, and check that there are 6.
- **Drill 2:** write the explorer, and test it against the full loop for `n ≤ 4`. Then print the smallest grid for `n = 5` and `n = 6`.
- **Drill 3:** change the problem to "`k` marks per row, with no condition on columns". Predict the count for `n = 3, k = 2`, then confirm it with the explorer.

### Quick recap

- Shrink the problem to sizes you can see, solve them by hand, and put the results in a table.
- Ask the table: how many answers, which is the smallest, what is symmetric.
- Write a brute-force explorer, and test it on the hand cases and on a second method.
- Print the first answer in a fixed order, so patterns between sizes show up.
- A pattern from two or three sizes can fail at the next one; test on the following sizes by program.
- When the smallest answer has an awkward rule, look for any answer with a clean rule instead.
