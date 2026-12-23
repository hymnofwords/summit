---
id: LNG-20.08
title: "Measuring time"
level: L5
hard: false
prereqs: [LNG-20.07]
cues: ["measure running time", "chrono steady_clock", "benchmark", "clock", "time limit estimate", "how fast is my program"]
---

> [!story] The runner and the stopwatch
> A runner wants to know whether his new shoes make him faster. He runs once with the old ones, once with the new ones, and is two seconds faster. Was it the shoes? Or the tailwind? Or was he still tired in the first run? One run each says very little.
>
> It is the same with programs. A second program in the background, a cold cache, an energy-saving processor: all of this changes the time. Whoever measures once, measures the weather.

### The picture: many runs, one honest number

> [!picture] From the track to the program
> Disturbances make a run slower, hardly ever faster.
>
> | For the runner | When measuring |
> |---|---|
> | one lap | one run of the function |
> | headwind | other programs, interruptions |
> | warming up | the first run fills the caches |
> | the best time | the smallest value: closest to the undisturbed time |
> | the middle time | the median: what one usually sees |
> | the average | is pulled up by a single bad run |

![Five timings with one outlier.](img/timing.svg)

### The idea in plain words

Measure the same thing several times and report two numbers: the smallest and the median. The smallest is the time with the least disturbance. The median shows whether this is typical. If the two lie far apart, something is wrong with the measurement.

### A tiny example by hand

{{trace: LNG-20/timing.trace.md}}

The mean of 44.2 occurs in no run at all and is larger than four of the five.

> [!pause] Predict first
> The slow run takes 5700 ms in place of 57. How do the three numbers change?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The smallest and the median not at all. The mean rises to more than 1000.
>
> </details>

### The precise version

{{code: LNG-20/timing.teach.cpp region=solve}}

To measure in the program itself: `auto start = chrono::steady_clock::now();`, then the work, then the difference as `chrono::duration<double>`. `steady_clock` never goes backwards. `system_clock` shows the time of day and can be adjusted. `high_resolution_clock` is just another name for one of the two.

### Why it works

**The smallest value.** Disturbances add time. So each measurement is "true time + something not negative". The smallest one is closest to the true time.

**The median.** At least half of the values are at most as large, and at least half at least as large. A single outlier cannot change it by more than one place in the order.

**In one breath.** The minimum tells what is possible, the median what is usual.

**Check on the tiny example.** Sorted: 40 40 41 43 57. The smallest 40, the middle one 41 ✓.

### What it costs

A call of the clock takes time too: about 24 nanoseconds in a local run. So never measure a single addition. Repeat the work until it takes at least some milliseconds, and divide.

Eleven measurements of the same loop, in milliseconds: 6.7, 6.3, 6.3, 6.4, 6.3, 6.4, 6.3, 6.6, 6.6, 6.4, 7.4. The smallest 6.3, the median 6.4. The spread is a few percent. So a difference of 2 percent between two versions would mean nothing here.

### Example problem E1: smallest and median

> **Problem.** Given `n` timings, print the smallest and the lower median.
>
> Limits: `n ≤ 15` in the tests.
>
> Example: `4 3 2 1` gives `1 2`.

**From first reading to a plan.** Sort and take the first and the element at `(n-1)/2`.

**Testing.** The result was compared with walking through a multiset.

{{code: LNG-20/timing.contest.cpp region=snippet}}

### Measuring growth

One time tells you little. Several times with growing `n` tell you the **order of growth**. For a double loop over all pairs:

| `n` | time | ratio |
|:---:|:---:|:---:|
| 10,000 | 11.4 ms | |
| 20,000 | 45.1 ms | 4.0 |
| 40,000 | 194.5 ms | 4.3 |
| 80,000 | 745.5 ms | 3.8 |

Double the input, four times the time: `n²`. A ratio of 2 means `n`, a little more than 2 means `n·log n`, 8 means `n³`. From this you can predict: for `n = 100,000`, about `745·(100/80)² ≈ 1165` ms.

This test also finds mistakes: whoever expects `n·log n` and sees the ratio 4 has a hidden loop somewhere, such as `erase` at the beginning of a vector or a copied argument.

### Two versions compared

Version A and version B, measured alternately, in milliseconds:

