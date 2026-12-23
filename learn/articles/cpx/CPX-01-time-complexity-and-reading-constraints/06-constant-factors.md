---
id: CPX-01.06
title: "Constant factors"
level: L3
hard: false
prereqs: [CPX-01.05, CPX-01.03]
cues: ["constant factor", "cache", "cache line", "locality", "row-major", "loop order", "column by column", "endl", "pass by value", "remainder cost", "worst-case input", "profile", "tuning order", "time limit with the right Big-O"]
---

### Same count, fifteen times slower

Two functions compute the total of every column of an `n × n` grid. Both visit each cell once, so both do `n²` steps and both are `O(n²)`. One walks down each column. The other walks along each row and adds into a running total per column. Here are the times on this machine:

{{code: CPX-01/columns.run.md}}

For `n = 4000` the column-by-column version takes about `0.07` seconds and the row-by-row version about `0.004`. That is a factor of fifteen or more for the *same* number of steps. Big-O cannot see this difference, because it counts steps and gives each step the same weight.

This section is about the weight of a step: the **constant factor** that `O(n²)` hides. It matters when your method already has the right class and still exceeds the time limit. You will learn where the factor comes from (mostly memory), how to measure it, which tricks pay and which do not, and in what order to work.

> [!picture]
> **Everyday picture: the librarian's four places.** A librarian answers questions by fetching books. On the desk, a book is at hand. In the cabinet beside the desk, it takes a few moments. On the shelf across the room, it takes a walk. In the storeroom, it takes a trip. When the librarian fetches a book from the storeroom, she also brings the books next to it on the shelf, because they are in the same box. If the next question needs a neighbour, it is already on the desk. If the next question needs a book from the far end of the room, she walks again.
>
> | In the library | In the computer |
> |---|---|
> | The desk | the first-level cache, about 32 KiB, about 1 ns |
> | The cabinet | the second-level cache, hundreds of KiB, a few ns |
> | The shelf | the third-level cache, several MiB, tens of ns |
> | The storeroom | main memory, gigabytes, about 100 ns |
> | A box of neighbouring books | a cache line, 64 bytes, 16 `int`s |
> | Questions about neighbours | reading an array in order |
> | Questions that jump around | random reads, pointer chasing, column walks |

![Four places the processor can fetch from: about 1 ns, 4 ns, 20 ns and 100 ns](img/desk.svg)

### The idea in plain words

Three things make one step cheap and another expensive:

1. **Where the data is.** A cell the processor has used a moment ago, or whose neighbour it used a moment ago, is cheap. A cell that sits far away is up to a hundred times dearer.
2. **What the step does.** An addition is cheap. A division or a remainder with an unknown divisor is a few times dearer. A function call, a memory allocation or a copy of a long string is dearer still.
3. **What is happening around the step.** Flushing the output after every line, or copying a big vector every time a function is called, adds cost that has nothing to do with the algorithm.

The first one is the most important and the least visible, so we start there.

### The precise version: memory comes in lines

When the processor reads one `int`, it does not fetch four bytes. It fetches a whole **cache line** of 64 bytes, which holds 16 neighbouring `int`s, and keeps it in a fast cache. If the next step needs the neighbour, it is already there. If the next step needs a cell that is far away, the processor fetches another line and may throw away one it still needs.

A grid stored as rows in memory (the C++ default) has `g[row][col]` and `g[row][col + 1]` next to each other, while `g[row][col]` and `g[row + 1][col]` are a whole row apart. Compare the two loop orders:

{{code: CPX-01/snippets.cpp region=column-sums}}

`columnSumsSlow` takes one column at a time. Each step goes to the next row, which is `4n` bytes away. Every read lands in a different cache line, and by the time the loop returns to the same column, the lines have been evicted. `columnSumsFast` takes one row at a time. It reads 16 neighbouring cells from one line before it needs the next, and the array of column totals stays in the cache.

