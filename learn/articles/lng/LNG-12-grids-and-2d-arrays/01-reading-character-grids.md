---
id: LNG-12.01
title: "Reading character grids"
level: L1
hard: false
prereqs: [CON-01, LNG-10, LNG-11]
cues: ["grid", "character matrix", "H rows W columns", "vector<string>", "map input", "find starting cell"]
---

### A map made of characters

Suppose a contest statement hands you a small treasure map. The map has `H` lines, and each line contains `W` characters. A dot `.` marks open grass. A hash `#` marks a solid wall. A single letter `S` marks your starting tile.

Your first task looks tiny. Read the map into memory and print the row and column of `S`.

A beginner who has only solved one-dimensional array problems often panics here. They try declaring `string row0, row1, row2;` for every line. That falls apart the moment `H` reaches 500. Others declare `char a[100][100];` inside `main()` and read one character at a time. That works on tiny samples, then crashes with a runtime error when `H` is 1,000.

A grid is a list of rows. Each row is already a `std::string`. So the whole map fits cleanly into `vector<string> g(H)`. Once you see that shape, reading and searching any rectangular map takes five lines of C++.

> [!picture]
> **Everyday picture: a crossword puzzle printed line by line.** You read row 0 from left to right. Then you drop to row 1, then row 2, and so on. Each printed line is one `std::string`. The stack of lines from top to bottom is a `vector<string>`. You locate any square by naming two numbers: which line down (`r`), and which box across (`c`).
>
> | Crossword puzzle | C++ code |
> |---|---|
> | Total horizontal lines | `H` (also `g.size()`) |
> | Boxes across each line | `W` (also `g[0].size()`) |
> | One entire printed line | `g[r]` (a `std::string`) |
> | One square on line `r`, box `c` | `g[r][c]` (a single `char`) |
> | Open or wall symbol | `'.'` or `'#'` |
> | Reading the whole puzzle | `for (int r = 0; r < H; ++r) cin >> g[r];` |

![A 3 by 4 character grid stored as a vector of strings](img/grid-read.svg)

### Where the picture breaks

A newspaper crossword shows thick black borders around the outside. Computer memory does not. Ask for `g[H][0]` or `g[0][W]`, and no thick border stops you. In a release build on the judge, you read garbage bytes or crash with a segmentation fault.

A crossword also uses 1-based clue numbers along its edges. C++ strings and vectors count from `0`. The top-left corner is always `(0, 0)`. The bottom-right corner of an `H × W` grid is `(H - 1, W - 1)`, never `(H, W)`.

Finally, a printed puzzle has a fixed size drawn in ink. A contest grid arrives dynamically in the input. You read `H` and `W` first. Only then do you size `vector<string> g(H)`.

### Choosing the right 2D container

In competitive programming, you will meet four ways to store a grid. Knowing when to pick each one saves bugs and typing.

1. `vector<string> g(H)` is the default choice for character maps. Every row is a real `std::string`. You can print a whole row with `cout << g[r] << '\n'`. You can compare two rows with `g[r1] == g[r2]`. You can copy an entire board with `auto saved = g;`. Principles of Algorithmic Problem Solving (Chapter 4) recommends this exact representation when replacing clunky `char[8][8]` chess boards.
2. `vector<vector<char>> g(H, vector<char>(W))` works well when characters are separated by spaces in the input. It also helps when you want every cell explicitly filled with one value. It is slightly heavier to type than `vector<string>`.
3. `vector<vector<int>> g(H, vector<int>(W))` is the default choice for numeric grids. Use it for heights, costs, distances, or visited tables. Remember that `vector<vector<int>>(H, vector<int>(W, 0))` automatically fills every cell with `0`.
4. Raw arrays `char g[MAXN][MAXN]` or `int g[MAXN][MAXN]` are fast and contiguous. People sometimes use them in tight DP loops. As PAPS Section 2.11 warns, a **global** raw array is zero-initialised automatically. For an ordinary local array, write `int g[MAXN][MAXN]{};` to zero every cell. Without the initialiser, fill each cell before reading it. Large local arrays can exhaust the stack, so use a vector for a large grid.

For nearly every L1 and L2 grid problem, pick `vector<string>` for characters and `vector<vector<int>>` for integers. Both live safely on the heap. Both know their own dimensions. Both pass cleanly into functions by `const&`.