| pair | A | B | faster |
|:---:|:---:|:---:|:---:|
| 1 | 52 | 50 | B |
| 2 | 51 | 49 | B |
| 3 | 58 | 56 | B |
| 4 | 51 | 53 | A |
| 5 | 52 | 49 | B |

The medians are 52 and 50, the smallest values 51 and 49. In the third pair both were slow: a disturbance that hit both. If one had first measured all A and then all B, such a phase could have hit only one of them. B wins four of five pairs. That is a hint, but no proof: even with equal versions, one of them would win at least four of five in 12 of 32 cases. With 20 pairs and 18 wins you could be sure. And before you celebrate: would the 2 milliseconds decide anything? If the limit is 1000, both versions are equally good, and the more readable one wins.

### Estimating before writing

You need not measure everything. Bentley calls it the calculation on the back of an envelope.

1. Insert the largest `n` into the formula: `2·10^5·18 ≈ 4·10^6` steps.
2. Compare with the rough value 10^8 to 10^9 simple steps per second ([[CPX-01]]).
3. Multiply by a factor for the kind of step: 1 for array steps in order, 10 for maps and hash tables, up to 100 for jumps in memory.
4. Leave a reserve.

**Useful numbers:**

- `2^10 ≈ 10^3`, so `2^20 ≈ 10^6`, `2^30 ≈ 10^9`.
- **The rule of 72:** something that grows by `r` percent per step doubles after about `72/r` steps. At 6 percent: 12 steps (exactly: `1.06^12 = 2.012`).
- A year has 3.155·10^7 seconds. Or, as Tom Duff put it: π seconds are a nanocentury.

**The reserve.** Your formula is a guess. Bentley tells how John Roebling, the builder of the Brooklyn Bridge, knew that he could not calculate the forces of the wind exactly. So he made the bridge several times as stiff as his calculation demanded. For contests: plan with half the time limit.

**Memory by the same method.** Two million small nodes with 8 bytes of content each: 16 MB? On one of Bentley's machines each took 48 bytes, because the allocation needed room for itself: 96 MB. So count the administration too.

### Little's law

One more relation, for everything that waits in line: **(average number in the system) = (rate of arrival) × (average time spent there).**

A restaurant has 60 guests at a time, and a guest stays for 1.5 hours. So `60/1.5 = 40` guests per hour come and go. If 20 people are waiting outside the door, you will wait for about half an hour. The law needs no assumptions about the kind of the arrivals, only that the system is in balance in the long run.

For programs: a server answers 200 requests per second, and each takes 0.05 seconds. Then on average 10 are in progress at the same time.

### Where does the time go?

**A profiler** shows which function takes how much time: `perf record` on Linux, `gprof`, or the tools of the development environment. Without one: put clocks around the main parts and print the differences to `cerr`.

**The hot spot.** Usually a few percent of the code take nearly all the time. In a physics program that Bentley describes, one function took 98 percent. Improving anything else would have been useless: whoever halves a part that takes 10 percent gains 5 percent. In a contest you can find the hot spot by thinking: it is the innermost loop with the largest product of its limits.

**In numbers:** if a part takes the share `p` and becomes `k` times as fast, the whole becomes `1/((1 − p) + p/k)` times as fast. For `p = 0.5` and `k = 10`: `1/(0.5 + 0.05) ≈ 1.8`. More than 2 is never possible here.

### On which level?

The same physics program (the movements of 10,000 bodies) became 400 times faster: from a year to a day. Not by one trick, but on several levels, whose factors multiply:

| Level | factor |
|---|:---:|
| better algorithm: a tree in place of all pairs | 12 |
| larger time steps, made possible by the tree | 2 |
| rebuilding the tree in each step | 2 |
| smaller numbers (32 in place of 64 bits) | 2 |
| the hot function in assembly language | 2.5 |
| a machine with a faster arithmetic unit | 2 |

The product is 480; Bentley gives it as 400, since the single factors are rounded. The order is what matters: first the algorithm, then the data, then the code. The tree made the next two improvements possible in the first place.

> [!pause] Quick check
> A part takes 80 percent of the time and is made 4 times as fast. How much faster is the whole?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `1/(0.2 + 0.2) = 2.5` times.
>
> </details>

### Where the picture breaks