In the table above, the ratio depends on `n`. For `n = 250` the whole grid is 244 KiB and sits in the cache, so the difference is small. As `n` grows past the size of the caches, the ratio climbs, to 15 or more at 62 MiB.

The same effect decides the first rows of the speed table in [[CPX-01.03]]. Reading an array in order ran at billions of steps per second. Reading random places in a 64 MiB array ran at about ten million per second. That is a hundred times lower for the same program text.

### The cost of the operation itself

Here are four small measurements. Each pair does the same job in two ways:

{{code: CPX-01/constants.run.md}}

- **Remainder.** A loop with `% m`, where `m` is known only at run time, took about `0.47` seconds for `10⁸` steps. With the constant `1000000007` it took about `0.27`, because the compiler replaces a division by a constant with a multiplication. With a mask (`& 1048575`) it took about `0.09`. A remainder by a variable is a few times dearer than an addition.
- **Division by two and shifts.** `x / 2` and `x >> 1` took the same time, `0.40` against `0.41` seconds. The compiler already does that conversion for you. Writing the shift yourself gains nothing and makes the code harder to read.
- **Passing a vector.** Passing a 100,000-element vector by value, 20,000 times, copies it each time and costs over a tenth of a second. Passing it by `const&` costs nothing measurable.
- **Output.** Writing 300,000 lines with `endl` took about `0.5` seconds. Writing the same lines with `'\n'` took about `0.01`. `endl` flushes the buffer on every line.

The lesson of the pairs: *some* tricks pay a lot (`endl`, copies, loop order), and some pay nothing (shifts for division by two). Measure before you tune.

### Example problem E1 · Column totals of a big grid

*Problem.* A grid has `n` rows and `n` columns, `n ≤ 4000`, with whole numbers up to 1000. Print the total of every column. The time limit is one second, and the grid arrives as input.

*Step 1: the class.* There are `n²` cells and each must be read at least once, so `Θ(n²)` is the best possible: `1.6 · 10⁷` steps. Both loop orders have this class, and both are fast enough by the estimate of [[CPX-01.03]].

*Step 2: the constant.* Reading `1.6 · 10⁷` numbers with `cin` takes far longer than either summing loop, so fast input matters more here than loop order. But if the grid is already in memory (a generated test, say), the loop order is the whole cost. The row-by-row loop is the safe choice: it is as short, and no slower in any case.

*Step 3: the answer.* Store the grid as rows. Keep `vector<long long> total(n)`. For each row, for each column, add the cell to `total[col]`. After the last row, print `total`. The code is `columnSumsFast` above. The total of one column is at most `4000 · 1000 = 4 · 10⁶`, which fits in `int`, but `long long` is harmless.

*Step 4: the check.* The two functions return equal vectors, and a test in `snippets.cpp` checks that on a random grid. The measured times above show the gap grows with `n`, from 1.5× at 250 to about 16× at 4000.

The moral: when a task allows a choice of loop order, **make the inner loop run along the memory**. For a row-major grid, the inner loop should change the column index.

### Example 2 · Do not tune what the compiler already tunes

A programmer who has heard that "shifts are faster than division" rewrites every `x / 2` as `x >> 1`. The measurement above shows the two loops run in the same time (about `0.4` seconds each), because the optimiser already turns division by a power-of-two constant into a shift (with a small fix for negative numbers). The rewrite gains nothing, and it hides the meaning of the code. Compilers are good at local arithmetic. They are poor at changing how you use memory, how often you copy, and how much you print. Spend effort there.

### Example 3 · A tuning order that works

When a program of the right class is too slow, work through these steps in order and stop as soon as it passes:

