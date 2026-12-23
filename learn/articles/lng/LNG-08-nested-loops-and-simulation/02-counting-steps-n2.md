---
id: LNG-08.02
title: "Counting steps (n²)"
level: L1
hard: false
prereqs: ["LNG-08.01", "LNG-04.03"]
cues: ["counting steps", "n squared", "time limit 10^8 operations per second", "nested loop too slow", "TLE", "triangular loop n(n-1)/2", "harmonic loop n log n", "j += i", "i * j <= n break", "n*(n-1)/2 int overflow", "sum of n^2 across t test cases", "triple loop n^3"]
---

> [!story] Five billion pairs overflow before the judge even times out
> A contestant wants to print how many distinct pairs `(i, j)` exist in an array of `n = 100000` elements. They write `n * (n - 1) / 2` using `int`. Before thinking about whether a loop over all those pairs would finish inside 1 second, they run this two-line check:
>
> {{code: LNG-08/pair-overflow.cpp region=bug}}

{{trace: LNG-08/pair-overflow.run.md}}

The true number of pairs is `4,999,950,000` — almost **five billion**. Two things go wrong at once:
1. `n * (n - 1)` reaches $10^{10}$. That overflows a 32-bit `int` (limit `2.1 * 10^9`, [[LNG-04.02]]) and prints garbage!
2. Even with `long long`, a nested loop running `5 * 10^9` times takes **tens of seconds**. Typical judges stop at **1 second** (`Time Limit Exceeded`, [[CON-01.05]]).

This section teaches one fast pre-coding habit. Count how many times the innermost line runs. Compare that number to `10^8` per second. Then check whether changing the loop shape actually changes the verdict.

*(Formal Big-O notation comes later in `CPX-01`. Here we stay concrete with real step counts.)*

### The picture

> [!picture] Tiling a patio
> Imagine laying square paving tiles across a patio of side `n`. Each tile takes the same small effort to place. Doubling `n` does not double the tiles — it multiplies the patio area by **four**. Cutting the patio diagonally in half still leaves half of a huge patio. By contrast, laying a row of width `n`, then `n/2`, then `n/3`… shrinks so fast that even `n = 100000` barely fills a driveway.
>
> | Tiling a patio | Counting nested-loop steps |
> |---|---|
> | One paving tile laid down | One run of the innermost loop body |
> | Square patio (`n` rows of `n` tiles) | Two full loops `j = 0..n-1` (`n²` steps) |
> | Half-patio triangle (diagonal cut) | Pair loop `j = i+1..n-1` (`n(n-1)/2` steps) |
> | Narrowing rows `n, n/2, n/3, ...` | Harmonic loop `j = i; j <= n; j += i` (~`n ln n` steps) |
> | Your 1-second timer (~10⁸ simple tiles/sec) | Typical judge time limit ([[CON-01.04]]) |
> | Switching from light tiles to heavy stone slabs | Expensive work inside the loop (printing, division, string copies) |

![Three bar shapes showing work per outer iteration i for n = 8. A square loop j = 0..n-1 does 8 steps on every row (64 total). A triangular loop j = i+1..n-1 shrinks linearly (28 total). A harmonic loop j = i, 2i, 3i... up to n shrinks like n/i (20 total).](img/steps.svg)

For `n = 100000`, the square loop visits 10,000,000,000 pairs. Starting at `j = i + 1` visits `n(n-1)/2 = 4,999,950,000`. The harmonic loop visits exactly 1,166,750 positions because the row for step `i` contains `floor(n/i)` multiples. Halving a quadratic loop still leaves over 4,000 times as many visits as the harmonic loop.

### The `10^8` planning rule

On typical judges, C++ compiled with `-O2` runs roughly `10^8` simple integer operations per second. Multiply the loop limits together *before* writing code:

{{trace: LNG-08/steps.trace.md}}

Read the last two rows of `steps.trace.md` carefully. Then keep this pocket table in your head:

| Loop shape | Step count | Largest comfortable `n` for 1 second |
|---|---|---:|
| Single loop | `n` | ~`10^7` (input size usually limits to ~`10^6`) |
| Harmonic (`j += i`) | ~`n ln n` | ~`5 * 10^5` to `10^6` |
| Pair / square (`j = i + 1` or `j = 0`) | `n(n - 1)/2` or `n²` | ~`5,000` (maybe `10,000` for tiny bodies) |
| Triple loop (`i, j, k`) | `n³` | ~`300` to `400` (`500³ = 1.25 * 10^8` is tight!) |

