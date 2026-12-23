---
id: SRT-03.01
title: "Quickselect"
level: L4
hard: false
prereqs: [LNG-18]
cues: ["quickselect"]
---

> [!story] One time from a crowded race
> The organisers have collected a million finishing times. They want to give a certificate to the runner at position 20,000 when the times are arranged from shortest to longest. They need the time printed on the certificate. They have no use for the rest of the ranking.
>
> You could sort all the times. For a million values, a rough estimate of the number of comparison steps is a million times twenty. That may fit the limit, depending on the machine, but much of that work gives an ordering that nobody asked for. Can one pass rule out a large part of the field?

An **order statistic** is a value at a specified position in the sorted collection. Equal times occupy separate positions. For times 8, 3, 8, 2 the sorted order is 2, 3, 8, 8. Both position three and position four give 8. The first order statistic is the minimum. For an odd number of values the median is the middle position. For an even number, decide whether the problem wants the lower median, the upper median or an average. The first two are order statistics. The average might never occur in the input.

Quickselect finds one order statistic by repeatedly dividing the remaining candidates. You will learn how to keep the requested rank meaningful while the candidates move around.

### The picture

> [!picture] Three trays at the finish line
> You hold a time slip picked from the pile. Suppose it says 65 seconds. Put slips for times below 65 into a left tray, times exactly 65 into a middle tray and times above 65 into a right tray. Count the slips in each tray. You can now determine which tray contains the requested rank without arranging the slips inside any tray.
>
> | At the finish line | In the algorithm |
> |---|---|
> | the reference slip | pivot value |
> | left tray | values smaller than the pivot |
> | middle tray | values equal to the pivot |
> | right tray | values larger than the pivot |
> | certificate position | target rank |
> | putting away two trays | narrowing the active interval |

![Three groups after partition, with a requested rank inside the equal group.](img/trays.svg)

### The idea in plain words

Select a reference value from the candidates. Separate smaller, equal and larger values. The number of slips in each group determines where the requested position lies. Work only on the group that can contain that position. If the position is within the equal group, the common value is the answer.

### A tiny example by hand

Take the seven values 9, 4, 7, 4, 2, 8, 4. We need the fourth smallest, so the target index is 3 when counting from zero.

Suppose our first pivot is 7.

| Group | Values | Possible positions (one based) |
|---|---|---|
| smaller | 4, 4, 2, 4 | 1 to 4 |
| equal | 7 | 5 |
| larger | 9, 8 | 6 to 7 |

> [!pause] Which tray stays?
> Before continuing, decide whether the fourth smallest could be 7.

It cannot. There are already four values strictly below 7. Keep the smaller group. The target remains its fourth smallest. Pick pivot 4 next. The smaller group contains 2, the equal group contains three copies of 4, and the larger group is empty. Position four belongs to the equal group, so the answer is 4.

Notice that the result is determined by counts. The order within the smaller group never mattered. A full sort gives 2, 4, 4, 4, 7, 8, 9, which confirms our prediction.

### Verification trace

The finished program gives the same result for the example, as this table shows.

{{trace: SRT-03/1.trace.md}}

### The precise version

Keep the candidates in the half-open interval `[l,r)` of a vector. The left index belongs to the interval and the right index is the first excluded position. Use the absolute target index `k`, obtained by subtracting one from the requested rank. At every iteration maintain `l <= k < r`.

Three-way partitioning rearranges the interval using three moving boundaries. Call them low, scan and high. Before each iteration, everything from l to low is smaller than the pivot. Everything from low to scan equals it. Everything from scan to high still needs inspection. Everything from high to r is larger.

When the inspected value is small, exchange it with the first equal element and advance both low and scan. If these positions coincide, the exchange is harmless. When the value is equal, advance scan. When the value is large, move high left and exchange the inspected value with the value at high. Do not move scan yet. The arriving value has never been classified.

{{code: SRT-03/selection.hpp region=partition}}

When scan meets high there are no unknown values. The boundaries low and high split the interval into the three trays. If k is below low, set r to low. If k is at least high, set l to high. Otherwise return the pivot.

{{code: SRT-03/selection.hpp region=quick}}

The function expects a nonempty vector, a valid zero-based rank and a random engine. It modifies the vector. Seed the engine once. In a contest you may choose a changing seed to make precomputed hostile inputs less effective. The proof of expected time assumes uniform random choices in each active interval. A fixed seed is useful when reproducing a failed test.

Follow the code with l equal to zero and r equal to seven. If the boundaries from our first example are 4 and 5, k equals three. The new r is four. Notice that k has not moved. If we instead asked for position six, the target index would be five. The new l would be five, and k would remain five. The local rank would have become one. We avoid computing that local rank at all.

### Why it works

