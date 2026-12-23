---
id: LNG-09.06
title: "Small testable helpers: is_prime, digit sum, gcd"
level: L1
hard: false
prereqs: ["LNG-09.01", "LNG-09.02", "LNG-09.03"]
cues: ["isPrime", "is_prime", "digitSum", "digit sum", "gcd", "Euclid algorithm", "std::gcd", "i <= x / i", "unit test with assert", "pure helper functions"]
---

> [!story] The prime checker that called 0, 1, 4, 9, and 25 prime
> A contestant needs `isPrime(x)` for a number-theory task. They remember "try dividing up to the square root" and write this 5-line helper. On `{0, 1, 2, 4, 9, 25}`, it answers `YES` for **all six** numbers — including `0`, `1`, `4`, `9`, and `25`!
>
> {{code: LNG-09/prime-bug.cpp region=bug}}

{{trace: LNG-09/prime-bug.run.md}}

Look at the **two** classic bugs packed into five lines:
1. For `0` and `1`, the loop `d = 2; d * d < x` never runs. The function returns `true`. Neither `0` nor `1` is prime!
2. For `4`, `9`, and `25`, strict `<` stops *before* the square root. At `d = 3`, `3 * 3 < 9` is false. It misses the factor of every prime square!
3. A third bug appears when the trial divisor is large enough. The square of 46,341 exceeds a signed 32-bit integer. With signed 64-bit arithmetic the first unsafe positive divisor is 3,037,000,500. For positive divisors, `d <= x / d` tests the bound without forming a square.

Every competitive programmer keeps a small bench of **pure helper functions**. The core three are `isPrime`, `digitSum`, and `myGcd` (or built-in `std::gcd`). Write each one cleanly once. Verify it on edge cases with `assert()`. Then compose them so `solve()` reads like plain English!

### The picture

> [!picture] A workbench of calibrated tiny gauges
> Imagine repairing a bicycle with three gauges on your workbench. You have a **tyre-pressure gauge** (`isPrime`), a **chain-wear ruler** (`digitSum`), and a **torque wrench** (`myGcd`). Before trusting any repair, check each gauge once on a known standard weight (`assert(...)`). Once proven reliable, snap it straight onto the job and read the answer.
>
> | On the workbench | In contest code |
> |---|---|
> | One tiny gauge doing one single job | Pure helper (`isPrime`, `digitSum`, `myGcd`) |
> | Testing each gauge on known standard weights | `assert(...)` checks in a small local test harness (`helper-assert.cpp`) |
> | Checking `0`, `1`, `2`, squares, and `10^9 + 7` | Boundary tests that catch `<` vs `<=` and overflow |
> | Reading `solve()` without decoding math loops | Calling `if (isPrime(digitSum(x))) ...` |

![Diagram showing solve() calling three independent pure helper functions isPrime(x), digitSum(x), and myGcd(a, b), each checked with assert unit tests.](img/helpers.svg)

Look at `img/helpers.svg`. Every helper takes clean values in, returns a clean value out, never touches `cin` or `cout`, and never mutates any global variable.

### Helper 1 · `isPrime(long long x)` (overflow-safe)

Handle `x < 2`, `x == 2`, and even numbers first. Then test **only odd** divisors `d = 3, 5, 7, ...` using `d <= x / d`:

{{code: LNG-09/primes.teach.cpp region=prime}}

On `primes.in` (`1, 2, 9, 17, 25, 1000000007`):

{{trace: LNG-09/primes.run.md}}

Why write `d <= x / d` instead of `d * d <= x`? Because `x / d` **can never overflow**, even at `x = LLONG_MAX` (`9 * 10^18`). For positive integers, `d <= floor(x / d)` holds if and only if $d^2 \le x$.

Trace `isPrime` on `25` (composite prime square) and `29` (prime):

| `x` | Fast checks (`< 2`, `== 2`, even) | Odd `d` checked (`d <= x / d`) | Result |
|---:|---|---|---|
| `25` | pass all three | `d = 3` (`3 <= 8`, `25 % 3 = 1`), `d = 5` (`5 <= 5`, `25 % 5 = 0` → **stop!**) | `false` |
| `29` | pass all three | `d = 3` (`3 <= 9`, rem `2`), `d = 5` (`5 <= 5`, rem `4`), next `d = 7` (`7 <= 4` false) | `true` |

Look at `d = 5` for `x = 25`. Under strict `<`, the loop would skip `d = 5` and wrongly return `true`. Under `<=`, it catches `25 % 5 == 0` right on the boundary.

Look at the compact contest version (same exact logic):

{{code: LNG-09/primes.contest.cpp region=prime}}

