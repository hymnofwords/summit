---
id: CPX-01.03
title: "About 10^8 simple steps per second"
level: L1
hard: false
prereqs: [CPX-01.02]
cues: ["10^8 steps per second", "time budget", "time limit", "steps per second", "light and heavy steps", "estimate the running time", "largest n that fits", "safety factor", "worst case test", "judge speed", "build flags", "back of the envelope"]
---

### Turning a count into seconds

You have a step count: `10¹⁰` for an all-pairs loop with `n = 10⁵`. The statement says "time limit: 1 second". Will it pass? To answer you need one more number: **how many steps a computer does in a second**.

The folk answer in contests is *about a hundred million*, written `10⁸`. This section explains where that number comes from, how to use it as a **budget**, and when it is wrong by a factor of a hundred in either direction. After it you will be able to look at a method and a time limit, divide, and say "yes", "no" or "test it" in a few seconds.

> [!picture]
> **Everyday picture: a conveyor belt with light and heavy parcels.** A factory belt moves at a fixed speed. A worker handles one parcel after another. Light parcels (a letter) are picked up in no time, so thousands pass per second. Heavy parcels (a washing machine) need a trolley, so only a few pass per second. The shift is the time limit. The number of parcels the worker handles in a shift is the number of steps your program can take.
>
> | At the factory | In the program |
> |---|---|
> | Belt speed | the speed of the processor |
> | A light parcel | an addition, a comparison, an array read in order |
> | A medium parcel | a remainder with a divisor known only at run time |
> | A heavy parcel | a random memory read, a `set` or hash-table insert |
> | The length of the shift | the time limit |
> | Parcels handled in a shift | steps your program can afford |
> | "About a hundred million per second" | a safe average for a mixed load |

![A belt with light, medium and heavy parcels, and bars showing how many of each kind pass per second on this machine](img/belt.svg)

### The idea in plain words

Divide the number of steps by `10⁸` and you get the time in seconds. That is the whole method.

- `10⁷` steps: about 0.1 seconds. Fine.
- `10⁸` steps: about 1 second. On the edge.
- `10⁹` steps: about 10 seconds. Too slow for a 1 or 2 second limit.
- `10¹⁰` steps: about 100 seconds. Hopeless.

Where does `10⁸` come from? A modern processor runs a few billion clock ticks per second. A "step" in contest code is rarely a single tick. A loop round needs a counter update, a bounds check, one or two loads and the work itself, and some rounds wait for memory. Real programs land between a few million and a few billion steps per second. The figure `10⁸` sits well inside that range, and it is *safe*: judges can be slower than your laptop, and a safe estimate keeps you from submitting a program that is ten times too slow.

### The precise version: how fast is a step, really?

The number depends on the kind of step. This program measures nine kinds on this machine:

{{code: CPX-01/speed.cpp}}

Here are its results, in millions of steps per second:

{{code: CPX-01/speed.run.md}}

Read the table from top to bottom:

- **Light steps** (adding in a loop, reading an array in order) run at over a billion per second. Reading in order is so predictable that the processor can handle several cells at once.
- **A remainder with a run-time modulus** takes a few nanoseconds, so a couple of hundred million per second.
- `push_back` **and** `sort` are also in the hundreds of millions. The sort figure counts `n log₂ n` comparisons, not elements.
- **A random read in a 64 MiB array** runs at about ten million per second, because almost every read goes to main memory ([[CPX-01.06]] explains why).
- **Hash-table and tree inserts** run at one to a few million per second.

From the lightest to the heaviest step, the speed differs by a factor of a thousand or more. The rule `10⁸` is a middle value that works for typical contest code, which mixes light and heavy steps. When your program is made *only* of heavy steps, lower your expectation. When it is a tight loop over an array, you have more room.

### Example 1 · Will it pass? Divide

*Problem:* `n = 10⁵`, time limit 1 second. Method A takes `n²` steps. Method B takes `n log₂ n` steps.

- A: `10¹⁰` steps, which is 100 seconds. No.
- B: `10⁵ · 17 = 1.7 · 10⁶` steps, which is 0.017 seconds. Yes, with a lot of room.

*Problem.* For `n = 2000` and a one-second limit, a cubic loop needs `8 · 10⁹` steps. At the assumed `10⁸` steps per second, that is 80 seconds. A quadratic loop needs `4 · 10⁶` steps, about 0.04 seconds at the same rate. Investigate the quadratic option first.

### Example 2 · The largest n that fits

The inverse question is more useful when you read a problem: *given the budget, how large can `n` be for each class?* Since the steps grow with `n`, binary search finds the answer:

{{code: CPX-01/snippets.cpp region=largest-n}}

`stepsOf` returns the steps for a class and a size. `largestN` searches `1 … 10¹⁸` for the last `n` whose steps are within the budget. Running it for `10⁸` and for `10⁹` steps gives this table:

{{code: CPX-01/limits.run.md}}

