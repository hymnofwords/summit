## The 60-second version

**What does one trip through the inner loop represent?** For every cell, start each row at column `0`. For each unordered pair of distinct positions, start `j` at `i + 1`. Count the visits before you code.

- Match the inner loop to the English rule: `j = i + 1` for unordered distinct pairs ($n(n-1)/2$), `j = i` when self-pairs count, `j = 0` skipping `i == j` for ordered distinct pairs, and `j = 0` for all $n^2$ pairs ([[LNG-08.01]]).
- Count steps before coding: compare the worst-case product of loop bounds against `10^8` simple ops/sec. Cutting `n^2` in half does **not** save `n = 10^5`, and `n * (n - 1)` overflows `int` at `n = 10^5` ([[LNG-08.02]]).
- Design simulations before typing: name the smallest state, map symbols to integers, clamp deficits with `max(0LL, ...)` and ceilings with `min(cap, ...)`, split messy rules into tiny helpers, and guard invariants with `assert()` ([[LNG-08.03]]).
- Separate simultaneous updates from sequential rules: for simultaneous updates, copy `nxt = cur;`, read `cur`, write `nxt`, and assign `cur = nxt;` at the end of the round. Reversing the loop works only when flow goes strictly one way ([[LNG-08.04]]).
- Check every edge index on paper: inclusive `[L, R]` holds `R - L + 1`, half-open `[L, R)` holds `R - L`, width-`k` windows run `i + k <= n`, copy `int n = (int)v.size();` before subtracting, and keep `i + 1 < n` on the left of `&&` ([[LNG-08.05]]).

## Use this when

**You are on Ladder day 25.** Read [[LNG-08.01]] and solve task 01 (`Closest two clocks`). Pick `j = i + 1` for symmetric pairs and keep `-Wshadow` on so you never reuse `i` inside an inner loop.

**You are on Ladder day 26.** Read [[LNG-08.02]] alongside [[LNG-08.01]]. Before coding any double loop, multiply its max bounds and compare with `10^8` ops/sec. Remember to check *"sum of n² over all test cases"*.

**You are on Ladder day 27.** Read [[LNG-08.03]] and solve task 02 (`Bus stops`). List every state variable, clamp shortfalls at `0` and loads at `cap`, and double-check every clause of the statement literally.

**You are on Ladder day 28.** Read [[LNG-08.04]] and solve task 03 (`Heat plates`). Whenever a problem says *"simultaneously"* or *"at the same instant"*, copy into `nxt = cur;` before writing a single update.

**You are on Ladder day 29.** Read [[LNG-08.05]] and solve task 04 (`Best window`). Trace `n = 1`, `k = 1`, `k = n`, and a winning window at the very right end before submitting.

**Your pair loop prints** `0` **or double-counts every answer.** Check whether `j` started at `0` or `i` instead of `i + 1` ([[LNG-08.01]]).

**Your double loop passes sample tests and hits TLE on hidden tests.** Check `n` (and `t * n^2`) against `10^8` ops/sec, remove `endl` / `sqrt` / copies from the inner loop, and check whether `j += i` (harmonic) or `break` on `1LL * i * j > n` applies ([[LNG-08.02]]).

**Your simulation passes small samples and fails one hidden case.** Check every clamp (`max(0LL, ...)`, `min(cap, ...)`), check rule order inside one tick, and add `assert()` on every range invariant ([[LNG-08.03]], [[LNG-08.04]]).

**Your answer changes depending on whether the best element sits first or last.** Check `< n - k` vs `i + k <= n`, `>` vs `>=` tie-breaking, and `0`-based vs `1`-based output shifts ([[LNG-08.05]]).

**Not this article:**
- Single loops (`for`, `while`, `do`, `break`, `continue` basics): [[LNG-07]].
- Vectors, indexing, and frequency arrays in full: [[LNG-10]].
- 2D grids and compass direction arrays (`dx`, `dy`): `LNG-12`.
- Formal Big-O notation and constraint tables: `CPX-01`.
- Harder multi-rule simulations and stress testing: `ADH-02`, `CON-03`, and `CON-08`.

## When you're stuck on a problem like this

Walk down these eight questions in order. Stop at the first one that exposes the bug.

