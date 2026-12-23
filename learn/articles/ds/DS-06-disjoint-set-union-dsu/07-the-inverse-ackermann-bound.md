---
id: DS-06.07
title: "The inverse-Ackermann bound"
level: L4
hard: false
prereqs: [DS-06.06]
cues: ["the inverse-Ackermann bound", "inverse Ackermann", "alpha of n", "Ackermann function", "amortised cost of union find", "nearly constant", "almost constant time", "log star", "iterated logarithm", "union by rank and path compression", "Tarjan bound", "Fredman Saks lower bound", "tight bound", "rollback DSU", "undo union", "no path compression", "persistent history stack", "number of groups at the end", "wasted unions", "amortised versus worst case", "rank blocks"]
---

> [!story] The lift that stops at four floors
> A skyscraper has a lift with a strange rule: the lift can stop at floor 0, 1, 2, 3 or 4, and no other floor. This does not sound like much of a building, until you learn what the floors are. Floor 1 is the number 3. Floor 2 is the number 7. Floor 3 is the number 2047. Floor 4 is a number so large that writing its digits would take more ink than there are atoms in the universe. A visitor who wants to reach the "floor" for a number `n` takes the lift to the first floor that is at least `n`. For every `n` that fits in any machine, the answer is at most 4.

The union-find with union by size (or rank) and path compression is described by the sentence "`m` operations on `n` items take `O(m α(n))` time", where `α` is the **inverse Ackermann function**. This section explains what that means, gives a real proof of a slightly weaker bound, measures the structure, and shows the one place where you must give up compression: the **undo** operation.

### The picture: a staircase with four steps

> [!picture] The staircase of `α`
> The function `α(n)` is a staircase that rises so slowly that it stops at 4 for every number you will ever meet.
>
> | In the skyscraper | In the program analysis |
> |---|---|
> | the floor number | the value of `α(n)` |
> | the first floors are very short | `α(n) = 0, 1, 2, 3` only for `n ≤ 2, 3, 7, 2047` |
> | one more floor needs a tower of towers | `A_4(1)` exceeds `10^600` |
> | a visitor with `n` items rides to the first floor at least `n` | `α(n) = min k` with `A_k(1) ≥ n` |
> | the cost of a ride | the amortised cost of one union-find operation |
> | a ride never needs more than 4 floors | in practice an operation costs about one or two parent links |

![A staircase with five steps. Up to two cities the value is zero, up to three it is one, up to seven it is two, up to two thousand and forty-seven it is three, and for anything larger it is four.](img/levels.svg)

### The idea in plain words

**What has been proved.** Let `n` be the number of items and `m` the number of operations (finds and unites). With only union by size or rank, a find costs `O(log n)`. With only path compression, `m` operations cost `O(m log n)` in total. With **both**, the total cost is `O(m α(n))`, where `α` is the inverse Ackermann function (Tarjan, 1975). This is also optimal: no structure of this kind can do better in general (Fredman and Saks, 1989).

**The Ackermann function in a sentence.** Define `A_0(j) = j + 1`, and `A_k(j)` as "apply `A_{k-1}` to `j` exactly `j + 1` times". Then `A_1(j) = 2j + 1`, `A_2(j)` is about `2^j * j`, and `A_3` is a tower of doublings; every level grows far faster than the one before. The inverse is `α(n) = the smallest k with A_k(1) ≥ n`.

**The numbers.** `A_0(1) = 2`, `A_1(1) = 3`, `A_2(1) = 7`, `A_3(1) = 2047`, and `A_4(1)` is larger than `10^600`. So `α(n) ≤ 4` for every `n` below `10^600`. The run below prints the table.

**The practical meaning.** Treat every find and unite as constant time. The hidden constant is small: about one or two parent links per find on average, as the runs show.

**A simpler bound you can prove.** The proof of `α` is long. A bound that is almost as good, `O(m log* n)`, has a short proof. The iterated logarithm `log* n` is how many times you take `log2` before the number drops to 1 or less. It is at most 5 for `n ≤ 2^65536`. The proof is below.

