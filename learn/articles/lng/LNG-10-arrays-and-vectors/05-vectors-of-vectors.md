---
id: LNG-10.05
title: Vectors of vectors: tables, grids and rows of different lengths
level: L1
hard: false
prereqs: [LNG-10.02]
cues: ["2D array", "grid of numbers", "R rows and C columns", "g[r][c]", "matrix", "rotate the grid", "transpose", "each person has a list"]
---
> [!story]
> A cinema has 12 rows of 20 seats. A booking system must remember which of the 240 seats are taken, and a customer asks for "row 5, seat 7".
>
> You could use one array of 240 elements and work out the index yourself: row 5 starts after 5 full rows of 20, so the seat is at 5 × 20 + 7 = 107. It works, but every line of code now carries that little calculation, and one slip (a 12 where a 20 should be) gives wrong bookings that are hard to spot.
>
> What you want is to write `seat[5][7]` and let the language do the arithmetic. And sometimes the rows are not even the same length: a theatre's front row may have 10 seats and its back row 30, or each student in a class may have a different number of marks. You want a table whose rows can each have their own length.
>
> A vector whose elements are themselves vectors does all of this.

### The picture: a block of flats

> [!picture] A block of flats, each floor a row of lockers
> Extend the row of lockers from [[LNG-10.01]] upwards. A building has several floors. Each floor is a corridor with its own row of lockers. To reach a locker you need two numbers: first the floor, then the door number on that floor. The lift takes you to floor 5, and then you walk to door 7.
>
> | In the building | In C++ |
> |---|---|
> | The whole building | `vector<vector<int>> g` |
> | Floor r | Row r: `g[r]`, itself a `vector<int>` |
> | Door c on that floor | Column c: `g[r][c]` |
> | Taking the lift first, then walking the corridor | Indexing the row first, then the column: `g[r]` then `[c]` |
> | Number of floors | `g.size()`, the number of rows R |
> | Number of doors on floor r | `g[r].size()`, the length of row r |
> | Floors built with different numbers of doors | Rows of different lengths ("jagged" rows) |
> | Adding a locker at the end of one floor's corridor | `g[r].push_back(x)`: only that row grows |
>
> The picture breaks in a few places, covered near the end of this section.

### The idea in plain words

A grid is a vector of rows, and each row is a vector of numbers. `g[r]` picks a whole row, and `g[r][c]` picks one number inside that row. Each row is a full vector, with its own size and its own `push_back`, so rows can have different lengths when the data needs it.

### A tiny example by hand

Take a grid with R = 2 rows and C = 3 columns:

```text
1 2 3
4 5 6
```

Here `g[0]` is the row {1, 2, 3}, and `g[1][2]` is 6: row 1, then column 2 inside it.

Rotate it 90 degrees clockwise, like turning a photo on your phone. The top row, 1 2 3, becomes the rightmost column, read from top to bottom. The bottom row, 4 5 6, becomes the leftmost column. The shape changes from 2 × 3 to 3 × 2. A program printed where each cell goes, using the rule "(r, c) goes to (c, R − 1 − r)":

{{trace: LNG-10/grid.trace.md}}

Check one cell by hand. Cell (0, 2) holds 3. The rule sends it to (2, 2 − 1 − 0) = (2, 1): row 2, column 1 of the new grid. The rotated grid shows 3 there, at the bottom right. That matches the photo: the top-right corner of the original becomes the bottom-right corner after a clockwise turn.

![A 3 by 4 table as you picture it, as one strip in memory, and as a vector of separate rows](img/grid-memory.svg)

> [!pause] Quick check
> Where does cell (1, 0), holding 4, go? Use the rule, then check it against the rotated table.
>
> <details class="answer">
> <summary>Answer</summary>
>
> To (0, 2 − 1 − 1) = (0, 0), the top-left corner. In the rotated table, row 0 column 0 holds 4. The bottom-left corner of the original became the top-left corner, as a clockwise turn should do.
>
> </details>

### The precise version

**Creating a grid of R rows and C columns, all zero:**

```text
vector<vector<int>> g(R, vector<int>(C, 0));
```

Read it from the inside out. `vector<int>(C, 0)` is one row of C zeros. The outer `vector<…> g(R, that row)` makes R copies of it. Each copy is a separate row: changing `g[0][0]` does not touch `g[1][0]`.

**Reading a grid:** two loops, rows on the outside, columns on the inside.

```pseudo
for r from 0 to R − 1
    for c from 0 to C − 1
        read g[r][c]
```

