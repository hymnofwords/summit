---
id: ADH-03.03
title: "Generalising a pattern"
level: L2
hard: false
prereqs: [ADH-03.02]
cues: ["generalising a pattern", "from small cases to a rule", "describe the rule in one sentence", "wrap around with modulo", "cyclic diagonals", "build the big case from the small case", "doubling a solution", "zigzag from both ends", "distinct differences", "odd magic square", "step up and right", "check the rule for every size", "split by parity", "one sentence construction", "indices modulo n"]
---

### From a table of cases to one rule

After the last section you have a table of small cases and a few guesses. Now comes the step that decides whether you can solve the problem: **state a rule that produces the answer for every size**, in a sentence short enough to turn into a loop.

A good rule has three properties.

- **It is explicit.** It says where each item goes. "Make the marks look balanced" is not a rule. "Row `i` gets marks in columns `i` and `i + 1`, counted round the edge" is.
- **It is uniform.** It treats every size the same way, or splits into a **few named cases** (for instance even and odd). A rule with many special cases is probably the wrong rule.
- **It can be checked.** You can run it for every size from 1 to 50 and send each result through your checker from [[ADH-03.01]]. If it passes everywhere you can test, you can trust it far more than a rule that "looks right".

This section collects the moves that most often turn a table into a rule, and tests each one on a small problem.

1. **Wrap round with a remainder.** If the answer repeats like wallpaper, index the positions modulo `n`.
2. **Build the large case from the small case.** Copy a smaller solution into the corners of a bigger one, or add one item to a solution for `n − 1`.
3. **Work from both ends.** When two extremes balance each other, take them in turn, small, large, small, large.
4. **Follow a walking rule.** Some solutions are best described as a path: "step up and right, and if the cell is taken, step down".
5. **Split by parity.** Treat even and odd positions or sizes separately.

Each of these is not an algorithm in itself. They are ways to **say** a pattern so that a program can follow it.

> [!picture]
> **Everyday picture: a strip of wallpaper that repeats.** A roll of wallpaper has one pattern that repeats every so many centimetres. To paper a wall of any height, you do not design the whole wall. You decide how the pattern repeats, and then you cut as many repeats as you need. A rule for a constructive problem is the same: a short repeating unit, plus the instruction for where each repeat goes.
>
> | On the wall | In the problem |
> |---|---|
> | the repeating unit | the rule: "row `i` marks columns `i` and `i + 1`" |
> | the edge where the pattern meets the next strip | the wrap-around: columns counted modulo `n` |
> | papering a taller wall | a bigger `n`, same rule |
> | one strip does not match its neighbour | the rule fails at some size |
> | holding the finished wall against a spirit level | running the checker on the output |
> | a pattern that only suits even-width walls | a rule that needs an even and an odd case |

![A 5 by 5 grid in which row i has marks in columns i and i plus 1, counted round the edge. The last row has marks in columns 4 and 0. Every row and every column holds exactly two marks.](img/wallpaper.svg)

### The idea in plain words

**The one-sentence test.** Write your rule as one sentence. If you cannot, you do not have a rule yet. For the grid problem: *"for each row `i`, mark the `k` columns `i, i + 1, …, i + k − 1`, each taken modulo `n`."* In code that is a double loop with `(i + j) % n`.

**Why it works.** Check the counts. Row `i` has exactly `k` marks, because we put `k` of them there and the columns `i, …, i + k − 1` are all different when `k ≤ n`. Column `c` gets a mark from row `i` when `c = i + j` modulo `n` for some `j` between 0 and `k − 1`, which means `i = c − j` modulo `n`. For each of the `k` values of `j` there is exactly one `i` between 0 and `n − 1`. So column `c` has exactly `k` marks. Both counts are `k`, for every `n` and every `k` from 0 to `n`. This is a complete proof, and it is short. When your rule comes with a short proof like this, you can print it with confidence.

**Building the large from the small.** Suppose you have a valid grid `G` of size `n` for some `k`. Put a copy of `G` in the top-left corner and another in the bottom-right corner of a `2n` by `2n` grid, and leave the other two corners blank. Every row has the `k` marks of one copy. Every column has the `k` marks of one copy, since the copies share no rows and no columns. So you get a valid `2n` grid for the same `k` from a valid `n` grid. This kind of argument is an **induction in disguise**: if you can solve size `n`, you can solve size `2n` (or `n + 1`), and you have a solution for `1` to start from. It is often the quickest way to a rule when the cyclic idea does not occur to you.

