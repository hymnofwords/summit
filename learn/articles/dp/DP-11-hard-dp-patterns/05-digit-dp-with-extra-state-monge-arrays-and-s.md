---
id: DP-11.05
title: "Digit DP with extra state, Monge arrays and SMAWK"
level: L8
hard: true
prereqs: [DP-11.04]
cues: ["digit DP", "tight flag", "leading zeros", "SMAWK", "Monge matrix", "totally monotone", "row minima"]
---

> [!story] The ticket clerk and the parking lot
> A clerk must count ticket numbers up to a huge bound that never repeat a digit side by side and whose digit sum fits a rule. Listing them would take centuries.
>
> A planner has a table of costs, one row per car and one column per space, and wants the best space for every car. Reading the whole table is already too slow when it is a hundred thousand square.

**Digit DP** counts numbers by building them one digit at a time with a small state. **SMAWK** finds every row minimum of a totally monotone matrix while looking at only a linear number of cells.

### Part 1: digit DP with extra state

Count `x` in `[0, N]` with no equal neighbouring digits and digit sum divisible by `m`.

### The picture: a tight leash

> [!picture] A tight leash
> While the prefix equals the bound, the next digit is limited; after it drops below, anything goes.
>
> | In the picture | In the program |
> |---|---|
> | the leash | the tight flag |
> | steps | digit positions |
> | memory of the last step | previous digit |
> | running remainder | sum mod m |
> | not yet started | leading zeros |

![Once a digit drops below the bound, the rest is free.](img/digit.svg)

### The idea in plain words (digit DP)

The state is (position, last digit, remainder, started). Only non-tight states are memoised, since they are reached from many prefixes and have the same completions.

### A tiny example by hand (digit DP)

`N = 25`, `m = 4`.

> [!pause] Predict before the table: digit DP
> Which units digits work after tens digit 1?

<details class="answer">
<summary>Then check</summary>

3 and 7. `1 + 3 = 4` and `1 + 7 = 8` are divisible by 4.

</details>

{{trace: DP-11/digit.trace.md}}

Each row of the table is one branch of the recursion.

Go through the branches. With tens digit 0, only the units digit counts, so the digit sum is 0, 4 or 8. With tens digit 1, the units digit must bring the sum to 4 or 8: 3 or 7. With tens digit 2, the units digit may be at most 5, because the number must not pass 25. Only the 2 would give a sum divisible by 4, but 22 repeats a digit. So this branch is empty.

Together there are five numbers, with 0 included: 0, 4, 8, 13 and 17.

### The precise version (digit DP)

At each position try digits up to the limit. Skip a digit equal to the last when the number has started. A zero before any non-zero digit is not part of the number.

{{code: DP-11/digit.teach.cpp region=solve}}

Rules to remember:

1. **Leading zeros are not digits.**
2. **Memoise only when not tight.**
3. **Count of** `[L, R]` **is** `f(R) - f(L-1)`**.**
4. **Keep the state as small as possible.**

### Why it works (digit DP)

**In one breath.** Numbers below N share a prefix with N and then a smaller digit, after which the suffix is unrestricted.

**In more detail.** Every `x ≤ N`, padded to the length of `N`, either equals `N` or first differs at some position with a smaller digit. The recursion follows `N` while tight and switches to free once it chooses a smaller digit. Free states depend only on (position, last, remainder, started), so they are computed once. The leading-zero flag stops padded zeros from being treated as equal neighbours.

**Check on the tiny example.** For `N = 25` the tens digit 2 allows units up to 5, excluding 2. ✓

### What it costs (digit DP)

About `len · 11 · m · 2` states times 10 transitions, tiny for `len = 19`.

For `m = 100` that is about 42,000 states and 420,000 steps. Counting one number at a time up to 10^18 would never finish.

### Example problem E1: lucky tickets

> **Problem.** Count such numbers up to `N`.
>
> Limits: `N ≤ 10^18` in contests; `N ≤ 5000` in the tests.
>
> Example: 0 is counted: its digit sum is 0.

