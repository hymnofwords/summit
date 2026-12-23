---
id: DP-02.06
title: "Faster transitions with prefix sums, and top-down against bottom-up"
level: L4
hard: false
prereqs: [DP-02.02]
cues: ["prefix sums speed up DP", "transition sums over a window", "sliding window sum in a DP", "counting ways with many step sizes", "dp[i] is the sum of the previous k values", "difference of prefix sums", "top-down versus bottom-up", "memoisation with a hash map", "only the reachable states", "state space is sparse", "recursion depth", "convert recursion to a loop", "order of the loops", "reduce n with divide operations", "states are floor(n / 2^a 3^b)"]
---

> [!story] Two ways a DP can be too slow
> A frog climbs a staircase of `n = 10^6` steps. From any step it may jump 1 up to `k = 1000` steps, and some steps are broken. The number of ways to reach step `i` is the sum of the ways for the `k` steps below it. That is a thousand additions per step, `10^9` in all, far too slow for a table that is otherwise easy.
>
> A number `n = 10^12` must be reduced to 1 by subtracting 1, halving an even number, or dividing a multiple of 3 by 3. A table over `1..n` is impossible. But a recursion that remembers only the values it actually meets needs a few hundred of them.

These are two ways of speeding up a DP. In the first, the table is fine but each cell does too much work: a **running sum** makes it one subtraction. In the second, the table has too many cells but the problem only needs a few: **top-down** evaluation with memory visits only those. Knowing when to use each is part of choosing the order of a DP.

### The picture: a bus that adds the last `k` passengers

> [!picture] An odometer for a window
> Recall the odometer from prefix sums: the distance between two places is the difference of two readings. A DP value that is "the sum of the last `k` values" is the same thing. Keep an odometer that adds up all values so far. Then the sum over any window of `k` values is one reading minus another.
>
> | On the road | In the program |
> |---|---|
> | the odometer reading at stop `i` | `prefix[i] = ways[0] + ... + ways[i - 1]` |
> | the distance between two stops | a difference of two readings |
> | the window of the last `k` steps | `prefix[i] - prefix[i - k]` |
> | the odometer never goes backwards | the prefix array is built as the DP is filled |
> | a broken stair | `ways[i] = 0`, which still adds 0 to the odometer |

![The stairs 0 to 6 with the number of ways in each: 1, 1, 2, 4, 0 (broken), 6, 10. A bracket over stairs 3, 4 and 5 marks the window of three stairs for stair 6, and the text says prefix of 6 minus prefix of 3. Below, a row of boxes n, n / 2, n / 3, n / 4, n / 6, n / 9 shows the few values the recursion visits.](img/stairs.svg)

### The idea in plain words

**Fast transitions.** If `dp[i]` is a sum over a block of earlier cells, keep a running total. Then each cell costs a subtraction, not `k` additions. The new `dp[i]` also feeds the running total.

**Top-down.** Write the DP as a recursive function. Memoise it, so each distinct argument is computed once. The recursion only visits the arguments it needs. For some problems that is a tiny fraction of the table.

**Bottom-up.** Fill the table in an order where every cell's inputs come first. It has no recursion, no hash table, and is usually fastest when most cells are needed.

**Which one.** Use bottom-up when the table is dense and small enough to hold. Use top-down when the state space is huge but the reachable states are few, or when the order is awkward.

### A tiny example by hand

Stairs 0 to 6, jumps of 1 to 3, stair 4 broken. How many ways to reach stair 6?

- `ways[0] = 1`. `ways[1] = 1`. `ways[2] = 1 + 1 = 2`. `ways[3] = 1 + 1 + 2 = 4`.
- `ways[4] = 0`, broken. `ways[5] = ways[2] + ways[3] + ways[4] = 2 + 4 + 0 = 6`.
- `ways[6] = ways[3] + ways[4] + ways[5] = 4 + 0 + 6 = 10`.

