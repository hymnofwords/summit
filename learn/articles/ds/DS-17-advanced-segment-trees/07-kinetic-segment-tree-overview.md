---
id: DS-17.07
title: "Kinetic segment tree (overview)"
level: L7
hard: true
prereqs: [DS-17.06]
cues: ["kinetic segment tree", "kinetic tournament", "maximum of a x + b while x only increases", "heaten operation", "lines that change over time"]
---

> [!booknote] No book source
> The kinetic segment tree (also called a kinetic tournament) is not covered by the books in this library. This is an overview. The running-time bound below is quoted from a single public write-up and is marked as such.

> [!story] The savings race
> Each of 200,000 accounts grows by its own fixed amount per day. Day after day, the bank asks "which account in this desk range is richest today?" Accounts are sometimes reset with a new rate and balance. Days only move forward.

Each account is a line `a·t + b`. Recomputing every line per question costs `O(n)`, so 4·10^10 steps. A Li Chao tree ([[DS-17.04]]) answers "best line at `t`" but not "best in **this range of accounts**" after changes. A segment tree of hulls can, and needs far more code.

Here is the gift in this problem: time moves only forward, and the leader of a pair changes at most once.

### The picture: a knockout with expiry dates

> [!picture] Champions with a sell-by time
> Players are paired off, winners paired again, up to one champion. Each match notes when its result will first reverse. If that moment has not arrived anywhere below a match, nobody needs to replay it.
>
> | In the knockout | In the tree |
> |---|---|
> | a player | a leaf line |
> | a match | an inner node |
> | the winner now | `top` |
> | the date of the next reversal | `melt` |
> | replaying only due matches | `heat` |
> | today | `now` |

**Where the picture breaks.** In sport, form is random. Here each player improves at a steady rate, so each pair swaps at most once.

![Four lines with the winner and the next change at each node.](img/07.svg)

### The idea in plain words

Each node stores the line that is highest **at the current time** among its leaves. It also stores the first later time at which some comparison inside its subtree flips. When time advances, walk down only into subtrees whose flip time has passed, and rebuild them on the way up.

> [!pause] First sub-idea
> Lines `1t + 20` and `4t + 2`. At time 0 which wins, and when does the other one take over?
>
> <details class="answer">
> <summary>Solve the crossing</summary>
>
> `1t + 20` wins. They are equal at `t = 6`, and `4t + 2` is strictly higher from 7.
>
> </details>

### The second picture: alarms on a noticeboard

> [!picture] One alarm per team
> A supervisor keeps, for each team, only the earliest alarm among the members. At the morning round they open only teams whose alarm has rung.
>
> | In the office | In the tree |
> |---|---|
> | a member's alarm | the flip time of one comparison |
> | the team's earliest alarm | `melt` as a minimum |
> | opening a team | recursing in `heat` |
> | setting a new alarm | `pull` |

**Where the picture breaks.** Ringing an alarm does not finish the job: a rebuilt node may set a new alarm later in time.

### The rule

At a node with children winners `p` and `q`:

1. Compare their values at `now`. The higher one is the winner. On a tie, prefer the steeper line, since it will be ahead afterwards.
2. If the loser is steeper, it will overtake. The first integer time strictly above is `floor((p.b - q.b) / (q.a - p.a)) + 1`.
3. `melt` is the smallest of the two children's `melt` and that time.

`advance(t)` sets `now = t`. Then `heat` skips any node with `melt > now`. Otherwise it heats both children and pulls.

{{code: DS-17/kinetic.hpp region=node}}

{{code: DS-17/kinetic.hpp region=pull}}

{{code: DS-17/kinetic.hpp region=heat}}

A changed line is an ordinary point update that pulls every ancestor. A range query takes the larger value among the covering nodes' winners at `now`.

The division is safe because `now >= 0` and the winner is at least as high now, so the numerator is not negative. With negative times, C++ division would round the wrong way.

### A worked example by hand

Lines `1t+20`, `4t+2`, `2t+12` and `0t+25`. Time goes 0, 3, 6, 7, 9.

