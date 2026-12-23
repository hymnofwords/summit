---
id: LNG-06.07
title: "Edge cases (n = 1, all equal, zero, maximum input)"
level: L1
hard: false
prereqs: ["LNG-06.06", "LNG-04.03"]
cues: ["edge cases", "corner cases", "n = 1 edge case", "all equal ties edge case", "zero input edge case", "maximum input overflow", "reading constraints line", "positive vs non-negative", "distinct vs ties allowed", "median of three numbers", "average without overflow", "lo + (hi - lo) / 2"]
---

> [!story] Right on `5 5 5`, right on `9 4 4`, wrong on `4 4 9`
> A task asks for the middle value (the median) of three integers `a`, `b` and `c` when written in sorted order. For `4`, `4` and `9`, the sorted list is `4, 4, 9`, so the middle value is `4`. The author tested `1 2 3`, `3 1 2`, `7 5 6`, `5 5 5` (all equal), and `9 4 4` (two equal). Every single test printed the right answer! Then hidden test 4 sent `4 4 9`, and the program printed `9`. Trace why.
>
> {{code: LNG-06/middle-bug.cpp region=bug}}

{{trace: LNG-06/middle-bug.run.md}}

Every comparison in `middle-bug.cpp` uses strict `<`. When two numbers tie, strict `<` refuses to call either one "between" the others:
- On `4 4 9`, `b = 4` fails `4 < 4 && 4 < 9` because `4 < 4` is false.
- Next, `a = 4` fails `4 < 4 && 4 < 9` for the exact same reason.
- Both conditions are false, so execution drops into `else` and picks `c = 9` — the one number that is **not** in the middle!
- Why did `9 4 4`, `4 9 4` and `5 5 5` pass earlier? Only by luck. On all three of those inputs, `c` happened to equal `4` or `5`. Falling into `else { mid = c; }` printed the right value for the wrong reason!

[[LNG-06.06]] tested every branch and threshold written in your code. **Edge cases** come from the other direction. They are extreme inputs allowed by the **problem statement** that shatter an assumption you did not realise you were making. Making a thirty-second check of four extreme shapes before every submission saves more points than almost any advanced algorithm.

### The picture

> [!picture] Load-testing a new bridge
> Before opening a highway bridge, engineers test four extreme situations rather than fifty ordinary cars. They check the sensors with **zero** traffic on the deck. They roll **one lone bicycle** across. Next, they park **a convoy of identical trucks** bumper to bumper so every axle shares the exact same weight. Finally, they drive **the heaviest truck the law allows** right across the centre span.
>
> | Bridge load test | Pre-submission edge-case habit |
> |---|---|
> | Ordinary cars spaced well apart | Typical sample inputs (`n = 5`, small distinct positive numbers) |
> | Empty bridge (`0` vehicles) | **Zero** (`0`, `0 0 0`, difference `a - b == 0`) |
> | A single bicycle (`n = 1`) | **Smallest count** (`n = 1`, no second element or gap `n - 1`) |
> | Identical trucks side by side | **Ties** (all equal `5 5 5`, and partial ties `4 4 9` in every order) |
> | Maximum legal gross weight | **Largest / most negative values** (`10^9`, `9 * 10^18`, `-10^18`) |
> | Weight plaque posted at the bridge entrance | The **Constraints** line of the problem statement |

![Four cards: nothing or zero; the smallest n; all values equal or two equal; the largest values the statement allows. Each shows an example input that broke a program in this section.](img/edges.svg)

Every problem statement prints its weight plaque in the **Input** or **Constraints** paragraph (`0 <= a, b <= 9 * 10^18`, `1 <= n <= 2 * 10^5`). Turn that line straight into the four cards of `img/edges.svg`.

### The four cards, and the words that move a limit

Walk through all four cards whenever you finish coding a solution.

#### 1. Zero (`0`, `0 0 0`, zero difference)

Check first whether `0` is allowed. When `0` can appear:
- Any division `x / y` or remainder `x % y` must guard `y == 0` ([[LNG-06.03]]).
- Sign checks have **three** outcomes (`< 0`, `== 0`, `> 0`), never two ([[LNG-06.01]]).
- Watch out for the ceiling-division shortcut `(n - 1) / k + 1`. For positive `n >= 1` it matches `(n + k - 1) / k` ([[LNG-05.04]]). Give it `n = 0` with `k = 5`, and C++ computes `(-1) / 5 + 1 = 0 + 1 = 1` instead of `0`! `(n + k - 1) / k` gives `4 / 5 = 0` cleanly on `n = 0`.

