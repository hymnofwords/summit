---
id: DP-04.04
title: "Matching by bitmask"
level: L5
hard: false
prereqs: [DP-04.01]
cues: ["pair up all players", "perfect matching small n", "maximum weight matching in a general graph", "split into pairs", "lowest unset bit", "count ways to match", "n up to 20 pair them up"]
---

> [!story] The doubles draw
> Four players must form two doubles teams. A coach has scored how well each two play together. The best single pair scores 10. Picking it first leaves a pair that scores 0. Picking two pairs that score 9 each gives 18.
>
> Grabbing the best pair is a trap. With 20 players there are 654,729,075 ways to pair them all. A table of subsets tries them all in a few million steps.

A **perfect matching** splits `n` items into `n/2` pairs. In a two-sided problem, people on one side and jobs on the other, the method of [[DP-04.01]] already works. When anyone may pair with anyone, a new idea is needed: **always pair the lowest unpaired item first**.

### The picture: a queue at the club desk

> [!picture] The first in line chooses
> Players stand in a queue by number. The first player without a partner must choose one now. Then the next unpaired player chooses, and so on. Every set of pairs is produced exactly once.
>
> | At the club | In the program |
> |---|---|
> | players already paired | `mask` |
> | first in the queue | lowest zero bit of `mask` |
> | choosing a partner `j` | another zero bit |
> | best total for the paired set | `dp[mask]` |

![Player 0 pairs with 1, 2 or 3, giving totals 10, 18 and 0.](img/pairs.svg)

### The idea in plain words

**Do not choose which pair to form next; choose only the partner of the lowest free player.** That player has to be in some pair eventually, so deciding it now loses nothing. It also removes the repeats: the pairs `(0,1),(2,3)` and `(2,3),(0,1)` are the same matching, and only the first order is generated.

### A tiny example by hand

Scores: players 0 and 1 give 10, players 0 and 2 give 9, players 1 and 3 give 9, all other pairs 0.

> [!pause] Before the table: predict
> Player 0 has three partners to try. Which gives the best total?

{{trace: DP-04/pairing.trace.md}}

Partner 2 wins with `18`. The greedy choice, partner 1, gets only `10`.

### The precise version

**State.** `dp[mask]`: best total score when exactly the players in `mask` are paired, among masks reached by the rule.

**Start.** `dp[0] = 0`.

**Transition.** Let `i` be the lowest bit not in `mask`. For each `j > i` not in `mask`:
`dp[mask + i + j] = max(dp[mask + i + j], dp[mask] + s[i][j])`.

**Answer.** `dp[all]`.

{{code: DP-04/pairing.teach.cpp region=solve}}

Rules to remember:

1. `n` **must be even.** With an odd count one player is left over; add a dummy with score 0 if allowed.
2. `__builtin_ctz(~mask)` gives the lowest zero bit. It is safe because the loop stops before the full mask.
3. **Skip unreached masks:** many masks never occur.
4. **Scores may be negative,** so use a very small sentinel, not zero.

### Why it works

**In one breath.** Every matching has exactly one order in which each step pairs the lowest free player, so the transitions enumerate each matching once.

**Proof.** Take a perfect matching. Find the pair containing player 0 and place it first. Among the remaining players, find the pair containing the lowest one, and place it second, and so on. This order is forced, so each matching corresponds to exactly one path from the empty mask to the full mask. Conversely every path is a matching. Therefore `dp[all]` is a maximum over all matchings, and prefixes can be merged because the rest depends only on the set.

**Check on the tiny example.** The three matchings score `10, 18, 0`. ✓

### What it costs

At most `2^n` masks with `n` partners each: `O(2^n * n)`. Only masks whose unpaired low players form a particular shape are reached, so the true work is much smaller. For `n = 20` it is a few million steps.

| `n` | number of perfect matchings |
|:---:|:---:|
| 6 | 15 |
| 10 | 945 |
| 16 | 2,027,025 |
| 20 | 654,729,075 |

The count is `(n-1) x (n-3) x ... x 1`.

### Example problem E1: the doubles draw

> **Problem.** `n` players, `n` even, with a symmetric score table. Pair them all to maximise the total score.
>
> Limits: `2 ≤ n ≤ 20`, scores from `-10^9` to `10^9`.

**Plan.** The lowest-free-player DP.

