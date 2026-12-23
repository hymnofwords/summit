---
id: REF-01.010
title: "Random numbers and time measurement"
level: L3
book: TOUR
---

`<random>` and `<chrono>`, as far as contests need them. Lessons: [[LNG-19.09]], [[PRB-03.06]] and [[LNG-20.08]].

### Random numbers

A generator produces bits, a distribution shapes them.

`mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());`

| Wanted | Code |
|---|---|
| whole number from `a` to `b`, both included | `uniform_int_distribution<int>(a, b)(rng)` |
| decimal from `a` (included) to `b` (not) | `uniform_real_distribution<double>(a, b)(rng)` |
| bell curve | `normal_distribution<double>(mean, spread)(rng)` |
| shuffle | `shuffle(v.begin(), v.end(), rng)` |
| `k` different elements | `sample(v.begin(), v.end(), back_inserter(out), k, rng)` |
| yes with probability `p` | `bernoulli_distribution(p)(rng)` |

`mt19937` gives 32 bits per call, `mt19937_64` gives 64. Create it **once**, globally, and never inside a function that is called often.

**Why not `rand()`?** On some systems, `RAND_MAX` is only 32,767. Then `rand() % 1000000` never produces a value above 32,767. In addition, others can predict the sequence.

### A fixed or a changing start value?

- **Stress test:** fixed, given on the command line: `mt19937 rng(stoi(argv[1]));`. Then each failing case can be repeated. The standard fixes the sequence of `mt19937` exactly: with the start value 5489, the 10,000th number is 4,123,659,995 everywhere. The **distributions** are not fixed and may differ between compilers.
- **Contests with hacks:** changing, from the clock. Otherwise somebody can construct an input against your random choices.

### Worked example: a random tree

`for (int i = 2; i <= n; ++i) cout << uniform_int_distribution<int>(max(1, i - w), i - 1)(rng) << ' ' << i << '\n';`

For `w = n`, the parent is any earlier vertex: a shallow tree with a depth of about `ln n`. For `w = 1`, a path. For values in between, long thin trees. Such a generator with one parameter finds more mistakes than ten hand-made tests ([[CON-08]]).

### Measuring time

`auto t0 = chrono::steady_clock::now(); … double s = chrono::duration<double>(chrono::steady_clock::now() - t0).count();`

`steady_clock` never goes backwards. `system_clock` can jump when the clock is set.

**Units** are types: `chrono::milliseconds(1500)`, or with `using namespace chrono_literals;` short `1500ms`. `duration_cast<milliseconds>(d).count()` rounds towards 0. Adding seconds and milliseconds gives milliseconds, without any work on your side.

**Up to the time limit** (annealing, random restarts): look at the clock only every 256 steps, since the look itself costs some 20 to 50 nanoseconds:

`if ((step & 255) == 0 && elapsed() > 1.9) break;`

> [!watch] `rng() % n` with `n` close to 2^32
> The first remainders come up slightly more often. For `n = 10^6` and 32 bits, the difference is about 0.02 per cent. For tests, that does not matter; for proofs of probability, use the distribution.

> [!watch] `random_shuffle`
> Was removed in C++17. Use `shuffle` with an own generator.