#### 2. Smallest size (`n = 1`, minimum value)

When `1 <= n`, test `n = 1` every time:
- There is **no second element** and **no adjacent pair**. Take a formula that divides by `n - 1`, such as spacing `length / (n - 1)` between `n` fence posts. At `n = 1`, it divides by `0` and needs an `if (n == 1)` branch first.
- Questions like "can you make all items different?" or "how many steps to reach one item?" often equal `0` right away at `n = 1`.

#### 3. Ties (`all equal`, and `two equal` in every position)

Unless the statement promises **distinct** values, numbers can tie:
- Strict inequalities (`<` and `>`) reject equal values and drop ties into `else`.
- Never stop after testing `5 5 5` alone! As the story showed, an all-equal input makes every variable hold the right answer. Returning `c` by mistake still looks right. Test a **two-way tie** with the odd value first (`9 4 4`), middle (`4 9 4`), and last (`4 4 9`).

#### 4. Maximum (and minimum negative) values

Put the largest numbers from the constraints into every intermediate sum or product. Do this **even when the final answer fits in the output type** ([[LNG-04.03]]):
- Two `10^9` numbers multiplied reach `10^18`. That overflows `int` and fits `long long`.
- Two `9 * 10^18` numbers added reach `1.8 * 10^19`. That overflows `long long` too, even when you divide by `2` on the same line!
- Subtracting `-10^18` from `+10^18` reaches `2 * 10^18`. Worse, subtracting `-5 * 10^18` from `+5 * 10^18` reaches `10^19` and overflows `long long`!

#### Words in a statement that move a limit

One English adjective in the Input paragraph shifts an edge case by `1` or forbids ties altogether. Keep this translation table in your head:

| Phrase in the statement | Exact meaning | Smallest / edge case to test |
|---|---|---|
| *"positive integer $x$"* | $x \ge 1$ (`0` is excluded!) | $x = 1$ |
| *"non-negative integer $x$"* | $x \ge 0$ (`0` **is** allowed!) | $x = 0$ and $x = 1$ |
| *"at most $k$"* / *"no more than $k$"* | $\le k$ | $k - 1$ and $k$ |
| *"fewer than $k$"* / *"strictly less than $k$"* | $< k$ | $k - 1$ |
| *"distinct"* / *"pairwise different"* | no two values are equal | closest possible values ($x$ and $x + 1$) |
| *(no word "distinct")* | ties are allowed | all equal, plus two equal and one different |

### Example 1 · The middle of three numbers

**The task.** Read three integers `a`, `b`, `c` (`-10^18 <= a, b, c <= 10^18`). Print the middle value when the three integers are sorted in non-decreasing order.

Look at how the buggy `<` version and the fixed `<=` version behave across all three tie shapes:

{{trace: LNG-06/edges.trace.md}}

Changing `<` to `<=` fixes the tie bug directly. Saying "`b` lies in the middle" means `a <= b <= c` or `c <= b <= a`, ties included:

{{code: LNG-06/middle.teach.cpp region=middle}}

On `4 4 9`:

{{trace: LNG-06/middle.run.md}}

What about a one-line contest formula? Many people write `a + b + c - min({a, b, c}) - max({a, b, c})`. Check Card 4 (maximum input) before trusting it! Take `a = 5 * 10^18`, `b = 6 * 10^18` and `c = 7 * 10^18`. Their sum `a + b + c` reaches `1.8 * 10^19`, which overflows signed `long long`. In C++ that is undefined behaviour, and an overflow check can flag the addition before either subtraction runs.

Compare values instead of adding them, and overflow becomes impossible across the entire `long long` range:

{{code: LNG-06/middle.contest.cpp region=middle}}

> [!why] Why `max(min(a, b), min(max(a, b), c))` is always the middle of `a`, `b` and `c`
> Write `lo = min(a, b)` and `hi = max(a, b)`. Whatever order `a` and `b` arrived in, we now have `lo <= hi`, and `{lo, hi}` are the exact same two numbers as `{a, b}`. Look at the three places where the third number `c` can sit relative to `lo` and `hi` (ties included):
>
> - **Case 1:** `c <= lo <= hi`**.** The sorted triple is `(c, lo, hi)`, so the middle value is `lo`. In the formula, `min(hi, c) = c`, and `max(lo, c) = lo` (since `c <= lo`). Matches!
> - **Case 2:** `lo <= c <= hi`**.** The sorted triple is `(lo, c, hi)`, so the middle value is `c`. In the formula, `min(hi, c) = c` (since `c <= hi`), and `max(lo, c) = c` (since `lo <= c`). Matches!
> - **Case 3:** `lo <= hi <= c`**.** The sorted triple is `(lo, hi, c)`, so the middle value is `hi`. In the formula, `min(hi, c) = hi` (since `hi <= c`), and `max(lo, hi) = hi` (since `lo <= hi`). Matches!
>
> Notice that all three cases hold even when `c == lo`, `c == hi`, or `lo == hi`, and not a single `+` or `-` appears anywhere. Both `middle.teach.cpp` and `middle.contest.cpp` passed 1,000 random triples and 10 extreme/tie cases against `sort` on a 3-element array.

