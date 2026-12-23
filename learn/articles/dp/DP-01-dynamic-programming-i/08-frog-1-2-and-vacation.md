---
id: DP-01.08
title: "More than one state per position"
level: L3
hard: false
prereqs: [DP-01.01, DP-01.03, DP-01.04]
cues: ["more than one state per position", "state with the last choice", "dp with a mode", "buy and sell with a rest day", "cooldown", "holding or not holding", "up and down counters", "longest zigzag subsequence", "alternating subsequence", "the next move depends on the last move", "what you did yesterday matters", "several tables updated together", "update all states from the old values", "finite state machine as dp", "keep the best for each situation", "no two same moves in a row"]
---

> [!story] The market trader
> A trader at a market can hold at most one crate of fruit. Each morning she sees the price. If she owns no crate she may buy one. If she owns one she may sell it. Or she may do nothing. There is one more rule from the market council: after selling a crate she must sit out the next day, and cannot buy. When she goes to bed each night, she is in one of three situations: she owns a crate; she sold today and so must rest tomorrow; or she owns nothing and is free to buy. For each situation she keeps one number in her notebook: the most money she can have, if the days so far went as well as possible and ended in that situation. In the morning she computes three new numbers from the three old numbers and the new price, and throws the old ones away.

Up to now each position of the input had one number: `best[i]`. In many problems that is not enough, because what you may do next depends on what you did last. The fix is the same as in the counting section: put what matters into the state. Here the state at each position has a few **situations**, each with its own value, and the transition moves between situations. This section builds that idea on two problems: trading with a rest day, and the longest zigzag subsequence.

### The picture: three situations and the arrows between them

> [!picture] A notebook with one line for each situation
> A small machine with three states, and a number in each.
>
> | At the market | In the program |
> |---|---|
> | the trader's situation at night | a **situation** (a small part of the state) |
> | the money in the notebook for that situation | the value stored for it |
> | the three lines in the notebook | the three variables `holding`, `soldToday`, `free` |
> | the morning: three new lines from the old ones | one **step** of the table, from day `i - 1` to day `i` |
> | what the trader may do in each situation | the **arrows**: buy, sell, rest, wait |
> | "must rest tomorrow" | a situation of its own: its only arrow leads to `free` |
> | throwing away the old numbers | keeping only the previous day's values, since day `i` reads only day `i - 1` |
> | the best of all situations at the end | the **answer**: `max(soldToday, free)` (a trader who still holds a crate has not finished) |

![Three boxes in a row: free (nothing owned), holding (one share) and sold today (must rest). Arrows go from free to holding labelled buy, from holding to sold today labelled sell, and from sold today back to free labelled rest one day. Loops mark do nothing at free and waiting at holding.](img/states.svg)

The trace shows the three numbers day by day for the prices `1 2 3 0 2`. A dash means the situation cannot occur yet.

{{trace: DP-01/trade.trace.md}}

Follow the column `holding`. On day 1 she buys at price 1 and holds with `-1` in money. On day 4 the price is 0, so buying then is better: `free - 0 = 1` beats staying with the old crate (`-1`), and `holding` rises to 1. On day 5 she sells at 2: `soldToday = 1 + 2 = 3`. The answer is 3, from buying at 1, selling at 2, resting, buying at 0 and selling at 2.

### The idea in plain words

**When one number per position is not enough.** The rule "after a sale you must rest" means two days with the same price can be different: on one of them you may buy and on the other not. So the state cannot be only the day. It must also say whether you hold a crate or are resting. The extra information is small (three situations), so the table is three times as big and the work is three times as large, nothing worse.

**Each situation has its own meaning and its own transition.** Write them as sentences:
- `holding`: the most money after today if she ends the day owning a crate;
- `soldToday`: the most money after today if she sold today;
- `free`: the most money after today if she owns nothing and may buy tomorrow.

Then each transition is the same kind of "choose the last step" as before. To own a crate tonight she either already owned one last night and waited, or was free last night and bought today. To have sold today, she held one last night and sells at today's price. To be free tonight she was free last night and did nothing, or sold yesterday and rested today.