**Names that save confusion.**
- Use r for rows and c for columns, and R and C for their counts. Learn always puts the row first: `g[r][c]`.
- When a statement says "n × m grid", n is usually the number of rows and m the number of columns. Check the input format to be sure.
- A short name for the type helps: `using Grid = vector<vector<int>>;`.

**Rows of different lengths.** Create the outer vector with R empty rows, then grow each row on its own:

```text
vector<vector<int>> marks(n);   // n rows, each empty
marks[s].push_back(87);         // student s gets one more mark
```

Each row knows its length: `marks[s].size()`. Never assume all rows are as long as row 0. This shape, "for each item, a list of things", appears everywhere: each student's marks, each city's neighbouring cities, each day's orders. In the graphs articles it becomes the **adjacency list**, the standard way to store a network of roads.

**Three standard ways to turn a grid.** For an R × C grid g:

| Operation | Result shape | Rule: cell (r, c) of g goes to |
|---|---|---|
| Transpose (swap rows and columns) | C × R | (c, r) |
| Rotate 90° clockwise | C × R | (c, R − 1 − r) |
| Mirror left to right | R × C | (r, C − 1 − c) |

Other turns are combinations. Rotating 180° sends (r, c) to (R − 1 − r, C − 1 − c). Rotating 90° anticlockwise sends (r, c) to (C − 1 − c, r). You can always check a rule on the four corners.

**Plain C++ arrays with two dimensions.** `int a[3][4];` is an array of 3 rows, where each row is an array of 4 ints. *Modern C* explains that such declarations are read from the inside out: a is an array of 3 elements, each of type "array of 4 ints" [[book:MC:90|(p. 78 printed)]]. Unlike a vector of vectors, all 12 cells sit in one strip of memory, row 0 first, then row 1, then row 2. That is called **row-major order**. In that strip, cell [r][c] is at position r × C + c, which is the same calculation as the cinema seat number. The diagram above shows both layouts.

**Three dimensions** work the same way: `vector<vector<vector<int>>> cube(X, vector<vector<int>>(Y, vector<int>(Z)))`. CP4 notes that 1D and 2D arrays are common in contests and 3D ones rare [[book:CP4-1:85|(p. 55 printed)]].

### Why the rotation rule is right

**The reason in one breath:** a clockwise turn makes each row into a column, and the top row lands on the far right, so the old row number decides the new column from the right end.

**The full argument.** Claim: setting `rot[c][R − 1 − r] = g[r][c]` for every cell fills each cell of the C × R result exactly once, and the result is the clockwise rotation.
1. **Every result cell is a valid position.** Column c runs from 0 to C − 1, so it is a valid row number of the result (which has C rows). R − 1 − r runs from R − 1 down to 0 as r runs from 0 to R − 1, so it is a valid column number (the result has R columns).
2. **No two cells land in the same place.** The rule can be undone: if a cell lands at (i, j), then it came from r = R − 1 − j and c = i. A rule that can be undone never sends two different cells to the same place. And there are R × C cells on both sides, so every result cell receives exactly one value. (A rule like this, one-to-one and onto, is called a **bijection**.)
3. **It is the clockwise turn.** Row r of g becomes column R − 1 − r of the result, with its cells keeping their order from top to bottom (cell c goes to row c). So row 0 becomes the last column, the right edge, and the first cell of each row goes to the top. That is what turning a photo clockwise does.

**A strong check: four turns bring the grid back.** Apply the rule four times, keeping track of the shape (R × C, then C × R, and so on). The positions go (r, c), then (c, R − 1 − r), then (R − 1 − r, C − 1 − c), then (C − 1 − c, r), and finally back to (r, c). A wrong rule almost never survives this test, which makes it a useful quick check in a contest.

**Check on the tiny example.** The two corner checks above, (0, 2) → (2, 1) and (1, 0) → (0, 0), both agree with the printed rotation.

### What it costs

- Creating an R × C grid, reading it, transposing, rotating or mirroring each touch every cell once: **O(R × C)**.
- Reaching `g[r][c]` is O(1): one jump to row r, one jump inside it.
- A rectangular grid stores `R * C` elements and `R` row objects. On a system with four-byte integers and 24-byte row objects, a 1000 × 1000 grid uses 4,000,000 bytes of cells and 24,000 bytes of row objects before spare capacity and allocation overhead.
- At 10,000 × 10,000, the cells alone require 400 MB with four-byte integers. For binary marks, one byte per cell brings that down to 100 MB. For row sums you can read one value at a time. Choose based on which cells you must revisit.

