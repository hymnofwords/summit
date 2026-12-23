---
id: LNG-08.05
title: "Off-by-one"
level: L1
hard: false
prereqs: ["LNG-08.04", "LNG-07.01"]
cues: ["off-by-one error", "fencepost error", "n items n-1 gaps", "inclusive [L, R] R-L+1", "half-open [L, R)", "sliding window 0..n-k", "i + k <= n", "v.size() - k unsigned underflow", "0-based vs 1-based", "i + 1 < n guard", "hollow rectangle border"]
---

> [!story] The missing final three days of rain
> A weather station logs rainfall for `6` days: `4, 1, 7, 2, 5, 6`. You want the wettest `3`-day stretch and its 1-based start and end days. The stretches are `[4, 1, 7] = 12`, `[1, 7, 2] = 10`, `[7, 2, 5] = 14`, and `[2, 5, 6] = 13`. Change day 3 from `7` to `2` and `[2, 5, 6] = 13` wins. Yet this program stops at day 5. It **never inspects** `[2, 5, 6]` at all! Spot the missing character on line 12.
>
> {{code: LNG-08/rainfall-bug.cpp region=bug}}

{{trace: LNG-08/rainfall-bug.run.md}}

Look at `for (int start = 0; start < n - k; start++)`. For `n = 6` and `k = 3`, `n - k` is `3`. Strict `<` runs `start` through `0`, `1`, and `2` only. It **stops one window early** and skips index `3` (`[3, 4, 5]`). On `4 1 7 2 5 6` the winner sat at `start = 2`, hiding the bug! Put the winner at the end (or set `k == n`), and the code prints the wrong answer or even `-1`.

**Off-by-one errors** are the most common bug in beginner and contest code. Nearly every one mixes up **items vs gaps**, **inclusive vs half-open**, or **0-based vs 1-based**.

### The picture

> [!picture] Fence posts and fence panels
> Walk past a garden fence with `6` wooden **posts** numbered `0, 1, 2, 3, 4, 5`. How many **panels** (gaps between neighbouring posts) sit between them? Only `5`! Count `3` consecutive posts starting at post `3`: you cover posts `3, 4, 5` — that is `6 - 3 + 1 = 4` possible `3`-post stretches, not `3`.
>
> | Along the garden fence | In C++ code |
> |---|---|
> | The `n` wooden posts (`0..n-1`) | Array indices `a[0]` through `a[n - 1]` |
> | The `n - 1` panels between neighbours | Adjacent pairs `(i, i + 1)` with `i + 1 < n` |
> | The invisible spot right after post `n - 1` | `n` (legal as an exclusive upper bound `< n`, **illegal** to read `a[n]`) |
> | Counting posts from post `L` through post `R` | Inclusive range `[L, R]` has `R - L + 1` elements |
> | Counting panels from post `L` to post `R` | Half-open range `[L, R)` has `R - L` elements |
> | Converting post labels on a map (`1..n`) | Subtract `1` on input; add `1` on output |

![A row of 6 array boxes indexed 0 to 5. Under it, four bracketed windows of width 3 starting at i = 0, 1, 2, and 3. The last valid start is n - k = 3, giving n - k + 1 = 4 windows total.](img/fence.svg)

Look at `img/fence.svg`. Every valid window of width `3` fits inside `[0..5]`, and the **last** valid window sits flush against the right wall at `start = n - k = 3`.

### Three golden counting rules

Keep these three exact formulas side by side — and test every one on `n = 1` or `L == R` in your head:

| What you want | Loop header | Exact count | Check on `L = 3, R = 7` |
|---|---|---:|---|
| **Inclusive** `[L, R]` (both ends in) | `for (int i = L; i <= R; i++)` | `R - L + 1` | `3, 4, 5, 6, 7` → `5` |
| **Half-open** `[L, R)` (`L` in, `R` out) | `for (int i = L; i < R; i++)` | `R - L` | `3, 4, 5, 6` → `4` |
| **Width-**`k` **windows** inside `[0, n)` | `for (int i = 0; i + k <= n; i++)` | `max(0, n - k + 1)` | `(n=6, k=3)` → `4` |

Why is `i + k <= n` even better than `i <= n - k`?
1. Read it out loud: *"the window's exclusive end `i + k` must stay within `n`."*
2. When `k > n`, `i + k <= n` is false right away (`0 + 7 <= 5` → `0` windows). With unsigned `size_t` like `v.size()`, `v.size() - k` wraps below zero to a giant number! That crashes your loop!

Watch that unsigned underflow happen on `v = {10, 20, 30}` and `k = 5`:

