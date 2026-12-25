---
id: LNG-20.02
title: "Avoiding branches"
level: L5
hard: false
prereqs: [LNG-20.01]
cues: ["branch prediction", "branchless", "why is sorted data faster", "unpredictable if", "conditional move"]
---

> [!story] The railway points
> A long goods train rolls towards a junction. The pointsman cannot see yet which way it has to go. If he waits, the train must stop, and starting it again takes minutes. So he sets the points as they were needed the last few times. Usually he is right, and the train rolls through. If he is wrong, it must stop, go back, and take the other track.
>
> A processor is this pointsman at every `if`. Mostly it guesses well. But if your data are random, it is wrong half the time, and then the `if` costs more than everything around it.

### The picture: guess, or lay the track without points

> [!picture] Points and trains
> The processor works on many instructions at the same time, like the wagons of a long train.
>
> | On the railway | In the processor |
> |---|---|
> | the wagons behind the locomotive | instructions that have already been begun |
> | the points | a conditional jump |
> | setting the points by experience | branch prediction |
> | stopping and going back | a wrong guess: about 15 to 30 lost cycles |
> | a track without points | an expression that calculates both cases |

![The processor guesses which way a branch goes; a wrong guess throws away work.](img/branch.svg)

### The idea in plain words

"Add `x` if `x ≥ t`" can be written without a jump: always add something, namely `x` or 0. The decision then lies in the **value** and not in the way through the program. So there is nothing to guess.

A comparison gives 1 or 0. The number −1 consists of ones only in binary. So `−(x ≥ t)` is a mask: all ones or all zeros. `x & mask` is `x` or 0.

### A tiny example by hand

{{trace: LNG-20/branch.trace.md}}

Four additions, no decision about the way.

> [!pause] Predict first
> What is `−(x ≥ t)` for `x = 3`, `t = 5`?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `−0 = 0`: no digit is set, and `3 & 0 = 0`.
>
> </details>

Why does this work? The number −1 is stored with all bits set. So `7 & -1` keeps every bit of 7. The number 0 has no bit set, so `2 & 0` is 0. The total receives 7, 0, 9 and 0.

The processor runs the same steps for every value. There is no fork in the road, so there is nothing to guess wrong.

### The precise version

{{code: LNG-20/branch.teach.cpp region=solve}}

The conversion to `long long` is important: the comparison gives a `bool`, and the minus must be calculated in the full width, so that all 64 digits are set.

The same without a mask: `total += (x >= t) ? x : 0;` or `total += x * (x >= t);`. All three describe the same thing. Which machine instructions arise is decided by the compiler ([[LNG-20.03]]).

### Why it works

**The value.** For `x ≥ t`, the mask is −1, and `x & −1 = x`. Otherwise it is 0, and `x & 0 = 0`. So exactly the wanted numbers are added.

**The time.** The instructions are the same for each `x`. The time does not depend on the data any more.

**In one breath.** A decision about a value is cheaper than a decision about the way.

**Check on the tiny example.** `7 + 0 + 9 + 0 = 16` ✓.

### What it costs

Measured with 10^7 numbers from 0 to 999 and `t = 500`. (The compiler was prevented from combining several steps, so that only the branch counts.)

| | random order | sorted |
|---|:---:|:---:|
| with `if` | 31.4 ms | 2.6 ms |
| with a mask | 2.8 ms | 2.8 ms |

The same numbers, the same `if`, a factor of 12, only because of the **order**. In sorted order, the answer is first always "no" and then always "yes". The guess is wrong once.

### Example problem E1: sum above a threshold

> **Problem.** Given `n` values and a threshold `t`, print the sum of values at least `t`.
>
> Limits: `n ≤ 30` in the tests; the same code serves `10^7`.
>
> Example: `t = 5`, values `7 2 9 4` give `16`.

**From first reading to a plan.** Mask and add.

**Testing.** The result was compared with the plain `if` on random small lists, including negative values.

{{code: LNG-20/branch.contest.cpp region=snippet}}

### When is an `if` harmless?

Nearly always. The guess is right if the result is regular:

- loops: "go on?" is yes a thousand times and no once;
- error checks that never happen;
- borders: `if (i > 0)`;
- data that are sorted or nearly sorted.

It is expensive only if the result is **random** and the loop is **hot**. In the example, 5 million wrong guesses cost about 29 ms, that is about 6 nanoseconds each. A program with 10^5 decisions will never notice that.

