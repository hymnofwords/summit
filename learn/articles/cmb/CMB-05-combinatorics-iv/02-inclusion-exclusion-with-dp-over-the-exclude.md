---
id: CMB-05.02
title: "Inclusion–exclusion with DP over the excluded set"
level: L6
hard: true
prereqs: [CMB-05.01, CMB-04.01]
cues: ["count permutations avoiding forbidden positions", "rook polynomial", "inclusion-exclusion with too many conditions", "exactly k bad positions", "DP that carries the sign"]
---

> [!story] Chairs with grudges
> Guests $0 \ldots n-1$ are to sit on chairs $0 \ldots n-1$, one each. Guest $i$ refuses chair $i$, and also chair $i+1$ if it exists. How many seatings keep everyone happy?
>
> With $n = 2000$ there are $2n - 1 = 3999$ refusals. Plain inclusion–exclusion adds one term per **set** of refusals, which is $2^{3999}$ terms.

[[CMB-04.01]] taught the alternating sum over all subsets of conditions. It works up to about twenty conditions. Here there are thousands. The rescue is that most sets behave alike: only **how many** refusals are picked matters for the count, plus whether the pick is possible at all.

So we stop listing sets. A small DP walks along the conditions and builds every set at once.

### The picture: a tally clerk instead of a list

> [!picture] A clerk walks past the grudges
> A clerk walks past the refusals one by one and at each either circles it or skips it. They never write down which ones they circled. Their notebook holds only "how many circles so far" and "did I circle the last one?".
>
> | On the walk | In the algorithm |
> |---|---|
> | one refusal | one condition of the problem |
> | a circled refusal | a condition in the chosen set $S$ |
> | the notebook | the DP state |
> | two circles that cannot both happen | a set whose joint count is zero |
> | the clerk's final tally $r_j$ | number of possible sets of size $j$ |

This extends the committee of [[CMB-02.04]]: every group of objectors still gets a signed vote, but the groups are now tallied by size.

**Where the picture breaks.** The clerk forgets which refusals they circled. That is fine only when the joint count depends on the number circled, not on which ones. If it depends on more, the notebook must remember more.

### The idea in plain words

Choose a set $S$ of refusals that are **forced to happen**. If $S$ reuses a guest or a chair, nobody can satisfy it, so it counts zero. Otherwise the $|S|$ guests are placed, and the other $n - |S|$ guests fill the other chairs freely in $(n - |S|)!$ ways. So the joint count depends only on $|S| = j$. We need $r_j$, the number of possible sets of size $j$, and then

$$\text{good} = \sum_{j=0}^{n} (-1)^j r_j (n-j)!.$$

In words: add all seatings, subtract those with one forced refusal, add back those with two, and so on.

### Seeing the zigzag

Draw the refused cells on a grid of guests against chairs. They form a staircase: $(0,0), (0,1), (1,1), (1,2), (2,2), \ldots$. Neighbours on the staircase share a guest or a chair. Cells further apart never do.

![Refused cells numbered along a staircase; two neighbouring numbers always share a row or a column.](img/02.svg)

So a possible set is one with **no two neighbours on the staircase**. Picking non-neighbouring cells along a line is a classic DP: keep two arrays, one where the last cell was skipped and one where it was taken.

The numbers $r_j$ are called the **rook numbers** of the board, because picking refused cells with no shared row or column is like placing rooks that cannot attack each other.

### A tiny example by hand

> [!pause] Before the table: predict
> With four guests there are 7 refused cells. How many pairs of them share no guest and no chair?
>
> <details class="answer">
> <summary>Non-neighbours on a line of 7</summary>
>
> All pairs are $\binom{7}{2} = 21$. There are 6 neighbouring pairs, so 15 are allowed.
>
> </details>

{{trace: CMB-05/02.trace.md}}

Only 3 of the 24 seatings keep all four guests happy. Notice the running total going negative after $j = 1$. That is normal: each new row corrects the earlier over-subtraction.

### The precise version

Let condition $A_c$ be "refusal $c$ happens". The good seatings are those in no $A_c$. Inclusion–exclusion says

$$\text{good} = \sum_{S} (-1)^{|S|} \left| \bigcap_{c \in S} A_c \right|.$$

The DP processes the cells in staircase order with `idle[j]` (last cell not picked) and `took[j]` (last cell picked). For each cell:

1. A new pick is allowed only after `idle`, and only if the cell is really refused.
2. Skipping the cell merges `idle` and `took` into the new `idle`.
3. The new `took[j]` is the old `idle[j-1]`.

