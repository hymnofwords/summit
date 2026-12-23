---
id: RARE-04.01
title: "Largest sets that obey two rules at once"
level: L8
hard: true
prereqs: [ALG-04, GR-05.01, GR-10.04, GRD-03.04]
cues: ["matroid intersection", "spanning tree with distinct colours", "colourful spanning tree", "two independence rules at once", "exchange graph", "augmenting path between two matroids", "linearly independent with one per group"]
---

> [!story]
> A district has five villages and six possible cables. Each cable comes with one contractor's bid. To be fair, the council gives each contractor **at most one** cable. A cable that closes a loop is wasted money. How many useful cables can be built?

Here are the bids. Contractors are named A to D.

| Cable | 0 | 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|---|---|
| Villages | 0–2 | 4–0 | 4–2 | 4–1 | 2–1 | 3–1 |
| Contractor | B | A | C | B | D | D |

The natural plan is greedy. Read the list and keep each cable that breaks neither rule. It keeps 0 and 1. It refuses 2 (a loop) and 3 (B already has one). It keeps 4, then refuses 5 (D already has one). That is three cables, and village 3 is cut off.

No seventh decision can help. Every unused cable is blocked. Yet four cables are possible: 1, 2, 3 and 5.

![Left: greedy keeps cables 0, 1 and 4 and is stuck. Right: cables 1, 2, 3 and 5 join all five villages, one per contractor](img/01.svg)

> [!pause] Before reading on: predict
> To get from the left picture to the right, which cables must be **given up**? Why can no single swap do it?

Two chosen cables, 0 and 4, must go, and three new ones come in. Swapping one for one never raises the count. We need a way to find a whole chain of swaps that ends one cable ahead.

### Two rules, each of them well behaved

Call a set of cables **independent** for a rule when it obeys that rule. We have two rules.

- **The loop rule.** The chosen cables form a forest.
- **The contractor rule.** No contractor appears twice.