1. **Build the worst-case input.** The largest `n`, with the nastiest shape (all equal, sorted, reversed, many tests).
2. **Time it with** `-O2`. A debugging build tells you nothing ([[CPX-01.03]]).
3. **Find the part that takes the time.** Print the clock between phases. Shaving 10 percent from a phase that takes a second beats removing 100 percent of a phase that takes a hundredth.
4. **Fix input and output.** Fast input, `"\n"`, one big write at the end.
5. **Fix copies.** Pass big objects by reference. Move or reserve instead of repeated copies.
6. **Fix memory order.** Loop along the memory. Prefer one flat array to many small ones. Use a smaller element type if the values allow.
7. **Only then consider arithmetic tricks.** And measure each one.

Most programs are saved by steps 4 to 6.

> [!why]
> **Why the processor keeps lines and why nearby reads are free.** Fast memory is small because speed costs space and power: a larger store must be farther from the arithmetic units, and distance takes time. So computers have a hierarchy. Each level is bigger and slower than the one before. Programs tend to reuse data they used recently (*temporal locality*) and to use data next to the data they used a moment ago (*spatial locality*). The hardware bets on both. It keeps recent lines, it fetches whole lines, and when it sees reads going forward in order, it *prefetches* the next lines before you ask. A loop along a row wins all three bets. A loop down a column wins none of them: every step pays for a fresh line, and the prefetcher cannot guess a stride that large. The cost of a miss is a hundred times that of a hit, and that ratio is the origin of the factors you measured.

### What it costs

Tuning constants has three costs. It takes **time**, which in a contest you may not have. It makes code **harder to read**, so bugs creep in. And it is **fragile**: a trick that helps on this machine may not on the judge. That is why the order above begins with measuring, and why the first move is always to fix the class.

The benefit is large when the loop is hot. A factor of ten from memory order costs one line to change, and the cost of reading `cin` through `endl` is easily 50 times the cost of the algorithm.

### Where the picture breaks

The librarian's places are a useful model, and they simplify four things:

- **Real caches have more rules.** Lines map to fixed slots in the cache, so some strides are especially bad (a power-of-two row length can make many rows compete for the same few slots). The model does not predict that.
- **Some costs are not memory.** A branch that the processor guesses wrongly stalls it. A data-dependent `if` on random data can slow a loop down several times. This is not measured here, but it is the second big source of hidden cost.
- **The compiler can change the loop.** With optimisation it may vectorise a simple loop and process several cells per step, which is why the in-order array read ran at five billion per second.
- **The numbers are typical, not exact.** The four figures in the picture vary from one processor to the next.

### Common mistakes

> [!watch]
> **Tuning before fixing the class.** Symptom: hours spent making an `O(n²)` method 3 times faster when `n = 10⁵` needs `n log n`. Cause: the constant cannot rescue a class that is a factor of `n` too slow. Fix: settle the class first ([[CPX-01.04]]).

> [!watch]
> **Looping against the memory layout.** Symptom: a grid solution is far slower than the step count predicts. Cause: the inner loop changes the row index of a row-major array. Fix: make the last index the one that changes fastest.

> [!watch]
> **Using** `endl` **in a loop.** Symptom: output of `10⁵` lines is the slowest part of the program. Cause: `endl` flushes each line. Fix: `'\n'`, and flush once at the end.

> [!watch] Handing over large objects by value
> `bool ok(vector<int> v, int x)` is called 20 times by a binary search, or 10^5 times in a loop. Each call copies the whole vector. With `const vector<int>& v` nothing is copied, and nothing else in the function changes.

> [!watch]
> **Micro-optimising the compiler's job.** Symptom: unreadable code with `<<` and `&` instead of `*` and `%`, and no gain. Cause: believing that tricks always pay. Fix: measure, and keep only what is faster.

> [!watch]
> **Timing the wrong build or the wrong input.** Symptom: you think you fixed it, and the judge disagrees. Cause: a debug build, or a small input. Fix: `-O2` and the worst-case input, as in [[CPX-01.03]].

> [!watch] **Letting a vector grow in the innermost loop.** Symptom: a correct program is several times slower than expected. Cause: `vector<int> row(m);` inside the loop asks for memory and gives it back in each round, `10⁶` times. Fix: create it once before the loop, and only reset its content with `fill` or `assign`.