**Amortised, not worst case.** The bound is on the *total* of many operations. One single find can still follow `log2 n` links (right after a bad sequence of unites). The average over a long sequence is tiny.

**When compression must go.** Path compression rewrites parents in a way that is hard to undo. If a problem needs to **undo** the last union, compression cannot be used. With union by size alone the trees have height at most `log2 n`, so each find costs `O(log n)`. An undo then only has to remember which root was hung under which, and put it back. This is the **rollback** union-find.

**Which variant to pick.**
- Standard problems: union by size plus path compression.
- Only compression (shortest code): often enough in contests, but the worst case is `O(log n)` amortised and recursion may go deep.
- Only union by size: guaranteed `O(log n)` per find, and the only choice if you need rollback.
- Neither: never, unless `n` is tiny.

### A tiny example by hand

**Computing** `α`. `A_0(1) = 2`, `A_1(1) = 3`, `A_2(1) = 7`, `A_3(1) = 2047`.
- `α(5)`: the smallest `k` with `A_k(1) ≥ 5` is `k = 2`, because `A_1(1) = 3 < 5 ≤ 7 = A_2(1)`.
- `α(100) = 3`, since `7 < 100 ≤ 2047`.
- `α(3000) = 4`, since `2047 < 3000`.

**The facts about rank.** A root of rank `r` has a tree of at least `2^r` items. So among `n = 16` items there is at most one root of rank 4, at most two of rank 3 ... in general, at most `n / 2^r` items ever have rank `r`. Ranks never exceed `log2 n`.

**Undo by hand.** Four items. `unite(1, 2)`: sizes 1 and 1, item 2 goes under item 1, history `[(2, 1)]`. `unite(3, 4)`: history `[(2,1), (4,3)]`. `unite(1, 3)`: roots 1 and 3, sizes 2 and 2, root 3 goes under root 1, history gets `(3, 1)`, `size[1] = 4`. Now `undo`: take the last record `(3, 1)`, set `parent[3] = 3`, `size[1] -= size[3]`, giving `size[1] = 2` again. The forest is exactly as before the third unite, because nothing else changed it.

### The precise version

The rollback structure. It has no compression, and the history records one pair per `unite`, even for a unite that did nothing, so that every `undo` matches one `unite`:

{{code: DS-06/snippets.cpp region=rollback}}

The first run measures the average number of parent links followed per `find` in four variants, for a chain of joins and for random joins. The second run prints the Ackermann table and the values of `α`:

{{code: DS-06/variants.run.md}}

{{code: DS-06/alpha.run.md}}

Rules to remember:

1. **Use union by size and path compression together** unless a problem needs undo.
2. **For undo, drop compression** and record every change on a stack.
3. **Record a no-op unite too** (a pair `(0, 0)`), so that the undo count stays aligned.
4. `find` **without compression costs** `O(log n)`; that is the price of undo.
5. **Do not rely on the cost of one operation,** only on the total.
6. **Read big inputs fast.** At `n = 10^6` and `m = 2 * 10^6` the input reading, not the union-find, is the slow part: use `scanf` or a fast reader.

### Why it works

**In one breath.** Ranks grow along every path, there are few items of high rank, and every compression gives an item a parent of strictly higher rank, so an item can be charged for only a few compressions before its parent lands in a much higher rank block.

**Facts about rank** (union by rank, with compression).
1. **Rank grows along a path.** If `x` is not a root, `rank[parent[x]] > rank[x]`.
2. **A root of rank** `r` **has at least** `2^r` **items,** so there are at most `n / 2^r` items of rank `r` in total. Ranks never change for an item that is not a root.
3. **The rank of an item's parent only increases.** A union may hang the item's parent under a higher root, and a compression replaces the parent by an ancestor, which has higher rank than the old parent.

