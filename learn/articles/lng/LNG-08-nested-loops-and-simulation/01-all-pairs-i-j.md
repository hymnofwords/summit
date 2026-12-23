---
id: LNG-08.01
title: "All pairs (i, j)"
level: L1
hard: false
prereqs: ["LNG-07.01", "LNG-06.01"]
cues: ["nested loops", "all pairs (i, j)", "unordered distinct pairs", "j = i + 1", "j = i", "ordered pairs i != j", "n*(n-1)/2", "handshakes", "closest pair", "break inside inner loop", "-Wshadow reused loop variable", "triangle star pattern"]
---

> [!story] Zero minutes between every pair of buses
> A bus station logs the arrival minute of `n` buses, for example `40, 15, 29, 10`. You want the smallest gap in minutes between any two **different** buses. On paper the closest pair is `15` and `10`, so the answer is `5`. The first program puts one loop inside another and prints `0` on every single input — even when all four times are miles apart. Spot the mistake before reading on.
>
> {{code: LNG-08/closest-bug.cpp region=bug}}

{{trace: LNG-08/closest-bug.run.md}}

When `i = 0` and `j = 0`, both indices point to the **same** bus (`t[0] = 40`). Its gap with itself is `abs(40 - 40) = 0`. That beats every real gap and locks `best` at `0` forever.

Putting one loop inside another is called a **nested loop**. The outer loop picks a first index `i`. For each `i`, the inner loop walks through choices for a second index `j`. Almost every nested-loop bug comes from one careless choice: should `j` start at `0`, at `i`, or at `i + 1`? And should `i == j` be skipped?

*(In this article we store lists in `vector<int> t(n)` — a fixed-length list holding `t[0]` through `t[n - 1]`. The full arrays and vectors guide comes in [[LNG-10]].)*

### The picture

> [!picture] Handshakes at a party
> Imagine `n` guests standing in a room, numbered `0` through `n - 1`. Suppose the host asks every guest to shake hands with everyone else. Guest `0` does not shake hands with themselves, and once guest `0` shakes hands with guest `2`, guest `2` does not need to shake hands with guest `0` a second time.
>
> | At the party | In a nested pair loop |
> |---|---|
> | The list of `n` guests | Indices `0` through `n - 1` |
> | Asking one guest `i` to take a turn | One step of the outer loop `for (int i = 0; i < n; i++)` |
> | Who guest `i` walks over to greet | The inner loop over `j` |
> | Refusing to shake your own hand | Never allowing `j == i` |
> | Only greeting guests with a higher number | Starting the inner loop at `j = i + 1` |
> | Guest `i` sending a note to guest `j` (one-way) | Starting at `j = 0` and skipping `i == j` (ordered pairs) |

![Four 4 by 4 grids for i from 0 to 3 and j from 0 to 3. The first marks all 16 cells. The second marks 12 off-diagonal cells. The third marks 10 upper-triangle cells including the diagonal. The fourth marks 6 strictly upper-triangle cells where j > i.](img/pairs.svg)

Look at the four grids in `img/pairs.svg`. Every pair `(i, j)` is a single square in an $n \times n$ grid. Choosing the start of `j` decides which squares get visited.

### The four shapes of a pair loop

Pick the exact shape that matches the English words in the problem statement:

| Shape | Inner loop | Count | Use it when… |
|---|---|---:|---|
| **All pairs** | `for (int j = 0; j < n; j++)` | $n^2$ | `(i, j)` and `(j, i)` differ, and `(i, i)` is allowed (grids, pairing list A with list B) |
| **Ordered distinct** | `j = 0`, then `if (i == j) continue;` | $n(n - 1)$ | Order matters (`(i, j)` differs from `(j, i)`), and an item cannot pair with itself |
| **Unordered + self** | `for (int j = i; j < n; j++)` | $n(n + 1)/2$ | Order does not matter, and `(i, i)` is allowed (picking two items with replacement) |
| **Unordered distinct** | `for (int j = i + 1; j < n; j++)` | $n(n - 1)/2$ | Order does not matter, and both items must be different (gaps, handshakes, matches) |

Here are the exact pair counts printed by a small program for $n = 1$ through $n = 6$:

{{trace: LNG-08/pairs.trace.md}}