For `10⁸` steps: `n!` allows 11, `2ⁿ` allows 26, `n³` allows 464, `n²` allows 10,000, `n log n` allows about 4.5 million, and `n` itself allows `10⁸`. With a budget ten times larger, `2ⁿ` moves only from 26 to 29, and `n!` from 11 to 12. The polynomial classes gain much more: `n²` goes from 10,000 to 31,622.

Textbooks print rounder and more careful versions: `n ≤ 10` for `n!`, `n ≤ 20` for `2ⁿ`, `n ≤ 500` for `n³`, `n ≤ 5000` for `n²`, and about a million for `n log n`. They leave a safety margin of two or three. [[CPX-01.04]] turns these into the table you use when reading problem statements.

### Example 3 · Measure instead of guessing

When the estimate is within a factor of three of the limit, do not trust it. Time the real program on the biggest input. This run doubles `n` for three methods and reports the time:

{{code: CPX-01/scaling.run.md}}

The one-pass sum grows by about 2 each time `n` doubles. The sort grows by a little more than 2. The all-pairs loop grows by about 4.0. These ratios are the class made visible: linear, a little more than linear, and quadratic. Once you have one measurement, you can predict the others. If `n = 32,000` took 0.33 seconds for all pairs, then `n = 128,000` will take about `0.33 · 4 · 4 ≈ 5` seconds.

> [!why]
> **Why a safe** `10⁸` **and not the measured billions.** The light steps above reach a billion per second on a quiet laptop with the optimiser on. A judge does not give you that. It may run an older processor, it may share the machine, and it may measure the whole process, including reading the input. A real contest program also contains heavy steps: a `map`, a `string` copy, an input parse. If you plan for `10⁹` and a few heavy steps get mixed in, you miss the limit. If you plan for `10⁸` and the program turns out lighter, you are pleasantly early. The cost of the safe figure is that you sometimes reject a method that would have passed, and the benefit is that the methods you accept almost always do.

### Back-of-the-envelope habits

The same estimating skill helps with long computations. Three habits from *Programming Pearls*, column 7, in contest form:

1. **Use round numbers.** There are about `10⁵` seconds in a day (86,400) and about `3 · 10⁷` seconds in a year. So `10¹⁵` steps at `10⁸` per second is `10⁷` seconds, which is about four months. That matches the table: `2⁵⁰` steps take 130 days.
2. **Doubling.** If one more item doubles the work, ten more items multiply it by about a thousand (`2¹⁰ = 1024`). A method that takes 10 seconds for `n = 30` and doubles per item takes about three hours at `n = 40`.
3. **Keep a safety factor.** Engineers design bridges for several times the expected load. Do the same for time: if the estimate is `0.6` of the limit, expect trouble on a slower judge.

### What it costs

Estimating costs a minute. Being wrong costs a rejected submission, which in a contest also costs time and penalty. Two cheap defences:

- **Compute for the worst test.** The statement gives the largest `n`. Use that, not the sample.
- **Run the worst test locally**, built the way the judge builds it (with `-O2`).

The build matters more than you might expect. This small program sorts two million numbers and then makes 20 passes over the vector. Here it runs with optimisation, with none, and with the checking flags used in this book:

{{code: CPX-01/flags-release.run.md}}

{{code: CPX-01/flags-plain.run.md}}

{{code: CPX-01/flags-checking.run.md}}

The optimised build sorts in about a tenth of a second. The checking build, which tests every index and iterator, takes tens of times longer. The simple loop is also over ten times faster with optimisation. So never judge speed from a debugging build. Use the checking flags to find bugs, and the `-O2` build to measure time.

### Where the picture breaks

The belt picture treats parcels as independent. In a program they are not:

- **Steps can depend on each other.** A chain where each step needs the result of the previous one cannot go faster than the latency of one step. Independent steps can overlap. That is one reason an array scan beats a pointer chase.
- **Memory is not a belt.** Reading data that is far away is much slower than reading what you used a moment ago ([[CPX-01.06]]).
- **Input and output are part of the shift.** Reading a million numbers with unsynchronised `cin` or printing with `endl` can take longer than the algorithm.
- **A fixed** `10⁸` **hides different judges.** Some judges are twice as fast as your laptop, some are three times slower.

### Common mistakes

> [!watch]
> **Treating** `10⁸` **as a promise.** Symptom: a method at `1.2 · 10⁸` steps is submitted with confidence and gets time limit exceeded. Cause: the figure is an average for a mixed load. Fix: if the estimate is within a factor of three of the limit, time it on a worst-case input first.

> [!watch]
> **Counting all steps as equal.** Symptom: `n = 10⁶` operations on a `set` plus a loop are treated as "a few million steps". Cause: tree and hash steps cost 50 to 500 times more than an array step. Fix: count heavy steps separately, and allow about one million per second for them.

