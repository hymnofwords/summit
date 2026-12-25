---
id: CPX-03.06
title: "Pseudo-polynomial DP"
level: L5
hard: false
prereqs: [CPX-03.05]
cues: ["pseudo-polynomial", "subset sum DP", "partition into two equal piles", "sum of values is small", "bitset subset sum", "minimum difference of two groups"]
---

> [!story] Sharing the coins fairly
> Two friends split a pile of coins so that the two totals are as close as possible. With five coins they could try every split. With a hundred coins there are more splits than atoms in a person.
>
> But the totals themselves are small: a few hundred. So ask a different question. Which totals can be made at all?

Subset sum is NP-hard, yet it has a fast and simple method **when the numbers are small**. The catch is hidden in the word "small".

### The picture: a row of lamps

> [!picture] One lamp per total
> Hang a lamp for every total from 0 to half the sum. Lamp 0 is on. For each new coin, every lit lamp lights another one that many places along.
>
> | In the picture | In the table |
> |---|---|
> | lamp `s` | `can[s]` |
> | lit at the start | `can[0] = true` |
> | adding a coin `x` | lamp `s - x` lights lamp `s` |
> | lighting from high to low | each coin used once |
> | the highest lamp up to half | the fairest split |

![One box per possible sum, not per subset.](img/sums.svg)

### The idea in plain words

**Reachable totals.** A total is reachable if some group of coins adds to it.

**Each coin once.** Update from the largest total downwards, so that a coin cannot be counted twice in one pass.

**Answer.** With total `T`, the best smaller share is the largest reachable `s ≤ T/2`, and the difference is `T - 2s`.

The work is `n` times `T`. It does not mention `2^n` at all.

### A tiny example by hand

Coins `3, 1, 1, 2, 2`, total 9, so look at totals `0` to `4`.

> [!pause] Before the table: predict
> Is total 4 reachable after the first two coins?

{{trace: CPX-03/pseudo.trace.md}}

After `3` and `1` the lamps `0, 1, 3, 4` are lit; after the second `1` all five are. The best smaller share is 4, the larger is 5, and the difference is 1.

### The precise version

`can` has `T/2 + 1` entries. For each coin `x`, for `s` from `T/2` down to `x`: `can[s] = can[s] or can[s - x]`.

{{code: CPX-03/pseudo.teach.cpp region=solve}}

**Why "pseudo".** The running time `O(n T)` is polynomial in the **value** `T`, but the input holds `T` in about `log T` digits. Doubling the number of digits squares `T`. So the method is exponential in the length of the input, which is why it does not prove P equals NP.

With `n = 100` and values up to 100, `T ≤ 10^4` and the work is `5 * 10^5`. With values up to `10^12`, the table cannot even be allocated.

### Why it works

**In one breath.** After processing some coins, `can[s]` is true exactly when a group of those coins sums to `s`.

**Proof by induction.** Before any coin, only 0 is reachable. Take the next coin `x`. A total reachable using the enlarged set either does not use `x`, and was reachable before, or uses `x` once, and then `s - x` was reachable before. Because `s` runs downwards, `can[s - x]` has not yet been updated for this coin when it is read, so it still refers to the earlier coins only. Hence the update is exactly the union of the two cases.

**Check on the tiny example.** After all coins, totals `0..4` are lit; 4 comes from `3 + 1`. ✓

### What it costs

`O(n T)` time and `O(T)` memory. With a bitset the time divides by 64.

| `n` | `T` | simple loop | bitset |
|:---:|:---:|:---:|:---:|
| 100 | 10^4 | 10^6 | trivial |
| 1,000 | 10^5 | 10^8 | 1.6 * 10^6 |
| 10,000 | 10^6 | 10^10 | 1.6 * 10^8 |

The bitset form is one line per coin: `can |= can << x`, and no downward loop is needed because the shift reads the old value.

### Example problem E1: the two friends

> **Problem.** Given `n` positive integers, split them into two groups with the smallest difference of sums and print that difference.
>
> Limits: `n ≤ 100`, values up to `1000`.
>
> Example: `3 3 3` gives `3`.

**Testing.** The program was compared with trying every split on small inputs, including a single coin and very unequal ones.

**Contest version.**

{{code: CPX-03/pseudo.contest.cpp region=snippet}}

### Variants of the table

**Unlimited coins:** run `s` upwards so the same coin may be used again.

**Count the ways:** store counts instead of truth values, modulo a prime.

**Fewest coins:** store the minimum number of coins.

**Knapsack:** `best[w]` is the greatest value with weight at most `w`; same downward loop.

**Bounded counts:** split a count `c` into `1, 2, 4, ...` and a remainder, giving `O(log c)` items.