With prefix sums, `prefix[i]` holds the sum of the first `i` values: `prefix = 0, 1, 2, 4, 8, 8, 14, ...`. Then `ways[6] = prefix[6] - prefix[3] = 14 - 4 = 10`. One subtraction replaces three additions.

For the shrinking number, take `n = 10`. The recursion `fewest(n) = min(n % 2 + 1 + fewest(n / 2), n % 3 + 1 + fewest(n / 3))` meets 10, then 5 and 3, then 2 and 1, and stops. Five values: `fewest(10) = 3` (the path 10, 9, 3, 1).

### The precise version

**Prefix sums for a window.** For `ways[i] = sum of ways[j]` over `j = i - k .. i - 1` (clamped at 0), unless step `i` is broken:
1. `prefix[0] = 0` and `prefix[i + 1] = prefix[i] + ways[i]`.
2. `ways[i] = prefix[i] - prefix[max(0, i - k)]`, taken modulo the prime.

{{code: DP-02/stairs.teach.cpp region=solve}}

**Top-down with memory.** `fewest(n)` is `0` for `n <= 1`. Otherwise it is the best of two plans: subtract 1 until `n` is even and halve, or subtract until divisible by 3 and divide. Subtracting more than that between divisions never helps, so only `n / 2` and `n / 3` (rounded down) are ever needed.

{{code: DP-02/reduce.teach.cpp region=solve}}

**Choosing the direction.** Both directions fill the same states from the same recurrence. The difference is who decides the order.

| | Bottom-up | Top-down |
|---|---|---|
| order | you choose it (loops) | the recursion finds it |
| states visited | all | only needed ones |
| memory | an array | a map or array |
| risks | wrong loop order | deep recursion, slow maps |
| good for | dense tables | sparse or huge state spaces |

Rules to remember:

1. **Build the prefix array as you go.** `prefix[i + 1]` needs `ways[i]`, so fill them together.
2. **Subtract carefully modulo a prime.** `a - b` can be negative; add the modulus before the final `%`.
3. **Clamp the window start at 0.** For `i < k` the window is shorter.
4. **Memoise on everything the answer depends on.** Here, `n` alone.
5. **Mind the recursion depth.** A top-down walk of depth `n = 10^6` overflows the call stack.
6. **Count the states.** If the reachable set is small, use a map.

### Why it works

**In one breath.** A window sum is a difference of two prefix sums, and a recursion that remembers its results does each piece of work once, so it costs the number of distinct states.

**Prefix sums.** `prefix[i] = sum of ways[0..i-1]`. The window `i - k .. i - 1` is `prefix[i]` minus `prefix[i - k]`, because both contain the cells `0 .. i - k - 1`, which cancel. At the start of the table the window is clamped to start at 0, and `prefix[0] = 0`.

**Shrinking number.** Let `fewest(n)` be the fewest moves. Any plan from `n` must reach 1. Consider the first time it halves or divides by 3. Before that it only subtracted 1. To halve it must make `n` even, which takes `n % 2` subtractions at least; to divide by 3, `n % 3`. Subtracting more than the minimum before a division only wastes moves: since `n / 2` falls by 1 for every 2 subtractions, you can subtract later from the smaller number instead. A plan with no division at all subtracts `n - 1` times, which is never better than halving once the number is at least 2. So `fewest(n)` is the better of the two plans above, and each leads to `floor(n / 2)` or `floor(n / 3)`. Every number reached has the form `floor(n / (2^a 3^b))`, and there are about `(log2 n)(log3 n)` of them.

**Check on the tiny example.** `prefix[6] - prefix[3] = 14 - 4 = 10`, which equals `4 + 0 + 6`. ✓

### What it costs

The stairs: `O(n)` time and memory with prefix sums, against `O(n k)` for the direct sum. The next table counts the additions for some sizes and confirms on a small case that both give the same answer.

{{code: DP-02/stairs.run.md}}

For the shrinking number, the table shows how many different values the memo holds:

{{code: DP-02/reduce.run.md}}

For `n = 10^12` it needs 436 values, against `10^12` for a table over every number. The simple bound `(log2 n)^2 / 2` is a rough guide and is not tight.

