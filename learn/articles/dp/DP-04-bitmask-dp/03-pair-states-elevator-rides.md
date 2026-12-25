---
id: DP-04.03
title: "Pair states (Elevator Rides)"
level: L5
hard: false
prereqs: [DP-04.01]
cues: ["minimum number of rides", "bin packing small n", "pack people into groups with a weight limit", "dp value is a pair", "fewest boxes", "lexicographically compare (count, load)", "n up to 20 items"]
---

> [!story] The lift at the old hostel
> Four people with their luggage weigh 4, 8, 6 and 1 units. The lift carries at most 10. How few rides are needed? Two: `4 + 6` and `8 + 1`. With 20 people, trying all groupings is hopeless.
>
> The obvious state, "fewest rides for this set of people", is not enough. Two ways can use the same number of rides and leave very different amounts of room. So the table stores **two** numbers.

This is the lift problem found in the CSES problem set, under the name of elevator rides. It teaches an idea that reaches far beyond lifts: a DP value may be a pair, compared one part at a time.

### The picture: a half-loaded lift

> [!picture] Rides already sent, and the one waiting
> At any moment there are some finished rides and one lift still waiting with its doors open. What matters for the future is how many rides you have used and how much is already inside the open lift.
>
> | At the lift | In the program |
> |---|---|
> | people who have boarded | `mask` |
> | rides used, including the open one | first part of `best[mask]` |
> | load in the open lift | second part |
> | next person steps in | add weight if it fits |
> | it does not fit | close the doors, start a new ride |

![Two lift rides: 4 with 6, and 8 with 1, each within the limit of 10.](img/rides.svg)

### The idea in plain words

**For each set of people, keep the best pair (rides, load).** "Best" means fewer rides; on a tie, a lighter open ride. Add people one at a time as the last to board. A person who fits joins the open ride; one who does not starts a new ride.

Why is the lighter load better? It leaves more room for whoever comes next, and can never hurt.

### A tiny example by hand

> [!pause] Before the table: predict
> For the set `{4, 6}`, what pair is stored? For `{4, 8}`?

{{trace: DP-04/rides.trace.md}}

`{4, 6}` fits in one ride: `(1, 10)`. `{4, 8}` needs two, and the table keeps the order that leaves the lighter open ride, `(2, 4)`, not `(2, 8)`. The last row shows the answer: two rides.

### The precise version

**State.** `best[mask]` = the smallest pair `(rides, load)` over all boarding orders of the people in `mask`, where boarding follows the rule "fit if possible, else open a new ride".

**Start.** `best[0] = (1, 0)`: one empty ride waiting.

**Transition.** For each `p` in `mask`, take `(r, l) = best[mask - p]`. If `l + w[p] <= x`, the candidate is `(r, l + w[p])`. Otherwise it is `(r + 1, w[p])`.

**Answer.** The rides in `best[all]`.

{{code: DP-04/rides.teach.cpp region=solve}}

Rules to remember:

1. **Compare pairs in order:** rides first, then load. C++ pairs do this already.
2. **The start is** `(1, 0)`**,** not `(0, 0)`, so that the first person joins the first ride.
3. **Every weight must be at most** `x`**,** otherwise no ride can carry that person.
4. **With zero people the answer is zero.**

### Why it works

**In one breath.** Every grouping can be listed as a boarding order, and among states with the same people the smaller pair can finish no worse than the larger one.

**Orders cover groupings.** Take an optimal set of rides. List the people ride by ride. Boarding in that order with "fit if possible" uses no more rides than the grouping, because each ride's people fit together.

**Smaller pairs dominate.** Let two states have the same set, with pairs `(r1, l1) <= (r2, l2)`. If `r1 < r2`, the first can close its open ride and start an empty one, giving `(r1 + 1, 0) <= (r2, l2)`. If `r1 = r2` and `l1 <= l2`, anyone who fits after `l2` fits after `l1`. In both cases, adding the same next person keeps the order. So keeping only the smallest pair loses nothing.

**Check on the tiny example.** `{4, 8, 6, 1}` cannot fit in one ride, since the total is `19 > 10`. So 2 is optimal. ✓

### What it costs

`O(2^n * n)` time and `O(2^n)` pairs of memory. For `n = 20`, about 21 million steps. A plain search over all `n!` orders would need `2.4 x 10^18`.

### Example problem E1: the hostel lift

> **Problem.** `n` people with weights `w_i` must all go up. The lift carries at most `x`. Find the fewest rides.
>
> Limits: `1 ≤ n ≤ 20`, `1 ≤ w_i ≤ x`, `x` up to `10^12`.
>
> Example: `x = 10`, weights `4 8 6 1` gives `2`.

