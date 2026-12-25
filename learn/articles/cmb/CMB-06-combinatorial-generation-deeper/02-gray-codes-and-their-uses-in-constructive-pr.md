---
id: CMB-06.02
title: "Gray codes and their uses in constructive problems"
level: L6
hard: false
prereqs: [CMB-06.01]
cues: ["Gray code", "reflected binary code", "one bit changes", "constructive Gray code", "Hamiltonian cycle hypercube", "subset iteration"]
---

> [!story] The dial that never stutters
> An old dial reports its position through a few contacts. When two contacts must change at once, they never do so at exactly the same instant, and for a moment the dial reports a position it is nowhere near.
>
> The engineer renumbers the positions so that moving one notch changes only one contact. Then there is no in-between moment to get wrong.

A **Gray code** lists all `2^n` bit strings so that neighbours differ in exactly one bit. The standard one is a single line: `g(i) = i ^ (i >> 1)`.

### The picture: eight words in a ring

> [!picture] One bit per step
> Write the list for two bits, then write it again backwards with a 1 in front.
>
> | On the dial | In the program |
> |---|---|
> | a notch | the index `i` |
> | the contact pattern | the word `g(i)` |
> | one contact moves | one bit flips |
> | mirror image of the dial | the reflected half |
> | going all the way round | the last word is next to the first |

![The words form a cycle.](img/gray.svg)

### The idea in plain words

Reflect and prefix. The list for `n` bits is the list for `n - 1` bits with 0 in front, followed by the same list reversed with 1 in front. Starting anywhere else is a matter of XOR-ing every word with a chosen value.

### A tiny example by hand

Three bits.

> [!pause] Before the table: predict
> What comes after `011`?

> [!pause] Predict first
> Which bit flips at step `i`?

<details class="answer">
<summary>Then check</summary>

The bit whose number is the count of zeros at the end of `i`. Step 4 = 100 flips bit 2. So bit 0 changes at every second step, bit 1 at every fourth.

</details>

{{trace: CMB-06/gray.trace.md}}

`010`: the lowest bit flips.

### The precise version

Word `i` is `i ^ (i >> 1)`. To invert, XOR together `g, g >> 1, g >> 2, ...`. XOR with a constant `s` keeps the one-bit property and makes `s` the first word.

{{code: CMB-06/gray.teach.cpp region=solve}}

Rules to remember:

1. **Word i is i XOR (i shifted right once).**
2. **The flipped bit is ctz(i).**
3. **XOR by a constant keeps the property.**
4. **The list is a cycle, not only a path.**

### Why it works

**In one breath.** Adding one to `i` flips a block of low bits, and the XOR with the shifted copy cancels all but one of those flips.

**In more detail.** Going from `i - 1` to `i` flips the bits `0..t`, where `t` is the number of trailing zeros of `i`. Call that mask `m = 2^(t+1) - 1`. Since shifting distributes over XOR, `g(i) ^ g(i-1) = m ^ (m >> 1) = 2^t`: exactly one bit. The words are distinct because the map can be undone: the top bit of `g` equals the top bit of `i`, and each lower bit of `i` is the XOR of the corresponding bit of `g` with the bit of `i` above it. The cycle closes because `g(2^n - 1) = 2^(n-1)`, one bit away from `g(0) = 0`.

**Check on the tiny example.** `g(2) = 2 ^ 1 = 3 = 011` and `g(3) = 3 ^ 1 = 2 = 010`. ✓

### What it costs

`O(1)` per word. Listing all of them is `O(2^n)`, and the inverse takes `O(n)` shifts.

### Example problem E1: a tour of all settings

> **Problem.** Print all `n`-bit numbers starting at `s`, neighbours differing in one bit, then the position of word `g` in the plain code.
>
> Limits: `n ≤ 8` for the list, `g < 4096`.
>
> Example: `n = 1, s = 1` gives `1 0`.

**Plan.** XOR the standard code with `s`; invert by repeated XOR.

**Testing.** Compared with the reflect-and-prefix construction.

**Contest version.**

{{code: CMB-06/gray.contest.cpp region=snippet}}

### Gray codes as a way of walking subsets

Read a word as a set: bit `j` says whether item `j` is present. Then the Gray code visits every subset, and each step adds or removes exactly one item. Any quantity that can be updated when one item enters or leaves can be maintained over all `2^n` subsets in constant time per subset:

