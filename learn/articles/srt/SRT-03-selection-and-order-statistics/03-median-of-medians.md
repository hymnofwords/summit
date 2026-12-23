---
id: SRT-03.03
title: "Median of medians"
level: L4
hard: false
prereqs: [SRT-03.02]
cues: ["median of medians"]
---

> [!story] A pivot with a guarantee
> A warehouse has a million parcels, and its software must identify a particular weight rank. Randomised Quickselect is usually fast. The engineer, however, needs a bound on the amount of work for every input and every run.
>
> Picking the exact median would be a wonderful way to split the parcels. But finding that median is the same selection problem we are trying to solve. We need a cheaper way to find a pivot that is good enough.

Median of medians constructs a pivot with a guaranteed amount of nearby evidence. It is a deterministic selection algorithm, which means it needs no random choices. Its central insight is worth learning even when you would use the standard library in a contest.

### The picture

> [!picture] Small tables with elected representatives
> Put five parcel labels at each table. Arrange each table's five weights in order. The centre weight represents the group. It has two witnesses no heavier than it and two witnesses no lighter than it.
>
> Gather the representatives and select their middle weight. Any representative at or below that middle gives three original weights known to be at or below the new pivot. Any representative at or above it gives three weights known to be at or above the pivot.
>
> | In the warehouse | In the algorithm |
> |---|---|
> | each table of five | a group of at most five array elements |
> | centre label | group median |
> | meeting of the representatives | recursive selection among medians |
> | chosen representative | pivot value |
> | three witnesses per full table | certified elements on one side of the pivot |

![Groups of five with a central representative and three certified values on each side of the selected representative.](img/groups.svg)

### The idea in plain words

Break the remaining array into groups of five. Find the middle element of each group. Find the middle of those middle elements by applying selection to the smaller list. Partition the original array around that pivot. Since many full groups contribute several values on each side, the remaining interval cannot be too large. Repeat on the interval containing your rank.

### A tiny example by hand

Consider the following fifteen weights. The group boundaries are placed according to their input positions.

| Group | Input | Sorted | Median |
|---|---|---|---:|
| A | 15, 6, 13, 2, 11 | 2, 6, 11, 13, 15 | 11 |
| B | 1, 9, 17, 3, 8 | 1, 3, 8, 9, 17 | 8 |
| C | 20, 4, 12, 7, 10 | 4, 7, 10, 12, 20 | 10 |

The representatives are 11, 8 and 10. Their middle value is 10.

> [!pause] Predict the certified weights
> Before comparing every original weight with 10, find three weights from group B that cannot exceed 10. Find three from group A that cannot be below 10.

Group B supplies 1, 3 and 8. Group A supplies 11, 13 and 15. Group C itself supplies 4, 7 and 10 at or below the pivot, as well as 10, 12 and 20 at or above it. We have a guarantee about six weights in each direction, counting 10 in both directions. Now classify every value.

| Relative to pivot 10 | Values | Count |
|---|---|---:|
| smaller | 6, 2, 1, 9, 3, 8, 4, 7 | 8 |
| equal | 10 | 1 |
| larger | 15, 13, 11, 17, 20, 12 | 6 |

If we need the eleventh smallest, the answer lies in the larger group. The local rank is two because nine values belong to the smaller and equal groups. The six candidates are 15, 13, 11, 17, 20 and 12. Their sorted order is 11, 12, 13, 15, 17, 20. The answer is 12.

The pivot had rank nine. The true median would have had rank eight. Its role was to shrink the problem, so that difference did not matter.

### Verification trace

The finished program gives the same result for the example, as this table shows.

{{trace: SRT-03/3.trace.md}}

### The precise version

Keep the active interval [l,r) and the absolute zero-based index k. If its length is at most five, sort the interval and read a[k]. Otherwise, visit the groups with starting positions l, l+5 and so on. Each group ends at the smaller of start plus five and r.

