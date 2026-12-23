---
id: LNG-20.01
title: "Cache-friendly memory layout"
level: L5
hard: false
prereqs: [GR-03]
cues: ["cache", "memory layout", "loop order", "why is my matrix loop slow", "row-major", "locality"]
---

> [!story] The desk and the archive
> You work at a desk. The archive is in the cellar. For each document you walk down two floors. So you never fetch a single sheet, but a whole folder. If the next sheet you need lies in the same folder, it is already on your desk. If it lies in another one, you have to go down again.
>
> A processor works exactly like this. Calculating is fast, fetching is slow. So the order in which you visit your data can matter more than the number of calculations.

### The picture: folders of 64 bytes

> [!picture] Desk, shelf, cellar
> Between the processor and the main memory lie small, fast stores, the caches. They always fetch whole folders.
>
> | In the office | In the computer |
> |---|---|
> | the desk | the first cache, a few dozen kilobytes |
> | the shelf in the corridor | the second and third cache, some megabytes |
> | the cellar | the main memory |
> | a folder | a **cache line**, 64 bytes: 16 `int` |
> | "the sheet is already here" | a cache hit |
> | walking to the cellar | a cache miss |

![A 3 by 3 matrix lies row after row; reading a row touches neighbours, reading a column jumps.](img/layout.svg)

### The idea in plain words

Memory is one long street. A two-dimensional table lies in it row after row. If you go through the table row by row, you walk along the street, and each folder serves for 16 numbers. If you go column by column, you jump from folder to folder and use one number of each. The number of additions is the same, but the number of ways to the cellar is up to 16 times as large.

### A tiny example by hand

{{trace: LNG-20/layout.trace.md}}

On the left, each step goes to the neighbour. On the right, each step jumps over two.

> [!pause] Predict first
> A cache line holds 16 `int`. How many lines does one touch when summing up a row of 4096 `int`? And a column?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The row: `4096/16 = 256`. The column: 4096 different lines.
>
> </details>

### The precise version

For a table with `n` columns in one flat array, the cell `(i, j)` lies at the index `i·n + j`.

- `j` grows by 1: the index grows by 1. Good.
- `i` grows by 1: the index grows by `n`. Bad for large `n`.

So the **inner** loop should run over the last index. For the product of matrices, `c[i][j] += a[i][k]·b[k][j]`, the order `i, k, j` achieves this: in the inner loop, both `c` and `b` move by one place, and `a[i][k]` stays the same.

{{code: LNG-20/layout.teach.cpp region=solve}}

### Why it works

**The result is the same.** Each `c[i][j]` is a sum over `k`. The order of the loops changes only the order in which the summands arrive.

**The ways are different.** In the order `i, j, k`, the inner loop walks down a column of `b`: a jump of `n` places each time. In the order `i, k, j`, it only walks along rows. In addition, the compiler can handle several neighbours at once ([[LNG-20.06]]).

**In one breath.** Let the innermost loop walk along the street.

**Check on the tiny example.** In the left column, the index grows by 1 each time ✓.

### What it costs

All numbers in this topic were measured on one computer (Intel i5-14500, GCC 15.2, `-O2` unless something else is stated). On another one they will be different, but the relations are typical.

| Task | good order | bad order |
|---|:---:|:---:|
| sum of a 4096 × 4096 table | 3.8 ms (rows) | 46 ms (columns) |
| product of two 800 × 800 matrices | 144 ms (`i, k, j`) | 343 ms (`i, j, k`) |

The sum is 12 times slower with the same 16.8 million additions.

### Example problem E1: product of matrices

> **Problem.** Multiply two `n x n` integer matrices.
>
> Limits: `n ≤ 6` in the tests; the pattern is the same for `n = 2000`.
>
> Example: the identity times `[[3,4],[5,6]]` gives `[[3,4],[5,6]]`.

**From first reading to a plan.** One flat vector per matrix, loops `i, k, j`.

**Testing.** The result was compared with the textbook triple loop on random small matrices.

{{code: LNG-20/layout.contest.cpp region=snippet}}

### How slow is a jump?

A small experiment: 8,388,608 numbers form one large circle, and one follows it from place to place, `x = next[x]`. The program is the same in both cases, only the circle is different.

