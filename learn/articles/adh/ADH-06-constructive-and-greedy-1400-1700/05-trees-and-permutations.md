---
id: ADH-06.05
title: "Trees and permutations"
level: L4
hard: false
prereqs: [ADH-06.04]
cues: ["trees and permutations"]
---

> [!story]
> A county council plans paths between n hamlets. Each hamlet states how many paths it wants. The paths must connect everyone and no loop of paths may exist. Build such a network, or say it cannot be done.
>
> You could try attaching paths one by one and undo when stuck. With 200,000 hamlets that will not finish. Instead, ask what every tree must satisfy, and then find a shape that meets any request passing that test.

A **tree** is a connected graph with no loop. A tree on n vertices has exactly n − 1 edges, as shown in [[TR-01.01]].

### The picture

> [!picture] A string of party lights with pendants
> Picture one straight cable with a few lamps on it, and short strings hanging from them ending in single bulbs. Lamps that need many connections sit on the cable. Lamps that want only one connection hang as pendants.
>
> | On the cable | In the tree |
> |---|---|
> | a lamp on the main cable | a vertex with degree at least 2 |
> | the cable itself | a path through those vertices |
> | a pendant bulb | a leaf, degree 1 |
> | sockets left on a lamp | wanted degree minus path edges used |
> | every bulb connected | the tree is complete |
>
> **Where the picture breaks:** real strings have fixed lengths and may tangle. A tree has no geometry at all. Only who is joined to whom matters.

![A path through hamlets 2, 4 and 6 with the dead-end hamlets hanging from it.](img/05.svg)

### The idea in plain words

Count first. A tree has n − 1 paths and every path has two ends, so the wanted numbers must add to 2(n − 1), and each must be at least 1. If both hold, put all hamlets that want two or more paths in a row, then hang the single-path hamlets from their spare sockets. The numbers always come out exactly.

### A tiny example by hand

Eight hamlets want 1, 3, 1, 4, 1, 2, 1 and 1 paths. The sum is 14, which is 2 × 7. Hamlets 2, 4 and 6 want two or more. Chain them: 2 to 4 to 6. How many spare sockets does each have now?

{{trace: ADH-06/05.trace.md}}

Hamlet 2 had one path used and needs two more. Hamlet 4 used two and needs two more. Hamlet 6 used one and needs one more. That is five sockets for five leaves: 1, 3, 5, 7 and 8. They match exactly, and this was not luck.

### The precise method

1. If n = 1, the answer is yes only when the wanted number is 0.
2. If any hamlet wants 0 paths, or the total is not 2(n − 1), answer no.
3. Let S be the hamlets wanting two or more, and L those wanting one.
4. If S is empty, then n = 2; join the two hamlets.
5. Otherwise join S in a path, then give each vertex of S leaves until it has its number.

### Why it works

> [!why] Count the spare sockets
> The sum condition is exactly what makes the number of spare sockets equal the number of leaves.

Let k be the size of S. The path inside S uses 2(k − 1) socket ends. The sockets left over are the sum of S's degrees minus 2(k − 1). The total of all degrees is 2n − 2, and the leaves account for |L| = n − k of them. So S's degrees add to 2n − 2 − (n − k) = n + k − 2. Spare sockets are n + k − 2 − 2k + 2 = n − k. That is the number of leaves.

Each vertex of S needs at least 0 more leaves, because its degree is at least 2 and the path uses at most 2 of its sockets. The result is connected, has n − 1 edges, and so has no loop.

A different proof peels a leaf: in any valid list there is a 1 and there is a vertex of degree at least 2. Remove the leaf, lower that neighbour by one, solve the smaller list, and add the leaf back. The sum condition still holds for n − 1 vertices. That is induction, and it also shows the answer is yes exactly when the counting test passes.

### What it costs

Both programs take O(n) or O(n log n) time and O(n) memory. The degree total can reach about 2 · 10^10 for bad input with 200,000 values of 10^5, so add them in `long long`.

### The code

{{code: ADH-06/05.teach.cpp region=solve}}

{{code: ADH-06/05.teach.cpp region=main}}

The compact program uses a different shape. It sorts by wanted degree, and lets each vertex, in order, adopt the next unused vertices as children. The sorting guarantees the next vertex is always one that already has a parent.

{{code: ADH-06/05.contest.cpp region=solve}}

Because the two programs print different trees, a checker tests each: n − 1 paths, no loop (using a union-find, see [[GR-08.01]] if you know it) and each hamlet has its number. A list of every possible tree on up to seven vertices confirms when no tree exists.

### Example problem E1: a permutation with exactly k inversions

A **permutation** of 1 to n is an ordering of those numbers. An **inversion** is a pair in the wrong order. Print a permutation with exactly k inversions.

**Count first.** The sorted list has 0 and the reversed list has n(n − 1)/2. Nothing else is possible, so k must lie between them.

**Build from the front.** Choose the first element. If you take the i-th smallest remaining number (counting from 0), it forms exactly i inversions with what follows, because i smaller numbers are still to come. So take i = min(k, m − 1), where m numbers remain, subtract it from k, and continue.

For n = 5 and k = 6: the first choice is i = 4, the number 5, leaving k = 2. Then i = 2 among 1, 2, 3, 4 gives 3, and k = 0. The rest go in order. The result is 5, 3, 1, 2, 4, which has 6 inversions.

Why does k always reach 0? The largest inversions available for the remaining m numbers is m(m − 1)/2. Taking min(k, m − 1) keeps k no greater than (m − 1)(m − 2)/2 for the next step: if k was at least m − 1, subtracting m − 1 from at most m(m − 1)/2 gives exactly that bound; if not, k becomes 0.

### Example problem E2: every step is a smaller instance

