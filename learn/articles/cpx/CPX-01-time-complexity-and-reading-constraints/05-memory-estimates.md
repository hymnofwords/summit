---
id: CPX-01.05
title: "Memory estimates"
level: L1
hard: false
prereqs: [CPX-01.04]
cues: ["memory limit", "memory estimate", "bytes per element", "MiB", "256 MB", "sizeof", "padding", "2D array memory", "vector of vectors", "stack versus global array", "bitset", "vector<bool>", "memory limit exceeded", "peak memory", "rolling array"]
---

### The program that was fast and still failed

You solve a grid problem. The time estimate is fine: `n · m = 10⁸` simple steps. You declare `int dp[10000][10000];`, compile, and the program does not even start. Or it starts, and the judge answers "memory limit exceeded". The array has `10⁸` cells of 4 bytes each: 400 million bytes, about 381 MiB. The limit was 256.

Time is one resource. **Memory is the other.** Both come with a hard limit, and both can be estimated before you write code. The calculation for memory is even simpler than for time: multiply the number of cells by the size of one cell. This section gives you the sizes to remember, the extra costs that containers add, and the places where memory hides.

> [!picture]
> **Everyday picture: packing a removal van.** The van has a fixed volume, the memory limit. Every box you load takes a known space: the number of items times the size of one item. Some boxes come with packing straw, the overhead of a container. You add up the volumes before you load, because a box that does not fit cannot be squeezed in.
>
> | In the van | In the program |
> |---|---|
> | The volume of the van | the memory limit, usually 256 MiB |
> | One box | one array or container |
> | Items in the box | the cells, `n` of them |
> | Size of one item | `sizeof` of the element: 1, 4 or 8 bytes |
> | Packing straw | container overhead and struct padding |
> | "It does not fit" | memory limit exceeded, or a crash at the start |

![A van of 256 MiB holds an int array of 10^7 cells, a long long array of 10^7 cells and a 5000 by 5000 int grid; a 10000 by 10000 int grid is too big](img/van.svg)

### The idea in plain words

**Bytes = cells × bytes per cell.** That is all. The work is knowing the bytes per cell, and remembering which containers add their own bytes on top.

Two units come up. A **MiB** is `1,048,576` bytes. Judges write "256 MB" and mean 256 MiB, which is about 268 million bytes. The difference is 5 percent, so ignore it, but keep a margin of at least 20 percent for the program itself, the input buffers and the library.

### The precise version: sizes to remember

On a 64-bit machine, this program prints the sizes of the common types and objects:

{{code: CPX-01/sizes.run.md}}

Remember the first lines: `char` and `bool` take 1 byte, `int` 4, `long long` and `double` 8, a pointer 8. A `pair<int, int>` is 8 bytes. The compiler also adds **padding**, so that each field starts at a position that suits its size. Compare these two structs, which have the same three fields:

{{code: CPX-01/snippets.cpp region=memory-sizes}}

`Loose` puts a `char`, then an `int`, then a `char`. The `int` must start at a multiple of 4, so three bytes of padding follow the first `char`, and the struct as a whole must end on a multiple of 4, so three more follow the last one. Total: 12 bytes. `Tight` lists the same fields with the biggest first and needs only 8. For a million elements, that is 12 MB against 8 MB.

Now count the bytes that real containers request. This program replaces `operator new` with a version that adds up the sizes it is asked for:

{{trace: CPX-01/memory.trace.md}}

Look at these rows:

- A `vector<int>` of a million numbers asks for exactly 4 MB. A `vector<long long>` asks for 8 MB.
- `vector<bool>` stores bits, so a million of them take only 125,000 bytes.
- A flat `vector<int>` of `1000 × 1000` takes 4 MB. The same grid as 1000 separate row vectors takes a little more: each row also owns a 24-byte header.
- A million tiny vectors of one number each ask for 28 MB: 24 bytes of header and 4 of data per vector. The allocator then adds about 16 bytes of bookkeeping to every allocation, so the real use is higher still. A `vector<vector<int>>` with many short rows is expensive.
- A `set<int>` with a million numbers asks for 40 MB, ten times a vector ([[LNG-17.09]]).

The last three rows show a 5000 × 5000 grid: 100 MB as `int`, 25 MB as `char`, about 3 MB as bits.

### Example 1 · Will the grid fit?

*Limit: 256 MiB.*

- `int a[5000][5000]`: `25,000,000 · 4 = 100,000,000` bytes, which is 95 MiB. Fits.
- `long long a[5000][5000]`: `200,000,000` bytes, which is 191 MiB. Fits, but with little room once the rest of the program is added. Use with care.
- `int a[10000][10000]`: `400,000,000` bytes, which is 381 MiB. Does not fit.
- `char a[10000][10000]`: `100,000,000` bytes, 95 MiB. Fits.
- `bitset<10000> a[10000]`: `10⁸` bits, 12 MiB. Fits easily.

