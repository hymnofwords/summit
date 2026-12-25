---
id: GR-13.04
title: "Min-cut modelling: project selection and closures"
level: L7
hard: false
prereqs: [GR-13.03]
cues: ["project selection", "maximum closure", "min cut modelling", "profits and dependencies", "infinite capacity edge"]
---

> [!story] The expedition
> A space agency can run several experiments. Each pays a certain amount. But experiments need instruments, and each instrument costs money to bring along. An instrument is bought once, however many experiments use it.
>
> Experiment A pays 4 and needs the camera. Experiment B pays 5 and needs the camera too. The camera costs 7. Judged alone, each experiment loses money: `4 − 7` and `5 − 7`. Together they earn `4 + 5 − 7 = 2`. So looking at one experiment at a time does not work, and with 100 experiments there are `2^100` combinations.

This is the **project selection** problem. It has nothing to do with flow at first sight, and yet a minimum cut solves it.

### The picture: cutting means paying

> [!picture] Every decision cuts one string
> Each item hangs between two boards, "chosen" and "not chosen". Deciding means cutting the string to the other board, and each string has a price.
>
> | On the planning board | In the program |
> |---|---|
> | items on the "chosen" side | vertices on the source side of the cut |
> | a profit you give up | a cut arc from the source |
> | a cost you pay | a cut arc to the sink |
> | "needs" | an arc that may never be cut, with infinite capacity |
> | the smallest total loss | the minimum cut |

![All possible gains minus the minimum cut give the best result](img/closure.svg)

### The idea in plain words

Start from the dream result: you receive every positive amount and pay nothing. Reality forces losses. For each paying item you skip, you lose its gain. For each costly item you take, you lose its cost. The rules "A needs C" forbid some combinations. Finding the smallest total loss is a minimum cut, and a maximum flow computes it.

### A tiny example by hand

Take the two experiments and the camera, plus a third pair: experiment D pays 6 and needs a drill for 8.

> [!pause] Predict first
> What is the best total, and which items are chosen?
>
> <details class="answer">
> <summary>Answer</summary>
>
> 2, with A, B and the camera. D and the drill would add `6 − 8 = −2`, so they stay at home.
>
> </details>

As a cut: the dream result is `4 + 5 + 6 = 15`. We give up D and lose 6. We pay for the camera and lose 7. The loss is 13, and `15 − 13 = 2`. ✓ Any other legal choice loses more. Skipping everything loses 15. Taking everything loses `7 + 8 = 15`.

The trace shows the smallest possible case, one gain and one cost:

{{trace: GR-13/closure.trace.md}}

### The precise version

A set of items is **closed** if, together with each item, it contains everything the item needs. Each item has a value `p`, positive or negative. We look for a closed set with the largest sum.

1. Add a source `s` and a sink `t`.
2. For `p > 0`, add an arc `s → item` with capacity `p`.
3. For `p < 0`, add an arc `item → t` with capacity `−p`.
4. If `u` needs `v`, add an arc `u → v` with infinite capacity.
5. The answer is the sum of all positive values minus the maximum flow from `s` to `t`.

{{code: GR-13/closure.teach.cpp region=solve}}

The last function is all that is new. The infinity is `LLONG_MAX / 4`: larger than any real cut, and far enough from the limit that adding capacities does not overflow.

To list the chosen items, search from `s` along arcs with free capacity after the flow. The vertices you reach are the source side of a minimum cut. They are the chosen items.

### Why it works

**In one breath.** Cuts without an infinite arc are exactly the closed sets, and the value of such a cut is the loss of that set.

**Which sets are allowed.** Let `S` be the items on the source side. If `u` is in `S` and `u` needs `v`, but `v` is not in `S`, the infinite arc `u → v` is cut. A cut with finite value has no such arc, so `S` is closed. The other way round, a closed set cuts no infinite arc.

**What a cut costs.** For a closed set `S`, the cut arcs are:

- `s → item` for each positive item **not** in `S`, with the lost gain;
- `item → t` for each negative item **in** `S`, with its cost.

So the cut is `Σ(gains not in S) + Σ(costs in S)`. The value of the set is `Σ(gains in S) − Σ(costs in S)`. Add the two: the costs cancel, and the sum is the total of all gains. This holds for every closed set:

`value(S) = (all gains) − cut(S)`.

The largest value belongs to the smallest cut. By the max-flow min-cut theorem of [[GR-10]], the smallest cut equals the maximum flow.

**Check on the tiny example.** For `S = {A, B, camera}`: `15 − 13 = 2`, and directly `4 + 5 − 7 = 2`. ✓

Erickson presents the same reduction with projects and prerequisites in one graph [[book:ERK:384|(Project Selection)]].

### What it costs

One maximum flow with `n + 2` vertices and `n + k` arcs, where `k` is the number of rules. For the thousands of vertices typical in contests, Dinic is fast enough.

### Example problem E1: the expedition

> **Problem.** Each item has a gain or a cost. Some items need others. Choose a set that contains everything it needs, with the largest total. Print the total.
>
> Limits in the local tests: up to 8 items and 10 rules.
>
> Example: the values `4 5 −7 6 −8` with the rules A needs the camera, B needs the camera and D needs the drill give `2`.

**From first reading to a plan.** The signs are "choose a set", "if you take this you must take that" and "largest total". The empty set is allowed, so the answer is never below 0. The rules may contain cycles: then all items in the cycle are taken together or not at all. The infinite arcs handle that without extra code.

**Testing.** The brute force checks all `2^n` sets. Edge cases: all values negative, with answer 0; and no rules, where the answer is the sum of the gains.

{{code: GR-13/closure.contest.cpp region=snippet}}

