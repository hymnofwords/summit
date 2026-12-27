---
id: QT-S08.FRAME
title: "C++ that is fast"
version: 1
---

Two programs add up the same four million prices. One needs 0.45 nanoseconds per price, the other 2.2. Same compiler, same formula, same result. The difference lies in where the prices are in memory.

In S05 you learned to find the slow step and to prove that a change leaves the result untouched. Here you learn *why* a step is slow in C++, and what you can do about it.

All times in this topic come from the program `lab/fast.cpp`, measured on one ordinary desktop computer in December 2026. Yours will differ. The *ratios* will be similar, and the reasons are the same.

### The five steps

1. **Memory and caches.** Calculating is almost free. Fetching is not.
2. **Moves and allocation.** Not copying, and not asking for memory.
3. **Templates and virtual calls.** What the compiler can decide in advance.
4. **Branches, and what the compiler may do.** Guessing, and rearranging.
5. **Measuring without fooling yourself.** The compiler deletes your test, the clock is too coarse, and the average lies.

### Can you skip this?

> [!pause] Try it
> You run through a list of 4 million elements in random order, following links. You need about 27 ns per step. In a table of 2,000 links the same loop needs 1 ns. Why?

<details class="answer">
<summary>Answer</summary>

The small table fits into the first cache next to the processor. The large one lies in main memory, and a random jump cannot be fetched in advance. If you also know what an "acquire load" is, continue with S09.

</details>