**A note on speed.** A vector of vectors makes two jumps per access, and its rows may lie far apart in memory. For very large grids, contest code sometimes stores everything in one flat vector of R × C elements and computes `r * C + c` itself, which keeps all cells in one strip. For grids up to about 1000 × 1000, the difference rarely matters. Write the clear version first.

### The code

**Teaching version.** It reads a grid, then builds the transpose, the clockwise rotation and the left-right mirror. Creating and reading:

{{code: LNG-10/grid.teach.cpp region=make}}

- `Grid g(R, std::vector<int>(C, 0));` builds R separate rows of C zeros.
- The nested loops read row by row, because the input lists the grid row by row.

The transpose creates a grid of the swapped shape, C rows of R, and copies each cell across:

{{code: LNG-10/grid.teach.cpp region=transpose}}

The rotation is the same loop with the rule from the table:

{{code: LNG-10/grid.teach.cpp region=rotate}}

The mirror copies the grid (`Grid m = g;` copies every row) and then reverses each row in place, with the same outside-in swap as reversing an array in [[LNG-10.03]]:

{{code: LNG-10/grid.teach.cpp region=mirror}}

Notice that transpose and rotation write into a **new** grid. Doing them in place, inside g, would overwrite cells you still need to read. For a non-square grid it is impossible anyway, because the shape changes.

**Rows of different lengths.** This program reads each student's marks into its own row and reports, for each student, how many marks they have and the best one:

{{code: LNG-10/marks.teach.cpp region=jagged}}

`marks(n)` creates n empty rows. Each `push_back` grows only row s. Later, `marks[s].size()` gives that student's own count, which can be 0. A student with no marks has an empty row, and the program prints "-" instead of looking for a best mark that does not exist.

**Contest version.** Three reusable functions, each one line of logic:

{{code: LNG-10/grid.contest.cpp region=snippet}}

- `rotateCW` and `transposeOf` take the grid as `const Grid&`, so it is not copied, and return a new grid.
- `mirrorLR` takes `Grid&` and changes the grid itself, using the library's `reverse` on every row.

The teaching and contest versions were both checked on 1,000 random grids from 1 × 1 to 7 × 7, and 5 hand-made ones (a single cell, a single row, a single column, a 2 × 3 and a 3 × 3), against a program that uses different methods: it builds the rotation as a transpose followed by reversing every row. The marks program was checked on 1,000 random classes and 3 hand-made ones.

### A bigger example: checking a tile pattern

**The task.** A floor tile is described by an R × C grid of colour numbers. Two tiles can be swapped if one is a clockwise quarter-turn of the other. Given tile A (R × C) and tile B, decide whether B is A turned 90° clockwise.

**First reading.** B must have the shape C × R, otherwise the answer is "no" at once. If the shapes fit, rotate A and compare cell by cell.

**Plan.**
1. If B has C rows and each of them has R entries, continue. Otherwise answer no.
2. Build `rot = rotateCW(A)`.
3. Compare: vectors compare with `==`, row by row and element by element. So `rot == B` answers the question in one expression.

**Trace.** A is the 2 × 3 grid from the tiny example, 1 2 3 / 4 5 6. B is 3 × 2: 4 1 / 5 2 / 6 3. The shapes fit (3 rows of 2). `rotateCW(A)` is exactly 4 1 / 5 2 / 6 3, as the trace table showed, so `rot == B` is true. If B were 1 4 / 2 5 / 3 6 instead, which is the transpose, the first rows already differ (4 against 1), so the answer is no. A transpose is a reflection, not a turn, and this example shows that the two are easy to confuse.

**Going further.** "Is B any rotation of A?" means trying up to four turns: rotate A, compare, rotate again, compare, and so on. Each test costs O(R × C), so all four cost O(R × C) as well.

### Where the picture breaks

- **In a building, floors are stacked one above the other.** In memory, a vector of vectors keeps each row in its own separate block, wherever the computer found room. Only plain arrays like `int a[3][4]` keep all rows in one strip.
- **A building's floors cannot change length after it is built.** Each row of a vector of vectors can grow or shrink at any time with `push_back` and `pop_back`.
- **Lifts go to any floor, and a missing floor is obvious.** `g[7]` on a grid with 5 rows, or `g[2][9]` on a row of 4, is not stopped by anything, exactly like the one-dimensional case. And with jagged rows, a column that exists on one row may not exist on the next.

### Mistakes and misconceptions

> [!watch] Swapping rows and columns
> `g[c][r]` instead of `g[r][c]` works on square grids and fails on others. Smallest breaking input: a 1 × 2 grid, where `g[1][0]` does not exist. Name your loop variables r and c, never i and j, when they mean rows and columns.