Constructions on trees and permutations share one habit. You remove one element and the rest is a smaller problem of the same kind. In the tree, you remove a leaf. In the permutation, you remove the first element and relabel the others. In [[ADH-06.01]] you removed the last person. Look for the element whose removal leaves no trace.

For a permutation, a cycle view also helps. Follow i to p[i] until you return. Swapping two positions in one cycle splits it, and swapping positions in different cycles merges them. So the fewest swaps to sort is n minus the number of cycles. That single fact solves many "make it sorted" constructions.

### Example problem E3: sort with the fewest swaps

Sort the permutation 3, 1, 2, 5, 4, 6 by swapping any two positions, using as few swaps as possible, and print them.

**Draw it.** Point position i to the value sitting there: 1 to 3, 3 to 2, 2 to 1. That closes a loop of three. Positions 4 and 5 form a loop of two, and 6 points to itself. The loops are the **cycles**.

**Lower bound.** A sorted list has six cycles, one per position. One swap changes the number of cycles by exactly one, up or down. We start with three cycles, so at least 6 − 3 = 3 swaps are needed.

**Construction.** Take any position whose value is wrong and swap that value into its home. The home is now correct, forming its own cycle, so the count rises by one. Repeat until there are six cycles. That is exactly three swaps here, meeting the bound.

This is the same two-part proof as for the skyline strokes in the next section: a quantity that any step can improve by at most one, and a method that improves it by one every time.

> [!pause] Why does swapping two positions change the cycle count by exactly one?
>
> <details class="answer">
> <summary>Split or merge</summary>
>
> Two positions in the same cycle split it into two. Two positions in different cycles merge them into one. There is no third case.
>
> </details>

### Worked example: neighbours that are never close

Arrange 1 to n so that neighbours never differ by exactly 1. Pictures of small cases help. For n = 2 and n = 3 it is impossible. In the case of 3, the 2 clashes with both other numbers, and it must stand beside at least one.

For n = 4 there is 2 4 1 3. Look at its shape: first the even numbers, then the odd ones. Within each group the steps are 2. At the seam a large even number meets 1. So the construction works for every n ≥ 4: for 5 it is 2 4 1 3 5.

The seam is the only place that needs a check. Most constructions have just one such place. Find it first.

### Where the picture breaks

The pendant picture suggests that the order of the cable does not matter, and here it does not. If the statement asks for the smallest possible longest path, you should not use a long cable; you should put the biggest lamps near the middle. The counting test decides existence only. Extra wishes need a different shape.

### Mistakes and misconceptions

> [!watch] Forgetting `n = 1`
> A single hamlet needs 0 paths, and 0 is the right sum `2 · (1 - 1)`. The rule "every number is at least 1" rejects it, and you print "impossible". Treat `n = 1` before the general test: the number must be 0.

> [!watch] Checking only the sum
> The list 0, 2, 2, 2 adds to 6, but the hamlet wanting 0 can never be reached.

> [!watch] Using the wrong total
> The sum is 2(n − 1), not n − 1. Each edge is counted at both ends.

> [!watch] Closing the chain to a loop
> After chaining the hamlets 2, 4, 6 you may also join 6 to 2 "to use up sockets". Then there is a cycle, and with `n - 1` paths some hamlet stays unconnected. A chain of `k` hamlets has `k - 1` paths. Only single-path hamlets are hung on after that.

> [!watch] Overflow in the total
> Wishes up to 10^9 for 200,000 hamlets add up to 2 · 10^14. In `int` the wrapped sum may by chance equal `2(n - 1)`, and an impossible input passes. Add in `long long`.

> [!watch] Equating exchanges and inversions
> In `4 2 3 1` you exchange the first and the last: one move. The number of inversions falls from 5 to 0. Only the exchange of **neighbours** changes it by exactly 1. So "inversions = moves" holds only there.

> [!watch] Giving every hamlet in the chain the same number of spare sockets
> A hamlet at the end of the chain has used one socket, one in the middle two. With wishes 3, 4, 2 the spare sockets are 2, 2, 1, five in all, as many as there are single-path hamlets. If you subtract 2 everywhere, only 3 remain, and two hamlets are left over.

### Check yourself

**1. Can four hamlets want 1, 1, 1 and 3?**

<details class="answer">
<summary>Sum the list</summary>

Yes. The sum is 6 and it is a star.

</details>

**2. Why can't they want 2, 2, 2, 2?**

<details class="answer">
<summary>Count paths</summary>

The sum is 8, which would mean four paths, one more than a tree can have.

</details>

**3. How many leaves must a tree with degrees 3, 3 and the rest 1 have?**

<details class="answer">
<summary>Use spare sockets</summary>

Four: with `k` leaves there are `k + 2` hamlets, and the sum `6 + k` must be `2(k + 1)`, so `k = 4`.

</details>

**4. What is the maximum number of inversions of 6 items?**

<details class="answer">
<summary>All pairs</summary>

15, one for each pair: `6 · 5 / 2`. The reversed order has them all.

</details>

**5. What is the fewest swaps to sort 2, 3, 1?**

<details class="answer">
<summary>Cycles</summary>

Three items in one cycle, so 3 − 1 = 2.

</details>

**6. In the leaf-peeling proof, why does a neighbour of degree at least 2 exist?**

<details class="answer">
<summary>Sum argument</summary>

If every degree were 1, the sum would be n, not 2n − 2, unless n = 2.

</details>

### Change one thing

Ask that the longest path in the tree be as long as possible. Sort S in any order and add one leaf to each end of the cable first. Then the path through leaf, all of S, leaf has k + 1 edges, the largest possible, because a path can contain at most two leaves.

Next, you will learn to let a picture do the reasoning: [[ADH-06.06]].
