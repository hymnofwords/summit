---
id: CPX-03.03
title: "What small constraints are then telling you: bitmask DP"
level: L5
hard: false
prereqs: [CPX-03.02]
cues: ["n at most 20", "bitmask DP", "Held-Karp", "travelling salesman DP", "DP over subsets", "visited set as a mask", "constraints tell the algorithm"]
---

> [!story] The delivery round
> A courier has eight drops and wants the shortest round trip. Listing all orders means thousands of them for eight drops, and many millions for twelve.
>
> But look at what a half-finished round needs to remember: which drops are done, and where the courier stands. Not the order in which they were done.

A statement with `n ≤ 18` or `n ≤ 20` is a message from the setter: exponential in `n` is intended.

### The picture: a logbook of situations

> [!picture] One line per situation
> Each line of the logbook reads: "these places are done, I am standing here, best cost so far". Two different routes leading to the same situation share a line, and only the cheaper survives.
>
> | On the round | In the table |
> |---|---|
> | the set of drops done | a bit mask `s` |
> | where the courier stands | vertex `v` |
> | cheapest way there | `best[s][v]` |
> | going to one more drop | set bit `u` in `s`, ending at `u` |
> | returning home | last step added at the end |

![Sets of visited cities ordered by size, each built from a smaller one.](img/subsets.svg)

### The idea in plain words

**The limit is the hint.** Read `n` first.

| largest `n` | what usually fits |
|:---:|:---|
| 10 to 11 | all permutations |
| 18 to 20 | DP over subsets, `2^n n^2` or `3^n` |
| 24 to 26 | subsets with cheap work each |
| 40 to 50 | meet in the middle, branch and bound |
| 100 to 1000 | special structure or a polynomial method |

**DP over subsets** replaces the order of visiting, `n!` possibilities, by the set visited, `2^n` possibilities.

### A tiny example by hand

Four cities. The costs from each city: city 0 to 1, 2, 3 is `2, 9, 10`; city 1 to 0, 2, 3 is `1, 6, 4`; city 2 to 0, 1, 3 is `15, 7, 8`; city 3 to 0, 1, 2 is `6, 3, 12`.

> [!pause] Before the table: predict
> What is the cheapest path from 0 that has visited 1 and 2 and ends at 2?

{{trace: CPX-03/tsp.trace.md}}

Each row is built from rows with one city fewer. The row `{0,1,2}`, ending at 2, is `0 to 1 to 2 = 2 + 6 = 8`; ending at 1 it is `0 to 2 to 1 = 9 + 7 = 16`. The final step back to city 0 closes the loop.

### The precise version

State: `best[s][v]`, the cheapest path from city 0 that visits exactly the cities in `s` and ends at `v`. Base: `best[{0}][0] = 0`. Step: for each unvisited `u`, `best[s + u][u] = min(best[s + u][u], best[s][v] + w[v][u])`. Answer: `min over v of best[all][v] + w[v][0]`.

{{code: CPX-03/tsp.teach.cpp region=solve}}

This is the method of Held and Karp. Three details matter.

1. **Order of masks.** Adding a city makes the mask numerically larger, so a plain increasing loop processes predecessors first.
2. **A large infinity** that cannot overflow when a weight is added.
3. **The one city case** returns 0, since there is no return edge to pay.

### Why it works

**In one breath.** The cost of finishing a round depends only on the set already visited and the current city, so only the cheapest way to reach that situation matters.

**Proof.** Take the best tour and cut it after `k` cities: it consists of a path to the situation `(s, v)` and a remainder that visits the other cities and returns. The remainder depends only on `s` and `v`. If a cheaper path to `(s, v)` existed, swapping it in would give a cheaper tour, which contradicts the choice. So the tour's prefix is optimal for its situation, and the recurrence, which takes the minimum over the possible previous cities, computes exactly that optimum, by induction on the size of `s`.

**Check on the tiny example.** `best[{0,1,3}][3] = 2 + 4 = 6` through city 1. ✓

### What it costs

`2^n n` states, each extended to `n` cities: `O(2^n n^2)` time, `O(2^n n)` memory.

| `n` | states | steps | memory at 8 bytes |
|:---:|:---:|:---:|:---:|
| 12 | about 49,000 | 600,000 | 0.4 MB |
| 16 | about 10^6 | 1.7 * 10^7 | 8 MB |
| 20 | about 2 * 10^7 | 4 * 10^8 | 168 MB |

Memory runs out before time. For `n = 20`, store 32-bit values when they fit.

### Example problem E1: the courier

> **Problem.** Given the `n x n` cost matrix, print the cost of the cheapest round trip from city 0 through all cities.
>
> Limits: `n ≤ 16`, costs up to `10^9`, the matrix need not be symmetric.
>
> Example: the four cities above.