**A proof of the** `log*` **bound.** Define `B(0) = 1` and `B(i) = 2^{B(i-1)}`, so `B(1) = 2`, `B(2) = 4`, `B(3) = 16`, `B(4) = 65536`, and so on. Put an item of rank `r` into **block** `i` if `B(i-1) < r ≤ B(i)`. Every rank up to `log2 n` falls into one of about `log* n` blocks.

Consider one `find` that climbs a path. Split its items into two kinds.
- **Items whose parent is in a higher block, and the last item before the root.** On a path the ranks increase, so the blocks can only go up: there are at most `log* n + 1` such items. Charge them to the find.
- **Items whose parent is in the same block.** Charge them to the item itself. After the find, the item's parent becomes the root, which has higher rank than the old parent (fact 1). So each such charge raises the rank of the item's parent by at least 1. The parent's rank can rise only while it stays in block `i`, which holds `B(i) - B(i-1) < B(i)` ranks. So each item in block `i` can be charged fewer than `B(i)` times.

The number of items in block `i` is at most `sum over r > B(i-1) of n / 2^r`, which is at most `2n / 2^{B(i-1)} = 2n / B(i)`. Each of them is charged fewer than `B(i)` times, so the charges of block `i` total fewer than `2n`. Summed over the `log* n` blocks, the second kind costs `O(n log* n)` in all. The first kind costs `O(log* n)` per find. The total for `m` finds is `O((m + n) log* n)`.

**From** `log*` **to** `α`. The same argument with finer blocks, built from the levels `A_k` of the Ackermann function instead of from towers of two, reduces the count of blocks from `log* n` to `α(n)`. The details fill a chapter of CLRS ([[DS-06.01]] lists the sources). For contest use, the statement is enough.

**Why undo needs size only.** Without compression the trees change only at `unite`, in one place: one root gets a new parent. The undo sets that parent back and subtracts the size. Every other cell is untouched, so the forest after the undo is identical to the one before the unite. Union by size alone gives height at most `log2 n` ([[DS-06.02]]).

**Check on the tiny examples.** `α(5) = 2` agrees with the table, where `A_2(1) = 7 ≥ 5`. The measured numbers: with random joins the average number of links per find is 0.64 with both heuristics, for `n = 20,000` and for `n = 10^6` alike, so the cost does not grow with `n` in any visible way. With size alone it is 0.86 and 0.91, a little higher. With compression alone it is 1.5 to 2. With no heuristic at all, a chain of 20,000 joins costs about 3,300 links per find. The stress tests compare the mass-merge program with a relabelling one and the undo program with a recomputation from scratch, on a thousand random inputs each.

### What it costs

`m` operations on `n` items: `O(m α(n))` with union by size and compression, which is below `4m` links in every case that fits a machine. Without compression: `O(m log n)`. Memory: two `int` arrays. The rollback structure adds a stack of pairs, at most one per `unite` call.

### Example problem E1: the mass merge

> **Problem.** There are `n` people. `m` pairs `a b` are read in order. Each pair merges the groups of `a` and `b`. Print the number of groups at the end, and the number of pairs that joined two people who were already in the same group when the pair was read.
>
> Limits: `1 ≤ n ≤ 10^6`, `0 ≤ m ≤ 2 * 10^6`.
>
> Example: `n = 5` with the pairs (1,2), (3,4), (2,3), (1,4) gives `2 1`. After the first three pairs the groups are {1,2,3,4} and {5}. The fourth pair joins two people of the same group, so one pair was wasted.

**Plan.**
1. **Union-find** with size and path halving (iterative, no recursion).
2. **For each pair:** if `unite` joins two groups, subtract one from the group count; otherwise add one to the wasted count.
3. **Print** both numbers.

{{code: DS-06/groups.teach.cpp region=solve}}

With a million items a chain-shaped tree is possible when only compression is used, so the iterative `find` avoids a deep recursion. The program reads with `scanf`: reading three million numbers with a slow reader costs more than the whole union-find.