**Plan.** The pair DP.

**Testing.** The program was compared with a brute force that packs every permutation greedily and keeps the best, for `n <= 7`.

**Contest version.**

{{code: DP-04/rides.contest.cpp region=snippet}}

**Reading it.** The structured binding copies the previous pair, edits it, and keeps the smaller.

### Why greedy packing fails

Sorting heaviest first and filling rides is tempting. It can waste a ride. With `x = 10` and weights `5, 4, 3, 3, 3, 2`, the heaviest-first rule builds `(5, 4)`, `(3, 3, 3)`, `(2)`, three rides. The grouping `(5, 3, 2)`, `(4, 3, 3)` needs two. Packing is an NP-hard problem in general, so no simple rule is known.

### The same pattern elsewhere

| problem | first part | second part |
|:---|:---|:---|
| lift rides | rides | open load |
| fewest work sessions, tasks of given length | sessions | time used in current session |
| smallest number of pages, words of given length | pages | space used on the last page |
| fill machines of equal capacity | machines | used capacity |

In each, the items go into identical containers one at a time, and only the latest container is still open.

### Recovering the rides

Keep the person added last for each mask, and walk back. A change in the ride count marks a boundary between rides.

For the example the full set stores `(2, 9)`. The table says the last person had weight 8, coming from `{4, 6, 1}` with `(2, 1)`. Before that, the person of weight 1 opened a new ride, coming from `{4, 6}` with `(1, 10)`. So the rides are `4, 6` and then `1, 8`.

| walk step | set | value | who boarded last |
|:---:|:---|:---:|:---:|
| 1 | 4, 8, 6, 1 | (2, 9) | 8 |
| 2 | 4, 6, 1 | (2, 1) | 1 |
| 3 | 4, 6 | (1, 10) | 4 |

Other boarding orders reach the same pair. The program keeps the first one it finds, and any of them is a correct plan.

### Example problem E2: work sessions

> **Problem.** There are `n ≤ 14` tasks with lengths `t_i`, and a work session lasts at most `T`. A task cannot be split. Find the fewest sessions.

This is the lift in other clothes: tasks are people, lengths are weights, sessions are rides. The same code answers it. Recognising a disguise like this saves the whole design step.

A second disguise: cut boards of given lengths from planks of length `T` using as few planks as possible.

### A different route: submasks

The problem can also be solved by marking every set that fits in one ride and then partitioning the people, as in [[DP-04.06]].

| method | time for `n = 20` | when to use |
|:---|:---:|:---|
| pair value | about 21 million | one rule: total weight |
| submask partition | about 3.5 billion | rides with arbitrary validity or price |

The pair method is far faster, but it relies on a special fact: a ride is filled one person at a time, and validity depends only on a running total. If a ride were valid only when "no two members quarrel", a running total would not capture it, and the submask method would be the safe choice.

Before choosing, ask: **can I test a ride by adding members one by one and keeping one number?** If yes, use a pair. If no, carve off submasks.

### Worked example: how strong must the lift be?

The same four people, `4, 8, 6, 1`, but now the number of rides is fixed at 2, and you choose the lift. What is the smallest capacity?

A stronger lift never needs more rides. So search for the capacity by halving and run the pair DP as the test.

- The smallest sensible value is the heaviest person, 8. The largest is the sum, 19.
- Capacity 13: 2 rides, enough. Go lower.
- Capacity 10: `4 + 6` and `8 + 1`. Enough. Go lower.
- Capacity 9: 3 rides. Not enough.

The answer is 10. ✓ A quick bound confirms it: two rides must carry 19 in total, so one of them carries at least 9.5.

With `n = 20` one test takes about 20 million steps. For weights up to `10^12` there are 40 tests, so close to a second. You can save tests: the answer is always the sum of some group, and the lower bound `sum / k` is often nearly reached.

### One number in place of a pair

Comparing pairs is easy to read. But if you want speed, pack both into one 64-bit number: `rides · (x + 1) + load`. A smaller number then means exactly "fewer rides, or equally many and a lighter load". This holds because the load never reaches `x + 1`.

For `x = 10`, the pair `(2, 9)` becomes `2 · 11 + 9 = 31`, and `(3, 0)` becomes 33. ✓ With `x` up to `10^12` and at most 20 rides there is plenty of room.

The packed form shows what a pair DP really is: an ordinary minimum over one number whose first digit matters more than all the rest. You may use the trick whenever the second part has a fixed upper limit.

### When does a pair suffice?