Both versions matched an independent `sqrt`-corrected oracle. Tests covered 1,000 random queries and 3 edge bundles: `-7, 0, 1, 2, 3, 4`; prime squares `9, 25, 49, 999983² = 999966000289`; and large primes `10^9 + 7, 10^9 + 9`.

*(Need to test **millions** of numbers up to `10^6`? Switch to the Sieve of Eratosthenes in `MTH-01` / `NT-02`. It answers each query in `O(1)`. For single numbers up to `10^12`, `isPrime` takes ~`10^6` steps — a couple of milliseconds.)*

### Helpers 2 & 3 · `digitSum(long long x)` and `myGcd(long long a, long long b)`

Both helpers convert negatives safely into `unsigned long long` (`0ULL - (unsigned long long)x`). That avoids signed overflow even at `LLONG_MIN`:

{{code: LNG-09/numhelp.teach.cpp region=helpers}}

Trace `digitSum(-1203)` step by step:

| Step | `mag` before | `mag % 10` | `s` after | `mag / 10` |
|---:|---:|---:|---:|---:|
| start | `1203` | — | `0` | — |
| 1 | `1203` | `3` | `3` | `120` |
| 2 | `120` | `0` | `3` | `12` |
| 3 | `12` | `2` | `5` | `1` |
| 4 | `1` | `1` | `6` | `0` (stop) |

> [!pause] Trace `myGcd(18, 30)` step by step
> What remainder `r = a % b` appears at each step? How many steps does Euclid's loop take before `b` hits `0`?

{{trace: LNG-09/gcd.trace.md}}

And on `numhelp.in`:

{{trace: LNG-09/numhelp.run.md}}

In **C++17 and C++20**, `<numeric>` (inside `<bits/stdc++.h>`) provides `std::gcd(a, b)` and `std::lcm(a, b)`. `numhelp.contest.cpp` keeps `digitSum` and reuses `std::gcd`. It matches `myGcd` on every input, including `0 0 → 0`, `0 12 → 12`, and `-18 24 → 6`:

{{code: LNG-09/numhelp.contest.cpp region=helpers}}

