## The 60-second version

The stable matching problem gives two equal-sized groups with complete strict preference rankings. A perfect matching pairs each participant with one person on the opposite side. A blocking pair consists of two participants who prefer each other to their assigned partners. A stable matching contains no blocking pair.

Gale–Shapley deferred acceptance produces a stable matching. Free proposers proceed down their preference lists. Receivers temporarily hold the best proposer seen so far and reject other proposals. A rejected proposer continues from the next untried preference. Each possible pair is proposed at most once, giving at most n? proposals.

The receiver ranking should be inverted so two proposers can be compared in constant time. A-proposing deferred acceptance produces the best feasible stable partner for every A participant and the worst feasible stable partner for every B participant. Reversing roles yields the opposite extremal matching. The stable matching is unique if and only if those two outputs agree after converting them to the same orientation.

## Use this when

- Both sides rank potential partners rather than supplying a single additive cost.
- The required outcome is a matching with no mutually preferred alternative pair.
- The problem explicitly requests the proposer-optimal stable matching.
- You need to decide whether the stable matching is unique by comparing both extremal outcomes.

Confirm whether preferences are complete, strict and over equal group sizes. Missing acceptable partners, capacities and ties change the formulation. Deferred acceptance extends to several such variants, but the conditions for perfection and stability must be checked in each one.

## When you're stuck on a problem like this

Start with two proposers wanting the same receiver. If you permanently accept the first proposal, a more preferred later proposal could create a blocking pair. Keep engagements tentative. When the receiver chooses someone better, release the old proposer and put them back into the free queue. Do not reset their preference pointer.

Write preference ranks in both forms. A preference list maps a position to a participant ID. An inverse rank maps a participant ID back to its preference position. Lower positions are better. The two forms have different indexing purposes. Use the original A preference row to locate the next receiver and the inverse B ranking to compare competing proposals.

For a correctness proof, separate termination, perfection and stability. The number of attempts never exceeds n². A free proposer who had tried every receiver would imply every receiver already holds someone, an impossibility with an unmatched proposer and equal group sizes. A hypothetical blocking pair must have proposed earlier, and the receiver's final choice can only be better than the rejected offer.

For extremal optimality, choose the first rejection involving a pair feasible in any stable matching. Look at the proposal the receiver keeps. If that proposer preferred its partner in the assumed stable matching, it would have suffered an earlier rejection of a feasible pair. Therefore it prefers the receiver, creating a blocking pair in that assumed matching. This contradiction proves the first-rejection lemma.

## Cheat card

| Need | Data or operation |
|---|---|
| Next proposal for u | prefA[u][next[u]++] |
| Compare offers at v | rankB[v][u] < rankB[v][old] |
| Release displaced proposer | Clear mate and enqueue |
| Check assignment | Validate permutation and scan blocking pairs |
| A-optimal matching | Deferred acceptance with A proposing |
| B-optimal matching | Deferred acceptance with B proposing |
| Unique stable matching | Compare both results in the same orientation |

Every complete strict instance has at least one stable perfect matching. Multiple stable matchings can exist. The difference between the two proposing orientations matters for an optimality requirement. The algorithm does not minimise the sum of preference ranks across both groups.

### Book shelf

Kleinberg and Tardos introduce the problem, termination and stability, the first rejection lemma and both sides' extremal outcomes. Erickson presents deferred acceptance, including the historical Boston Pool formulation and the proof of correctness. CLRS discusses stable matching after bipartite matching and gives both optimality properties and implementation questions. MCS develops the invariants, existence proof, and best and worst feasible partner results.

### Choosing a reliable check

A stable matching checker has two separate jobs. First it checks that the vector really represents a perfect assignment. There must be exactly one listed receiver for each proposer, every ID must be in range, and no receiver can occur twice. Build the inverse matching only after validating those IDs. Otherwise an invalid assignment could lead to an out-of-bounds array access, or hide a duplicated partner.

Next it checks stability by looking at every possible proposer–receiver pair. For a pair that would improve the proposer's rank, inspect the receiver's current partner and compare the receiver's ranks. Reject the matching if both preferences improve. A participant who merely wants a different assignment does not by itself invalidate a stable matching. This test requires at most n squared comparisons after the two inverse preference tables have been built.

