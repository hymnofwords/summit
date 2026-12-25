---
id: ADH-10.07
title: "Grids"
level: L6
hard: false
prereqs: [ADH-10.06]
cues: ["grid construction", "checkerboard fill", "no adjacent consecutive", "snake order", "colour class ordering"]
---

> [!story] The seating plan
> An exam room has `n` rows with `n` seats. The candidates have the numbers 1 to `n²`. Two candidates with consecutive numbers know each other's work, so they must not sit side by side or one behind the other. Find a seating plan.
>
> Filling row by row puts 1 next to 2 at once. Placing the numbers one after another "somewhere far away" works for a while and then gets stuck near the end. A good plan is a **pattern** that can be written down in one sentence and checked in one more.

### The picture: first all black seats, then all white ones

> [!picture] Use the chessboard
> Neighbouring seats always have different colours. So fill one colour completely before the other begins.
>
> | In the exam room | In the program |
> |---|---|
> | a seat | the cell `(r, c)` |
> | its colour | `(r + c) % 2` |
> | the first half of the numbers | all cells of colour 0 |
> | the moment of changing colour | the **seam**, one single pair of numbers |
> | a room with four seats | the exception `n = 2` |

![Consecutive numbers share a colour everywhere except at the seam](img/grid.svg)

### The idea in plain words

In a grid with many cells, you cannot check each cell by hand. So choose a filling with so much regularity that almost all conditions hold **for the same reason**. A few places are left where the pattern changes: seams, borders, corners. Check those one by one, and treat small sizes separately.

### A tiny example by hand

{{trace: ADH-10/grid.trace.md}}

The numbers 1 to 5 are on the black cells, 6 to 9 on the white ones. The only dangerous pair is 5 and 6. The 5 is in the lower right corner, the 6 in the first row.

> [!pause] Predict first
> Why does the same method fail for `n = 2`?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The black cells get 1 and 2, the white ones 3 and 4. The seam is 2 and 3. The 2 is at (1, 1) and the 3 at (0, 1), directly above it.
>
> </details>

### The precise version

1. If `n = 2`, there is no solution.
2. Go through all cells with `(r + c)` even, row by row, and give them the next numbers.
3. Do the same with all cells for which `(r + c)` is odd.

{{code: ADH-10/grid.teach.cpp region=solve}}

### Why it works

**In one breath.** Two neighbours have different colours, and only one pair of consecutive numbers has different colours.

**In more detail.** Suppose the neighbouring cells `A` and `B` hold consecutive numbers. They have different colours, so one of the numbers is the last black one and the other the first white one. The first white cell is `(0, 1)`. The last black cell is `(n − 1, n − 1)`, since the sum `2(n − 1)` is even. For `n ≥ 3`, these two cells are at least 2 rows apart. So they are not neighbours.

**The case n = 2.** Every cell of a 2 × 2 room is a neighbour of all others except the one diagonally opposite. The number 2 must avoid both 1 and 3. Only one cell is not its neighbour, so there is no room for both.

**The case n = 1.** There is one cell and no neighbours. The answer is 1.

**Check on the tiny example.** 5 at (2, 2) and 6 at (0, 1): not neighbours. ✓

### What it costs

`O(n²)`, the size of the output. No search is needed.

### Example problem E1: the exam room

> **Problem.** Print an `n × n` grid with the numbers 1 to `n²` in which no two neighbouring cells hold consecutive numbers, or `−1` if that is impossible.
>
> Limits in the local tests: `n ≤ 30`.
>
> Example: `n = 3` gives `1 6 2 / 7 3 8 / 4 9 5`; `n = 1` gives `1`; `n = 2` gives `−1`.

**From first reading to a plan.** "Any valid grid" calls for a pattern. The condition is about **neighbouring cells**, so the chessboard colouring is the first thing to try. Then find the seam.

**Testing.** The checker looks at every number once and at all neighbouring pairs. For `n = 2` a search through all 24 fillings confirms that none works.

{{code: ADH-10/grid.contest.cpp region=snippet}}

### A toolbox of patterns

**The snake.** Go through the rows alternately to the right and to the left. Consecutive steps are then always neighbours. Use it when something must be **connected**: cutting a grid into `k` connected parts, or visiting all cells. In formula: in odd rows, use the column `n − 1 − c`.

**The diagonal shift.** Put `(r + c) mod n` in cell `(r, c)`. Each row and each column contains every value exactly once. This is a **Latin square**, because each row is the previous one shifted by one place.

**Ones with given counts.** Each of the `n` rows should contain `a` ones, and each of the `m` columns `b` ones. Counting all ones in two ways gives the condition `n·a = m·b`. Then put the ones of row `i` into the columns `i·a, i·a + 1, …, i·a + a − 1`, all modulo `m`. The ones run round the columns without a gap, `n·a` in total. So each column is hit equally often, `n·a/m = b` times.

For `n = 3, m = 6, a = 2, b = 1`: the rows are `110000`, `001100` and `000011`.

**Blocks.** Fill small squares with a pattern and repeat it. Example: `n` is a multiple of 4, and the numbers 0 to `n² − 1` should be placed so that all rows and columns have the same XOR. Cut the grid into 4 × 4 blocks. Fill each block row by row with 16 consecutive numbers that begin at a multiple of 16. In a row of a block stand four numbers `4q, 4q + 1, 4q + 2, 4q + 3`: XOR 0. In a column stand `x, x + 4, x + 8, x + 12`: the lower two bits appear four times and cancel, and the next two bits take the values 0, 1, 2, 3 with the XOR 0. So everything is 0.