And check the **multi-test-case** trap (`t` test cases in one file, [[LNG-03.03]]):
- If the statement says *"t <= 10^4, n <= 10^3"* with **no** sum limit, `t * n²` reaches `10^10`. That hits **TLE**.
- If the statement says *"the sum of n² over all test cases does not exceed 10^6"*, total inner-loop work is capped at `10^6`. That is **fast**.

Always read the *"over all test cases"* sentence in the Input section!

### Example 1 · Counting pairs with `i * j <= n`

**The task.** Read an integer `n` (`1 <= n <= 10^5`). Count how many ordered pairs of positive integers `(i, j)` satisfy `i * j <= n`. This also equals the sum of divisor counts from `1` to `n`.

A naive double loop tries every `i` from `1` to `n` and every `j` from `1` to `n`. For `n = 10^5`, that is `n² = 10^10` steps — way too slow.

Make **one** observation for a fixed `i`. As `j` grows (`1, 2, 3, ...`), the product `i * j` only grows. The instant `1LL * i * j > n`, no larger `j` can work either. So `break` out of the inner loop:

{{code: LNG-08/divcount.teach.cpp region=divcount}}

> [!pause] How many times does the inner loop actually run?
> Fix `i = 1`, `i = 2`, `i = 3`, `i = 4` when `n = 8`. How many `j` values pass `i * j <= 8` for each `i`? Add them up!

For `n = 8`, `i = 1` passes `8` times. `i = 2` passes `4` times. `i = 3` and `i = 4` each pass `2` times. `i = 5..8` each pass `1` time. Total: `8 + 4 + 2 + 2 + 1 + 1 + 1 + 1 = 20`. That matches the green bars in `img/steps.svg`.

The contest version writes that same loop by jumping `j` in multiples of `i`:

{{code: LNG-08/divcount.contest.cpp region=divcount}}

There is no multiplication `i * j` inside the loop at all — only `j += i`. That avoids `int` overflow on `i * j` completely!

> [!why] Why the harmonic loop runs only about `n ln n` steps (not `n²`)
> For each `i` from `1` to `n`, the inner loop visits `i, 2i, 3i, ..., floor(n / i) * i`. That is $\lfloor n / i \rfloor$ iterations.
>
> - Summing over all `i` gives $\sum_{i=1}^{n} \lfloor n / i \rfloor \le n \left(1 + \frac{1}{2} + \frac{1}{3} + \dots + \frac{1}{n}\right)$.
> - The sum $1 + \frac{1}{2} + \dots + \frac{1}{n}$ is the $n$-th **harmonic number** $H_n$. It grows like $\ln n + 0.577$.
> - Check `n = 100000`: $\ln(100000) \approx 11.51$, so $100000 \times (\ln(100000) + 0.577) \approx 1,209,000$. The measured count in `steps.trace.md` is `1,166,750`. The full square loop makes about `10^10 / 1,166,750 ≈ 8,571` times as many visits. The difference from the harmonic estimate comes from rounding each row length down.
>
> Notice one subtle bug in `divcount.teach.cpp`. It writes `1LL * i * j > n`, not `i * j > n`. At `i = 50000, j = 50000`, `int` multiplication overflows to `-1794967296`. That is less than `n`, so `break` never fires! Use `1LL *` whenever you multiply two loop indices.
>
> Across 1,000 random values of `n` and 7 edge cases, both `divcount.teach.cpp` and `divcount.contest.cpp` matched the single-loop formula `sum += n / i`.

### Example 2 · Counting pairs with a target sum

**The task.** Read `n` (`1 <= n <= 5000`) and a target `target`, then `n` integers `a[0]..a[n - 1]` (each between `-10^9` and `10^9`). Count distinct pairs `(i, j)` with `0 <= i < j < n` such that `a[i] + a[j] == target`.

First, check the step budget **before** coding:
- Maximum `n = 5000`.
- Distinct pairs = $5000 \times 4999 / 2 = 12,497,500$ (about `1.25 * 10^7`).
- Compared to `10^8` operations/sec, `1.25 * 10^7` simple additions and comparisons finish in a fraction of a second!
- Check types: `a[i]` can be `10^9`, so `a[i] + a[j]` reaches `2 * 10^9` (safe for `int` at `10^9`, yet `long long` protects you if limits double or `target` is larger).

