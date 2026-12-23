---
id: LNG-20.04
title: "#pragma targets"
level: L5
hard: false
prereqs: [LNG-20.03]
cues: ["#pragma GCC target", "pragma optimize", "avx2", "unroll loops", "function target attribute"]
---

> [!story] The big stamp
> A clerk has to stamp eight forms. He owns a small stamp for one form and a big one for eight at a time. He uses the small one, because his instructions say: "Use only tools that are available in **every** office." The big one lies in the drawer. Somebody has to tell him that he may use it here.
>
> Modern processors have such big stamps: registers that hold 4, 8 or 16 numbers. By default, a compiler avoids the newer ones, since the program is to run everywhere. With a small note, you allow it to use them.

### The picture: permission for the big tools

> [!picture] What may be used?
> The compiler knows all tools. But it must know which ones exist on the target computer.
>
> | In the office | In the program |
> |---|---|
> | "every office has this" | the basic set of all 64-bit processors, registers of 16 bytes (SSE2) |
> | the big stamp in the drawer | AVX2: 32 bytes, that is 8 `int` |
> | the note "you may use it here" | `target("avx2")` |
> | the note for all forms of the day | `#pragma GCC target("avx2")` at the top |
> | an office without the stamp | an old processor: the program breaks off |

![A wide register holds eight numbers and adds them in one instruction.](img/pragma.svg)

### The idea in plain words

There are two different notes.

- **`target`**: *which* instructions may be used. Without it, the compiler plays safe.
- **`optimize`**: *how much* effort the compiler should make, for example more unrolling. So the switches of the judge are partly overruled.

Both can stand before a single function (as an attribute) or at the top of the file (as a pragma).

### A tiny example by hand

{{trace: LNG-20/pragma.trace.md}}

Two steps in place of eight. In the second step, the partial sum of the first is carried along.

> [!pause] Predict first
> How many `int` fit into a register of 32 bytes? And how many `long long`?
>
> <details class="answer">
> <summary>Answer</summary>
>
> 8 and 4.
>
> </details>

### The precise version

{{code: LNG-20/pragma.teach.cpp region=solve}}

For the whole file, these lines stand **before** all `#include`:

- `#pragma GCC optimize("O3")`
- `#pragma GCC target("avx2,bmi,bmi2,popcnt,lzcnt")`

What the names stand for:

| Name | Brings |
|---|---|
| `popcnt` | counting ones |
| `lzcnt`, `bmi` | zeros at the front and back, removing the lowest one |
| `bmi2` | collecting and distributing single digits |
| `avx2` | registers of 32 bytes for whole numbers |
| `fma` | `a·b + c` for floating-point numbers in one step |
| `avx512f` | 64 bytes; missing on many computers |

### Why it works

The meaning of the program does not change. The compiler only gets a larger choice of instructions. Where a loop consists of equal, independent steps, it puts several into one ([[LNG-20.06]]).

**Why is the product widened first?** `static_cast<long long>(a[i]) * b[i]` calculates with 64 digits. The product of two numbers up to 10^9 has up to 60. So at most 4 products fit side by side into 32 bytes, although 8 `int` would.

**In one breath.** The note changes the tools, not the task.

**Check on the tiny example.** 8 pairs, 4 per step: 2 steps ✓.

### What it costs

And now a surprise. The scalar product of two vectors with 100,000 `int`, calculated a thousand times:

| | time |
|---|:---:|
| `-O2`, without a note | 21 ms |
| with `target("avx2")` and `O3` | 22 ms |

No gain! GCC 15 already works on two pairs at a time with `-O2` and the basic set. The wide registers bring nothing here, probably because other parts of the way are the bottleneck. In other tasks from this topic it was different:

| Task | `-O2` | `-O3 -march=native` |
|---|:---:|:---:|
| product of 800 × 800 matrices | 144 ms | 83 ms |
| counting ones, 10^7 numbers | 11 ms | 4.4 ms |
| knapsack with a bitset | 1.9 ms | 0.65 ms |
| knapsack with a `char` array | 21 ms | 1.8 ms |
| following a random circle in memory | 599 ms | 606 ms |

So the factor lies between 1 and 12. The last line shows the limit: no note helps against slow memory.

### Example problem E1: scalar product

