---
id: NT-02.06
title: "Divisor lists for all n by a harmonic loop (n ln n)"
level: L3
hard: false
prereqs: [NT-02.01, NT-01.05]
cues: ["divisor lists for all numbers up to N", "harmonic loop", "for d, for multiples of d", "N ln N", "harmonic series", "sieve of divisors", "add d to every multiple", "count how many array elements divide each value", "multiples of d in an array", "divisor list memory", "flat array with offsets", "k-th divisor of x", "sigma for all n by adding divisors", "inverse of the sqrt enumeration", "work N/1 + N/2 + ... + N/N"]
---

> [!story] The chime timetable
> Marek winds the clocks in a tall tower. The tower has a chime for every number from 1 to 12. Chime `d` rings in every `d`-th minute: chime 1 rings every minute, chime 2 every second minute, chime 3 every third, and so on. A visitor stands in the tower at minute 12 and hears chimes 1, 2, 3, 4, 6 and 12. They ask: "Which minutes did chime 5 ring in?" and also, the other way round, "Which chimes rang in minute 12?" Marek keeps the timetable twelve minutes long, one row per chime, and finds that the second question is a column read off the same timetable.

A timetable with one row per `d` and a dot at every multiple of `d` is a table of divisibility. Reading a row gives the multiples of `d`. Reading a column gives the **divisors** of that minute. Building the whole table costs very little, because the total number of dots is about `N ln N`, far fewer than the `N²` cells. This article uses the harmonic sum behind that fact, builds a list of divisors for every number up to `N`, and shows a second use, counting how many array elements divide each value.

### The picture: a chime timetable

> [!picture] Rows are chimes, columns are minutes
> Row `d` has a dot in every column that is a multiple of `d`. Row 1 is full, row 2 has every second column, row `N` has one dot. A column `m` has dots exactly in the rows that divide `m`. Counting dots by rows: `N/1 + N/2 + ... + N/N`. That is the **work** of marking the timetable and also the **size** of all the divisor lists together.
>
> | In the tower | In a program |
> |---|---|
> | chime `d` | the outer loop variable `d` |
> | ringing in every `d`-th minute | the inner loop `m = d, 2d, 3d, ...` |
> | a dot | one step of the inner loop |
> | the column of minute `m` | the divisor list of `m` |
> | rows read in order from 1 upwards | each list is built already sorted |
> | the dots in all | `N/1 + N/2 + ... + N/N`, about `N ln N` |
> | the empty cells | the pairs `(d, m)` where `d` does not divide `m`: never visited |

![A table with twelve rows for the chimes 1 to 12 and twelve columns for the minutes 1 to 12. A dot sits where the minute is a multiple of the chime. Column 12 has dots in rows 1, 2, 3, 4, 6 and 12.](img/chimes.svg)

Here is the harmonic loop for `N = 12`, one chime at a time, and the lists it builds.

{{trace: NT-02/harmonic.trace.md}}

The loop made 35 steps in all. The plain method of trying every pair `(d, m)` would make 144. As `N` grows, the gap grows fast.

### The idea in plain words

**Turn the question round.** To list the divisors of every number, do not ask "which `d` divide this `m`?" for each of the `N` numbers (that costs `N` checks for each, or `√m` with the trick of [[NT-01.05]]). Ask the other way: "for this `d`, which numbers does it divide?" The answer is known without any test: `d, 2d, 3d, ...`. Walk through those and push `d` onto each one's list.

**Sorted for free.** The outer loop takes `d` in increasing order, so every list receives its divisors in increasing order. No sort is needed.

**The cost: a harmonic sum.** For a fixed `d` the inner loop runs `⌊N / d⌋` times. The total is `N/1 + N/2 + ... + N/N`, which is `N` times the harmonic number `H_N = 1 + 1/2 + ... + 1/N`. The harmonic number is about `ln N + 0.577`, so the total is about `N ln N`. For `N = 10⁶` that is about 14 million steps.

**Memory is the same number.** Each step pushes one entry. The lists hold `N ln N` integers in all, about 14 million for `N = 10⁶`, or 56 megabytes of integers. A `vector` per number adds a header and allocation overhead for a million vectors, so a flat array with offsets is leaner.

**Many uses.** The same double loop, with something other than "push `d`" in the body, gives other tables: add `d` to `sigma[m]` for the sum of divisors, add 1 to `count[m]` for the number of divisors, or add the count of `d` in an array to every multiple.

**When not to use it.** The loop needs a table of size `N`. If the numbers go up to `10¹²`, use the factorisation of [[NT-02.03]] and build the divisors from the exponents. The harmonic loop is the tool for `N` up to about `10⁷`.