{{code: LNG-08/countsum.teach.cpp region=countsum}}

Notice one clean contest habit — computing `need = target - a[i]` **outside** the inner loop:

{{code: LNG-08/countsum.contest.cpp region=countsum}}

Both versions agreed on 1,000 random arrays and 5 boundary cases (including `n = 1`, all equal `[5, 5, 5, 5]`, negative numbers, and `target = 10^12`).

And remember what happens if `n` jumps from `5000` to `200000`:
- Pairs jump to $200000 \times 199999 / 2 = 19,999,900,000$ (nearly `2 * 10^10`!).
- Neither `j = i + 1` nor moving `need` outside the inner loop can save it. You need a different technique (sorting + two pointers, or a map/frequency array from [[LNG-10]]).

### What makes one step slow ("constant factor")

"About `10^8` simple steps per second" assumes a tiny inner body: one add, compare, or array read. Put heavy work inside an `n²` loop and `10^7` iterations can run ten times slower:
- **Printing inside the inner loop** (`cout << ... << endl;`). Flushing slows the CPU to a crawl ([[LNG-03.02]]).
- **Copying a** `vector` **or** `string` **by value** on every inner step. Pass by reference instead, or keep a small variable.
- **Unnecessary** `%` **or** `/` **divisions.** Integer division is much slower than `+`, `-`, or `<`.
- **Calling** `sqrt()` **or** `pow()` **repeatedly** inside the loop. Use `i * i <= n` in integer math instead.

Keep heavy work out of the innermost loop whenever `n²` sits anywhere near `10^7`.

### What it costs

Before writing any nested loop, do a **ten-second check**:
1. Write the max value of each loop bound from the Constraints line (`t`, `n`, `m`, `k`).
2. Multiply them together. Divide by `2` for `j = i + 1`, or by `6` for `i < j < k`. Replace `n` with `~12` for harmonic `j += i` up to `10^5`.
3. Compare against `10^8` per second of time limit.
4. Check whether the *count itself* can pass `2 * 10^9`. Store pair and triple counters in `long long`.

### Where the picture breaks

- **A tiler lays every tile at roughly the same pace.** A CPU runs simple integer additions 10–100× faster than `endl`, memory allocation, or division inside the inner loop.
- **Cutting a real patio in half saves half the money — a huge win.** On a judge, `5 * 10^9` hits the same `TLE` wall as `10^10`. You only escape `TLE` when the step count drops below `10^8`.
- **Two patios side by side take twice as long.** Two sequential `O(n²)` loops add (`2 * n²`). One loop *inside* another multiplies (`n⁴`).

### Seven small failures

> [!watch] `int` overflow in `n * (n - 1) / 2`
> In `pair-overflow.cpp`, `n = 100000` makes `n * (n - 1)` overflow a 32-bit `int` before `/ 2` runs. Signed overflow has undefined behaviour. Write `1LL * n * (n - 1) / 2` or declare `long long n`.

> [!watch] `int` overflow in `i * j > n`
> With `i = 50000` and `j = 50000`, `i * j` overflowed `int` to `-1794967296`, which is `< n`, breaking the early `break` condition! Always write `1LL * i * j > n` (or avoid multiplication via `j += i`).

> [!watch] Thinking `j = i + 1` saves `n = 100000`
> `100000 * 99999 / 2 = 4,999,950,000` — still 50× over `10^8` ops/sec! Cutting by 2 helps near `n = 5000`, never at `n = 100000`.

> [!watch] Forgetting the outer `t` test-case loop
> If `t = 10^4` and each case has `n = 10^3` with no sum guarantee, `n²` per case multiplies to `10^10` total steps (`TLE`). Always multiply by `t` unless the statement caps `sum of n²`.

> [!watch] Using a `long long` input inside an `int` pair counter
> Even if your loop finishes in time (`n = 5000`), a triple loop counting `n * (n - 1) * (n - 2) / 6` for `n = 3000` exceeds `int` (`4.49 * 10^9`). Store counters in `long long`.