The program was compared with a plain one that relabels a whole group on every join. The random inputs have 1 to 8 people and up to 11 pairs, including pairs of a person with themselves. The hand-made inputs include one person with no pair (answer `1 0`), one person with two self-pairs (`1 2`), two people and one pair (`1 0`), the same pair twice (`1 1`), the example above, a chain of five pairs over six people (`1 0`) and four people with no pair (`4 0`).

**Cost.** `O(m α(n))` after the input is read.

**Contest version.**

{{code: DS-06/groups.contest.cpp region=snippet}}

### Example problem E2: the undo stack

> **Problem.** There are `n` items, each in a group of its own. You process `q` operations.
> - `U a b`: join the groups of `a` and `b` (do nothing if they are the same group, but remember that this operation was made).
> - `Z`: undo the latest `U` that has not been undone yet. If there is none, do nothing.
> - `S a b`: print `YES` if `a` and `b` are in the same group now, `NO` otherwise.
>
> Limits: `1 ≤ n, q ≤ 2 * 10^5`.
>
> Example: `n = 4` with `U 1 2`, `U 3 4`, `U 2 3`, `S 1 4`, `Z`, `S 1 4`, `Z`, `S 3 4` prints `YES`, `NO`, `NO`. After the third `U` everything is one group. The first `Z` takes back `U 2 3`, which splits {1,2} from {3,4}. The second `Z` takes back `U 3 4`.

**Plan.**
1. **Rollback union-find:** union by size, no compression, and a stack of records.
2. `U a b`: find both roots. If equal, push `(0, 0)`. Otherwise hang the smaller under the larger, add the sizes, push `(child, root)`.
3. `Z`: if the stack is empty, ignore. Otherwise pop a record. If it is `(0, 0)`, stop. Otherwise set the child's parent back to itself and subtract the child's size from the root's size.
4. `S a b`: compare the roots.

{{code: DS-06/undo.teach.cpp region=solve}}

The no-op record is what keeps `Z` aligned with `U`: if a `U` that joined nothing left no record, a later `Z` would undo the wrong earlier union.

The program was compared with a plain one that keeps the list of `U` operations that are still in force, and rebuilds the groups from scratch for every question. The random inputs have 1 to 6 items and up to 14 operations. The hand-made inputs include one item asking about itself (`YES`), a join followed by a question, an undo, and the same question (`YES`, `NO`), an undo with an empty stack, a repeated `U 1 2` followed by two undos, the example above, and a join of an item with itself followed by two undos.

**Cost.** `O(log n)` per operation.

**Contest version.**