**Plan.** Digit DP with memo.

**Testing.** Compared with checking every number.

**Contest version.**

{{code: DP-11/digit.contest.cpp region=snippet}}

### Extra state ideas

Remainder of the number itself modulo `m` (multiply by 10 and add the digit), a mask of used digits, whether a pattern has appeared (with a KMP automaton state), the difference between counts of even and odd digits.

### Summing instead of counting

Return pairs (count, sum): adding digit `d` in front of a suffix block adds `d · 10^k · count` to the sum.

### Two bounds at once

Carry two tight flags, lower and upper, to count pairs or a range in one pass.

### Part 2: Monge arrays and SMAWK

A matrix is **Monge** when `A[i][j] + A[i+1][j+1] ≤ A[i][j+1] + A[i+1][j]`. Then the leftmost row minima never move left, in every submatrix.

### The picture: winners step right

> [!picture] Winners step right
> Reduce the columns to as many as the rows, solve every second row, fill the rest between.
>
> | In the picture | In the program |
> |---|---|
> | a column that cannot win | removed in REDUCE |
> | every second row | the recursive call |
> | neighbouring answers | bounds for the rows between |
> | pointer walking right | amortised linear fill |
> | table never built | `at(r, c)` computed on demand |

![In a totally monotone matrix the row minima never move left.](img/smawk.svg)

### The idea in plain words (SMAWK)

With more columns than rows, most columns can never hold a minimum; a stack removes them in linear time. Then solving the odd rows recursively pins down the range for each even row.

### A tiny example by hand (SMAWK)

`x = 1 4 8`, `y = 0 3 5 9`, entries `(x-y)^2`.

> [!pause] Predict before the table: SMAWK
> Which columns win?

<details class="answer">
<summary>Then check</summary>

0, 1 and 3. Column 2 is never the best one in any row.

</details>

{{trace: DP-11/smawk.trace.md}}

They step rightwards, as a Monge matrix promises.

Each row looks for the `y` that lies closest to its `x`. For `x = 4`, both 3 and 5 are at distance 1. The table takes the left one, and you must break ties the same way in every row.

As `x` moves right, the closest `y` never moves left. So the columns 0, 1, 3 can only grow. This is what allows a search that does not read the whole table.

### The precise version (SMAWK)

REDUCE keeps a stack of columns: while the column on top is beaten by the new one at the row matching its stack depth, pop. Push if the stack is shorter than the number of rows. Recurse on odd rows, then scan each even row from its previous answer to the next row's answer.

{{code: DP-11/smawk.teach.cpp region=solve}}

Rules to remember:

1. **The matrix must be totally monotone.**
2. **Strict comparison keeps the leftmost.**
3. **Never materialise the matrix.**
4. **Rows and columns are index lists**, so recursion can skip.

### Why it works (SMAWK)

**In one breath.** A column beaten at a row is beaten at all later rows, and earlier rows belong to earlier stack entries.

**In more detail.** If column `b` beats `a < b` at row `r`, total monotonicity says it beats it at all rows after `r`. The stack keeps the invariant that the column at depth `k` can only win rows `k` onwards, so a column beaten at its own row can never win and is discarded. After reducing, there are at most as many columns as rows. Halving the rows gives `T(n) = T(n/2) + O(n + m)`.

**Check on the tiny example.** For row 4, column 1 holds the leftmost 1 in the tie with column 2. ✓

### What it costs (SMAWK)

`O(n + m)` evaluations.

Divide and conquer needs about `log₂ n` passes over the columns, around 17 for `n = 10^5`. SMAWK needs only a constant number. Its steps are more complicated, though, so in a contest the simpler divide and conquer is often fast enough. Reading the full table would mean 10^10 entries.

### Example problem E2: nearest space

> **Problem.** Given sorted positions of cars and spaces, print for every car the leftmost space with the smallest squared distance.
>
> Limits: `n, m ≤ 10^5` in contests; up to 9 in the tests.
>
> Example: all equal values give column 0.