{{code: LNG-08/size-underflow.cpp region=underflow}}

{{trace: LNG-08/size-underflow.run.md}}

Copy `int n = (int)v.size();` before any subtraction (`learn/notation.md`). And prefer `i + k <= n` in every window loop.

### Example 1 · Best `k`-day rainfall window

**The task.** Read `n` and `k` (`1 <= k <= n <= 2000`), then `n` rainfall values `rain[0]..rain[n - 1]`. Find the contiguous `k`-day window with the largest sum. Break ties for the **earliest** window. Print the sum and the **1-based inclusive** days `L` and `R`.

Check every boundary before typing:
- `0`-based `start` runs from `0` through `n - k` inclusive (`start + k <= n`).
- Inside the window, `j` runs from `start` up to `< start + k`. That covers `(start + k) - start = k` days!
- Tie rule (*earliest*): update on strict `>` (`sum > bestSum`), never `>=`.
- Output shift: 0-based `[bestStart, bestStart + k - 1]` becomes 1-based `[bestStart + 1, bestStart + k]`.

{{code: LNG-08/rainfall.teach.cpp region=rain}}

> [!pause] Check both 0-based and 1-based endpoints
> Trace `start = 0, 1, 2, 3` on `[4, 1, 7, 2, 5, 6]` with `k = 3`. What is the 0-based range of the final window, and what is its 1-based range?

{{trace: LNG-08/rainfall.trace.md}}

And on `rainfall.in`:

{{trace: LNG-08/rainfall.run.md}}

Look at the contest version. It replaces `bestSum = -1` with `LLONG_MIN` (so even **all-negative** inputs work!) and uses `i + k <= n` with offset `d = 0..k-1`:

{{code: LNG-08/rainfall.contest.cpp region=rain}}

> [!why] Why 0-based `[start, start + k - 1]` converts to 1-based `[start + 1, start + k]`
> Every item's 1-based position equals its 0-based index plus `1`:
>
> - First day of window: `0`-based `start` $\to$ `1`-based `start + 1`.
> - Last day of window: `0`-based `start + k - 1` $\to$ `1`-based `(start + k - 1) + 1` = `start + k`.
> - Check length of the 1-based inclusive output: `R - L + 1 = (start + k) - (start + 1) + 1 = k`. Matches!
> - Check `k = 1`, `start = 0`: prints `1 1`. Check `k = n = 6`, `start = 0`: prints `1 6`. Check `k = 3`, `start = 3`: prints `4 6`.
>
> Across 1,000 random arrays and 6 edge cases (including `n = k = 1`, `k = n`, all zeros, and `10^9` sums), both versions matched an independent brute-force `[l, r]` checker.

### Example 2 · Hollow `H × W` box (0-based vs 1-based borders)

**The task.** Read height `H` and width `W` (`1 <= H, W <= 50`). Print an `H`-row by `W`-column rectangle whose border is `'#'` and whose interior is `'.'`.

Compare the 0-based version with the 1-based version side by side — **pick one style per program and never mix them**:

{{code: LNG-08/frame.teach.cpp region=frame}}

On `4 6`:

{{trace: LNG-08/frame.run.md}}