{{code: DS-06/undo.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the staircase stops helping
> The staircase explains how slowly `α` grows. It leaves out some points.
>
> | The picture says | What to remember |
> |---|---|
> | the cost is at most 4 | that is `α`, the *amortised* factor. A single operation can still cost `log2 n` |
> | `α` is constant | it is not a constant mathematically, but for all `n` that fit in a machine its value is at most 4 |
> | both heuristics are always needed | each alone gives `O(log n)`. Together they give `O(α)`. In most contests either alone passes |
> | compression is free | it breaks undo. Choose between compression and rollback |
> | the proof is hard | the `log*` proof above is short. The `α` proof only refines the blocks |
> | faster is better | a structure with a lower asymptotic cost may lose to a simple one in practice. Reading the input often dominates |

### Mistakes and misconceptions

> [!watch] Using compression in an undo structure
> A compressed path cannot be put back with one record. If the problem has an undo, use union by size only and record each change.

> [!watch] Forgetting to record a no-op unite
> When two items are already together, a `unite` changes nothing, but an undo still has to match it. Push a placeholder record so the stack stays aligned.

> [!watch] Believing one operation is `O(1)`
> The bound is for the total. For a hard real-time need or a problem that prints the time of each operation, use the worst-case `O(log n)`.

> [!watch] Reading the rank as the height
> After ten `find` calls all vertices hang directly under the root, but its rank is still 4. "The tree has the height 4" is wrong. The rank is an upper bound that is never lowered. That is enough for the proof.

> [!watch] A slow reader on a big input
> Reading `3 * 10^6` integers with an unsynchronised `cin` costs several times the work of the union-find itself. Use `scanf`, `getchar`-based reading, or switch off synchronisation with the C streams.

> [!watch] Recursion on tall trees
> With compression only and no size rule, a path of a million items makes a recursive `find` overflow the stack. Use an iterative `find`, or keep the size rule.

> [!watch] Multiplying the inverse Ackermann number into a decision
> "α(n) is about 4, so union-find takes four times as long as an array." In fact most calls take one or two steps. What costs time is the jump to a distant place in memory. Measure both before you choose a more complicated structure to save this factor.

### Check yourself

**1. Evaluating** `α`. What is `α(100)`?

<details class="answer">
<summary>Show answer</summary>

3. The values are `A_2(1) = 7 < 100 ≤ 2047 = A_3(1)`, so the smallest `k` with `A_k(1) ≥ 100` is 3.

</details>

**2. Which bound?** What is the total cost of `m` operations with compression alone, and what with union by size alone?

<details class="answer">
<summary>Show answer</summary>

`O(m log n)` in both cases. With union by size alone it is a worst-case bound per find; with compression alone it is an amortised bound for the total.

</details>

**3. Why a placeholder?** Why does the rollback structure push a record for a `unite` that did nothing?

<details class="answer">
<summary>Show answer</summary>

So that every `undo` corresponds to exactly one `unite` call. Without the placeholder, an `undo` after a no-op `unite` would remove the previous real join instead.

</details>

**4. The rank blocks.** How many items can have rank 3 among `n = 64` items?

<details class="answer">
<summary>Show answer</summary>

At most `64 / 2^3 = 8`. A root of rank 3 has at least 8 items below it (counting itself), and the sets of different items of the same rank are disjoint.

</details>

**5. Where does the time go?** For `n = 10^6` and `m = 2 * 10^6`, which part of the program is likely the slowest?

<details class="answer">
<summary>Show answer</summary>

Reading the input. The union-find does about two links per operation, which is a few million steps, while reading three million numbers with a slow reader can cost more.

</details>

**6. Spot the bug.** A rollback structure uses `find` with path compression. After `U 1 2`, `U 2 3`, a `find(1)`, and `Z`, what can be wrong?

<details class="answer">
<summary>Show answer</summary>

The `find(1)` may have rewritten the parent of 1 to point at the root of the larger tree. The undo sets only the child root's parent and size back, so item 1 still points to a root that is no longer in its group. The questions after `Z` then give wrong answers.

</details>

### Variants and extensions

- **Edges that come and go offline.** Combine the rollback structure with a divide and conquer over time to handle edges that are added and removed ([[DS-14]]).
- **Persistent union-find.** Keep every version with a persistent array ([[DS-13]]).
- **Union-find on a tree.** Link-cut trees handle cuts and links of trees online ([[DS-18]]).
- **Small-to-large.** For data that cannot be merged in constant time, merge the smaller set into the larger one ([[DS-14]]).
- **Counting wasted unions.** The count of `unite` calls that return `false` is the number of redundant edges, which is `m` minus the size of a spanning forest.
- **Kruskal's algorithm.** Everything here carries over to the minimum spanning tree algorithm ([[GR-05]]).

### What to practise next

- Try the Practice problems of this topic, which use these structures in new settings.
- Run the variant table yourself for `n = 10^5` and a random order of joins, and see that the numbers barely move.
- Go on to [[GR-05]], where the union-find is the engine of Kruskal's algorithm.

### Quick recap

- With union by size or rank and path compression, `m` operations cost `O(m α(n))`, and `α(n) ≤ 4` for every `n` below `10^600`.
- Each heuristic alone gives `O(log n)`; together they are nearly constant, and measured at about one link per find.
- A short proof gives `O((m + n) log* n)`: ranks grow along paths, there are few high ranks, and each compression pushes an item's parent up in rank.
- The bound is amortised: a single find can still cost `log2 n`.
- For an undo operation, use union by size without compression, and record every unite, even a no-op.
- At large sizes, fast input reading matters more than the choice of heuristic.
