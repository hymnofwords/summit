---
id: LNG-20.06
title: "Vectorisation"
level: L5
hard: false
prereqs: [LNG-20.05]
cues: ["vectorisation", "auto-vectorise", "SIMD", "loop cannot be vectorised", "independent iterations"]
---

> [!story] Four pens on one ruler
> In old schools there was a device for teachers: a wooden holder with four or five pieces of chalk side by side. With one stroke, one drew a whole set of lines for music. But you could only draw lines that run **parallel**. If the second line had to begin where the first one ended, the device was of no use.
>
> Vector instructions are this holder. They do the same thing with 4, 8 or 16 numbers at once, on condition that no step waits for another one.

### The picture: strokes side by side

> [!picture] What can be drawn in parallel?
> One stroke, several lines: the steps must be equal and independent.
>
> | With the holder | In the processor |
> |---|---|
> | the number of chalks | numbers per register (lanes) |
> | one stroke | one instruction for all lanes |
> | line 2 begins at the end of line 1 | the step `i` needs the result of the step `i − 1` |
> | the last two lines, drawn by hand | the rest, if `n` is not a multiple of the lanes |
> | adding up the four totals at the end | the lanes are combined |

![A vectorised loop compares four pairs at a time.](img/vector.svg)

### The idea in plain words

You need not write special commands. The compiler looks at each innermost loop and asks: "Can I do four rounds at once without changing the result?" Your part is to write loops for which the answer is yes: arrays, a fixed number of rounds, no `break`, no connection from round to round.

A sum is a connection: `s` depends on the old `s`. But for whole numbers the order of the summands does not matter. So the compiler makes four partial sums and adds them at the end.

### A tiny example by hand

{{trace: LNG-20/vector.trace.md}}

Two steps, each with four comparisons.

> [!pause] Predict first
> How many steps for 60 pairs with four per step? And with eight?
>
> <details class="answer">
> <summary>Answer</summary>
>
> 15, and 7 with a rest of four pairs.
>
> </details>

In step 1 the third pair differs, 4 against 5. In step 2 it is the second pair, 9 against 8. Each step gives four answers at once, zeros and ones, and adds them to four separate counters. Only after the loop are the four counters added together. That is allowed because the order of whole-number additions does not matter.

### The precise version

{{code: LNG-20/vector.teach.cpp region=solve}}

`a[i] == b[i]` gives 0 or 1, and it is added. There is no `if` in the loop ([[LNG-20.02]]).

This loop is easy for the compiler, for three reasons. The number of rounds is fixed before it starts. No round needs the result of an earlier one, apart from the sum. And the elements lie side by side in memory. If one of these is missing, the compiler may keep the version that handles one element at a time.

### Why it works

**Splitting is allowed.** The sum of all comparisons = (sum over the lanes 0) + (lane 1) + (lane 2) + (lane 3) + rest. For whole numbers this is exact, since they can be added in any order (even with overflow in the `unsigned` world).

**Independent rounds.** Whether `a[5] == b[5]` holds has nothing to do with `a[4]`.

**In one breath.** Equal, independent work can be done side by side; at the end, it is brought together.

**Check on the tiny example.** `3 + 3 = 6` ✓.

### What it costs

For `a[i] += b[i]` with 100,000 elements, a thousand times (10^8 additions), with `O3`:

| type | bytes | time |
|---|:---:|:---:|
| `unsigned char` | 1 | 1.9 ms |
| `short` | 2 | 4.6 ms |
| `int` | 4 | 8.7 ms |
| `long long` | 8 | 22 ms |

Doubling the width doubles the time, since half as many fit into a register. So the choice of the type is worth a factor of 2 to 10 in such loops.

For comparison, a loop that **cannot** be done side by side, the prefix sum `a[i] += a[i − 1]` with `int`: 21 ms in place of 8.7.

### Example problem E1: equal places

> **Problem.** Print how many positions have `a[i] == b[i]`.
>
> Limits: `n ≤ 60` in the tests.
>
> Example: `[1,2]` against `[1,3]` gives `1`.

**From first reading to a plan.** A single loop with a reduction.

**Testing.** The result was compared with reading the second array one value at a time and using an `if`.

{{code: LNG-20/vector.contest.cpp region=snippet}}

### Which loops work?

| Loop | side by side? | reason |
|---|:---:|---|
| `c[i] = a[i] + b[i]` | yes | independent |
| `s += a[i]` (whole numbers) | yes | order does not matter |
| `m = max(m, a[i])` | yes | the same |
| `s += a[i]` (`float`, `double`) | no | rounding depends on the order |
| `a[i] = a[i − 1] + b[i]` | no | each step waits for the one before |
| `a[i] = a[i + 1] + b[i]` | yes | reads values that are still old |
| `if (a[i] == x) break;` | hardly | the number of rounds is unknown |
| `c[a[i]]++` | no | two lanes could mean the same place |
| `s += b[a[i]]` | partly | each lane must fetch separately |
| `if (a[i] > t) s += a[i]` | yes | becomes a mask |