Sort each small group. Take the element at start plus half its length, rounded down. For an even-sized end group this chooses its upper median. Move that representative into the next position of a prefix reserved for representatives.

The prefix destination l+count is never beyond the current group. For the first group it is the group's beginning. For subsequent groups it falls among the already processed positions. Swapping the representative into that prefix cannot disturb an unprocessed group's values.

After all groups, the prefix [l,l+count) contains exactly one representative per group. Select its element of index l+count/2. This is another call to the same function, but the length is only about one fifth of the length we started with. Use the returned value as a pivot. Three-way partition the whole active interval. Continue on the indicated side, or return the pivot if k lies among equal values.

{{code: SRT-03/selection.hpp region=deterministic}}

The partition is the same operation as in Quickselect.

{{code: SRT-03/selection.hpp region=partition}}

Read the function from the bottom upward once. The small-range code handles the terminating case. The outer while loop handles the rank-selection path. The recursive call inside the loop obtains the pivot from a smaller prefix. The recursive call does not need to restore the order of the representatives because the next partition works on all the original values. Swapping and sorting never create or destroy a value.

### Why it works

First prove correctness independently from running time. Take any nonempty range and any valid target index in that range. Assume that selection returns a correct order statistic for every smaller range. When the size is at most five, sorting gives exactly that order statistic. For a larger range, the representative prefix is smaller than the original. The induction hypothesis says our recursive call returns a value from that prefix at its requested rank. That value is present in the original range.

The partition around it separates the collection into smaller, equal and larger values. Using the invariant from [[SRT-03.01]], the target must belong to exactly one of the three position blocks. Returning the pivot in the equal block is correct. Continuing elsewhere preserves the requested order statistic, discards at least the pivot and keeps a strictly smaller range. Therefore the algorithm always terminates, and by induction its returned value is correct.

Now prove that the pivot discards enough values. Suppose there are m active elements. There are g = ceil(m/5) groups, at most one incomplete. The selected representative is an upper median of the g representatives. At least floor(g/2) of the representatives are at most it, and at least floor(g/2) are at least it. This weaker symmetric bound is convenient for both even and odd g.

Ignore the incomplete group because it might contain fewer than three useful witnesses. Among the full groups, at least floor(g/2)-1 have representative at most the pivot. Each of these has three elements at most that representative, including the representative itself. The groups were disjoint when we formed them. Their witnesses are therefore distinct array entries. We can count them even though subsequent swaps have moved their locations.

The same reasoning establishes at least 3(floor(g/2)-1) elements at least the pivot. Since g is at least m/5, this lower bound is at least 3m/10 minus a constant. The number strictly smaller than the pivot is at most m minus the number at least the pivot. The number strictly larger is at most m minus the number at most the pivot. So either strict side has at most seven tenths of m plus a constant elements.

The equal group is essential for duplicates. If many elements equal the pivot, the certified numbers may overlap. We do not add the two bounds together and claim they are disjoint. Instead, use each bound to rule out one strict side. This still bounds the size of the side where selection continues. For an all-equal input, both strict sides are empty and the pivot is the answer.

The proof also explains why moving medians to the front does not invalidate the counting argument. Membership in a particular original group is used to certify a relationship between values. Moving those values changes positions but does not change the relationship.

### What it costs

Sorting a group of five takes bounded work, because five is fixed. There are about m/5 groups. Collecting medians therefore takes O(m) time. Partitioning also costs O(m). The computation of the pivot takes T(ceil(m/5)). The next selection step takes at most T(7m/10 + C), for some constant C that accounts for group rounding.

Together these yield an upper-bound recurrence.

T(m) <= T(ceil(m/5)) + T(7m/10 + C) + c m.

The two fractions add to nine tenths. This is the part that makes the result different from an ordinary sorting recurrence. There is a smaller total subproblem size at the next recursive level. For sufficiently large m, the additive constants can be absorbed by choosing a cutoff. Past this cutoff, the sum of both subproblem sizes is at most 0.95 m.