### A tiny example by hand

Build the lists for `N = 6`.

- `d = 1`: push 1 onto 1, 2, 3, 4, 5, 6.
- `d = 2`: push 2 onto 2, 4, 6.
- `d = 3`: push 3 onto 3, 6.
- `d = 4`: push 4 onto 4.
- `d = 5`: push 5 onto 5.
- `d = 6`: push 6 onto 6.

The lists: 1: `[1]`, 2: `[1, 2]`, 3: `[1, 3]`, 4: `[1, 2, 4]`, 5: `[1, 5]`, 6: `[1, 2, 3, 6]`. The number of steps is `6 + 3 + 2 + 1 + 1 + 1 = 14`.

The third divisor of 6 is `list[6][2] = 3`. The fourth is 6. The fifth does not exist.

### The precise version

The loop that builds a vector of divisors for every number:

{{code: NT-02/kth.teach.cpp region=solve}}

Two lines carry all the weight: the outer `d` from 1 to `n`, and the inner `m` from `d` in steps of `d`. Every divisor is visited once per multiple.

The measured work matches the harmonic sum closely.

{{code: NT-02/harmonic.run.md}}

For `N = 10⁶` the loop made 13,970,034 steps, only about one per cent above `N ln N` (13,815,511). The naive double loop over all pairs would make a trillion. The last column shows that the harmonic loop does a thousandth of one per cent of that work.

### Why it works

**In one breath.** Every pair `(d, m)` with `d` dividing `m` is visited exactly once, and there are about `N ln N` such pairs.

**The full argument.** We prove the visit rule and the count.

*Claim 1: the loop pushes `d` onto the list of `m` exactly when `d` divides `m`, and exactly once.* If `d` divides `m`, then `m = kd` with `1 ≤ k ≤ N / d`, so the inner loop for `d` reaches `m` at step `k`, once. If `d` does not divide `m`, then `m` is not of the form `kd`, and the inner loop for `d` never lands on it.

*Claim 2: every list is sorted in increasing order.* The pushes to a given list come from different values of `d`, one for each divisor, and the outer loop takes them in increasing order. So the list is in increasing order.

*Claim 3: the total work is `Σ_{d=1}^{N} ⌊N/d⌋ ≤ N · H_N ≈ N ln N`.* The inner loop for `d` runs `⌊N / d⌋` times. The sum is at most `N Σ 1/d`. Compare `Σ 1/d` with the area under `1/x`: each term `1/d` is at most the integral of `1/x` from `d - 1` to `d` for `d ≥ 2`, so `H_N ≤ 1 + ln N`. So the sum is at most `N (1 + ln N)`.

**Check on the tiny example.** For `N = 6` the sum is `6 + 3 + 2 + 1 + 1 + 1 = 14`, and `6 (1 + ln 6) ≈ 16.75` is an upper bound that is not far off.

### What it costs

Time: `O(N log N)`. Memory: `O(N log N)` integers for the lists. For `N = 10⁶`: about 14 million entries, which is 56 MB of integers. For `N = 10⁷` the lists would take about 650 MB, which is too much. If you only need a sum or a count, keep one number per `m`, not a list; the memory is then `O(N)`.

### Example problem E1: the k-th divisor

> **Problem.** You are given `N` and `Q` queries. Each query is a pair `x, k`. Print the `k`-th smallest divisor of `x`, or `-1` if `x` has fewer than `k` divisors.
>
> Limits: `1 <= x <= N <= 10^6`, `1 <= Q <= 10^5`, `1 <= k <= 10^6`.
>
> Sample input: `12 4`, then the queries `12 1`, `12 6`, `12 7` and `7 2`. Sample output: `1`, `12`, `-1` and `7`.

**Plan.**
1. **Lists.** Build the divisor list of every number up to `N` with the harmonic loop.
2. **Query.** The answer is the `k`-th entry (1-based) of the list of `x`, or `-1` if the list is shorter.
3. **Output.** One line per query.

{{code: NT-02/kth.teach.cpp region=solve}}

The program was compared with a brute-force program that tries every integer up to `x` for each query. The 1,000 random inputs have 1 to 6 queries, with `N` equal to 12, 60 or 500, and `k` from 1 to 9. The hand-made inputs include `N = 1` with the queries `(1, 1)` and `(1, 2)`, the first, sixth and seventh divisors of 12, the second and third divisors of a prime (7), the ninth divisor of 100 and the seventh of 64, the second divisor of 97, the 24th and 25th of 360, and the fourth and eighth of 30.

**Cost.** `O(N log N + Q)` time, `O(N log N)` memory.