> **Problem.** Print the sum of `a[i] * b[i]`.
>
> Limits: `n ≤ 70` in the tests, values up to `10^9` in absolute value.
>
> Example: `a = [2]`, `b = [3]` gives `6`.

**From first reading to a plan.** Widen to 64 bits before multiplying, and annotate the function.

**Testing.** The result was compared with `std::inner_product` using 64-bit inputs.

{{code: LNG-20/pragma.contest.cpp region=snippet}}

### How to read such a table

Four thoughts help you to predict the factor before you measure it.

1. **How many fit side by side?** The register has 16 or 32 bytes. For `char` that is 16 or 32 numbers, for `long long` only 2 or 4. This is the upper limit of the gain.
2. **Is the result smaller than the inputs?** A sum of products must be widened, and that costs places. A comparison or an "or" need not be widened.
3. **Where do the data come from?** From the first cache: the full gain. From the main memory: hardly any. The vectors of the scalar product take 800 kilobytes together, more than the first cache has.
4. **What has the compiler done already?** Older versions of GCC did not work side by side with `-O2` at all, only with `-O3`. There, the line `optimize("O3")` can bring much more than here. Judges often have older versions than you.

For the knapsack with a `char` array all four are favourable: 32 per register, no widening, 100 kilobytes, and the plain `-O2` version had been done one by one. That is the factor of 12.

### When should you use it?

Go through these questions:

1. **Is the algorithm right?** `n²` with `n = 10^6` will not be saved by any note. A factor of 4 helps with `n² = 10^10` only if the inner loop is extremely simple.
2. **Is the inner loop simple?** Arrays, additions, comparisons, no jumps, no dependency. Then the wide registers help.
3. **Does the judge have the instructions?** Codeforces and AtCoder do. For unknown judges: test, or leave it out.
4. **Did you measure it** with your compiler, with and without?

**Typical successes:** bitsets with 10^5 bits, `n²/2` simple comparisons with `n = 10^5`, blocks in sqrt decomposition, knapsack without a bitset, counting ones.

**Typical failures:** maps, trees, recursion, DP with random access, input and output.

> [!pause] Quick check
> A solution with a segment tree needs 3 seconds, the limit is 2. Does `avx2` help?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Hardly. A segment tree jumps through memory and decides at each node. Better: an iterative tree, smaller nodes, fast input.
>
> </details>

### A plan for the last minutes of a contest

Your solution needs 1.3 seconds, the limit is 1 second. In which order do you try things?

1. Fast input and `'\n'` in place of `endl` ([[LNG-20.05]]): often worth more than everything else.
2. `long long` to `int` where the values allow it, and arrays in place of maps.
3. The order of the loops, and the last index inside ([[LNG-20.01]]).
4. The two pragmas at the top of the file.
5. Only then small tricks in the innermost loop.

Change one thing at a time and measure after each. If the solution needs 5 seconds, skip all this: look for a better algorithm.

### Asking the processor first

A program for unknown computers can ask at run time: `__builtin_cpu_supports("avx2")`. Then it chooses between two versions of the function. GCC can also produce both by itself: `__attribute__((target_clones("avx2", "default")))`. For each call, the best suitable version is used. In contests this is seldom necessary, but it is the clean way for programs that go to other people.

### The dangerous ones

**`Ofast` and `fast-math`** allow the compiler to change the order of floating-point calculations, and to assume that there are no infinite or undefined values. A comparison like `x != x` as a test for "undefined" is then always false. In geometry with tight tolerances, that can turn a right answer into a wrong one. For whole numbers, nothing changes. So it is no help there either.

**`unroll-loops`** sometimes makes programs slower, because the code grows.

**A pragma after the `#include`** does not apply to the functions of the library before it. Some versions of GCC, on the other hand, report errors if `target` stands before certain headers. If a pragma causes compile errors, use the attribute at a single function.

**Notes for one function do not travel.** A function with `target("avx2")` cannot be inserted into one without it. If it is called a million times for tiny pieces, the calls eat up the gain. So put the note at the function that contains the **loop**.

### Bit instructions without a note

Some useful things exist for every target, with the header `<bit>` ([[BITS-02]]): `std::popcount`, `std::countl_zero`, `std::countr_zero`, `std::bit_width`, `std::rotl`. The compiler takes the best way that is allowed. With a note it becomes one instruction, without it a few. So write these functions in any case, and add the note only when the measurement speaks for it.