**Working from both ends.** Sometimes two extremes cancel: the largest and the smallest, the first and the last. To arrange the numbers `1…n` so that every gap between neighbours is different, alternate between the two ends of the range: `1, n, 2, n − 1, 3, …`. The gaps are `n − 1, n − 2, n − 3, …, 1`. Each step moves the "low" pointer up and the "high" pointer down, so each gap is one smaller than the last. Because the gaps run from `n − 1` down to 1, no two can be equal. This is the two-pointer picture of [[SRC-02]] used as a construction instead of a search.

**A walking rule.** Some objects are best defined by how to build them one cell at a time. The standard example is an odd-sized **magic square**: an `n` by `n` square holding `1…n²`, where every row, column and both diagonals have the same sum. For odd `n`, put 1 in the middle of the top row. Then, for each next number, step **one up and one to the right**, wrapping round the edges. If the cell you land on is already filled, go **one down from the cell you filled last** instead. This rule is known from older books, and it works for every odd `n`. A proof exists but is longer than the rule. In a contest, a rule you cannot prove quickly can still be used, if you test it with a checker for every size the limits allow, or at least for a long run of sizes.

**Even and odd.** If the table shows that even `n` and odd `n` behave differently, do not look for a single formula. Write two named cases. The cost is a few more lines of code, and the benefit is two simple rules instead of one tangled one. The cases usually come from the same idea: "pair things up, and if one is left over, deal with it separately".

**Check every size, every parameter.** Once the rule is coded, run it for `n` from 1 to 40 and for every `k` from 0 to `n`, with the checker. This takes a fraction of a second, and it finds both small mistakes (an off-by-one in the wrap) and wrong ideas (a rule that only works for even `n`).

### The precise version

The grid with `k` marks per row and column from wrapped diagonals, and the doubling step:

{{code: ADH-03/pattern.cpp region=cyclic-diagonals}}

{{code: ADH-03/pattern.cpp region=double-a-grid}}

The zigzag arrangement with all gaps different:

{{code: ADH-03/pattern.cpp region=zigzag}}

And the step-up-and-right rule for an odd magic square:

{{code: ADH-03/pattern.cpp region=odd-magic-square}}

{{trace: ADH-03/pattern.trace.md}}

The first block prints the 5 by 5 grid with two wrapped diagonals. The second doubles the 3 by 3 grid (`k = 2`) into a 6 by 6 grid with two blank corners. The next block shows the odd magic squares for `n = 3` and `n = 5`, with row, column and diagonal sums 15 and 65. Then comes the zigzag for `n = 8`, `1 8 2 7 3 6 4 5`, with gaps `7 6 5 4 3 2 1`. The last line states that every construction was run through a checker for all sizes up to 40.

### Example 1 · The cyclic diagonals, step by step

Take `n = 5` and `k = 2`. Row 0 marks columns 0 and 1. Row 1 marks columns 1 and 2. Row 2 marks 2 and 3. Row 3 marks 3 and 4. Row 4 marks columns 4 and `5 mod 5 = 0`.

- Row 0: `11000`
- Row 1: `01100`
- Row 2: `00110`
- Row 3: `00011`
- Row 4: `10001`

Count by row: each has two marks. Count by column: column 0 gets marks from rows 0 and 4; column 1 from rows 0 and 1; column 2 from rows 1 and 2; column 3 from rows 2 and 3; column 4 from rows 3 and 4. All two. The wrap in the last row is what keeps column 0 from having only one mark.

Now try `k = 3` with the same rule: row `i` marks `i, i + 1, i + 2`. By the proof above, every column also gets exactly three marks. And `k = 5` (full) works too: every row marks all five columns. The rule does not care about which `k` you choose, as long as `0 ≤ k ≤ n`.

Compare with the smallest grids from the last section: those had a rule that depended on parity. The cyclic grids are **not** the smallest as text, so they would not match a checker that wants a unique output. But on a real judge, which accepts any valid grid, they are the easier answer to produce and to defend.

### Example 2 · Gaps that are all different

Arrange the numbers `1…n` in a row so that the differences between neighbours are all different. Try `n = 4` by hand: `1 4 2 3` has gaps 3, 2, 1. Try `n = 5`: `1 5 2 4 3` has gaps 4, 3, 2, 1. The pattern is visible: take the smallest, then the largest, then the next smallest, then the next largest.

The rule as a program: keep `lo = 1` and `hi = n`. Alternate, writing `lo` and moving it up, then writing `hi` and moving it down, until the pointers pass. For `n = 8`: `1 8 2 7 3 6 4 5`. The gaps are `7, 6, 5, 4, 3, 2, 1`.