{{trace: DS-17/07.trace.md}}

At 0 the flat line leads with 25. The root's flip time is 6, the first moment `x + 20` beats 25. At 3 nothing happens: no node is due. At 6 only the root is rebuilt. At 7 the lower matches are due too, and `4t + 2` takes over for good.

> [!pause] Second sub-idea
> Why was nothing rebuilt at time 3?
>
> <details class="answer">
> <summary>The root's alarm is later</summary>
>
> `melt` at the root was 6. Every alarm below is at least that, since the root takes the minimum.
>
> </details>

### Why it works

> [!why] One sentence
> While `now` is below a node's `melt`, no comparison anywhere in its subtree has changed, so every winner there is still right.

**Invariant.** For every node, `top` is highest at `now` among its leaves, and `melt` is at most the first later time any comparison inside flips.

**Build and update.** `pull` compares the children and takes the earliest of three times. By induction the invariant holds.

**Advance.** Take a node with `melt > now`. No comparison inside it has flipped, so its winners still win. Skip it. A node with `melt <= now` heats its children first, then recompares. So the invariant holds again.

**Query.** The maximum over disjoint nodes of their winners is the range maximum.

**Termination.** A rebuilt node's `melt` is strictly after `now`, because each of its candidate times is.

### What it costs

Building is `O(n)`. A query is `O(log n)`, and a point update `O(log n)`. The **heat** cost is amortised: the public write-up by ekzhang, "Kinetic Tournament", is reported to give `O(log² n)` per call. The page could not be opened while writing, so only a search summary of it was seen. Treat the bound as unverified.

The measured work is modest. With 200,000 random lines and time raised to 10^6 in 200,000 steps, `heat` rebuilt 1,227,079 inner nodes in all. A rescan each step would have cost 4·10^10.

Each pair of lines flips at most once, so with no updates a node changes winner a limited number of times. Updates create fresh flips.

Values: `a·now + b` must fit in 64 bits. Flip times are integers here.

> [!pause] Third sub-idea
> What would break if time could go backwards?
>
> <details class="answer">
> <summary>Alarms only look forward</summary>
>
> `melt` records the next change after `now`. Past changes are forgotten, so the winners would stay wrong.
>
> </details>

### Example problem E1: the richest account

**Statement.** `n` accounts have rate `a` and balance `b`. Operations: advance to day `t` (never earlier), reset account `i`, and ask for the richest value in `[l, r]`.

**First thought.** Keep a heap of values. Every day every value changes.

**Key observation.** Time is monotone, and pairs swap once.

**Solution.** `KineticMax`: `advance(t)`, `set(i, {a, b})`, `max(l, r)`. When resetting on day `t`, convert "balance today `v`, rate `a`" into `b = v - a·t`.

### A second example: queries with sorted times

Questions "maximum of `a_i·x + b_i` over `[l, r]` at point `x`" with all questions known. Sort by `x`, advance, and answer. No Li Chao or hull is needed, and range restrictions come free.

### A third example: finding the index

To return **which** account leads, store its index beside the line in the node. The tie rule then decides which index is reported: state it in the output format.

### When each place has its own clock

A stronger version of the problem: "let time `d` pass, but only for accounts `l` to `r`". So account `i` grows by `a_i · d`, and the others stay. There is no common `now` any more.

Store in each node how much **more** time may pass before one of the winners below it changes. Call it the remaining time.

- If a whole node is heated by `d`, then its winner's value rises by `a · d`, and the remaining time falls by `d`. If it stays positive, a tag is enough and nothing below has to be touched.
- If it reaches zero or less, go down into the children and work out the winners again.
- If only **one** child was heated, the parent compares the two winners anew and calculates a new remaining time.

Take the accounts `(a, b) = (1, 20)` and `(4, 2)`. The gap is 18, and the second gains 3 per day. After 6 days they are equal, so from day 7 the second leads. The remaining time is 7. Heat both by 3: the values are 23 and 14, and 4 is left. Heat both by 4: 27 and 30, and 0 is left. The winner has changed at exactly this moment. ✓

