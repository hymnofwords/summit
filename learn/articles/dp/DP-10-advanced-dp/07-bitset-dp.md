---
id: DP-10.07
title: "Bitset DP"
level: L7
hard: false
prereqs: [DP-10.06]
cues: ["bitset DP", "subset sum speed up", "word parallelism", "shift and or", "reachability with bits"]
---

> [!story] Sixty-four switches with one hand
> A long row of switches represents the numbers from 0 to 100,000. "On" means: this total can be reached. When a new weight of 5 kg arrives, every reachable total also gives one that is 5 larger. You would have to walk along the entire row. But if the switches are fixed on boards of 64, you can shift a **whole board** at once.
>
> This does not make the algorithm cleverer. It makes it up to 64 times cheaper. And often that is the difference between "too slow" and "accepted".

### The picture: slide a copy and lay it on top

> [!picture] Two transparent strips
> Copy the row of switches onto a transparent strip, slide it by the weight, and lay it on the original.
>
> | With switches | In the program |
> |---|---|
> | the row | `bitset<100001> can` |
> | switch `s` is on | `can[s] = 1` |
> | the copy, moved by `x` | `can << x` |
> | laying one on the other | `|=` |
> | counting all that are on | `count()` |

![Same DP, 64 times fewer operations.](img/bitset.svg)

### The idea in plain words

If a DP table contains only yes or no, and each new row arises from the old one by a **shift** and an OR (or AND, XOR), then 64 entries fit into one machine word and are treated by a single instruction.

### A tiny example by hand

The weights 2 and 3:

{{trace: DP-10/bitset.trace.md}}

As a row of bits, position 0 on the left: `100000`, then `101000`, then `101101`.

> [!pause] Predict first
> Which totals does a third weight of 2 add?
>
> <details class="answer">
> <summary>Answer</summary>
>
> From 0, 2, 3, 5 come 2, 4, 5, 7. New are 4 and 7.
>
> </details>

### The precise version

`can[s]` = there is a subset of the weights so far with the total `s`. For a weight `x`:

`new can[s] = can[s] or can[s − x]`, for all `s` at once: `can |= can << x`.

{{code: DP-10/bitset.teach.cpp region=solve}}

### Why it works

**The transition is the same** as in the usual subset DP ([[DP-02.02]]): either `x` is not used or it is.

**No weight is used twice.** `can << x` is calculated completely before the OR begins. It contains only old values. In the version with an array, one must go backwards for that. Here it happens by itself.

**In one breath.** All positions make the same step at the same time, and a shift does exactly that.

**Check on the tiny example.** 4 totals out of 2 weights: 0, 2, 3, 5 ✓.

### What it costs

`O(n·S/64)` for `n` weights and totals up to `S`. In a local run with 1000 weights and `S = 100,000`, the bitset took 0.002 seconds and the plain array 0.022 seconds. Why only a factor of 11? The compiler had already packed the simple loop over bytes with vector instructions. With a more complicated loop, the gain is larger. The memory falls by a factor of 8 against bytes.

### Example problem E1: reachable totals

> **Problem.** Given are weights and a target. Print how many totals can be reached, as a negative number if the target cannot be reached.
>
> Limits in the local tests: `n ≤ 10`, totals up to 100,000.
>
> Example: if no weight fits, only 0 is reachable.

**From first reading to a plan.** Multiply `n·S`. Up to 10^8 the normal DP will do. From 10^9 to 10^10, the factor of 64 decides.

**Testing.** A Boolean array.

{{code: DP-10/bitset.contest.cpp region=snippet}}

### Fewer weights: the square root trick

If the weights add up to `S`, there are at most about `√(2S)` **different** ones: for `S = 100,000` at most 446, since `1 + 2 + … + 446 = 99,681`. So equal weights should be combined.

