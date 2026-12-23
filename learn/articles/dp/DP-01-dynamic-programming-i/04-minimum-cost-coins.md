---
id: DP-01.04
title: "Minimum and maximum cost"
level: L3
hard: false
prereqs: [DP-01.03]
cues: ["minimum cost", "maximum value", "optimisation dp", "min over the last piece", "rod cutting", "cut a rod for the best price", "cheapest passes", "cover the travel days", "choose the last piece and solve the rest", "two pointers inside dp", "best price for a length", "dp with min", "dp with max", "unbounded choices", "infinity as the start value", "reconstruct the cuts", "prices for pieces", "state is the amount left"]
---

> [!story] The lumber yard
> A lumber yard buys long beams and sells short boards. The price list is not proportional to the length: a board of length 2 sells for 5 but a board of length 1 only for 1, and the price of length 6 is a lucky 17. A customer brings a beam of length 8 and asks the foreman: "how should I cut it to earn the most?" The foreman does not try all 128 ways of cutting. He thinks only about the first board: "if the first board has length `f`, I earn its price and then I am left with a beam of length `8 - f`, and I have already worked out the best way to cut beams of every shorter length." He tries all eight values of `f`, takes the best, and writes the answer for length 8 next to the others. Tomorrow, when a beam of length 9 comes, he needs only one more row.

In the last two sections the transition combined earlier values with a sum (to count) or a `max` over two branches. Here the number of branches is large: the last piece can be any of many sizes, and the table takes the best over all of them. This section shows that pattern on two problems: cutting a rod for the highest revenue, and covering travel days with passes for the lowest cost. The second one adds a small trick, two pointers inside the table, so that the number of branches stays small.

### The picture: the foreman's price list

> [!picture] A price list and a shelf of best answers
> Every beam length has a best total price. The foreman builds the list from short beams to long ones.
>
> | In the lumber yard | In the program |
> |---|---|
> | the beam of length `len` | the **state** `len` |
> | the best total price for a beam of that length | the stored value `best[len]` |
> | the board price list | the input array `price[1..n]` |
> | choosing the length of the first board | the **choice** `first` in the transition |
> | the beam that is left after the first board | the smaller state `len - first` |
> | trying all possible first boards and keeping the best | the loop with `max` |
> | a beam of length 0: nothing to sell | the **base case** `best[0] = 0` |
> | writing down where the first cut was made | storing the **argument** of the maximum, so the cuts can be rebuilt |

![A bar of eight unit squares cut after the second square. The piece of length two is marked as selling for five, the rest as a rod of length six whose best value is seventeen. The total is twenty-two, the largest of the eight choices.](img/rod.svg)

The trace fills the whole price list for the rod problem with the prices `1 5 8 9 10 17 17 20`. For every length it shows the best revenue, the length of the first piece, and the length of the beam that remains. The last line recovers the cuts for length 8.

{{trace: DP-01/rod.trace.md}}

Look at length 4. Selling it whole gives 9, but cutting it into 2 + 2 gives `5 + 5 = 10`, so the table records first piece 2 and remainder 2. Look at length 8. The first piece of length 2 leaves a beam of 6, whose best price is 17 (sold whole), so the total is `5 + 17 = 22`. Taking the whole beam gives only 20.

### The idea in plain words

**Choose the last piece, solve the rest.** Pick any way to cut the beam. It has a first board of some length `f`. The rest of the cuts form a way to cut a beam of length `len - f`. For a given `f`, the best total is `price[f] + best[len - f]`, because the rest should be cut in the best possible way. The best over all `f` is the answer. The sum is the new element compared with the counting problems: instead of adding the counts of the branches, we compare the values of the branches and keep the best.

**Minimum or maximum, same shape.** If the problem asks for the highest revenue we use `max`. If it asks for the lowest cost we use `min`. The rest of the method is identical. For a minimum problem the table starts with a very large value (infinity) in cells that have not been improved yet, and for a maximum problem with a very small value or with 0 if a zero is a legal answer.

**Infinity must be safe.** If you use `INF = 10^18` and then add a price to it, the sum is still large but does not overflow. If you use `LLONG_MAX` and add to it, it overflows to a negative number and wins every `min`. A safe `INF` is a value about a quarter of the largest number the type can hold, or an `if` that skips cells that are still `INF`.