Notice what happens at $n = 1$. Both distinct shapes (`i != j` and `j = i + 1`) run **zero** times because there is no second guest. Check whether your problem guarantees $n \ge 2$ whenever you look for a best pair!

### Example 1 · Closest pair of bus arrival minutes

**The task.** Read `n` ($2 \le n \le 5000$) and `n` bus arrival minutes `t[0]..t[n - 1]` (each `0..1439`). Print the smallest absolute difference `|t[i] - t[j]|` between any two **different** buses (`i != j`). (No midnight wrap-around here. "Change one thing" adds it!)

Distance is symmetric: `|t[i] - t[j]|` equals `|t[j] - t[i]|`. That calls for **unordered distinct pairs**, so use `j = i + 1`:

{{code: LNG-08/closest.teach.cpp region=closest}}

> [!pause] Trace all six pairs before looking
> On `40, 15, 29, 10` (`n = 4`), how many pairs does `j = i + 1` inspect? Which pair sets `best` to its final value?

{{trace: LNG-08/closest.trace.md}}

And on the sample input `closest.in`:

{{trace: LNG-08/closest.run.md}}

Walk through the trace table carefully. When `i = 3` (the last bus, `10`), `j` starts at `i + 1 = 4`. The condition `j < n` (`4 < 4`) is false right away. The inner loop does zero work for the last element. Every pair with `3` — `(0, 3)`, `(1, 3)`, and `(2, 3)` — was already checked when `i` was `0`, `1`, and `2`.

Can we stop early once a gap of `0` appears? Yes. `abs(...)` is never negative, so no pair can beat `0`. In contest code, add `best > 0` to the outer loop condition and `break` out of the inner loop when `best == 0`:

{{code: LNG-08/closest.contest.cpp region=closest}}

Why did `closest.contest.cpp` need `&& best > 0` in the **outer** loop header too? Because `break;` inside the inner loop leaves **only the inner loop**. Watch what happens on a `3 × 4` loop when `j == 2` hits `break;`:

{{code: LNG-08/innerbreak.cpp region=inner}}

{{trace: LNG-08/innerbreak.run.md}}

The inner loop stopped at `j = 2` every time. Yet the outer loop kept going through `i = 0`, `1`, and `2`. To exit both loops at once, guard the outer condition with a flag (`&& best > 0`). You can also return from a helper function (`return;`), or print and `return 0;` in a single-case `main` ([[LNG-06.02]]).

> [!why] Why `j = i + 1` visits every pair of distinct elements exactly once
> Take any two distinct indices `u` and `v` in `0..n - 1` (`u != v`).
>
> - Because `u` and `v` differ, one is strictly smaller. Call the smaller index `lo = min(u, v)` and the larger `hi = max(u, v)`.
> - Now `0 <= lo < hi < n`, so `lo + 1 <= hi < n`.
> - When the outer loop sets `i = lo`, the inner loop walks `j` through `lo + 1, lo + 2, ..., n - 1`. It hits `j = hi` **once**.
> - Could `(i = hi, j = lo)` also appear? No. When `i = hi`, `j` starts at `hi + 1`, already past `lo`.
> - Could `u == v` appear? No. `j` always starts strictly above `i`.
>
> The inner-loop lengths sum to $(n - 1) + (n - 2) + \dots + 1 + 0 = \frac{n(n - 1)}{2}$. On `n = 4`, that is $3 + 2 + 1 + 0 = 6$. It matches `closest.trace.md` row for row. Both `closest.teach.cpp` and `closest.contest.cpp` agreed with a brute-force `j = 0` loop skipping `i == j` on 1,000 random tests and 6 edge cases.

### Example 2 · Ordered pairs: two-round dominance

**The task.** Read `n` ($1 \le n \le 500$) players. Player `i` has two scores: `r1[i]` in round 1 and `r2[i]` in round 2. Count how many **ordered pairs** `(i, j)` with `i != j` satisfy **both** `r1[i] > r1[j]` and `r2[i] > r2[j]` (player `i` strictly beat player `j` in both rounds).

Here `(i, j)` and `(j, i)` mean completely different things! Checking `i` beats `j` does not check `j` beats `i`. That makes it an **ordered distinct** pair problem (`j = 0`, skip `i == j`):

{{code: LNG-08/dominance.teach.cpp region=dom}}