When the cell values are small, a smaller type solves the problem. If a cell only holds "wall or free" or a number below 250, use `char`. If it holds yes or no, use a bit.

### Example 2 · How many elements can each container hold?

Divide the limit by the bytes per element. For 256 MiB (about `2.7 · 10⁸` bytes):

- `vector<int>`: `2.7 · 10⁸ / 4 ≈ 67 million` numbers.
- `set<int>` at about 40 bytes plus overhead: about 6 million at the very most, and more safely 4 to 5 million.
- `vector<long long>`: 33 million.
- `vector<char>`: 268 million.

This is why a `set` of ten million numbers fails on memory, though a `vector` of ten million is a mere 40 MB. It is also why the standard advice to "use an array when the keys are small" saves memory as well as time.

### Where the memory hides: stack versus global

A local array lives on the **stack**, which is small. This program declares a 4 MiB array inside `main`:

{{code: CPX-01/stack-array.cpp}}

{{code: CPX-01/stack-array.run.md}}

It dies at once with the exit code `0xC00000FD`, a stack overflow, since this machine's default stack is 1 MiB. Many judges raise the stack limit, but you should not depend on it. The same size outside every function is stored in static memory, which holds 64 MiB without a problem:

{{code: CPX-01/global-array.cpp}}

{{code: CPX-01/global-array.run.md}}

The rule is simple. **Put big arrays at the top of the file, or in a** `vector`. [[LNG-13.03]] explains the stack and the heap, [[LNG-13.04]] shows global arrays for big sizes, and [[LNG-13.05]] did the first memory arithmetic. [[LNG-16.05]] shows the same limit for recursion depth, where each active call takes a stack frame.

### Example 3 · Keep only what you need

Many tables are filled row by row, and each row depends only on the one before it. Then you never need the whole `n × m` table: two rows of `m` cells are enough. A table of `10⁴ × 10⁴` `int`s (381 MiB) shrinks to two rows of `10⁴` (80 KB). This is the *rolling array* trick, and it turns a failing memory estimate into a trivial one. You will use it again and again in dynamic programming.

The same holds for time: a table of `10⁸` cells needs `10⁸` steps to fill. The two numbers grow together.

> [!why]
> **Why memory trouble and time trouble usually arrive together.** To use a cell you must write it, and a write is a step. A program that fills `10⁸` cells already spends at least `10⁸` steps, about a second. So the memory you can *use* in one second is limited by the speed of steps as well as by the limit. This is the observation behind the remark in *Principles of Algorithmic Problem Solving* that memory-limit problems and time-limit problems tend to come together. The cases that break the rule are the ones where memory is allocated but untouched, or where the program allocates an enormous table for a tiny input. A `10000 × 10000` array that you only use for `n = 10` still fails to load, since static memory is claimed up front. Allocate by the size of the real input, not by the largest possible one.

### What it costs

Estimating memory takes a minute: cells times size, plus overhead. Two hidden costs are worth knowing:

- **Growth peaks.** When a `vector` outgrows its buffer, it allocates a larger one and transfers the elements. For a moment *both* buffers exist. For a growth from `n` slots to `2n`, budget for about `3n` slots at that instant. Call `reserve(n)` if you know the size.
- **Per-test resets.** A global array of `10⁶` cells is cleared by `fill` in about a millisecond. With `10⁵` tests, that is a hundred seconds. Clear only what you used ([[CPX-01.04]]).

### Where the picture breaks

A box in a van has one fixed size. A program's memory moves:

- **Peak is what counts.** The judge watches the largest use at any moment. Memory you free is available again, so a program that uses 200 MiB for one phase and releases it can reuse the space.
- **Containers grow in jumps.** A vector with 9 elements and capacity 16 has space for 7 more. Count all 16 slots. The growth factor depends on the library.
- **The overhead is not in the type.** `sizeof(vector<int>)` is 24 bytes, and says nothing about the elements, which live elsewhere.
- **Judges measure differently.** Some count only touched pages, some count the whole reservation. Leave a margin.

### Common mistakes

> [!watch]
> **Mixing up MB and MiB, or planning to the last byte.** Symptom: a program that "should" use 250 MB fails. Cause: the program, the libraries and the input buffers also need room. Fix: plan to use at most about 80 percent of the limit.

> [!watch]
> **A giant array on the stack.** Symptom: the program crashes at the first line, with no output. Cause: a local array bigger than the stack. Fix: make it global or a `vector`.