> [!why]
> **Why** `vector<string>` **beats fixed** `char[MAXN][MAXN]`: Problems often constrain `H * W <= 2 * 10^5` while allowing `H = 2 * 10^5, W = 1` or `H = 1, W = 2 * 10^5`. A fixed `char[200000][200000]` needs 40 gigabytes of memory and cannot even compile. A `vector<string> g(H)` allocates the exact `H * W` bytes needed for that test case, regardless of shape.

### Reading a tight character grid

Most character grids contain no spaces between columns. Each line looks like `.#..` or `..S.`.

{{code: LNG-12/snippets.cpp region=read-char-grid}}

Look closely at what `cin >> g[r]` does. It skips any leftover spaces, blank lines, or Windows `\r` line endings. Then it reads one contiguous word of non-whitespace characters directly into `g[r]`.

That makes `cin >> g[r]` very forgiving. Even if the judge puts an extra blank line between `H W` and row 0, `cin >> g[r]` still reads cleanly. Even if every line ends with `\r\n`, it drops the `\r` automatically.

The `assert((int)g[r].size() == W);` line is a great local safety check. Suppose a statement gives columns then rows and you accidentally swap `H` and `W`. The assertion catches the mismatch right away on your machine.

### Reading a character grid that contains spaces

Now consider ASCII art or a maze drawn with real spaces `' '` as corridors. Run `cin >> g[r]` on `"# # #"`, and extraction stops at the first space. Your row shrinks to `"#"` instead of `"# # #"`. The entire grid goes out of sync.

Use `getline` when spaces are cells. The helper expects the stream to be at the start of the first row. It removes a trailing carriage return when reading Windows line endings.

{{code: LNG-12/snippets.cpp region=read-line-grid}}

### What if the first cell is a space?

After `in >> H >> W`, the newline is still waiting. `in >> ws;` consumes it, but also consumes the spaces at the start of the first row. A row like `"  #"` would shrink from three cells to one.

When the dimensions occupy their own line, read the grid in three steps.

1. Read the dimensions with `cin >> H >> W;`. The stream is still on the header line.
2. Declare `string tail;` and call `getline(cin, tail);` once. This discards the rest of the header, including its newline, and stops before the first cell.
3. Call `auto grid = readLineGrid(cin, H);`. Check that each row has exactly `W` characters, counting spaces.

Try a first row of three spaces followed by `" # "`. The wall belongs at `grid[1][1]`. Skipping whitespace would move it to `grid[0][0]` and lose a whole row. With no header, call the helper directly.

### Reading an integer grid

When a grid holds numbers separated by spaces, read with nested loops.

{{code: LNG-12/snippets.cpp region=read-int-grid}}

Notice the loop order. The outer loop runs over row `r` from `0` to `H - 1`. The inner loop runs over column `c` from `0` to `W - 1`. That matches the exact order in the input file: all of row 0, then all of row 1, and so on.

Watch the value range. Even when each cell fits in `int`, a sum over `H * W` cells can overflow `int`. When `H, W <= 1000` and values reach `10^9`, the total can hit `10^15`. Store running sums in `long long`.

### Scanning for a target symbol

Once the grid is loaded, you often need to locate a unique marker like `'S'` (start), `'E'` (exit), or `'K'` (king).

{{code: LNG-12/snippets.cpp region=find-symbol}}

Returning `pair<int, int>` keeps the function clean and reusable. Returning `{-1, -1}` when the symbol is absent gives callers a clear sentinel to check.

Check whether the problem expects 0-based or 1-based coordinates in the output. Inside C++ code, stay 0-based everywhere so indexing stays natural. Convert only on the final `cout` line: `cout << r + 1 << ' ' << c + 1 << '\n';`.

### Worked example 1: finding `S` on a 3 × 4 map

Trace `findCell(g, 'S')` on this 3 × 4 grid:

```text
3 4
.#..
..S.
###.
```

