---
id: DP-11.04
title: "Counting DP with inclusion–exclusion, and insertion DP"
level: L8
hard: true
prereqs: [DP-11.03]
cues: ["inclusion-exclusion DP", "count paths avoiding blocked cells", "first bad point", "insertion DP", "permutation pattern counting", "relative order"]
---

> [!story] The postman and the queue
> A postman walks east and south across a town of a hundred thousand streets each way, and a few hundred corners are closed for repairs. A table over the whole town is hopeless.
>
> Later he must line people up by height so that each neighbour pair is taller or shorter as a list dictates. Tracking who has been used would need a set, and sets explode.

**Counting with inclusion–exclusion** subtracts the bad objects, organised so that each is removed exactly once. **Insertion DP** builds a permutation one element at a time, remembering only the relative rank of the last one.

### Part 1: counting by the first blocked cell

Paths go right or down from the top left to the bottom right of an `h × w` grid with `n` blocked cells.

### The picture: the first pothole

> [!picture] The first pothole
> Every bad walk has exactly one first pothole; count walks by it.
>
> | In the picture | In the program |
> |---|---|
> | the walk | a right and down path |
> | a pothole | a blocked cell |
> | first pothole met | the class of a bad path |
> | walks to it | all walks minus earlier classes |
> | the home door | treated as one more point |

![Every bad path has exactly one first blocked cell.](img/paths.svg)

### The idea in plain words (first blocked point)

Sort blocked cells. For each, count all paths to it, then remove those that already met an earlier blocked cell. The target, treated the same way, gets exactly the good paths.

### A tiny example by hand (first blocked point)

A 3×3 grid with the centre blocked.

> [!pause] Predict before the table: first blocked point
> How many paths survive?

<details class="answer">
<summary>Then check</summary>

`6 - 2·2 = 2`: two ways lead to the centre and two lead on from it.

</details>

{{trace: DP-11/paths.trace.md}}

The two survivors go along the outer edges.

Of the 6 paths, those through the centre are the problem. There are 2 ways to reach it and 2 ways to go on, which makes 4. With a second blocked point you would file each bad path under the **first** blocked point it meets. Then no path is taken away twice.

### The precise version (first blocked point)

`first[i] = C(r+c, r) - sum over j < i of first[j] · C(dr+dc, dr)`, where the sum runs over points above and left of point `i`. Sorting by row then column guarantees every possible predecessor comes earlier.

{{code: DP-11/paths.teach.cpp region=solve}}

Rules to remember:

1. **Sort points** so predecessors come first.
2. **Unreachable differences count zero.**
3. **Precompute factorials** up to `h + w`.
4. **Keep residues non-negative.**

### Why it works (first blocked point)

**In one breath.** Partitioning the bad paths by their first blocked cell counts each exactly once.

**In more detail.** The paths from the start to point `i` split into those with no blocked cell before `i`, which is `first[i]`, and those whose first blocked cell is some earlier `j`. The latter are a path of kind `first[j]` followed by any path from `j` to `i`. Subtracting them leaves `first[i]`. Applying the same formula to the target, which is not blocked, counts paths meeting no blocked cell at all.

**Check on the tiny example.** Centre: 2 paths, none earlier; target: 6 minus 2 times 2. ✓

### What it costs (first blocked point)

`O(n^2)` plus factorials; `n = 3000` and sides of `10^5` are fine.

Each blocked point looks at the ones before it. For `n = 3000` that is about 4.5 million pairs, each with one binomial coefficient, which is three look-ups. The factorials must reach the sum of the two sides. The number of cells, 10^10 here, does not matter at all.

### Example problem E1: closed corners

> **Problem.** Count paths avoiding the listed cells, modulo `10^9+7`.
>
> Limits: sides `10^5`, `n ≤ 3000` in contests; sides up to 7 in the tests.
>
> Example: a fully walled start gives 0.

**Plan.** First-hit DP with binomials.

**Testing.** Compared with the full grid table.

**Contest version.**

{{code: DP-11/paths.contest.cpp region=snippet}}

### Signed version

Sometimes you need the parity of the number of traps visited: replace the minus by a signed sum, adding over all chains. The same quadratic DP does it.

### Many points, small grid

If the grid is small, the ordinary table is simpler and faster. Choose by which is smaller, `n^2` or `h·w`.

### Other lattice worlds

Dyck paths with forbidden heights use the reflection principle instead, which subtracts whole families at once.

### Part 2: insertion DP

Count permutations of `1..n` whose neighbours rise or fall as a string of `I` and `D` says.

### The picture: ranks, not heights

> [!picture] Ranks, not heights
> Only where the newcomer ranks among those present matters.
>
> | In the picture | In the program |
> |---|---|
> | the queue so far | a prefix |
> | the newcomer | the next element |
> | rank of the last | the state |
> | rise | new rank above the old |
> | renumbering | higher ranks shift up |

![Only where the new element ranks among the old ones matters.](img/insert.svg)

### The idea in plain words (insertion DP)

Treat the first `L` elements as a permutation of `1..L` by relative order. Adding an element with rank `r` among `L+1` shifts the larger ones up. It rises if `r` is above the old last rank.