To check a formal linear bound, suppose T(x) <= A x for all smaller x, with A large enough to cover a fixed range of small sizes. Then the recurrence gives T(m) <= 0.95 A m + c m. Choose A at least 20c, so the last term fits inside the remaining 0.05 A m. This gives T(m) <= A m. Induction establishes worst-case O(m).

Every algorithm for arbitrary ranks must be prepared to inspect every value in an input where an unseen value could affect the answer. For example, finding the minimum requires examining each entry. Linear work is therefore a useful optimal worst-case target for general selection.

Our function uses an in-place active interval. The continuation on one strict side uses the while loop rather than a second recursive call. The recursive call for the median prefix decreases the size by a constant factor once the size exceeds the base case. The maximum depth is O(log n). Working storage outside the vector is correspondingly small, including the stack frames used by sorting fixed-size groups. An implementation using separate vectors for medians would need additional storage, but its asymptotic time can still be linear.

The linear bound does not establish that median of medians is faster than randomised Quickselect on ordinary inputs. Finding representatives and recursively locating a pivot costs additional comparisons. For a small array, sorting may require fewer operations than constructing a large hierarchy of pivots. A good implementation uses a small-range base case to keep overhead manageable.

### Example problem E1: A reliable inspection cutoff

A factory must inspect the seven lightest of thirteen packages by weight. Its weights are 18, 3, 14, 8, 2, 17, 12, 4, 21, 9, 11, 6, 24. The task asks for the maximum permitted weight among those seven packages. The selection index is six.

Group the first five, the next five and the final three. The first sorted group is 2, 3, 8, 14, 18, giving representative 8. The second sorted group is 4, 9, 12, 17, 21, giving representative 12. The last sorted group is 6, 11, 24, giving representative 11. The median of 8, 12 and 11 is 11.

Before reading further, count the values below eleven. There are 3, 8, 2, 4, 9 and 6, so there are six. The pivot occupies rank seven because no other value equals it. Our target is among the equal values. Return 11. Sorting all thirteen weights would verify the result, but selection knows enough after a single partition at this level.

Now imagine the weight 24 changes to 1. The representative of the last group changes from 11 to 6. The new list of representatives is 8, 12, 6, so the pivot changes to 8. There are fewer than seven values at or below 8. We must continue on the larger group. Nothing in the algorithm requires either pivot to be the true median. It only requires a provably useful split.

### Example problem E2: What if groups have size three?

A friend proposes making groups of three. Each representative then has two witnesses at or below it and two at or above it. There are about n/3 representatives. Half of them are on each side of the selected pivot. The guaranteed discarded fraction is about one third of the original input. The surviving side can have about two thirds of the input.

The two subproblem fractions become 1/3 and 2/3. Their sum is one. This analysis yields a recurrence bounded by O(n log n), because each recursion level can have a linear total size and logarithmic depth. It does not prove a linear worst-case bound for this version. It also does not prove that every input takes n log n work.

Try group size seven instead. Each full group supplies four witnesses. There are about n/7 groups. Half supply witnesses on a given side, so each side has at least about 2n/7 witnesses. The surviving fraction is at most about 5/7. The recursive pivot fraction is 1/7. Their sum is 6/7, which is below one. The same style of argument proves linear worst-case work. The fixed group sort costs a different constant.

This exercise explains why five is a popular group size. It is small enough to sort quickly and large enough for a convenient linear bound from this proof. You should choose a group size using the actual guarantee you need, rather than assuming a smaller group always means a faster algorithm.

### Where the picture breaks

A representative is chosen from a table without changing the weights on that table. In the in-place program we swap representatives into a prefix. The old physical grouping no longer exists as adjacent array positions. The witness proof depends on relationships established before those swaps. It would be a mistake to count witnesses by examining arbitrary groups of five after the prefix has been compacted.

The warehouse story also makes it tempting to think that every representative has exactly two heavier and two lighter parcels. Equal weights weaken that assertion. Our bounds use at most and at least, which remain valid even for equal values.