| Check | `r` | `c` | `g[r][c]` | Matches `'S'`? | Action |
|---:|---:|---:|:---:|:---:|---|
| 1 | 0 | 0 | `'.'` | no | continue |
| 2 | 0 | 1 | `'#'` | no | continue |
| 3 | 0 | 2 | `'.'` | no | continue |
| 4 | 0 | 3 | `'.'` | no | continue |
| 5 | 1 | 0 | `'.'` | no | continue |
| 6 | 1 | 1 | `'.'` | no | continue |
| 7 | 1 | 2 | `'S'` | yes | return `{1, 2}` |

Notice the loop stops as soon as it finds `'S'`. If the problem guarantees a unique `'S'`, returning early is clean and exact. If the problem asks for the **last** occurrence, update `ans = {r, c}` without returning early. If it asks to count **all** occurrences, keep a counter `int cnt = 0;` and visit every cell.

### Worked example 2: space-separated characters vs packed rows

Look at this tricky input format:

```text
2 3
A B C
D E F
```

What happens if you run `vector<string> g(H); for (int r = 0; r < H; ++r) cin >> g[r];`? You read `g[0] = "A"` and `g[1] = "B"`. The letters `C`, `D`, `E`, `F` sit unread in the input stream!

Instead, read cell by cell using `cin >> ch`:

- Allocate `vector<string> g(H, string(W, '.'));`
- Loop `for (int r = 0; r < H; ++r)`
- Inside it, loop `for (int c = 0; c < W; ++c) cin >> g[r][c];`

Because `cin >> ch` skips spaces, tabs, and newlines, it fills `g[0] = "ABC"` and `g[1] = "DEF"`. Even if the judge wraps a long row onto two lines, cell-by-cell reading still lands every character in the right box.

### Reading `H` and `W` in the right order

Some statements say: "Given `H` and `W`, followed by `H` lines of `W` characters." Here the outer loop runs `H` times. Each row string has length `W`.

Other statements say: "Given width `W` and height `H`, followed by `H` lines." They hand you `W` first! If you blindly write `cin >> H >> W;`, every rectangular test breaks or crashes. Square samples (`5 5`) hide this bug completely, because swapping `5` and `5` changes nothing.

Build a habit right now. Always test rectangular grids like `2 × 5` and `5 × 2` locally whenever you write a grid program.

### Checking memory limits for large grids

Multiply `H * W * sizeof(T)` in your head before allocating any 2D container.

- A `char` takes 1 byte. A `1000 × 1000` grid takes 1 MB. Even `5000 × 5000` takes 25 MB, which fits comfortably in 256 MB.
- An `int` takes 4 bytes. A `1000 × 1000` grid takes 4 MB. A `10000 × 10000` grid takes 400 MB and triggers **Memory Limit Exceeded.**
- A `long long` takes 8 bytes. A `4000 × 4000` grid takes 128 MB, leaving tight room for other data.

When `H * W <= 2 * 10^5` with dynamic shapes, `vector<string>` or `vector<vector<int>>` uses only a couple of megabytes. Remember that each `std::vector` row also carries a tiny 24-byte header, so avoid `200,000` rows of length `1` holding `int`s if memory is razor-tight. (Even then, `200,000 * 24` bytes is under 5 MB.)

### Common mistakes

> [!watch]
> **Swapping** `H` **and** `W`. Symptom: square sample passes, rectangular hidden test crashes or returns Wrong Answer. Cause: reading `cin >> H >> W;` when the statement gives width first. Fix: verify which variable counts **rows** (number of lines) and test a `2 × 5` input locally.

> [!watch]
> **An empty or shifted first row.** Symptom: the first row is empty, and the last one is missing. Cause: `cin >> h >> w` leaves the end of the line in the input, and the first `getline` reads just this rest. Fix: call `cin.ignore()` or an extra `getline` **once**, before the loop. Inside the loop it would eat every second row.

> [!watch]
> **Leaving Windows** `'\r'` **at the end of a row.** Symptom: `g[r].size()` equals `W + 1` and string comparisons fail silently. Cause: CRLF line endings leave `'\r'` before `'\n'`. Fix: add `if (!g[r].empty() && g[r].back() == '\r') g[r].pop_back();` after `getline`.

> [!watch]
> **Mixing 1-based coordinates with 0-based arrays.** Symptom: off-by-one shift or crash when `r == H`. Cause: reading 1-based `(r, c)` directly into `g[r][c]`. Fix: decrement `--r; --c;` right after reading, and convert back only when printing.

