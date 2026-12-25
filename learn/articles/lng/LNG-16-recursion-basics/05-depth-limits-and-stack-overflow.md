---
id: LNG-16.05
title: "Depth limits and stack overflow"
level: L1
hard: false
prereqs: [LNG-16.04, LNG-13.03]
cues: ["stack overflow", "recursion depth", "runtime error", "0xC00000FD", "segmentation fault", "infinite recursion", "frame size", "stack limit", "deep recursion", "tail call optimisation", "10^6 levels"]
---

### It works for 10,000 and dies for a million

A contestant writes a neat recursive function. It passes the samples. It passes the tests with `n = 1000`. The first big test, `n = 10^6`, gives **Runtime error**. No output, no message, no line number. The same program on the same machine, with a smaller input, ran perfectly.

This is a **stack overflow**. The program did nothing wrong in a logical sense. Its idea is right. It asked for more room on the call stack than the system gave it. In [[LNG-16.02]] you saw that every unfinished call holds a frame, and that the frames pile up. This section is about what happens when the pile gets too tall, how to see it coming, and how to avoid it.

> [!picture]
> **Everyday picture: a shelf of fixed length for the pile of notes.** The desk from the last section has a shelf for the notes of unfinished jobs. The shelf has a fixed length, set before the cooking starts. As long as the pile of notes fits on the shelf, all is well. When the next note does not fit, the cook has nowhere to put it. There is no warning light, and no possibility of fetching a longer shelf. The kitchen stops.
>
> | In the kitchen | In the program |
> |---|---|
> | The shelf | the stack, a fixed block of memory |
> | The length of the shelf | the stack size, about 1 to 8 MB by default |
> | One note | one frame |
> | The size of a note | the frame size, set by parameters and locals |
> | Number of notes | the depth of the recursion |
> | A note that does not fit | the call that overflows the stack |
> | The kitchen stops | the program is killed: Runtime error |

![At 60 bytes per frame, 10,000 levels fit in 2 MiB and 100,000 exceed it. Both red bars are truncated.](img/limit.svg)

### The idea in plain words

The memory a program uses is split into regions. One is the **stack**, a block of fixed size that the system reserves when the program starts. The frames of all active calls live there. The size depends on the system and the compiler. On this machine it is 2 MB. Many Linux systems default to 8 MB. Some judges set the stack to a larger value, in some cases as large as the memory limit, and others keep the default. Read the judge's rules, and do not assume.

When the calls have similar frames, start with this estimate.

> **Space for recursive calls ≈ largest number of active calls × bytes per frame.**

Leave room for `main`, library calls and other stack use. An estimate close to the limit is a reason to look for a loop.

The frame size is the difficult part. It depends on the number of parameters, the local variables, and what the compiler decides to do. A tiny function can have a frame of 32 to 100 bytes. A function with a local array has a frame as large as the array. You measured one in [[LNG-16.02]]: 96 bytes. This is why the same idea can survive `10^5` levels in one program and die at `10^4` in another.

### The precise version: seeing it happen

The program below recurses to the depth given in the input. Each call keeps a small local array alive, so the compiler cannot flatten the recursion into a loop:

{{code: LNG-16/depth.cpp}}

First with depth `10,000`:

{{code: LNG-16/depth-small.run.md}}

Then with depth `1,000,000`:

{{code: LNG-16/depth-big.run.md}}

The first run is fine. The second prints the line `depth 1000000`, and then the program is killed with the exit code `0xC00000FD`. That is the Windows code for **stack overflow**. On Linux the same program ends with the message "Segmentation fault". On a judge, either one is shown as a runtime error.

Here the stack reservation is `2 MiB`, or `2 × 1,048,576 = 2,097,152` bytes. With about 60 bytes per frame, dividing gives room for roughly `34,950` frames before allowing for other stack use. The largest depth that worked in the experiment was about `34,600`. That is a measurement for this build. It tells you why `10,000` calls fit and a million fail. It cannot promise that the same depth will work on the judge.

### The optimiser can hide the problem

Here is a surprise. This is the plain recursive sum from the first section, with a million levels:

{{code: LNG-16/plain-sum.cpp}}

Compiled with optimisation, as a judge normally does:

{{code: LNG-16/plain-sum-release.run.md}}

It works. The answer `500000500000` is right. The compiler noticed that `n + sumTo(n - 1)` can be rewritten as a loop with an accumulator, and removed the recursion. The program has no deep stack at all. Now the same code without optimisation:

{{code: LNG-16/plain-sum-plain.run.md}}

It crashes. This is a trap with two edges. A program may run well on the judge because the optimiser removed the stack, and crash on another machine, or in a different build, or after a small change that stops the optimiser from seeing the pattern. The program is the same, and the result differs.