**Testing.** The program was compared with a recursion over all matchings for `n <= 10`, including negative scores.

**Contest version,** written top-down, where the mask holds the players still to pair:

{{code: DP-04/pairing.contest.cpp region=snippet}}

**Top-down or bottom-up?** The recursive form visits only reachable states, which here is a large saving, and reads very close to the definition.

### Counting matchings

Replace `max` with a sum and `s[i][j]` with "are `i` and `j` allowed". The same loop then counts perfect matchings in any small graph.

For a two-sided problem, such as `n` pupils and `n` desks, use `dp[mask]` over desks with the pupil given by `popcount(mask)`. That counts the permutations allowed by a table of yes and no, a quantity called the **permanent**.

### Example problem E2: how many seating plans

> **Problem.** Six guests sit around a round table and want to chat in pairs. Each guest can talk only to a neighbour. In how many ways can all six be paired?

The allowed pairs form a cycle `0-1-2-3-4-5-0`. Run the counting version.

Player 0 is lowest and may take 1 or 5.

- **0 with 1.** Now 2 is lowest. It may take 3 only, since 1 is used. Then 4 takes 5. One matching.
- **0 with 5.** Now 1 is lowest. It may take 2. Then 3 takes 4. One matching.

The answer is **2**. The DP does exactly this walk, but it shares the work when two different branches reach the same set of paired guests.

### Recovering the pairs

Store the partner chosen for each mask. Walk back from the full mask, removing two bits each time. With the doubles draw, the full mask was reached by adding the pair 1 and 3 to the mask holding 0 and 2.

### Why not build the matching pair by pair?

A first idea is to loop over the number of pairs formed, and at each step try every pair of free players. The values are right, because a maximum does not care about repeats. The cost is not.

| method | transitions from one mask |
|:---|:---|
| any pair of free players | about `free^2 / 2` |
| lowest free player only | about `free` |

For 20 players the first is roughly ten times slower, and for counting it is wrong unless you divide by the number of orders.

This habit, **removing order by forcing the smallest remaining item**, is one of the most useful in combinatorial search. You will meet it again for groups in [[DP-04.06]] and for tilings in [[DP-04.09]], where the "smallest item" is the first empty square.

### Teams of three

To split `3k` people into teams of three with a score per team, take the lowest free person and choose two partners among the free ones. The table is the same, and each mask tries about `n^2 / 2` choices: fine for `n = 18`.

### Worked example: the nearest pair is a trap

Four players live on a road at positions 0, 3, 4 and 7. They are to form two pairs with the smallest total distance. The greedy idea takes the closest pair first: 3 and 4, distance 1. That leaves 0 and 7, distance 7, total 8. The bitmask DP finds something else:

- Player at 0 with 3: cost 3, then 4 with 7: cost 3. Total 6.
- 0 with 4: cost 4, then 3 with 7: cost 4. Total 8.
- 0 with 7: cost 7, then 3 with 4. Total 8.

So 6. On a line one can prove that pairing neighbours in sorted order is always best. In the plane no such order exists, and the DP is the honest way.

### Worked example: counting the teams

How many ways are there to split six people into teams of three? The lowest person chooses two partners from five: `C(5, 2) = 10`. The other three are a team by themselves. So 10. For nine people: `C(8, 2) = 28` choices, then 10 for the rest: 280.

These numbers tell you how much the "lowest first" rule saves. Without it, every division into three teams would be found in `3! = 6` orders, and every team in `3! = 6` orders as well. The DP would still be right for a minimum, but slower, and **wrong for counting**.

As a check for your program: for pairs the counts are `1, 3, 15, 105, 945` for 2, 4, 6, 8, 10 people. Each is the one before times the next odd number.

### Everyone needs at least one partner

A different question sounds alike. Choose some connections, each with a price, so that everyone has **at least** one. A person may appear in several. Now two people who are already served may help out a third.

Take the lowest person not yet served and try all others as partner, served or not. The new mask is `mask | bit i | bit j`. The only change is that `j` may already be in the mask. The number of steps stays `2^n · n`.

For the four players with positions 0, 3, 4, 7 the best is 6 again. But put the third at 3.5: then `0–3` costs 3, and `3.5–7` costs 3.5. Try a few such cases by hand before you trust either version.

### Which matching method when?