**To get the cuts, store the choice.** The table gives the best value. To find which cuts achieve it, record for each state the choice that won (here `first[len]`), and walk back from the full state: the trace does this on its last line.

**Fewer branches with a window.** In the rod problem each state tries up to `n` choices, so the total work is `O(n²)`. In the passes problem below the choices are three (a 1-day, a 7-day or a 30-day pass), but the state "the first `i` travel days" must find the right earlier state for each pass. A pointer that only moves forward finds it.

### A tiny example by hand

**Rod.** Prices for lengths 1 to 4: `1, 5, 8, 9`.
- `best[0] = 0`.
- `best[1]`: first piece 1: `1 + best[0] = 1`. So 1.
- `best[2]`: first piece 1: `1 + best[1] = 2`; first piece 2: `5 + best[0] = 5`. So 5.
- `best[3]`: first piece 1: `1 + 5 = 6`; first piece 2: `5 + best[1] = 6`; first piece 3: `8 + 0 = 8`. So 8.
- `best[4]`: first piece 1: `1 + 8 = 9`; first piece 2: `5 + best[2] = 10`; first piece 3: `8 + best[1] = 9`; first piece 4: `9 + 0 = 9`. So 10.

**Passes.** Travel days `1 4 6 7 8`; a day pass costs 2, a 7-day pass costs 7, a 30-day pass costs 15. Let `cost[i]` be the lowest price that covers the first `i` travel days.
- `cost[0] = 0`.
- Day 1: a day pass: `cost[0] + 2 = 2`. A 7-day pass covering day 1 covers only this travel day among the first one: `cost[0] + 7 = 7`. So `cost[1] = 2`.
- Day 4: a day pass: `cost[1] + 2 = 4`; a 7-day pass ending today covers days `-2..4`, which includes travel days 1 and 4: `cost[0] + 7 = 7`. So `cost[2] = 4`.
- Day 6: day pass: `4 + 2 = 6`; 7-day pass covers `0..6`, that is travel days 1, 4, 6: `0 + 7 = 7`. So `cost[3] = 6`.
- Day 7: day pass: `6 + 2 = 8`; 7-day pass covers days `1..7`, that is the first four travel days: `0 + 7 = 7`. So `cost[4] = 7`.
- Day 8: day pass: `7 + 2 = 9`; 7-day pass covers days `2..8`, travel days 4, 6, 7, 8, so the rest is `cost[1] = 2`: `2 + 7 = 9`. So `cost[5] = 9`.

The answer is 9.

### The precise version

The rod. `best[len]` is the largest revenue from a beam of length `len`.

{{code: DP-01/snippets.cpp region=rod}}

The passes. `cost[i]` is the lowest price covering the first `i` travel days. The two pointers `from7` and `from30` point at the first travel day that a pass ending today still covers.

{{code: DP-01/snippets.cpp region=passes}}

Rules to remember:

1. **Pick the question so that the choice is at the end.** Here the choice is the last pass or the first board; either way it leaves a smaller state of the same kind.
2. **Use** `max` **or** `min` **over every choice.** Leave none out. The best solution has some last piece, and that piece must be one of the options in the loop.
3. **The base case is the empty problem.** A beam of length 0 earns 0; zero travel days cost 0.
4. **Choose a safe infinity** for minimum problems, and make sure no addition can overflow it.
5. **Record the winning choice** if the problem asks for the cuts and not only the value.
6. **Count the work as states times choices.** For the rod, `n` states with up to `n` choices is `O(n²)`; for the passes, `n` states with 3 choices is `O(n)`.

### Why it works

**In one breath.** Any best solution ends in some last piece, and what is left must itself be a best solution for the smaller problem, because a better one would give a better total, so taking the best over all last pieces gives the true best.

**The full argument.** The proof has the same shape as in the first section, for the rod.

*Rod.* Let `OPT(len)` be the true largest revenue for a beam of length `len`, and let `S` be a best way to cut it. Its first board has some length `f`. The remaining boards form a way to cut a beam of length `len - f`, and their total is `OPT(len) - price[f]`. If that total were smaller than `OPT(len - f)`, replacing the remaining boards by a best way to cut `len - f` would give a revenue larger than `OPT(len)`, which is impossible. So the remaining boards earn exactly `OPT(len - f)`, and `OPT(len) = price[f] + OPT(len - f)` for this `f`. For every other `f'`, the revenue `price[f'] + OPT(len - f')` is achievable, so it cannot exceed `OPT(len)`. So `OPT(len)` is the maximum over all `f` of `price[f] + OPT(len - f)`.

