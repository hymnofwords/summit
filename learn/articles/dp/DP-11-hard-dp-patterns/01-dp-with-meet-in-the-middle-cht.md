---
id: DP-11.01
title: "Meet in the middle and the convex hull trick on hard DPs"
level: L8
hard: true
prereqs: [ALG-04]
cues: ["meet in the middle", "Pareto front", "convex hull trick", "dp with quadratic transition", "knapsack with huge weights", "monotone deque of lines"]
---

> [!story] Two problems that look impossible
> A museum thief has a bag limit of a trillion grams and forty objects. The usual weight table would need a trillion cells, and trying every subset means a trillion tries.
>
> Across town, a road builder must place rest stops along a highway with two hundred thousand marked spots. The obvious recurrence compares every pair of spots: forty billion comparisons.
>
> Both are dynamic programming. Both die on the straightforward loop. Each has a different way out, and learning to tell which way is open is the skill of this section.

**Meet in the middle** shrinks an exponential search by splitting the items into two halves. The **convex hull trick** removes a whole loop from a recurrence whose transition is linear in something you know at query time. One is about too many subsets, the other about too many transitions.

### Part 1: meet in the middle

Forty items have about `10^12` subsets. Each half has about `10^6`.

### The picture: two tunnels

> [!picture] Two tunnels
> Each team digs its own half and they join in the middle.
>
> | In the picture | In the program |
> |---|---|
> | a tunnel | the list of states of one half |
> | digging | adding one item at a time |
> | a collapsed branch | a dominated state removed |
> | the meeting point | one state from each side |
> | two pointers | one walking up, one down |

![Each half lists its own choices; two pointers join them.](img/mitm.svg)

### The idea in plain words (meet in the middle)

Build, for each half, the list of pairs (weight, value) that are worth keeping: sorted by weight, with value strictly increasing. A state that is heavier but not more valuable than another is useless. Then, as the weight from the first half grows, the best allowed partner from the second half can only move down the list.

### A tiny example by hand (meet in the middle)

Items (weight, value): first half `(3,4)` and `(5,6)`, second half `(4,5)` and `(6,9)`; capacity 10.

> [!pause] Predict before the table: meet in the middle
> Which partner goes with the state `(3,4)`?

<details class="answer">
<summary>Then check</summary>

The heaviest one of weight at most 7, which is `(6,9)`, giving 13.

</details>

{{trace: DP-11/mitm.trace.md}}

The best total is 14, using the whole second half. Notice that the partner index only moves down as the first weight grows.

### The precise version (meet in the middle)

Start with the single state `(0,0)`. For each item, make a shifted copy of the list (only states that still fit), merge the two sorted lists, and drop dominated states while merging. Do this for both halves. Finally walk the first list upward and the second downward.

{{code: DP-11/mitm.teach.cpp region=solve}}

Rules to remember:

1. **Split the items into halves**, not the capacity.
2. **Keep only non-dominated states** (value strictly increasing with weight).
3. **Merge, do not sort again**: both inputs are already sorted.
4. **Use 64-bit** for weights and values.

### Why it works (meet in the middle)

**In one breath.** Every subset is a subset of the first half joined with a subset of the second, and only the best partner for each side matters.

**In more detail.** A state A dominates B when it weighs no more and is worth at least as much. Replacing B by A inside any full solution keeps it feasible and does not lower its value, so B can be thrown away. After pruning, value increases with weight, so for a given state of the first half the best partner is the heaviest one that fits. When the first weight grows, the room left shrinks, so that heaviest partner index never increases. Each pointer therefore walks its list once.

**Check on the tiny example.** The pruned second list is (0,0), (4,5), (6,9), (10,14), and the walk picks 14, 13, 11 and 10 in turn. ✓

### What it costs (meet in the middle)

Each list has at most `2^(n/2)` states, about a million for 40 items. Merging doubles the list per item, so the total work is about twice the final size: `O(2^(n/2))` time and memory. Sorting every list again would add a factor of `n`.

### Example problem E1: the heaviest bag

> **Problem.** Given `n` items with weight and value and a capacity, print the best total value.
>
> Limits: `n ≤ 40` in contests, weights up to `10^12`; `n ≤ 10` in the tests.
>
> Example: capacity 0 with a weightless item still allows that item.