**And very often the compiler has done the work already.** The same `if` without my obstacle took 4.8 ms on random data: GCC had turned it into code without a jump. So first write it in the plain way, then measure, and only then rewrite.

### A small collection

In these, `x` and `y` are whole numbers, and `>>` moves the sign along.

| Wanted | Without a jump | Example |
|---|---|---|
| maximum | `max(x, y)` | the compiler takes a conditional move |
| 1 if `x > y`, −1 if smaller, 0 if equal | `(x > y) − (x < y)` | 3, 5: −1 |
| count the hits | `count += (x == y)` | |
| `x` in the range 0 … m−1? | `(unsigned)x < m` | −1 becomes 4,294,967,295 |
| average without overflow | `(x & y) + ((x ^ y) >> 1)` | 13, 6: `4 + 5 = 9` |
| add modulo `m` | `x += y; x −= m & −(x >= m)` | |
| cyclic step | `i = i + 1; i = (i == n) ? 0 : i` | in place of `% n` |

**The fourth line** replaces two comparisons by one. A negative number, read without a sign, is very large. So "smaller than `m`" fails for it as well. For a square board with a power of two as its size `m`, one test for both coordinates is enough: `(unsigned)(x | y) < m`. If one of the two had a digit too high, or a sign, `x | y` would have it too. (Tested for all pairs from −200 to 199 with `m` = 1, 8 and 64.) For other `m` this does not work: with `m = 6`, `3 | 4 = 7` would be rejected wrongly.

**The last line** was the subject of one of Bentley's experiments: a program for rotating an array used `% n` in its innermost loop. Without the division it was twice as fast, but only for step 1. For step 10 there was no difference any more. Then fetching the data took longer than calculating ([[LNG-20.01]]). So one and the same trick can bring a factor of 2 or nothing at all.

### Fewer tests in a loop

**A sentinel.** "Search `t` in the array" tests twice in each step: "end reached?" and "found?". Put `t` itself behind the last element. Then the search always finds something, and the first test is superfluous. At the end, check once whether the place found is a real one.

**Example.** Search 7 in 3 9 4: write 3 9 4 7. The loop `while (a[i] != 7) ++i` ends at `i = 3 = n`: not found. Four tests in place of seven.

**Unrolling.** Do four steps per round, and test the end only once. Today the compiler usually does this by itself.

**Combine tests.** Whether a word contains a zero byte can be tested for 8 bytes at once: `(v − 0x0101…01) & ~v & 0x8080…80` is not 0 exactly then. In a byte with the value 0, subtracting 1 borrows and sets the highest digit; `~v` makes sure that this digit was not set before. Functions such as `strlen` work like this, but with whole registers.

> [!pause] Quick check
> Why does `max` need no jump, although it contains a decision?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The processor has an instruction "take over the value if the last comparison was true". It selects a value and not a way.
>
> </details>

**An order of tests.** If several conditions are joined with `&&`, the first one that is false ends the test. So put the cheap and often false condition first. In `isPrime(x) && x % 10 == 7`, every number is tested for being prime. In the other order only one in ten is.

### Binary search without guessing

Each step of a binary search decides between left and right: perfectly random. So about half of the 20 guesses are wrong. A version without a jump: keep a start `base` and a length `len`. In each step: `half = len/2`; `base += (a[base + half − 1] < x) * half`; `len −= half`. The number of steps is always the same. One million random searches, compared with `lower_bound`:

| length of the array | `lower_bound` | without a jump |
|:---:|:---:|:---:|
| 1000 | 33 ms | 8 ms |
| 100,000 | 64 ms | 20 ms |
| 10,000,000 | 199 ms | 133 ms |

For small arrays, the guesses were the whole problem: a factor of 4. For the large one, the jumps in memory dominate ([[LNG-20.01]]), and only a factor of 1.5 is left. This is a good example of two costs that lie on top of one another: whoever removes one meets the other.

**A run by hand.** The array 2 5 8 11 14, wanted the first value ≥ 9. Start: `base = 0`, `len = 5`. `half = 2`: `a[1] = 5 < 9`, so `base = 2`, `len = 3`. `half = 1`: `a[2] = 8 < 9`, so `base = 3`, `len = 2`. `half = 1`: `a[3] = 11`, not smaller: `base = 3`, `len = 1`. At the end, one more test: `a[3] = 11` is not smaller than 9, so the answer is the place 3 ✓. If the last value were still smaller, the answer would be `base + 1`.