Optimality needs a stronger oracle than stability alone. On small random instances, enumerate all perfect matchings and keep only those that satisfy the blocking-pair test. For each proposer, find its most preferred partner appearing in any of these stable matchings. The reference output must simultaneously attain all those best ranks. Repeat the same test with the groups exchanged if checking the receiver's optimal outcome.

For the uniqueness task, compare the two extreme matchings after mapping both into the same A-to-B direction. If a three-person matching is a cyclic permutation, its inverse can differ from itself even though it represents the very same pairs with roles switched. That makes a useful test for orientation mistakes. The extreme matching comparison is valid even if there are other stable matchings beyond the two returned by deferred acceptance. It distinguishes exactly one solution from more than one; it does not count the solutions.

### Before practice

For small instances enumerate every permutation, check whether it is stable, and compare the algorithm against the best feasible rank for each proposer. In the verifier, reject repeated or out-of-range IDs before constructing an inverse matching. A two-person instance with competing preferences can have two stable matchings; include such an example for the uniqueness task. Also test the single-participant case and a large instance in which both sides rank their corresponding partners first.

### Practice assignment

#### Task 01: Proposer-optimal placement

Read n and 2n preference permutations, first A then B. Output the A-optimal stable matching.

**Constraints.** 1 ≤ n ≤ 500. Each row is a permutation of 0..n-1 in decreasing preference.

**Output.** n receiver IDs, in A participant order.

**Sample input**

```input
3
0 1 2
0 2 1
1 0 2
1 0 2
0 2 1
2 1 0

```

**Sample output**

```output
1 0 2
```

The sample has competing first proposals, so some participants must resume after rejection.

<details class="spoiler">
<summary>A hint for task 01</summary>

Store inverse receiver ranks, held proposals and the next untried position.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
2
0 1
1 0
1 0
0 1

```

```output
0 1
```

```input
1
0
0

```

```output
0
```

```input
2
0 1
0 1
1 0
1 0

```

```output
1 0
```

```input
2
0 1
0 1
1 0
1 0

```

```output
1 0
```

</details>

<details class="spoiler">
<summary>Task 02: Check a placement</summary>

Read n and the two preference matrices, then n proposed receiver IDs. Decide whether this assignment is a stable perfect matching.

**Constraints.** 1 ≤ n ≤ 500. Preferences are complete strict permutations. The proposed IDs may be -1 or n, or repeat.

**Output.** YES if it is a stable perfect matching, otherwise NO.

**Sample input**

```input
3
0 1 2
0 2 1
1 0 2
1 0 2
0 2 1
2 1 0
1 0 2

```

**Sample output**

```output
YES
```

Check all IDs and uniqueness before checking mutually preferred unmatched pairs.

<details class="spoiler">
<summary>A hint for task 02</summary>

Construct the inverse matching, then use both inverse rankings.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
2
0 1
1 0
1 0
0 1
1 0

```

```output
YES
```

```input
1
0
0
0

```

```output
YES
```

```input
2
0 1
0 1
1 0
1 0
0 1

```

```output
NO
```

```input
2
0 1
0 1
1 0
1 0
0 0

```

```output
NO
```

</details>

</details>

<details class="spoiler">
<summary>Task 03: Is stable matching unique?</summary>

Read n and both complete preference matrices. Determine if exactly one stable perfect matching exists.

**Constraints.** 1 ≤ n ≤ 500. Each row lists every opposite-side ID exactly once.

**Output.** YES if the stable perfect matching is unique, otherwise NO.

**Sample input**

```input
3
0 1 2
0 2 1
1 0 2
1 0 2
0 2 1
2 1 0

```

**Sample output**

```output
YES
```

There may be two stable assignments even with only two participants per side.

<details class="spoiler">
<summary>A hint for task 03</summary>

Compute both extremal matchings and invert the B-to-A vector.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
2
0 1
1 0
1 0
0 1

```

```output
NO
```

```input
1
0
0

```

```output
YES
```

```input
2
0 1
0 1
1 0
1 0

```

```output
YES
```

```input
2
0 1
0 1
1 0
1 0

```

```output
YES
```

</details>

</details>

### Where to return if you get stuck

Return to the deferred-acceptance trace and first-rejection lemma.

Return to the definition of a blocking pair and the verifier.

Return to the proposer-optimal and receiver-pessimal proofs.