### Worked example: binary splitting

A coin of value `5` is available `13` times. Split 13 into `1, 2, 4, 6`: all counts from 0 to 13 are sums of some of these, so four items with values `5, 10, 20, 30` replace thirteen coins.

### Choosing the dimension

Look at what is small. If **weights** are small, index by weight. If **values** are small and weights huge, index by total value and store the smallest weight that achieves it: `light[v]`. Then the answer is the largest `v` with `light[v] ≤ capacity`.

For items `(weight, value)` = `(10^9, 3)` and `(5 * 10^8, 2)` with capacity `10^9`: `light[0]=0`, `light[2]=5*10^8`, `light[3]=10^9`, `light[5]=1.5*10^9`. The best is `v = 3`. ✓

### Worked example: huge weights, small values

A knapsack has capacity 10 billion, and the items weigh billions. An array over the capacity is impossible. But the values are tiny. So turn the question round: for each **value**, what is the **least weight** that achieves it?

In billions, take items of (weight, value) `(6, 3)`, `(5, 2)` and `(5, 2)`:

| value | 0 | 2 | 3 | 4 | 5 | 7 |
|:---|:---:|:---:|:---:|:---:|:---:|:---:|
| least weight | 0 | 5 | 6 | 10 | 11 | 16 |

The best value with weight at most 10 is 4. The table has as many entries as the total value, 7, and the weights appear only as contents. With 100 items of value up to 1,000 there are `10^5` entries and `10^7` steps, for weights of any size.

If the values are large too, divide them all by a number `K` and round down. The table shrinks by the factor `K`. Each item loses less than `K` of its value, so the result loses less than `n · K`. That turns an exact method into an approximation whose error you choose yourself.

### Worked example: jobs with deadlines

Each job has a duration, a deadline and a value. Only jobs finished in time count.

| job | duration | deadline | value |
|:---|:---:|:---:|:---:|
| A | 3 | 5 | 5 |
| B | 2 | 5 | 6 |
| C | 4 | 7 | 7 |

First observation: a set of jobs that can be done at all can be done **in order of deadlines**. So sort, and decide "take or leave" one after the other. The table index is the time used so far, and an entry is allowed only up to the job's deadline.

- After A: time 3 has value 5.
- After B: time 2 has 6, time 3 has 5, time 5 has 11.
- After C: time 4 has 7, time 6 has `6 + 7 = 13`, time 7 has `5 + 7 = 12`. Time 9 would be too late.

The best is 13, with B and C. The cost is `n · (largest deadline)`. That is fine for deadlines up to `10^5` and useless for `10^9`. In that case ask whether all values are equal, because then a greedy method with a heap solves it.

### Where the picture breaks

> [!picture] Where lamps run out
> The method is only as good as the size of the numbers.
>
> | The picture says | What to remember |
> |---|---|
> | totals are few | values of `10^12` make the row impossible |
> | non-negative steps | negative numbers need an offset |
> | integers | fractions need scaling, which grows the row |
> | one kind of limit | two capacities need a two-dimensional table |

### Mistakes and misconceptions

> [!watch] Going upwards when each coin exists once
> There is a single coin 3. Upwards, 3 is lit from 0, then 6 from 3, then 9 from 6, all with the same coin. Downwards, each place looks at values that do not contain this coin yet. Going upwards is right only if a coin may be used again and again.

> [!watch] Calling `O(nT)` polynomial
> For `T = 10^6` the table is fast, for `T = 10^18` impossible, although the number has only three times as many digits. The time grows with the **value** and not with the length of the input. That is why it is called pseudo-polynomial.

> [!watch] A table for `T` and a loop for `T/2`
> You reserve half of the total and let the loop start at the total: it writes behind the end. Or the other way round, and entries above the half are never set, but are read at the end. Choose one limit, and use the same variable for the size, the loop and the output.

> [!watch] Negative indices
> `for (int s = half; s >= 0; --s) can[s] = can[s] || can[s - x];` reads `can[-3]` for `x = 3`, `s = 0`. That is foreign memory, often not 0, and totals light up that nobody can reach. Stop at `s >= x`.

> [!watch] Taking a reference to an entry of `vector<bool>`
> `bool& b = can[5];` does not compile, and `auto b = can[5];` keeps a connection to the vector. The type stores eight flags in a byte, so there is no single `bool` to point to. Use `vector<char>`, or a `bitset`, which can also shift the whole table in one line.

> [!watch] Concluding small values from a small `n`
> `n` is 100, so "knapsack table". But the values go up to 10^12, and the table would need 10^14 places. Look at the limit of the **values** separately. Small `n` and huge values point to splitting in halves, or to branch and bound.

