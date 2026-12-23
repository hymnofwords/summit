---
id: LNG-19.09
title: "mt19937 with chrono seeding"
level: L3
hard: false
prereqs: [LNG-19.08]
cues: ["mt19937", "mt19937_64", "chrono seeding", "steady_clock seed", "uniform_int_distribution", "rand() is weak", "RAND_MAX", "random_shuffle removed", "shuffle with a generator", "modulo bias", "random pivot", "randomised quickselect", "anti-hash tests", "fixed seed for debugging", "random_device"]
---

> [!story] The test that was written against the program
> Pavel writes a quicksort that always picks the first element as the pivot. It passes every random test he tries. During the contest's open-hacking phase another contestant submits a test: the numbers 1, 2, 3, …, 200000 in order. With the first element as the pivot, every partition splits off a single number. The sort does 2·10^10 steps and times out.
>
> Pavel's fix is one line: pick the pivot with a random number. Now no test can be written against his program, because nobody knows which element it will pick. For this to work the random numbers must be good, and they must be different on every run. The rest of this section is how to get both.

Random numbers help in three jobs in contest code: **randomised algorithms** (random pivots, random hashing, random shuffles to defeat adversarial input), **stress testing** (generators for brute-force comparisons, as used on this very page), and **simulation or sampling**. All three need a good generator, a sensible seed, and a fair way to turn raw bits into the range you want. C++11 gives all of it in `<random>` and `<chrono>`. The old `rand()` does not.

### The picture: a book of random digits

> [!picture] A book of random digits
> Imagine a thick book that holds a very long list of random-looking numbers. To get numbers, you open the book at a page and read in order. The page you open at is the **seed**. If you open at page 12345 today and again tomorrow, you read the same numbers in the same order. If you open at a page chosen from the clock, you read different numbers every time. A good book has no pattern you can spot; a bad book repeats after a few thousand numbers or has digits that favour some values.
>
> | With the book | In C++ |
> |---|---|
> | the book | the generator: `mt19937` or `mt19937_64` |
> | the page you open at | the seed |
> | reading the next number | calling the generator: `rng()` |
> | opening at a fixed page to repeat an earlier run | a fixed seed, for debugging |
> | opening at a page from the clock | `chrono::steady_clock::now().time_since_epoch().count()` |
> | a slip that turns a number into "1 to 6" fairly | `uniform_int_distribution` |
> | cutting a number down by `% 6` | `rng() % 6`: unfair when 6 does not divide the book's range |
> | a short book that repeats quickly | `rand()` with `RAND_MAX` of 32767 |

![A book of random digits. Opening at page 12345 twice gives the same digits. A page from the clock gives different digits every run.](img/digits.svg)

### The idea in plain words

A **generator** such as `mt19937` is a deterministic machine: give it a seed and it produces a long fixed list of numbers that look random. Three facts matter.

1. **The same seed gives the same numbers.** That is a feature. Test with a fixed seed so that a failure can be repeated, and submit with a clock seed so that nobody can aim at it.
2. `mt19937` **gives 32-bit numbers,** `mt19937_64` **gives 64-bit numbers.** The first has a period of 2^19937 − 1, far more than any contest uses. Use the 64-bit one when you need numbers above 2^32, or a 64-bit seed.
3. **A raw random number is not yet a number in your range.** Turning it into 1 to 6, or 0 to n − 1, needs care: use `uniform_int_distribution`, not `%`, unless the bias is harmless.

The usual line of a contest template is

`mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());`

The example uses a clock tick count as a seed. Two runs can start in the same tick or keep the same low bits after conversion. Save the actual seed if you want to repeat a run.

### A tiny example by hand

A program tried the points above and printed the numbers.

{{code: LNG-19/rng-seeds.run.md}}

- Two generators with seed 12345 agree on the first five numbers. A generator with seed 54321 starts with a different number.
- The first three numbers of seed 12345, each taken mod 1000, are 346, 521 and 285. The output is the same on every run and every machine that follows the standard, because `mt19937` is exactly specified.
- `RAND_MAX` on this compiler is **32767**. The C function `rand()` gives only 15 bits here, so `rand() % 100000` can never give more than 32768 different values.
- The bias demo: a 32-bit generator gives numbers from 0 to 2^32 − 1. Taking `% (3 · 2^30)` maps that range of 4 · 2^30 values onto 3 · 2^30. The residues below 2^30 are produced twice as often as the others. The measured share of results below 2^30 is **0.501**, while a fair draw gives one third (0.333). With `uniform_int_distribution` it is **0.334**.