### Where the picture breaks

> [!picture] Where the railway differs
> A pointsman sees one junction. The processor remembers thousands and recognises patterns.
>
> | The picture suggests | What is true |
> |---|---|
> | he looks only at the last train | it recognises patterns like yes, no, yes, no as well |
> | a wrong guess costs always the same | it depends on how much had been begun; 15 to 30 cycles are usual |
> | without points it is always faster | then **both** cases are calculated; if one is long and rare, that is a loss |
> | the driver can lay the points | hints such as `[[likely]]` only change the order of the code |

### Mistakes and misconceptions

> [!watch] The mask without conversion
> `x & -(x >= t)` with `unsigned` or with mixed widths can set only 32 digits. Then the upper half of a 64-bit number is lost.

> [!watch] Calculating both sides when one is forbidden
> `y != 0 ? x / y : 0` must remain a real decision. Dividing by 0 "just in case" ends the program.

> [!watch] Reading beyond the border
> `(i < n) * a[i]` reads `a[i]` also for `i = n`. The multiplication by 0 comes too late.

> [!watch] Clarity given away for nothing
> You replace `if (x > t) sum += x;` by a mask in a loop with 100 rounds. Even 100 wrong guesses cost well under a microsecond. Nobody can measure the gain, but the next reader has to solve a riddle. Use such tricks only in loops with millions of rounds, and only after measuring.

> [!watch] Sorting just for the sake of the guesses
> Sorting 10^7 numbers takes far longer than the 29 ms saved.

> [!watch] `x * (x >= t)` with overflow
> For `3 * x * (x >= t)` and `x = 10^9`, the product `3 * x` is computed first and does not fit in an `int`. It does not help that the factor 0 would follow. With an `if`, the product would never have been computed. Multiply by the comparison first, or use `long long`.

> [!watch] Measuring with equal numbers
> If all numbers are the same, the comparison always gives the same result. The processor guesses right every time, and the version with `if` looks perfect. With random numbers half of the guesses fail. Measure with the kind of data that the judge will use.

### Check yourself

**1. Compute by hand.** `(13 & 6) + ((13 ^ 6) >> 1)`?

<details class="answer">
<summary>Answer</summary>

13 is 1101, 6 is 0110. And: 0100 = 4. Exclusive or: 1011 = 11, halved 5. Sum 9.

</details>

**2. Compute by hand.** `(x > y) − (x < y)` for 8 and 8?

<details class="answer">
<summary>Answer</summary>

0. Neither comparison is true, so it is `0 − 0`. The expression gives 1, 0 or −1.

</details>

**3. Predict.** The threshold is `t = 0`, all numbers are positive. Is the `if` slow?

<details class="answer">
<summary>Answer</summary>

No. The answer is always "yes", so the processor always guesses right. Only answers without a pattern are slow.

</details>

**4. True or false.** An `if` is always slower than a mask.

<details class="answer">
<summary>Answer</summary>

False. On sorted data the `if` was even a little faster.

</details>

**5. Find the bug.** `if (x < 0 || x >= m)` is replaced by `if ((unsigned)x > m)`.

<details class="answer">
<summary>Answer</summary>

For `x = m`, the second one is false, so the program goes on and reads one place behind the row. It must be `>=`.

</details>

**6. What changes if.** the action in the `if` takes 1000 steps and happens for one in a hundred values?

<details class="answer">
<summary>Answer</summary>

Then the `if` is right. Calculating the action every time would be a hundred times as much work.

</details>

**7. Explain it back.** Why does sorting make the same loop twelve times as fast?

<details class="answer">
<summary>Answer</summary>

The processor bets on the usual result. In sorted data the result changes only once, so nearly every bet is won and no begun work is thrown away.

</details>

### Change one thing

You want to split an array into elements below `t` and the rest, without a jump. Predict the trick.

Write every element to the present end of the first part and move this end only if the element belongs there: `out[k] = x; k += (x < t);`. An element that does not belong is overwritten by the next one. For the rest, do the same with a second array and `x >= t`.

### Quick recap

- The processor guesses at each jump; a wrong guess costs about 15 to 30 cycles.
- Only random decisions in hot loops are expensive.
- Decisions about values: masks, `max`, counting with comparisons.
- Sentinels and combined tests save comparisons.
- Often the compiler does it already: measure first.