**Plan.** Build the two fronts and join them.

**Testing.** Compared with trying every subset, including zero weights and repeated items.

**Contest version.**

{{code: DP-11/mitm.contest.cpp region=snippet}}

### A worked example of pruning

Suppose the list is `(0,0), (3,4), (5,3)`. The state `(5,3)` is heavier and worse than `(3,4)`, so it goes. Had we kept it, the two pointer walk might pick it as the "heaviest that fits" and report a worse value. Pruning is not only an optimisation; the walk depends on it.

### When the question changes

If the question is "how many subsets have sum at most S", do not prune: keep every subset sum, sort both halves, and for each sum of the first count the partners by a pointer. If it is "is there a subset with sum exactly S", sort one half and binary search. The split is the common part; what you store per half depends on what you ask at the end.

### Memory

Two lists of a million pairs are about 32 MB, comfortable. With `n = 50` each list would hold 33 million pairs, which is usually too much, so look for other structure.

### Part 2: the convex hull trick

The road builder pays a fee `C` for each stop and the square of each stretch. With positions `x_0 = 0 < x_1 < ... < x_n`:

`dp[i] = min over j < i of dp[j] + (x_i - x_j)^2 + C`.

### The picture: the lowest line

> [!picture] The lowest line
> Each earlier stop is a straight line; a query takes the lowest one at x.
>
> | In the picture | In the program |
> |---|---|
> | a line | one earlier index `j` |
> | its slope | `-2 x_j` |
> | its height at zero | `dp[j] + x_j^2` |
> | the query point | `x_i` |
> | a line never lowest | removed for good |

![Only the lower envelope of the lines can ever be optimal.](img/cht.svg)

### The idea in plain words (convex hull trick)

Expand the square: `dp[i] = x_i^2 + C + min_j ( -2 x_j · x_i + dp[j] + x_j^2 )`. The part inside the minimum is a line in `x_i`. So each finished index adds one line, and each new index asks for the lowest line at one point.

### A tiny example by hand (convex hull trick)

Stops at 2, 3, 9 with fee 8.

> [!pause] Predict before the table: convex hull trick
> For the stop at 9, which earlier stop is best?

<details class="answer">
<summary>Then check</summary>

Index 2, at position 3: `17 + 36 + 8 = 61`. That is the table value, the squared distance `(9 − 3)²` and the fee.

</details>

{{trace: DP-11/cht.trace.md}}

The best split point moves forward as `x` grows, which is what lets a queue discard old lines from the front.

### The precise version (convex hull trick)

Slopes `-2 x_j` decrease because positions increase, and queries `x_i` increase. So keep the hull in a deque: pop from the front while the second line is at least as low at `x_i`; pop from the back while the middle line is never the lowest between its neighbours; push the new line.

{{code: DP-11/cht.teach.cpp region=solve}}

Rules to remember:

1. **Expand the transition** into slope times query plus a constant.
2. **Check which side is monotone**: slopes, queries, both, or neither.
3. **Compare intersections without division**, in 128 bits.
4. **Query before adding** line `i`.

### Why it works (convex hull trick)

**In one breath.** The minimum of straight lines is a convex-from-below chain, and monotone slopes and queries let both ends of the chain be trimmed once.

**In more detail.** With lines in order of decreasing slope, line `b` between `a` and `c` is useless when the crossing of `a` and `c` is at or below `b`: at every point one of the neighbours is at least as low. That test is a comparison of two cross products. At the front, once the second line beats the first at `x_i`, it beats it at every larger `x` too, because its slope is smaller, so the first can never win again. Each line is pushed once and popped at most once.

**Check on the tiny example.** At `x = 9` the line of index 2 gives 61 and the line of the start gives 89. ✓

### What it costs (convex hull trick)

`O(n)` after the positions are sorted. Without monotone slopes or queries, use a Li Chao tree or a sorted set of lines with binary search: `O(n log n)`.

### Example problem E2: rest stops