If you had heated only the first account by 4, its value would be 24 with 2 for the other. The gap is then 22, and the new remaining time is 8.

The proof of the running time becomes longer, since a partial heating can also move flips closer. The known bound has one logarithm more. In practice few nodes are visited. The structure is a good last resort for "add to a range, and the amount depends on the place". Only negative times are forbidden, because then every winner might come back again and again.

### Where the picture breaks

- **Time only advances.** Queries at past moments need another structure.
- **A change in slope for a whole range** needs extra care. This overview leaves range changes out.
- **It is not a replacement for Li Chao** when points arrive in any order.

### Mistakes and misconceptions

> [!watch] Ignoring the children's alarms
> Lines `0t+5`, `t`, and two larger flat lines. At time 10 ask the first pair. The answer is 10, and a root that heeds only its own match prints 5.

> [!watch] Heating only when strictly past
> Lines `10` and `t`, asked at time 11. A test `melt >= now` skips the alarm and prints 10 instead of 11.

> [!watch] The alarm one step late
> The lines are `10` and `t`. `t` is strictly ahead from time 11 on: `floor(10 / 1) + 1`. With `+ 2` the alarm is set to 12, and a question at time 11 still gets 10 instead of 11. Test a question exactly at the moment of the change.

> [!watch] Heating one child only
> The other half keeps yesterday's winner. On a four-line test it printed 6 where 9 was right.

> [!watch] Forgetting to pull after a set
> Change the first of two lines to a high value and ask. The root still says 2, not 9.

> [!watch] Storing the new time after heating
> Lines `10` and `t`. Ask at 20. The old `now` leaves the alarm unrung: 10 instead of 20.

> [!watch] Alarm for the wrong line
> At time 0, `1t + 20` leads, and `4t + 2` is behind. The steeper line overtakes at time 7. If you test `q.a < p.a`, no alarm is set for it, and at time 10 the tree still says 30 instead of 42. Only a **steeper** loser can catch up: test `q.a > p.a`.

A harmless change: on a tie, preferring the shallower line. The values at `now` agree, and the alarm fires at the next step to fix it. It costs one extra rebuild.

### Check yourself

**1. Compute.** When does `3t + 1` first strictly beat `t + 10`?

<details class="answer">
<summary>Crossing at 4.5</summary>

At `t = 5`: `2t > 9` holds from there on. The formula gives `floor(9 / 2) + 1 = 5`.

</details>

**2. True or false.** A leaf has a finite flip time.

<details class="answer">
<summary>Nothing to compare</summary>

False. A single line has no opponent, so its time is infinite.

</details>

**3. Predict.** Two equal lines. What is `melt`?

<details class="answer">
<summary>Never</summary>

Neither is steeper, so no change is scheduled, and `melt` stays infinite for this pair.

</details>

**4. Find the bug.** A query returns `top.b`.

<details class="answer">
<summary>Value, not intercept</summary>

`top.b` is the value at time 0. The present value is `top.a * now + top.b`.

</details>

**5. What changes if** we want the minimum?

<details class="answer">
<summary>Negate</summary>

Negate `a` and `b` on the way in, and the answer on the way out. The smallest value is the negative of the largest negated one.

</details>

**6. Which technique?** Lines added at any time, point queries in any order, no ranges of indices.

<details class="answer">
<summary>Li Chao</summary>

[[DP-08.03]] is shorter and has worst-case bounds.

</details>

**7. Explain it back.** Why may a node be skipped?

<details class="answer">
<summary>Its earliest flip is ahead</summary>

Every comparison in the subtree still has the same result.

</details>

**Change one thing.** Print how many nodes `heat` rebuilds when all lines have the same slope. Predict the number first.

### Book shelf for this lesson

No book in the library covers this structure. The public write-up by ekzhang on Codeforces, "Kinetic Tournament", describes it. The program here is checked against a direct scan.