### Example 2 · Average of two huge numbers

**The task.** Read two integers `a` and `b` (`0 <= a, b <= 9 * 10^18`). Print $\lfloor (a + b) / 2 \rfloor$, the average of `a` and `b` rounded down.

On small sample inputs like `3 4` (`3`) or `10 20` (`15`), `(a + b) / 2` looks unbreakable:

{{code: LNG-06/average-bug.cpp region=bug}}

Now test Card 4: the largest allowed input, `a = 9000000000000000000` and `b = 9000000000000000000` ($9 \cdot 10^{18}$). Their true average is $9 \cdot 10^{18}$, which fits inside `long long` (limit $\approx 9.22 \cdot 10^{18}$, [[LNG-04.02]]). Here is what `average-bug.cpp` prints:

{{trace: LNG-06/average-bug.run.md}}

`a + b` is $1.8 \cdot 10^{19}$. That overflows `long long` **before** `/ 2` gets a turn. Signed overflow makes the result undefined. Widen an operand before adding, or use `std::midpoint(a, b)` from `<numeric>` in C++20 if rounding towards the first argument is intended.

> [!pause] Halve first, then combine
> Suppose you divide `a / 2` and `b / 2` **before** adding. On `3` and `5`, `3 / 2 + 5 / 2` gives `1 + 2 = 3`. That is `1` too small whenever both `a` and `b` are odd! Which tiny leftover term restores that missing `1`?

Each non-negative number splits into twice its half plus its remainder modulo 2: $a = 2(a / 2) + (a \bmod 2)$. Adding the two halves never exceeds $4.5 \cdot 10^{18} + 4.5 \cdot 10^{18} = 9 \cdot 10^{18}$. Meanwhile, the two remainders `a % 2` and `b % 2` are each `0` or `1`. So `(a % 2 + b % 2) / 2` adds `1` when **both** numbers are odd, and `0` otherwise!

{{code: LNG-06/average.teach.cpp region=average}}

{{trace: LNG-06/average.run.md}}

The contest version uses a second classic idea. Sort the two endpoints into `lo = min(a, b)` and `hi = max(a, b)`. Then walk **half the gap** up from `lo`. Binary search uses this exact midpoint formula in [[SRC-03.01]]:

{{code: LNG-06/average.contest.cpp region=average}}

> [!why]
> Why both formulas equal $\lfloor (a + b) / 2 \rfloor$ without overflowing for $0 \le a, b \le 9 \cdot 10^{18}$
> Check exactness and intermediate bounds for each method:
>
> 1. **Halves plus remainders (**`average.teach.cpp`**):** write $a = 2q_a + r_a$ and $b = 2q_b + r_b$, with $q_a = a / 2$, $q_b = b / 2$, and $r_a, r_b \in \{0, 1\}$. Then $a + b = 2(q_a + q_b) + (r_a + r_b)$. Dividing by $2$ and taking the floor gives $q_a + q_b + \lfloor (r_a + r_b) / 2 \rfloor$. Every intermediate value satisfies $q_a + q_b \le 9 \cdot 10^{18}$ and $r_a + r_b \le 2$, well inside `long long`.
> 2. **Start plus half the gap (**`average.contest.cpp`**):** because $\{lo, hi\} = \{a, b\}$, $lo + hi = a + b$. Algebraically, $lo + (hi - lo) / 2 = (2 \cdot lo + hi - lo) / 2 = (lo + hi) / 2$. Since $0 \le lo \le hi \le 9 \cdot 10^{18}$, the gap satisfies $0 \le hi - lo \le 9 \cdot 10^{18}$. The final sum satisfies $lo + (hi - lo) / 2 \le hi \le 9 \cdot 10^{18}$.
>
> Check `a = 3, b = 5`: `3/2 + 5/2 + (1+1)/2 = 1 + 2 + 1 = 4`, and `3 + (5 - 3)/2 = 4`. Check `a = 3, b = 4`: `1 + 2 + (1+0)/2 = 3`, and `3 + (4 - 3)/2 = 3`. Both programs passed 1,000 random pairs and 8 boundary cases against `__int128` (`( (__int128)a + b ) / 2`, [[LNG-04.07]]).

