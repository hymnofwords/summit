---
id: RARE-23.01
title: "Tower of Hanoi, pancake sorting and egg dropping"
level: L8
hard: true
prereqs: [ALG-04]
cues: ["Rare topics"]
---

> [!story]
> Three classic puzzles ask for superficially similar quantities: the fewest legal moves to transfer a tower of disks, the fewest prefix flips needed to sort a stack, and the fewest drops that guarantee finding an egg's breaking threshold. Each uses a different kind of argument. A recursive decomposition proves the tower count, shortest-path search proves optimal flips, and a worst-case information budget proves the egg count.

### The picture

> [!picture]
> The tower can be split around its largest disk. Move the smaller tower away, move the largest disk, then move the smaller tower back on top. The two smaller instances have exactly the same rules as the original.
>
> | In the situation | In the method |
> |---|---|
> | Three pegs | Three available locations |
> | Smaller tower | Recursive subproblem with n-1 disks |
> | Largest disk | Forced movement separating subproblems |
> | Legal move sequence | Constructive witness |
> | Fewest moves | Recurrence minimum |

![Tower of Hanoi decomposed into moving the smaller tower, the largest disk, and the smaller tower again.](img/01.svg)

### The idea in plain words

These puzzles are valuable because the word minimum does not automatically imply the same solution method. A constructive sequence proves feasibility, but a separate lower bound is required to prove optimality. The Tower of Hanoi has a forced decomposition, so a recurrence gives both. Pancake sorting has a simple constructive greedy algorithm, but its minimum operation count generally requires searching a state graph. Egg dropping requires a strategy that succeeds regardless of the unknown breaking threshold, so the optimum is a minimax quantity.

We will use explicit modelling and small independent oracles to distinguish those situations.

### Tower of Hanoi

There are n disks of distinct sizes, initially stacked on peg A with the largest at the bottom and the smallest at the top. Pegs B and C are empty. Move all disks to C, moving only the top disk of a peg at a time and never placing a larger disk on a smaller one. We want the minimum number of moves and, for small n, the move sequence.

Consider the largest disk. Before its first move, all n-1 smaller disks must be out of its source peg and out of its destination peg. With three pegs, they must all be stacked on the one remaining peg. Moving that smaller tower requires at least T(n-1) moves, where T is the optimum for a three-peg tower. After the largest disk's last move into C, none of the smaller disks can be in C on top of it before that move. They also cannot be on the peg from which it came. Again they form a tower on the remaining peg and need at least T(n-1) more moves to reach C. The first and last moves of the largest disk may coincide, but at least one move of that disk is necessary.

Thus every solution uses at least 2T(n-1)+1 moves. This bound is achievable: move n-1 smaller disks from A to B using C, move the largest disk from A to C, then move the smaller tower from B to C using A. Since those recursive moves never place anything under a smaller disk, the larger disk is a legal base when needed.

The recurrence is therefore T(0)=0 and T(n)=2T(n-1)+1. Adding one to both sides gives T(n)+1=2(T(n-1)+1). Repeated doubling from T(0)+1=1 yields

$$T(n)=2^n-1.$$

This is a proof of the optimum, not just an upper bound. The recursive sequence achieves it and the forced largest-disk arguments bound every possible sequence from below.

### A tiny example by hand

For n=3, number the disks 1,2,3 from smallest to largest and use pegs A,B,C. The legal recursive solution is:

| Move | Disk | From | To |
|---|---:|---|---|
| 1 | 1 | A | C |
| 2 | 2 | A | B |
| 3 | 1 | C | B |
| 4 | 3 | A | C |
| 5 | 1 | B | A |
| 6 | 2 | B | C |
| 7 | 1 | A | C |

The largest disk moves at step four. The first three moves build a two-disk tower on B; the last three move that tower onto the largest disk on C. The recurrence predicts 2³-1=7, exactly as observed.

> [!pause]
> If the task asks only for the minimum number of moves for n=60, should we generate the recursive sequence?

No. The count fits in an unsigned 64-bit integer, but printing around 10^18 moves is impossible within any ordinary contest limit. Use the closed formula. The move generator is intended only for small n with manageable output sizes.

### C++20 code for Hanoi

The count helper accepts 0≤n≤64. Shifting a 64-bit integer left by 64 is invalid, so the n=64 case returns the maximum unsigned 64-bit value directly. For larger n, use arbitrary-precision arithmetic or compute the modular answer if the problem asks for a residue.