### The precise version

**Seeding.** A fixed seed for debugging, the clock for submission.

{{code: LNG-19/snippets.cpp region=rng-seed}}

The function returns a generator seeded either way. `steady_clock` is used because it never jumps backward when the system clock is adjusted. `system_clock` and `high_resolution_clock` also work for seeding; the point is that the number changes between runs. Create the generator **once**, as a global or at the top of `main`, and reuse it. Making a new generator for every number, seeded from the clock, can give the same number twice when two seeds fall in the same tick.

**A number in a range.** `uniform_int_distribution<ll>(lo, hi)` gives every value in `[lo, hi]` the same chance, with both ends included.

{{code: LNG-19/snippets.cpp region=rng-range}}

`randomIn(rng, 1, 6)` simulates a die. Note that a distribution is cheap to build, so building it on each call is fine.

**Shuffle.** `std::shuffle(first, last, rng)` takes the generator as an argument. The old `random_shuffle` used `rand()` and was removed from the language in C++17.

{{code: LNG-19/snippets.cpp region=rng-shuffle}}

`shuffled(n, rng)` returns a random permutation of 1 to n.

**Why** `%` **is biased.** If the generator returns values in `[0, R)` and you take `x % k`, residues below `R % k` come out slightly more often. For a 64-bit generator and a small `k` the bias is below 10^-9, which is harmless for a pivot or a shuffle, and `rng() % k` is common in contest code for that reason. For a 32-bit generator and `k` near 2^31, or when you run a Monte Carlo estimate, the bias matters. The distribution class removes it.

{{code: LNG-19/snippets.cpp region=rng-modulo-bias}}

The helper shows the operation itself; the output above shows what it does to a large `k`.

**A random start for a hash.** An `unordered_map` with the default hash can be attacked with a list of keys that all land in the same bucket. Mixing a random number into the hash defeats this. The helper below returns a number that is fixed during one run and different between runs.

{{code: LNG-19/snippets.cpp region=rng-hash-seed}}

The `static const` makes the clock read happen once. See [[LNG-18.06]] for the full hash wrapper.

**What not to use.** `rand()` is a weak generator: on some platforms it has only 15 bits (as in the output above). The Tour of C++ lists it as something to avoid for real use [[book:TOUR:OEBPS/xhtml/ch17.xhtml|(Tour of C++, §17.5)]]. `std::random_device` asks the operating system for true randomness, but on some older MinGW builds it is a fixed sequence, so contest code uses the clock instead. `default_random_engine` is implementation-defined: you do not know which generator you get.

### Why it works

`mt19937` is the Mersenne Twister. It keeps 624 numbers of 32 bits as its state, about 2.5 KB. Each call returns one number after a short "tempering" step on a state word. When the 624 numbers are used up, it refills them with a linear recurrence. The recurrence has a period of 2^19937 − 1, and the output is **equidistributed**: in every window of 623 dimensions the values are spread evenly. The seed fills the first state word and the rest follow from it.

A fixed seed and the same sequence of calls to a standard engine such as `mt19937_64` reproduce its raw outputs. A distribution or `shuffle` can map those outputs differently across standard libraries. For a portable regression test, save the generated input as well as the seed.

For contest experiments a clock seed can vary the cases between runs. The tick period and actual resolution depend on the platform. A clock seed does not guarantee uniqueness or secrecy. Use these engines for simulations and testing.

**Check on the tiny example.** Two `mt19937_64` objects with seed 12345 have equal states, so their outputs are equal: "yes". Seed 54321 gives a different state and a different first output: "no". The modulo demonstration used a 32-bit generator for 300,000 draws: the values below 2^30 occur once in the first quarter of the range and again in the fourth quarter after `%`, so the measured share (0.501) is close to the theoretical one half.

### What it costs