On `dominance.in` (`(10, 20), (15, 12), (25, 22), (10, 25)`):

{{trace: LNG-08/dominance.run.md}}

Player `2` (`25, 22`) beats player `0` (`10, 20`) and player `1` (`15, 12`) in both rounds. That gives two pairs: `(2, 0)` and `(2, 1)`. Player `2` does **not** beat player `3` (`10, 25`) in round 2 (`22 < 25`). Player `0` ties player `3` in round 1 (`10 == 10`).

The contest version saves half the loop iterations. It walks `j = i + 1` once and checks **both** directions inside the same step:

{{code: LNG-08/dominance.contest.cpp region=dom}}

No pair `(i, j)` can have both `i` beating `j` **and** `j` beating `i`. So `else if` is safe and gives the exact same count in half the time. Both versions matched on 1,000 random tournaments and 6 edge cases (including `n = 1` and all ties).

### Printing shapes with nested loops

Nested loops also build 2D text output. Rows sit on the outside and columns on the inside (`CP4-1` §1.6 notes output formatting as a classic warmup [[book:CP4-1:65|(CP4-1, p. 35)]]):

{{code: LNG-08/starbox.cpp region=tri}}

{{trace: LNG-08/starbox.run.md}}

Remember the golden rule of 2D printing: print `'\n'` **once at the end of the outer loop**. Never put it inside the inner loop! In [[LNG-08.05]] we print hollow boxes and check borders cleanly. PAPS also uses nested loops to walk 4 or 8 compass directions `(dx, dy)` on a chess board [[book:PAPS:91|(PAPS, p. 79)]]. The Grids and directions guide `LNG-12` builds that full toolkit.

### What it costs

An unordered pair loop runs $n(n - 1)/2$ times. An all-pairs loop runs $n^2$ times. For $n = 1000$, that is roughly $5 \cdot 10^5$ to $10^6$ steps — effortless. For $n = 10^5$, it is $5 \cdot 10^9$ to $10^{10}$ steps — far too slow! [[LNG-08.02]] turns that into a quick mental calculation before you code. Memory is tiny: only the input lists (`O(n)`).

### Where the picture breaks

- **Guests walk around a room at random; a nested loop marches row by row.** Every `i` finishes its entire inner `j` row before `i` advances by `1`.
- **Two guests can shake hands once for both of them; asymmetric rules require checking direction.** In `dominance`, `(0, 2)` failing does **not** mean `(2, 0)` fails.
- **Reusing the name** `i` **at a party sounds absurd.** In C++, writing `for (int i = 0; ...)` inside `for (int i = 0; ...)` quietly compiles unless `-Wshadow` warns you. The inner `i` hides the outer one!

### Seven small failures

> [!watch] Starting `j = 0` without skipping `i == j`
> In `closest-bug.cpp`, `abs(t[0] - t[0])` gave `0` on the very first step, printing `0` for `40, 15, 29, 10`. Use `j = i + 1` for symmetric pairs, or `if (i == j) continue;` for ordered pairs.

> [!watch] Using `j = i` instead of `j = i + 1` for distinct pairs
> For a closest pair of distinct positions, starting at `j = i` compares each element with itself. Even `[2, 9]` then gives gap 0 instead of 7. Start at `j = i + 1` for unordered pairs. For ordered pairs, visit both directions and skip `j == i`.

> [!watch] Double-counting symmetric pairs with `j = 0, skip i == j`
> If a task asks "how many pairs of friends sum to 10?" and you loop `j = 0` skipping `i == j`, `(0, 3)` and `(3, 0)` both get counted, doubling the answer. Use `j = i + 1` instead (or divide by `2`).

> [!watch] Checking only one direction inside `j = i + 1` for ordered pairs
> On `{(10, 20), (25, 22)}`, checking only whether `i` dominates `j` prints `0` instead of `1`. Player `1` dominated player `0` (`j` beat `i`)! Either loop `j = 0` skipping `i == j`, or check both directions.

> [!watch] Reusing the outer loop variable `i` in the inner loop
> Writing `for (int i = 0; i < n; i++) { for (int i = 0; i < n; i++) ... }` shadows the outer `i`. The inner body can no longer read it. Keep `-Wshadow` turned on ([[LNG-01.04]]):
>
> {{trace: LNG-08/reuse-bug.diag.md}}