| situation | method |
|:---|:---|
| any pairs, up to about 20 people | this DP |
| pairs only between two groups, up to a few hundred | [[GR-11]] |
| points on a line, neighbouring pairs | sort |
| any pairs, many people | general matching, rare in contests |

### Where the picture breaks

> [!picture] Where the queue stops helping
> The queue assumes everyone must be paired.
>
> | The picture says | What to remember |
> |---|---|
> | the first in line must choose | if players may stay alone, add a move that sets only bit `i` |
> | groups of two | groups of three choose two partners, `O(2^n * n^2)` |
> | only scores of pairs | a score depending on which pairs sit together is no longer a sum |
> | small `n` | polynomial matching algorithms exist for large graphs; they are far longer to code |

### Mistakes and misconceptions

> [!watch] Trying every pair from every mask
> Loops over all `i < j` give the right maximum but cost `n` times more, and when counting they multiply each matching by `(n/2)!`.

> [!watch] Calling ctz(~mask) on a full mask
> For a full mask of 32 bits `~mask` is zero and the result is undefined. Stop before it.

> [!watch] Always taking the best pair
> In the example the best pair, 0 and 1 with 10 points, forces 2 and 3 together for 0. The total is 10. Players 0 and 2 with 1 and 3 give `9 + 9 = 18`. A good pair can spoil two others, so all partners of the lowest free player must be tried.

> [!watch] Marking unreached masks with 0
> If all scores are negative, say -3 for the only pair, the best total is -3. With 0 as the start value, `max(0, -3)` is 0, a total that no matching has. Use a very small number, and skip masks that still hold it.

> [!watch] An odd number of players
> With five players one is always left over. The full mask has an odd number of bits and is never reached, so the program prints the sentinel. If the statement allows one to sit out, add a sixth player with score 0 against everybody.

> [!watch] Pairing a player with themself
> If the partner loop starts at `i` instead of `i + 1`, the pair (i, i) sets a single bit. Suddenly odd groups can be completed, and the score on the diagonal is added. Start at `i + 1` and test that the partner is free.

> [!watch] Using it for workers and jobs
> Twenty workers and twenty jobs are 40 "players", and `2^40` masks fit nowhere. But a worker is never paired with a worker. Take the workers in order and keep a mask of the jobs only: `2^20` states, as in the first section.

### Check yourself

**1. Predict.** How many matchings for 6 players?

<details class="answer">
<summary>Product of odd numbers</summary>

`5 x 3 x 1 = 15`. The lowest player has 5 partners, the lowest of the remaining four has 3.

</details>

**2. True or false.** The order of pairs matters in the answer.

<details class="answer">
<summary>A matching is a set</summary>

False. The total is a sum over pairs. That is why one fixed order of forming them is enough.

</details>

**3. Find the bug.** `for (int j = 0; j < n; ++j)` without testing `j != i`.

<details class="answer">
<summary>Can i pair with itself?</summary>

`j = i` passes the free test and adds only one bit, pairing a player with themself.

</details>

**4. What changes if...** exactly one player may sit out?

<details class="answer">
<summary>A dummy</summary>

Add one more player with score 0 against everyone. Whoever is paired with it sits out.

</details>

**5. Compute by hand.** Which masks does the loop reach from 0 when `n = 4`?

<details class="answer">
<summary>Player 0 first</summary>

`0011`, `0101` and `1001`: the lowest free person gets each possible partner. From each of these, the last pair completes the full mask.

</details>

**6. Explain it back.** Why is forcing the lowest player safe?

<details class="answer">
<summary>It must be paired</summary>

Every perfect matching includes a pair for that player, so none is lost.

</details>

### Change one thing

Allow players to stay single with a score of 0. Predict the new transition. From `mask`, either set only bit `i`, or pair `i` with some `j`. The answer can only rise or stay equal.

### Variants and extensions

- **Minimum total distance** between points paired up is the same DP.
- **Covering a graph with edges** adds the single-player move.
- **Matching in trees** has a simple tree DP and needs no masks.
- **Domino tilings** are matchings on a grid, treated in [[DP-04.09]].

### What to practise next

- Count the matchings of a cycle of 6 by hand, then by code.
- Add reconstruction of the pairs.
- Continue with Hamiltonian paths.

### Quick recap

- Pair the lowest free item.
- Each matching is generated once.
- `O(2^n n)`.
- Sums count; max optimises.