| Operation | Cost |
|---|---|
| one `mt19937_64` call | about 1.5 ns here: 10^8 numbers in about 0.15 s |
| `uniform_int_distribution` call | a little more: 10^8 draws in about 0.19 s here |
| `shuffle` of n elements | n generator calls and n swaps |
| creating a generator | fills 624 words of state: 10^6 fresh `mt19937` objects took about 0.85 s here |
| `rand()` | cheap, but weak and narrow |

Create the generator once. Making a fresh `mt19937` inside a loop that runs 10^6 times costs most of a second.

### Example problem E1: the k-th smallest by random pivot

> **Problem.** You get n numbers and a number k with 1 ≤ k ≤ n. Print the k-th smallest of the numbers (counting from 1, with equal numbers counted separately).
>
> Limits: n up to 2·10^5, and the input may be sorted, reverse sorted, or all equal.

**Plan.**
1. Quickselect: pick a pivot, split the range into three groups (smaller, equal, larger), and keep only the group that holds the k-th number.
2. With a **random pivot**, the expected work is O(n) for every input. A first-element pivot would take O(n^2) on sorted input.
3. With many equal numbers, a two-way split makes no progress. The three-way split (the Dutch national flag) puts all copies of the pivot in the middle group, so the loop always shrinks.
4. The generator is seeded from the clock, so no test can aim at the pivot choice.

{{code: LNG-19/kth.teach.cpp region=solve}}

The loop keeps the invariant: the k-th smallest lies in `a[lo..hi]`. After the three-way split, positions `lt..gt` hold numbers equal to the pivot. If `k − 1` falls inside that block, the pivot is the answer. If it falls left of it, search the left part, and if right, the right part.

The program was checked against a brute-force program that sorts and takes the element at position k − 1, on 1,000 random small inputs and 7 hand-made inputs. The random inputs have up to 14 numbers in four kinds: three values only (many repeats), the whole range of ±10^9, increasing, and decreasing. The hand-made inputs cover n = 1, k = 1 and k = 3 in an unsorted triple, five equal numbers, alternating extremes, and sorted and reverse-sorted lists of six numbers. Since the pivot comes from the clock, each run takes different pivot choices, so the checks cover many random paths.

**Cost.** Expected O(n). For the median, the expected number of comparisons is about 2(1 + ln 2)n, roughly 3.4n, and it never exceeds 4n in expectation for any k. The worst case is O(n^2), but with random pivots its probability is astronomically small.

**Contest version.** `nth_element`, the library's own quickselect.

{{code: LNG-19/kth.contest.cpp region=snippet}}

It passed the same tests. `nth_element(first, nth, last)` puts the element that would be at position `nth` in sorted order there, with smaller or equal ones before it. It is O(n) on average and in practice runs faster than a hand-written version.

### Where the picture breaks

- **A book is fixed in print.** A generator is a formula. It keeps only 624 numbers of state, so the "book" is generated as you read it.
- **Seed width matters.** When you seed `mt19937` with one integer, only its low 32 bits determine the initial state. Seeds 1 and `2^32 + 1` therefore give the same raw sequence. Use the same engine and seeding method when replaying a test.
- **Opening the book twice at the same page is rare.** Two generators seeded in the same clock tick get the same numbers. Create one generator and share it.
- **The book hides nothing.** If an opponent sees 624 consecutive outputs, they know the rest. That is irrelevant when the output is never shown.

### Mistakes and misconceptions

> [!watch] Using rand() for big ranges
> `rand() % 1000000` on a platform with RAND_MAX of 32767 can only produce 32768 different values. Use `mt19937` and a distribution.

> [!watch] Forgetting to seed
> `mt19937 rng;` uses a fixed default seed. This is convenient for replaying a test. If each run is meant to explore new inputs, supply a different seed and record it.

> [!watch] A new generator inside a loop
> Creating a seeded generator on every call is slow and can repeat the same number when two seeds fall on one tick. Create it once.

> [!watch] A 32-bit generator for a 64-bit range
> `mt19937` returns 32-bit numbers. `rng() * rng()` or `(ll)rng() << 32 | rng()` is clumsy: use `mt19937_64`.