> [!watch]
> **Declaring a large local raw array inside** `main()`. Symptom: instant crash before reading input, or random garbage values. Cause: local raw arrays live on the tiny call stack and are not zero-initialised. Fix: use `vector<string>` or `vector<vector<int>>` instead.

> [!watch]
> **Reading digits without spaces as numbers.** Symptom: for the rows `305` and `120` the first cell is 305, and then the input seems to end too early. Cause: `cin >> x` with an `int` takes all neighbouring digits. Fix: read the row as a `string`, and turn each cell into a number with `g[r][c] - '0'`.

> [!watch]
> **Comparing a character with a number.** Symptom: `if (g[r][c] == 1)` is never true, although the map is full of ones. Cause: the cell holds the character `'1'`, whose code is 49. Fix: compare with `'1'`, in single quotes.

### Time and space complexity

Reading an `H × W` grid visits every cell once. Reading takes $O(HW)$ time and $O(HW)$ memory. Searching for a single symbol takes at most $O(HW)$ time and $O(1)$ extra memory.

Check the scale with fast I/O (`ios::sync_with_stdio(false); cin.tie(nullptr);`). If `H, W <= 1000`, $HW \le 10^6$ reads in a few milliseconds. Without fast I/O, reading a million integers can take hundreds of milliseconds on some judges.

### Check yourself

1. **Q1:** You read `3 5` followed by three 5-character strings. What are `g.size()` and `g[0].size()` for `vector<string> g(H)`?

<details class="answer">
<summary>Show answer</summary>

`g.size()` is `3` (number of rows `H`), and `g[0].size()` is `5` (number of columns `W`).

</details>
2. **Q2:** A grid contains spaces inside corridors (`"#   #"`). Should you read rows with `cin >> g[r]` or `getline`?

<details class="answer">
<summary>Show answer</summary>

Use `getline` after eating the trailing newline (and strip any trailing `'\r'`). `cin >> g[r]` splits on spaces and destroys row alignment.

</details>
3. **Q3:** A problem gives `H * W <= 2 * 10^5`, where `H` can be `2 * 10^5` and `W = 1`. Why does `char g[200005][200005]` fail?

<details class="answer">
<summary>Show answer</summary>

It tries to allocate roughly 40 GB of memory. Use `vector<string> g(H)` so you allocate only about 200 KB plus small headers.

</details>
4. **Q4:** A problem gives `H = 0` as a possible edge case. Why is writing `int W = g[0].size();` unsafe?

<details class="answer">
<summary>Show answer</summary>

`g[0]` accesses out of bounds on an empty vector. Guard it with `int W = H ? (int)g[0].size() : 0;`.

</details>
5. **Q5:** What does `findCell(g, 'S')` return if `'S'` appears twice in the grid?

<details class="answer">
<summary>Show answer</summary>

It returns the first occurrence in row-major order (smallest `r`, then smallest `c`), because it returns immediately on match.

</details>

6. **Q6:** A row is the string `"305"`. What are `g[r][0]` and `g[r][0] - '0'` as numbers?

<details class="answer">
<summary>Answer</summary>

`g[r][0]` is the character `'3'` with the code 51. `g[r][0] - '0'` is `51 - 48 = 3`, the digit you want to calculate with.

</details>

### What to practise next

- **Drill 1:** Read an `H × W` character grid of `.` and `#` and print the total count of `#` cells.
- **Drill 2:** Read an `H × W` grid containing one `S` and one `T`. Print their 1-based coordinates, one per line.
- **Drill 3:** Read an `H × W` grid that contains spaces using `getline` and `'\r'` stripping. Replace every space with `'_'` and print it.
- **Try online:** `AtCoder ABC 280 A — Pawn on a Grid` (linked in the Practice panel).

### Quick recap

- Store packed character grids in `vector<string> g(H)` and numeric grids in `vector<vector<int>> g(H, vector<int>(W))`.
- Use `cin >> g[r]` for packed rows. When spaces matter, finish the header line once and use `getline` for each row.
- Read space-separated characters cell by cell with `cin >> g[r][c]`.
- Subtract `1` from 1-based coordinates right after reading, and guard `g[0]` if `H` can be `0`.
- Test a rectangular `2 × 5` input so swapped `H` and `W` never slip past.