**All new values come from the old values.** In the update, the three new numbers must all be computed from the three old numbers, before any is overwritten. If `holding` were overwritten first, `soldToday` would use the new `holding` of today and allow buying and selling on the same day. The safe way is to compute three temporaries and then assign.

**Impossible situations.** At the start she holds nothing, so `holding` and `soldToday` cannot occur. Give them a very small value, and do not add a price to such a value without a check, or the arithmetic overflows.

**The second pattern: a counter for each direction.** A zigzag subsequence goes up, then down, then up, and so on. A prefix of the sequence has two interesting numbers: the longest zigzag so far that ends with a rise (`up`), and the longest that ends with a fall (`down`). The next element can extend one of them. A rise extends a zigzag that ended with a fall, and a fall extends one that ended with a rise. Two variables are enough, and the whole algorithm is one pass.

### A tiny example by hand

**Trading.** Prices `1 2 3 0 2`. Start: `holding` is impossible, `soldToday` is impossible, `free = 0`.
- Day 1, price 1: `holding = max(-, free - 1) = -1`. `soldToday` stays impossible. `free = max(0, -) = 0`.
- Day 2, price 2: `holding = max(-1, 0 - 2) = -1`. `soldToday = -1 + 2 = 1`. `free = max(0, -) = 0` (the old `soldToday` was impossible).
- Day 3, price 3: `holding = max(-1, 0 - 3) = -1`. `soldToday = -1 + 3 = 2`. `free = max(0, 1) = 1`. (She sold yesterday, so she is now free.)
- Day 4, price 0: `holding = max(-1, 1 - 0) = 1`. `soldToday = -1 + 0 = -1`. `free = max(1, 2) = 2`.
- Day 5, price 2: `holding = max(1, 2 - 2) = 1`. `soldToday = 1 + 2 = 3`. `free = max(2, -1) = 2`.

The answer is `max(soldToday, free) = max(3, 2) = 3`.

**Zigzag.** The numbers `1 7 4 9 2 5`. Start `up = down = 1`.
- 7 > 1: `up = down + 1 = 2`.
- 4 < 7: `down = up + 1 = 3`.
- 9 > 4: `up = down + 1 = 4`.
- 2 < 9: `down = up + 1 = 5`.
- 5 > 2: `up = down + 1 = 6`.

The answer is `max(6, 5) = 6`: the whole sequence zigzags (up, down, up, down, up).

### The precise version

The trader. Three values, updated together once a day.

{{code: DP-01/snippets.cpp region=trading}}

The zigzag. Two counters, one per direction.

{{code: DP-01/snippets.cpp region=zigzag}}

Rules to remember:

1. **List the situations** that change what you may do next, and give each a sentence.
2. **One value per situation per position,** the best possible if the position ends in that situation.
3. **Write one transition for each situation,** looking at every way to arrive at it.
4. **Compute all the new values from the old ones,** then assign. Use temporaries.
5. **Start with the correct initial situation** and mark the impossible ones with a safe very small value.
6. **The answer is the best over the situations that are allowed at the end** (here, not holding a crate).

### Why it works

**In one breath.** The situation at the end of a day contains everything the future depends on, so the best total for each situation can be computed from the best totals of the situations the day before, and the best final answer is the best among the valid final situations.

**The full argument.**

*The trader.* A schedule is a list of daily actions (buy, sell, nothing) that obeys the rules. Group the schedules of the first `i` days by the situation they end in. For each group, let `H`, `S`, `F` be the largest money of schedules ending with holding, with a sale that day, and free. Take a schedule that ends day `i` holding. On day `i` she either bought (so on day `i - 1` she was free, and had not sold that day, because after a sale she may not buy) or did nothing while holding (so she was holding on day `i - 1`). The first part is a schedule of `i - 1` days that ends free, and it can be replaced by a best one without breaking the rules, since the rules for day `i` only read the situation at the end of day `i - 1`. So `H_i = max(H_{i-1}, F_{i-1} - p_i)`. The same argument gives `S_i = H_{i-1} + p_i` (she sold, so she held the night before) and `F_i = max(F_{i-1}, S_{i-1})` (she did nothing, and she was free or had sold on the day before). Every valid schedule of `i` days is covered by exactly one of these cases, and every case builds a valid schedule, so the three numbers are right. The answer is the best of the situations in which she holds nothing, `S_n` and `F_n`; holding a crate at the end would be an unsold crate.