A plain recursion without memory is exponential. For the stairs with `n = 20` and `k = 3`, the answer is 121 415 and the recursion makes 266 079 calls; at `n = 40` it would make about 52 billion.

### Example problem E1: broken stairs

> **Problem.** A staircase has steps `0..n`. You start on step 0 and may jump 1 to `k` steps up. Some steps are broken and cannot be landed on. Print the number of ways to reach step `n`, modulo 998244353.
>
> Limits: `1 ≤ n ≤ 10^6`, `1 ≤ k ≤ n`.
>
> Example: `n = 6`, `k = 3`, step 4 broken gives 10. With no broken step, `n = 5` and `k = 5` gives 16 (every subset of the four steps in between).

**Plan.** `ways[i]` from the window of the `k` steps before it, with a running prefix sum. A broken step has 0 ways.

The program was compared with the direct double loop. The random inputs have `n` up to 30, `k` up to 8 and about a fifth of the steps broken. The hand-made inputs include one step (1), a jump limit larger than the staircase (1), a single broken step on the only way (0), `n = 3`, `k = 2` (3), `k = 1` on five steps (1), `n = 6` with steps 2 and 4 broken (4), `n = 10` with `k = 10` (512), and staircases where every route is blocked (0).

**Cost.** `O(n)`.

**Contest version.**

{{code: DP-02/stairs.contest.cpp region=snippet}}

### Example problem E2: the shrinking number

> **Problem.** From a number `n`, one move subtracts 1, or halves an even number, or divides a multiple of 3 by 3. Print the fewest moves to reach 1.
>
> Limits: `1 ≤ n ≤ 10^12`.
>
> Example: `n = 10` gives 3, `n = 100` gives 7 and `n = 10^12` gives 39.

**Plan.** The recursion `fewest(n) = min(n % 2 + 1 + fewest(n / 2), n % 3 + 1 + fewest(n / 3))`, memoised in a hash map.

The program was compared with a breadth-first search over the numbers from `n` down to 1. The random inputs have `n` from 1 to 3000. The hand-made inputs include the values 1 to 5 (0, 1, 1, 2, 3), 10 (3), 27 (3), 100 (7), 2187 (7) and 2999 (11).

**Cost.** About `(log n)^2` memoised values.

**Contest version.**