*Passes.* Let `OPT(i)` be the lowest price to cover the first `i` travel days. Take a best solution and look at a pass that covers travel day `i`, the last of the first `i`. Slide this pass later, until its last day is the day of travel day `i`. The days it covers that are no later than travel day `i` stay covered: the old pass started at or before travel day `i`, and the slid pass starts exactly `k - 1` days before it, so it still reaches back to every travel day the old pass had in that range. Days after travel day `i` do not matter for `OPT(i)`. So there is a best solution in which some pass ends on the day of travel day `i`. That pass covers the travel days with indices `j + 1` to `i` for some `j`, and the other passes must cover the first `j` travel days, which costs at least `OPT(j)`. The total is then at least `OPT(j)` plus the price of the pass, and equal to it for the best choice. The three pass lengths give the three candidates in the code. For a pass of `k` days, `j` is the number of travel days up to the day `today - k`.

*The pointers.* As `today` increases, `today - 7` and `today - 30` increase too, so the index `j` for each pass length never moves back. Each pointer moves forward at most `n` times in total.

**Check on the tiny example.** The rod table `0, 1, 5, 8, 10` for the prices `1 5 8 9` agrees with a direct listing of the cuts of length 4: `4` gives 9, `3+1` gives 9, `2+2` gives 10, `2+1+1` gives 7, and `1+1+1+1` gives 4. The maximum is 10. The passes example gave 9, and indeed a 1-day pass for day 1 plus a 7-day pass starting on day 4 costs 9, while all five days one by one cost 10.

### What it costs

For the rod, there are `n` states and each loops over up to `n` first pieces, so the time is `n(n+1)/2` steps and the memory is `O(n)`. For the passes, the pointers move at most `n` times and each state tries three options, so the time is `O(n)` and the memory `O(n)`.

The run shows how large the difference is between trying every way to cut the rod (the number of ways is `2^(n-1)`) and the table. It also counts the calls of a plain recursion that tries each first piece without remembering the answers.

{{code: DP-01/rodcut.run.md}}

For a rod of length 20 there are over half a million ways to cut it, the plain recursion makes about a million calls, and the table does 210 steps. The plain recursion makes exactly `2^n` calls in this problem (each call spawns calls for all shorter lengths), and the table's `n²/2` is a polynomial.

### Example problem E1: the rod

> **Problem.** A rod has length `n`. A piece of length `k` sells for `p_k`. You may cut the rod into any number of pieces of whole lengths (or not cut it at all). Print the largest total price.
>
> Limits: `1 <= n <= 2000`, `1 <= p_k <= 10^9`.
>
> Sample input: `8` and the prices `1 5 8 9 10 17 17 20`. Sample output: `22`.

The sample is the rod of the trace: pieces 2 and 6 give `5 + 17 = 22`.

**Plan.**
1. **State.** `best[len]` is the largest revenue for a rod of length `len`.
2. **Transition.** The maximum over `first` from 1 to `len` of `price[first] + best[len - first]`.
3. **Base.** `best[0] = 0`. **Answer.** `best[n]`.

{{code: DP-01/rod.teach.cpp region=solve}}

Prices are positive, so every cell is at least the price of the whole piece, and the starting value 0 is safe for the maximum. Sums can reach `2000 · 10^9`, which needs `long long`.

The program was compared with a slow one that tries every first piece by plain recursion with no memory. The random inputs have 1 to 11 piece lengths, with prices in three modes: random from 1 to 20; close to proportional (about `2i`, with a small random shift); and mostly small with a rare price of 30. The hand-made inputs include one length with a price of 7, `1 5`, `3 5`, `1 5 8 9`, `2 5 7 8`, five prices of 1, the case `10 1 1 1 1`, the sample, the sample with the first price changed to 3, `1 2 3 4 5 100`, and `4 4 4`.

**Cost.** `O(n²)` time, `O(n)` memory.

**Contest version.** The same two loops.

