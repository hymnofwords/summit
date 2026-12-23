---
id: REF-15.001
title: "CLRS beyond contests: parallel, online, B-trees, learning, approximation, RSA"
level: L8
book: CLRS
pages: [1, 1]
---

> [!pause] Not needed for contests
> This card is for curiosity, study and work. No contest up to 2600 asks for it. Nothing else in Learn depends on it, except that RSA appears once more in [[NT-07]].

*Introduction to Algorithms* has several chapters about worlds with other rules. In one, many processors work together. In another, the future is unknown. In a third, data lives on a slow disk. Each world changes what "fast" or "good" means.

> [!picture] One kitchen, five different evenings
> The recipes stay the same, but the rules of the evening change.
>
> | Kitchen | Chapter |
> |---|---|
> | Ten cooks share the work | Parallel algorithms |
> | Guests order one by one, and you must start at once | Online algorithms |
> | The store room is in the cellar, each walk takes minutes | B-trees |
> | You taste, adjust the salt, taste again | Machine learning |
> | A meal that is nearly as good, but ready in time | Approximation |

### Fork and join: work and span

A program may say "do these two halves at the same time" (fork) and "wait for both" (join). Two numbers describe it. The **work** is the total number of steps, as if one processor did everything. The **span** is the longest chain of steps that must wait for each other. With `P` processors the time is at least `work / P` and at least the span. A simple scheduler that never leaves a processor idle without need stays below `work / P + span`.

**Worked example.** Add up `n = 1024` numbers by halving. The work is 1023 additions. The span is 10, because 1024 can be halved ten times and each level waits only for the one below. With 8 processors the time is at most `1023/8 + 10 ≈ 138` steps instead of 1023. With a million processors it still needs 10. For merge sort with a normal merge, the last merge alone takes `n` steps in a row. So its span is about `2n`, and even many processors speed it up only by a factor of about `(log n)/2`. The cure is a merge that is parallel too.

The great danger is a **race**: two threads read `x = 5`, both add 1, both write 6. One addition is lost. Results that should be joined belong in separate variables first.

### Online: deciding without knowing the future

An online algorithm must answer each request before it sees the next. You compare it with someone who knew everything. If it never costs more than `c` times as much, it is **`c`-competitive**.

**Worked example: skis.** Renting costs 1 per day, buying costs `B = 10`. You do not know how often you will ski. Rule: rent 9 times, buy on day 10. If you ski 9 days or fewer, you paid the best price. If you ski longer, you paid `9 + 10 = 19`, and the best would have been 10. So the rule is 1.9-competitive, in general `2 − 1/B`. Buying at once can be 10 times too expensive, never buying has no limit at all.

Two more results: a list in which each requested element moves to the front costs at most 4 times the best possible in CLRS's model. And a cache with `k` places that throws out the page unused for longest is `k`-competitive. No fixed rule without chance can do better.

### B-trees: when each step costs a walk to the cellar

Reading from a disk takes thousands of times longer than calculating. So one node should fill one disk block and hold many keys. In a B-tree with **minimum degree** `t`, every node except the root holds between `t − 1` and `2t − 1` keys, and all leaves lie at the same depth.

**Worked example.** With 1,000 keys per node each node has 1,001 children. Three levels hold `1,000 · (1 + 1,001 + 1,001²) = 1,003,003,000` keys. If the root stays in memory, any of a billion keys is found with two disk reads. A binary tree would need about 30.

Insertion never goes down into a full node: a full node on the way is split first, and its middle key moves up. With `t = 2`, the full node `[10, 20, 30]` becomes `20` above `[10]` and `[30]`. If the root splits, the tree grows **at the top**. That is why all leaves stay at the same depth. Nearly every database index works this way.

### Learning from data: three small machines

**Following advisers (multiplicative weights).** Several advisers predict yes or no each day. Start with weight 1 for each. Go with the heavier side. Afterwards, halve the weight of everyone who was wrong. If the best adviser made `m` mistakes, you make at most about `2.41 · (m + log₂ n)`.