{{code: CMB-05/board.hpp region=rook}}

A guest who does **not** refuse a chair has `refused = false` there. The cell still sits in the order, so it separates its two neighbours. Removing it from the list would glue them together and forbid a legal pair.

### Exactly k unhappy guests

The same $r_j$ answer a harder question. Let $E_k$ count seatings with exactly $k$ unhappy guests. Such a seating shows up $\binom{k}{j}$ times inside $r_j (n-j)!$, once for each way of forcing $j$ of its $k$ broken refusals. So

$$r_j (n-j)! = \sum_{k \ge j} \binom{k}{j} E_k,$$

Inverting it gives

$$E_k = \sum_{j \ge k} (-1)^{j-k} \binom{j}{k}\, r_j (n-j)!.$$

In words: from the "at least these" counts, peel off the surplus with binomial weights.

{{code: CMB-05/board.hpp region=exactly}}

For four guests who all refuse both chairs, the program gives $E = 3, 8, 6, 6, 1$. The sum is 24, as it must be.

### Why it works

> [!why] Every set is counted once by one walk
> Each set $S$ of cells corresponds to exactly one sequence of skip and take decisions. The DP adds 1 to the cell of the tally that describes that sequence.

**What is being proved.** After the walk, `idle[j] + took[j]` equals the number of legal sets of size $j$.

**Invariant.** After $t$ cells, `took[j]` counts legal subsets of those cells of size $j$ that contain cell $t$. `idle[j]` counts those that do not.

**Start.** Before any cell, only the empty set exists, so `idle[0] = 1`.

**Step.** A set containing cell $t+1$ cannot contain cell $t$, so it comes from an `idle` set of size $j - 1$. A set without cell $t+1$ comes from either kind. These cases are disjoint and complete. An unrefused cell never joins a set.

**End.** All cells processed, so both arrays together count every legal set once. Inserting $r_j$ into the alternating sum is then plain inclusion–exclusion.

**Termination** is clear from the fixed loop over cells.

> [!pause] Recap
> The DP counts sets by size, and the formula applies signs and factorials afterwards. Could the signs go inside the DP?
>
> <details class="answer">
> <summary>Yes, when the weight factorises</summary>
>
> A take step can multiply by $-1$. But $(n-j)!$ depends on the final size, so the size must still be kept.
>
> </details>

### Act it out on a chessboard

> [!picture] Rooks on the grudge squares
> Mark the refused squares on a chessboard with scraps of paper. Now place rooks only on marked squares so that no two share a row or a column.
>
> | On the board | In the sum |
> |---|---|
> | a marked square | a refusal |
> | a rook on it | that refusal is forced to happen |
> | two rooks attacking each other | a set with joint count zero |
> | the number of ways to place $j$ rooks | $r_j$ |
>
> **Where the picture breaks:** real rooks move, and these never do. Only the "no shared line" rule is borrowed.

Place two rooks on the four-guest staircase a few times. You will find that any two squares which are not next to each other in the staircase order are safe. That observation is the whole DP.

### When the sign can live inside the DP

Sometimes the joint count splits into one factor per chosen condition. Then you need no size in the state. Each take step multiplies the running total by minus that factor.

Take strings of length $n$ over $k$ letters with no `aa` as a substring. Force a set of positions to start `aa`. A forced block of $m$ overlapping positions fixes $m+1$ letters, so the count depends on the **blocks**, not just on $|S|$. A DP that walks the string and remembers "is the previous position forced?" handles it. A new block costs two fixed letters, an extension costs one, and each taken condition contributes a factor $-1$. That is inclusion–exclusion run as a DP over the excluded set, with the sign carried along.

The DP state should always answer one question: **what about the chosen set do I still need to know?** For rook numbers it is its size and its last element. For the strings above it is only whether the previous position was taken.

### What it costs

The rook DP does $2n-1$ cell steps with $n+1$ sizes each, about $2n^2 = 8 \cdot 10^6$ operations at $n = 2000$. The exactly-$k$ loop adds $n^2/2$. Memory is $O(n)$. The values $r_j$ are as large as $\binom{2n-j}{j}$, far past 64 bits, so everything is modulo $10^9 + 7$. Note that subtraction needs the `MOD - term` form to stay non-negative.

### Example problem E1: a staircase with gaps

> Three guests. Guest 0 refuses chairs 0 and 1. Guest 1 refuses chair 2 only. Guest 2 refuses chair 2. Count happy seatings.

