---
id: DP-04.08
title: "Set cover"
level: L5
hard: false
prereqs: [DP-04.01]
cues: ["set cover", "cover all skills with fewest people", "minimum cost to cover all requirements", "each item covers some features", "requirements up to 20 and many candidates", "knapsack over masks", "buy bundles to get everything"]
---

> [!story] Staffing the night shift
> A night shift needs three skills: first aid, electrics and cooking. Four people can be hired, each with some skills and a price. A covers skills 1 and 2 for 5. B covers 2 and 3 for 4. C covers 3 for 6. D covers all three for 9. What is the cheapest team that covers everything?
>
> Two answers cost 9: A with B, or D alone. With 16 skills and 1,000 candidates, a table of skill sets still answers at once.

This is **set cover**: pick some of the given sets so that their union is everything, at least cost. It is NP-hard in general. When the number of **elements** to cover is small, the covered set is a mask and the problem becomes a knapsack.

### The picture: a wall of hooks

> [!picture] Hang tools until no hook is empty
> Each skill is a hook on a wall. Hiring a person fills some hooks. You only care which hooks are full, not who filled them.
>
> | On the wall | In the program |
> |---|---|
> | the hooks | bits of `mask` |
> | filled hooks | skills already covered |
> | hiring person `p` | `mask OR has[p]` |
> | cheapest way to fill this pattern | `dp[mask]` |

![Four candidates with their skills and prices; A with B and D alone both cost 9.](img/cover.svg)

### The idea in plain words

**It is a knapsack where "weight" is a set.** Start with nothing covered at cost 0. Offer each person in turn. From every pattern, hiring them gives the union of the pattern and their skills, at the old cost plus their price. Keep the cheapest way to each pattern.

### A tiny example by hand

> [!pause] Before the table: predict
> After offering A and B, what is the cheapest way to cover all three skills?

{{trace: DP-04/cover.trace.md}}

After B, the full pattern `111` costs `9`. C does not improve it, and D only ties it.

Read the patterns from right to left: the right digit is skill 1, the left digit is skill 3. A dash means that nobody can supply this set yet.

Now follow row B. B has skills 2 and 3, the pattern `110`. From "nothing" you reach `110` for 4. From A's pattern `011`, which costs 5, you reach `111` for `5 + 4 = 9`. The old entries stay, because you may also leave B out. Row D offers `111` for 9 directly. That is not better, so nothing changes.

### The precise version

**State.** `dp[mask]`: the cheapest team, among the people offered so far, whose union of skills is exactly `mask`.

**Start.** `dp[0] = 0`, all else infinite.

**Offer a person** with skill mask `h` and price `c`: for every `mask`, `dp[mask OR h] = min(dp[mask OR h], dp[mask] + c)`.

**Answer.** `dp[all]`, or `-1` if infinite.

{{code: DP-04/cover.teach.cpp region=solve}}

Rules to remember:

1. **Union, not addition:** overlapping skills are fine.
2. **A person who adds nothing** leaves the mask unchanged and costs money, so never helps.
3. **Unreachable stays infinite;** check before adding.
4. **Prices must be non-negative** for the simple form to make sense.

### Why it works

**In one breath.** The future only needs to know which skills are still missing, and union is monotone, so the cheapest way to each pattern is all that matters.

**Proof.** After offering the first `k` people, `dp[mask]` is the least cost of a subset of them with union `mask`. Offering person `k+1`, a subset of the first `k+1` either omits them, leaving the old value, or includes them, being a subset of the first `k` with some union `m`, extended to `m OR h`. Both are covered by the update. Induction completes the argument.

**The teaching loop and the contest loop.** The teaching version runs masks in increasing order and tries every person. A person may then be chosen twice, but that never lowers a cost, since taking them again adds no skill and costs money. The contest version runs people outside and masks downwards, choosing each person at most once. Both give the same minimum.

**Check on the tiny example.** The covering teams are `AB = 9`, `AC = 11`, `D = 9`, and dearer ones. ✓

### What it costs

`O(2^m * n)` for `m` skills and `n` people. With `m = 16` and `n = 1000` that is 65 million simple steps. The memory is `2^m` numbers, independent of `n`.

Trying all `2^n` teams would be hopeless for `n = 1000`. The choice of which number is small decides the method:

| small number | method |
|:---|:---|
| elements `m` | this DP |
| candidate sets `n` | try all `2^n` teams |
| neither | greedy approximation or search |

### Example problem E1: the night shift