**Plan.** SMAWK.

**Testing.** Compared with scanning every row.

**Contest version.**

{{code: DP-11/smawk.contest.cpp region=snippet}}

### Recognising Monge

Check only adjacent 2×2 squares; that implies the general inequality. Sums of Monge matrices are Monge, and adding a function of the row or of the column keeps the property, which is why `dp[j] + cost(j, i)` works.

### Online version

When `dp[j]` is only known after earlier rows, the offline algorithm cannot be applied directly; the LARSCH algorithm or a monotone queue of candidate columns does the job.

### A simple alternative

For the positions example, two pointers work; SMAWK is for costs with no such shortcut.

### Putting it together

They share nothing in form, but both are lessons in reading less. Digit DP reads the bound as a string and reuses every free suffix. SMAWK reads a tiny fraction of the matrix and infers the rest from its shape.

In DP optimisation, a matrix with entry `dp[j] + cost(j, i)` is totally monotone when the cost satisfies the quadrangle inequality, so SMAWK replaces divide and conquer and removes a logarithm, when the previous layer is already known.

### When to bother

Divide and conquer is shorter and nearly as fast. Use SMAWK when the constraint is `10^6` or the cost is expensive and the logarithm matters.

### Worked example: counting up to 25 by hand

Let `m = 4`. Numbers below 10 are single digits: 0, 4 and 8 qualify, giving three. For tens digit 1 the units digit `u` must satisfy `1 + u` divisible by 4 and `u ≠ 1`: 3 and 7, giving two. For tens digit 2 the units digit is limited to 5 by the bound: `2 + u` divisible by 4 gives 2 or 6, but 2 repeats and 6 is above the bound, giving none. The total is five. The recursion does exactly this, except that the free branches are remembered and shared.

### Worked example: REDUCE step by step

Rows 1, 4, 8 and columns 0, 3, 5, 9. Push column 0. For column 3, compare on row one (stack depth 1): `(1-0)^2 = 1` against `(1-3)^2 = 4`; column 0 is not beaten, so push column 3 as the candidate for row two. For column 5, compare on row two: `(4-3)^2 = 1` against `(4-5)^2 = 1`; a tie keeps the left one, so push 5. For column 9, compare on row three: `(8-5)^2 = 9` against `(8-9)^2 = 1`; column 5 is beaten and popped. Then compare column 3 with 9 on row two: 1 against 25, no pop; push 9. The survivors are 0, 3, 9, exactly the argmins in the table.

### Choosing the state

For digit problems, write the property as a machine that reads digits one at a time. Whatever it needs to remember is your state: a remainder, the last digit, a set of used digits. If that machine is small, the DP is small.

### Worked example: the sum of all lucky tickets

Up to 25 with `m = 4` the lucky tickets are 0, 4, 8, 13 and 17. (22 has equal neighbours.) Their sum is 42. Let the recursion return pairs (count, sum). For the tens digit 1 the units block returns the units 3 and 7: count 2, sum 10. Putting the digit 1 in front adds `1 · 10 · 2 = 20`, so this branch gives `(2, 30)`. The one-digit tickets give `(3, 12)`. Together `(5, 42)`. ✓

For the sum of **squares** return three numbers, because `(10d + s)² = 100d² + 20d·s + s²`: the count, the sum and the sum of squares of the block. In general, the `k`-th powers need all lower powers as well.

### Where the picture breaks

> [!picture] Where the two pictures stop
> Each picture hides a condition.
>
> | The picture says | What to remember |
> |---|---|
> | the leash is one bound | two bounds need two flags |
> | digits are independent | some rules need more memory |
> | winners only move right | only for totally monotone matrices |
> | rows are all known | online DP needs another method |

### Mistakes and misconceptions

