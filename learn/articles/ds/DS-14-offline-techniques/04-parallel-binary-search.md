---
id: DS-14.04
title: "Parallel binary search"
level: L6
hard: false
prereqs: [DS-14.03]
cues: ["parallel binary search", "many binary searches at once", "first time condition becomes true", "monotone over time", "batch by midpoint"]
---

> [!story] A thousand guesses with one film
> A thousand viewers each look for one scene in a film: "When do these two characters meet for the first time?" Each of them could search with "too early, too late" and watch the film anew for each guess. Then the film would run 20,000 times.
>
> It is better if all sit in the cinema together. Before each showing, everybody writes down the minute at which they want to look. The film runs once, and at each minute the right people look. After 20 showings, everybody knows their minute.

### The picture: a common showing

> [!picture] Showing by showing
> Each viewer halves their own range. But the showing is shared by all.
>
> | In the cinema | In the program |
> |---|---|
> | a viewer | a query (a pair of vertices) |
> | the minute they want to check | the middle of their range `[lo, hi]` |
> | the film from the beginning to the end | adding all edges one after another |
> | "now! have they met?" | `find(a) == find(b)` |
> | too early or not | `lo = step + 1` or `hi = step` |
> | the next showing | the next round with a fresh DSU |

![About log m replays answer every query.](img/parallel.svg)

### The idea in plain words

For one query, "from which step on are `a` and `b` connected?" is a binary search: once connected, always connected. But each test needs the state after `mid` steps. Producing this state costs up to `m` unions. So do the tests of **all** queries in one pass: sort the queries by their `mid`, let the steps run from 1 to `m`, and at each step test the queries that wait there.

### A tiny example by hand

{{trace: DS-14/parallel.trace.md}}

After step 2, there are the edges 1-2 and 3-4: not connected. After step 3: connected.

> [!pause] Predict first
> Two queries have the same `mid` in one round. Does this cost an additional pass?
>
> <details class="answer">
> <summary>Answer</summary>
>
> No. Both are tested at the same step of the same pass.
>
> </details>

### The precise version

For each query keep `lo = 0` and `hi = m + 1`. Here `m + 1` means "never".

Repeat until `lo = hi` for all:

1. Put each open query into the bucket `mid = (lo + hi)/2`.
2. Begin with an empty structure. For `step = 0, 1, …, m`: carry out the step (nothing for `step = 0`), then test all queries in the bucket.
3. Property fulfilled: `hi = mid`. Otherwise: `lo = mid + 1`.

At the end `lo` is the answer. If it is `m + 1`, print −1.

{{code: DS-14/parallel.teach.cpp region=solve}}

### Why it works

**The invariant.** The answer always lies in `[lo, hi]`. If the property holds after `mid` steps, the first time is at most `mid`. If it does not hold, the first time is later than `mid`. This needs monotonicity: edges are only added, so a connection never disappears.

**`mid` never exceeds `m`.** From `lo ≤ m` and `hi ≤ m + 1` with `lo < hi` follows `mid ≤ m`. So the value "never" is not tested, and that is right: it needs no test.

**The number of rounds.** Each round halves every open range. From `m + 2` possible answers, about `log2(m + 2)` rounds are left.

**In one breath.** All queries make their own binary search, but in step with one another, so that they share the expensive part.

**Check on the tiny example.** Two rounds: first 2 (no), then 3 (yes): step 3 ✓.

### What it costs

`O(log m)` rounds with `m` unions and at most `q` tests each: `O((m + q)·log m·(cost of the structure))`. In a local run with `n = m = q = 10^5`, it took 0.09 seconds. A separate binary search for each query would need up to `q·m·log m ≈ 1.7·10^11` unions.

### Example problem E1: connected since when?

> **Problem.** Edges are added one at a time. For each pair, print the first step after which they are connected, or −1.
>
> Limits: `n ≤ 7`, `m ≤ 9` in the tests.
>
> Example: a pair with itself answers 0.

**From first reading to a plan.** "The first time that …" for many queries, with a property that never goes back: parallel binary search over the number of steps.

**Testing.** Compared with adding one edge at a time and checking after each.

{{code: DS-14/parallel.contest.cpp region=snippet}}

### Five queries, three showings