> [!watch] Using `%` with a large divisor
> A 32-bit generator has about 4.29 · 10^9 values. With `% 3000000000`, the numbers below 1.29 · 10^9 can arise in two ways, the others in one. So small numbers come twice as often. Use `uniform_int_distribution`, or a 64-bit generator, where the difference is tiny.

> [!watch] Calling `random_shuffle`
> It was removed in C++17, so the program does not compile on a judge with a newer setting. In addition it often used `rand()` with a fixed start, and everybody could compute the order. Write `shuffle(v.begin(), v.end(), rng)`.

> [!watch] A random submission that cannot be reproduced
> A failure can be difficult to reproduce if you discard the seed. Save the seed before generating cases and keep the exact failing input so you can replay it even after the generator changes.

### Check yourself

**1. Predict.**
`mt19937 a(5), b(5); cout << (a() == b());` What is printed?

<details class="answer">
<summary>Show answer</summary>

1. Both generators have the same seed, so they have the same state and give the same first number.

</details>

**2. Find the bug.**
`for (int i = 0; i < 100; ++i) { mt19937 rng(time(0)); cout << rng() % 6 + 1 << ' '; }` prints the same number for many of the hundred rolls. Why?

<details class="answer">
<summary>Show answer</summary>

A new generator is created inside the loop and seeded with `time(0)`, which changes only once per second. Every roll in that second gets the same seed and the same first number. Create the generator once, outside the loop.

</details>

**3. Choose.**
You need a random integer between 1 and 10^18. Which generator and which range tool?

<details class="answer">
<summary>Show answer</summary>

`mt19937_64` for 64-bit values and `uniform_int_distribution<long long>(1, 1000000000000000000LL)`. A 32-bit generator cannot reach that range.

</details>

**4. Why quickselect with a random pivot?**
Give the input on which the first-element pivot takes O(n^2) and say why the random pivot avoids it.

<details class="answer">
<summary>Show answer</summary>

A sorted list: each split removes one number. With a random pivot, every element is equally likely to be chosen, so on every input the expected split is balanced enough to give O(n) expected time. No input is bad for all pivot choices.

</details>

**5. Complexity.**
A shuffle of n = 10^6 numbers: how many generator calls and swaps?

<details class="answer">
<summary>Show answer</summary>

About n − 1 calls and n − 1 swaps: O(n) in all, a few milliseconds.

</details>

**6. Spot the bias.**
`mt19937 g; ... g() % 3000000000u` is used to pick a random index. What is wrong?

<details class="answer">
<summary>Show answer</summary>

`g()` returns values below 2^32 ≈ 4.29·10^9. After `% 3·10^9`, residues below about 1.29·10^9 occur twice as often as the rest, so the choice is not uniform. Use `uniform_int_distribution<unsigned>(0, 2999999999u)(g)`.

</details>

### Variants and extensions

- **Random tests for stress testing.** Seed the generator from the loop counter so that each test number reproduces its input.
- **Random hashing.** XOR a random 64-bit number into a hash before it is used for bucketing.
- **Random sampling.** To pick k distinct numbers from 0..n − 1, shuffle a list and take the first k, or use Floyd's algorithm.
- `uniform_real_distribution` **and** `bernoulli_distribution`. For real numbers and coin flips with a given probability.
- **Monte Carlo and randomised primality tests.** Miller–Rabin and Pollard rho use random bases and starting points.

### What to practise next

- **Drill 1:** write a generator program that prints a random permutation of 1 to n with a seed taken from the command line, and use it for a stress test.
- **Drill 2:** simulate 10^6 dice rolls and count how often each side comes up; compare with `rand() % 6 + 1` for a bias.
- **Drill 3:** replace a first-element pivot in quicksort by a random pivot and time both on a sorted array of 10^5 numbers.

### Quick recap

- A seeded generator gives the same list for the same seed: fixed seed to debug, clock seed to submit.
- `mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());` once, as a global.
- Use `uniform_int_distribution` for an exact range; `%` is biased unless the range is tiny compared with the generator's.
- `shuffle(first, last, rng)` replaces `random_shuffle`, and `rand()` is weak.
- A random pivot makes quicksort and quickselect O(n) or O(n log n) in expectation on every input.
- A new generator on every call is slow, and it can repeat itself.