1. **Are pairs symmetric or ordered, and can** `i == j`? Match the four shapes in [[LNG-08.01]] word for word.
2. **How many times does the innermost line run on max constraints?** Multiply loop bounds (including `t` unless summed), and check pair counts against `int` overflow ([[LNG-08.02]]).
3. **Did I accidentally reuse** `i`**, or expect** `break;` **to leave both loops?** Compile with `-Wshadow` and guard the outer loop when breaking early ([[LNG-08.01]]).
4. **What are my state variables and their valid ranges?** Write `assert()` for every lower and upper bound at the end of every tick ([[LNG-08.03]]).
5. **Can any quantity go negative or pass a cap?** Wrap deficits in `max(0LL, ...)` and resources in `min(cap, ...)` inside the step that updates them ([[LNG-08.03]]).
6. **Should updates read the old round or the new round?** Use `nxt = cur;` for simultaneous updates, and match rule order inside each tick ([[LNG-08.04]]).
7. **Does my loop hit** `n = 1`**,** `k = 1`**,** `k = n`**, and the final element** `n - 1`? Replace `< n - k` with `i + k <= n` and `v.size() - k` with signed `int n` ([[LNG-08.05]]).
8. **Are my inputs and outputs 1-based while my array is 0-based?** Shift `- 1` once on input and `+ 1` once on output, never inside formulas ([[LNG-08.05]]).

## Cheat card

**Picking the right pair loop.**

| Wording in the statement | Inner loop | Exact count |
|---|---|---:|
| Every `(i, j)`, self allowed, order matters | `for (int j = 0; j < n; j++)` | $n^2$ |
| Different `i != j`, order matters | `j = 0`, `if (i == j) continue;` | $n(n - 1)$ |
| Order does not matter, self allowed | `for (int j = i; j < n; j++)` | $n(n + 1)/2$ |
| Two different items, order does not matter | `for (int j = i + 1; j < n; j++)` | $n(n - 1)/2$ |

**Write it like this.**

| You want | You write |
|---|---|
| Pair count without `int` overflow | `1LL * n * (n - 1) / 2` |
| Exit both loops early on success | `for (int i = 0; i < n && !done; i++)` |
| Harmonic multiple loop (`~n ln n`) | `for (int i = 1; i <= n; i++) for (int j = i; j <= n; j += i)` |
| Safe early stop on product | `if (1LL * i * j > n) break;` |
| Clamp shortfall to zero (`long long`) | `max(0LL, need - have)` |
| Simultaneous array update | `vector<long long> nxt = cur; /* read cur, write nxt */ cur = nxt;` |
| Safe swap without losing old value | `swap(a, b);` (or `int tmp = a; a = b; b = tmp;`) |
| Contiguous width-`k` windows | `for (int i = 0; i + k <= n; i++)` |
| Safe signed size before subtracting | `int n = (int)v.size();` |
| Guard neighbour access `a[i + 1]` | `if (i + 1 < n && a[i] == a[i + 1])` |
| Inclusive `[L, R]` length | `R - L + 1` (half-open `[L, R)` is `R - L`) |
| 0-based `[s, s + k - 1]` to 1-based output | `s + 1` and `s + k` |

**Snippets:** keep these idioms in memory; every one is shorter than three lines.

**The three most common bugs.** Using `j = 0` or `j = i` when the statement says two *different* items (or leaving `int i` shadowed inside the inner loop). Updating `cur` in place during a simultaneous round (or checking `hull <= 0` after shield regen). Writing `start < n - k` or `v.size() - k`, which silently drops the last window or wraps below zero when `k > n`.

### Practice assignment · Four problems

Each task asks for one complete C++20 program using only what you learned up to `LNG-08` (plus `vector` / `string` basics shown in the article). Together they practise symmetric pair loops with circular wrap-around (01), clamped state-machine simulation (02), simultaneous snapshot updates with `nxt = cur;` (03), and off-by-one window bounds with tie-breaking and negative numbers (04). Plan about an hour for all four.

**Before you code each task:** check step count against `10^8` ops/sec, write down the state range invariants, and pick one edge test (`n = 1`, `0`, all equal, or winner at the end) to trace by hand.