If `x` occurs `c` times: as long as `c ≥ 3`, replace two pieces of `x` by one of `2x`. Precisely: keep 1 piece if `c` is odd, 2 if it is even, and pass the rest in pairs to `2x`. Go from small to large. Afterwards each weight occurs at most twice, and all totals stay reachable. Then `O(S·√S/64)` steps are enough: for `S = 10^6` that is about `4·10^7`.

**Example.** 1 occurs 7 times. Keep one, pass 3 pairs on: 2 occurs 3 times. Keep one, pass one pair on: 4 occurs once. The weights 1, 2, 4 reach all from 0 to 7 ✓.

> [!pause] Quick check
> And if 1 occurs 6 times?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Keep 2, two pairs go on: 2 occurs twice. The weights 1, 1, 2, 2 reach all from 0 to 6 ✓.
>
> </details>

### Other tables with the same trick

**Reachability in a graph.** `reach[v]` is a bitset of all vertices that can be reached. In an acyclic graph, in reverse topological order: `reach[v] |= reach[w]` for each edge. That costs `O(m·n/64)`: for `n = m = 50,000`, about 4·10^7 steps, but 300 MB of memory. If this is too much, treat the targets in groups of 64: for each group one pass with one machine word per vertex.

**Counting triangles.** For each edge `(u, v)`, count the bits of `adj[u] & adj[v]`. The sum is three times the number of triangles.

**Searching for a pattern with jokers.** `mask[c]` marks the places in the text where the letter `c` stands. The set `D` of possible starts is formed by `D &= mask[p[i]] >> i` for each place `i` of the pattern. A joker skips the step. That costs `O(n·m/64)`, and a change in the text costs `O(1)`: two bits.

**Close neighbours.** "For how many pairs do all 5 properties hold?" For each property, a bitset per element says who is smaller. The AND of the 5 bitsets answers it. With blocks of size `√n`, the memory is kept small. This is a method for dominance in many dimensions.

**Longest common subsequence.** The rows of the LCS table differ by 0 or 1 from place to place. These differences form a bitset, and a new row arises from an addition, an OR and an XOR of the old one. So LCS for two texts of 10^5 letters is possible in about `10^10/64` steps.

**The jokers by hand.** The text is `abcabdab` with the places 0 to 7, the pattern `ab?`. `mask[a]` has the places 0, 3, 6, `mask[b]` has 1, 4, 7. The start: all places are possible. After the letter `a`: 0, 3, 6. The second letter: `mask[b]` moved by 1 to the front is 0, 3, 6 again, and the AND leaves 0, 3, 6. The joker demands nothing, but the pattern must fit into the text: the start 6 would need the place 8. So the matches begin at 0 and 3 ✓.

### When the table does not contain yes or no

- **Counting** does not fit into one bit. If only the parity of the number is asked, XOR in place of OR: `can ^= can << x`.
- **Smallest number of pieces.** Keep one bitset per number of pieces: `D[k] |= D[k − 1] << x`, from large `k` to small. Useful if the answer is small.
- **Exchange the roles.** If the answer is monotonic, store "best value for each position" in place of a yes-or-no table over position and value.
- **Windows.** "Use at most `c` pieces of `x`" can be done with the binary pieces 1, 2, 4, …, or with the trick above.

**Order of the loops.** With several bitsets, go through them so that each one is finished before the next begins. A bitset of 10^5 bits has 12.5 kB and fits into the fastest cache. One of 10^8 bits does not, and then the memory sets the pace: treat it in sections.

### Practical matters

`std::bitset<N>` needs `N` as a constant. With test cases of different sizes this wastes time: 10^4 small tests with `N = 10^6` each cost `10^4·10^6/64 = 1.6·10^8` steps for each operation. A well-known way out is a template that chooses among the sizes 2^10, 2^11, … at run time. Useful functions: `count()`, `any()`, `_Find_first()` and `_Find_next(i)` (the last two only in GCC). With them, one goes through the bits that are set, in `O(N/64 + number)`.

### Where the picture breaks