**Testing.** The program was compared with trying every order, on random matrices with large and small costs.

**Contest version.**

{{code: CPX-03/tsp.contest.cpp region=snippet}}

### Other faces of the same table

**Cheapest path through all cities, any start.** Start every `best[{v}][v] = 0` and drop the return step.

**Count Hamiltonian paths.** Replace minimum by sum.

**Assignment problem.** Give job `popcount(s)` to one of the unused workers: `dp[s]` with `2^n n` work, a much smaller table since the position is implied.

**Set cover.** `dp[covered]`, trying every set from each state.

**Partition into groups.** Iterate over submasks of each mask: `3^n` in total, since each element is in the submask, in the rest, or in neither.

### Worked example: jobs and workers

Three workers, costs per job: worker A `9, 2, 7`, worker B `6, 4, 3`, worker C `5, 8, 1`. Fill job 0 first: one of A, B, C, giving `dp{A}=9, dp{B}=6, dp{C}=5`. Job 1: `dp{A,B} = min(9 + 4, 6 + 2) = 8`, `dp{A,C} = min(9 + 8, 5 + 2) = 7`, `dp{B,C} = min(6 + 8, 5 + 4) = 9`. Job 2: `dp{all} = min(8 + 1, 7 + 3, 9 + 7) = 9`. The optimum is A on job 1, B on job 0, C on job 2: `2 + 6 + 1 = 9`. ✓

### Reading a limit as a sentence

A statement rarely says "use bitmask DP". It says it through numbers. "`n ≤ 15` types of fruit and `10^5` baskets": the fruit types become the mask and the baskets are processed one after another. "A grid with `6` columns and `100` rows": the column pattern of one row is the mask. Find the small dimension, make it the set, and let the large dimension drive the loop.

### Worked example: rides in a lift

A lift carries at most 8 units. Four people weigh `5, 4, 3, 4`. What is the smallest number of rides? Orders of people would be `4!`. Use masks and store a **pair**: the number of rides, and the load of the last one. Smaller pairs are better.

| group | best pair |
|:---|:---:|
| `{5}` | (1, 5) |
| `{5, 3}` | (1, 8) |
| `{5, 4}` | (2, 4) |
| `{5, 3, 4}` | (2, 4) |
| all | (2, 8) |

The entry for `{5, 3, 4}` comes from `{5, 3}` with the 4 in a new lift. The last person of weight 4 then joins. Two rides suffice.

Why may one forget everything except this pair? Fewer rides beat any load, since a new ride always has room for one person. With equal rides the lighter last load can do everything the heavier one can. For `n = 20` that is 20 million steps.

### Where the picture breaks

> [!picture] Where the logbook overflows
> The method trades time for memory.
>
> | The picture says | What to remember |
> |---|---|
> | the past is just a set | some problems need the order too, and then the state grows |
> | any `n ≤ 20` works | `n^3` extra work per state may not |
> | costs add along a path | non-additive costs may break the recurrence |
> | one table is enough | sometimes two halves combined is faster |

### Mistakes and misconceptions

> [!watch] An infinity that overflows
> `best[s][v]` still holds `LLONG_MAX`, and you add a cost of 5. The sum becomes a large negative number and beats every real tour. Use a value such as `10^18`, or skip states that were never reached.

> [!watch] Forgetting the way home
> The best path through all four cities ends somewhere, and you print its cost. But a tour returns to the start, so `cost[v][0]` is missing. The city with the cheapest path is not always the one with the cheapest tour: compute the sum for **each** last city, then take the minimum.

> [!watch] A mask that does not contain the current city
> `best[{0,1}][2]` means "visited 0 and 1, standing in 2", which contradicts itself. If such states get values, some cities are counted as free although you stand there, and are visited twice. Skip the state if bit `v` is not set in `s`.

> [!watch] A table for `n = 25`
> `2^25 · 25` is about 839 million entries. As 4-byte numbers that is more than 3 GB. The steps would be 25 times more. This method ends at about 20 cities. With 25, look for another structure in the task.

> [!watch] Precedence of `<<` and `|`
> `1 << u | s` is read as `(1 << u) | s`, which is right by chance. But `1 << u + 1` means `1 << (u + 1)`, and `s & 1 << u == 0` compares first. Write brackets around each shift, and nobody needs to remember the table.

> [!watch] Sorting the masks by the number of cities
> You collect all masks of size 1, then of size 2, and so on, with 20 extra lines. It is not needed: adding a city sets a bit, so the new mask is always **larger** as a number. A plain loop from 1 to `2^n - 1` sees each state after all those it depends on.