And the 1-based version (sometimes cleaner when geometry/printing matches the statement's row `1..H` and col `1..W`):

{{code: LNG-08/frame.contest.cpp region=frame}}

Check the degenerate cases `1 × 1`, `1 × 5`, and `5 × 1`. Because `r == 0 || r == H - 1 || c == 0 || c == W - 1` uses `||`, a `1 × 1` box has `r == 0` true and prints `#`, and a `1 × 5` box prints `#####` — zero special `if`s needed! Both versions agreed on 1,000 random dimensions and all 5 edge cases against a string-building oracle.

### A quick 5-second boundary checklist before submitting

Before pressing Submit on any loop or simulation, plug tiny numbers into **every** loop header:

| Check | Small input to trace | What catches a bug |
|---|---|---|
| Empty / zero work | `n = 0` or `k = 0` | Loop should execute `0` times without reading `a[0]` or underflowing `n - 1` |
| Single item | `n = 1` | First item is also last item; check `r == 0 \|\| r == H - 1` and `n - 1 == 0` |
| Full-width window | `k = n` | Window loop `start + k <= n` must run **once** (`start = 0`), never zero times |
| Window wider than array | `k > n` | Must run `0` times; `v.size() - k` crashes if unsigned |
| Rightmost answer | Put best value at `n - 1` | Catches `< n - 1` and `< n - k` stopping one element early |
| Tie at both ends | Two equal maxima | `>` keeps the earliest index; `>=` keeps the latest |

Five seconds on that six-row table catches the overwhelming majority of off-by-one Wrong Answers. Notice how every single test is small enough to trace on your fingers — zero computer needed!

### Guarding `a[i + 1]` on the last element

When comparing neighbours (`a[i]` with `a[i + 1]`), there are `n - 1` adjacent panels, not `n`. Writing `i < n` and reading `a[i + 1]` touches `a[n]` on the last step. That is out of bounds!

Stop the loop one early (`i + 1 < n`). Or put the bounds check on the left of `&&` so short-circuit evaluation ([[LNG-05.07]]) skips `a[i + 1]` when `i == n - 1`:

{{code: LNG-08/oob-guard.cpp region=guard}}

{{trace: LNG-08/oob-guard.run.md}}

The same rule protects `a[i - 1]` on the first element. Put `i > 0 && a[i - 1] == ...` on the left of `&&` (or start the loop at `i = 1`). Never read `a[-1]`!

### Converting 1-based queries and checking `r, c` corners

Problem statements almost always number days, seats, and rows starting from `1` (`1..n`). Your C++ `vector` starts at `0` (`0..n - 1`). Mixing the two inside the same formula is the fastest way to drift off by one.

Follow one strict border rule: **convert once at the gate.**
- Read a 1-based inclusive query `[L, R]` (`1 <= L <= R <= n`). Immediately run `L--; R--;` right after `cin >> L >> R;`.
- Inside your loop, every formula is now pure 0-based (`for (int i = L; i <= R; i++)`). Check the length: `R - L + 1` still matches the statement.
- If you prefer half-open `[L, R)`, run **only** `L--;` and leave `R` unchanged. Loop `for (int i = L; i < R; i++)`. Check the length: `R - L` still equals the original count!
- When printing an answer index `bestStart`, add `+ 1` once inside `cout << ...`.

Check every corner on a `3 × 4` grid (`H = 3, W = 4`):
- **0-based:** top-left is `(0, 0)`, bottom-right is `(2, 3)` (`H - 1`, `W - 1`). The first non-border cell is `(1, 1)` and the last is `(1, 2)` (`H - 2`, `W - 2`).
- **1-based:** top-left is `(1, 1)`, bottom-right is `(3, 4)` (`H`, `W`). The first non-border cell is `(2, 2)` and the last is `(2, 3)`.

Never write `r == H` in a 0-based loop, and never write `r == 0` in a 1-based loop. One quick glance at the top-left and bottom-right corners catches both mistakes in two seconds!

### What it costs

Off-by-one checks cost **zero** extra runtime and **zero** extra memory. Testing your loop header on `n = 0`, `n = 1`, `k = 1`, and `k = n` takes ten seconds on paper. It saves more Wrong Answers and Runtime Errors than any trick in C++.

### Where the picture breaks

- **A missing fence post is easy to see.** Reading `a[n]` in a vector of size `n` is out of bounds. The program may appear to work or crash. For a checked read, `a.at(n)` throws `std::out_of_range`. The libstdc++ debug build in [[LNG-01.05]] can also catch invalid vector subscripts.
- **A fence panel between post 0 and post 1 is air.** In code, `i < n` stops right *before* illegal post `n`. Half-open `[0, n)` fits `for` loops even when statements use `1..n`.
- **Mixing 0-based arrays with 1-based outputs causes** `+1` **/** `-1` **drift.** Work in 0-based internally. Subtract `1` once on input. Add `1` once on output.

### Seven small failures

> [!watch] Using `start < n - k` instead of `start <= n - k` (or `start + k <= n`)
> In `rainfall-bug.cpp`, `start < 3` missed the final window `[3, 4, 5]` completely, and does **zero** iterations when `k == n`! Always write `start + k <= n`.

> [!watch] Subtracting `v.size() - k` when `k > v.size()`
> In `size-underflow.cpp`, unsigned `3 - 5` wrapped to `18446744073709551614`, causing an infinite/crashing loop. Store `int n = (int)v.size();` first and use `i + k <= n`.

> [!watch] Initializing `bestSum = 0` or `-1` when readings can be negative
> In `rainfall.teach.cpp`, `bestSum = -1` worked only for non-negative rainfall. If negative values appear, use `LLONG_MIN` (or initialize `bestSum` from the **first** window's sum!).

> [!watch] Using `>=` instead of `>` when breaking ties for earliest
> On `[1, 5, 5, 1, 5, 5]` with `k = 2`, `>` returned `2..3` (earliest), while `>=` overwrote it and returned `5..6` (latest).

> [!watch] Printing `bestStart` and `bestStart + k - 1` when the statement wants 1-based
> Off by one on **both** numbers! Convert `[start, start + k - 1]` to 1-based by adding `1` to each: `start + 1` and `start + k`.

> [!watch] Reading `a[i + 1]` inside `for (int i = 0; i < n; i++)` without `i + 1 < n`
> On `i = n - 1`, `a[i + 1]` reads `a[n]` (out of bounds). Loop `i + 1 < n`, or guard `i + 1 < n && ...` on the left side of `&&`.

> [!watch] Off-by-one border check `r == H` instead of `r == H - 1` in 0-based loops
> Because `r` only runs `0..H - 1`, `r == H` is never true, leaving the bottom border of the hollow box filled with dots `'.'`!

### Check yourself

**1. How many contiguous windows of width** `k` **fit inside an array of length** `n` **for** `(n, k)` **=** `(6, 3)`**,** `(6, 1)`**,** `(6, 6)`**,** `(1, 1)`**, and** `(5, 7)`**?**

<details class="answer">
<summary>Plug into `max(0, n - k + 1)`</summary>

`4`, `6`, `1`, `1`, and `0`. Notice `(6, 6)` has exactly `1` window (the whole array), and `(5, 7)` has `0` windows — which `i + k <= n` handles without underflow.

</details>

**2. Count how many integers lie in the inclusive loop** `for (int i = 3; i <= 7; i++)` **versus the half-open loop** `for (int i = 3; i < 7; i++)`**.**

<details class="answer">
<summary>Compare `R - L + 1` with `R - L`</summary>

The inclusive loop visits `3, 4, 5, 6, 7`, so its count is `7 − 3 + 1 = 5`. The half-open loop stops before 7, giving `7 − 3 = 4` visits. To keep all five visits with a strict comparison, use `i < 8`.

</details>

**3. What does** `rainfall.teach.cpp` **print on** `n = 6, k = 3, rain = [4, 1, 7, 2, 5, 6]` **— and what does it print if day 3 drops from** `7` **to** `2`**?**

<details class="answer">
<summary>Check the final window `[2, 5, 6]` when `7` drops to `2`</summary>

With `7`: window `[7, 2, 5]` at 1-based `3..5` sums to `14` (`14 3 5`). With `2`: window `[2, 5, 6]` at 1-based `4..6` sums to `13` (`13 4 6`), while buggy `rainfall-bug.cpp` misses it and prints `9 3 5`!

</details>

**4. What does** `frame.teach.cpp` **print for** `1 1`**,** `1 5`**, and** `2 2`**?**

<details class="answer">
<summary>Check `r == 0 || r == H - 1 || c == 0 || c == W - 1`</summary>

`1 1` prints `#`. `1 5` prints `#####`. `2 2` prints `##` on two lines (no interior dots appear until `H >= 3` and `W >= 3`).

</details>

**5. In** `oob-guard.cpp` **on** `a = {3, 3, 5, 5, 5, 2}`**, what is printed? Why doesn't** `i = 5` **crash?**

<details class="answer">
<summary>Count equal adjacent pairs, and check short-circuit on `i = 5`</summary>

It prints `3` (pairs at indices `(0, 1)`, `(2, 3)`, and `(3, 4)`). At `i = 5`, `i + 1 < n` (`6 < 6`) is false, so `&&` short-circuits and never evaluates `a[6]`.

</details>

**6. A statement gives queries as 1-based inclusive** `[L, R]` **inside an array of size** `n` **stored 0-indexed as** `a[0..n-1]`**. Write the exact** `for` **loop in 0-based indices.**

<details class="answer">
<summary>Shift both `L` and `R` down by `1`</summary>

`for (int i = L - 1; i <= R - 1; i++)` (or half-open `for (int i = L - 1; i < R; i++)`). Check `L = 1, R = 1`: visits only `a[0]`. Check `L = 1, R = n`: visits `a[0..n - 1]`.

</details>

### Change one thing

Suppose Example 1 asks for the maximum rainfall sum **and every 1-based** `[L, R]` **window tied for that maximum** (not only the earliest). How do you keep the loop clean?

Use **two simple passes** over `s = 0; s + k <= n; s++`. Pass 1 finds `best = max(best, sum)`. Pass 2 prints every `[s + 1, s + k]` where `sum == best`. Two passes avoid printing an early candidate that later gets beaten. Tested on `[5, 1, 5, 1, 5]` with `k = 3`, it found `best = 11` and printed `[1,3] [3,5]`.