- the sum or XOR of chosen weights;
- the number of edges inside the chosen set of vertices, using a neighbour mask and a population count;
- row sums when computing a permanent by Ryser's formula, which is the classic use and brings the cost from `O(2^n · n^2)` down to `O(2^n · n)`.

The item to toggle at step `i` is `ctz(i)`, and whether it is being added or removed is read from the current mask. In meet-in-the-middle, though, a sorted order of sums is often what is needed, and then the merge method beats Gray order. Choose by what the next stage consumes.

### The hypercube view

The `n`-bit words are the corners of an `n`-dimensional cube, with edges between words differing in one bit. A Gray code is a tour that visits every corner once and returns: a Hamiltonian cycle. Many constructive problems are this statement in disguise. A robot must pass through all settings changing one switch at a time; a set of numbers must be arranged in a ring so neighbours differ in one bit; a grid of size `2^a` by `2^b` must be filled with distinct numbers so adjacent cells differ in one bit. For the grid, put `g(row) << b | g(column)` in each cell: a horizontal step changes only the column part, a vertical step only the row part, and both parts are Gray codes.

The cube is **bipartite**: words with an even number of ones on one side, odd on the other. That gives quick impossibility arguments. A path from `u` to `v` visiting every corner must have `2^n - 1` steps, an odd number, so `u` and `v` must have different parity of ones. When a problem asks for a Gray path between two given words, check that first. If the parities differ, the path exists and can be built recursively: pick a bit where `u` and `v` differ, walk all of the half containing `u` ending next to a suitable crossing word, cross, and walk the other half to `v`.

### More than two symbols

For words over `k` letters there is a simple formula too. If the digits of `i` in base `k` are `x_0, x_1, ...`, let digit `j` of the output be `(x_j - x_{j+1}) mod k`. Each step then increases exactly one digit by one, modulo `k`. When adding one carries through several digits, the differences between the carried digits cancel and only one output digit changes. This is what a problem about combination locks usually wants.

### Balanced and other codes

The reflected code flips bit 0 half of the time and the top bit only twice. Some hardware and some problems want the flips spread evenly; **balanced** Gray codes exist, but there is no formula as neat, and they are found by search. Similarly, a code in which consecutive words differ in exactly two bits can visit only one parity class, and is obtained by taking every second word of the standard code.

### Recognising the pattern

Three signals point to this section: "every configuration exactly once", "consecutive configurations differ minimally", and a size that is a power of two. When all three appear, write down the code for three bits and compare it with the sample before looking for anything more elaborate. The sample is very often just the reflected code, possibly XOR-ed with the starting value.

### Worked example: the puzzle with the rings

An old puzzle has rings on a bar. The first ring may be taken off or put on at any time. Any other ring can be moved only if the ring just before it is on and all the ones before that are off. How many moves does it take to get all rings off?

Write 1 for "on". The two permitted moves are exactly the two rules by which the Gray code goes from word to word: flip bit 0, or flip the bit to the left of the lowest 1. So the puzzle is a walk along the Gray code, and there is only one way forward. The number of moves is the position of `11…1` in the code.

For three rings: `111` stands at position 5, so five moves. For 4, 5, 6 and 7 rings it takes 10, 21, 42 and 85 moves. Each time the number roughly doubles.

### Where the picture breaks

> [!picture] Where the dial differs
> The program has no contacts to bounce.
>
> | The picture says | What to remember |
> |---|---|
> | a dial moves one notch at a time | the formula can jump to any index directly |
> | positions are physical | words may be sets, settings or coordinates |
> | the first notch is fixed | XOR moves the start anywhere |
> | all patterns are used | a length that is not a power of two needs another construction |

### Mistakes and misconceptions

> [!watch] Shifting to the left
> `i ^ (i << 1)` for `i = 2` is `2 ^ 4 = 6`, which needs three bits although two were planned. The words leave the range, and an array of size `2^n` overflows. The formula shifts to the **right**: `i ^ (i >> 1)`.

> [!watch] Comparing without brackets
> `a ^ b == 4` is read as `a ^ (b == 4)`, because `==` binds more tightly than `^`. The test "do they differ in bit 2?" then gives almost random answers. Write `(a ^ b) == 4`. The shift in `i ^ i >> 1` is safe, but brackets help the reader.