Watch one boundary on `lo + (hi - lo) / 2`. It is overflow-safe because `lo` and `hi` are **both non-negative** (or within $9.22 \cdot 10^{18}$ of each other). What if another task allows negative numbers down to $-5 \cdot 10^{18}$ and positive numbers up to $+5 \cdot 10^{18}$? Then `hi - lo` reaches $10^{19}$ and overflows `long long`! When `a` and `b` have opposite signs, `a + b` itself cannot overflow. You can also use `__int128`, or C++20's `std::midpoint(a, b)` from `<numeric>` (which rounds toward `a`).

### What it costs

Testing the four edge-case cards before submitting adds **four tiny runs**. That takes thirty seconds of terminal work and zero run-time cost inside your program. In exchange, it catches the four commonest causes of hidden-test failures at L1 and L2: zero division, `n = 1` crashes, strict-inequality tie bugs, and 64-bit intermediate overflow.

### Where the picture breaks

- **Real bridges fail under heavy trucks, almost never under an empty road or one bicycle.** Programs are the exact opposite: `0` and `n = 1` crash programs with division by zero or missing second elements at least as often as $9 \cdot 10^{18}$ overflows them.
- **Identical trucks on a bridge behave symmetrically regardless of order.** In `middle-bug.cpp`, permuting the exact same multiset `{4, 4, 9}` passed as `9 4 4` and `4 9 4` and failed only as `4 4 9`! Always permute asymmetric edge inputs.
- **A bridge's steel stretches gradually near its limit; signed integer overflow snaps abruptly.** `4.6 * 10^18 + 4.6 * 10^18` is completely exact in `long long`, while `4.7 * 10^18 + 4.7 * 10^18` crosses $2^{63} - 1$ and turns negative in a single unit.

### Seven small failures

> [!watch] Strict `<` when ties are allowed
> `middle-bug.cpp` used `<` instead of `<=`, returning `9` instead of `4` on `4 4 9` because `4 < 4` was false in both branches. Whenever the statement omits *"distinct"*, check every `<` and `>` on equal values.

> [!watch] Testing ties only on `5 5 5` (all equal)
> `5 5 5` passed `middle-bug.cpp` because every variable held `5`, hiding the fall-through into `else { mid = c; }`. Test partial ties (`4 4 9`, `4 9 4`, `9 4 4`) so the wrong branch holds a different number.

> [!watch] Overflowing `(a + b) / 2` when the final average fits
> On `9 * 10^18` and `9 * 10^18`, `(a + b) / 2` overflowed `long long` at `a + b` and printed `-223372036854775808`. Use `lo + (hi - lo) / 2` (when `0 <= lo <= hi`) or `a / 2 + b / 2 + (a % 2 + b % 2) / 2`.

> [!watch] Using `a + b + c - min - max` near `long long` limits
> For `5 * 10^18, 6 * 10^18, 7 * 10^18`, `a + b + c` reached `1.8 * 10^19` and trapped under `-fsanitize=undefined`. Use comparison-only `max(min(a, b), min(max(a, b), c))`.

> [!watch] Using `(n - 1) / k + 1` when `n` can be `0`
> For `n = 0, k = 5`, `(0 - 1) / 5 + 1` evaluated `-1 / 5` to `0` and returned `1` batch instead of `0`. Write `(n + k - 1) / k` (for non-negative `n` where `n + k - 1` fits) or guard `if (n == 0)`.

> [!watch] Dividing by `n - 1` without guarding `n = 1`
> Spacing `length / (n - 1)` between `n` posts works for every `n >= 2` and crashes on division by zero at `n = 1`. Check `n = 1` against every denominator in your program.

> [!watch] Using `hi - lo` across opposite signs near `+-5 * 10^18`
> With `lo = -5 * 10^18` and `hi = 5 * 10^18`, `hi - lo` reached `10^19` and overflowed `long long` (`-9223372036854775808`). Always check `max - min` against $9.22 \cdot 10^{18}$ when negative inputs are permitted.

### Check yourself

**1. What does** `middle.contest.cpp` **(**`max(min(a, b), min(max(a, b), c))`**) print for** `4 4 9`**,** `-5 -5 -10`**,** `8 1 8`**, and** `7 7 7`**?**

<details class="answer">
<summary>Compute `lo = min(a, b)` and `hi = max(a, b)` first</summary>