{{code: DP-01/rod.contest.cpp region=snippet}}

### Example problem E2: cheapest passes

> **Problem.** You will travel on `n` distinct days, given in increasing order. A pass bought for day `d` covers `k` days in a row, `d, d + 1, ..., d + k - 1`. The three kinds of pass have `k = 1`, `k = 7`, `k = 30` and prices `c1`, `c7`, `c30`. Print the lowest total price of passes that cover all travel days.
>
> Limits: `1 <= n <= 10^5`, days up to `10^9`, prices up to `10^9`.
>
> Sample input: `5`, the days `1 4 6 7 8`, and the prices `2 7 15`. Sample output: `9`.

In the sample, a day pass for day 1 (price 2) and a 7-day pass bought for day 4, which covers days 4 to 10 (price 7), cover all five travel days for 9. All days by one-day passes cost 10; one 7-day pass starting on day 1 covers days 1 to 7, and day 8 costs 2 more, again 9.

**Plan.**
1. **State.** `cost[i]` is the lowest price that covers the first `i` travel days.
2. **Transition.** The last pass ends on day `d_i`. It covers the travel days from index `from_k + 1` to `i`, where the pointer `from_k` is the number of travel days not later than `d_i - k`. The candidates are `cost[i-1] + c1`, `cost[from7] + c7` and `cost[from30] + c30`.
3. **Base.** `cost[0] = 0`. **Answer.** `cost[n]`.

{{code: DP-01/tickets.teach.cpp region=solve}}

The pointers keep to the days and not to the calendar, so days up to `10^9` are no problem. The total can reach `10^5 · 10^9`, which needs `long long`.

The program was compared with a slow one that runs a table over every calendar day from day 1 to the last travel day. In it, `f[d]` is the lowest price to cover all travel days up to calendar day `d`, and it takes the best of a day pass, or a 7-day or 30-day pass bought for the first day it covers. The random inputs have 1 to 8 travel days inside a span of 8 to 47 days, a day-pass price of 1 to 10, a 7-day price of 1 to 30 and a 30-day price of 1 to 60. The hand-made inputs include the sample, single travel days, three days in a row, six days in a row with a 7-day pass costing 1, seven days with a gap of exactly 7 between them, eight days in a row with a cheap 30-day pass, four days 30 apart, days exactly at the 30-day boundary, two days 100 000 apart, and six days in a row where the 7-day pass and the 30-day pass cost the same.

**Cost.** `O(n)` time and memory after reading the input.

**Contest version.** The same loop.