### A tiny example by hand (insertion DP)

Pattern `I D`, length 3.

> [!pause] Predict before the table: insertion DP
> Which permutations fit?

<details class="answer">
<summary>Then check</summary>

`1 3 2` and `2 3 1`. In both, the largest number stands in the middle.

</details>

{{trace: DP-11/insert.trace.md}}

The final row `1, 1, 0` adds to 2.

The rank counts how many of the placed numbers are smaller than the last one. After `I` the last number must be the larger of two, so only rank 1 has a way. After `D` the new number lies below the old last one, so rank 0 or 1. Rank 2 would mean "largest of all", and `D` forbids that.

### The precise version (insertion DP)

`dp[r]` counts prefixes whose last element has rank `r`. For `I`, `next[r]` is the sum of `dp[0..r-1]`; for `D`, the sum of `dp[r..len-1]`. Prefix sums make each step linear.

{{code: DP-11/insert.teach.cpp region=solve}}

Rules to remember:

1. **Ranks are relative**, not values.
2. **New rank ranges over** `len + 1` **places.**
3. **Prefix sums** for linear steps.
4. **Take differences modulo correctly.**

### Why it works (insertion DP)

**In one breath.** Relative order fully determines whether later comparisons hold, so actual values can be forgotten.

**In more detail.** Given a permutation of the first `L` elements and a rank `r` for the next, there is exactly one permutation of `L+1` elements with those relative orders: old ranks at least `r` increase by one. This is a bijection, and it preserves all earlier comparisons. The new comparison is between the old last rank `q` and `r`: a rise means `q < r`, a fall means `q ≥ r`, since an old rank equal to `r` is pushed above the newcomer.

**Check on the tiny example.** After `I` the only state is rank 1; after `D` ranks 0 and 1 get one each. ✓

### What it costs (insertion DP)

`O(n^2)` time and `O(n)` memory.

There are about `n²/2` pairs of length and rank. A running sum over the previous row makes each of them one addition, so `n = 5000` needs about 12.5 million. Without the running sum, each entry would add up a whole piece of the row, and the time would be `O(n^3)`.

### Example problem E2: a zigzag queue

> **Problem.** Count permutations following a pattern of rises and falls.
>
> Limits: `n ≤ 5000` in contests; `n ≤ 8` in the tests.
>
> Example: `n = 1` gives 1.

**Plan.** Rank DP with prefix sums.

**Testing.** Compared with all permutations.

**Contest version.**

{{code: DP-11/insert.contest.cpp region=snippet}}

### Inversions

The number of permutations with `k` inversions is also an insertion DP: placing the `L`-th element adds between 0 and `L-1` inversions, so each row is a sliding window sum of the previous.

### Connected components

A second family inserts elements in sorted order and tracks how many blocks exist: a new element starts a block, extends one, or merges two. It counts arrangements where each position depends on both neighbours, such as minimising the sum of adjacent differences.

### Why it feels unnatural

The value of an element is not fixed until the end. Trusting that only the order matters is the whole idea.

### Putting it together

Both ideas avoid storing what would be too large by counting in a smarter coordinate. In the path problem the state is "which blocked point is hit first", a few hundred states instead of ten billion cells. In the permutation problem the state is a rank among the elements placed so far, not the set of values.

When you face a counting problem, ask two questions. Can the objects I must exclude be classified by a single first failure? Can I build the object so that the future only depends on a small summary? A yes to either usually gives the DP.

### Choosing the sign

Classical inclusion–exclusion sums over subsets of forbidden events with alternating signs. The DP form merges that sum: `first[i] = all(i) - sum over j of first[j] · ways(j to i)`. It is the same identity, computed in quadratic time instead of exponential.

### Worked example: two blocked cells in a line

Block `(1,1)` and `(2,2)` on a 4×4 grid. The first point gets `C(2,1) = 2`. The second has `C(4,2) = 6` paths, of which `2 · C(2,1) = 4` already passed the first, leaving `first = 2`. The target has `C(6,3) = 20`. Subtract `2 · C(4,2) = 12` for the first and `2 · C(2,1) = 4` for the second. The answer is 4. Without the classification we would have subtracted the paths through both points twice.

### Worked example: a pattern traced through ranks

For `I D` the table starts with one permutation of length one, so `dp = [1]`. The letter `I` requires the new rank to exceed the old one, giving `next = [0, 1]`: only rank 1 can follow. The letter `D` sums the entries at or above each new rank, giving `[1, 1, 0]`. Read the result: one permutation ends with its lowest value, one ends with the middle value. Those are `2 3 1` and `1 3 2`.

### A warning about the state

Rank insertion works because comparisons between neighbours depend only on order. A constraint such as "neighbouring values differ by at most 2" depends on the actual values, and then this compression is wrong. Before using it, check that the property survives renumbering the values while keeping their order.

### Worked example: joining pieces

Here is the third family in small numbers. Insert the elements 1, 2, 3, … in order of size, and keep only the number of **pieces**. Every new element does one of three things: it opens a new piece, it joins an end of a piece, or it links two neighbouring pieces.