The staircase is $(0,0), (0,1), (1,1), (1,2), (2,2)$, with $(1,1)$ switched off. The DP keeps that cell, so $(0,1)$ and $(1,2)$ are not neighbours. The program's brute force says 2 seatings. A version that deletes the cell first would call them neighbours and print 1.

The legal pairs include $(0,1)$ with $(1,2)$: different guests and different chairs. This is the case that exposes the shortcut.

### Worked example: recognising the pattern

Conditions lie on a line in many problems. Examples are "forbidden adjacent letters", "no guest next to their old neighbour" and "no card within one of its old position". The recipe is the same three questions.

1. Which sets of conditions are impossible?
2. What does the joint count depend on?
3. What must a left-to-right walk remember to know both?

If the conditions form a tree instead of a line, the same DP runs on the tree, with a child-merging step as in [[TR-05]]. If they form a general graph, no such shortcut exists and you fall back to subsets or bitmask DP.

### Where the picture breaks

The clerk ignores **which** conditions were circled. That fails if the joint count depends on positions, for instance if chairs have different prices. Then the DP must multiply the price as it takes each cell. It also fails if the refusals close into a ring, because the first and last cells then clash. Handle a ring by splitting on whether the last cell is taken, and running the line DP twice. For four guests where guest 3 also refuses chair 0, the brute force finds 2 happy seatings instead of 3.

### Mistakes and misconceptions

> [!watch] Choosing from all subsets
> Using $\binom{7}{j}$ for $r_j$ ignores shared guests and chairs. On four guests the sum gives 24 instead of 3.

> [!watch] Forgetting the sign
> If every term is added, four guests give 107 seatings, but there are only 24 in all. A set of `k` forced refusals has the sign `(-1)^k`. A result above `n!` or below 0 is a sure alarm.

> [!watch] Stopping after the first correction
> `24 - 7 · 6 = -18`. A seating with two refusals was subtracted twice, so it must be added back once, one with three refusals subtracted again, and so on. Go on until the largest possible set.

> [!watch] Joining cells across a gap
> A switched-off cell still separates its neighbours. Deleting it turns the answer 2 above into 1.

> [!watch] Updating sizes upwards
> `took` must read the old `idle[j-1]`. Loop $j$ downwards, or one cell is used twice.

> [!watch] Dropping the binomial in exactly-k
> Without $\binom{j}{k}$, the one-unhappy-guest count is 21 instead of 8.

> [!watch] Using the factorial of the wrong number
> The free guests are $n - j$, not $n - |\text{cells}|$. Check $j = 0$ gives $n!$.

### Check yourself

**1. Compute.** How many happy seatings are there for $n = 2$, where guest 0 refuses chairs 0 and 1?

<details class="answer">
<summary>Look at guest 0 first</summary>

Zero. Guest 0 has no chair left.

</details>

**2. Predict.** What is $r_1$ on the four-guest staircase?

<details class="answer">
<summary>Count cells</summary>

7: a set of one refusal is a single refused cell, and there are seven.

</details>

**3. Explain.** Why does a set using one guest twice count zero?

<details class="answer">
<summary>One seat each</summary>

A guest sits on one chair only, so both forced events cannot happen together.

</details>

**4. Find the bug.** A solution sets `took[j] = idle[j-1] + took[j-1]`.

<details class="answer">
<summary>Neighbours</summary>

It takes a cell directly after a taken neighbour, and those two share a guest or a chair. It must be `took[j] = idle[j-1]` alone.

</details>

**5. What changes if** guests only refuse their own chair?

<details class="answer">
<summary>Derangements</summary>

Then $r_j = \binom{n}{j}$ and the sum is the derangement formula of [[CMB-02.05]].

</details>

**6. Which technique?** "At most one of 30 forbidden pairs, arranged along a path."

<details class="answer">
<summary>Count by size</summary>

Get `r_j` by the line DP, since the pairs lie along a path. Compute `E_0` and `E_1` (exactly none, exactly one) with the inversion formula, and add them: "at most one" is the sum of both cases.

</details>

**7. Explain it back.** What does the DP state have to remember, in general?

<details class="answer">
<summary>Exactly what the sum still needs</summary>

Whatever decides which conditions can still be added, and what the final weight depends on.

</details>

**Change one thing.** Let guest $n-1$ also refuse chair 0. The path becomes a ring. Predict whether the answer for $n = 4$ goes up or down. It goes down, from 3 to 2.

### Book shelf for this lesson

[[book:CPH:224|CPH p. 214]] does derangements by inclusion–exclusion and by recurrence. Signed sums over sets are the theme of [[CMB-04.01]]. The bitmask version of position-restricted permutations is [[CMB-04.06]].
