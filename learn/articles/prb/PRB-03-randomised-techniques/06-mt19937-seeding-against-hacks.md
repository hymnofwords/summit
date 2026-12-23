---
id: PRB-03.06
title: "mt19937 seeding against hacks"
level: L6
hard: true
prereqs: [PRB-03.05]
cues: ["mt19937", "seed from the clock", "hacked solution", "anti-hash test", "unordered_map time limit", "custom hash", "splitmix64"]
---

> [!story] The hack at minute fifty
> Your solution passes every pretest. During the challenge phase, someone reads your code, sees `mt19937 rng(12345)`, and builds the one input your "random" choices handle worst. Your program runs for seconds and fails.
>
> The dice were not dice. They were a printed list, and your opponent had a copy.

A computer generator is a deterministic machine. This lesson is about what that means, how to seed it, and how to protect a hash map in the same way.

### The picture: the book of random digits

> [!picture] The page number is the seed
> Earlier, a generator was pictured as a thick book of random digits, and the seed as the page you open at. Opened at a page everyone knows, the book has no secrets. Opened at a page chosen by the clock, nobody can read ahead before you do.
>
> | In the book | In the program |
> |---|---|
> | the book | the generator `std::mt19937` |
> | the page number | the seed |
> | reading on | calling `rng()` again |
> | a published page number | a constant seed in the source |
> | the clock choosing | a time-based seed |

**Where the picture breaks.** A real book was printed once. The generator writes the next page as you read, from its own state, so anyone who learns enough of your output learns the state. The book analogy makes it look safe to show pages. It is not.

> [!picture] The dealer's habit
> A second picture: a player at a card table whose "shuffle" is always the same sequence of cuts. Watch a few hands and you know every later deal.
>
> | At the table | In the program |
> |---|---|
> | the dealer's habit | a fixed seed |
> | the watcher | the person writing hack tests |
> | shuffling by a new habit each night | seeding from the clock |

**Where this picture breaks.** A dealer's habits drift. A program's do not, down to the last bit.

### The idea in plain words

The same seed gives the same numbers, on every run and every machine that implements the standard. So choose a seed your opponent cannot guess, such as the current time in nanoseconds. Do the same for hash maps, by mixing a secret salt into every key.

### A tiny example by hand

The table prints the first outputs for four generators.

{{trace: PRB-03/06.trace.md}}

The two columns for seed 1 match exactly. The default seed is 5489, so the left column is what every `std::mt19937` without arguments produces. The C++ standard even fixes the 10000th value, so two different compilers agree.

![Equal seeds give equal streams; a clock seed cannot be guessed in advance.](img/06.svg)

> [!pause] Predict
> A program seeds `mt19937` with `12345`. Can an opponent predict the pivot your quickselect picks at step 3?
>
> <details class="answer">
> <summary>Yes</summary>
>
> They run the same generator with the same seed and read off the third value. The same is true for a default-constructed generator.
>
> </details>

### The precise version

A contest setup looks like this.

```text
std::mt19937_64 rng(std::chrono::steady_clock::now().time_since_epoch().count());
```

For a number in a range, use `std::uniform_int_distribution<int> draw(lo, hi)` and call `draw(rng)`. For shuffling, `std::shuffle(v.begin(), v.end(), rng)`.

Two warnings about the standard library.

- The **generator** `mt19937` produces the same numbers everywhere. The **distributions** such as `uniform_int_distribution` may differ between compilers. If you need to reproduce a test across machines, build your own range from raw bits with rejection, using the function below from [[PRB-03.05]]. Its source of bits can be `[&] { return int(rng() & 1); }`.
- `rand()` is older. On some systems it only returns values below 32768, and then `rand() % 10000` is uneven. The second table shows it: 2768 of the residues appear four times and the rest three times. Some residues are a third more likely.

{{code: PRB-03/lasvegas.hpp region=uniform}}

`std::random_device` is meant to give true randomness, but the standard allows it to be deterministic. Mixing the clock is the habit that works everywhere.

