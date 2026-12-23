---
id: DP-07.04
title: "Interval DP with a segment tree (Intervals)"
level: L5
hard: false
prereqs: [DP-07.03]
cues: ["intervals that score or cost depending on chosen points", "choose positions, each segment rewarded if it contains one", "range add and range minimum inside a DP", "penalty for a stretch with no guard", "dp over last chosen position with many intervals", "lazy segment tree DP", "Intervals AtCoder DP W"]
---
> [!story] Guard posts along a fence
> A fence has n sites. Building a post at site i costs c_i. There are also m watched stretches. Stretch j covers sites l to r and costs a penalty w_j **if no post stands inside it**. You choose any set of sites, including none. You want the smallest total: posts built plus penalties paid.
>
> A first DP says: `dp[i]` is the best total when the latest post is at site i. To compute it, try every earlier post j, then add the penalties of all stretches that lie wholly between j and i. With n = m = 2·10^5 that is far beyond any time limit.

The problem has a name in this shape: an **interval DP**, meaning the data are intervals. It is not the interval DP of [[DP-03.01]], which splits a range. Here the states are positions, and the intervals only change their costs.

### The picture: a bill that arrives when a deadline passes

> [!picture] Late fees on a ledger of plans
> You keep a list of plans. Each plan is labelled with the site of its latest post and its running cost. As you walk along the fence, a stretch "expires" the moment you pass its right end. Every plan whose latest post is left of the stretch missed it, so you add its fee to all those plans at once. Plans with a post inside the stretch pay nothing.
>
> | At the fence | In the program |
> |---|---|
> | a plan | a candidate `value[j]` for latest post j |
> | passing a stretch's right end | handling it at position r + 1 |
> | the plans that missed it | candidates j with j < l |
> | adding one fee to many plans | range add on `[0, l − 1]` |
> | picking the cheapest plan | range minimum |
>
> The picture has limits. They are listed under "Where the picture breaks".

![Candidates for the latest post at start, site 1, site 2 and site 3. When the stretch over sites 2 and 3 closes, the first two rise by 4.](img/04.svg)

### The idea in plain words

Walk the sites from left to right. Hold, for every earlier position j, the total cost of the best plan whose latest post is at j, **with all penalties that are already final added in**. A penalty becomes final when you walk past its right end. At that moment you know which plans missed the stretch: those whose latest post lies left of it. Add the fee to them, then build the next post on the cheapest plan.

Each interval is charged once and only to a range of candidates. That is why a tree with range add is enough.

### A tiny example by hand

Sites 1 to 5 cost 4, 6, 3, 7, 5. The stretches are [1, 2] with fee 5, [2, 3] with fee 4 and [4, 5] with fee 9. Add a free start (site 0) and a free end (site 6). The third column lists the values for latest posts 0 to i − 1.

> [!pause] Predict
> When the scan reaches site 3, the stretch [1, 2] has closed. Which candidates pay its fee?
>
> <details class="answer">
> <summary>Which latest posts miss sites 1 and 2?</summary>
>
> Only the plan with no post yet, at position 0. A plan with a post at site 1 or 2 is covered.
>
> </details>

{{trace: DP-07/04.trace.md}}

Site 3 adds 5 to candidate 0, so the values read 5, 4, 6. The cheapest is 4, plus the post cost 3, gives 7. At the free end, the cheapest is 11, so the answer is 11.

### The precise version

Let `dp[i]` be the smallest total when the latest post is at site i, counting all penalties of stretches that end before i. Site 0 is a free post before the fence. Site n + 1 is a free post after it. Then:

$$dp[i] = c_i + \min_{0 \le j < i} \big(dp[j] + P(j, i)\big)$$

Here P(j, i) is the total fee of stretches with j < l and r < i: they lie wholly between the two posts. The answer is `dp[n+1]`.

Keep `value[j] = dp[j] + P(j, i)` for the current i. Moving from i − 1 to i, the only new stretches in P are those with r = i − 1. Each adds w to every j < l.

```pseudo
value[0] ← 0, all others ← unused
for i from 1 to n + 1:
    for each stretch (l, w) ending at i − 1:
        add w to value[0 .. l−1]
    dp ← c[i] + min(value[0 .. i−1])
    value[i] ← dp
```

### Why it works

**The reason in one breath:** every time a stretch becomes final, its fee is added to exactly the candidates that missed it, so `value[j]` always equals `dp[j]` plus its final fees.

**Start.** Before site 1 only the free start exists, with value 0.

**Keeping it true.** Suppose the values are right for i − 1. The stretches that end at i − 1 were not yet in P. Such a stretch is missed by a plan with latest post j exactly when j < l. A post between j and i does not exist in this plan, and posts earlier than j are all left of j. So posts inside [l, r] can only be at j or after it, and j < l means none. So adding w to `[0, l − 1]` is correct.

**Why the minimum is right.** Choosing j as the previous post means no post between j and i. The stretches inside that gap are exactly those in P. So `value[j]` is the whole cost before building at i.

**End.** Every stretch has r ≤ n, so all are charged by i = n + 1. The free end post makes the last gap count.

### What it costs

The array version above does O(l) work per stretch and O(i) work per minimum, so O(n·(n + m)). For n = m = 2·10^5 that is about 4·10^10, too slow. A lazy segment tree, as in [[DS-09.01]], does each add and each minimum in O(log n). The total becomes O((n + m) log n), about 10^7 steps.