> [!why]
> **Why you cannot count on the compiler.** A compiler may replace a call by a jump only when nothing remains to be done in the caller after the call. Then the old frame is no longer needed, and the new call can use it. This is called **tail call optimisation**. For `n + sumTo(n - 1)`, the addition is still waiting after the call, so strictly the frame must be kept. GCC finds a special rewrite for sums and products that makes it a loop anyway, but only for patterns it recognises, and only with optimisation turned on. The C++ standard does not require any of this. So an optimisation can fix a deep recursion by luck, and a slightly different function, such as one with a vector or a reference parameter, may not get it. The safe rule: **assume that every level of your recursion takes a frame**, and check the depth against the limit yourself.

### Infinite recursion

A recursive call that never reaches a stopping condition can exhaust the stack if each call keeps a frame. An optimiser can also turn a tail call into a loop, so a hang is possible too. Trace the argument through two calls and identify what moves it closer to the base case. A compiler can sometimes flag the problem before you run.

{{code: LNG-16/no-base.cpp}}

{{code: LNG-16/no-base.diag.md}}

With `-Wall`, the compiler says "infinite recursion detected" and points at the recursive call. Read the warnings of your own builds. This one is a gift.

### Example 1: a long path

The depth of the recursion often comes from the *shape of the input*, not its size. A tree with `n` nodes can be shallow (a star) or very deep (a path, where each node has one child). A recursive depth-first walk has depth equal to the height of the tree.

For a path of one million nodes, the recursive version below builds the tree and then walks it:

{{code: LNG-16/deep-tree-rec.cpp}}

{{code: LNG-16/deep-tree-rec.run.md}}

The program prints that it built the tree, and then it dies in the walk. The tree has a million nodes, and the walk needs a million levels.

The loop version, with its own stack as a `vector`, handles the same path with no problem:

{{code: LNG-16/deep-tree-loop.cpp}}

{{code: LNG-16/deep-tree-loop.run.md}}

Two programs with the same result and a different capacity. [[LNG-16.06]] shows how to write the second from the first.

Judges and test makers know this. Tests for tree and graph problems often include a path of the largest allowed size on purpose. A recursive solution that was correct on random trees fails on the path.

### Example 2: estimating before you submit

Before you submit a recursive solution, spend one minute on the estimate:

1. What is the **largest depth** the recursion can reach on a valid input? Is it `n`, `log n`, or the height of a tree?
2. About how many **bytes per frame**? Use `100` for a small function, and add the size of any local array.
3. Multiply and compare with the judge's stack limit if it is given. Otherwise try `2 MB` as a rough budget. If your answer is close, switch to a loop or an explicit stack.

| Largest depth | At 100 bytes per frame | Verdict with 2 MB |
|---:|---:|---|
| 1,000 | 0.1 MB | safe |
| 10,000 | 1 MB | fits, close to the limit for larger frames |
| 100,000 | 10 MB | too much for 2 MB, fine for a large stack |
| 1,000,000 | 100 MB | too much almost everywhere |

There is no universal safe depth. At 64 bytes per active call, `10,000` calls need about 625 KiB. At 1 KiB per call, the same depth needs about 9.8 MiB. Compare the worst path and frame size with the available stack, leaving room for other calls. If the depth can grow with a large input or the limit is unknown, use a loop or an explicit stack.

### Remedies, in order of preference

1. **Make the recursion shallower.** Halve the problem instead of cutting off one item. The fast power has depth `log e`. A recursion on ranges that splits in two has depth `log n`.
2. **Make the frames smaller.** Move big arrays out of the function. Pass vectors by reference. Use fewer local variables.
3. **Use a loop.** Turn the recursion into iteration, or keep your own stack in a `vector`. This has no depth limit except memory ([[LNG-16.06]]).
4. **Ask the system for more.** On Linux, `ulimit -s` raises the limit for a shell, which is useful for local testing. On a judge, you cannot change it from the program in a portable way. A program that starts a thread with a big stack works, but it depends on the platform. Do not rely on it unless the judge says so.

### What it costs

A deep recursion costs time per call, as always. The new cost is the **risk**: the program does not slow down as it approaches the limit, it stops. A recursion at 90 percent of the stack runs as fast as one at 10 percent, and then one more level kills it. That is why the margin matters.

### Where the picture breaks

A cook with a short shelf can see that it is nearly full. A program cannot. There is no function to ask how much stack is left, and no exception to catch. The crash is immediate and final.

Also, a kitchen has a clear shelf size. The size of the stack differs from one system to the next, and the frame size differs from one build to the next. A depth that passes on your machine is not proof that it passes on the judge.

### Common mistakes

> [!watch]
> **Trusting a run on small data.** Symptom: all tests pass locally and the judge gives Runtime error on a large one. Cause: the depth on your test data was small. Fix: run the largest and the deepest possible input yourself, for example a path graph with `n = 10^6`.