> [!watch] Starting from every city
> A tour is a ring, so each of its cities may be the start. If you run the DP once for each start, you do the same work `n` times and get the same minimum. Fix city 0 as the start. Only for a path **without** return must all starts be allowed, and then one run with all of them is enough.

### Check yourself

**1. Predict.** States for `n = 10`.

<details class="answer">
<summary>2^n n</summary>

`2^10 · 10 = 10,240`: a set of visited cities and the city where you stand.

</details>

**2. True or false.** The order of visited cities is stored.

<details class="answer">
<summary>Only the set</summary>

False. Only the set and the last city are stored. The order inside does not influence what comes next.

</details>

**3. Find the bug.** `if (s >> u & 1) best[s | 1 << u][u] = ...`

<details class="answer">
<summary>Condition</summary>

It extends to cities that are already in `s`. The test must be `!(s >> u & 1)`, so that only new cities are added.

</details>

**4. What changes if...** the tour need not return?

<details class="answer">
<summary>Answer</summary>

Leave out the way home: the answer is the minimum of `best[all][v]` over all last cities `v`.

</details>

**5. Compute by hand.** Orders of 8 drops from a fixed start.

<details class="answer">
<summary>Factorial</summary>

`8! = 40,320`, one order for each arrangement of the eight drops.

</details>

**6. Explain it back.** Why can two routes share a state?

<details class="answer">
<summary>Same future</summary>

The remaining choices depend only on what is done and where you are.

</details>

### Building the path back

The table holds costs. To print the tour itself, store for each state the previous city that achieved the minimum. Start from the best final city, follow the stored predecessors while removing each city from the mask, and reverse the list. The extra memory equals the size of the cost table, and a byte per entry is enough for `n ≤ 127`.

In the four city example, the cheapest tour costs 21. The final row `{0,1,2,3}` gives `20, 18, 16` for ends 1, 2, 3, and returning costs `1, 15, 6`. The totals are `21, 33, 22`, so the tour ends at city 1. Its predecessor chain leads back through cities 3 and 2 to city 0, giving `0, 2, 3, 1, 0` with cost `9 + 8 + 3 + 1 = 21`. ✓

### Submasks and the 3^n loop

To split a set into groups, loop over all submasks of each mask with

`for (int t = s; t > 0; t = (t - 1) & s)`

Across all `s` this visits `3^n` pairs. For `n = 16` that is about 43 million, comfortable; for `n = 20` it is 3.5 billion, too slow. A common use: `cost[t]` is the price of one group, and `dp[s] = min over t of dp[s without t] + cost[t]`. Forcing `t` to contain the lowest set bit of `s` avoids counting the same split in several orders and halves the work.

### Choosing the smaller dimension

A grid with 10 rows and 1000 columns, placing tiles column by column: the mask describes which cells of the next column are already filled, `2^10` states, and each column is processed in turn. Rotating the grid would give `2^1000` states. Read both limits and put the set on the short side.

### Memory tricks

Process masks grouped by their number of set bits and keep only two groups at a time when you need the value but not the path. The largest group has about `2^n / sqrt(n)` masks. For costs that fit in 32 bits, use `int` and halve the memory. When the start city is fixed, leave it out of the mask: `2^(n-1)` sets in place of `2^n`, a free factor of two.

### Before you code: the arithmetic

Multiply out the work before writing anything. For `n = 16`: `65,536` masks, times 16 current places, times 16 next places, is about `1.7 * 10^7`. That runs in well under a second. Add a loop over 100 time values to the state and it becomes `1.7 * 10^9`, which does not. The mask size is fixed by `n`; what you can control is what else sits in the state. Ask of every extra coordinate whether it can be computed from the mask. The time already spent is often the sum of the durations of the chosen jobs, so it need not be stored at all.

### Change one thing

Some drops must be visited before others. Predict where the rule goes. Extend to `u` only when all of `u`'s prerequisites are inside `s`; the table is unchanged and even gets faster.

### Variants and extensions

- **Broken profile** DP for tilings on narrow grids.
- **Joining `k` points in a graph.** For `k ≤ 12` or so, a DP over subsets of the points works ([[RARE-10.01]]).
- **Sums over all subsets.** With `n ≤ 20`, a table of `2ⁿ` entries can be summed in `n·2ⁿ` steps ([[ALG-03.05]]).
- **Inclusion and exclusion** to count paths with less memory.

### What to practise next

- Fill the four city table by hand.
- Code the assignment version.
- Continue with meet in the middle.

### Quick recap

- Small `n` means exponential is intended.
- State: visited set and current place.
- `O(2^n n^2)` time, `O(2^n n)` memory.
- Increasing mask order is enough.