**For testing**, print the seed. A failing random test is useless if you cannot rebuild it. Stress scripts pass the seed as an argument.

### Why it works

> [!why] An opponent must choose the input before your seed exists
> If the input is fixed first, then your random choices are independent of it, and every bound of the earlier lessons applies.

The proofs of [[PRB-03.02]] and [[PRB-03.03]] assume the input does not depend on your random numbers. A clock seed makes that true: the hack input is written before you run. With a known seed, the assumption fails, and nothing in the proof survives. The opponent is no longer unlucky; they choose the worst case.

Time in nanoseconds is not a secret in the strict sense. A very patient attacker could guess a range of clock values. That is why this is a contest defence, never a password scheme.

### The same attack on hash maps

`std::unordered_map` puts a key in bucket `hash(key) % bucket_count`. For integers, common compilers use the key itself as its hash. So keys that are multiples of the bucket count all land in one bucket. The map then searches a chain of length $n$ for every operation.

A measured run on this machine, with GCC 15:

| Keys inserted | Time |
|---|---:|
| 1, 2, 3, ... | 0.0015 s |
| multiples of 42043 | 1.71 s |
| the same multiples, salted hash | 0.0041 s |

The bucket count after 40,000 inserts was 42,043, and the longest hostile chain held all 40,000 keys. The hostile run was about a thousand times slower. Real times differ by machine; the shape does not.

The cure is a hash an input writer cannot predict.

{{code: PRB-03/safehash.hpp region=hash}}

The function `mix` is the finaliser of **splitmix64**. It scrambles the bits so that nearby inputs give unrelated outputs. Adding the clock-based `salt` makes each run use a different scramble. The hack input has to hit a bucket that moves every run.

`std::map` is another cure: a balanced tree has no buckets and no bad inputs. It costs $O(\log n)$ per operation, which is often fine.

### What it costs

The salted hash adds a few shifts and multiplications per access. That is far cheaper than one cache miss. A `reserve` call before the loop avoids repeated rehashing.

> [!pause] Recap
> Seeds protect your choices; salted hashes protect your tables. A problem asks you to count equal values among $2 \cdot 10^5$ integers. Which two defences are free?
>
> <details class="answer">
> <summary>Sort, or salt</summary>
>
> Sorting and counting runs is deterministic. A salted `unordered_map` with `reserve` is nearly as short.
>
> </details>

### Example problem E1: the hidden weakness of a pivot

> A library routine uses quickselect with the middle element as pivot. It is fast on random data and on sorted data. Explain why a hacker is not stopped.

The rule is deterministic: given the array, every pivot follows. A hacker can simulate the routine while choosing values, forcing each chosen pivot to be the smallest of what remains. The only defence is a choice the hacker cannot simulate, which is a random pivot with a clock seed.

This is the general test for any trick: **"can the input writer compute my next step?"** If yes, it is only a habit, not randomness.

### Example problem E2: reproducing a failure

> Your stress test fails on one of 10,000 random runs, and the next run passes. What do you change?

Take the seed from the command line and print it on failure. The generator then produces the same test again. Inside your solution, keep the clock seed, but for debugging use a fixed seed in a local build. Keep the two builds apart so the fixed seed never reaches the judge.

### A warning from the other side

Because the generator's next outputs follow from its state, anyone who sees enough of them can rebuild it. A small program took 624 consecutive 32-bit outputs, reversed the output scrambling, and predicted the next 100,000 values with no mistake. So `mt19937` is for algorithms and tests, and never for passwords, tokens or lotteries. [[book:ADM:207|ADM §6.10 (p. 192)]] makes the same point about simpler generators.

### A short checklist before you submit

1. One generator, created once, outside every loop and function that is called often.
2. Seeded from a clock, not from a literal number.
3. Ranges drawn with a distribution or by rejection, never with `rand() % n` on large `n`.
4. No unsalted `unordered_map` or `unordered_set` on keys that come from the input.
5. Fingerprints of 64 bits, with random tickets or a random base.
6. A way to print the seed in your local testing build.