> [!watch] Creating only the rows
> `vector<vector<int>> g(R);` makes R empty rows. Then `cin >> g[r][c]` writes into rows of length 0. Smallest breaking input: R = C = 1. Write `g(R, vector<int>(C))`, or `push_back` into each row.

> [!watch] Using the wrong limit in the inner loop
> `for (int c = 0; c < R; c++)` instead of `c < C`. On a 2 × 3 grid it reads only 2 columns, and on a 3 × 2 grid it reads past each row. Smallest breaking input: R = 1, C = 2. Copy the shape from the statement into well-named variables and use them consistently.

> [!watch] Rotating or transposing in place
> Writing the result into g itself overwrites cells you still need. Smallest breaking input: the 2 × 2 grid 1 2 / 3 4. The correct rotation is 3 1 / 4 2, but writing into g gives 3 1 / 1 1, because the very first step overwrites the 2 before it has been read. Write into a new grid. (Square grids can be rotated in place, but only with a careful four-way swap.)

> [!watch] Taking a row by value
> `auto row = g[r]; row[0] = 9;` changes a copy. g is unchanged. Smallest breaking input: any grid. Use `auto& row = g[r];` to work on the real row.

> [!watch] Assuming every row is as long as row 0
> In a jagged table, `for (int c = 0; c < (int)g[0].size(); c++) g[r][c]` reads past the end of shorter rows. Smallest breaking input: rows of lengths 2 and 1. Use `g[r].size()` for row r.

> [!watch] A grid that does not fit in memory
> `vector<vector<int>> g(100000, vector<int>(100000));` asks for 10^10 ints, 40 GB. The program crashes or is killed. Smallest breaking input: the declaration alone. Check R × C × 4 bytes against the memory limit before you store a grid.

### Check yourself

**1. Predict the output.**
`vector<vector<int>> g(2, vector<int>(3, 7)); g[1][0] = 1; cout << g.size() << ' ' << g[0].size() << ' ' << g[0][0] + g[1][0];`

<details class="answer">
<summary>Answer</summary>

`2 3 8`. There are 2 rows of 3. Row 0 still holds 7s, because each row is a separate copy. So g[0][0] + g[1][0] = 7 + 1 = 8.

</details>

**2. Find the bug.**
`Grid rot(R, vector<int>(C)); for (r…) for (c…) rot[c][R - 1 - r] = g[r][c];` for an R × C grid.

<details class="answer">
<summary>Answer</summary>

The result must have C rows of R, not R rows of C. With R = 2 and C = 3, `rot[2][…]` writes to a third row that does not exist. Declare `Grid rot(C, vector<int>(R));`.

</details>

**3. True or false, with a reason.**
Transposing a grid twice gives back the original grid.

<details class="answer">
<summary>Answer</summary>

True. The first transpose sends (r, c) to (c, r), and the second sends (c, r) back to (r, c). The shape also goes R × C, then C × R, then R × C again.

</details>

**4. Compute by hand.**
In `int a[5][8];`, at which position of the single strip of 40 cells is `a[3][6]`?

<details class="answer">
<summary>Answer</summary>

3 × 8 + 6 = 30. Three full rows of 8 come before row 3, and the cell is 6 places into its row.

</details>

**5. What changes if …**
you want to rotate anticlockwise instead of clockwise?

<details class="answer">
<summary>Answer</summary>

Use the rule (r, c) → (C − 1 − c, r), still into a C × R grid. Equivalently, rotate clockwise three times. Check on the 2 × 3 example: the top-right cell (0, 2), holding 3, goes to (0, 0), the top-left corner, as an anticlockwise turn should do.

</details>

**6. Explain it back.**
In three sentences, explain the difference between `vector<vector<int>> g(R)` and `vector<vector<int>> g(R, vector<int>(C))`, and when each is the right choice.

<details class="answer">
<summary>Answer</summary>

The first makes R rows that are all empty, ready to grow with push_back. The second makes R rows that already hold C zeros each, ready for g[r][c]. Use the first when each row gets its own number of items, such as each student's marks, and the second for a full rectangular grid.

</details>

### Variants and next steps

- **Character grids**, such as mazes made of `#` and `.`, are usually stored as `vector<string>`, one string per row. The grids article (LNG-12) covers reading them, moving in four directions with direction arrays, and staying inside the borders.
- **Lists of neighbours.** The jagged shape `vector<vector<int>> adj(n)`, where `adj[u]` lists the places reachable from u, is how graphs are stored.
- **Flattening.** One vector of R × C cells, indexed `r * C + c`, behaves like `int a[R][C]` and keeps the cells in one strip.