**The knapsack** is a beautiful case. `can[s] |= can[s − x]` with falling `s` reads only values that have not been changed yet. So it works side by side: 21 ms with `-O2`, and 1.8 ms with all instructions allowed. With rising `s` (each item any number of times), a step reads what an earlier one has written, at a distance of `x`. Then it works only if `x` is at least the number of lanes.

### Floating-point numbers

`(a + b) + c` and `a + (b + c)` can differ in the last digits. The compiler must not change this order without permission. 100,000 times `0.1f`, added up a thousand times:

| | time | result |
|---|:---:|:---:|
| in order | 42 ms | 9998.557 |
| with `fast-math` | 10 ms | 10000.353 |

The exact value would be 10,000. Here the faster version is even closer to it, since the four partial sums stay smaller and lose less when rounding. But both are inexact, and with `float` one sees it already in the first digits after the point. So use `double`, and if you need the last digits, sum from small to large numbers or with a correction term.

If you want speed **and** control, write the partial sums yourself: four variables `s0 … s3`, steps of 4, and the sum at the end. Then the order is fixed by you, and the compiler may use the lanes.

### A decision in the lanes, by hand

"Add up all values above 5" for 3 8 1 9 7 2 6 4, with four lanes:

| step | loaded | comparison `> 5` | after the "and" | partial sums |
|:---:|---|---|---|---|
| 1 | 3 8 1 9 | 0 −1 0 −1 | 0 8 0 9 | 0 8 0 9 |
| 2 | 7 2 6 4 | −1 0 −1 0 | 7 0 6 0 | 7 8 6 9 |
| end | | | | `7 + 8 + 6 + 9 = 30` |

Check: `8 + 9 + 7 + 6 = 30` ✓. The comparison delivers a whole register full of masks, and the rest is the trick from [[LNG-20.02]]. So an `if` with a simple addition is no obstacle. An `if` that calls a function is.

### Helping with the shape

**Split loops.** If a loop does two things, and one of them cannot be done side by side, make two loops. The first gets fast, the second stays as it was.

**Take out decisions** that do not depend on `i`: `if (mode) for … else for …` in place of an `if` in each round.

**Turn dimensions round.** The prefix sums over the **rows** of a table wait for the neighbour on the left. Prefix sums over the **columns**, `t[i][j] += t[i − 1][j]`, run side by side: for a fixed `i`, all `j` are independent. The same holds for DPs of the kind `f[i][j] = min(f[i − 1][j], f[i − 1][j − 1]) + c[i][j]`: they depend only on the row before. A term `f[i][j − 1]` destroys this. Sometimes one can calculate along the diagonals in place of the rows.

**Local copies** of sizes and pointers: `const int* p = a.data(); const int n = a.size();`. Then the compiler sees that nothing changes ([[LNG-20.03]]).

**Whole blocks.** In sqrt decomposition ([[DS-11]]), "add `x` to the whole block" and "count the values below `t` in the block" are ideal loops. For this reason blocks should be larger than `√n` if the inside runs side by side: for `n = 10^5` rather 1000 than 316.

> [!pause] Quick check
> Can `for (i) b[i] = a[n − 1 − i];` be done side by side, if `a` and `b` are different arrays?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Yes: load a block, turn it round, store it. The rounds are independent.
>
> </details>

### Commands by hand

If the compiler does not see the way, one can write the instructions directly, with the header `<immintrin.h>`: `_mm256_loadu_si256` loads 8 `int`, `_mm256_add_epi32` adds them, `_mm256_cmpeq_epi32` compares and gives masks. GCC also offers something more readable: a type such as `typedef int v8 __attribute__((vector_size(32)));`. With it one calculates `a + b` as with normal numbers, and all 8 lanes are meant.

In contests this is an extreme measure. It takes long, is easily wrong, and first needs the note from [[LNG-20.04]]. Good uses are rare: counting in blocks, modular arithmetic for transforms ([[ALG-02]]), bit tables.

**An example of the arithmetic.** `x += y; if (x >= m) x −= m;` for whole vectors of numbers below `m`. With `unsigned` numbers there is a neat form: `x = min(x + y, x + y − m)`. If `x + y < m`, the subtraction wraps around to a huge number, and the minimum is the first one. Otherwise the second one is smaller. For 5 + 6 modulo 7: 11 and 4: 4 ✓. For 2 + 3: 5 and 4,294,967,294: 5 ✓. A minimum exists as an instruction for lanes, so no mask is needed. This holds as long as `2m` does not exceed the range.