Six vertices 0 to 5. The edges in order: 0–1, 2–3, 1–2, 4–5, 3–4. The queries: A = (0, 3), B = (0, 5), C = (4, 5), D = (2, 2), E = (1, 2). At the start, all have the range from 0 to 6.

| round | A | B | C | D | E |
|:---:|---|---|---|---|---|
| 1 | 3: yes, 0–3 | 3: no, 4–6 | 3: no, 4–6 | 3: yes, 0–3 | 3: yes, 0–3 |
| 2 | 1: no, 2–3 | 5: yes, 4–5 | 5: yes, 4–5 | 1: yes, 0–1 | 1: no, 2–3 |
| 3 | 2: no, 3–3 | 4: no, 5–5 | 4: yes, 4–4 | 0: yes, 0–0 | 2: no, 3–3 |

Each cell contains the tested step, the result and the new range. The answers are 3, 5, 4, 0, 3 ✓. In round 1 all sit in the same bucket. In round 2, there are two buckets, 1 and 5, but only one pass.

> [!pause] Quick check
> What would B get if the last edge 3–4 were missing?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The range ends at `m + 1`, so −1.
>
> </details>

### Where the method is worthwhile

It needs three things:

1. **Each query is monotonic in time** (or in another parameter that is the same for all).
2. **A test at one moment is cheap** as soon as the state is there.
3. **The state is expensive to build**, but cheap to continue.

**Typical tasks:**

- "After how many rainfalls has each country collected enough?" The steps are range additions to a Fenwick tree. The test adds up the fields of the country. The sum over all countries of their number of fields is `n`, so one round costs `O((m + n)·log n)`.
- "The k-th smallest number in the range `[l, r]`." Here the parameter is not time but the **value**. The steps are the numbers in rising order, and each one switches on its place. The test: are at least `k` places switched on in `[l, r]`?
- "The smallest height at which one can go from `a` to `b`." The steps are the edges, sorted by weight.

**An example for the second.** The values 5 2 7 2 4 6, the range from 2 to 5, `k = 3`. In rising order: 2, 2, 4, 5, 6, 7 at the places 2, 4, 5, 1, 6, 3. After two steps, two places are switched on within the range, after three steps, three. So the answer is the third value, 4 ✓ (the range contains 2, 7, 2, 4).

### The k-th smallest number by hand

The same array 5 2 7 2 4 6, and three queries at once: P = (2 to 5, `k = 3`), Q = (1 to 3, `k = 1`), R = (3 to 6, `k = 4`). The steps switch on the places 2, 4, 5, 1, 6, 3 in this order. Possible answers are the steps 1 to 6, so all begin with 1–6 and no "never" is needed.

- **Round 1, all test step 3.** Switched on: 2, 4, 5. P has three in its range: enough, 1–3. Q has one: enough, 1–3. R has two (4, 5): not enough, 4–6.
- **Round 2.** P and Q test step 2 (2 and 4 on): P has two, 3–3. Q has one, 1–2. R tests step 5 (2, 4, 5, 1, 6 on): three, 6–6.
- **Round 3.** Q tests step 1 (2 on): one, 1–1.

So P is the third value in sorted order, 4. Q is the first, 2. R is the sixth, 7. Check R: the range contains 7, 2, 4, 6, and the fourth smallest is 7 ✓.

Note how the tests in round 2 lie at different steps, but are met on the way by one and the same pass.

### If the test is not free

In the rainfall example, a query consists of several fields. The test costs as many steps as the country has fields. That is no problem if the fields of all countries together are `n`. But if the same fields could belong to many queries, the sum could become large. So always add up the costs of **all** tests of a round.

**Overflow in the test.** With 10^5 rainfalls of 10^9 on 10^5 fields, the sum reaches 10^19 and exceeds `long long`. So stop adding as soon as the target has been reached.

### Alternatives

| Method | When |
|---|---|
| parallel binary search | general, short, offline |
| persistent structure | online queries, more memory ([[DS-13]]) |
| divide and conquer over answers ([[SRC-10.03]]) | if the structure must not be reset completely |
| Kruskal reconstruction tree ([[GR-05.10]]) | only for "connected since": answer by LCA in `O(log n)` |
| small-to-large with query sets | only for DSU: on uniting, check the open queries of the smaller group |