**Contest version.** One flat array with an offset for every number, filled in two passes: first count the divisors of each number, then place them. It avoids a million small allocations and keeps all lists next to each other in memory.

{{code: NT-02/kth.contest.cpp region=snippet}}

The first pass adds one to `start[m + 1]` for every divisor of `m`. A prefix sum turns the counts into start positions, so the list of `m` lives at `flat[start[m] .. start[m + 1] - 1]`. The second pass walks the same double loop and writes each divisor at `fill[m]++`, again smallest first.

### Example problem E2: who divides me?

> **Problem.** You are given `n` integers `a_i` with `1 <= a_i <= 10^6`. For each `i`, print how many elements of the array (including `a_i` itself, and counting repeated values each time) divide `a_i`.
>
> Limits: `1 <= n <= 2 · 10^5`.
>
> Sample input: `5` and `6 3 2 1 6`. Sample output: `5`, `2`, `2`, `1`, `5`.

For the value 6, the elements that divide it are 6, 3, 2, 1 and 6: five of them. For 3: the elements 3 and 1. For 1: only 1.

**Plan.** Let `present[d]` be the number of array elements equal to `d`. Run the harmonic loop **only for values that occur**: for each such `d`, add `present[d]` to the answer of every multiple of `d`. At the end `dividers[v]` is the count for the value `v`.

{{code: NT-02/divcount.teach.cpp region=solve}}

The skip `if (present[d])` saves work when the array has few distinct values. The worst case is the full harmonic cost, about `N ln N` for `N = 10⁶`.

The program was compared with a brute-force program that checks every pair of elements. The 1,000 random inputs have 1 to 10 numbers from 1 to 12, from 1 to 60 or from 1 to `10⁶`. The hand-made inputs include one element equal to 1, one element equal to `10⁶`, three equal 2s, `1 2 3 6`, the sample `6 3 2 1 6`, the chain `12 8 4 2`, the pair of primes `999983 1 999983`, and six ones.

**Cost.** `O(n + M log M)` with `M` the largest value.

**Contest version.** For each element, list the divisors in `O(√a)` and look up how many array elements have each divisor. The cost is `O(n √M)`, which is slower when `n` is large but needs no table beyond `present`.

{{code: NT-02/divcount.contest.cpp region=snippet}}

The partner divisor `x / d` is added too, unless it is the same number (`d * d == x`), which would count a square root twice.

### Where the picture breaks

- **A tower has twelve chimes.** The picture is a small table, and it suggests that the table is read by looking at it. In a program the lists are stored, and the storage is the real cost. The timetable for `N = 10⁷` has 160 million dots.
- **A column is the whole story of a minute.** The picture shows the divisors of each number. It does not show which divisors are *useful*. For many problems only the count or the sum of the column matters, and storing the column is waste.
- **Chimes ring in order.** Marek's tower plays the minutes one after the other. The program may take the rows in any order if it only counts, but it needs increasing order of `d` to get sorted lists.
- **Dots are free to place.** On paper a dot costs nothing. In a program each dot is a memory write and often a cache miss, and for a large table that dominates the time.

### Mistakes and misconceptions

> [!watch] Swapping the two loops
> Writing `for m ... for d ...` and testing `m % d == 0` looks like the same table, but it costs `N²` tests. The loop over multiples, `m += d`, skips every non-divisor without looking at it.

> [!watch] Starting the inner loop at `2d`
> The multiple `d` itself is a divisor of `d`. If the inner loop starts at `2d`, the number never lists itself. For `σ` this leaves out the term `n`. Start at `m = d`.

> [!watch] An array of size `N` instead of `N + 1`
> The number `N` is a valid index. `vector<...> divisors(N)` has indices up to `N - 1`, and the last write goes out of bounds. Allocate `N + 1` entries.

> [!watch] Too much memory for the lists
> For `N = 10⁷` the lists hold about 160 million integers, over 600 MB. Check the memory limit before choosing this method. If only the count or sum is needed, store one number per `m` and use `O(N)` memory.

> [!watch] Pairs of divisors counted twice
> In the `O(√a)` method, the divisors come in pairs `d` and `a / d`. For a perfect square the two are equal at `d = √a`. Adding both counts that divisor twice. Test `d != a / d` before adding the partner.

> [!watch] Using an `int` for a total over many numbers
> One value of `σ(m)` for `m` up to `10⁷` is below about `5 · 10⁷` and fits in an `int`. The total of `σ` over all `m` up to `10⁷` is about `8 · 10¹³`, and a count of pairs can be larger still. Use `long long` for any quantity that adds up many numbers.

> [!watch] Building the lists for every test case
> If there are many test cases, build the lists once, for the largest `N`, before reading them. Rebuilding each time costs `N log N` per case.