> [!watch]
> `vector<vector<int>>` **with a million tiny rows.** Symptom: memory far above the data size. Cause: 24 bytes of header and about 16 of allocator overhead per row. Fix: one flat vector with an offset array, or reorganise the data.

> [!watch]
> **Using** `int` **where** `char` **or a bit would do.** Symptom: a grid of flags that needs 400 MB. Cause: not shrinking the cell. Fix: `char` for small values, `vector<bool>` or `bitset` for flags.

> [!watch]
> **Sizing arrays by the largest input for every test.** Symptom: memory is fine, but time is not, with many tests. Cause: each test resets or allocates the maximum size. Fix: size by the real `n`.

> [!watch]
> **Forgetting padding in structs.** Symptom: an array of structs is 50 percent bigger than the sum of its fields. Cause: the compiler inserted padding. Fix: order fields from largest to smallest, and print `sizeof` to check.

> [!watch] **Overlooking the memory of the recursion.** Symptom: a depth-first search crashes on a long chain, although the arrays are small. Cause: each open call keeps its own data, often `50` to `100` bytes, and a chain of `10⁶` vertices keeps a million calls open: up to `100` MB. Fix: count depth times size of a call, or use your own stack in a vector.


### Check yourself

**The input fits. Does the copy fit?** You have a 256 MiB limit and 40 million four-byte integers. A helper takes the entire vector by value from an existing vector. How much storage can be live during the call?

<details class="answer">
<summary>Show the reasoning</summary>

The original elements occupy 160 million bytes, about 153 MiB. A full private copy takes the combined payload to about 305 MiB before overhead. If the helper only reads the values, passing by const reference avoids that copy. Estimate memory when both objects are alive.

</details>

1. **Q1:** How many bytes does `long long a[1000][1000]` take?

<details class="answer">
<summary>Show answer</summary>

`10⁶ · 8 = 8,000,000` bytes, about 7.6 MiB.

</details>

2. **Q2:** Does a `set<int>` of 8 million numbers fit in 256 MiB?

<details class="answer">
<summary>Show answer</summary>

No. At about 40 bytes per element it needs 320 million bytes before overhead, over the limit.

</details>

3. **Q3:** A DP table has `5000 × 5000` cells and each row depends only on the previous row. How much memory do you need with a rolling array of `int`?

<details class="answer">
<summary>Show answer</summary>

Two rows of 5000 `int`s: 40,000 bytes, instead of 100 MB.

</details>

4. **Q4:** Why does `struct { char a; int b; char c; }` take 12 bytes?

<details class="answer">
<summary>Show answer</summary>

The `int` must start on a multiple of 4, so 3 bytes of padding follow `a`. The struct must also end on a multiple of 4, so 3 more follow `c`: `1 + 3 + 4 + 1 + 3 = 12`.

</details>

5. **Q5:** A vector holds `10⁷` numbers of type `int`. What is the peak memory if it grew by `push_back` with no `reserve`?

<details class="answer">
<summary>Show answer</summary>

In this doubling example the capacity reaches 16,777,216 cells, which is 67 MB, even though only 40 MB is used. During the last growth the old buffer (33 MB) and the new one (67 MB) exist together, so the peak is about 100 MB. Reserving ten million slots before the first append avoids those growth peaks. The elements themselves require 40 MB.

</details>

### Variants and extensions

- `bitset<N>` needs `N/8` bytes and does 64 bit operations per step. It is also a time tool: a graph with `N = 10⁴` nodes may be handled as a `10⁴ × 10⁴` bit matrix in 12 MiB.
- **Coordinate compression.** If you only use a few distinct values out of a huge range, map them to `0 … k - 1` and use arrays of size `k`.
- **Streaming.** If the input is too large to store, process it as it arrives and keep only a summary.
- **Offline processing** lets you answer questions in a different order and drop data early.
- **Memory profilers.** Tools such as Valgrind or the operating system's task view report the peak. The `operator new` counter in this section does it for containers.

### What to practise next

- **Drill 1:** for five old problems, write the bytes of the biggest structure you used. Would it have fit in 64 MiB?
- **Drill 2:** print `sizeof` for three structs of your own, then reorder the fields to make them smaller.
- **Drill 3:** change a DP of yours to a rolling array and check that the answers do not change.

### Quick recap

- Bytes = cells × bytes per cell. `int` 4, `long long` 8, `char` 1, a pointer 8.
- A `vector` adds 24 bytes of header. A `set` entry costs about 40 bytes, more than ten times an `int`.
- Many small vectors are expensive. Flatten them.
- Big arrays go at the top of the file or in a `vector`, not on the stack.
- A rolling array replaces an `n × m` table by two rows when each row needs only the one before.
- Plan for at most 80 percent of the limit, and allocate by the real input size.