{{code: DP-01/tickets.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the price list stops helping
> The foreman's list is a good model for the choice of the last piece. It misses several things that matter in code.
>
> | The foreman says | What the program must also handle |
> |---|---|
> | the best cut for a short beam is known and does not change | true, but only if the state is the whole story; if cutting a piece costs something that depends on the previous cuts, the state needs to know the previous cut |
> | the foreman can try all lengths | for large `n` the number of choices per state matters; `O(n²)` is fine for `n = 2000` but not for `n = 10^6`, and then you need a faster way to find the best choice |
> | the price list is complete | in the passes problem the useful passes depend on the days; the state is a travel day, not a calendar day, which is what keeps the table small |
> | infinity is a number you can write on a card | in code, a careless `INF` can overflow, and then the minimum is wrong |

### Mistakes and misconceptions

> [!watch] Starting a minimum table at 0
> A table of minimum costs must start at a large value, otherwise `min` keeps the zero for ever. Only the base case is 0.

> [!watch] Overflow of infinity
> `INF + price` overflows if `INF` is `LLONG_MAX`. Take `INF` as `10^18` or skip cells that are still `INF`.

> [!watch] Forgetting the choice of not cutting
> In the rod problem the first piece may be the whole beam (`first = len`). A loop that stops at `len - 1` loses that choice.

> [!watch] Mixing up the rod and the knapsack
> The rod has unlimited copies of every piece length: the same length can be sold again and again. If each piece could be used only once, the state would need one more coordinate to say which pieces have been used.

> [!watch] Assuming the greedy choice works
> Selling the piece with the best price per unit of length first does not give the best revenue. For the prices `1 5 8 9` the best ratio belongs to length 3 (8 for 3 units, about 2.67 each). A beam of length 4 cut greedily is `3 + 1`, which earns 9, but `2 + 2` earns 10. Do not trust a greedy rule without a proof; the table needs no such proof.

> [!watch] Using the calendar and not the travel days as states
> A table over every calendar day is fine when the days are small, but with days up to `10^9` it cannot be built. Use the travel days as the states.

> [!watch] Printing infinity
> With coins of 5, the amount 3 cannot be paid. The cell still holds `INF`, and the program prints 1000000000000000000. After the table is filled, test the answer: if it is not below `INF`, print what the statement demands, often -1.

### Check yourself

**1. State and choice.** In the rod problem, what is the state, and what is the choice at each state?

<details class="answer">
<summary>Show answer</summary>

The state is the length `len` of the beam that is left. The choice is the length of the first piece, any value from 1 to `len`.

</details>

**2. Hand run.** The prices are `3 5 8`. What is `best[3]`, and which cuts achieve it?

<details class="answer">
<summary>Show answer</summary>

`best[1] = 3`, `best[2] = max(3 + 3, 5) = 6`, `best[3] = max(3 + best[2], 5 + best[1], 8) = max(9, 8, 8) = 9`. The cuts are three pieces of length 1.

</details>

**3. Cost.** How many table steps does the rod need for `n = 2000`, and does the passes problem with `n = 10^5` need more or fewer?

<details class="answer">
<summary>Show answer</summary>

The rod needs about `2000 · 2001 / 2 = 2 · 10^6` steps. The passes problem needs about `3 · 10^5` steps, fewer, although its input is 50 times longer, because each state has only three choices.

</details>

**4. The pointer.** Why can the pointer `from7` only move forward?

<details class="answer">
<summary>Show answer</summary>

The travel days are in increasing order, so `today - 7` only increases. The first travel day that a pass ending today covers can only move later.

</details>

**5. Infinity.** A minimum table uses `INF = LLONG_MAX` and the transition is `min(cost[j], cost[i] + 5)`. What can go wrong?

<details class="answer">
<summary>Show answer</summary>

If `cost[i]` is still `INF`, adding 5 overflows to a large negative number, and `min` picks it. Use a smaller `INF` such as `10^18`, or skip unreachable states.

</details>

**6. Spot the bug.** A student computes the passes table with the loop `for (int i = 1; i <= n; ++i) cost[i] = min(cost[i-1] + c1, cost[i-7] + c7, cost[i-30] + c30);`. What is wrong?

<details class="answer">
<summary>Show answer</summary>

The index `i - 7` counts travel days, but a 7-day pass covers 7 calendar days, which can include any number of travel days (and for `i < 7` the index is negative). The correct index is the number of travel days up to `today - 7`, which the pointers find.

</details>

### Variants and extensions

- **Rod with a fee per cut.** Subtract a fixed price for each cut: the transition becomes `price[first] + best[len - first] - fee` for `first < len`, and `price[len]` with no fee for the uncut beam. The Practice pack has a version of this.
- **Exact amounts.** If you need the pieces to add up to exactly the length, nothing changes for the rod. In problems where some totals cannot be made, unreachable states keep the value `INF`.
- **Fewest pieces.** Replace the price by 1 and the `max` by `min` to find the least number of pieces of the allowed lengths.
- **Reconstruction.** Store the winning first piece for each length and walk back from `n`.
- **Faster choices.** When the choice set is large, special structure can make the best choice faster to find than a full loop: monotone choices (Knuth, divide and conquer) or lines (convex hull trick) are covered in later articles ([[DP-08]], [[DP-09]]).

### What to practise next

- Go on to [[DP-01.05]], where the order of pieces matters.
- Fill the rod table by hand for the prices `2 3 7 8` and rebuild the cuts for length 6.
- Change the passes problem to allow a 365-day pass and find which line of code changes.

### Quick recap

- For a minimum or maximum, the transition takes `min` or `max` over every possible last (or first) piece, plus the best of what is left.
- A minimum table starts with a safe large value; only the empty problem has a known cost.
- The argument of the best choice can be stored to rebuild the solution.
- A beam of length `n` has `2^(n-1)` cuts, but only `n` states, so the table is a polynomial.
- When the states are the items of the input (travel days), pointers that only move forward keep the transitions cheap.
- A greedy rule for the best piece needs a proof; the table does not.