{{code: RARE-23/puzzles.hpp region=hanoi_count}}

The move generator accepts an emit callback. It recursively transfers the smaller stack, reports the largest disk's move, and transfers the smaller stack again with the peg roles permuted.

{{code: RARE-23/puzzles.hpp region=hanoi_moves}}

Generation costs O(2^n) time because that many moves must be emitted, and O(n) recursion depth. Counting with the fixed-width formula costs O(1) arithmetic. Avoid passing a callback that is expensive to copy if generating a very large sequence; the simple callback in the reference verifier contains references to the current peg stacks.

A useful verification simulates the three stacks. On every emitted move ensure the source is nonempty and that the target is empty or has a larger top disk. Move one disk and count the operation. At the end check that all disks are on the destination and the number of operations equals T(n).

### Pancake sorting

Now consider a stack where each pancake has a distinct size. The only allowed operation is a flip that reverses the top k pancakes for some k between 2 and n. We want the stack sorted with the smallest pancake at the top and the largest at the bottom.

The mapped CP4-2 source numbers the stack from the bottom and flips suffixes. In this lesson the array is written from top to bottom, so the equivalent operation is reversing a prefix of length k. Keep the indexing convention consistent when applying or reporting moves.

A simple constructive algorithm places the largest remaining pancake at the bottom of the unsorted prefix. Locate its index p. If it is already in the desired last position, leave it. Otherwise, if it is not at the top, flip the first p+1 pancakes to bring it to the top. Then flip the entire unsorted prefix to place it at the end. This fixes the largest remaining pancake without disturbing the larger pancakes previously fixed below it.

Repeat for each progressively shorter prefix. Each iteration uses at most two flips, and after finishing the last remaining position the stack is sorted. Thus at most 2(n-1) flips suffice, and scanning plus reversal per iteration costs O(n²) actual array operations.

### A pancake trace by hand

Take a top-to-bottom stack [3,1,4,2]. The largest pancake 4 is at position two, so reverse the first three to get [4,1,3,2], then reverse all four to get [2,3,1,4]. The largest is fixed. The largest within the remaining first three is 3 at position one. Reverse the first two to get [3,2,1,4], then reverse the first three to get [1,2,3,4]. Four flips suffice.

A different sequence can sometimes sort a stack with fewer flips than this greedy procedure. For a minimum-count task, do not claim the greedy bound is exact. The operation is reversible, and multiple choices of flip can create routes of different lengths to the goal.

The greedy procedure is nevertheless a useful upper bound and an independent construction. Verify its output by applying each returned flip to the original stack and checking that the final stack is sorted.

{{code: RARE-23/puzzles.hpp region=pancake_greedy}}

When pancake diameters are distinct, only their relative order matters. Replace the smallest with rank zero, the next smallest with rank one, and so on. Reversing any prefix acts identically on these ranks. This lets a permutation fit in a compact state encoding.

### Exact pancake sorting as shortest paths

Model every permutation of n ranks as a vertex in an unweighted graph. A flip of a prefix of length k, for 2≤k≤n, is an undirected edge because applying the same flip again restores the original state. A sequence of flips is a walk in that state graph. The shortest distance to the sorted permutation is exactly the minimum number of flips.

A one-directional BFS from the initial stack finds the answer, but there are n! potential states. Even for n=10 this is over three million permutations. A bidirectional BFS grows two reached sets, one from the initial stack and one from the sorted target, to find a shortest connection.

Maintain an exact distance map and a frontier for each side. Each frontier contains one complete BFS layer. Expand one whole frontier at a time, selecting the smaller frontier as a practical choice. Generate all nontrivial prefix flips and record new states with distance one more than the current layer. Whenever a new state already exists in the other side's reached map, record the sum of the two distances. Complete the layer and return the smallest observed sum if any intersection occurs.

Why is the first intersecting layer sufficient? Before expansion, the explored balls of radii a and b around the two endpoints are disjoint. If a path of length at most a+b existed, a vertex on that path would belong to both balls, a contradiction. Expanding one whole layer increases one radius by exactly one. Any intersection now exhibits a route of length at most a+b+1, and the previous lower bound rules out shorter routes. Consequently it is optimal. The algorithm must maintain complete distance layers for that proof.