### More problems that are cuts in disguise

**Two groups with a penalty for separation.** Each student joins group X or Y. Putting student `i` into X costs `x_i`, into Y costs `y_i`. If the friends `i` and `j` end up apart, it costs `w`. Draw `s → i` and `i → t` for the two costs, and arcs in both directions with capacity `w` between friends. The minimum cut is the cheapest division.

**Image segmentation.** Each pixel is foreground or background. Each pixel has a score for both, and neighbouring pixels should agree. That is the previous problem with pixels as students and neighbours as friends.

**Choosing with thresholds.** A variable takes one of the values 1 to 5, each with a cost. Draw a chain of 5 arcs from `s` to `t` with these costs. The cut arc is the chosen value. Infinite arcs between two chains express rules such as `x ≤ y + 1`.

> [!pause] Quick check
> Being apart costs `w`. Being **together** costs something in another problem. Can a cut model that as well?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Not in general. A cut charges for arcs between different sides. "Together is bad" for arbitrary pairs is the maximum-cut problem, which is hard. If the pairs form a bipartite graph, you can swap the meaning of the sides for one half, and then it works.
>
> </details>

### How to build a cut model

1. Every item must end up on one of two sides. Write down what each side means.
2. For each item, decide what you pay on each side. That gives the arcs to `s` and `t`.
3. For each forbidden combination "u on the source side and v on the sink side", draw an infinite arc `u → v`.
4. For each combination with a finite penalty, draw an arc with that capacity.
5. Turn gains into losses: assume every gain, then charge for the ones you miss.

### Where the picture breaks

> [!picture] Where the board misleads
> One cut makes all decisions together.
>
> | The picture suggests | What is true |
> |---|---|
> | you cut string after string | the best cut is found as a whole; no single decision is final before the end |
> | an infinite string is just expensive | it must be larger than every possible loss, or it will be cut |
> | there is only one best cut | several sets can have the same best value |
> | the flow itself means something here | only its size and the final reachable side matter |

### Mistakes and misconceptions

> [!watch] Judging each project alone
> A and B each lose money with the camera's full price, so a program that tests them one by one answers 0. The best answer is 2. Shared costs must be decided together.

> [!watch] Reversing the rule arcs
> With `v → u` instead of `u → v`, the camera would need the experiment. The program could then take A without the camera, and the example would return 15.

> [!watch] An infinity that is too small
> With "infinity" 5, the cut may go through the arc from D to the drill: it costs 5, less than the drill's 8 or D's own 6. The flow is then 12 and the program prints 3, a total that no legal set reaches. Use a value larger than the sum of all gains.

> [!watch] Using `LLONG_MAX` as a capacity
> Adding flow to a capacity of `LLONG_MAX` on a reverse arc overflows. `LLONG_MAX / 4` leaves room.

> [!watch] Printing the maximum flow as the answer
> In the example, the flow is 13, but the best total is 2. The flow measures the **loss** against the dream result: 6 for giving up D, and 7 for the camera. The dream is `4 + 5 + 6 = 15`. Print the sum of all gains minus the flow, `15 − 13 = 2`.

> [!watch] Including the costs in the starting sum
> The dream result contains only positive values. Starting with `15 − 15 = 0` counts the costs twice and gives −13.

> [!watch] Expecting the smallest best set
> Items with value 0, or groups that break even, may be in or out. If the smallest or the largest best set is asked for, take the vertices reachable **from the source**, or all vertices that cannot reach the sink.

### Check yourself

**1. Compute by hand.** Gains 10 and 3; the first needs a tool for 8, the second a tool for 4. What is the best total?

<details class="answer">
<summary>Answer</summary>

2. Take the first with its tool: `10 − 8`. The second would lose 1. As a cut: `13 − (8 + 3) = 2`.

</details>

**2. Predict.** Now both need the **same** tool, which costs 12. What is the best total?

<details class="answer">
<summary>Answer</summary>

`10 + 3 − 12 = 1`. Either project alone would lose money.

</details>

**3. True or false.** The rules must not contain cycles.

<details class="answer">
<summary>Answer</summary>

False. A cycle means "all or none", and the infinite arcs force exactly that.

</details>

**4. Find the bug.** A program connects items with value 0 to neither `s` nor `t`, and a zero item needs an expensive tool.

<details class="answer">
<summary>Answer</summary>

There is no bug. Such an item gives nothing and costs nothing by itself. It is chosen only if another item needs it. In the code here, zero items get an arc of capacity 0, which has the same effect.

</details>

**5. What changes if.** you must choose at least one item?

<details class="answer">
<summary>Answer</summary>

The minimum cut may give the empty set. Try each item in turn as forced, for example with an infinite arc from `s`, and take the best. That costs one flow per item.

</details>

**6. Explain it back.** Why is the value of a set plus its cut always the same number?

<details class="answer">
<summary>Answer</summary>

Every gain is either in the set, and counts in the value, or outside, and counts in the cut. Every cost in the set counts once as minus and once as plus. The sum is the total of all gains.

</details>

### Change one thing

A pair bonus: if A and B are **both** chosen, you receive an extra 3. Predict how to add it.

Create a new item with gain 3 that needs both A and B. The rules are arcs from the bonus item to A and to B. The cut then collects the bonus exactly when both are chosen. A **penalty** for choosing both would not work this way; see the quick check above.

### Quick recap

- Choose a closed set with the largest sum: project selection.
- Gains hang on the source, costs on the sink, rules are infinite arcs.
- Answer: sum of the gains minus the minimum cut.
- The chosen items are those reachable from the source after the flow.
- Finite arcs between items model a penalty for being separated.