- The next place is the neighbour: 10.6 ms, 1.3 nanoseconds per step.
- The next place is random: 599 ms, 71 nanoseconds per step.

In the time of one such jump, one can add up about 600 neighbouring numbers of a `vector`. This is why **linked structures** are slow: lists, sets, maps, trees with `new`. Each step leads to an unknown place, and the processor cannot fetch the next one before it has read this one.

| One million numbers | time |
|---|:---:|
| sum over a `vector` | 0.11 ms |
| sum over a `list` whose nodes were made one after another | 4.2 ms |
| walk through a `set` with random insertions | 83 ms |
| sort a `vector` and walk through it | 51 ms |

Look at the last two lines. It is faster to **sort all the numbers** than to walk once through a finished set. So for "first insert everything, then read in order", use a vector and `sort`.

### Fields side by side, or one after another?

A record has 64 bytes, but a loop needs only one `double` of it. For a million records, the sum over this field took 2.2 ms. With the field in a vector of its own, it took 0.42 ms. In the first case, each cache line brings one useful number, in the second eight.

- **Record by record** (array of structures) is good if you need all fields of one element together.
- **Field by field** (structure of arrays) is good if a loop needs one field of all elements.

**Order within a record.** `struct { char a; int b; char c; double d; }` has 24 bytes, although the fields need only 14. Each field must begin at a multiple of its size, so gaps arise. Sorted by size, `double, int, char, char`, there are 16. So put the largest fields first.

### Making things smaller

Data that fit into the cache are fast. So saving memory often saves time as well.

- **Smaller types.** `int` in place of `long long`, `unsigned char` for small numbers, a bitset for yes and no ([[LNG-20.07]]).
- **Coordinates compressed** to 0 … n − 1, and arrays in place of maps.
- **Only the last row** of a DP table ([[DP-02]]).
- **Sparse tables without pointers.** Bentley tells of a map with 200 × 200 cells, of which only 2000 were used. A full table with 16-bit numbers took 80 kilobytes. Three arrays were enough: for each column the place where its points begin (201 numbers), and for all points, sorted by column, the row and the number (2000 each). That is 4201 numbers of 16 bits, about 8.4 kilobytes. You know this form from graphs: all edges in one array, and for each vertex the start of its part ([[GR-01]]).
- **Calculate in place of storing.** If a value follows quickly from others, do not store it.

For small nodes made with `new`, the administration costs more than the content. Bentley's records of 8 bytes used 48 bytes each on one of his systems. A `vector` as a store, with numbers in place of pointers, avoids this.

### Two more tricks for tables

**Go through in blocks.** Transposing a table reads rows and writes columns: one of them always jumps. Divide the table into blocks of 32 × 32 and finish one block after another. Then both the read and the written lines of the block fit into the cache together.

**Avoid powers of two as row lengths.** With 4096 columns, the cells of one column fall into the same few places of the cache and push one another out. Both tricks, measured by transposing a table of `int`:

| | 4096 × 4096 | 4099 × 4099 |
|---|:---:|:---:|
| row by row | 200 ms | 54 ms |
| in blocks of 32 × 32 | 49 ms | 12 ms |

The table on the right is a little larger, and yet it takes only a quarter of the time. In contests, a little padding is enough: `n + 5` columns. Together the two tricks bring a factor of 17, and not one single number is copied less.

**Reorder the queries.** If 10^6 queries jump into a large table, sort them by their place first. Then neighbouring queries use the same lines. This is the idea of [[DS-14.01]] once more, this time for the sake of the memory. Mo's algorithm ([[DS-11.04]]) lives from it.

> [!pause] Quick check
> Which index should be the innermost for a DP `f[k][i][j]`, if all three loops may be exchanged?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `j`, the last one. Neighbouring values of `j` are neighbours in memory.
>
> </details>

### Where the picture breaks

> [!picture] Where the office differs
> You know which folder you will need next. The processor guesses.
>
> | The picture suggests | What is true |
> |---|---|
> | you must order each folder | the processor recognises regular steps and fetches the next lines in advance |
> | fetching one folder at a time | several can be on their way together, if the addresses are known |
> | the desk has a fixed order | what has not been used for a long time is thrown out |
> | a clever order always helps | for small tables that fit completely into the cache, the order hardly matters |