> **Problem.** There are `m` skills and `n` candidates. Candidate `i` costs `c_i` and has a list of skills. Find the cheapest team covering all skills, or `-1`.
>
> Limits: `1 ≤ m ≤ 16`, `0 ≤ n ≤ 1000`, `1 ≤ c_i ≤ 10^9`.

**Plan.** The set-union knapsack.

**Testing.** The program was compared with a brute force over all teams for up to 9 candidates.

**Contest version.**

{{code: DP-04/cover.contest.cpp region=snippet}}

**Why downwards?** The target `s | has[p]` is never smaller than `s`. Going down means a freshly updated target is not used again for the same person.

### Greedy is only approximate

Repeatedly hiring the person with the lowest price per new skill is fast. It can be beaten: with skills `1..4`, sets `{1,2}` and `{3,4}` at price 10 each, and `{1,2,3}` at price 14, greedy takes the big set first at `4.7` per skill, then pays 10 for `{3,4}`: total 24, while the two small sets cost 20. In theory the greedy answer is within a factor of about `ln m` of the best.

### Recovering the team

The table stores prices. To name the people, keep for every mask the person who last improved it and the mask it came from.

```text
when dp[s] + cost[p] improves dp[s OR has[p]]:
    who[s OR has[p]]  = p
    from[s OR has[p]] = s
```

On the night shift, the full pattern was improved by B from pattern `011`, which was improved by A from nothing. The team is A and B. D arrives later with the same price 9, which is not strictly better, so the record stays.

With the people-outside loop, record the choice per person as well, or a later overwrite can create a chain that uses one person twice. The simplest safe form is a table with one row per person, `O(n 2^m)` bits of memory.

### Example problem E2: bundles in a shop

> **Problem.** A player needs 12 different items. The shop sells single items and bundles. Find the cheapest way to own at least one of each.

Items are elements, offers are candidate sets. A single item is a set of size one. Because owning extra copies is harmless, the union is all that matters, and an offer may even be bought twice without changing the answer. So the simple loop over masks, trying every offer, is correct as it stands.

### A useful pruning

Every team must cover the lowest missing skill somehow. So from a mask it is enough to try the people who have that skill. The optimum is unchanged, because an optimal team can be listed in an order that follows the lowest missing skill.

```text
low = lowest skill not in mask
for each person p who has low:
    try mask OR has[p]
```

If each skill is held by a tenth of the candidates, the work drops by a factor of ten. This is the same idea as forcing the lowest free player in [[DP-04.04]].

### How hard is it?

Set cover is one of the classic NP-hard problems. No method polynomial in both `n` and `m` is expected. The DP is polynomial in `n` and exponential in `m`, which is exactly the right trade when the requirements are few and the candidates many.

### Worked example: make the task smaller first

Skills 1 to 5. The offers are A `{1, 2}` for 3, B `{1}` for 4, C `{3, 4}` for 5, D `{4}` for 2 and E `{3, 5}` for 4.

Before any table is filled, three simple rules help:

1. **Dominated offers go.** B can do less than A and costs more. Remove B.
2. **Forced offers are taken.** Only E has skill 5. So E is hired. Skills 3 and 5 are done, cost 4.
3. **Look again.** What remains is 1, 2, 4. Only A has skill 1, so A is forced: cost 3. Then only 4 is missing. C costs 5 and D costs 2, and both now give the same. D dominates C.

Total `4 + 3 + 2 = 9` with A, D and E. The DP finds the same. ✓

These rules can be applied again and again, because each one makes new cases for the others. In contests with small limits the DP does not need them. In a search for larger limits they decide everything.

### Worked example: each skill twice

For safety every skill shall be present **twice**. A bit is no longer enough: each skill has the states 0, 1, and 2 or more. So write the state in base 3. With 8 skills that is `3^8 = 6,561` states.

An offer raises the digits of its skills by one, up to 2 at most. Each offer may be hired once, so go through the offers outside, and through the states from high to low, as in a knapsack.

With digits, the convenient bit operations are gone. Two aids: compute the digits of each state once and store them, or use two bits per skill and treat the pattern `11` as forbidden. For `m` skills with a demand of `r` each there are `(r + 1)^m` states.

### Few offers, many skills

If there are 60 skills but only 20 offers, turn the table round. Go through all `2^20` sets of **offers** and store for each the OR of its skills. `cover[S] = cover[S without its lowest] | skills[lowest]` takes one step per set. The mask with 60 bits is only a value here, not an index.

So first look which of the two numbers is small. That one becomes the index. If both are about 40, neither method works, and one splits the offers into two halves ([[SRC-09.01]]).

### How far off is greedy?