**Run your code locally.** Open `learn/work/LNG-08/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Closest two clocks

Given `n` clock times in `HH:MM` format (`00:00` to `23:59`, `2 <= n <= 500`), find the smallest difference in minutes between any two **different** entries, going the shorter way around the 24-hour clock (`1440` minutes).

**Input** — First line: `n`. Next `n` lines: one time `HH:MM` each.

**Output** — One integer: the minimum circular gap in minutes.

**Sample input**

```input
3
23:50
00:05
12:00
```

**Sample output**

```output
15
```

Converting to minutes past midnight gives `1430`, `5`, and `720`. The circular gap between `1430` (`23:50`) and `5` (`00:05`) is `min(1425, 1440 - 1425) = 15`.

<details class="spoiler">
<summary>Hint for 01</summary>

Convert each `HH:MM` into `h * 60 + m` (reading `int h, m; char colon; cin >> h >> colon >> m;`). Loop over unordered distinct pairs `0 <= i < j < n` with `j = i + 1`, compute `int d = abs(t[i] - t[j]);`, and update `best = min(best, min(d, 1440 - d));`.

</details>

<details class="spoiler">
<summary>More test cases for 01 (check your edge cases)</summary>

**Test 1** — Opposite sides of the clock (`720` min)

```input
2
00:00
12:00
```

```output
720
```

**Test 2** — Duplicate clock times (`0` gap)

```input
3
08:30
14:15
08:30
```

```output
0
```

**Test 3** — Wrap-around `23:59` to `00:01` (`2` min)

```input
4
00:01
06:00
18:00
23:59
```

```output
2
```

**Test 4** — `01:00` and `23:30` (`90` min)

```input
2
01:00
23:30
```

```output
90
```

</details>

<details class="spoiler">
<summary>02 · Bus stops (open when ready)</summary>

A bus with capacity `cap` starts **empty** (`riders = 0`) and visits `stops` stops in order. At each stop, **first** up to `off` riders get off (never more than currently on the bus). **Then** up to `want` riders try to board; any who do not fit are turned away. Print three numbers: final `riders`, total turned away, and peak `riders` ever reached.

**Input** — First line: `stops` (`0 <= stops <= 10^5`) and `cap` (`0 <= cap <= 10^9`). Next `stops` lines: `off want` (`0 <= off, want <= 10^9`).

**Output** — One line: `riders turnedAway peak`.

**Sample input**

```input
4 10
0 6
2 8
10 5
1 3
```

**Sample output**

```output
7 2 10
```

Stop 1: `0` off, `6` board (`riders = 6, peak = 6`). Stop 2: `2` off (`4`), `8` want, `6` fit (`10`), `2` turned away (`peak = 10`). Stop 3: `10` off (`0`), `5` board (`5`). Stop 4: `1` off (`4`), `3` board (`7`). Final: `7 2 10`.

<details class="spoiler">
<summary>Hint for 02</summary>

Use `long long` for `riders`, `turnedAway`, `peak`, `off`, and `want`! At each stop: `riders = max(0LL, riders - off);` first, then `long long board = min(want, cap - riders); riders += board; turnedAway += want - board; peak = max(peak, riders);`. Notice `assert(0 <= riders && riders <= cap);` holds after every stop!

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — `stops = 0` (zero iterations)

```input
0 10
```

```output
0 0 0
```

**Test 2** — `cap = 0` (all turned away)

```input
2 0
5 4
0 3
```

```output
0 7 0
```

**Test 3** — Large `10^9` counts (needs `long long`)

```input
3 1000000000
500 800000000
0 500000000
900000000 100
```

```output
100000100 300000000 1000000000
```

**Test 4** — `off` exceeds current riders (clamp to `0`)

```input
3 5
10 4
0 4
2 1
```

```output
4 3 5
```

</details>

</details>

<details class="spoiler">
<summary>03 · Heat plates (open when ready)</summary>

`n` metal plates hold temperatures `a[0]..a[n - 1]`. For `rounds` ticks, **all plates update at the same instant**: each plate's new value is `floor((left + self + right) / 3)`. A missing neighbour past the left or right edge counts as the plate's **own** temperature (`left = cur[0]` for `i = 0`, `right = cur[n - 1]` for `i = n - 1`). Print the `n` final temperatures on one line.

**Input** — First line: `n` (`1 <= n <= 200`) and `rounds` (`0 <= rounds <= 200`). Second line: `n` integers (`0 <= a[i] <= 10^9`).

**Output** — One line: `n` space-separated final temperatures.

**Sample input**

```input
4 1
90 0 0 0
```

**Sample output**

```output
60 30 0 0
```

In round 1 from `[90, 0, 0, 0]`: plate 0 gets `(90 + 90 + 0) / 3 = 60`, plate 1 gets `(90 + 0 + 0) / 3 = 30`, plate 2 gets `(0 + 0 + 0) / 3 = 0`, plate 3 gets `(0 + 0 + 0) / 3 = 0`. Every cell read the **old** snapshot!

<details class="spoiler">
<summary>Hint for 03</summary>

Inside the `rounds` loop, allocate `vector<long long> nxt(n);`. Compute `left = (i > 0 ? cur[i - 1] : cur[i]);` and `right = (i + 1 < n ? cur[i + 1] : cur[i]);`. Set `nxt[i] = (left + cur[i] + right) / 3;`. After finishing all `i`, assign `cur = nxt;`. Remember `long long` because `3 * 10^9` overflows `int`!

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — Two simultaneous rounds

```input
4 2
90 0 0 0
```

```output
50 30 10 0
```

**Test 2** — `n = 1` (both edges use self)

```input
1 5
42
```

```output
42
```

**Test 3** — `rounds = 0` (unchanged output)

```input
3 0
10 20 30
```

```output
10 20 30
```

**Test 4** — `3 * 10^9` sum (needs `long long`)

```input
3 1
1000000000 1000000000 1000000000
```

```output
1000000000 1000000000 1000000000
```

**Test 5** — Symmetric heat pulse for 3 rounds

```input
5 3
0 0 90 0 0
```

```output
13 20 23 20 13
```

</details>

</details>

<details class="spoiler">
<summary>04 · Best window (open when ready)</summary>

Given `n` integer readings (possibly negative) and window width `k` (`1 <= k <= n <= 2000`), find the contiguous window of `k` readings with the **largest** sum. Break ties by choosing the **earliest** window. Print the sum and its **1-based inclusive** range `L R`.

**Input** — First line: `n` and `k`. Second line: `n` integers (`-10^9 <= a[i] <= 10^9`).

**Output** — One line: `bestSum L R`.

**Sample input**

```input
6 3
4 1 7 2 5 6
```

**Sample output**

```output
14 3 5
```

The four width-3 windows are `[4, 1, 7] = 12`, `[1, 7, 2] = 10`, `[7, 2, 5] = 14`, and `[2, 5, 6] = 13`. The winner is `14` at 1-based days `3 5`.

<details class="spoiler">
<summary>Hint for 04</summary>

Start `long long bestSum = LLONG_MIN;` (not `0` or `-1`, because readings can be negative!). Loop `for (int s = 0; s + k <= n; s++)`, sum `a[s..s + k - 1]` in `long long`, update on strict `>` (`sum > bestSum`), and print `bestSum << ' ' << (bestStart + 1) << ' ' << (bestStart + k)`.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — `n = 1, k = 1`, negative value

```input
1 1
-5
```

```output
-5 1 1
```

**Test 2** — `k = n` with `4 * 10^9` sum (`long long`)

```input
4 4
1000000000 1000000000 1000000000 1000000000
```

```output
4000000000 1 4
```

**Test 3** — All negative numbers

```input
5 2
-10 -2 -3 -5 -1
```

```output
-5 2 3
```

**Test 4** — Tie-break keeps earliest window (`1 2`)

```input
5 2
5 5 1 5 5
```

```output
10 1 2
```

**Test 5** — Tie at `k = 1` (`2 2`)

```input
4 1
-9 -4 -7 -4
```

```output
-4 2 2
```

</details>

</details>

### Where to return if you get stuck

- **Problem 01** (pair loops & wrap-around): [[LNG-08.01]] and its "Change one thing" section.
- **Problem 02** (clamping & state invariants): [[LNG-08.03]] and `LNG-04.02` (`long long` ranges).
- **Problem 03** (simultaneous updates & `nxt = cur;`): [[LNG-08.04]].
- **Problem 04** (window bounds, `LLONG_MIN`, tie-breaking & 1-based shift): [[LNG-08.05]].
- **If a loop feels too slow:** check the `10^8` budget table in [[LNG-08.02]].