> **Problem.** Positions of `n` spots are given; place stops so that the sum of squared stretches plus a fee per stop is smallest, the last spot being a stop.
>
> Limits: `n ≤ 2·10^5` in contests; `n ≤ 12` in the tests.
>
> Example: a huge fee means a single stretch.

**Plan.** Monotone hull trick.

**Testing.** Compared with the quadratic recurrence.

**Contest version.**

{{code: DP-11/cht.contest.cpp region=snippet}}

### Deciding between structures

| slopes | queries | structure |
|:---|:---|:---|
| monotone | monotone | deque, linear |
| monotone | any | stack plus binary search |
| any | any | Li Chao tree |

The Li Chao tree stores at each node of a segment tree the line that wins at its midpoint and pushes the loser down the side where it can still win. It is short and needs no intersection tests, at the price of a logarithm and a known range of query points.

### Maximising

For a maximum, negate slopes and constants and keep the minimising code, then negate the answer. Writing a second mirrored version invites sign errors.

### Overflow

With positions up to `10^6`, the square is `10^12` and the dp stays within `10^18`. The cross multiplication in the uselessness test multiplies two numbers of that size, which is why it uses 128-bit integers.

### Putting it together

Ask what is large. If the number of items is small (about 40) but weights or values are huge, neither an index-by-weight table nor full enumeration works, and splitting in half does: two lists of about a million states each. If the number of states is large (10^5 or more) but the transition has the form "a number that depends on j, plus a product of something from j and something from i", the lines can be stored in a hull and queried quickly.

The two ideas even combine. A problem may ask for the best subset of one half joined with a subset of the other where the score is a product of the two sums. Then the second half is sorted into a hull and each state of the first half is a query. The merged tool is "meet in the middle, then answer each query with a hull".

### How to recognise each

For meet in the middle, look for a limit like `n ≤ 40` next to weights up to `10^12`. That pairing is a signature. For the hull trick, write the transition and expand any square or product: if every term mixes at most one quantity from `j` with one from `i`, you have lines. A term such as `(x_i - x_j)^3` does not split this way, and the trick does not apply.

### Testing strategy

For both, the slow version is short: every subset, or every pair. Write it first. Random tests with tiny numbers produce ties, equal weights and collinear lines, which are exactly the cases that break a clever version.

### Worked example: deriving the hull from nothing

Start with the recurrence on paper and do not think about geometry yet. For `i = 3` with stops at 2, 3 and 9 and fee 8, the candidates are `j = 0, 1, 2`. Write each as a function of the new position `x` instead of the fixed value 9. Stop 0 gives `0 + x^2 + 8`. Stop 1 gives `12 + (x-2)^2 + 8`, which is `x^2 + 8 + 16 - 4x`. Stop 2 gives `17 + (x-3)^2 + 8`, which is `x^2 + 8 + 26 - 6x`. Every candidate shares `x^2 + 8`, so comparing them means comparing `0`, `16 - 4x` and `26 - 6x`: three straight lines.

Draw them. Near `x = 3` the flat line is lowest. The line `16 - 4x` wins only between `x = 4` and `x = 5`, and after that `26 - 6x` is below both. Since our queries only move to the right, a line that has been overtaken can be thrown away. At `x = 9` the values are 0, -20 and -28, so stop 2 is chosen and `81 + 8 - 28 = 61`.

This derivation is worth doing each time you meet a new transition. Write two candidates for the same target, subtract them, and see whether the difference is linear in something that depends only on the target. If it is, the hull trick applies. If a product of a target quantity and a source quantity appears but neither is sorted, it still applies with a Li Chao tree.

### Worked example: balancing the halves

With forty items split twenty and twenty, each list has at most about a million entries. If the items differ greatly in size, one half may prune far more than the other. A practical improvement is to add each item to whichever list is currently shorter. The join at the end is the same. The result is often two lists far below the worst case, especially when many sums coincide, as they do when weights are small.

### Where the picture breaks

> [!picture] Where the two pictures stop
> Both pictures assume a shape that the problem may not have.
>
> | The picture says | What to remember |
> |---|---|
> | the tunnels always meet | the join step must be fast, or the split buys nothing |
> | halves are equal | skewed splits can balance list sizes better |
> | lines are fixed | a line may not be changed once inserted |
> | the lowest line at x | only minimum or maximum, not the second best |