*The zigzag.* Let `up_i` and `down_i` be the lengths of the longest zigzag subsequences of the first `i` numbers that end with a rise and with a fall (a single number counts for both). We prove: if `a_i > a_{i-1}` then `up_i = down_{i-1} + 1` and `down_i = down_{i-1}`; the case `a_i < a_{i-1}` is the mirror image; if the two are equal, both stay.

First, `up_i <= down_{i-1} + 1`: a zigzag that ends with a rise at `a_i` has, before its last element, a zigzag among the first `i - 1` numbers that ends with a fall (or is a single number), which has length at most `down_{i-1}`.

Second, `up_i >= down_{i-1} + 1`. Take a longest zigzag `Z` in the first `i - 1` numbers that ends with a fall (or is a single number), and let its last element be `a_j`. If `a_j < a_i`, append `a_i`: this is a rise. Otherwise `a_j >= a_i > a_{i-1}`, so `j` is not `i - 1`, and `a_{i-1}` lies later than `a_j` and is smaller than it. Replace the last element of `Z` by `a_{i-1}`: the fall into it still holds, because it is even smaller than `a_j`. The length is the same and `Z` still ends with a fall, but now its last element is `a_{i-1} < a_i`, so appending `a_i` gives a zigzag one longer that ends with a rise.

Third, `down_i = down_{i-1}` when `a_i > a_{i-1}`. A zigzag ending with a fall at `a_i` has a previous element `a_k > a_i > a_{i-1}`, so `k < i - 1`. Replace `a_i` by `a_{i-1}`: the fall from `a_k` still holds, and the length is the same, so `down_{i-1} >= down_i`. The reverse inequality is clear because a zigzag of the first `i - 1` numbers is also one of the first `i`.

The three cases together prove the two-counter loop.

**Check on the tiny example.** The trading table for `1 2 3 0 2` gave 3, and the best schedule (buy 1, sell 2, rest on day 3, buy 0, sell 2) earns `1 + 2 = 3`. Could anything beat 3? Buying at 1 and selling at 3 on day 3 earns 2, and then she is resting on day 4 and cannot buy at 0; she can buy only on day 5 and cannot profit. So 3 is the best. The zigzag run gave 6 for six numbers that alternate, which is the length of the whole sequence and so cannot be beaten.

### What it costs

Both algorithms make one pass over the input with a constant amount of work per element: `O(n)` time and `O(1)` memory, since each step reads only the previous step. The trader has 3 values per day and the zigzag 2.

What does the rest rule cost in profit? The run compares, on random price paths, the best profit with the rest rule with an upper bound that no rule can beat, the sum of all the day-to-day rises (it would even allow selling and buying on the same day).

{{code: DP-01/trading.run.md}}

On long random price paths the rest rule leaves her about 88% of that upper bound, and on a path of only 100 days about 93%.

### Example problem E1: trading with a rest day

> **Problem.** You know the prices of a share on `n` days. Each day you may buy one share (if you hold none and did not sell yesterday), sell the share you hold, or do nothing. You hold at most one share, start with none, and any share you still hold at the end is worth nothing. Print the largest possible profit (the total of selling prices minus the total of buying prices).
>
> Limits: `1 <= n <= 10^5`, `1 <= price <= 10^9`.
>
> Sample input: `5` and the prices `1 2 3 0 2`. Sample output: `3`.

The sample is the trace above.

**Plan.**
1. **Situations.** `holding`, `soldToday`, `free`, each the largest money at the end of the day.
2. **Transitions.** `holding' = max(holding, free - p)`, `soldToday' = holding + p`, `free' = max(free, soldToday)`.
3. **Start.** `free = 0`, the other two impossible. **Answer.** `max(soldToday, free)`.

{{code: DP-01/stock.teach.cpp region=solve}}

The impossible value `-2^60` is checked before `holding + p` is computed, so it never grows into an overflow. The profit can reach `5 · 10^13`, which needs `long long`.