Count the orders of five elements with the shape "low, high, low, high, low". Then no element may join an end: it would have a smaller neighbour on one side and a larger one on the other. So only two moves remain:

- open a piece: with `c` pieces there are `c + 1` places,
- link two pieces: `c - 1` places.

| inserted | 1 piece | 2 pieces | 3 pieces |
|:---:|:---:|:---:|:---:|
| 1 | 1 | | |
| 2 | 0 | 2 | |
| 3 | `2·1 = 2` | 0 | `2·3 = 6` |
| 4 | 0 | `2·2 + 6·2 = 16` | |
| 5 | `16·1 = 16` | | |

So 16 orders. ✓ That is the zigzag number for five. With sums such as "total difference between neighbours", each open end contributes the step from one element to the next. That is where this method shows its strength.

### Where the picture breaks

> [!picture] Where the two pictures stop
> Both need the right summary.
>
> | The picture says | What to remember |
> |---|---|
> | one first pothole | paths must be monotone so "first" is well defined |
> | ranks are enough | only if constraints compare neighbours |
> | potholes are few | many points make it slow |
> | the queue grows at the end | other constraints need other insertion orders |

### Mistakes and misconceptions

> [!watch] Not sorting the blocked cells
> The value of a cell subtracts the paths through earlier blocked cells. If (3, 3) is handled before (1, 1), the paths through (1, 1) are not known yet and stay in the count. Sort by row, then by column.

> [!watch] A binomial with a negative difference
> Between the cells (1, 3) and (2, 2) there is no path, because you would have to go left. The formula asks for `C(0, 1)` or a factorial of -1 and reads outside the array. Return 0 when one of the two differences is negative.

> [!watch] Printing a negative remainder
> Subtracting may give `3 - 5 = -2`. In C++ the remainder stays negative, and the judge expects `mod - 2`. Add the modulus after every subtraction.

> [!watch] Storing the last value instead of its rank
> In the insertion DP you do not know which numbers are left, only how the last one compares with the others so far. A state with real values must remember the used set, `2^n` states. The rank among the first `i` numbers is enough, `n²` states.

> [!watch] Counting the equal rank for a rise
> For the pattern `I` with two elements there is one permutation, `1 2`. If a rise to the new rank `r` sums the old ranks `0 … r` instead of `0 … r - 1`, it also counts `2 1` and gives 2. For a fall, the sum starts at `r`.

> [!watch] Forgetting to add the target
> The last blocked cell gives the number of paths that meet it first, not the answer. Append the target to the list as if it were blocked, and read its value at the end.

> [!watch] Factorials that end too early
> A path in a grid of `h` rows and `w` columns has up to `h + w - 2` steps. With a table up to `max(h, w)`, `C(h + w - 2, h - 1)` reads outside. Compute factorials up to `h + w`.

### Check yourself

**1. Predict.** Paths in a 2×2 with no blocks.

<details class="answer">
<summary>Choose</summary>

2: first right and then down, or the other way round.

</details>

**2. True or false.** First-hit DP is inclusion–exclusion.

<details class="answer">
<summary>Same identity</summary>

True, in a well-sorted form. Each bad path is counted at the first blocked cell it meets, so nothing is subtracted twice.

</details>

**3. Find the bug.** `next[r] = pre[r+1]` for I.

<details class="answer">
<summary>Strict</summary>

When the new item takes rank `r`, the old rank `r` moves up to `r + 1`. The step would be a fall. For a rise, use `pre[r]`.

</details>

**4. What changes if....** blocked cells are many?

<details class="answer">
<summary>Grid</summary>

With a million blocked cells the squared number of pairs is too large. Then the grid itself is usually small enough for the ordinary table.

</details>

**5. Compute by hand.** Permutations with pattern `II`.

<details class="answer">
<summary>One</summary>

1. Only `1 2 3` rises twice.

</details>

**6. Explain it back.** Why ranks?

<details class="answer">
<summary>Bijection</summary>

Which real numbers were used does not matter. Any two sets of `i` different numbers behave the same, once you know the rank of the last one.

</details>

**7. Cost.** n = 3000 points?

<details class="answer">
<summary>Square</summary>

About 4.5 million: for each point, all earlier ones, `3000² / 2`.

</details>

### Change one thing

Require at least `k` blocked cells on the path. Predict. Count by the number visited with an extra dimension: `first[i][t]`.

### Variants and extensions

- **Reflection.** Paths that must not touch a line are counted as "all minus reflected" ([[CMB-05.03]]).
- **Inversions.** Insert the numbers `1…n` one after the other. The `i`-th insertion adds `0…i − 1` inversions, so a prefix sum gives each row in linear time ([[DP-10.05]]).
- **Components.** Insert elements in order of size and keep the number of separate pieces ([[DP-10.04]]).
- **Every place covered.** Count arrangements that leave a chosen set of places uncovered, with alternating signs ([[CMB-05.02]]).

### What to practise next

- Fill the 3×3 case by hand.
- List permutations for `I D`.
- Continue with digit DP.

### Quick recap

- Count bad by first failure.
- Sort the points.
- Keep only relative rank.
- Prefix sums.