Try it with three advisers over four days. Truth: no, no, yes, yes. A says 1, 1, 0, 1; B says 1, 0, 1, 1; C says 0, 0, 1, 0. Day 1: weight 2 for yes, wrong; A and B drop to ½. Day 2: only A says yes, so you say no, right; A drops to ¼. Day 3: B and C say yes, right; A drops to ⅛. Day 4: A and B say yes with ⅝, but C says no with 1. You are wrong a second time. The best adviser (B) made one mistake.

**k-means.** Sort points into `k` groups: assign each to the nearest centre, move each centre to the average of its group, repeat. Points 1, 2, 9, 10 with centres 1 and 2: groups `{1}` and `{2, 9, 10}`, new centres 1 and 7; then `{1, 2}` and `{9, 10}`, centres 1.5 and 9.5; nothing changes any more. The result depends on the start and need not be the best.

**Gradient descent.** Walk downhill in small steps. For `f(x) = (x − 3)²` the slope is `2(x − 3)`. From 0 with step size 0.1 you get 0.6, then 1.08, 1.464, 1.7712, and so on towards 3. With step size 1 you jump between 0 and 6 for ever.

### Approximation: nearly best, with a guarantee

For hard problems one can often prove "never more than `ρ` times the best". `ρ` is the **approximation ratio**.

| Problem | Simple method | Guarantee |
| --- | --- | --- |
| Vertex cover | take both ends of an untouched edge | 2 |
| Round trip with triangle inequality | walk round a spanning tree | 2 |
| Set cover | always the set with most new elements | about `ln n` |
| MAX-3-SAT | toss a coin for each variable | on average ⅞ of the rules hold |
| Subset sum | round the sums, keep few of them | `1 + ε` for any `ε` you like |

Why 2 for the vertex cover? The chosen edges have no common ends. The best cover needs one end of each of them, so at least as many vertices as there are edges. You took two for each.

### Hashing without lists, and faster than log

**Open addressing** stores everything in the table itself. If a place is taken, look at the next according to a fixed rule. With a load of `α`, an unsuccessful search looks at about `1/(1 − α)` places: 2 at half full, 10 at 90 percent. Deleted places need a marker, otherwise later searches stop too early.

**Cuckoo hashing** gives each key two possible places. If both are taken, the new key throws one out, and that key moves to its other place. A look-up never needs more than two looks. If the moves go round in a circle, choose new hash functions.

A **van Emde Boas tree** stores numbers below `u` and finds the next larger one in `O(log log u)`. For `u = 2³²` that is about 5 steps. It splits a number into a high and a low half and works recursively on only one half.

### RSA: a lock that everyone may close

Choose primes `p = 61`, `q = 53`. Then `n = 3233` and `φ = 60 · 52 = 3120`. Choose `e = 17`, which shares no factor with 3120. Its inverse modulo 3120 is `d = 2753`. Public: `(3233, 17)`. Secret: `d`.

To send 65, compute `65¹⁷ mod 3233 = 2790`. The receiver computes `2790²⁷⁵³ mod 3233 = 65`. It works because of Euler's theorem ([[NT-04.05]]): `e·d` leaves remainder 1 modulo `φ`. Whoever can factor `n` finds `φ` and with it `d`. For 3233 that takes no time; for numbers with 600 digits nobody knows how. Real systems also add random padding, because the same message would otherwise always look the same.

**1. Understanding.** Why can a B-tree not grow at the leaves?

<details class="answer">
<summary>Answer</summary>

A new level under one leaf would make this path longer than the others. By splitting upwards, all paths grow at the same moment, when the root splits.

</details>

**2. Transfer.** Merge sort on 16 processors is only 5 times faster. What is to blame?

<details class="answer">
<summary>Answer</summary>

The span. The last merge runs through all `n` elements in one thread. As long as this stays, more processors hardly help.

</details>

> [!watch] Using RSA from this page for real secrets
> The page shows the idea, not a safe product. Real encryption needs padding, protected keys and tested libraries.