Both versions matched across 1,000 random pairs (up to `±10^12`) and 3 edge bundles. The oracle used string-digit parsing and `std::gcd`. (`MC` §7.3 shows the **recursive** form of Euclid's `gcd` [[book:MC:111|(MC, pp. 99–101)]]. Full recursion comes in `LNG-16`.)

### Four quick `gcd` facts worth keeping

- `gcd(a, 0) = |a|` and `gcd(0, 0) = 0`.
- Order never matters: `gcd(a, b) = gcd(b, a)`.
- Chain three or more numbers cleanly: `gcd(a, b, c) = gcd(gcd(a, b), c)`.
- For nonnegative inputs, return zero if either input is zero. Otherwise divide by the GCD first. Check that the resulting product fits the return type.

*(Two numbers `a` and `b` are called **coprime** when `gcd(a, b) == 1`. Watch `gcd(0, 1) == 1` and `gcd(0, 5) == 5`!)*

> [!why] Why Euclid's `while (b != 0)` loop terminates fast and finds the exact gcd
> Let $g$ be any common divisor of $a$ and $b$. Write $a = q b + r$ where $r = a \bmod b$ ($0 \le r < b$).
>
> - Since $g \mid a$ and $g \mid b$, $g$ also divides $a - q b = r$.
> - Conversely, any common divisor of $b$ and $r$ also divides $q b + r = a$.
> - So the set of common divisors of $(a, b)$ equals the set of common divisors of $(b, r)$ — their **greatest** common divisor never changes: $\gcd(a, b) = \gcd(b, a \bmod b)$!
> - When $b = 0$, every positive integer divides $0$, so the largest divisor of both $a$ and $0$ is $|a|$!
> - **Speed:** every **two** steps, $b$ shrinks by at least a factor of $2$. Even for $a, b = 10^{18}$, Euclid's loop finishes in at most ~90 steps (under 1 microsecond!).

### Composing all three helpers in one clean `solve()`

Look how readable a full problem becomes when `isPrime`, `digitSum`, and `myGcd` live above `main()`. Suppose a problem asks: *"Given `q` numbers and a target `t`, count how many have a prime digit sum AND are coprime with `t`."*

{{code: LNG-09/snippets.cpp region=countvalid}}

Read that `if` line aloud: *"if `isPrime(digitSum(x))` and `myGcd(x, target) == 1`."* It reads like the problem statement itself! Even better:
- If `countValid` returns a wrong answer, you test `isPrime`, `digitSum`, and `myGcd` separately in five seconds.
- Notice `a` is passed by `const vector<long long>&` ([[LNG-09.02]]), so zero elements are copied.
- Notice `cnt` is local ([[LNG-09.03]]), so calling `countValid` across `t` test cases never leaks counts.
- Notice every loop bound (`d <= x / d`, `mag > 0`, `ub != 0`) avoids division by zero, negative remainders, and overflow!

### Checking `isPrime` boundary values before trusting it

Whenever you write `isPrime` from scratch during a contest, run these six numbers through it mentally (or via `assert`):

| Test input | Expected | Bug caught if wrong |
|---:|---|---|
| `-5` or `0` | `false` | Missing `x < 2` check |
| `1` | `false` | Missing `x < 2` check (`1` is **not** prime!) |
| `2` | `true` | Checking `x % 2 == 0` before `x == 2` |
| `4` or `9` or `25` | `false` | Using strict `d < x / d` instead of `d <= x / d` |
| `29` or `1000000007` | `true` | Stopping too early or `d += 2` skipping an odd factor |
| `999966000289` (`999983^2`) | `false` | `int` overflow in `d * d <= x` |

Those six checks take ten seconds and rule out every classic beginner primality bug.

### Bonus helper: `sumOfDivisors` vs `isPrime` (why factoring stops at $\sqrt{x}$)

Suppose you want to **count** all positive divisors of `x` (`1 <= x <= 10^12`). Reuse the exact same `d <= x / d` loop boundary from `isPrime`!

{{code: LNG-09/snippets.cpp region=countdiv}}

Check how every line stays bug-free:
- If `x = 12`: `d = 1` counts `(1, 12)`, `d = 2` counts `(2, 6)`, `d = 3` counts `(3, 4)` → `6` divisors.
- If `x = 9`: `d = 1` counts `(1, 9)`, `d = 3` has `d == x / d` (`3 == 3`), so it counts `3` **once**, not twice → `3` divisors.
- Every divisor `d > sqrt(x)` pairs with a smaller partner `x / d < sqrt(x)`, so stopping at `d <= x / d` visits every pair once in $O(\sqrt{x})$ time.

Notice how one tiny, trusted mental model (`d <= x / d` + checking `d != x / d` for perfect squares) unlocks both `isPrime` and divisor counting in L1 and `MTH-01`!

### Why we test helpers **before** wiring them into `main()`

When a whole program fails a sample test, the bug could sit in input parsing, a helper formula, a loop bound, or output formatting. Checking `isPrime`, `digitSum`, and `myGcd` directly with `assert()` removes three whole suspects in one second. Keep your tested helpers in a tiny personal snippet note (`~/cp/snippets`, see `LNG-02.05`), so you never rewrite them from guesswork under contest pressure. If a test fails later, you know right away where *not* to look!

### Testing each helper with `assert()`

Before combining helpers inside `solve()`, drop a 5-line `assert` check covering every edge input (as `MC` Takeaway 7.3 #1 recommends for explicit preconditions [[book:MC:112|(MC, p. 100)]]):

{{code: LNG-09/helper-assert.cpp region=tests}}

{{trace: LNG-09/helper-assert.run.md}}

If you accidentally slip a `<` where `<=` belongs in `isPrime`, `assert(!isPrime(9))` halts immediately on line 37 before you ever waste a submission!

### What it costs

| Helper | Time complexity | Worst input | Steps |
|---|---|---:|---:|
| `isPrime(x)` | $O(\sqrt{x})$ | `x = 10^12` | `5 * 10^5` odd checks (~1 ms) |
| `digitSum(x)` | $O(\log_{10} x)$ | `x = 10^18` | `19` loop steps (~10 ns) |
| `myGcd(a, b)` / `std::gcd` | $O(\log(\min(a, b)))$ | `a, b = 10^18` | `≤ 90` modulo steps (< 1 µs) |

All three use $O(1)$ **extra memory** — only two or three local integers.

### Where the picture breaks

- **A real workshop gauge wears out slowly over years.** A tested pure helper never drifts. Once proven on its domain (`x <= 10^12`), it stays exact forever.
- **One gauge handles every bolt size.** `isPrime(x)` runs effortlessly at `10^9 + 7`. Yet calling it `10^6` times on `10^6` hits TLE (`10^6 * 10^3 = 10^9` steps). Switch to a Sieve (`MTH-01`).
- **Two gauges can pass 100 bolts and miss one weird shape.** Checking `assert(isPrime(17))` misses `1`, `2`, and `25`. Always test `0`, `1`, `2`, a prime square, and a max-range value!

### Seven small failures

> [!watch] Forgetting `x < 2` in `isPrime(x)`
> In `prime-bug.cpp`, `isPrime(0)` and `isPrime(1)` skipped the loop and returned `true`. Always open with `if (x < 2) return false;`.

> [!watch] Using `d * d < x` instead of `d <= x / d`
> For 49, a strict inequality skips the divisor 7. Use `d <= x / d` for positive `d` to include the square root without risking overflow.

> [!watch] Returning `false` for `x == 2` via `if (x % 2 == 0) return false;`
> Putting the even shortcut *before* checking `x == 2` calls the only even prime composite! Write `if (x % 2 == 0) return x == 2;`.

> [!watch] Forgetting negative inputs in `digitSum(-905)`
> In C++, `-905 % 10` equals `-5`, making a naive loop return `-14` instead of `14`! Convert magnitude with `unsigned long long` first.

> [!watch] Dividing by zero in `myGcd(a, 0)`
> Evaluating `a % b` when `b == 0` has undefined behaviour. Check `while (ub != 0)` before computing the remainder. This also gives the right result immediately for `gcd(8, 0)`.

> [!watch] Confusing `std::gcd` availability in older standards
> `std::gcd` requires **C++17** or newer (which Summit uses: `-std=c++20`). On older judges, keep your 5-line `myGcd` ready.

> [!watch] Checking `digitSum` on `0` with a buggy `while (x)` branch
> That one actually **works** — `while (0 > 0)` skips cleanly and returns `s = 0`! (Only if you expected `1` digit rather than sum `0` do you need a special `if (x == 0)` case — contrast `LNG-07.02`!)

### Check yourself

**1. On** `{0, 1, 2, 4, 9, 25}`, **what does** `prime-bug.cpp` **print, and which answers are wrong?**

<details class="answer">
<summary>Notice both `x < 2` and `d * d < x` fail on squares</summary>

`prime-bug.cpp` prints `0:YES 1:YES 2:YES 4:YES 9:YES 25:YES` — every single input except `2` is wrong! Both `0` and `1` skip the loop. And `2 * 2 < 4`, `3 * 3 < 9`, and `5 * 5 < 25` are all false under strict `<`!

</details>

**2. Trace** `myGcd(18, 30)` **by hand until** `b == 0`.

<details class="answer">
<summary>Replace `(a, b)` with `(b, a % b)` each round</summary>

`(18, 30)` → `(30, 18)` → `(18, 12)` → `(12, 6)` → `(6, 0)`. Returns `6` in 4 steps!

</details>

**3. Why is** `d <= x / d` **strictly safer than** `d * d <= x` **for** `long long x`?

<details class="answer">
<summary>Plug in `x = 9 * 10^18` and `d = 3.1 * 10^9`</summary>

For `x = LLONG_MAX`, compare the bounds at `d = 3037000500`. The mathematical square is 9,223,372,037,000,250,000, which exceeds `LLONG_MAX`. Signed overflow has undefined behaviour. Integer division gives `x / d = 3037000499`, so the safe test stops. For `x <= 10^18`, even the first divisor just beyond the square root fits safely when squared in signed 64-bit arithmetic.

</details>

**4. What does** `digitSum(-1203)` **return in** `numhelp.teach.cpp`, **and why doesn't** `-1203 % 10 == -3` **break it?**

<details class="answer">
<summary>Check line 6 before the `while` loop starts</summary>

It returns `6`. Line 6 converts `-1203` to unsigned magnitude `1203`, so every `% 10` is non-negative (`3 + 0 + 2 + 1 = 6`).

</details>

**5. You write** `if (isPrime(digitSum(x)) && myGcd(x, 12) == 1)` **for** `x = 29`. **Evaluate it.**

<details class="answer">
<summary>Compute each helper independently first</summary>

`digitSum(29) = 11`, and `isPrime(11)` is `true`. `myGcd(29, 12) = 1`. Both are `true`, so the whole condition evaluates to `true`.

</details>

**6. How many loop iterations does** `isPrime(1000000007)` **run in** `primes.teach.cpp`?

<details class="answer">
<summary>Divide `sqrt(10^9 + 7) ≈ 31622` by `2` for odd divisors only</summary>

The odd candidates start at 3 and end at 31,621. Their count is `(31621 - 3) / 2 + 1 = 15810`. Testing divisibility by 2 separately adds one more check.

</details>

### Change one thing

Suppose both inputs are positive and at most `10^9`. Their product is at most `10^18`, so even multiplying first would fit in signed 64-bit arithmetic. How can we keep the helper useful for larger numbers when the final LCM still fits?

**Divide BEFORE multiplying:**
{{code: LNG-09/snippets.cpp region=mylcm}}
Try `a = b = 10^10`. Multiplying first needs `10^20`, but dividing by the GCD first gives `1 * 10^10`. For positive inputs, test `a / g > LLONG_MAX / b` before multiplying if the task gives no guarantee that the answer fits. The helper above assumes it fits.