**Count the writes two ways.** For N = 6, the six divisors visit 6, 3, 2, 1, 1 and 1 multiples respectively. That is 14 insertions. The completed lists for 1 through 6 have lengths 1, 2, 2, 3, 2 and 4, also totalling 14. The two sums count the same pairs (divisor, multiple). This gives a useful check on both loop endpoints.

### Check yourself

**1. Predict.**
What is the divisor list of 12, and how many steps does the harmonic loop spend on `d = 3` when `N = 12`?

<details class="answer">
<summary>Show answer</summary>

The list is `[1, 2, 3, 4, 6, 12]`. For `d = 3` the inner loop visits 3, 6, 9 and 12, which is four steps, as the trace shows.

</details>

**2. Find the bug.**
A program starts the inner loop at `m = 2 * d`. What does the list of 6 look like?

<details class="answer">
<summary>Show answer</summary>

Every number loses itself from its own list. The list of 6 becomes `[1, 2, 3]` instead of `[1, 2, 3, 6]`, since `d = 6` visits nothing (its first multiple 12 is beyond `N = 6`). The program would answer `-1` for the fourth divisor of 6.

</details>

**3. Another bug.**
A program stores `divisors` as `vector<vector<int>> divisors(n)` and then runs the loops up to `n`. What happens?

<details class="answer">
<summary>Show answer</summary>

The last valid index is `n - 1`, and the loop writes to `divisors[n]`. That is out of bounds: undefined behaviour, or an exception in a checked build. The fix is `divisors(n + 1)`.

</details>

**4. Count the work.**
Estimate the number of steps of the harmonic loop for `N = 10⁵`.

<details class="answer">
<summary>Show answer</summary>

About `N ln N = 10⁵ · 11.5 = 1.15 · 10⁶`. The measured value for `N = 10⁵` is 1,166,750, a little above, as the table shows (the extra `0.577 N` comes from the constant in the harmonic number).

</details>

**5. Memory.**
How many integers do the divisor lists hold for `N = 10⁶`, and what would you do for `N = 10⁷` if only `d(m)` is needed?

<details class="answer">
<summary>Show answer</summary>

About 13.97 million integers, which is 56 MB. For `N = 10⁷` do not store lists. Keep one array `count[m]` and run `++count[m]` in the inner loop, which uses `O(N)` memory, or build it from the badge table of [[NT-02.02]].

</details>

**6. Which method?**
You have `n = 10⁵` values up to `10⁶` and want, for each one, the number of array elements that divide it. Compare the harmonic method with the `√a` method.

<details class="answer">
<summary>Show answer</summary>

The harmonic method costs about `10⁶ · 14 = 1.4 · 10⁷` steps. The `√a` method costs up to `n · 2 · 10³ = 2 · 10⁸` steps for values near `10⁶`. Both are fast enough, the harmonic one is about ten times cheaper here. If `n` were small, such as 100, the `√a` method would win, since it does not touch a table of a million entries.

</details>

### Variants and extensions

- **Sum of divisors for all numbers.** Add `d` to `sigma[m]` instead of pushing it: `O(N)` memory and the same time.
- **Number of divisors for all numbers.** Add 1 to `count[m]`.
- **Multiples of the values present.** For each `d` that occurs in an array, look at the multiples and count or add up the values found there. This is the pattern of E2 with the roles swapped.
- **Largest value dividing each element.** Run the outer loop downwards and write only if the slot is empty.
- **Inclusion-exclusion by divisors.** Counting numbers by their gcd with something uses the divisor lists and a sum over them ([[NT-04.06]] covers the Möbius form).
- **Cache effects.** For large `N`, process the multiples in blocks, so that the writes stay in cache.

### What to practise next

- **Drill 1:** build the lists for `N = 30` by hand and compare with a program.
- **Drill 2:** print, for `N` up to `10⁶`, the number whose list is the longest, and check it against [[NT-02.04]].
- **Drill 3:** change E2 to ask how many **other** elements divide each value (excluding itself, but counting equal values).

### Quick recap

- Turn the question round: for each `d`, visit its multiples `d, 2d, 3d, ...`.
- Taking `d` in increasing order builds every list already sorted.
- The work is `N/1 + N/2 + ... + N/N`, about `N ln N`: 14 million for `N = 10⁶`.
- The lists hold the same number of entries, so memory is `O(N log N)`; use a flat array with offsets, or keep only a count or sum.
- Start the inner loop at `m = d`, allocate `N + 1` entries, and build once for the largest `N`.
- The same double loop gives `σ`, `d`, and counts over arrays with a small change in the body.