> [!watch]
> **A missing base case.** Symptom: the program crashes at once, even for `n = 1`. Cause: `sum(n)` calls `sum(n - 1)` and never stops: 1, 0, −1, −2 and so on, until the stack is full. Fix: begin with `if (n == 0) return 0;`. With `-Wall`, the compiler may warn: "infinite recursion detected".

> [!watch]
> **Big local arrays in a recursive function.** Symptom: a crash at a small depth, such as `100`. Cause: each frame contains the array. Fix: make it global, or pass a reference to a vector.

> [!watch]
> **Relying on the optimiser.** Symptom: the program passes on one build and fails on another. Cause: the compiler removed the recursion in one build only. Fix: estimate the depth as if every level takes a frame.

> [!watch]
> **Recursion along a chain input.** Symptom: random inputs pass, the path or the sorted input crashes. Cause: the depth follows the shape of the data. Fix: test the worst shape, and use a loop for large `n`.

> [!watch]
> **Confusing the stack and the heap.** Symptom: you enlarge a `vector` and the stack problem stays. Cause: a vector's elements live on the heap, but frames still live on the stack. Fix: the data can be large, but the *depth* must be small.

> [!watch]
> **Raising the limit only on your own computer.** Symptom: it runs at home and crashes on the judge. Cause: you set a larger stack with a linker switch or `ulimit`, but the judge compiles your source with its own settings. Fix: look up the stack size of the judge. If it is not known, write the deep part as a loop.

### Check yourself

1. **Q1:** A function uses 100 bytes per frame, and the stack is 2 MB. About how deep can it go?

<details class="answer">
<summary>Show answer</summary>

About `2,000,000 / 100 = 20,000` levels, a little less, since `main` and the library also use some.

</details>

2. **Q2:** Why is the result `500000500000` for the plain sum possible with optimisation but not without?

<details class="answer">
<summary>Show answer</summary>

With optimisation the compiler turned the recursion into a loop, so no deep stack was needed. Without it, every one of the million calls needs a frame, and the stack overflows.

</details>

3. **Q3:** A recursive depth-first search runs on a tree with `n = 2 · 10^5` nodes. When can it overflow the stack?

<details class="answer">
<summary>Show answer</summary>

When the tree is deep, for example a path. The depth is the height of the tree, up to `n`. For a balanced tree the depth is about `log n`, and there is no problem.

</details>

4. **Q4:** What is `0xC00000FD`?

<details class="answer">
<summary>Show answer</summary>

The Windows exit code for a stack overflow. Linux ends the program with "Segmentation fault", because it touched memory outside its stack.

</details>

5. **Q5:** Name two ways to fix a recursion that is too deep.

<details class="answer">
<summary>Show answer</summary>

Make it shallower (halve the problem), make the frames smaller (move big arrays out), or replace it with a loop or an explicit stack. Any two of these.

</details>

6. **Q6:** Which goes deeper for a million elements: merge sort, or a recursion that handles one element and calls itself for the rest?

<details class="answer">
<summary>Answer</summary>

The second one, with a million levels. Merge sort halves the range each time and needs only about 20 levels, although it makes more calls.

</details>

### Variants and extensions

- **Mutual recursion and depth.** Two functions that call each other can make the depth twice as large as you expect.
- **Compiler flags.** On some judges the program is compiled with a larger stack by a linker option. The rules page of the judge tells you.
- **Tail recursion by hand.** If the last action of the function is the recursive call, you can turn it into a loop by hand, as `gcd` shows. This never depends on the optimiser.
- **Sanitisers.** Tools like AddressSanitizer report a stack overflow with a stack trace. They are useful on your machine when a crash has no message.
- **Iterative deepening.** Some searches go deeper and deeper in rounds, with a limit on the depth. The limit is a design tool, not a failure.

### What to practise next

- **Drill 1:** run `depth.cpp` with several depths, and find the largest one that works on your machine. Divide the stack size by it, and compare with the frame size.
- **Drill 2:** write a recursive function with a local `int a[1000]`. Find out at which depth it crashes.
- **Drill 3:** for a problem where the input is a tree with `n ≤ 2 · 10^5` nodes, write down the depth in the worst case, and decide whether recursion is safe.

### Quick recap

- The stack has a fixed size, about 2 MB here. Each unfinished call uses a frame from it.
- The rule: depth times frame size must fit in the stack.
- Stack overflow may appear as a runtime error, `0xC00000FD` on Windows, or a segmentation fault.
- The optimiser can hide the problem. Do not count on it.
- Estimate the maximum number of simultaneously active calls and the space per call. Prefer an explicit stack when that total could approach the stack limit.
- Test the deepest input shape, such as a path.