**Four colours.** Suppose diagonal neighbours count too. Give the cell `(r, c)` the colour `2·(r mod 2) + (c mod 2)`. Every 2 × 2 square then contains all four colours, so two touching cells never share one. Use this when pieces, kings or lamps must not touch at all: all cells of one colour are safe together. On an `n × n` board with even `n`, that places `n²/4` kings. More is impossible, since each of the `n²/4` separate 2 × 2 squares holds at most one king. Here the pattern gives the construction, and the same squares give the limit.

**The frame.** Solve the inside with size `n − 2`, and add a border. This is induction from [[ADH-10.02]] in a grid.

> [!pause] Quick check
> Is there a grid with 4 rows and 6 columns, 3 ones in each row and 2 in each column? Which columns does row 1 use, counted from 0?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `4·3 = 12 = 6·2`, so yes. Row 1 begins at column `1·3 = 3` and uses 3, 4 and 5.
>
> </details>

### How to find the pattern yourself

1. Solve `n = 1, 2, 3, 4` by hand or by search. Write down which sizes are impossible.
2. Look at the condition. Does it speak of neighbours? Use the chessboard. Of rows and columns? Shift. Of connection? Use the snake. Of sums or XOR? Use blocks.
3. Write a checker **before** the construction. It takes ten lines.
4. Try the pattern for `n ≤ 10` with the checker. A pattern that fails only for even sizes usually needs a small change, not a new idea.
5. Find the reason, so that you also trust it for large sizes. The reason is usually one sentence of the form "two neighbours always differ in …". If you need a long list of cases, look for a simpler pattern first.

### Where the picture breaks

> [!picture] Where the exam room differs
> A pattern solves one condition. Several conditions may need a compromise.
>
> | The picture suggests | What is true |
> |---|---|
> | the chessboard always helps | if diagonal cells count as neighbours, two colours are not enough; use four, in 2 × 2 blocks |
> | one seam is harmless | it must be checked for each size, and small sizes fail there |
> | a grid is a square | with one row, `(r + c) % 2` still works, but the seam lies elsewhere |
> | patterns are unique | the judge accepts any valid grid |

### Mistakes and misconceptions

> [!watch] Forgetting the small sizes
> A program without the test for `n = 2` prints `1 3 / 4 2`. The 3 stands above the 2. It is the only wrong size, and it is easy to miss when testing with 3 and 4.

> [!watch] Assuming that small failures continue
> For `n = 2` there is no solution. That does not mean that even sizes are impossible: `n = 4` works.

> [!watch] Starting the second colour at the wrong end
> If the white cells are filled from the **last** to the first, the first white number stands at `(n − 1, n − 2)`, directly beside the last black one. The seam then fails for every `n`.

> [!watch] Confusing `r` and `c` in rectangular grids
> With `h` rows and `w` columns, the cell number is `r·w + c`. In square tests `r·h + c` gives the same result, and the mistake stays hidden.

> [!watch] Checking only horizontal neighbours
> The checker must also compare each cell with the one below it. The row-by-row filling with gaps, `1 3 2 4`, may look right horizontally and fail vertically.

> [!watch] Counting only one way
> "3 ones in each row and 2 in each column" of a 4 × 5 grid would need 12 and 10 ones. Always count the total from both sides first.

> [!watch] Printing 10^6 numbers with `endl`
> Each `endl` empties the output buffer. For `n = 1000` use `'\n'`, and separate the numbers with spaces.

### Check yourself

**1. Compute by hand.** Fill the 4 × 4 grid with the method. Which numbers are at the seam, and where?

<details class="answer">
<summary>Answer</summary>

8 at (3, 3) and 9 at (0, 1). They are three rows and two columns apart, so the seam is no problem.

</details>

**2. Predict.** The 3 × 3 Latin square of the diagonal shift: what is its last row?

<details class="answer">
<summary>Answer</summary>

`2 0 1`, from `(2 + c) mod 3` for the columns `c = 0, 1, 2`.

</details>

**3. True or false.** If the total count fits, `n·a = m·b`, a grid with these ones always exists.

<details class="answer">
<summary>Answer</summary>

True for `a ≤ m`. The cyclic filling, in which each row goes on where the last one stopped, gives such a grid.

</details>

**4. Find the bug.** For ones with given counts a learner starts every row at column `i`.

<details class="answer">
<summary>Answer</summary>

The rows then overlap unevenly. For `n = 3, m = 6, a = 2`, the ones are in the columns 0–1, 1–2 and 2–3, so column 1 has two and column 5 none. Start at `i·a`.

</details>

**5. What changes if.** numbers that differ by 1 **or 2** must not be neighbours?

<details class="answer">
<summary>Answer</summary>

Inside one colour nothing changes, since cells of the same colour are never neighbours. At the seam there are now more pairs: the last two black and the first two white numbers. Check them, and treat more small sizes separately.

</details>

**6. Explain it back.** Why is a pattern better than a clever search here?

<details class="answer">
<summary>Answer</summary>

The pattern works for every size with one proof. A search may succeed for `n = 8` and be far too slow for `n = 100`.

</details>

### Change one thing

Now neighbouring cells must hold consecutive numbers **as often as possible**. Predict the pattern.

The snake. All `n² − 1` pairs of consecutive numbers are then neighbours, and more is not possible.

### Quick recap

- Choose a pattern for which most conditions hold for one reason.
- Chessboard for neighbours, shift for rows and columns, snake for connection, blocks for sums.
- Check seams, borders and small sizes separately.
- Count totals in two ways for a quick `NO`.
- Write the checker first.