Each rule alone is a **matroid**. That means three things. The empty set is allowed. Removing items never breaks the rule. And if one allowed set is smaller than another, some item of the larger can be added to the smaller. The [[GRD-03.04|matroid lesson]] shows that one matroid is exactly where greedy is safe. [[GR-05.01|Kruskal's method]] is greedy on the loop rule.

Obeying **both** rules at once is not a matroid. The sets {0, 1, 4} and {1, 2, 3, 5} obey both. No cable of the larger can be added to the smaller. So greedy loses its guarantee.

It does not lose everything. Let S be any set that greedy can stop at, and T a best set. Every cable of T is blocked from S by one of the rules, or is already in S. Under the loop rule, the cables of T that S blocks all run inside S's connected pieces. They form a forest, so there are at most as many as S has cables. The contractor rule blocks at most one cable of T per contractor in S. So T has at most twice as many cables as S. Greedy gets at least half, and no better promise holds. On cables (1,2,A), (0,2,A), (1,2,B), greedy takes the first and stops at one. The other two make two.

Finding the best set obeying two matroids is called **matroid intersection**.

### First picture: two inspectors

> [!picture]
> A plan must pass two inspectors. The engineer rejects loops. The clerk rejects a repeated contractor. You want to add a cable. One inspector objects and names what stands in the way. You remove that item to satisfy them. This opens room that the other inspector must now approve. The complaints pass back and forth until both are content.
>
> | At the office | In the algorithm |
> |---|---|
> | The engineer | The first matroid (loop rule) |
> | The clerk | The second matroid (contractor rule) |
> | The approved plan | The current set S |
> | "That clashes with cable 4; drop it" | An arc from a new cable to a chosen one |
> | "With 4 gone, cable 3 makes no loop" | An arc from a chosen cable to a new one |
> | A request with no complaint from either | A path from a start to a finish |

### Second picture: musical chairs, with two kinds of chair

> [!picture]
> A chain of requests, as in [[GR-10.04|bipartite matching]]. There, people move until someone finds an empty chair. Here each move must satisfy one of two owners of the chairs, in turn.
>
> | In the chairs | In the algorithm |
> |---|---|
> | A person standing | A spare item |
> | A person seated | A chosen item |
> | Asking someone to stand | An arc to a chosen item |
> | Offering the freed place to another | An arc to a spare item |
> | An empty chair nobody disputes | A finish |

You can act it out with six paper slips, one per cable, in two piles: kept and spare. Pick up a spare slip. Ask which kept slip it must replace for the clerk. Then ask which spare slip can refill the hole for the engineer. Keep going until the clerk has no complaint. Then move every slip you touched to the other pile.

The chain has an odd length. It holds one more spare than kept slips, so the kept pile grows by one.

### The idea in plain words

Keep a set that both rules accept. Draw an arrow wherever one swap would satisfy one of the rules. Find the shortest chain of arrows from a cable the engineer accepts freely to a cable the clerk accepts freely. Flip every cable on the chain. The set grows by one, and both rules still hold.

### A tiny example by hand

Each row below is one search. "Loop test allows" lists the spare cables that could be added without a loop. "Colour test allows" does the same for the contractor rule. In a path, + means take the cable and − means give it up.

{{trace: RARE-04/01.trace.md}}

The first three searches find a cable that both rules accept. They are ordinary greedy steps. In the fourth, no cable is in both lists. The loop rule offers only 5, and the clerk would accept only 2.

> [!pause] Predict the chain
> Cable 5 must come in. Which contractor objects, and which cable must then leave?

![The chain: add 5, drop 4, add 3, drop 0, add 2](img/02.svg)

Follow it. Cable 5 makes no loop, but D already holds cable 4. Drop 4. With 4 gone, cable 3 makes no loop. But B already holds cable 0. Drop 0. With 0 gone, cable 2 makes no loop, and C is free. Three in, two out: four cables.

### The precise version

The items are $0$ to $n-1$. S is the current set, which both matroids accept. Write $S-y+x$ for S with y removed and x added. Build a directed graph on the items, called the **exchange graph**.

- For y in S and x outside S, draw $y \to x$ if **rule 1** accepts $S-y+x$.
- Draw $x \to y$ if **rule 2** accepts $S-y+x$.
- x is a **start** if rule 1 accepts S plus x.
- x is a **finish** if rule 2 accepts S plus x.

```pseudo
S = empty
repeat:
    breadth-first search from all starts at once
    stop at the first finish reached
    if none is reached: return S
    for every item v on the path: move v into S, or out of S
```

One item may be both a start and a finish. That is a path of length one, the greedy step.

The program does not store the graph. It asks each rule about one swap at a time, so any matroid can be plugged in.

{{code: RARE-04/intersect.hpp region=core}}

`from[x] = -1` marks a start, so the final walk knows where to stop. The test for a finish happens when an item leaves the queue. Items leave in order of distance, so the first finish is a nearest one. `in[v] ^= 1` turns 0 into 1 and 1 into 0.

The two rules of the story are short.

{{code: RARE-04/oracles.hpp region=rules}}

A function that answers "is this set independent?" is called an **independence oracle**. Here it is rebuilt from nothing on each call. That is slow and very hard to get wrong.

### Why it works

> [!why] In one breath
> A path with no shortcut lets all its swaps happen together without disturbing each other. When no path exists, the items reached give a proof that no larger set exists.

#### The one fact about matroids we need

Say x lies outside S and S plus x breaks the rule. Then x clashes with a unique small group of S, together forming a **circuit**. Write C(x) for the members of S in it. Then $S-y+x$ is allowed exactly when y is in C(x). For the loop rule, C(x) is the path in the forest between x's ends. For the contractor rule, it is the one cable with x's contractor. We say S **spans** x, and swapping inside a circuit spans the same items as before.

#### Claim one: swaps in order

Take pairs $(y_1,x_1), \ldots, (y_k,x_k)$ with each $y_i$ in $C(x_i)$. Suppose $y_i$ is **not** in $C(x_j)$ for any later $j>i$. Then making all k swaps keeps S allowed and spanning the same items.

Do them one at a time, starting with the first. Swapping $y_1$ for $x_1$ is allowed because $y_1$ is in $C(x_1)$. For each later j, $y_1$ is not in $C(x_j)$. So that circuit is still fully there, unchanged. The same conditions hold for the remaining $k-1$ swaps. Repeat until none are left.

#### Claim two: the path gives a bigger set

Write a shortest path as $x_0, y_1, x_1, \ldots, y_k, x_k$. The x items are outside S and the y items inside.

For rule 1, the arcs used are $y_i \to x_i$. A shortest path has no shortcut, so there is no arc $y_i \to x_j$ with $j>i$. That is the condition of claim one. No $x_j$ with $j \ge 1$ is a start, or the path could have begun there. So each is spanned by S. After the swaps, the set spans the same items as S did. $x_0$ is a start, so it is not among them, and can be added.

For rule 2, the arcs are $x_{i-1} \to y_i$. Pair $y_i$ with $x_{i-1}$ and take the pairs from the far end of the path. "No shortcut" again gives the condition of claim one. $x_k$ is a finish, so it can be added afterwards.

Both rules accept the new set, and it has one more item. Since it cannot exceed n, the loop ends.

#### Claim three: no path means no larger set

Let $r_1(A)$ be the **rank** of A under rule 1: the size of the largest allowed subset of A. Define $r_2$ likewise. Split the items into any two parts, A and B. A set allowed by both rules has at most $r_1(A)$ items in A, and at most $r_2(B)$ in B. So

$$|T| \le r_1(A) + r_2(B).$$

Every split gives a ceiling. When the search fails, let B be the items it reached and A the rest. No finish is in B.

Take x in B, outside S. Suppose rule 2 lets x join the chosen items of B. It does not let x join all of S, since x is no finish. So C(x) has a member y outside B. Then $x \to y$ is an arc and y would have been reached. That is impossible. So the chosen items of B are already a largest allowed set there: $r_2(B) = |S \cap B|$.

Take x in A, outside S. It is not a start, or it would have been reached. Suppose rule 1 lets x join the chosen items of A. Then C(x) has a member y in B. So $y \to x$ is an arc and x was reached. That is impossible too. So $r_1(A) = |S \cap A|$.

Adding the two, $r_1(A)+r_2(B) = |S|$. The set meets its own ceiling, so it is largest. This is **Edmonds' matroid intersection theorem**: the largest common independent set equals the smallest such ceiling.

The program can check its own answer this way, without trusting the search.

{{code: RARE-04/main.cpp region=certificate}}

The greedy rank inside `rank` is correct because each rule alone is a matroid.

### Why "shortest"

The proof needed only "no shortcut". A shortest path has none. So does the path from any search that marks all of an item's neighbours as soon as it expands that item. A **recursive** depth-first search marks one neighbour, dives, and can return a path with a shortcut. Flipping such a path can break a rule.

It did so in testing. With five villages and cables (ends, contractor) (1,3,A), (1,2,B), (2,4,B), (2,3,A), (0,2,C), (1,2,D), (2,3,E), the answer is 4. The recursive version returned 3, after stepping through a set that broke a rule.

Use a queue. It costs nothing extra, and the weighted form below needs it.

### What it costs

Let r be the size of the answer. There are $r+1$ searches. Each tries up to $r(n-r)$ swaps, under one rule or the other, so there are $O(r^2 n)$ oracle calls in total. The forest oracle above reads all n items, giving about $O(r^2 n^2)$ work. That suits n of a hundred or two.

A special-purpose version does better. For the contractor rule, a spare cable points to at most **one** chosen cable: the one with its contractor. For the loop rule, remove y from the forest once and test every spare cable against what remains.

{{code: RARE-04/fast.hpp region=fast}}

Each search rebuilds at most r small union–find structures. The total is $O(r^2 n)$ plus the union–find factor. With 200 villages and 2,000 cables it ran in about a tenth of a second on the test machine. Memory is $O(n)$ plus the number of villages.

Its contract is narrower: one graph, one cable per contractor. Both versions were compared with every subset of up to 12 cables.

### Example problem E1: a fully connected district

> **Problem.** Given the villages and bids, can every village be connected using each contractor at most once? Print `yes` or `no`.
>
> Limits: up to 200 villages and 2,000 bids.

**Read the clues.** Connected with no waste means a spanning tree. "At most once per contractor" is a second rule on the same items. Either rule alone is greedy. Together they are not.

**What was tried.** Kruskal that skips used contractors fails on the six cables above. Trying all subsets of 2,000 bids is hopeless.

**Key observation.** A spanning tree exists exactly when the largest set obeying both rules has one cable fewer than the number of villages.

{{code: RARE-04/e1.cpp region=answer}}

On the story's cables it prints `yes`.

### Example problem E2: matching, seen again

> **Problem.** Workers and jobs, with a list of who can do what. Each worker takes one job and each job one worker. How many jobs get done?

The items are the allowed pairs. One rule says no worker repeats. The other says no job repeats. Both are contractor rules with a limit of 1.

{{code: RARE-04/matching.cpp region=matching}}

This agreed with the usual matching program on 1,000 random inputs. The paths are the same augmenting paths in disguise. A path lists edges, alternately unused and used. Use [[GR-10.04|matching]] or a flow in a real solution, since it is far faster. The point is what matroid intersection adds. You may replace either rule by **any** matroid, where flow has nothing to offer.

### Variant: weights

Now each cable has a value, and we want the greatest total. Give each spare item the cost $-w$ and each chosen item $+w$. So a path's cost is the value lost by flipping it. Take the cheapest path from a start to a finish, using the fewest items on ties.

Costs sit on vertices and can be negative, so use Bellman–Ford, as in [[GR-04|shortest paths]]. After k flips, S is the most valuable allowed set **of size k**. This is a theorem of Frank and others, which this overview states without proof.

{{code: RARE-04/weighted.hpp region=weighted}}

**Worked case.** Give cables 0 to 5 the values 9, 4, 2, 8, 7, 1. The program prints 0, 9, 16, 20, 15 for sizes 0 to 4. The best three cables are worth more than any four, because only one set of four exists, and it must include weak cables. So the answer to "greatest total" is 20, and to "most cables, then greatest total" is 15.

<details class="answer">
<summary>Check: why not stop at the first path with positive cost?</summary>

You may, if only the total matters: later gains never exceed earlier ones. If the problem fixes the size, you must continue to it.

</details>

<details class="answer">
<summary>Check: what does a path of one item cost?</summary>

It costs minus that item's value. It is the greedy step: add the item both rules accept.

</details>

### When to think of it

Look for one collection of items and **two** separate rules, each of which alone would allow greedy. Sizes are small, often a few hundred at most.

| Rule | Allowed sets |
|---|---|
| At most $c_g$ from group g | Partition matroid |
| No loop in a graph | Graphic matroid |
| No subset with XOR 0; vectors independent | Linear matroid |
| Remove cables but stay connected | Cographic matroid |

Two rules of these kinds give an intersection problem. A directed spanning tree from a root is one: no loop, and one incoming edge per vertex. The special method for it (RARE-16) is much faster.

**Three** rules are a different world. "At most one leaving arc each, at most one entering arc each, no loop" describes a directed Hamiltonian path when it has $n-1$ arcs. Finding one is NP-hard, so no method like this exists for three matroids unless P equals NP.

### Where the picture breaks

The two inspectors suggest a polite conversation that always settles. Three limits matter.

- The complaints must be followed by the **shortest** route, or two removals can interfere.
- With a third inspector the chain idea fails. The problem is NP-hard.
- A rule that is not a matroid gives no promise. A budget on total price is one. The search will run and may answer wrongly.

The chairs picture also breaks. In matching, a seat clash is local. Here the engineer's complaint depends on the whole forest, so arrows must be recomputed after every flip.

### Seven small failures

Each came from a deliberately damaged copy. Cables are (end, end, contractor).

> [!watch] No swaps at all
> Cables (1,2,A), (0,2,A), (1,2,B): the answer is 2, and it printed 1. It only took cables free under both rules.

> [!watch] Only adding along the path
> On the path every second cable must leave the set. If you only add, three cables are in, although two of them break a rule. Flip each cable on the path: outside goes in, inside goes out. The set then grows by exactly one.

> [!watch] Rules on the wrong arcs
> Cables (0,1,A), (0,2,B), (2,3,A), (0,2,C): the answer is 2, and it printed 3, a set that breaks a rule. Starts use rule 1, so arcs out of chosen items must use rule 1.

> [!watch] Searching from one start only
> Cables (0,2,A), (2,3,A), (2,3,B), (0,1,C): 3 is possible, and it printed 2. Put every start in the queue.

> [!watch] Forgetting that a start may also be a finish
> A single cable that fits both rules is already a complete path: it can be added at once. If the search tests for a finish only after the first step, this path of length one is never seen, and the answer stays 0. Test each start directly.

> [!watch] "A loop uses no new village"
> Testing for a new village is not a forest test. On (1,2,A), (0,3,B), (0,1,C) it printed 2, not 3. The third cable joins two pieces whose villages are both used.

> [!watch] Recursive depth-first search
> Cables (1,2,A), (2,3,B), (0,1,A), (0,1,B), (0,1,C), (1,3,B), (1,3,D), (1,4,D): 4 is correct, and it printed 3.

### Check yourself

**1. Explain.** Why is {0, 1, 4} a dead end for greedy but not for this method?

<details class="answer">
<summary>Look at what may leave the set</summary>

Greedy never removes a cable. A path removes some and adds one more than it removes.

</details>

**2. Predict.** In the fourth search, which cables are starts and which are finishes?

<details class="answer">
<summary>Ask each inspector alone</summary>

Start: 5 only, the one spare cable making no loop. Finish: 2 only, the one spare cable with a free contractor.

</details>

**3. True or false.** After greedy stops with 7 items, the best set can have 15.

<details class="answer">
<summary>Recall the factor</summary>

False. With two matroids the best is at most twice greedy, so at most 14.

</details>

**4. Read a certificate.** Under some split, $r_1(A)=3$ and $r_2(B)=2$. You hold 4 items allowed by both. Are you finished?

<details class="answer">
<summary>Compare with the ceiling</summary>

Not known. The ceiling is 5, and this split need not be the tightest.

</details>

**5. Debug.** Your program returns a set with a loop. Name two likely causes.

<details class="answer">
<summary>Think about which path was flipped</summary>

The path was not a shortest one, so a shortcut existed and the exchanges disturb each other. Or the two rules stand at the wrong edges: test each rule with a direct check of the result.

</details>

**6. Model.** Items are numbers in named boxes. Pick as many as possible, at most one per box, none equal to the XOR of others chosen. What are the two matroids?

<details class="answer">
<summary>One rule per sentence</summary>

"At most one per box" is a partition matroid. "None is the XOR of others" is linear independence over bits, a linear matroid. The answer is the largest set independent in both.

</details>

**7. Cost.** n is 100,000. Is this method suitable?

<details class="answer">
<summary>Count swaps</summary>

No in general: $r^2 n$ oracle calls are far too many. Look for special structure.

</details>

**8. Transfer.** Each contractor may now have two cables. What changes in the program?

<details class="answer">
<summary>Only one rule knows the limit</summary>

Set its limits to 2 in the general program. The fast version assumes one holder per contractor, so it would need more arcs.

</details>

### Change one thing

Cable 3 (4–1) moves from contractor B to contractor D. All four contractors still appear. Can four cables still be built?

No. The program prints 3. Cables 3, 4 and 5 are all D's, so they supply at most one. Cables 0, 1 and 2 form a triangle, so they supply at most two. The ceiling is $1+2=3$.

![Cables 3, 4 and 5 are all D, at most one. Cables 0, 1 and 2 form a triangle, at most two](img/03.svg)

That is claim three at work: a failed search hands you an argument you can check by eye.

### What to remember

- Two matroids at once: greedy gets at least half, augmenting paths get the best.
- Arcs out of chosen items use rule 1; arcs into them use rule 2.
- Take a shortest path and flip it.
- A failed search gives a split whose ranks add to the answer.
- Three matroids are NP-hard.