The important invariant is that the desired order statistic lies in the active interval. Values in the discarded prefix are at most every active value. Values in the discarded suffix are at least every active value. Within the interval no ordering is required.

Before the first iteration the prefix and suffix are empty, so both statements hold. Partitioning only swaps values and therefore preserves the collection. The number of small, equal and large values gives their exact blocks in a hypothetical sorted order. If k belongs to the small block, every value in the other two blocks is too large for an earlier position. Discard those blocks. The prefix is unchanged. The enlarged suffix satisfies the invariant. If k belongs to the large block, the symmetric argument gives a valid enlarged prefix. If k belongs to the equal block, every possible arrangement of that block gives the pivot at k. Returning it is correct even if its copies came from different positions in the original input.

The pivot is copied from the active interval. Consequently the equal block contains at least one element. Whenever the algorithm continues, it removes that entire block. The size of the remaining interval strictly decreases. Since the size is a positive integer and the target stays inside, eventually the target must belong to an equal block. The loop terminates.

Check this against the race. The first discarded suffix contains 7, 8 and 9. Every value still active is no greater than 7. Within the active interval the second equal group occupies positions two through four. The original target is still position four. We have a direct reason to return 4 without further processing.

### What it costs

A partition handles each unknown position once. A swap with high shortens the unknown interval even though scan stays still. The total partition work for an interval of size m is proportional to m. The algorithm has constant extra working storage besides the vector and the random engine. It uses a loop, so a long sequence of bad pivots cannot fill the call stack.

If each pivot keeps at most half the candidates, the work is proportional to n plus n/2 plus n/4 and so on. That sum is less than twice n. We do not need every pivot to be that good. We need a positive probability of making a useful reduction.

To see why the expected cost is linear, imagine labelling equal values with distinct temporary ranks. At least half the rank positions, up to rounding, lie between the first and third quarters. A pivot from the middle ranks leaves at most about three quarters of the original candidates. Equal values can only enlarge the middle group and make the reduction better. Call such a pivot helpful.

Measure progress in phases. The first phase begins with at most n candidates and ends once at most about three quarters of n remain. During any iteration that has not yet ended the phase, a helpful pivot has probability bounded below by a positive constant. Therefore the expected number of iterations in a phase is bounded by a constant. Each iteration in this phase costs at most a constant times n.

The next phase has a maximum size around three quarters of n. The same conditional probability argument applies, even though the earlier choices changed the interval. The expected work over all phases is bounded by a constant times the geometric sum n + 3n/4 + (3/4)^2 n + ... . This is O(n). Small intervals affected by rounding cost a constant amount. This argument concerns the expectation over the algorithm's own random choices for a fixed input.

In the worst case, the pivot is always the smallest remaining value and the target is the largest. The interval loses one value each time. The sum n + (n-1) + ... + 1 is n(n+1)/2. For a million values that is 500,000,500,000 candidate inspections in this model. Randomisation makes such behaviour unlikely but does not give a deterministic linear upper bound. When the guarantee itself is required, see [[SRT-03.03]].

### Example problem E1: A cutoff for repairs

A garage can service five machines today. Their repair times are 15, 4, 12, 9, 4, 3, 18, 8 and 6 minutes. Every repaired machine counts equally. The garage wants the largest duration among the five shortest jobs. It does not need the sequence of repair jobs.

The fifth smallest is the requested value. If we take pivot 9, the smaller values are 4, 4, 3, 8 and 6. That is exactly five candidates. The equality group contains 9. The target lies in the smaller group, and within it the target is its largest value. Pick pivot 4 next. There is one smaller value, two equal values and two larger values, 8 and 6. The fifth position must lie in the larger group. With pivot 6, there is a single larger value, 8. The algorithm returns 8 at the fifth global position.

What if the manager actually wants the five individual machine numbers? The cutoff alone is insufficient when there are ties. Keep all machines with durations below the cutoff. Fill the remaining slots using machines at the cutoff, in the stated tie order. If the problem asks for their IDs in increasing order, sort those IDs afterwards.

This is a common separation between locating a boundary and reporting all items on one side of it. Choosing the cutoff can take expected linear time. Scanning the input to collect machine IDs costs another linear pass, provided we kept the relation between IDs and durations. A vector of times alone loses that relation if you rearrange it.

### Example problem E2: One median in many windows

You are asked for the median of every consecutive window of odd length 101 in a sequence of two million sensors. Your first thought may be to use quickselect for each window. A single call is fast. But there are nearly two million windows, and each call examines up to 101 values even with good pivots. That is around two hundred million values inspected before further partition steps. If the window length grows to a hundred thousand, the work becomes much larger.

The clue here is overlap. When the window moves by one step, only one value leaves and one arrives. Rebuilding the full window loses information. An ordered data structure supporting insert, erase and a median query is better suited. The rank concept remains the same. The method of maintaining it changes.