### Mistakes and misconceptions

> [!watch] Sorting again after every item
> Adding one item gives two sorted lists: the old states, and the old states shifted by the item. Sorting 2^20 states costs about 20 steps per state. A merge costs one or two. For 20 items per half that decides between 0.05 and 1 second.

> [!watch] Keeping dominated states
> One half has the states (3, 4) and (4, 3), as weight and value. With 4 kilos left, the walk takes the heaviest that fits, (4, 3), and misses the value 4. Remove every state that is heavier but not more valuable. After that, "heaviest" and "best" are the same.

> [!watch] Equal weights with different values
> The states (5, 6) and (5, 2) may both survive a filter that compares only weights. Whichever stands last is used. While merging, compare the value with the last kept state and drop the new one unless its value is larger.

> [!watch] Adding line `i` before asking for `i`
> The query then may choose the stop `i` as its own predecessor: distance 0, and a cost built on a value that is not computed yet. The result is too small or random. Ask first, compute `dp[i]`, and add its line afterwards.

> [!watch] Comparing crossing points as decimals
> Two crossings may differ by less than 10^-9 when slopes reach 10^9. A rounded comparison removes a line that is best at one integer point, and one answer in a thousand is wrong. Multiply out and compare whole numbers.

> [!watch] Leaving out the line of the start
> The first stop comes from the empty prefix with cost 0. Without its line, `dp[1]` has nothing to choose from, and every later value has one stop too many. Insert the line for 0 before the loop.

> [!watch] Overflow in the cross product
> With heights up to 10^18 and slope differences up to 10^9, a product reaches 10^27. A 64-bit number ends at about 9·10^18, and the comparison turns around without a warning. Use `__int128` for the two products.

### Check yourself

**1. Predict.** How many states after 20 distinct items at most?

<details class="answer">
<summary>Powers</summary>

About a million: each item is taken or not, so there are at most `2^20 = 1,048,576` subsets. Dominated ones disappear, usually many.

</details>

**2. True or false.** The hull trick needs sorted positions.

<details class="answer">
<summary>Monotone</summary>

For the deque version yes, because it removes old lines only at the front. A Li Chao tree does not care about the order.

</details>

**3. Find the bug.** The front pop uses `>` instead of `>=`.

<details class="answer">
<summary>Ties</summary>

The answer stays correct. With equal values, both lines are equally good, and one extra line stays in the deque.

</details>

**4. What changes if....** the capacity is small and n large?

<details class="answer">
<summary>Table</summary>

Use the ordinary knapsack table: `n` times the capacity steps, and no halves are needed.

</details>

**5. Compute by hand.** Lines of slopes 0 and -2 with heights 0 and 5 cross where?

<details class="answer">
<summary>Solve</summary>

At `x = 2.5`. The lines are `y = 0` and `y = -2x + 5`, equal when `2x = 5`. For integer queries the change happens at 3.

</details>

**6. Explain it back.** Why can a dominated state be dropped?

<details class="answer">
<summary>Swap</summary>

Whatever you add from the other half, the dominator weighs no more and is worth no less. So replacing the dominated state never hurts.

</details>

**7. Cost.** Meet in the middle with 36 items?

<details class="answer">
<summary>Halves</summary>

About 260 thousand states per side, `2^18 = 262,144`, instead of about 69 billion together.

</details>

### Change one thing

Replace the square with the absolute difference. Predict. Then the minimum splits into two cases by the sign, and a running minimum is enough: no hull is needed.

### Variants and extensions

- **Lines in any order.** If neither slopes nor queries are sorted, use a Li Chao tree ([[DP-08.03]]).
- **Slopes sorted only:** binary search on the hull.
- **Counting instead of the best.** Sort the sums of both halves and move two pointers towards each other ([[SRC-09.02]]).
- **Four lists** to save memory (Schroeppel and Shamir).

### What to practise next

- Do the subset example by hand with pruning.
- Write the hull for maximum instead of minimum.
- Continue with divide and conquer optimisation.

### Quick recap

- Huge weights, few items: split the items.
- Prune dominated states.
- Linear transitions: store lines.
- Monotone order gives a deque.