> [!watch] Assuming `break;` escapes both loops
> In `innerbreak.cpp`, `if (j == 2) break;` stopped `j`, not `i`, so all three rows still ran. Add a flag condition to the outer loop (`&& best > 0`) or return from a helper function.

> [!watch] Putting `cout << '\n';` inside the inner loop (or forgetting it after)
> Printing a newline after every star turns a triangle into one vertical column; forgetting it after the inner loop squashes the whole pattern onto one line.

### Check yourself

**1. How many pairs does each loop shape visit for** `n = 5`**, and for** `n = 10`**?**

<details class="answer">
<summary>Plug into $n^2$, $n(n - 1)$, $n(n + 1)/2$, and $n(n - 1)/2$</summary>

For `n = 5`: all pairs = `25`, ordered distinct = `20`, unordered with self = `15`, unordered distinct = `10`. For `n = 10`: all pairs = `100`, ordered distinct = `90`, unordered with self = `55`, unordered distinct = `45`.

</details>

**2. In** `closest.teach.cpp`**, why does** `best` **equal** `11` **after pair** `(0, 2)` **and drop to** `5` **only at pair** `(1, 3)` **on** `[40, 15, 29, 10]`**?**

<details class="answer">
<summary>Compute the gap at `(0, 1)`, `(0, 2)`, `(0, 3)`, `(1, 2)`, `(1, 3)`</summary>

The gaps in order are: `(0, 1)` = `25`, `(0, 2)` = `11` (new best), `(0, 3)` = `30`, `(1, 2)` = `14`, `(1, 3)` = `5` (new best), `(2, 3)` = `19`. `15` and `10` sit at indices `1` and `3`, so the loop meets them on the fifth pair.

</details>

**3. For** `dominance.teach.cpp` **on** `(10, 20), (15, 12), (25, 22), (10, 25)`**, list every ordered pair** `(i, j)` **that counts.**

<details class="answer">
<summary>Check which player beats two others in **both** rounds strictly</summary>

Only `(2, 0)` (`25 > 10` and `22 > 20`) and `(2, 1)` (`25 > 15` and `22 > 12`), total `2`. Player `3` ties player `0` in round 1 (`10 == 10`), and loses to player `2` in round 1 (`10 < 25`).

</details>

**4. What does** `innerbreak.cpp` **print? Why do** `(1, 0)` **and** `(2, 0)` **still appear after** `break;` **runs on** `i = 0`**?**

<details class="answer">
<summary>`break;` belongs to the innermost loop that encloses it</summary>

It prints `(0,0) (0,1) | (1,0) (1,1) | (2,0) (2,1) | `. On each `i`, `j = 2` breaks out of the `j` loop only, prints `| `, and advances `i` to the next value.

</details>

**5. You want to count unordered pairs of **different** indices** `(i, j)` **with** `a[i] + a[j] == 0`**. What happens when** `a = [0, 0, 0]` **under** `j = i` **vs** `j = i + 1`**?**

<details class="answer">
<summary>Remember `0 + 0 == 0` counts self-pairs if `j = i`</summary>

With `j = i`, all `6` pairs `(0,0), (0,1), (0,2), (1,1), (1,2), (2,2)` match. With `j = i + 1`, only the `3` distinct pairs `(0,1), (0,2), (1,2)` match. Distinct items require `j = i + 1`.

</details>

**6. In** `closest.teach.cpp`**, what happens when** `n = 1`**? How many pairs are checked?**

<details class="answer">
<summary>Check `j = i + 1` when `i = 0` and `n = 1`</summary>

`j` starts at `1`, and `1 < 1` is false, so **zero** pairs are checked and `best` stays `INT_MAX` (`2147483647`). That is why the statement must guarantee `n >= 2` (or your code must guard `n < 2`).

</details>

### Change one thing

Suppose Example 1's bus times sit on a repeating **24-hour clock** (`1440` minutes per day), so `1435` (`23:55`) and `10` (`00:10`) are only `15` minutes apart, not `1425`. What changes inside the inner loop?

Only the gap formula changes: compute `int d = abs(t[i] - t[j]);` and compare `min(d, 1440 - d)` against `best`! The `j = i + 1` pair structure stays completely untouched because circular gap is still symmetric. Tested on `[1435, 10, 500, 720]`, the updated code printed `15`.
