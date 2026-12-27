# Going further · How far away is the memory?

*Optional. This sheet goes deeper than the five lessons and does not count towards completing the topic.*

### S08.01.b · A staircase

A processor calculates several times per nanosecond. But first the number has to be there. Between it and the main memory lie several stores, the **caches**: small and near, larger and further away. You can make them visible. Walk through a memory area in random order, where each step tells you only where the next one is:

{{code: lab/further.cpp region=chase}}

The result on an Intel i5-14500, one step in nanoseconds:

```output
random steps through memory, ns per step
      16 KB     1.3
      64 KB     3.4
     256 KB     3.6
    1024 KB     4.6
    4096 KB    15.4
   16384 KB    92.0
   65536 KB    95.6
  262144 KB   100.9
```

![Time per step against the size of the area, both on stretched scales.](figures/staircase.svg)

You see steps. Up to about 1 MB a few nanoseconds, then a rise, and from 16 MB on around 90 to 100. **The same instruction, the same number of steps, but 75 times as slow**, just because the data lies elsewhere.

> [!why] Why random, and why as a chain?
> When you read in order, the processor guesses what comes next and fetches it in advance. In a random chain it can neither guess nor start the next step early, because the address is only known when the previous one has arrived. This measures the *waiting time*. A simple sum over an array measures the *throughput*, which is far better.

On this processor each fast core has its own second-level cache of just over 1 MB, and all share 24 MB. Nevertheless at 16 MB the time is already almost at the level of the main memory: the pages of a large area also have to be looked up, and other programs use the shared cache as well. Measure on *your* machine, do not calculate from the data sheet.

### S08.01.c · The same work in blocks

Turn a table: rows become columns. 2,048 × 2,048 numbers, 32 MB. The simple double loop reads row by row, but *writes* into a different row each time, 16 KB further on. Each write needs a new cache line, of which it uses only one number. By the time you return to this line, it has been displaced.

{{code: lab/further.cpp region=blocks}}

```output
turn a table of 2,048 x 2,048 numbers (32 MB), ns per number
  row by row        12.37
  blocks of   8      1.56
  blocks of  32      2.99
  blocks of 128      4.19
```

Blocks of 8 × 8 numbers: exactly one cache line wide (8 × 8 bytes = 64). Now all 8 numbers of a fetched line are used before it is displaced. **Eight times faster**, with the same number of copies, just in a different order.

This table has an especially unfavourable width, a power of two: the rows then compete for the same places in the cache. With other sizes the advantage is smaller.

### S08.05.b · Asking the processor

A clock tells you *that* something is slow. To learn *why*, on Linux you ask the counters of the processor. The command is `perf stat`:

```bash
perf stat -r 10 -d ./further
```

- `-r 10` repeats ten times and shows the average and the spread.
- `-d` adds details on the cache.
- `--topdown` divides the lost cycles into groups: waiting for data, wrong guesses, waiting for instructions.

How to read it:

| Number | Question |
|---|---|
| instructions per cycle | Is the processor working (2 to 4) or waiting (below 1)? |
| cache misses per 1,000 instructions | Is it waiting for memory? |
| branch misses in % | Does it guess wrongly? |
| the percentage in brackets at the end | For what share of the time was this counter running? |

The last row is often overlooked. The processor has only a few counters. If you ask for more, they take turns, and `perf` extrapolates. At "(25%)" you are looking at an estimate from a quarter of the time. Then ask for fewer at once.

> [!watch] Not measured here
> The timings above come from a Windows computer, where `perf` does not exist. This is why no counter values are shown here. The two programs run anywhere with `g++`. If you have a Linux machine, let `perf` confirm the explanation.

### Exercises

**1.** One step takes 1.3 ns in the small area and 100 ns in the large one. Your matching step follows 6 pointers per message. What does it cost at best and at worst?

<details class="answer">
<summary>Solution</summary>

6 × 1.3 = **8 ns** and 6 × 100 = **600 ns**. The *number of instructions* is the same. This is why the fast book in S10 uses arrays with indices: neighbours lie next to each other.

</details>

**2.** How many cache lines does the simple loop touch when writing one input row of 2,048 numbers, and how many bytes of them does it use?

<details class="answer">
<summary>Solution</summary>

2,048 lines of 64 bytes each = **128 KB** fetched for 16 KB of data. More than the first-level cache holds.

</details>

**3.** A colleague speeds up a function by 40%, "proved" with one run each. What do you demand?

<details class="answer">
<summary>Solution</summary>

Several runs with the spread, alternating between old and new; the same input; results compared; and the *reason*, for example fewer cache misses. A change without an explanation could be due to where the program happens to lie in memory.

</details>

**4.** `perf stat` prints 1.2 billion instructions, 2.0 billion cycles and 30 million cache misses. (An invented example.) What do you suspect?

<details class="answer">
<summary>Solution</summary>

0.6 instructions per cycle and **25** misses per 1,000 instructions: it waits for memory. If a miss costs about 60 cycles, that is 1.8 billion of the 2.0 billion cycles. First change the arrangement of the data, not the arithmetic.

</details>