The program was compared with a slow one that tries every action on every day by recursion over the day, whether she holds a share and whether she sold yesterday, and takes the best money. The random inputs have 1 to 12 days in three modes: independent prices from 1 to 9, a random walk that moves by -2 to +2 (never below 1), and a rising path with steps of +1 or +2. The hand-made inputs include one day, two days rising and falling, `1 2 4`, the sample, a falling path `5 4 3 2`, `6 1 3 2 4 7`, `1 4 2 7 5 3 6`, four equal prices, the prices `1 1000000000 1 1000000000 1` and `2 1 4 5 2 9 7 1`.

**Cost.** `O(n)` time and `O(1)` memory.

**Contest version.** The same three variables, reading the prices as they come.

{{code: DP-01/stock.contest.cpp region=snippet}}

### Example problem E2: the longest zigzag subsequence

> **Problem.** You are given `n` integers. A subsequence keeps some of them in their original order. It is a *zigzag* if the differences between neighbouring kept numbers are never zero and alternate in sign: up, down, up, and so on, or down, up, down, and so on. A single number is a zigzag. Print the length of the longest zigzag subsequence.
>
> Limits: `1 <= n <= 10^5`, `|a| <= 10^9`.
>
> Sample input: `10` and `1 17 5 10 13 15 10 5 16 8`. Sample output: `7`.

In the sample, the subsequence `1 17 5 15 5 16 8` has the differences `+16 -12 +10 -10 +11 -8`, which alternate. The counters end at `up = 6` and `down = 7`.

**Plan.**
1. **Situations.** `up` is the longest zigzag ending with a rise, `down` the longest ending with a fall.
2. **Transitions.** If `a_i > a_{i-1}`, then `up = down + 1`. If `a_i < a_{i-1}`, then `down = up + 1`. If equal, nothing changes.
3. **Start.** `up = down = 1`. **Answer.** `max(up, down)`.

{{code: DP-01/zigzag.teach.cpp region=solve}}

Only the two last numbers are compared, which is why the loop looks at `a[i]` and `a[i - 1]` and never needs the earlier part of the sequence: all of that history sits in the two counters.

The program was compared with a slow one that tries every subsequence of the numbers (a bit mask of up to 13 bits) and checks that all differences are non-zero and alternate. The random inputs have 1 to 13 numbers from a small range of 2 to 10 distinct values, so that equal neighbours are common. The hand-made inputs include one number, two equal numbers, two different numbers, `1 7 4 9 2 5`, the sample, a rising run of nine, five equal numbers, `1 3 3 3 2 2 5`, `5 1 5 1 5 1 5 1` and `1 2 2 1 1 2`.

**Cost.** `O(n)` time and `O(1)` memory.

**Contest version.** The same loop.

