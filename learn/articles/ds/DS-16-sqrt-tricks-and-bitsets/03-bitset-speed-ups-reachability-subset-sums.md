---
id: DS-16.03
title: "Bitset speed-ups (reachability, subset sums)"
level: L6
hard: true
prereqs: [DS-16.02, BITS-03.04]
cues: ["bitset speed-up", "transitive closure", "reachability many pairs", "bounded subset sum", "reconstruct a subset"]
---

> [!story] The island ferries
> A ferry company runs one-way routes between 4,000 islands, and no route ever leads back to where it started. Staff ask, for every island, how many islands it can reach.
>
> A search from each island costs 4,000 searches, each over all routes. With 20,000 routes that is about 10^8 steps, and the number grows with the square of the company.

A **bitset** stores yes-or-no values in machine words, 64 to a word. One operation on a word handles 64 islands at once. You met the basics in [[BITS-03.04]] and subset sums in one line in DP-10.07. This lesson adds three things: whole reachability tables, pairs of questions with tight memory, and subset sums with limited copies and a recipe.

### The picture: a punch card per island

> [!picture] Stacked punch cards
> Each island owns a card with one hole per island. A hole is punched if this island can reach that one. An island's card is its own hole plus the cards of the islands one ferry away, stacked together: a hole that shows in any card shows in the stack.
>
> | With cards | In the program |
> |---|---|
> | a card | `bitset row[v]` |
> | punching your own hole | `row[v][v] = 1` |
> | stacking two cards | `row[v] \|= row[w]` |
> | counting holes | `row[v].count()` |
> | islands handled from the far end first | reverse topological order |

**Where the picture breaks.** Real cards need a full stack each time. A word operation merges 64 holes in one go, which paper cannot do.