### Where the picture breaks

> [!picture] Where the office differs
> A clerk without the big stamp would use the small one. A processor cannot.
>
> | The picture suggests | What is true |
> |---|---|
> | if the stamp is missing, he manages somehow | the program ends with "illegal instruction" |
> | the big stamp is eight times as fast | only if the forms arrive fast enough; memory is often the limit |
> | the note is an order | it is a permission; the compiler may ignore it |
> | it works for all forms | only for equal, independent steps lying side by side |

### Mistakes and misconceptions

> [!watch] Notes in place of a better algorithm
> For `n = 200,000`, an `n²` solution needs `4·10^10` steps. With 8 numbers at once, `5·10^9` remain, and that is still far too slow. Pragmas divide by a constant, they do not change the growth. Compute first whether a factor of 8 would be enough at all.

> [!watch] The product in `int`
> `a[i] * b[i]` overflows from about 46,341 × 46,341 on. The conversion must stand **before** the multiplication.

> [!watch] `target("avx512f")` on a judge without it
> At home everything works. On the judge, the program stops in the first test with a runtime error, "illegal instruction". The compiler accepted the note, but the processor does not know the command. Test in the custom run of the judge, and take `avx2` if you are not sure.

> [!watch] Handing on a program built with `-march=native`
> The compiler then uses every instruction that **your** processor knows. On an older computer the program stops with "illegal instruction" at the first of them. For your own tests that is fine. For others, name a target that they surely have.

> [!watch] `Ofast` in a geometry problem
> This switch allows the compiler to change the order of additions and to assume that "not a number" never occurs. A test such as `x != x` is then removed, and comparisons near 0 may turn out differently. Stay with `O2` or `O3`.

> [!watch] Adding a pragma without measuring
> In our example the times were 21 and 22 ms: no difference. You then carry a line that may fail on another judge and gains nothing. Measure with and without, several times, and keep it only if the gain is clear.

> [!watch] Copying a list of twenty pragmas
> Some lines contradict each other, such as `O2` and `O3`, and others no longer exist and are skipped without a message. If something goes wrong, you do not know which line it was. Two lines are enough: one for the optimisation, one for the target. Add only what you have measured.

### Check yourself

**1. Compute by hand.** How many steps with 8 numbers each does a loop over 70 elements need? What is left?

<details class="answer">
<summary>Answer</summary>

8 steps for 64 elements; 6 remain and are done one by one.

</details>

**2. Compute by hand.** How many bits has the product of two numbers up to 10^9, about?

<details class="answer">
<summary>Answer</summary>

At most 60. Each number is below `2^30`, and the numbers of bits add up in a product.

</details>

**3. Predict.** What does the program do on a processor without AVX2?

<details class="answer">
<summary>Answer</summary>

It breaks off as soon as the first such instruction comes. Before that it runs normally.

</details>

**4. True or false.** A pragma can change the result of a program with whole numbers.

<details class="answer">
<summary>Answer</summary>

False, if the program has no undefined behaviour. If it has, everything is possible, with or without a pragma.

</details>

**5. Find the bug.** The line `#pragma GCC target("avx2")` stands within `main`.

<details class="answer">
<summary>Answer</summary>

It applies to functions that are defined after it. In `main` it has no effect or gives an error.

</details>

**6. What changes if.** the numbers are only 16 bits wide?

<details class="answer">
<summary>Answer</summary>

Twice as many fit side by side: 16 per register. Smaller types give more speed in such loops.

</details>

**7. Explain it back.** Why does the compiler not use the wide registers by itself?

<details class="answer">
<summary>Answer</summary>

It produces a program that must run on every processor of the family. An unknown instruction would end the program. So it needs your permission.

</details>

### Change one thing

You have a loop that adds up 10^5 `unsigned char`. Predict why the sum should be taken in blocks.

32 of them fit into one register, but the sum would overflow after a few steps. So the compiler widens to 32 digits, and only 8 are left side by side. If you add up blocks of a limited length in 16 digits first, it goes faster. Special instructions exist for just this, and good compilers know them.

### Quick recap

- `target`: which instructions; `optimize`: how much effort.
- They help simple loops over arrays, never slow memory.
- Factor 1 to 12: measure it.
- A missing instruction ends the program.
- `fast-math` only when you know that order and special values do not matter.