Fees sum to 2·10^5 · 10^9 = 2·10^14, so `long long` is required.

### The code

Start with the direct version. It is the clearest reading of the recurrence.

{{code: DP-07/04.cpp region=main}}

Now the fast version. The tree keeps a minimum per node and a "note" (`extra`) that applies to the whole subtree, the sticky note of [[DS-09.01]]. The note is never pushed down. Instead, every node's minimum already includes its own note.

{{code: DP-07/04c.cpp region=tree}}

{{code: DP-07/04c.cpp region=main}}

Setting a leaf must remove the notes collected above it, because they will be added back on the way up. Unset positions hold a huge number, so they never win the minimum. Both versions matched a search over every subset of posts on 1,000 random inputs.

### Example problem E1: every stretch must have a post

**Statement.** Each stretch **must** contain at least one post. Pay only for posts.

**Reduction.** Give every stretch an enormous fee, such as 10^12, larger than the cost of building every post. A cheapest plan then never pays one. The same program answers the question. If the answer is still at least 10^12, something could not be covered, which cannot happen here since a post can go anywhere.

**Worked instance.** Six sites cost 4, 6, 3, 7, 5, 2. Stretches are [1, 3], [2, 4] and [5, 6]. The program prints 5: one post at site 3, costing 3, covers the first two, and one at site 6, costing 2, covers the last.

**The lesson.** A hard rule can often be written as a huge penalty. Check that the huge number cannot overflow when added many times. Here the fee can be added at most once per stretch per candidate.

### Where the classic puzzle sits

Task W of the AtCoder DP contest, called Intervals, uses the same mechanics with a different sign. It asks you to choose positions so that intervals **containing** one add their scores. Decide which plans should receive each score, and when. It is left for you to solve.

### Where the picture breaks

- **A fee is not paid when it arrives.** The plan's number rises, but the plan is only chosen at the end. It might never be chosen.
- **Real bills arrive by date.** Here they arrive by right end. A stretch with a left end far back still belongs to its right end.
- **Posts to the right cannot help.** Once you pass r, nothing can cover the stretch any more. That is why it is safe to decide then.
- **This needs independent fees.** A fee that depends on two posts at once does not split into a range add.

### Mistakes and misconceptions

> [!watch] Adding one candidate too many
> Adding to `[0, l]` charges a plan whose post is at l, which covers the stretch. Two sites costing 1, 9 with a stretch [1, 1] of fee 5 should give 1. This prints 5.

> [!watch] Adding one too few
> With `[0, l − 2]`, the candidate l − 1 escapes. One site costing 9, stretch [1, 1] fee 5: it prints 0 instead of 5.

> [!watch] Charging at r instead of after r
> A post at r itself is inside the stretch. Charging when the scan reaches r is too early. One site costing 1, stretch [1, 1] fee 5: it prints 6 instead of 1.

> [!watch] Forgetting the free end
> Stopping at site n misses stretches that end at n. One site costing 9, fee 5: it prints 9 instead of 5.

> [!watch] Letting the current site join the minimum
> The new post is not a predecessor of itself. One site costing 18 and fee 3 gives 3; including site i gives 0.

> [!watch] Only the latest post
> Using `value[i − 1]` forces a post at every step. Sites 9, 1 with no stretches print 10 instead of 0.

> [!watch] Candidates in an `int`
> Three stretches with a fee of 10^9 can all fall on the same candidate. It then prints −1294967296, and as the smallest value it is even chosen for later posts. The tree, the waiting additions and the result need `long long`.

### Check yourself

**1. Which candidates pay?**
A stretch [4, 7] closes. Candidates are 0 to 7.

<details class="answer">
<summary>Who has no post in 4..7?</summary>

Candidates 0 to 3. Candidates 4 to 7 have their latest post inside.

</details>

**2. Why can we forget an interval after charging it?**

<details class="answer">
<summary>Can anything still change?</summary>

No later post can lie inside it, and earlier ones are already fixed in each candidate.

</details>

**3. Predict.**
All fees are 0. What is the answer?

<details class="answer">
<summary>Is there any reason to build?</summary>

0. Building nothing costs nothing, and no stretch charges a fee.

</details>

**4. Change the goal.**
Stretches now give a **bonus** if covered. How would you adapt?

<details class="answer">
<summary>Add the bonus to the complement</summary>

When a stretch closes, add −w to the candidates whose latest post lies in [l, r], not the others. The range changes to [l, r] and you want the minimum of costs minus bonuses.

</details>

**5. Explain it back.**
Why is a segment tree needed at all?

<details class="answer">
<summary>Name the two operations</summary>

Add to many candidates and take the best of many candidates, both repeatedly. A lazy tree does each in O(log n).

</details>

**6. Cost.**
Stretches of length 1 at every site: how many adds are there?

<details class="answer">
<summary>Count stretches, not their lengths</summary>

n adds, each O(log n) in the tree. In the array version the adds cost up to i each.

</details>

### Change one thing

Require that any two posts are at least 3 sites apart. Only the minimum changes: take it over `[0, i − 3]`, with site 0 still allowed. The fees still arrive by right end and the range add is unchanged. Now make the gap **at most** 3 instead. The range becomes `[i − 3, i − 1]`, so you need a range minimum on a moving window, which the same tree gives for free.

The next section handles states that are negative numbers: [[DP-07.05]].