Why are the gaps different? Look at the two ends of each step. After writing `lo`, the next number is `hi`, and the gap is `hi − lo`. After writing `hi`, the next number is `lo + 1`, and the gap is `hi − lo − 1`. So **each gap is exactly one less than the one before**, which means the gaps are `n − 1`, `n − 2`, down to 1 (or 2). Distinct, because they strictly decrease. The argument works for every `n`, even and odd, because it never uses the parity: when the pointers meet, the last number is written and no gap follows.

This construction also shows why the "both ends" idea is natural: the largest gap comes first, when the two numbers are as far apart as possible, and each later gap shrinks by one.

### Example 3 · A magic square from a walking rule

Build a 3 by 3 magic square. Put 1 in the middle of the top row. From a cell, the next number goes one up and one right, wrapping round.

- 1 at (row 0, column 1). Up-right wraps to (row 2, column 2): put 2 there.
- From (2, 2), up-right is (1, 0) (column wraps): put 3.
- From (1, 0), up-right is (0, 1), which holds 1. It is taken, so go **down from (1, 0)** to (2, 0): put 4.
- From (2, 0), up-right is (1, 1): put 5. Then (0, 2): put 6.
- From (0, 2), up-right wraps to (2, 0), taken. Go down from (0, 2) to (1, 2): put 7.
- From (1, 2), up-right is (0, 0): put 8. From (0, 0), up-right is (2, 1): put 9.

The square is `8 1 6 / 3 5 7 / 4 9 2`. Every row, column and diagonal sums to 15, which is `n(n² + 1)/2` for `n = 3`.

For `n = 5` the same rule gives the 5 by 5 square in the trace, with all sums 65. In the demo, a checker verifies every odd `n` up to 39: all numbers from 1 to `n²` appear once, and all rows, columns and both diagonals have sum `n(n² + 1)/2`.

The lesson is not about magic squares. It is that **a rule can be a procedure**, "step, then repair if blocked", and that a procedure is as good as a formula, provided a checker has tested it on every size the problem allows.

> [!why]
> **Why generalising is a separate step.** Small cases give examples, and examples cannot be coded directly. The step from "here are the answers for sizes 1 to 5" to "here is a function of `n`" is where most constructive problems are won or lost. It helps to know that the useful rules come from a short list: wrap-around, copy from smaller, take from both ends, walk and repair, split by parity. When you meet a table you cannot read, run down the list and ask which one could produce these rows. The answer is often yes for at least one. And because every rule on the list is easy to check by program, the search for the rule is a loop of *guess, run, check*, not a flash of insight.

### What it costs

| Task | Time | Memory |
|---|---|---|
| `k` cyclic diagonals in an `n` by `n` grid | `O(n²)` to print, or `O(nk)` to place the marks | `O(n²)` |
| doubling a grid | `O(n²)` | `O(n²)` |
| zigzag arrangement | `O(n)` | `O(n)` |
| odd magic square | `O(n²)` | `O(n²)` |
| a checker for any of them | the size of the output | `O(1)` to `O(n)` |

For a grid with `n = 2000` the output has 4 million cells, which is fine to print once but slow to print as one `cout` per cell. Build a string per row, or use `printf` with a large buffer.

### Where the picture breaks

- **Wallpaper is infinite.** A strip can go on for ever, while a grid has an edge. The wrap-around **is** the edge rule, and forgetting it is the usual bug.
- **A wall has one kind of unit.** Some problems need two repeating units, one for even sizes and one for odd sizes. The picture of one pattern is then too simple.
- **You can see the whole wall.** A program has to produce every cell. A rule that is clear on paper can hide an off-by-one in the indices, so test the code, not the idea.
- **Wallpaper does not have to add up.** In a magic square every line has a **sum**, a property no picture of repeating tiles will show. A repeating rule can look right and still fail a numeric condition. Check the numbers.
- **A pattern that fits does not prove itself.** The doubled grid works because the copies share no row or column, and that has to be argued. Do not assume that "it repeats" means "it is valid".

### Common mistakes

> [!watch]
> **Forgetting the modulo.** Symptom: an out-of-range index, or a column that has too few marks. Cause: the wrap-around was left out for the last rows. Fix: use `(i + j) % n` for every position, never `i + j`.

> [!watch]
> **Writing a rule with many exceptions.** Symptom: code full of special cases that still fails on one size. Cause: the rule is describing the table, not the structure. Fix: look for the pattern that explains the exceptions, or split into a few named cases.

> [!watch]
> **Testing on one size only.** Symptom: the sample passes and the judge fails. Cause: the rule was never run on other sizes. Fix: loop over every size from 1 to 40, and through your checker.