{{code: DP-01/zigzag.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the notebook stops helping
> The trader's notebook is a fair model of a finite number of situations. It breaks in these ways.
>
> | The notebook says | What the program must also handle |
> |---|---|
> | three situations are enough | if the rule were "wait two days" or "hold up to three crates", the number of situations grows, and so does the table; the cost is the number of situations times the work per transition |
> | each night has exactly three lines | impossible situations (such as holding on day 0) must be marked, or the program may use them |
> | the notebook is rewritten each morning | the program must compute the three new numbers from the three old ones before any is overwritten |
> | the best money in each situation is all that matters | for the zigzag, the best length alone is enough because of the exchange argument; for some rules the last value must also be in the state, and then the table is larger |
> | the final answer is any situation | the end situations must be checked against the rules: a crate still held may not count |

### Mistakes and misconceptions

> [!watch] Overwriting a value before it is used
> If `holding` is updated first and `soldToday` then reads the new `holding`, she can buy and sell on the same day. Use temporaries for all the new values.

> [!watch] Using the wrong situation for "yesterday sold"
> The new `holding` must read `free`, not `max(free, soldToday)`, or she can buy on the day after a sale.

> [!watch] Adding to an impossible value
> A value such as `-2^60` plus a price is still very small, but repeated additions across many days can overflow. Test for the impossible marker before adding.

> [!watch] Believing a greedy rule for trading
> "Buy at every local low, sell at every local high" ignores the rest rule, and it breaks on the sample `1 2 3 0 2`: it would sell on day 2 and day 3 (separately) and lose the chance to buy on day 4.

> [!watch] Counting equal neighbours as a change of direction in the zigzag
> A difference of 0 is not a step. The counters must stay as they are when `a_i = a_{i-1}`. Using `>=` and `<=` in place of `>` and `<` over-counts.

> [!watch] Thinking more situations mean a harder problem
> The method does not change; only the number of lines in the notebook does. Write the situations, then each transition, and the code follows.

> [!watch] Taking the answer from the wrong situation
> On the last day, `holding` contains the money after a purchase, with the share still in hand. If you print the largest of all three, or `holding` itself, the result can be wrong or negative. For the prices `5 4` the right answer is 0. Use the larger of `soldToday` and `free`.

### Check yourself

**1. Situations.** In the trading problem, why are `soldToday` and `free` two different situations?

<details class="answer">
<summary>Show answer</summary>

Both mean "no crate tonight", but from `free` she may buy tomorrow and from `soldToday` she may not. What she may do next differs, so they must be kept apart.

</details>

**2. Hand run.** Prices `3 1 4`. What are the three values after each day and what is the answer?

<details class="answer">
<summary>Show answer</summary>

Day 1: `holding = -3`, `soldToday` impossible, `free = 0`. Day 2: `holding = max(-3, -1) = -1`, `soldToday = -3 + 1 = -2`, `free = 0`. Day 3: `holding = max(-1, 0 - 4) = -1`, `soldToday = -1 + 4 = 3`, `free = max(0, -2) = 0`. The answer is `max(3, 0) = 3` (buy at 1, sell at 4).

</details>

**3. Reading the right situation.** Why must the new `holding` read `free` and not `max(free, soldToday)`?

<details class="answer">
<summary>Show answer</summary>

Because she may not buy on the day after a sale. A schedule that sold yesterday is in `soldToday`, and from there the only move is to rest, so its money can reach `holding` only two days after the sale, through `free`.

</details>

**4. Zigzag by hand.** What are `up` and `down` at the end for `3 3 4 4 2`?

<details class="answer">
<summary>Show answer</summary>

Start `1, 1`. Second 3 equals the first: no change. 4 > 3: `up = 2`. The second 4 is equal: no change. 2 < 4: `down = up + 1 = 3`. The answer is 3 (for example `3 4 2`).

</details>

**5. Cost.** What is the time and memory of both algorithms for `n = 10^5`?

<details class="answer">
<summary>Show answer</summary>

Time `O(n)`, about `3 · 10^5` simple steps for the trader and `10^5` for the zigzag. Memory `O(1)` apart from the input.

</details>

**6. Spot the bug.** A student starts the zigzag counters with `up = down = 0`. What does the program print for the single number `5`, and what is correct?

<details class="answer">
<summary>Show answer</summary>

It prints 0, but a single number is a zigzag of length 1. The counters must start at 1 because the first number alone is a valid zigzag that either direction may extend.

</details>

### Variants and extensions

- **Fee per sale.** Subtract a fixed fee when she sells: `soldToday' = holding + p - fee`. The structure stays.
- **At most** `k` **trades.** Add the number of trades to the state: a table `holding[j]`, `free[j]` for `j` trades so far.
- **Several shares.** Allow up to `m` shares: the situation is the number of shares held, `0..m`.
- **Weighted zigzag.** If each number has a value to collect, the counters become best sums, and the argument above fails because the exchange changes the value. For that a table indexed by the last element and a data structure is used ([[DP-07]]).
- **Strings.** The same two-counter idea solves "longest alternating run" problems on arrays.

### What to practise next

- Go on to [[DP-01.09]], where you choose the state before writing any code.
- Change the rest rule to "rest two days" and decide how many situations are needed.
- Run the trader by hand on `2 1 4 5 2 9 7 1` and compare with the table.

### Quick recap

- When what you may do next depends on what you did last, put that into the state as a situation with its own value.
- Write one sentence per situation and one transition per situation, from the situations of the previous position.
- Compute all the new values from the old values before you assign any of them.
- Impossible situations need a very small marker that is never added to without a check.
- The answer is the best over the situations that may legally end the process.
- The zigzag needs only two counters because a rise can follow any zigzag that ended with a fall.