The rule "always the lowest price per new skill" is not optimal, but it has a guarantee. With `m` skills it costs at most `1 + 1/2 + 1/3 + … + 1/m` times the best price. For 16 skills that is a factor of about 3.4, and for a million about 14. As a **starting value** for a search with cutting it is excellent.

### Where the picture breaks

> [!picture] Where hooks stop being enough
> A hook is either full or empty.
>
> | The picture says | What to remember |
> |---|---|
> | one of each skill is enough | if two first-aiders are needed, use base-3 states |
> | people are independent | "A refuses to work with B" adds constraints on the set chosen |
> | price adds up | team discounts break the sum |
> | few skills | with 30 skills the table has a billion entries |

### Mistakes and misconceptions

> [!watch] Adding masks
> A knows skills 1 and 2, mask `011`, and B skills 2 and 3, mask `110`. `3 + 6 = 9 = 1001` claims a skill 4 and forgets skill 3. The OR gives `111`. Skills are not counted, only present or absent.

> [!watch] Looping people outside with masks upward
> One person has one skill, and you count the teams that cover it. Upwards, mask 0 gives 1 to mask 1, and then mask 1 adds itself once more: 2 teams instead of 1. For the cheapest team this does no harm, since nobody pays twice for nothing. For counting, let the masks run downwards.

> [!watch] Hiring someone from an unreached pattern
> If `dp[s]` is `LLONG_MAX`, adding a price wraps to a negative number, and this "team" beats all real ones. Skip patterns that nobody can supply yet, or use a sentinel that leaves room, such as 10^18.

> [!watch] Demanding exactly the required skills
> The project needs skills 1 and 2, and one person knows 1, 2 and 3 for a low price. A test `mask == need` rejects them. Ask `(mask & need) == need`. Simpler still, delete all skills that are not needed while reading.

> [!watch] Using bit `s` for skill `s`
> For the skills 1, 2, 3 this sets the bits 1 to 3. Bit 0 is never set, so the goal `111` is never reached, and the answer is "impossible". Use `1 << (s - 1)`.

> [!watch] Hiring by the best price per skill
> B knows skills 1 and 2 for 3 euros, 1.5 per skill. A knows all three for 5 euros, about 1.67 per skill. The greedy takes B first and still needs A for skill 3: 8 euros. A alone costs 5.

> [!watch] Printing the sentinel
> If nobody knows skill 3, the full pattern stays unreached, and the program prints 1000000000000000000. Statements usually want -1 or a word. Test for the sentinel before you print, and put this case among your own tests.

### Check yourself

**1. Predict.** The cheapest team if D is removed.

<details class="answer">
<summary>Pairs</summary>

`A + B = 9`. D also cost 9 and covered everything alone, so losing D changes nothing.

</details>

**2. True or false.** An optimal team never has a member whose skills are all covered by the others.

<details class="answer">
<summary>Remove them</summary>

True if all prices are positive: you could dismiss that member, still cover everything, and pay less.

</details>

**3. Find the bug.** `dp[s | h] = min(dp[s | h], dp[s])`.

<details class="answer">
<summary>Missing price</summary>

The price is missing: `dp[s] + c`. As written, everybody works for free and all answers are 0.

</details>

**4. What changes if...** you want the fewest people?

<details class="answer">
<summary>All prices one</summary>

Set every price to `1`. The cheapest team is then the smallest one.

</details>

**5. Compute by hand.** `dp[110]` after offering A and B.

<details class="answer">
<summary>Skills 2 and 3</summary>

`4`. B alone covers skills 2 and 3, which are the bits `110`.

</details>

**6. Explain it back.** Why does the table size not depend on `n`?

<details class="answer">
<summary>What is the state?</summary>

Only the set of covered skills is stored, and there are `2^m` such sets. More people mean more rounds, not more states.

</details>

### Change one thing

Require that exactly two people be hired. Predict the change. Add a count to the state, `dp[k][mask]`, or try all pairs directly, which is `n^2 / 2` unions.

### Variants and extensions

- **Exact cover** forbids overlaps: only add `h` when `mask AND h = 0`.
- **Each element several times.** Replace the bit "covered" by a counter `0…c`. The state becomes a number in base `c + 1`.
- **Dominating set** in a small graph is set cover of the vertices.
- **Fix the lowest uncovered element** to prune: only try sets containing it.

### What to practise next

- Recover the chosen team.
- Implement the pruning above and compare speeds.
- Continue with row-profile DP.

### Quick recap

- Knapsack where weights are sets.
- `dp[mask OR h]`, `O(2^m n)`.
- Elements small, candidates many.
- Greedy is fast and only approximate.