`4`, `-5`, `8`, and `7`. For `-5 -5 -10`, `lo = -5, hi = -5`, `min(-5, -10) = -10`, and `max(-5, -10) = -5` (sorted order is `-10, -5, -5`). For `8 1 8`, `lo = 1, hi = 8`, `min(8, 8) = 8`, and `max(1, 8) = 8` (sorted order is `1, 8, 8`).

</details>

**2. What does** `average.contest.cpp` **print for** `0 1`**,** `3 5`**,** `9000000000000000000 8999999999999999999`**, and** `0 9000000000000000000`**?**

<details class="answer">
<summary>Compute `lo + (hi - lo) / 2` with integer division</summary>

`0`, `4`, `8999999999999999999`, and `4500000000000000000`. On the third pair, `hi - lo = 1`, `1 / 2 = 0`, so `lo + 0 = 8999999999999999999`.

</details>

**3. A statement says:** *"The input consists of two non-negative integers $a$ and $b$, each at most $10^9$."* **Write the exact inequalities for** $a$ **and** $b$**, and list the four extreme** `(a, b)` **pairs you should test first.**

<details class="answer">
<summary>Translate "non-negative", "at most", and don't forget ties</summary>

$0 \le a \le 10^9$ and $0 \le b \le 10^9$ (ties allowed, since *"distinct"* is absent). Test `(0, 0)` (zero + tie), `(0, 1000000000)` and `(1000000000, 0)` (minimum vs maximum in both orders), `(7, 7)` (equal positive values), and `(1000000000, 1000000000)` (both at maximum — catches `a + b` near `int` max and `a * b` overflowing `int`).

</details>

**4. Why did** `9 4 4` **and** `4 9 4` **both print** `4` **in** `middle-bug.cpp`**, whereas** `4 4 9` **printed** `9`**?**

<details class="answer">
<summary>Which variable does `else` return when both strict `<` conditions fail?</summary>

On any input with a tie, both strict `<` tests fail and `middle-bug.cpp` always executes `else { mid = c; }`. In `9 4 4` and `4 9 4`, the third input `c` happened to be `4` (the median), whereas in `4 4 9`, `c` was `9`.

</details>

**5. A problem gives** `1 <= n <= 10^5` **fence posts along a straight road of length** `L` **(**`0 <= L <= 10^9`**) and asks for the maximum gap when posts are spaced equally at both ends (**`L / (n - 1)`**). Which two extreme inputs break a naive formula?**

<details class="answer">
<summary>Look at the smallest `n` and the smallest `L`</summary>

`n = 1` makes `n - 1 == 0`, crashing `L / (n - 1)` with division by zero! And `L = 0` with `n >= 2` gives `0 / (n - 1) = 0` (all posts at the same point), which breaks any later step that divides by the gap size.

</details>

**6. Suppose** `-4 * 10^18 <= a, b <= 4 * 10^18`. **Does** `(a + b) / 2` **overflow** `long long`? **Does** `(a + b) / 2` **equal** $\lfloor (a + b) / 2 \rfloor$ **when** `a + b = -3`?

<details class="answer">
<summary>Check `8 * 10^18` against `9.22 * 10^18`, then check C++ truncation toward zero on `-3 / 2`</summary>

`a + b` lies between $-8 \cdot 10^{18}$ and $+8 \cdot 10^{18}$, so it **does not overflow** `long long`. However, for `a + b = -3`, C++ integer division truncates **toward zero** (`-3 / 2 == -1`), whereas the mathematical floor $\lfloor -1.5 \rfloor$ is `-2` ([[LNG-04.04]])! Always check whether a task wants truncation toward zero or true floor on negative sums.

</details>

### Change one thing

Suppose Example 2 asks for the average of `a` and `b` (`0 <= a, b <= 9 * 10^18`) **rounded up**, $\lceil (a + b) / 2 \rceil$, instead of rounded down. How do both overflow-safe formulas adapt without risking `(a + b + 1)` overflow?

In the gap version (`average.contest.cpp`), step down from `hi` instead of up from `lo`: `hi - (hi - lo) / 2`! Because `hi - lo` is rounded down when halved, subtracting the rounded-down half from `hi` leaves the rounded-up half. In the halves-plus-remainders version (`average.teach.cpp`), add `+ 1` only inside the tiny remainder term (which is at most `1 + 1 + 1 = 3`): `a / 2 + b / 2 + (a % 2 + b % 2 + 1) / 2`. Tested on `(0, 0)`, `(0, 1)`, `(3, 4)`, `(3, 5)` and `(9*10^18, 9*10^18 - 1)`, both formulas agreed on every pair: `0`, `1`, `4`, `4`, and `9000000000000000000`.