> [!picture]
> Grow two balls of reached permutations, each labelled with the distance from its own initial state. Prefix flips are reversible, so either side can explore the same graph. Before their first intersection, the sum of the radii is a lower bound strictly below the true distance.
>
> | Search object | Meaning |
> |---|---|
> | Initial permutation | First BFS root |
> | Sorted permutation | Second BFS root |
> | Prefix reversal | Unit-cost reversible edge |
> | Frontiers | Complete layers of equal distance |
> | Common reached state | Concatenated flip sequence |

{{code: RARE-23/puzzles.hpp region=pancake_exact}}

The reference stores rank permutations as strings and uses hash maps. It supports distinct input values and small n, particularly n≤10 in this puzzle's intended settings. Each state generates n-1 flips, and reversing and storing a length-n string costs O(n) work, so a loose worst-case time bound is O(n²·n!) with O(n·n!) storage for strings and maps. Bidirectional exploration can drastically reduce the number of visited permutations on practical inputs, but it does not change the factorial upper bound. For many queries with the same n, reusing a BFS distance table or a bounded target-side search can save repeated preprocessing.

The source also describes a bounded meet-in-the-middle strategy that uses a known maximum optimal flip count for its small domain. Such a strategy depends on a proven upper bound; if two bounded searches do not intersect, that alone establishes only that the distance is larger than their combined radii. It cannot determine the exact missing distance unless an upper bound closes the gap. The reference avoids requiring a precomputed diameter.

### Egg dropping puzzle

A building has N floors numbered 1 through N. There is an unknown highest safe floor h between 0 and N. Dropping an egg from floor x breaks it when x>h; otherwise it survives and can be reused. All eggs follow the same threshold and the test outcomes are deterministic. With K identical eggs, determine the minimum number of drops that guarantees finding h in the worst case.

A direct dynamic programming state F(n,k) is the minimum worst-case drops when n untested consecutive floors remain and k eggs are available. The actual floor numbers do not affect the count; only their number matters. If the first test is the x-th floor of the remaining interval, then a breaking egg leaves x-1 lower floors and k-1 eggs, while a surviving egg leaves n-x upper floors and k eggs.

Therefore

$$F(n,k)=1+\min_{1\le x\le n}\max(F(x-1,k-1),F(n-x,k)).$$

The max represents the worst outcome of that drop, and the min is our choice of the test floor. Base cases are F(0,k)=0 and F(n,1)=n. With one egg, test floors from bottom to top; skipping an uncertain lower floor could leave an interval that cannot be resolved after a break. For n>0 and no eggs, finding h is impossible, so the reference only accepts positive k for nonempty inputs.

Filling the direct table by increasing number of eggs and increasing n costs O(KN²) time and O(KN) memory. The two terms inside the max are respectively nondecreasing and nonincreasing as x increases. Their comparison crosses at most once, allowing binary search for the first x where the breaking branch is at least the surviving branch; test that x and its predecessor when in range. This reduces the per-state search to O(log N). The selected crossing index is also nondecreasing as n increases for fixed k, so a moving pointer across the states can reduce total work to O(KN) with appropriate handling of flat regions. The reference direct DP is intentionally retained as a simple small oracle.

### A second example by hand

Suppose N=10 and K=2. Instead of asking how many drops a ten-floor building requires, ask how many floors we can handle with a fixed number of remaining drops.

Let C(d,k) be the maximum number of consecutive unknown floors whose threshold can be determined using at most d drops and k eggs. We have C(0,k)=0 and C(d,0)=0. On the first drop, cover C(d-1,k-1) lower floors if the egg breaks, plus the chosen test floor, plus C(d-1,k) upper floors if the egg survives.

Thus

$$C(d,k)=C(d-1,k-1)+1+C(d-1,k).$$

| Drops d | C(d,1) | C(d,2) | C(d,3) |
|---|---:|---:|---:|
| 0 | 0 | 0 | 0 |
| 1 | 1 | 1 | 1 |
| 2 | 2 | 3 | 3 |
| 3 | 3 | 6 | 7 |
| 4 | 4 | 10 | 14 |

With two eggs, three drops can handle only six floors, but four can handle ten. Therefore the answer is exactly four.

A concrete strategy uses the first egg at floors 4,7,9,10 as long as it survives. If it breaks at 7, for example, floor 4 is known safe. Only floors 5 and 6 remain uncertain, and the remaining egg can check them with two remaining drops. If the first drop at 4 breaks, use three drops on floors 1,2,3. Every branch fits within four drops.