> [!watch]
> **Forgetting the number of test cases.** Symptom: each test is fast, the whole run times out. Cause: the time limit covers all tests in one file. Fix: multiply the per-test cost by `t`, or look for a bound such as "the sum of `n` is at most `2 · 10⁵`".

> [!watch]
> **Timing a debugging build.** Symptom: the program looks ten times slower than your estimate, or you accept a slow method because the run was short on a tiny test. Cause: `-O0`, `-D_GLIBCXX_DEBUG` and sanitiser flags change the speed a lot. Fix: measure with `-O2`.

> [!watch]
> **Testing only the sample.** Symptom: a quadratic method passes the examples in no time. Cause: `n` is 5 in the sample. Fix: generate the largest input and run it.

> [!watch]
> **Ignoring input and output.** Symptom: the algorithm is `O(n)` and the program is still slow. Cause: `endl` flushes each line, and `cin` without `ios::sync_with_stdio(false)` is slow ([[CPX-01.06]] measures `endl`). Fix: use `"\n"` and fast input.

> [!watch] **Losing a zero in the powers of ten.** Symptom: an estimate of `0.1` seconds, and a program that runs for ten. Cause: `2 · 10⁵` squared was written as `4 · 10⁸`; the right value is `4 · 10¹⁰`, since exponents double when you square. Fix: treat the number in front and the exponent separately: `2² = 4` and `5 · 2 = 10`.


### Check yourself

1. **Q1:** How long should `5 · 10⁹` simple steps take at `10⁸` steps per second?

<details class="answer">
<summary>Show answer</summary>

About 50 seconds. That is far too slow for a typical limit of one or two seconds.

</details>

2. **Q2:** Your estimate for a method is `0.8` seconds with a limit of 1 second. What do you do?

<details class="answer">
<summary>Show answer</summary>

Test it on the largest input, built with `-O2`. An estimate this close to the limit can go either way, because the constant factors are unknown.

</details>

3. **Q3:** `n = 10⁶` and each of `n` items goes into a `set`. Roughly how long does that take?

<details class="answer">
<summary>Show answer</summary>

At the table’s approximate rate of one million tree insertions per second, one million insertions would take roughly one second. The estimate depends on the keys, the allocator and the machine. Counting only `n log₂ n ≈ 20` million comparisons misses the cost of allocating and following tree nodes.

</details>

4. **Q4:** A program takes 0.4 seconds for `n = 20,000` and has two nested loops over the input. What time do you expect for `n = 80,000`?

<details class="answer">
<summary>Show answer</summary>

About 6.4 seconds. Quadrupling `n` multiplies the time of a quadratic method by 16.

</details>

5. **Q5:** The input has `t = 10⁵` tests, each with `n = 10`. Is an `O(n!)` method per test acceptable?

<details class="answer">
<summary>Show answer</summary>

No. `10! = 3.6 · 10⁶` per test, times `10⁵` tests is `3.6 · 10¹¹` steps. The limit applies to the total.

</details>

6. **Q6:** `n = 3 · 10⁴`, and the method looks at all pairs `i < j`. How many steps, and how many seconds roughly?

<details class="answer">
<summary>Answer</summary>

`n² / 2 = 9 · 10⁸ / 2 = 4.5 · 10⁸` steps, so about four to five seconds at `10⁸` steps per second. Very simple steps on neighbouring memory may be several times faster.

</details>

### Variants and extensions

- **Other time limits.** For a 2-second limit double the budget to `2 · 10⁸`. For a 10-second limit use `10⁹`, but only for light steps.
- **Other languages.** Measure the operation in the language you will submit. A Python loop performing comparisons one at a time and a call to its built-in sort can spend very different amounts of time in the interpreter. A single conversion factor from C++ timings would miss that difference.
- **Time limits per test versus per file.** Always check which one the statement means.
- **Using several cores.** Contest judges normally run one thread. Do not plan on parallel speed-up.
- **Bit tricks and vectorisation** can lift a light step to billions per second. This is the territory of [[CPX-01.06]] and [[LNG-20]].

### What to practise next

- **Drill 1:** write `n`, the method, the steps and the estimated seconds for five old problems that you solved. Then time the real code and compare.
- **Drill 2:** run `speed.cpp` on your own machine. Which kind of step surprises you the most?
- **Drill 3:** use `largestN` to print the largest `n` for the budgets `10⁷`, `10⁸` and `10⁹`. Which class moves least?

### Quick recap

- Estimate seconds by dividing the operation count by a plausible rate for those operations.
- Use `10⁸` steps per second as a first estimate when you have no measurement. If the result approaches the limit, benchmark the expensive part with representative data.
- Heavy steps are random memory reads, hash tables and trees. Count them separately.
- The largest `n` for `10⁸` steps: `n!` 11, `2ⁿ` 26, `n³` 464, `n²` 10,000, `n log n` 4.5 million.
- If the estimate is near the limit, time the worst case with `-O2`.
- The limit covers all tests and all input and output.