When the question gives one static array and one arbitrary rank, selection is a strong choice. When the question repeatedly changes the array, make a list of the operations you must support before choosing an algorithm. This small habit prevents an efficient single-call method from becoming an expensive whole-program method.

### Where the picture breaks

The trays suggest that we allocate three new containers each time. The program instead keeps three regions inside one vector. The boundaries are indices, not trays with fixed capacities. Moving a slip to its tray may move another slip into the unknown region. In particular, a large value swapped towards high does not tell us anything about the incoming value. The physical analogy also has no notion of a seed or a probability distribution. The running time proof needs the actual pivot selection rule.

### Mistakes and misconceptions

> [!watch] Reading position as an index
> The first smallest of 7, 3 is 3. Index one of its sorted order is 7. Convert a one-based rank once at the entry point.

> [!watch] Forgetting equal values
> For 5, 5, 5 the median is 5. A partition that repeatedly keeps all equal values in an unchanged active range can loop forever. Form an equal group and stop when it contains the target.

> [!watch] Advancing scan after moving a large element
> In 9, 3, 1 with pivot 3, the first swap moves 1 into index zero. Advancing scan skips 1. Keep scan at zero until the incoming element is classified.

> [!watch] Mixing local and global ranks
> After discarding four smaller elements, global index five remains five in an in-place interval beginning at four. Subtracting four as well would select an index outside that interval. Pick one convention and use it throughout.

> [!watch] Saving a reference to the pivot cell
> If the first cell contains 9 and a later swap replaces that cell with 2, a reference to it changes during partition. Copy the actual pivot value before moving anything.

> [!watch] Assuming the rest is sorted
> For 3, 1, 2, choosing pivot 3 may leave the smaller group in either order. Selection promises a value and a partition. Sort the relevant range separately if the output requires an ordering.

> [!watch] Treating average time as a limit
> A minimum-pivot sequence on an ascending list can keep almost the entire interval. Expected linear work is an expectation. A guaranteed limit needs a different argument.

### Check yourself

What are the second and third smallest values of 10, 4, 4, 1?

<details class="answer">
<summary>Count the duplicates</summary>

The sorted sequence is 1, 4, 4, 10. Both requested positions contain 4. Equal values occupy separate rank positions.
</details>

If a partition of nine candidates produces two smaller, four equal and three larger values, which one-based ranks are solved immediately?

<details class="answer">
<summary>Locate the middle block</summary>

Ranks three through six. The two smaller values fill ranks one and two. Four positions then belong to equal values.
</details>

Why is it safe to reduce r to low when k is smaller than low?

<details class="answer">
<summary>Look at excluded positions</summary>

All values at low and later in the active interval are at least the pivot. The low-l smaller values occupy the earlier rank positions. Since k belongs to those earlier positions, the value at k must survive in the smaller block.
</details>

Which boundary always moves during classification of an unknown value?

<details class="answer">
<summary>Measure the unknown region</summary>

Either scan increases or high decreases. Thus the length high-scan drops by one at every step.
</details>

Does a pivot have to equal the median?

<details class="answer">
<summary>Separate correctness from cost</summary>

No. Any present value gives correct counts. A reasonably central pivot makes the remaining work small.
</details>

If your partition produces a correct answer but sometimes takes quadratic time, is the correctness proof broken?

<details class="answer">
<summary>Two different guarantees</summary>

The partition and rank invariant can still prove correctness. The pivot choices determine how many values are discarded. Analyse those separately.
</details>

### Change one thing

Change the first example's requested rank from four to six. The group containing the target is now the larger group after pivot 7. Its two values are 9 and 8. The first of these in sorted order is 8. In a local-rank implementation subtract five, giving rank one. In our absolute-index implementation keep index five and begin the active interval at five. Both conventions produce 8.

### Variants and extensions

For the minimum, scan the array once and update the smallest value so far. Finding both extrema can save comparisons by comparing values in pairs first, then comparing the smaller with the current minimum and the larger with the maximum. For the second smallest among distinct values, a knockout tournament records which values lost directly to the eventual winner. The second smallest must be among those direct losers. A balanced tournament uses n-1 comparisons to find the winner and at most ceil(log2(n))-1 further comparisons to find the best direct loser.

For many independent ranks from one immutable array, sorting once may pay for itself. For a small batch of quantiles, partition around a central requested rank and recurse on the ranks to either side. The sum of expected partition work across a balanced rank recursion is O(n log(q+1)) for q requested positions. Weighted ranks require counts of weight instead of counts of items, which we develop in [[SRT-03.04]].

### Quick recap

Partition around a present value, compare the target index with the equal block boundaries, and retain the only possible interval. Copy the pivot, preserve duplicates and remember that the vector is modified. Random pivots give expected linear time. The rank invariant proves the result; the distribution of pivots proves the expected cost.