Ask yourself: if two histories lead to the same mask, is one of them better **in every future**? With `(2, 9)` against `(3, 0)`: with one more ride, the first can always open a new one and be at `(3, 0)` too. So fewer rides are never worse. If you cannot make such an argument, a pair is not enough and the state needs more.

### Where the picture breaks

> [!picture] Where one open lift is not enough
> The picture keeps a single open container.
>
> | The picture says | What to remember |
> |---|---|
> | rides are identical | lifts of different capacities need the ride number in the state |
> | only weight limits a ride | a limit on the number of people needs a third part |
> | minimise rides | minimising total cost per ride needs a submask loop, [[DP-04.06]] |
> | closed rides never reopen | that is fine because order of boarding is free |

### Mistakes and misconceptions

> [!watch] Storing only the ride count
> Two states with 2 rides and loads 4 and 8 look equal. Keeping the second loses the answer on larger inputs.

> [!watch] Starting at (0, 0)
> "No rides, no load" sounds right for the empty set. But then a person of weight 4 fits into the present ride, and the pair becomes `(0, 4)`: one person and no ride. All answers are one too small. Start with `(1, 0)`, or with `(0, limit)`, so that the first person opens a ride.

> [!watch] Comparing the load before the rides
> With limit 10, the pair (2, 1) has a very light open ride, and (1, 9) a heavy one. If the load decides, you keep (2, 1) and have wasted a ride. One ride less is always worth more, because a fresh ride starts empty anyway. Compare rides first.

> [!watch] Loads in `int`
> The limit may be 10^9, so load plus weight reaches 2·10^9. That is just at the edge of `int`, and larger limits pass it. The sum turns negative, "fits" is true, and everybody boards one ride. Use `long long`.

> [!watch] Filling greedily, heaviest first
> For 5, 4, 3, 3, 3, 2 and limit 10 the greedy packs 5 + 4, then 3 + 3 + 3, then 2: three rides. Two are enough: 5 + 3 + 2 and 4 + 3 + 3. The greedy filled the first ride with 9 and lost the exact fit.

> [!watch] Dividing the total by the limit
> Three people of weight 6 and limit 10: the total is 18, so two rides seem enough. But no two of them fit together, and three are needed. The division gives only a lower bound, because people cannot be cut.

> [!watch] Boarding people in the order of the input
> For 4, 8, 6 and limit 10, that order gives three rides: 8 does not fit after 4, and 6 does not fit after 8. With 4 and 6 together two are enough. So each set must try **every** member as the last to board, not only the one with the highest number.

### Check yourself

**1. Predict.** Rides for weights `5, 5, 5` and limit 10?

<details class="answer">
<summary>Pair them</summary>

Two: 5 + 5 fill the first exactly, and one person remains.

</details>

**2. True or false.** A smaller load is never worse when the ride count is equal.

<details class="answer">
<summary>More room</summary>

True: any later person who fits in the fuller lift also fits in the emptier one.

</details>

**3. Find the bug.** `if (load + w[p] < x)`.

<details class="answer">
<summary>Exactly full</summary>

Use `<=`. A ride may be exactly full; with `<`, two people of weight 5 would need two rides at limit 10.

</details>

**4. What changes if...** each ride also holds at most three people?

<details class="answer">
<summary>Extend the value</summary>

Store `(rides, load, count)` with care: states with the same rides are no longer totally ordered, so keep the load for each count.

</details>

**5. Compute by hand.** `best` for the set `{8, 1}`.

<details class="answer">
<summary>Two orders</summary>

Both give one ride with load 9: `(1, 9)`.

</details>

**6. Explain it back.** Why does the DP not need to remember finished rides?

<details class="answer">
<summary>Can they change?</summary>

A closed ride never accepts anyone else, so its content has no effect on the future.

</details>

### Change one thing

Ask for the fewest rides and, among those, the smallest heaviest ride. Predict why the pair is not enough. The heaviest closed ride affects the answer but not the future packing, so it joins the state, and pairs of states may no longer be comparable.

### Variants and extensions

- **Binary search on capacity** with this DP inside finds the smallest capacity for `k` rides.
- **Bin packing** with `n = 20` is exactly this problem.
- **Each ride has its own price.** Then you must choose the whole group at once. Go through all submasks of the people left ([[DP-04.06]]).
- **Meet in the middle** helps when `n` is near 30 and only two rides matter.

### What to practise next

- Run the DP by hand on weights `3, 3, 4` with limit 6.
- Reconstruct the rides from the table.
- Continue with pairing by bitmask.

### Quick recap

- Value is `(rides, open load)`, smaller is better.
- Start `(1, 0)`.
- Fit or open.
- `O(2^n n)`.