> [!watch] Adding up the remainders of the best half wrongly
> For the coins 3, 1, 1, 2, 2 the total is 9 and the best smaller share 4. You print `9 - 4 = 5`, the larger share. The task asks for the **difference**: `9 - 2 · 4 = 1`. Check it with two shares written out: 3 + 1 and 1 + 2 + 2.

### Check yourself

**1. Predict.** Reachable totals for coins `2, 5`.

<details class="answer">
<summary>Four</summary>

`0, 2, 5, 7`: nothing, each coin alone, and both.

</details>

**2. True or false.** Subset sum with `n = 100` and values up to `10^3` is easy.

<details class="answer">
<summary>T = 10^5</summary>

True. The sums reach at most `10^5`, so the table needs about `100 · 10^5 = 10^7` steps.

</details>

**3. Find the bug.** `for (int s = x; s <= half; ++s) if (can[s-x]) can[s] = true;`

<details class="answer">
<summary>Direction</summary>

It runs upwards, so one coin may be used several times. For single use, start at `half` and go down to `x`.

</details>

**4. What changes if...** you must split into two groups with equal **counts** too?

<details class="answer">
<summary>Extra dimension</summary>

Track the number of coins used as well as the total.

</details>

**5. Compute by hand.** Difference for coins `1, 1, 1, 100`.

<details class="answer">
<summary>Big one dominates</summary>

97. The 100 stands alone against `1 + 1 + 1 = 3`, and no other split is closer.

</details>

**6. Explain it back.** Why does the method not make NP-hard problems easy?

<details class="answer">
<summary>Digits</summary>

The table has one entry for each value up to the target. One more digit in the target makes it ten times as large. So the time is exponential in the length of the input.

</details>

### The bitset in code

`bitset<100001> can; can[0] = 1; for (int x : a) can |= can << x;`

The shift builds a copy of the old row moved `x` places, and the or merges it in. Because the right side is computed from the old value, each coin is used at most once. The size of a `bitset` is fixed at compile time, so pick the largest total the limits allow.

### Grouping equal values

If the values add to `T`, there are at most about `sqrt(2T)` different values. Group equal ones and split each count by powers of two. The number of items drops to about `O(sqrt T)` up to a logarithm, and a bitset then solves totals of a million quickly. This matters in tree problems where the component sizes must be split into two sides: the sizes add to `n`, so the trick applies directly.

### Negative numbers

With values that may be negative, the reachable totals run from the sum of the negatives to the sum of the positives. Shift every index by the magnitude of the negative sum, so index 0 stands for the smallest total. For a positive item loop downward, for a negative item loop upward, so that the item is still used once.

### A table of choices

| Question | Stored in the table | Combine with |
|:---|:---|:---|
| can the total be made | true or false | or |
| how many ways | a count | add, with a modulus |
| fewest items | a number | minimum of plus one |
| best value within weight | a value | maximum |
| smallest weight for a value | a weight | minimum |

The loop is the same in every row. Only the stored type and the merge change, which is why this is one technique and not five.

### A worked knapsack row

Capacity 7 with items `(3, 4)`, `(4, 5)`, `(5, 6)` as (weight, value). The row `best[0..7]` starts at all zeros. After the first item, entries 3 to 7 hold 4. After the second, entries 4, 5, 6 hold 5 and entry 7 holds 9, from 5 plus the old `best[3] = 4`. After the third, entry 5 becomes 6 and entry 7 stays 9, since `6 + best[2] = 6` is smaller. So the answer is 9, using the first two items with total weight 7.

Running the second item upward instead would let `best[6]` read the already updated `best[2]`, and with a light item it would take the same item several times. Trace one row on paper once and the direction of the loop stops being a thing to memorise.

### Change one thing

The target must be hit **exactly** and you must list the coins. Predict the extra memory. Store, for each total, the first coin that lit it; walk back from the target subtracting those coins. Because a lamp is lit only once, the chain uses each coin at most once.

### Variants and extensions

- **Bitsets.** If you only ask "is this sum possible?", a shift and an OR handle 64 sums at once ([[DP-10.07]]).
- **Remainders.** With endless coins and a huge target, look only at the smallest reachable sum for each remainder ([[GR-12.08]]).
- **Approximation schemes** that round values to shrink the table.
- **Groups with convex values.** If the best value of a group rises by less and less, two groups can be joined in linear time ([[RARE-06.01]]).

### What to practise next

- Fill the lamp row for `4, 6, 7`.
- Code the reconstruction.
- Continue with special structure.

### Quick recap

- Index by total, not by subset.
- Loop downwards for single use.
- `O(nT)`: fine when `T` is small.
- "Pseudo" because of the digits.