> [!pause] Why is C(0,k)=0 when there is still one possible value for h?

The state measures the number of uncertain floors, not the number of possible thresholds. Zero uncertain floors means the threshold is already identified, so one possibility remains and no drops are necessary.

### Why the capacity recurrence works

For any strategy with d drops and k eggs, its first tested floor splits the unknown interval. The lower interval must be solvable in d-1 drops with k-1 eggs, and the upper interval in d-1 drops with k eggs. These branch capacities bound the two interval lengths, so no strategy can cover more floors than their sum plus one.

Conversely, choose a test floor with C(d-1,k-1) unknown floors below it and C(d-1,k) above it. After either possible outcome, use an optimal strategy for that branch given by induction. This covers exactly the sum plus one floors. For a smaller building, choose a test that fits the available lower and upper capacities, so the same drop budget suffices. The recurrence is both a lower and upper bound.

Because it has the form of Pascal's identity, its solution can be written

$$C(d,k)=\sum_{i=1}^{\min(d,k)}\binom{d}{i}.$$

To prove this, substitute the sum into the recurrence and use Pascal's identity. The extra 1 corresponds to the missing binomial term C(d-1,0). The boundary values when d or k is zero give empty sums, so induction establishes the identity. In particular C(d,1)=d and C(d,2)=d+d(d-1)/2=d(d+1)/2. With at least d eggs it is 2^d-1.

For moderate answers, update capacities in descending k order for each successive drop using the recurrence. Descending order preserves the previous drop's values. Continue until C(d,K)≥N. This uses O(Kd) time and O(K) memory. For N extremely large and K small, d itself might be huge, so compute the binomial sum for a candidate d instead and binary search the first d whose capacity reaches N. Since feasibility is monotone, that is the optimum. One egg always works in N drops, providing the search upper bound.

### C++20 code for egg dropping

The first helper evaluates capacity with a saturating cap N. Terms are computed successively using the exact integer identity C(d,i)=C(d,i-1)(d-i+1)/i. The code uses the GCC-compatible unsigned 128-bit intermediate type to avoid overflow when N≤10^18. Before each iteration the previous sum and term are below the cap; multiplication by at most d·N therefore fits comfortably in 128 bits. Once the capacity reaches N, return N because the binary search needs only the threshold comparison.

{{code: RARE-23/puzzles.hpp region=egg_capacity}}

For positive eggs and N≤10^18 the binary search makes O(log N) capacity evaluations, each examining at most K binomial terms. Thus the safe upper bound is O(K log N) time with constant auxiliary storage. Saturation can stop a capacity evaluation sooner. The reference supports up to 64 eggs. Its direct DP below is independently useful on small N.

{{code: RARE-23/puzzles.hpp region=egg_dp}}

### Example problem E1

**Puzzle minimums.** For Hanoi, read n≤64 and print the minimum move count, without generating the moves. For pancake sorting with at most eight distinct diameters, return the minimum flip count, using bidirectional BFS or a direct BFS within those constraints. For egg dropping with 0≤N≤10^18 and 1≤K≤64, print the minimum guaranteed drops. Select the algorithm using the operation model and the bound needed. Large requested counts alone do not require enumerating every move or testing every floor.

An independent test suite can BFS small Hanoi state spaces using the peg of each disk as its state, BFS pancake permutations using all legal prefix reversals, and fill the direct minimax egg table on small buildings. Comparing the optimised code with these independent oracles catches off-by-one errors in all three models. Then add limit cases, such as 64 disks, already sorted pancakes, zero floors, one egg, and a large floor count that needs binomial arithmetic.

### Where the picture breaks

The three puzzles assume their specific allowed operations. With four Hanoi pegs, the forced three-peg decomposition no longer gives the same optimum. With burnt pancakes, flips also reverse orientations, changing the state space. In egg dropping, eggs are identical and survival is monotone in the floor; a noisy experiment or a different cost objective needs a different model.

### Mistakes and misconceptions

> [!watch] Claiming "shortest" because it works
> You have a way with 7 moves for three disks. That shows "at most 7". For "at least 7" you need another argument: before the largest disk can move, the two others must stand together on one peg, and afterwards they must be moved again. Only both halves together give "exactly 7".