### Mistakes and misconceptions

> [!watch] The loops exchanged although the calculation does not allow it
> The cell `dp[i][j]` uses `dp[i−1][j+1]`, one row up and one to the right. If the columns run outside, column `j + 1` is not finished yet, and you read 0. The faster order gives a wrong answer. Write down the cells that are needed, and exchange the loops only if they are still ready.

> [!watch] `vector<vector<int>>` with many short rows
> A million rows with 3 numbers each: the numbers need 12 MB, but the headers of 24 bytes each need 24 MB more. The rows also lie scattered in memory, so nearly every row is a new cache miss. One flat vector with the index `i·n + j` has neither problem.

> [!watch] `i·n + j` with overflow
> For `n = 50,000`, the index exceeds the range of `int`. (And 2.5·10^9 cells do not fit anyway.)

> [!watch] Counting only the operations
> Both ways through the table make `n²` additions, and yet one was about 12 times slower in our measurement. The rest is waiting for memory. The class tells you how the time **grows**. For the factor in front, look at how far each step jumps.

> [!watch] A `map` for keys from 0 to `n − 1`
> For 100,000 keys, every access makes about 17 jumps through the memory. A vector needs one. The answers are equal, so only the clock shows it. If the keys are small whole numbers, the key **is** the index. Keep the `map` for large or sparse keys.

> [!watch] Improving a loop that hardly counts
> A loop takes 1 percent of the time, and you make it ten times faster. The program then needs 99.1 percent of the old time, and nobody notices. Measure first where the time goes, and start with the largest part.

> [!watch] Measuring with small `n`
> A table with 100 × 100 numbers needs 40 KB and fits into the fast memory. Both loop orders take the same time, and you conclude that the order plays no part. With 5000 × 5000, 100 MB, the picture changes. Measure with the largest size that the statement allows.

### Check yourself

**1. Compute by hand.** The index of the cell (3, 5) in a table with 10 columns?

<details class="answer">
<summary>Answer</summary>

35. Three complete rows with 10 cells come first, and then five more cells.

</details>

**2. Compute by hand.** How large is `struct { int a; double b; int c; }`?

<details class="answer">
<summary>Answer</summary>

24 bytes: 4 + 4 (gap) + 8 + 4 + 4 (gap at the end). With the `double` first, it is 16.

</details>

**3. Predict.** In the order `k, i, j` for the matrix product: is the inner loop good?

<details class="answer">
<summary>Answer</summary>

Yes, it is the same inner loop. Only the outer two are exchanged.

</details>

**4. True or false.** An algorithm with fewer operations is always faster.

<details class="answer">
<summary>Answer</summary>

False. Walking through a set needs fewer operations than sorting, and was slower, because it jumps through memory.

</details>

**5. Find the bug.** A program stores a table by `j·n + i` and lets `j` run in the inner loop.

<details class="answer">
<summary>Answer</summary>

Neighbouring `j` are `n` places apart, so each step jumps in memory. Exchange the loops, or store by `i·m + j`.

</details>

**6. What changes if.** the table has only 50 × 50 cells?

<details class="answer">
<summary>Answer</summary>

50 × 50 numbers are 10,000 bytes. They fit into the first cache, so the order hardly matters.

</details>

**7. Explain it back.** Why does a cache line help with rows but not with columns?

<details class="answer">
<summary>Answer</summary>

The 15 neighbours fetched along with a number are used at once when one goes along a row. In a column, one needs only one of them before the line is thrown out again.

</details>

### Change one thing

A graph is stored as `vector<vector<int>>`, and a BFS over 10^6 vertices is too slow. Predict two improvements.

First: all edges in one array with the starts of each vertex. Second: number the vertices in the order in which a BFS or DFS meets them. Then neighbours in the graph are more often neighbours in memory.

### Quick recap

- Memory is fetched in lines of 64 bytes; neighbours come free.
- The innermost loop runs over the last index.
- A random jump costs as much as adding up hundreds of neighbours.
- `vector` and `sort` beat lists, sets and maps in many cases.
- Smaller data are faster data.