### Mistakes and misconceptions

> [!watch] Taking the average of the representatives
> For representatives 1, 2, 100, the arithmetic mean is outside the set of input values. It has no rank guarantee comparable to the median. Select an actual middle representative.

> [!watch] Sorting all medians
> From 1,000,000 elements arise 200,000 medians. If you sort them, this step costs `n log n`, and the linear time is lost. You need only **their** median, so call the same method on them.

> [!watch] Ignoring an incomplete final group
> If the group has one item, it has no two other witnesses. Include its median in the computation if desired, but exclude it from the full-group counting guarantee.

> [!watch] Losing the original target
> Selecting a median of representatives uses its own target index. Restore the purpose of the outer call after the pivot returns. Its target k does not become the representative index.

> [!watch] Relying on strict inequalities with duplicates
> For an all-equal array no value is strictly smaller or larger than the pivot. The non-strict witness bounds and a three-way partition handle this case.

> [!watch] Adding recursive costs as if they were sequential fractions of the surviving side
> The pivot call and the continuation both count towards time. Include both T(m/5) and T(7m/10 + C).

> [!watch] Expecting the groups of five to stay in place
> You move the medians to the front, and then read "group 3" from places 10 to 14. Other elements stand there now. The proof speaks about the original groups, not about places. After collecting the medians, do not use the groups any more.

### Check yourself

Why is the chosen pivot present in the original array?

<details class="answer">
<summary>Trace its origin</summary>

Each representative is copied by swapping an existing value into the prefix. Recursive selection returns one of those values. No arithmetic mean or new value is constructed.
</details>

For ten full groups of five with distinct values, what simple bound does each half of the representatives give?

<details class="answer">
<summary>Three witnesses per group</summary>

At least five representatives are at most the upper median and at least five are at least it. In each direction there are at least fifteen original elements with the corresponding non-strict relationship.
</details>

Why does the proof need a constant in the surviving fraction?

<details class="answer">
<summary>Groups and rounding</summary>

The final group may be incomplete. The median rank may round up or down. Ignoring that incomplete group and allowing rounding costs only a bounded number of witnesses.
</details>

What happens for twenty copies of 4?

<details class="answer">
<summary>The equal group</summary>

Every representative is 4. The pivot is 4 and the equal group covers every index, so the outer call returns 4 immediately after partitioning.
</details>

Can the target rank be the minimum even if the algorithm computes several medians?

<details class="answer">
<summary>Two separate questions</summary>

Yes. Finding the representative median is a helper computation used to choose a pivot. The outer call keeps its original minimum rank.
</details>

Which fraction makes the linear proof succeed?

<details class="answer">
<summary>Add the subproblem sizes</summary>

About one fifth for computing the pivot plus at most seven tenths for continuing selection. Their sum is nine tenths, less than one.
</details>

### Change one thing

Take the fifteen-weight example and request rank nine instead of eleven. The first partition places the pivot at rank nine, giving 10. No strict side needs selection. Request rank one and the same pivot sends us to the smaller group of eight weights instead. That group contains 1, which is the eventual answer. The work bound allows either target because the witness argument bounds both sides.

### Variants and extensions

A selection function can use a fast pivot strategy first and switch to deterministic selection if it spends too much partition work. For a genuine worst-case linear guarantee, monitor total work rather than only depth. Each partition costs its active length. If their cumulative cost exceeds a constant times the original length, apply a worst-case linear method to the remainder. A depth limit alone can permit a logarithmic number of very expensive partitions.

Another approach for a small target rank is to discard candidates using tournament-style pair comparisons. The best method depends on whether the rank is known near an extreme or may lie anywhere. See [[SRT-03.01]] for the comparison savings of minimum and maximum procedures.

### Quick recap

Five-element groups yield representatives. Their median certifies roughly three tenths of the original values on each side in non-strict order. Partitioning into strict sides and an equal block preserves correctness even with duplicates. Accounting for the representative call and the remaining rank call yields worst-case linear time.