{{code: DP-02/reduce.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the odometer stops helping
> The odometer explains the running sum. It leaves out some details.
>
> | The picture says | What to remember |
> |---|---|
> | any window sum is a difference | only for sums (and anything invertible); a window *maximum* needs a different tool |
> | the odometer never goes backwards | with negative values it can, but the difference still works |
> | the window start can be anything | clamp it at 0 |
> | top-down is always smaller | with a dense state space a map is slower than an array |
> | recursion is free | each call uses stack space; depth matters |

### Mistakes and misconceptions

> [!watch] Adding the whole window every time
> For `n = 10^6` and `k = 1000` the direct sum does about `10^9` additions, against `2 * 10^6` with prefix sums, as the table shows.

> [!watch] Forgetting the modulus when subtracting
> Both running totals are already reduced, so the later one can be the smaller number. `(5 - 7) % MOD` is `-2` in C++, and not `998244351`. The error appears only after the first reduction, so small samples pass. Write `(a - b + MOD) % MOD`.

> [!watch] A greedy rule for the shrinking number
> Always dividing by 3 when possible, else by 2, else subtracting 1, takes 4 moves for `n = 10` (10, 5, 4, 2, 1). The right answer is 3 (10, 9, 3, 1). Greedy is not safe here.

> [!watch] Recursion without memory
> The plain recursion for the stairs makes 266 079 calls for `n = 20` and `k = 3`. Every call does work that was done before. Memoise or use a table.

> [!watch] Memoising on the wrong key
> The value `fewest(n)` depends only on `n`. A key that also holds the path adds states for nothing and may break the sharing.

> [!watch] Deep recursion on a big staircase
> A top-down version of the stairs with `n = 10^6` recurses a million levels deep. The call stack overflows. Fill the table from the bottom.

> [!watch] Window start below zero
> For `i < k` the window would start below step 0. Clamp at 0, or the program reads `prefix[-1]`.

### Check yourself

**1. Predict.** With `k = 2` and no broken stairs, `ways` for steps 0 to 5?

<details class="answer">
<summary>Each step is the sum of the previous two</summary>

1, 1, 2, 3, 5, 8. These are the Fibonacci numbers, because each step sums the previous two.

</details>

**2. True or false.** Prefix sums can speed up a DP whose transition takes the *maximum* of the last `k` values.

<details class="answer">
<summary>Can you subtract a maximum?</summary>

False. A difference of prefix sums works for sums. A window maximum needs a monotonic queue, which a later article covers.

</details>

**3. Find the bug.** The program computes `ways[i] = (prefix[i] - prefix[i - k]) % MOD` and prints a negative number for some input. Why?

<details class="answer">
<summary>What does % do to a negative number in C++?</summary>

The difference of two prefix sums, each reduced modulo the prime, can be negative, and `%` keeps the sign. Add `MOD` before the final `%`: `(prefix[i] - prefix[from] + MOD) % MOD`.

</details>

**4. What changes if...** the jump limit `k` is 1?

<details class="answer">
<summary>How many routes are there?</summary>

There is one route, one step at a time, unless a step is broken, in which case there are none. The window has one cell.

</details>

**5. Compute by hand.** What is `fewest(12)`?

<details class="answer">
<summary>Try dividing by 3, then by 2</summary>

3: 12 to 4 (divide by 3), then 4 to 2 (halve), then 2 to 1 (halve) takes 3 moves. Halving first, 12 to 6 to 3 to 1, also takes 3.

</details>

**6. Explain it back.** In three sentences, say when top-down evaluation beats a bottom-up table.

<details class="answer">
<summary>Count the states</summary>

When the state space is huge but the states the recursion actually reaches are few, so a hash map holds them all. A bottom-up table would visit every cell, which for `n = 10^12` is impossible. When most cells are needed, a table is faster.

</details>

### Change one thing

Keep `n = 6` and no broken stair, and change the jump limit `k` from 3 to 6. Predict first: by what factor do the ways grow, and does the program get slower?

With `k = 3` there are 24 ways; with `k = 6` there are 32, which is `2^5`: every way of cutting the six steps into jumps. With the stair 4 broken and `k = 3` the answer is 10. The program does the same number of steps for every `k`, because each stair costs one subtraction. Output of the teaching program on the three inputs:

```text
6 3 0  ->  24
6 6 0  ->  32
6 3 1 (stair 4 broken)  ->  10
```

### Variants and extensions

- **Two-dimensional windows.** A 2D prefix sum speeds up grid transitions over rectangles.
- **Difference arrays.** Instead of summing a window, *add* a value to a window by two updates at its ends, then recover the array with one pass.
- **Window maximum.** A monotonic queue; a later article.
- **Bounded counts.** Choosing between 0 and `c_i` copies of item `i` is a window of width `c_i`, so prefix sums speed up bounded counting.
- **Top-down with arrays.** For small dense states, use an array and a flag instead of a map.
- **Rewriting recursion.** A top-down function can often be turned into a loop by finding an order.

### What to practise next

- Write the stairs DP with prefix sums for `k = 3` and check it against the direct sum for `n = 12`.
- Count the states visited by `fewest(n)` for `n = 10^6` with your own code.
- Continue with the last section: debugging a DP by printing its table, and alignment in linear memory.

### Quick recap

- A window sum in a DP is a difference of two prefix sums, so each cell costs one subtraction.
- Fill the prefix array as you fill the DP, clamp the window start, and add the modulus before reducing a difference.
- Top-down with memory visits only the states it needs; it wins when the state space is sparse.
- Bottom-up avoids recursion and maps; it wins when most cells are needed.
- Avoid unmemoised recursion and recursion that is deeper than the call stack.