> [!watch] Generating all moves for a large `n`
> For 64 disks there are 18,446,744,073,709,551,615 moves. No program lists them. If the statement asks only for the **number**, use `2^n − 1`. If it asks for the k-th move, work it out from `k` without the ones before.

> [!watch] Mixing up the top and the bottom of the stack
> Here the array goes from top to bottom, and a flip turns a **prefix**. If the input lists the stack from the bottom, the same code turns the wrong end, and the largest pancake never arrives at the plate. Write "index 0 = top" next to the array, and reverse the input if needed.

> [!watch] Calling the greedy method the shortest
> Bringing the largest pancake down takes at most two flips each time. That gives an upper limit, not the best number. For `1 2 4 3` greedy needs 4 flips, and 3 are enough. For the true minimum, search with BFS over all stacks.

> [!watch] Stopping a two-sided BFS in the middle of arbitrary layers.
> You take turns after every single state. The forward search is halfway through layer 3, the backward search halfway through layer 4, and they meet: `3 + 4 = 7`. But a meeting with `3 + 3 = 6` still waits in the queue. The first meeting is not always the shortest. Always finish a whole layer before you change sides.

> [!watch] Using the average for the eggs
> "On average the egg breaks in the middle" is no guarantee. The question is how many drops are **always** enough, so for each floor you take the worse of the two outcomes, and then the best floor. With the mean you promise too few drops.

> [!watch] Updating egg capacities in increasing egg order.
> With 2 eggs and 3 drops you can handle 6 floors. If the single array is updated for `k = 1` first and then for `k = 2`, the result is 9. The line `f[k] += f[k-1] + 1` then reads a value that already belongs to the new drop. Go from large `k` to small.

> [!watch] Overflow in the counts
> `1ULL << 64` is not defined, so `2^64 − 1` cannot be computed like this for 64 disks. Treat this case on its own. For the eggs, the binomials grow just as fast: stop adding as soon as the sum reaches the number of floors.

### Check yourself

Why must the smaller Hanoi tower move away before the largest disk moves?

<details class="answer">
<summary>Look at both the source and destination.</summary>

Neither peg can contain a smaller disk obstructing that move, so all smaller disks occupy the third peg.

</details>

What is the minimum Hanoi move count for five disks?

<details class="answer">
<summary>Use 2^n-1.</summary>

31, from `2^5 − 1`.

</details>

Why is a pancake flip an undirected state-space edge?

<details class="answer">
<summary>Apply it twice.</summary>

Turning the same prefix twice gives the old stack back, so each step can be undone.

</details>

Why does greedy pancake sorting not prove an optimum?

<details class="answer">
<summary>Compare sequences.</summary>

It shows that so many flips are enough. A shorter sequence may exist, so this is only an upper bound.

</details>

What is the egg-dropping base case for one egg and n floors?

<details class="answer">
<summary>Can you skip floors safely?</summary>

It is `n`. With one egg you may not skip a floor: if it breaks, no egg is left to test the floors below.

</details>

How many floors can two eggs handle in three drops?

<details class="answer">
<summary>Use the binomial sum.</summary>

6. Start at floor 3, then go up by 2, then by 1: `3 + 2 + 1`.

</details>

Why binary search the capacity function?

<details class="answer">
<summary>Does one extra allowed drop hurt?</summary>

Capacity is nondecreasing in the drop budget, so find the first budget meeting N.

</details>

### Change one thing

Change pancake sorting to request an actual shortest sequence of prefix lengths. Store a parent state and chosen flip in each BFS map. When the two searches meet, follow parents back to both roots; reverse the source-side parent sequence as needed and concatenate the target-side moves, using the fact that every flip is its own inverse.

### Variants and extensions

More than three Hanoi pegs alter the recurrence and need separate optimality analysis. For pancake sorting with many repeated queries, precomputation from the common target can amortise the distance work. For egg dropping, unlimited eggs permit a balanced binary search because C(d,k)=2^d-1 when k≥d; with two eggs the triangular-number capacity immediately gives the optimum by a simple threshold search.

{{trace: RARE-23/01.trace.md}}

### Quick recap

The three-peg Hanoi recurrence is exact because its largest-disk decomposition is both necessary and achievable. Pancake greedy sorting gives an easy legal sequence, while shortest-path search gives the minimum flip count for small stacks. Egg dropping minimises the worst-case strategy length by inverting a monotone capacity recurrence, whose binomial form supports very large floor counts.