> [!watch] Storing tight states
> "Tight" means that the prefix equals the one of `N`. For `N = 25`, after the 2 only the digits 0 to 5 may follow. If that count is stored and reused for `N = 98`, the prefix 2 should allow all ten. Store only the free states; a tight one is met once per bound anyway.

> [!watch] Treating leading zeros as neighbours
> Written with three places, 7 is `007`. The rule "no two equal neighbours" would reject it because of the two zeros. Keep a flag "started", and compare with the previous digit only after the first real one.

> [!watch] Off by one at the lower end
> The count from `L` to `R` is `f(R) - f(L - 1)`. With `f(L)`, the number `L` itself is missing: for 4 to 4 you always get 0. If `L` is given as text, compute `f(L)` and add 1 when `L` itself is good.

> [!watch] Using SMAWK on any matrix
> The algorithm throws columns away without looking at all their cells. That is allowed only if the best column never moves left, in **every** choice of rows. On a random matrix it returns wrong columns without any sign. Test the Monge inequality on small cases first.

> [!watch] Popping a column on equal values
> If two columns tie in a row and you drop the left one, a later comparison reports the right one. The value is still the minimum. The position is not the leftmost, and the monotone order used by the odd rows may break. Pop only when the new value is strictly smaller.

> [!watch] Storing the whole matrix
> For 10^6 rows and columns, 10^12 cells do not fit anywhere. The method looks at only a few million of them. Pass a function `cost(i, j)` that computes a cell when it is needed.

> [!watch] Restarting the column pointer for each row
> The winners of the neighbouring rows form a fence: the search for a row starts where the last one ended. If it starts at column 0 each time, `n` rows cost `n²` steps, and the whole gain is lost.

### Check yourself

**1. Predict.** Count for `N = 9`, `m = 1`.

<details class="answer">
<summary>All</summary>

10: all numbers from 0 to 9, since every sum is divisible by 1.

</details>

**2. True or false.** SMAWK reads every cell.

<details class="answer">
<summary>Linear</summary>

False. It looks at a number of cells proportional to rows plus columns, and excludes the rest by the monotone order.

</details>

**3. Find the bug.** Digit 0 before start counted as a neighbour.

<details class="answer">
<summary>Flag</summary>

Use the flag "started". As long as it is off, there is no previous digit to compare with.

</details>

**4. What changes if....** maximum instead of minimum?

<details class="answer">
<summary>Negate</summary>

Change the sign of all entries. Then check the direction again: the best columns must still move the right way.

</details>

**5. Compute by hand.** Is `(i-j)^2` Monge?

<details class="answer">
<summary>Adjacent square</summary>

Yes. For `d = i - j`, the inequality `d² + d² <= (d-1)² + (d+1)²` holds, since the right side is `2d² + 2`.

</details>

**6. Explain it back.** Why recurse on odd rows?

<details class="answer">
<summary>Bounds</summary>

The best column of a row lies between those of the two neighbouring rows. So once every other row is solved, the ones between need only short searches.

</details>

**7. Cost.** SMAWK 10^6 × 10^6?

<details class="answer">
<summary>Linear</summary>

A few million evaluations, a small multiple of rows plus columns. The matrix must be computed on demand, not stored.

</details>

### Change one thing

Ask for the k-th such number instead. Predict. Walk digit by digit, using the free-state counts to skip whole blocks.

### Variants and extensions

- **Forbidden digit words.** The extra state is the node of an automaton that reads the digits ([[STR-06.02]]).
- **Sums, not only counts.** Return a pair: how many numbers, and the sum over them. Each new digit adds `count · digit · 10^place`.
- **Recurrences that need earlier answers.** There are linear methods for the online Monge case (LARSCH). A stack with binary search costs only a logarithm more.
- **The simple choice.** Divide and conquer needs `n log n` per layer and few lines of code ([[DP-09.02]]).

### What to practise next

- Count by hand up to 25.
- Run REDUCE on paper.
- Continue with plug DP.

### Quick recap

- Tight or free.
- Skip leading zeros.
- Reduce columns, halve rows.
- Check total monotonicity.