> [!picture] Where the switches differ
> Boards of 64 switches have edges, and one hand is not free of charge.
>
> | The picture suggests | What is true |
> |---|---|
> | 64 times faster | up to 64 times fewer steps; the compiler, the memory and the cache decide the rest |
> | the row is endless | whatever is shifted beyond the end is lost; fine for limits, fatal for remainders |
> | one sees how a total was reached | only that it is possible; for the way back, store who switched it on |
> | every DP can be written like this | only if all positions make the same step |

### Mistakes and misconceptions

> [!watch] The size too small by one
> `bitset<100000>` has the positions 0 to 99,999. The total 100,000 is missing.

> [!watch] A huge bitset as a local variable
> A `bitset` of 10^8 bits takes 12.5 MB. Local variables lie on the stack, often 1 to 8 MB, and the program ends before its first line of output. Make it global or `static`. For a size known only at run time, use a vector of 64-bit words.

> [!watch] Unlimited pieces with one shift
> `can |= can << x` uses `x` at most once. For any number of pieces: shift by `x, 2x, 4x, …`, each time with OR.

> [!watch] Shifting by a negative amount
> `can << (−3)` is not a shift to the right. For negative weights use `>>`, with an offset for the zero.

> [!watch] Shifting in a loop over single positions
> `for s: can[s] = can[s] | can[s − x]` with a bitset is **slower** than with bytes: each access isolates a single bit.

> [!watch] Totals modulo `m`
> Here the end has to come back at the front: `can |= (can << x) | (can >> (m − x))`, and cut off what is above `m`.

> [!watch] Expecting a better class
> `O(n·S/64)` is still `O(n·S)`. For `S = 10^12` it does not help.

### Check yourself

**1. Compute by hand.** The weights 1, 2, 5: which totals?

<details class="answer">
<summary>Answer</summary>

0, 1, 2, 3, 5, 6, 7, 8. Only 4 is missing, because 1 + 2 is 3 and the next weight is 5.

</details>

**2. Predict.** How many machine words has a `bitset<100001>`?

<details class="answer">
<summary>Answer</summary>

1563: `100001 / 64` is 1562.5…, rounded up.

</details>

**3. True or false.** The order of the weights changes the final set.

<details class="answer">
<summary>Answer</summary>

False. In between it does, but at the end each subset has been considered.

</details>

**4. Compute by hand.** The weight 3 occurs 5 times. What remains after the trick?

<details class="answer">
<summary>Answer</summary>

Keep one 3, two pairs become two 6. So 3, 6, 6: totals 0, 3, 6, 9, 12, 15 ✓.

</details>

**5. Find the bug.** "`can = can << x`" without the OR.

<details class="answer">
<summary>Answer</summary>

Then every weight **must** be used, and only the total of all remains.

</details>

**6. What changes if.** for each total, the **smallest index** of a weight is wanted after which it is reachable?

<details class="answer">
<summary>Answer</summary>

Before the OR: `new = (can << x) & ~can`. Go through its bits with `_Find_next` and note the index. Each total is new only once, so this costs `O(S)` altogether.

</details>

**7. Explain it back.** Why is no weight used twice, although the program does not go backwards?

<details class="answer">
<summary>Answer</summary>

The right-hand side is a finished copy of the old state. A bit that was just set is not in it, so the weight cannot be added again.

</details>

### Change one thing

The weights are to be divided into **two** groups with totals as equal as possible. Predict the last step.

Find the largest reachable total `s ≤ S/2`. The difference is `S − 2s`. Start at the position `S/2` and go down until a bit is set.

### Quick recap

- Tables of yes and no with the same step everywhere: shift and OR.
- Up to 64 times fewer steps, 8 times less memory than bytes.
- Combine equal weights: only about `√(2S)` different ones.
- Also for reachability, triangles, patterns, dominance and LCS.
- Fixed size at compile time; nothing comes back that is shifted out.