> [!watch] Confusing `n²` with `n` harmonic steps
> Seeing two `for` loops (`for i = 1..n` and `for j = i; j <= n; j += i`) does not automatically mean `n²`. Check how `j` advances (`j++` vs `j += i` vs `j *= 2`)!

> [!watch] Putting `cout` or `endl` inside an `n²` inner loop
> Even a fast `10^6`-step loop can time out if every iteration flushes output to the console or pipe with `endl`. Use `'\n'` and print only what the output asks for.

### Check yourself

**1. Compute the exact number of unordered distinct pairs** `n(n - 1)/2` **for** `n = 5000`**,** `10000`**,** `100000`**, and** `200000`**. Which of these fit comfortably inside 1 second?**

<details class="answer">
<summary>Multiply in `long long` and compare with `10^8`</summary>

`12,497,500` (`5000`), `49,995,000` (`10000`), `4,999,950,000` (`100000`), and `19,999,900,000` (`200000`). Only `5000` (comfortably) and `10000` (tight, only for tiny inner bodies) fit inside 1 second. `100000` and `200000` will hit `TLE`.

</details>

**2. Roughly how many steps does the harmonic loop** `for (int i = 1; i <= n; i++) for (int j = i; j <= n; j += i)` **run for** `n = 10`**,** `100`**,** `1000`**, and** `100000`**?**

<details class="answer">
<summary>Compare against `n * (ln n + 0.577)`</summary>

Exact counts from code: `27` (`n = 10`), `482` (`n = 100`), `7,069` (`n = 1000`), and `1,166,750` (`n = 100000`). Even at `100000`, it is barely above `10^6` steps — fast!

</details>

**3. Compare a full triple loop (**`n³`**) against distinct triples** `0 <= i < j < k < n` **(**`n(n - 1)(n - 2)/6`**) for** `n = 100`**,** `400`**,** `500`**, and** `1000`**.**

<details class="answer">
<summary>Check which values cross `10^8`</summary>

For `n = 100`: `1,000,000` vs `161,700` (both instant). For `n = 400`: `64,000,000` (tight) vs `10,586,800` (fast). For `n = 500`: `125,000,000` (risky) vs `20,708,500` (safe). For `n = 1000`: `1,000,000,000` (`TLE`) vs `166,167,000` (tight/risky depending on work per triple).

</details>

**4. A statement says:** `1 <= t <= 10^4`**,** `1 <= n <= 5000`**, and** *"It is guaranteed that the sum of n² over all test cases does not exceed 10^7."* **Is an** `O(n²)` **loop per test case fast enough?**

<details class="answer">
<summary>Sum across all `t` cases instead of multiplying worst cases</summary>

Yes! The worst-case total steps across **all** `t` test cases combined is at most `10^7`, well below `10^8`. Do **not** blindly multiply `10^4 * 5000²`.

</details>

**5. Why does** `for (int i = 0; i < n; i++)` **followed by** `for (int j = 0; j < n; j++)` **take** `2n` **steps, whereas putting the second inside the first takes** `n²` **steps?**

<details class="answer">
<summary>Sequential loops add; nested loops multiply</summary>

Side-by-side loops each run `n` times and finish (`n + n = 2n`). A nested loop runs the entire `n`-step inner loop **once for every** outer step (`n * n = n²`). At `n = 10^5`, that is `200,000` vs `10,000,000,000`.

</details>

**6. In** `divcount.teach.cpp`**, why must you keep** `if (1LL * i * j > n) break;` **instead of** `continue;`**?**

<details class="answer">
<summary>Think about `j` values after the first one that fails</summary>

If you write `continue;`, the inner loop still tests every larger `j` up to `n`, turning `1,166,750` steps right back into `10,000,000,000` (`TLE`)! `break;` stops the inner loop the moment `i * j` exceeds `n`.

</details>

### Change one thing

Suppose Example 1 asks only for pairs `(i, j)` with `i <= j` and `i * j <= n`. How can you cut the loop count almost in half again?

Stop the outer loop at `1LL * i * i <= n` and add `(n / i - i + 1)` directly. Or start `j` at `i * i` inside the harmonic loop: `for (int j = i * i; j <= n; j += i)`. On `n = 10`, `100`, and `1000`, total pairs drop from `27, 482, 7069` to `15, 246, 3550`. Using the formula, the outer loop shrinks to $\sqrt{n}$ steps (`316` steps for `n = 10^5`!).