### Did it work?

Ask the compiler: `-fopt-info-vec` lists every loop that has been done side by side, `-fopt-info-vec-missed` the reasons for the others. Or compare the time with `-fno-tree-vectorize`. A guess is not enough: one small change can make the difference in either direction.

### Where the picture breaks

> [!picture] Where the chalk holder differs
> The lines of the holder always have the same distance. The lanes hold independent numbers.
>
> | The picture suggests | What is true |
> |---|---|
> | four chalks are four times as fast | only if fetching the data can keep up |
> | each line may be different | all lanes get the **same** instruction; differences only by masks |
> | half a stroke is possible | the rest is done one by one |
> | one must take the holder oneself | the compiler does it for you if the loop has the right shape |

### Mistakes and misconceptions

> [!watch] A `break` to save time
> You search in 16 numbers and leave at the first find. The compiler must then test one number after another, because it does not know whether the next one is needed. A full loop that counts the finds works with 8 at once and needs 2 steps. For long arrays with an early find, `break` stays better.

> [!watch] `long long` by habit
> For values below 2·10^9, `int` is twice as fast in such loops. But watch the sum.

> [!watch] The sum in `int`
> 10^5 numbers up to 10^9 exceed it. The count in E1 is `long long` for safety.

> [!watch] Overlapping ranges
> `a[i + 1] = a[i]` for all `i` copies the first element everywhere if done one by one. With four at a time, something else would come out. So the compiler must not do it.

> [!watch] `vector<bool>`
> You mark the reached places in a `vector<bool>` and expect a fast loop. Its elements are single bits, eight in one byte, so the compiler cannot load them as separate lanes. Use `vector<char>`, with one byte for each mark. If you want to work with whole words of bits, use a `bitset`.

> [!watch] Several threads in mind
> "Four threads, a quarter of the time" is true on your clock. But most judges add up the time of all threads, and then nothing is gained. Some forbid threads completely. Lanes are something else: one thread that computes several numbers with one instruction. That time really is saved.

> [!watch] Trusting one compiler version
> What works side by side with GCC 15 at `-O2` may need `-O3` with GCC 9.

### Check yourself

**1. Compute by hand.** 1000 `short` in registers of 16 bytes: how many steps?

<details class="answer">
<summary>Answer</summary>

125 steps: a `short` has 2 bytes, so 8 fit in a register, and `1000 / 8 = 125`.

</details>

**2. Compute by hand.** Four lanes sum up 1 2 3 4 5 6 7 8. What are the partial sums?

<details class="answer">
<summary>Answer</summary>

Lane 0: 1 + 5 = 6; then 8, 10, 12. Together 36 ✓.

</details>

**3. Predict.** Is `for (i) a[i] = a[i − 4] + 1` possible with four lanes?

<details class="answer">
<summary>Answer</summary>

Yes: each block of four reads the block before, which is finished. With eight lanes it is not possible.

</details>

**4. True or false.** The compiler may change the order of additions for `int`.

<details class="answer">
<summary>Answer</summary>

True. Whole numbers give the same sum in any order. For `float` and `double` this is not so.

</details>

**5. Find the bug.** A program wants to count how often each value occurs and hopes for lanes: `for (i) ++cnt[a[i]];`.

<details class="answer">
<summary>Answer</summary>

Two equal values in one block would raise the same counter, and one of the two would be lost. So the compiler does it one by one.

</details>

**6. What changes if.** one wants the **place** of the maximum and not only its value?

<details class="answer">
<summary>Answer</summary>

Two passes: first the maximum (side by side), then the first place with this value. Usually faster than one loop with an `if`.

</details>

**7. Explain it back.** Why does the type of the numbers influence the speed so strongly?

<details class="answer">
<summary>Answer</summary>

The register has a fixed width. The smaller the numbers, the more of them fit, and each instruction works on all of them.

</details>

### Change one thing

The edit distance ([[DP-02]]) depends on the left neighbour in the same row. Predict how one could nevertheless do several cells at once.

Go along the anti-diagonals: all cells with the same `i + j` depend only on the two diagonals before. So they are independent of one another. Store the diagonals as rows. For short alphabets there is an even better way with whole words of 64 bits ([[STR-06]]).

### Quick recap

- Same instruction for 4 to 32 numbers, if the rounds are independent.
- Sums, maxima, counting: yes. Prefix sums, `break`, indirect writing: no.
- The smaller the type, the faster.
- Floating-point sums need permission or four partial sums of your own.
- Ask the compiler with `-fopt-info-vec`.