> [!watch] Undoing the code with one XOR
> `g(5) = 7`. If you apply the formula again, `7 ^ 3 = 4`, not 5. Each bit of the number depends on **all** higher bits of the code. Go on shifting: `x = g; while (g >>= 1) x ^= g;`

> [!watch] Expecting rising values
> The codes for 0 to 7 are `0 1 3 2 6 7 5 4`. Binary search or "the next word is larger" does not work on them. If you need the place of a word, compute the inverse.

> [!watch] Forgetting the step back to the start
> Three bits end with `100`, and one flip leads to `000`. If the task asks for a ring, this last step belongs to it and must be tested too. If it asks for a path, there are only `2^n - 1` steps.

> [!watch] Overlooking the parity of the ends
> Every flip changes the number of ones by 1. A path through all 8 words has 7 steps, an odd number. So it can lead from `000` to `001`, but never to `011`. If both ends have the same parity, print "impossible".

> [!watch] Shifting beyond the size of the type
> `1 << 40` is not defined for a 32-bit number, and often gives 256. The words of a 40-bit code then repeat. Write `1LL << 40`, and store the words in 64 bits.

### Check yourself

**1. Predict.** `g(5)`.

<details class="answer">
<summary>Compute</summary>

`5 ^ 2 = 7`.

</details>

**2. True or false.** The code is a cycle.

<details class="answer">
<summary>Ends</summary>

True. The last word, `10…0`, differs from `00…0` in one bit.

</details>

**3. Find the bug.** `int i = g ^ (g >> 1);` as the inverse.

<details class="answer">
<summary>One step</summary>

This is the forward formula again. For the inverse you must XOR **all** right shifts of `g`.

</details>

**4. What changes if....** the ring must start at 5?

<details class="answer">
<summary>Constant</summary>

XOR every word with 5. The first word 0 becomes 5, and neighbours still differ in one bit.

</details>

**5. Compute by hand.** Which bit flips at step 12?

<details class="answer">
<summary>Trailing zeros</summary>

Bit 2: `12 = 1100` ends in two zeros.

</details>

**6. Explain it back.** Why does XOR by s keep the property?

<details class="answer">
<summary>Cancel</summary>

For neighbours `x` and `y`: `(x ^ s) ^ (y ^ s) = x ^ y`. The constant cancels.

</details>

**7. Cost.** Maintaining a sum over all subsets of 20 items?

<details class="answer">
<summary>One update each</summary>

About a million additions: `2^20` subsets, and one item joins or leaves in each step.

</details>

### A second worked example: subset sums in Gray order

Items weigh 5, 3 and 8. Walk the three-bit code and keep one running total. The words are `000, 001, 011, 010, 110, 111, 101, 100`, and the bit that flips is 0, 1, 0, 2, 0, 1, 0. The totals are therefore 0, 5, 8, 3, 11, 16, 13, 8. Each total came from the previous one by one addition or one subtraction, and all eight subsets appeared once.

The sign of the change is read from the new word: if the flipped bit is now set, add the weight, otherwise subtract it. With floating-point weights, long chains of additions and subtractions drift, so recompute from scratch every few thousand steps, or prefer a table that builds each subset from a smaller one.

### Checking a constructive answer

When a task asks for an arrangement with the one-bit property, write the checker first. It tests that all values are distinct and in range, and that the XOR of each neighbouring pair is a power of two, which is the test `x & (x - 1) == 0` together with `x != 0`. Include the pair formed by the last and first values if the statement says the arrangement is circular.

### Change one thing

Ask that neighbours differ in exactly two bits and all words appear. Predict. Impossible: two flips never change the parity of the number of ones.

### Variants and extensions

- **Digits 0 to k − 1.** Run through the last digit up, then down, then up. Neighbouring codes then differ in one digit by one.
- **Grids.** Use one code for the rows and one for the columns. Neighbouring cells differ in one bit. This is how Karnaugh maps are labelled.
- **Paths with given ends.** Each step flips one bit, so the parity changes each time. A path through all `2ⁿ` words exists only if the two ends differ in an odd number of bits.
- **The permanent.** Ryser's formula sums over all column sets. In Gray order each step changes only one column, so it costs `n` instead of `n²`.

### What to practise next

- Write the four-bit code by reflecting.
- Maintain a subset sum along it.
- Continue with partitions.

### Quick recap

- i XOR i shifted.
- One bit per step.
- A cycle on the cube.
- XOR to choose the start.