![A five-vertex graph and the bit row of each vertex, each row the OR of its children's rows.](img/03.svg)

### The idea in plain words

The islands reachable from v are v itself and everything reachable from the islands one step away. Handle islands so that all neighbours are finished first. Then each island is a few OR operations.

### A first worked example

The routes are A to B, A to C, B to D, C to D and D to E. An island is handled only after everything it points to.

> [!pause] Predict the row of A
> Which islands can A reach?
>
> <details class="answer">
> <summary>All of them</summary>
>
> A reaches B and C directly, then D through either, then E.
>
> </details>

{{trace: DS-16/03.trace.md}}

The first table is the merging. D is reached from B and from C, but the OR counts it once. Adding the two counts would give the wrong total, because it would count D and E twice. This is why the number of reachable islands cannot be computed with a plain sum of numbers.

### The precise version

{{code: DS-16/closure.hpp region=closure}}

The order comes from Kahn's algorithm: repeatedly take an island that no unhandled route points to. Walking that order backwards means children first.

{{code: DS-16/reach.hpp region=order}}

### Why it works

> [!why] One sentence
> When v is handled, every row it needs is already complete.

**What is being proved.** `row[v]` has bit `x` set exactly when some route leads from v to x.

**Induction on the reverse order.** The base case is an island with no routes out: its row is itself. For the step, suppose every island w that v points to has a complete row. A route from v to x is either empty (x = v) or starts with a route to some w and continues from w to x. The row holds v by the first assignment and holds x by the OR for that w. Nothing else is added.

**Why the graph must have no cycles.** With a cycle, no island in it can be handled first. Kahn's order then leaves those islands out. The program prints no error and gives wrong answers, as the mistake list shows. Condense each strongly connected component to one vertex first (GR-07).

### What it costs

Each route costs one OR of `n / 64` words, so the total is `O(nm / 64)`. Memory is `n²` bits. Laaksonen reports about 1.25 GB for this method at 10^5 vertices, in [[book:GCP:128|GCP §8.1.3 (p. 118)]]. For 5,000 vertices it is about 3 MB.

### Many pairs, little memory

Suppose you only need answers to many questions "can s reach t?", and the graph is too big for `n²` bits. Turn the card around. Give each vertex one 64-bit word. Choose 64 questions, drop token `i` on the start of question `i`, and push every word along the routes in topological order. At the end, question `i` is true when token `i` sits on its target.

{{code: DS-16/reach.hpp region=batches}}

This costs `O((q / 64)(n + m))` time and `O(n + m)` memory. For 10^5 vertices, 2·10^5 routes and 10^5 questions that is about 5·10^8 word steps: feasible but not free.

> [!pause] Why 64 questions, not 64 vertices?
> <details class="answer">
> <summary>Tokens are cheap</summary>
>
> A word only needs to carry 64 separate facts. Those can be 64 different sources, so each sweep answers 64 questions.
>
> </details>

### Graphs with cycles

If two islands can reach each other, they have the same card. Put each such group together first. A group is a **strongly connected component**, found by the methods of GR-07. The groups form a graph without cycles, so the closure above applies to it.

Then the count for an island is the total **size** of the groups marked in its group's card. A plain `count()` would count groups, not islands. You need a loop over the set bits, or one bit per island in a group's card. The second choice is easy: set the bit of every member, not only the group's own bit.

### What the batch method gives up

The batch method answers only the pairs you ask. It cannot report how many vertices each vertex reaches without one question per pair. It also needs all questions before it starts. In return it needs almost no memory. Choose by the question: all counts and small `n` means rows; chosen pairs and large `n` means tokens.

### Subset sums with limited copies

You have `c` stamps of value `w` for several kinds. Which totals can you make? The row of switches from DP-10.07 handles one stamp per pass. Many copies make that slow.

> [!picture] Bags of coins
> Instead of handing over coins one at a time, pack each kind into bags of 1, 2, 4, 8 and a leftover bag. Any number of coins from 0 to `c` is some selection of bags.
>
> | With bags | In the program |
> |---|---|
> | the kind of coin | value `w` |
> | a bag of `k` coins | a bundle of weight `wk` |
> | taking or leaving a bag | one shift-and-OR |
> | the leftover bag | the remainder after 1, 2, 4, ... |

**Where the picture breaks.** Bags let you make each count in more than one way. That is fine for "can it be done?" and wrong for counting the number of ways.

**Why the bags cover 0 to c.** Sizes 1, 2, ..., 2^(k-1) make every count from 0 to `2^k - 1`. The leftover `x = c - 2^k + 1` is at most `2^k`. Counts from `x` to `x + 2^k - 1 = c` use the leftover bag. The two ranges overlap or touch because `x <= 2^k`. So every count up to `c` is reachable and none above it.

{{code: DS-16/sums.hpp region=split}}

### Getting the recipe back

A yes-or-no row cannot tell you which coins to use. Remember, for each total, the **first** bundle that reached it. The bits that are new after a bundle are `shifted & ~old`. GCC gives `_Find_first` and `_Find_next` to jump between set bits. They are not part of the C++ standard.

{{code: DS-16/sums.hpp region=best}}

**Why the recipe never reuses a bundle.** Total `s` was first reached by bundle `b` from total `s - weight`. That smaller total was reachable **before** bundle `b`, so it was first reached by an earlier bundle. Walking back, the bundle numbers strictly fall.

### A second worked example

Stamps: three of value 5 and two of value 7, target 30. The second trace table shows the bundles. The final row lists every total up to 30.

With 3 copies of 5 the bundles are 1 and 2 copies: values 5 and 10. The two sevens become two single bundles. The largest total in the list is 29, from 5·3 + 7·2.

### Example problem E1: two delivery vans

> A warehouse has parcels in `k` kinds, with a weight and a number of copies for each. Split all parcels between two vans so the weights differ as little as possible.

**Observation.** If one van gets total `s`, the other gets `all - s`, and the difference is `all - 2s`. So make `s` as large as possible but not above `all / 2`. That is the subset-sum question with target `all / 2`.

**Count.** With `k = 100` kinds and 10^4 copies each, there are about 1,400 bundles. The row has 100,001 bits, about 1,563 words. The work is about 2·10^6 word operations.

**Check.** Parcels of weight 3 (one) and 5 (one) total 8. Half is 4, the best reachable total at most 4 is 3, and the difference is 2.

### A third example: checking a recipe by hand

Take the stamps again: three of 5 and two of 7, target 30. The best total is 29. The program records `first[29]` as the second single seven. That bundle weighs 7, so it moves back to total 22. There `first[22]` is the first seven. Another 7 goes, leaving 15. Total 15 was first reached by the bundle of two fives, weight 10, which moves to 5. Total 5 was first reached by the single five.

So the recipe is two sevens and three fives: `14 + 15 = 29`. Each bundle appeared once, and the numbers fell at every step.

The program checks its own recipe in a test run: the used copies must not pass the stock, and their sum must equal the reported total. A check like that costs one loop and finds a wrong parent array quickly.

### Where the picture breaks

A bitset records **possible**, never **how many** or **cheapest**. Counting subsets needs numbers, and the word trick disappears. Negative weights need an offset. Also the row's length must be fixed when you compile, which is why `LIMIT` is a constant.

### Mistakes and misconceptions

> [!watch] Handling parents before their children
> On routes 1 to 2, 2 to 3 and 1 to 3, the counts must be 3, 2, 1. In topological order they became 1, 1, 1.

> [!watch] Forgetting your own bit
> "How many rooms can you reach from `v`?" usually counts `v` itself. Without `row[v][v] = 1` a room without a door out reports 0, and, worse, its predecessors do not learn of it either. On the example graph all counts come out as 0. Set the bit before you unite the rows.

> [!watch] Running it on a graph with a cycle
> Routes 1 to 2, 2 to 3 and 3 to 2, asking 1 to 3. The answer is yes, with counts 3, 2, 2. The program printed no, and 1, 0, 0.

> [!watch] Using one coin per kind
> Three fives and target 20: the best total is 15. One bundle of a single coin gives 5.

> [!watch] Doubling without capping the leftover
> Four fives packed as 1, 2, 4 allow seven coins. The demo reported best 35 instead of 20.

> [!watch] Recording the last bundle, not the first
> With two single fives and target 10, overwriting the record lets the same bag be used twice. The demo printed the recipe 0 and 2 instead of 1 and 1.

> [!watch] A row that is too short
> The target is 5,000, and the `bitset` has 4,096 places. Everything above falls out while shifting, without a message. The program says "impossible". Choose the size from the largest target in the statement, plus 1.

### Check yourself

**1. Compute.** Into which bundles do 13 copies go?

<details class="answer">
<summary>Powers then the rest</summary>

1, 2, 4 and then 6. After `1 + 2 + 4 = 7` copies, 6 are left, fewer than the next 8. With these four bundles every number from 0 to 13 can be built.

</details>

**2. True or false.** The count of reachable vertices is the sum of the children's counts plus one.

<details class="answer">
<summary>Shared descendants</summary>

False. Children may share descendants. Use the OR of the rows.

</details>

**3. Predict.** What is `0101 | (0101 << 2)` for a four-bit row?

<details class="answer">
<summary>Shift then merge</summary>

`0101 << 2` is `0100` after dropping the overflow, so the result is `0101`.

</details>

**4. What changes if** the graph has cycles?

<details class="answer">
<summary>Condense first</summary>

Group each strongly connected component into one vertex, then run the same method and expand the counts by component size.

</details>

**5. Find the bug.** A recipe reader subtracts the bundle weight but adds only one coin.

<details class="answer">
<summary>Pieces</summary>

A bundle stands for several coins. Add its `pieces` to the kind.

</details>

**6. Which technique?** 4,000 vertices, ask how many vertices each one reaches.

<details class="answer">
<summary>Rows</summary>

A bitset for each vertex, filled in reverse topological order: a row takes over the rows of its successors.

</details>

**7. Explain it back.** Why does the batched method need little memory?

<details class="answer">
<summary>One word each</summary>

It keeps one 64-bit word per vertex and reuses it for each batch of 64 questions.

</details>

**Change one thing.** Ask whether a route from s to t passes through a given island u. Ask two reachability questions, s to u and u to t. Task 3 of the assignment does this.

### Book shelf for this lesson

[[book:GCP:128|GCP §8.1 (pp. 115–119)]] covers bit-parallel methods, including reachability. [[book:ARN:35|Matters Computational §1.9 (p. 23)]] treats a word as a set. [[book:ARN:176|§4.6 (p. 164)]] describes a bit-array class.