Each line costs a minute to write. A failed hack or a time limit on one hidden test costs far more.

**A test for yourself.** Write down the first output of your generator, submit nothing, and run the program ten times. If the number is always the same, your seed is fixed, and so is the attack. If two runs within one second give the same number, your clock only counts seconds. Use the high-resolution clock then.

### Where the picture breaks

The book picture suggests secrecy lasts while nobody sees the page number. Output also leaks the state. And a program that draws only one random number per run, such as a single hash salt, is safe against input writers but not against anyone who can watch many runs.

### Mistakes and misconceptions

> [!watch] A fixed seed
> `mt19937 rng(42)` gives the same list to everybody. Whoever reads your code can compute your pivots or hashes in advance and build an input against them. Take the clock, `chrono::steady_clock::now()`, as the seed.

> [!watch] `rand()` for large ranges
> On some systems `rand()` ends at 32767. For an array of 100,000 entries, `rand() % n` never reaches the last two thirds. A pivot or a shuffle then looks random and is not. Use `mt19937` with `uniform_int_distribution`.

> [!watch] A new start inside the loop
> The clock often shows the same value for thousands of calls. If the generator is created anew each time, it returns the same first number again and again, and your "random" pivots are all equal. Create it once, outside.

> [!watch] Relying on `rng() % n` for large `n`
> For a 32-bit generator and `n` near a billion, the bias is large. Use a distribution.

> [!watch] Expecting the same shuffle on every compiler
> You note "with the start value 7 the 3 comes first" and build a test on it. On another system `shuffle` uses the numbers differently, and the test fails. Only the raw numbers of `mt19937` are fixed by the standard.

> [!watch] Trusting `unordered_map` against prepared input
> The usual hash of an integer is the integer itself, taken modulo the number of buckets. An opponent sends multiples of that number, all keys fall into one bucket, and 10^5 insertions take 5 · 10^9 steps. Mix a random salt into the key, or use `map`.

> [!watch] `mt19937` for passwords or keys
> After 624 outputs its whole state can be computed, and with it all later numbers. For contest programs that does not matter. For anything secret use the random source of the operating system.

### Check yourself

**1. Predict.** Two programs both write `mt19937 rng(7)`. Will they produce the same first value?

<details class="answer">
<summary>Same seed, same stream</summary>

Yes. The standard fixes the numbers of `mt19937` for each start value, so every compiler gives the same sequence.

</details>

**2. Explain.** Why does adding a clock value to the key defeat an anti-hash test?

<details class="answer">
<summary>The bucket moves</summary>

The input writer cannot know the salt, so cannot pick keys that share a bucket.

</details>

**3. True or false.** `uniform_int_distribution` gives identical results on every compiler.

<details class="answer">
<summary>Only the engine is fixed</summary>

False. The standard fixes the numbers of the engine, but not how the distribution turns them into a range. Another library may discard or combine them differently.

</details>

**4. Compute.** With `RAND_MAX` 32767, how often does residue 5000 appear in `r % 10000`?

<details class="answer">
<summary>Count the values</summary>

Three times: 5000, 15000 and 25000.

</details>

**5. Find the bug.** A generator is created inside the recursive function with a clock seed.

<details class="answer">
<summary>It is created each call</summary>

That costs a large state setup per call and may repeat seeds. Make one global generator.

</details>

**6. What changes if** your program is judged offline, with no hack phase?

<details class="answer">
<summary>Less risk, same habit</summary>

Test data may still contain anti-hash cases made against common code. The clock seed costs nothing.

</details>

**7. Which tool** fits: unpredictable test numbers, or an encryption key?

<details class="answer">
<summary>Only the first</summary>

`mt19937` is for the first. A key needs a cryptographic generator from a proper library.

</details>

### Change one thing

Replace the clock with the address of a local variable as the salt. On systems that place memory at random addresses, the value differs between runs. On others it can be the same every time. Print both on your machine a few times before relying on either; the clock is the safer habit.