> [!picture] Where the runner differs
> A runner gets tired. A program gets faster with the second run.
>
> | The picture suggests | What is true |
> |---|---|
> | the first run is the best one | the first is often the slowest: caches are empty, memory is requested for the first time |
> | the time belongs to the runner | it belongs to program, input, compiler, switches and machine together |
> | the stopwatch does not disturb | each look at the clock costs something and can prevent improvements |
> | two seconds are two seconds | on the judge's computer everything is different; only relations carry over |

### Mistakes and misconceptions

> [!watch] Measuring without optimisation
> With `-O0` every small function call costs time, and `vector` looks much slower than an array. With `-O2` the difference vanishes. You would change code for a problem that the judge never sees. Measure with the same switches as the judge.

> [!watch] Throwing the result away
> If the sum is never used, the compiler removes the loop. The clock shows 0 ms for any `n`. Suspicious signs: the time does not grow with `n`. Print a sum of all results after the measurement.

> [!watch] Measuring input and output too
> Reading takes 90 ms and your loop 10 ms. You make the loop twice as fast, and the clock falls from 100 to 95. It looks as if nothing had happened. Start the clock after reading, and stop it before printing. Then measure the input separately.

> [!watch] Measuring with random input only
> Quicksort without care is fast on random numbers and quadratic on sorted ones. Your measurement says "80 ms", and the judge's sorted test takes minutes. Measure random, sorted, reversed and equal numbers, and the worst case that you can think of.

> [!watch] Giving each version other data
> Version A gets one random array and B another. A difference of 5 percent may then come from the data. Use the same start value for the random generator, or create the array once and copy it for each version.

> [!watch] A clock with whole seconds
> `time(0)` counts full seconds. A run of 0.9 seconds shows 0 or 1, depending on when it started. Use `steady_clock`, which measures in far smaller steps and is not changed when the computer sets its time.

> [!watch] Improving before measuring
> You rewrite the calculation for an hour, and then it turns out that 80 percent of the time went into the input. The suspected place is often not the hot one. Measure, change **one** thing, measure again.

### Check yourself

**1. Compute by hand.** Smallest value and median (lower) of 12 9 30 10?

<details class="answer">
<summary>Answer</summary>

9 and 10. Sorted: 9, 10, 12, 30, and the lower of the two middle values is 10.

</details>

**2. Compute by hand.** By the rule of 72: when does something double that grows by 9 percent per year?

<details class="answer">
<summary>Answer</summary>

After about 8 years: `72 / 9 = 8`.

</details>

**3. Predict.** A program takes 0.5 s for `n = 1000` and 4 s for `n = 2000`. How long for 4000?

<details class="answer">
<summary>Answer</summary>

About 32 seconds. Twice the size took 8 times as long, so the growth is `n³`, and `4 · 8 = 32`.

</details>

**4. True or false.** The mean is useless.

<details class="answer">
<summary>Answer</summary>

False. For the total cost of many runs it is the right number: total = mean × number. For comparing two versions it is too sensitive.

</details>

**5. Find the bug.** A program measures 1000 runs of 10 nanoseconds each, with one look at the clock before and after **every** run.

<details class="answer">
<summary>Answer</summary>

The clock itself costs 24 nanoseconds, so the program measures mostly itself. Put the clock around all 1000 runs and divide.

</details>

**6. What changes if.** the times of a whole team are to be compared?

<details class="answer">
<summary>Answer</summary>

Everyone on the same machine, the same switches, the same inputs. Or compare relations ("twice as fast as version A on the same machine").

</details>

**7. Explain it back.** Why is the smallest value a better estimate of the true time than the mean?

<details class="answer">
<summary>Answer</summary>

Disturbances only ever add time. The mean contains all of them, the smallest value the fewest.

</details>

### Change one thing

You want to know which of two versions is faster, and the difference is about 1 percent. Predict how to proceed.

Run them alternately, A B A B …, many times. So slow changes (temperature, background work) hit both equally. Compare the medians, and count in how many pairs A wins. If it wins 15 of 30, there is no difference. And ask yourself whether 1 percent is worth the effort.

### Quick recap

- Several runs; report the smallest value and the median.
- `steady_clock`; the work must last some milliseconds; use the result.
- Double `n`: the ratio shows the growth.
- Estimate first, with a reserve.
- First the algorithm, then the data, then the code; improve only the hot spot.