**A trick for the DSU.** Without path compression, write at each edge to the parent the step at which it was made. The steps grow on the way up. For a query, go up from both vertices, always from the one with the earlier step, until they meet. The largest step used is the answer: `O(log n)` per query, online. So for this E1 there is an even shorter solution. But the parallel search remains usable when the DSU is replaced by something else.

### Where the picture breaks

> [!picture] Where the cinema differs
> In the cinema all look at the same moment. In the program, one after another.
>
> | The picture suggests | What is true |
> |---|---|
> | the film can be rewound | not needed: each round begins anew |
> | everybody finishes after the same number of showings | ranges can differ by 1 in the number of rounds; finished queries do not sit in any bucket |
> | a scene may come and disappear again | then binary search is wrong; the property must remain once it holds |
> | the number of viewers decides the cost | the number of steps `m` counts in each round, even with a single query |

### Mistakes and misconceptions

> [!watch] Not resetting the structure
> In round 2 all edges of round 1 are still united. Every pair counts as connected already at step 0, and all answers fall to the smallest value. Begin each round with single groups.

> [!watch] "Never" without a value of its own
> With `hi = m`, a pair that is never connected would get the answer `m`.

> [!watch] The test before the step
> At `mid`, `mid` steps must have been carried out. Testing before the step gives answers too large by one.

> [!watch] Step 0 forgotten
> The pair (2, 2) is connected from the beginning. Its bucket 0 must be tested before the first edge.

> [!watch] A property that goes back and forth
> "When is the number of groups even for the first time?" With 4 vertices it is even, odd, even, odd. One look at the middle does not tell on which side the answer lies. The method needs a property that never changes back once it is true.

> [!watch] Sorting in every round
> In each of the 17 rounds, sorting 100,000 queries costs another 17 steps for each. That is not wrong, but several times slower. The `mid` values are small whole numbers: put the queries into buckets, one for each step.

> [!watch] Resetting the structure for each query
> An array of 10^5 entries that is reset for each of 10^5 queries costs 10^10. The idea of the method is that all queries of a round share **one** pass. Reset once at the beginning of a round.

### Check yourself

**1. Compute by hand.** `m = 10^5`. How many rounds at most?

<details class="answer">
<summary>Answer</summary>

17, since `2^17 = 131,072 ≥ 100,002`.

</details>

**2. Compute by hand.** For the edges 1-2, 2-3, 1-3: when are 1 and 3 connected?

<details class="answer">
<summary>Answer</summary>

After step 2. The third edge changes nothing.

</details>

**3. Predict.** What happens if all queries have the same answer?

<details class="answer">
<summary>Answer</summary>

All are in the same bucket in each round. The cost is as for one query plus the tests.

</details>

**4. True or false.** With `q = 1`, the method is the usual binary search.

<details class="answer">
<summary>Answer</summary>

True. In each round there is one test, and the structure is built up once for it. With one question there is nobody to share this work with, so nothing is saved.

</details>

**5. Find the bug.** A program sets `lo = mid` if the property does not hold.

<details class="answer">
<summary>Answer</summary>

For `hi = lo + 1` it is `mid = lo`, and the range never gets smaller: an endless loop.

</details>

**6. What changes if.** the **last** moment is asked at which two vertices are still connected, while edges are removed?

<details class="answer">
<summary>Answer</summary>

The property "still connected" is monotonic too, in the other direction. Either turn the time around ([[DS-14.05]]) or exchange the two cases.

</details>

**7. Explain it back.** Why must the queries be known in advance?

<details class="answer">
<summary>Answer</summary>

They have to sit in the buckets before the pass begins. A query that comes later would need a pass of its own.

</details>

### Change one thing

Each query asks for the first moment at which **three** vertices are all connected. Predict the change.

Only the test: `find(a) == find(b) && find(b) == find(c)`. That is the strength of the method: each monotonic condition that can be tested on the state fits in.

### Quick recap

- Many binary searches over the same sequence of steps.
- Per round: bucket by `mid`, one pass from the beginning.
- `lo = 0`, `hi = m + 1` for "never"; first the step, then the test.
- `O((m + q)·log m)` operations of the structure.
- The parameter can be time, value or weight; it must be monotonic.