### Check yourself

1. **Q1:** The loops `for i, for j: s += g[i][j]` and `for j, for i: s += g[i][j]` both do `n²` steps. Which is faster for a large `vector<vector<int>>`, and why?

<details class="answer">
<summary>Show answer</summary>

The first, with `j` inside. It reads consecutive cells of a row, so each 64-byte line serves 16 reads. The second jumps a whole row between reads.

</details>

2. **Q2:** How many `int`s fit in one 64-byte cache line?

<details class="answer">
<summary>Show answer</summary>

With 4-byte `int`s, one 64-byte line holds `64 / 4 = 16` integers. A block of 16 consecutive integers that starts partway through a line can still touch two lines.

</details>

3. **Q3:** Should you replace `x / 2` by `x >> 1` to speed up a hot loop?

<details class="answer">
<summary>Show answer</summary>

No. Measured, both take the same time, since the compiler already makes that change. Keep the clearer form.

</details>

4. **Q4:** What is the cheapest fix for a program that prints `2 · 10⁵` lines with `endl` and takes 0.3 seconds on output alone?

<details class="answer">
<summary>Show answer</summary>

Replace `endl` with `'\n'`. This removes a flush per line, a gain of well over an order of magnitude on output.

</details>

5. **Q5:** An `O(n²)` method needs 5 seconds at `n = 10⁵` for a 1-second limit. Can constant tuning fix it?

<details class="answer">
<summary>Show answer</summary>

Unlikely. A factor of five is possible only with luck, and `n = 10⁵` is a band that asks for `n log n`. Find a better class first.

</details>

6. **Q6:** Program A needs `100 · n` steps, program B needs `n²`. For which `n` is B faster? Which do you hand in for `n = 10⁵`?

<details class="answer">
<summary>Answer</summary>

B is faster below `n = 100`, since there `n² < 100n`. For `n = 10⁵` you hand in A: `10⁷` steps against `10¹⁰`. Constants matter for small sizes, the class for large ones.

</details>

### Variants and extensions

- **Blocking (tiling).** For problems that need both a row walk and a column walk, such as transposing a big matrix, process small square blocks that fit in the cache.
- **Array of structs versus struct of arrays.** If a loop reads one field of many records, storing each field in its own array wastes less of each cache line.
- **Vectorisation.** Simple loops over arrays can run several elements per step. Keep the loop body simple and the data contiguous, and compile with `-O2`.
- **Branch prediction.** Making an unpredictable `if` branch-free, with arithmetic, can speed up a loop that processes random data.
- **Fast input and output.** `ios::sync_with_stdio(false)`, `cin.tie(nullptr)` and reading in bulk matter for `10⁶` numbers. [[LNG-20]] collects these techniques.
- **Precomputation.** Moving a repeated calculation out of a loop (a square root, a table of powers) removes work instead of speeding it up.

### What to practise next

- **Drill 1:** run `columns.cpp` for `n = 1000, 2000, 4000, 8000` on your machine. At which `n` does the gap open up?
- **Drill 2:** write a loop that sums a `vector<int>` of `10⁷` numbers in order, and another that visits the same numbers in a random order (use a shuffled index vector). Compare times.
- **Drill 3:** take one of your older solutions that prints many lines. Replace `endl`, and time before and after.

### Quick recap

- Big-O counts steps. The constant factor is the cost of a step, and it can be a factor of ten or a hundred.
- Memory comes in 64-byte lines. Walking along memory is fast, jumping is slow.
- For a grid, the inner loop should change the column index. The measured gap was 16 times at `n = 4000`.
- `endl` flushes every line, copies by value cost every call, a remainder by a variable costs a few additions.
- Shifts for halving gain nothing. The compiler does it.
- Tune in order: class, worst-case input, `-O2`, I/O, copies, memory order, arithmetic. Measure each step.