> [!watch]
> **Assuming even** `n` **is representative.** Symptom: wrong answer on all odd sizes. Cause: the cases examined were even. Fix: look at both parities, and write the two cases separately if the table says so.

> [!watch]
> **Stopping the zigzag one step early.** Symptom: a missing last number. Cause: the loop writes `lo` then `hi` without checking that `lo ≤ hi` between the two writes. Fix: check before the second write, as the code does.

> [!watch]
> **Printing a big grid one cell at a time.** Symptom: time limit exceeded for `n` near 2000. Cause: millions of tiny output calls. Fix: build each row as a string and print it in one call.

> [!watch] **Counting from 1 in a rule with a remainder.** Symptom: column 0 is printed, or the last column is never used. Cause: `(i + j) % n` gives 0 to `n − 1`, but the statement counts 1 to `n`. Fix: compute everything from 0, and add 1 only when printing.


### Check yourself

1. **Q1:** For `n = 4` and `k = 3`, which columns does row 2 mark under the cyclic rule?

<details class="answer">
<summary>Show answer</summary>

Start at column 2 and mark three consecutive columns modulo 4. These are 2, 3 and 0. Reading the row in column order 0, 1, 2, 3 gives `1011`. Column 1 is the only gap.

</details>

2. **Q2:** Why does every column get exactly `k` marks in the cyclic rule?

<details class="answer">
<summary>Show answer</summary>

Column `c` is marked by row `i` when `c ≡ i + j (mod n)` for some `j` from 0 to `k − 1`. For each of the `k` values of `j` there is one row `i ≡ c − j`. So exactly `k` rows mark column `c`.

</details>

3. **Q3:** Write the zigzag for `n = 7` and list the gaps.

<details class="answer">
<summary>Show answer</summary>

Alternate the smallest and largest unused values to get `1 7 2 6 3 5 4`. The absolute gaps are `6 5 4 3 2 1`. Each choice removes an endpoint of the unused interval, so the next gap shrinks by one.

</details>

4. **Q4:** A valid 3 by 3 grid with `k = 1` exists. How do you get a valid 6 by 6 grid with `k = 1`?

<details class="answer">
<summary>Show answer</summary>

Copy it into the top-left and bottom-right corners and leave the other two blocks empty. Each row and each column still has one mark, since the copies share no row or column.

</details>

5. **Q5:** In the magic square rule, what do you do when the cell up and to the right is taken?

<details class="answer">
<summary>Show answer</summary>

Step down one row from the cell you filled last, staying in the same column, and put the next number there.

</details>

6. **Q6:** Your rule for even `n` is ready. For odd `n` there is one more row and one more column. Name two ways to go on.

<details class="answer">
<summary>Answer</summary>

Extend the even solution: treat the last row and column separately, and check that nothing else changes. Or look for a different base, such as a ready 3 by 3 block, and fill the rest with the even pattern.

</details>

### Variants and extensions

- **Different** `k` **per size.** The cyclic rule also builds grids with `k` marks per row where `k` changes between sizes, since only `0 ≤ k ≤ n` is used.
- **Rectangular grids.** For `a` marks per row and `b` per column in an `n` by `m` grid, the counting rule in [[ADH-03.04]] says when it is possible, and a cyclic placement builds it.
- **Doubling in general.** "Solve `n`, so you can solve `2n`" is a form of induction, used in later divide-and-conquer constructions ([[ADH-04]]).
- **Two-pointer constructions.** The zigzag is the two-pointer idea of [[SRC-02.01]] used to write an answer.
- **Permutation rules.** The next section's rotations, reversals and climbs are the same kind of rule on permutations ([[ADH-03.05]]).
- **Magic squares of other sizes.** Even sizes need different rules; for contests, odd `n` is the usual case.

### What to practise next

- **Drill 1:** by hand, write the `4` by `4` grid with `k = 3` from the cyclic rule, and count each column.
- **Drill 2:** write the zigzag, and write a checker that verifies it is a permutation with all gaps different. Run it for `n` from 1 to 100 ([[CON-03.07]]).
- **Drill 3:** write the magic square builder and a checker for it, then run both for all odd `n` up to 99.

### Quick recap

- Turn the table into one sentence that says where each item goes, and test it for every size you can.
- Wrap-around: index positions modulo `n` for patterns that repeat.
- Build the large from the small: copies in the corners double the size.
- Take from both ends when extremes balance: `1, n, 2, n − 1, …` gives all gaps different.
- A procedure with a repair step ("up and right, else down") is as good as a formula.
- Split into named cases, for example even and odd, when the table says so.
- Check each rule with a checker over many sizes, and prove it when the proof is short.
