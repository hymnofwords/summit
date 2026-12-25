---
id: BITS-03.02
title: "AND/OR over ranges change at most about 30 times"
level: L4
hard: false
prereqs: [BITS-03.01]
cues: ["AND/OR over ranges change at most about 30 times"]
---

> [!story]
> A device records a feature mask once per second. An engineer asks how many consecutive intervals have a bitwise OR equal to a particular alarm code. There are n(n+1)/2 nonempty intervals. For two hundred thousand readings, that is 20,000,100,000 intervals. Each interval might seem to require its own computation. However, as you extend an interval leftwards, a bit in an OR can only turn on once. This severely limits how many different OR values occur for intervals ending at the same position.

### The picture

> [!picture] A wall of lamps that only turn on
> Look at all intervals ending at today's reading, beginning with the one-element interval. Move the left endpoint backwards one step at a time. Every newly included reading may light another lamp. A lamp that is already on stays on. Several moves may leave the exact same display, so you can store that display together with the count of starts that produce it.
>
> | In the situation | In the method |
> |---|---|
> | lamp | one set bit |
> | new reading added | extend interval |
> | unchanged display | equal OR value |
> | counter beside a display | number of interval starts |

![OR states for intervals ending at the last item of 1,2,2,4, grouped by equal OR.](img/02.svg)

### The idea in plain words

Fix the right endpoint. Consider its possible starting positions in order from nearest to farthest. The bitwise OR can gain one bits as the interval expands but cannot lose them. Consequently it changes at most W times for W-bit values. AND has the reverse property; it can lose one bits but cannot gain them.

Group consecutive starting positions that give the same mask. Store the mask and how many starts produce it. When the next reading arrives, extend the old groups by combining each mask with the new value, add a new one-element interval, and merge equal neighbours.

### A tiny example by hand

Take readings 1,2,2,4, written as 001,010,010,100. We process all intervals ending at each right endpoint. The states are ordered from shortest interval to longest interval.

| Right endpoint | Compressed OR states (value,count) |
|---|---|
| 1 | (1,1) |
| 2 | (2,1), (3,1) |
| 3 | (2,2), (3,1) |
| 4 | (4,1), (6,2), (7,1) |

> [!pause] Where does count two for OR six come from?
> List the intervals ending at the last value and starting at either of the two readings equal to two.

The intervals are [2,4] and [2,2,4]. Both have OR six. They are distinct intervals and therefore count separately. The last row represents four possible starts, exactly as expected for the fourth right endpoint.

Suppose the target OR is two. At right endpoint two there is one matching interval. At endpoint three there are two. No other endpoint matches. The total is three. We never enumerated all four intervals of the last row individually.

### The precise version

Let the previous state hold all nonempty intervals ending at the preceding position, in decreasing start order, grouped by equal OR or AND. To append a new value x, start the next state with (x,1), representing the singleton interval.

For each old group (v,c), compute v OR x for OR or v AND x for AND. If the result equals the mask of the last group in the new state, add c to that group's count. Otherwise append a new group. Return the resulting vector.

{{code: BITS-03/bits.hpp region=ranges}}

To count ranges with a specified mask, add the counts of all matching groups at each endpoint. The function accepts a boolean selecting OR or AND. The result can be quadratic in n, so counts and the answer are unsigned 64-bit integers.

Why is adding a new singleton necessary? Extending previous intervals cannot produce the interval that begins and ends at x. It was not present at the earlier endpoint. Conversely, every non-singleton interval ending at x is the extension of exactly one interval ending immediately before x.

{{code: BITS-03/bits.hpp region=greedy}}

The greedy mask procedure from [[BITS-03.01]] uses the same underlying containment relation, but applies it to a selection of items. The range technique exploits containment along nested intervals. Keep these two settings separate.

### Why it works

For any nested intervals ending at the same point, the OR of the longer interval contains all set bits of the shorter interval. Extending by an element x computes v OR x, which can only change a zero to one. Whenever the mask changes, at least one previously zero bit becomes one. There are at most W such changes. Therefore the sequence has at most W+1 distinct groups, including the initial mask. The true bound may be smaller depending on how many bits are already set in the singleton.

The AND argument is symmetric. Along the sequence of larger intervals, AND loses bits or stays unchanged. Each strict change removes at least one set bit. There are at most W strict changes. Both sequences are ordered by bit containment, even if the numeric changes themselves are very large.

Now prove that the update preserves the complete set of intervals and their multiplicities. At the first element, there is one interval, correctly represented by (a[0],1). Suppose the state is correct at the previous endpoint. Every interval ending at the new endpoint is either the singleton or an extension of one unique old interval. All intervals in an old group share the same bitwise result v. Extending every one by x gives the same result v OR x (or v AND x). Thus the group count c remains exactly the number of represented starts.

The updated masks still form a containment chain. If u's set bits are contained in v's set bits, then u OR x is contained in v OR x, and u AND x is contained in v AND x. Therefore applying a fixed new mask preserves the order by containment. Equal results cannot be separated by a distinct intermediate mask. Merging only adjacent equal results is sufficient. No count is lost because a merge adds the old multiplicities.

This establishes the invariant by induction. Summing matching counts at each endpoint counts each nonempty interval exactly once, since every interval has a unique right endpoint.

### What it costs

At each endpoint the old and new vectors have at most W+1 entries. Processing all groups costs O(W). Across n endpoints, total time is O(nW), with O(W) extra working memory. For 30-bit values and n=200,000, at most around 6.2 million group entries need inspection in the worst-case counting bound. This is an asymptotic bound rather than an exact performance measurement.

The maximum possible number of matching intervals is n(n+1)/2. For n=200,000 the total is 20,000,100,000, which does not fit a signed 32-bit integer. Use an adequate count type even if the masks themselves fit in a smaller type.

If you need the shortest interval achieving a mask at each endpoint, replace the group count with information such as the nearest start index and update the merge accordingly. If you need the sum of the number of matching starts, multiplicity is essential. If you only need distinct mask values anywhere, insert each compressed mask into a set. The number of states per endpoint is small, but the global set can still grow up to the number of possible masks.

### Example problem E1: AND equal to the complete test flag

Readings are 7,6,3,2. Count the intervals whose AND equals two. The compressed states are:

| End | AND groups |
|---|---|
| 7 | (7,1) |
| 6 | (6,2) |
| 3 | (3,1),(2,2) |
| 2 | (2,4) |

At the third endpoint, singleton 3 has AND three. Extending 6 gives 6 AND 3=2 for both earlier starts. Thus there are two matching intervals. At endpoint four every interval has AND two, so there are four more. Total six.

Verify by listing the matching intervals for this small input. Ending at 3 they are [6,3] and [7,6,3]. Ending at 2 they are [2], [3,2], [6,3,2], and [7,6,3,2]. The counts match.

A common failure is accidentally computing OR in an AND task. For the same values the OR chain grows with longer intervals, whereas the AND chain shrinks. Check the expected direction after every transformation when debugging.

### Example problem E2: OR exceeding a threshold

A system counts all intervals with numeric OR at least a given threshold T. The compressed algorithm remains useful: for each endpoint, sum the counts whose masks satisfy v>=T. Because OR only gains set bits as the interval extends, the numeric OR is nondecreasing along the start sequence. Therefore a threshold test is also monotone over that sequence.

If the problem instead asks for the smallest length of an interval whose OR contains a required set of permissions, the compressed state can store the shortest length associated with each mask. Alternatively a sliding-window approach with per-bit occurrence counts may work because OR can be maintained while adding and removing endpoints. Each bit stays on as long as its count of selected values having that bit is positive.

For AND, a sliding window can instead count how many current values lack each bit. A bit belongs to the AND exactly when no value in the window lacks it. Which algorithm is best depends on the required output and whether the threshold condition supports a monotone pointer movement.

### Example problem E3: Why XOR is different

The bitwise XOR of an interval can toggle a bit repeatedly. With a sequence containing only mask one, extending the interval flips the lowest bit each time. Some inputs produce many different XOR values across nested intervals. The bound of W+1 distinct values does not hold for XOR.

Instead use prefix XOR. If P[i] is the XOR of the first i items, the XOR of a half-open interval [l,r) is P[l] XOR P[r]. Each included earlier prefix value appears twice and cancels. Counting intervals with target XOR can then be reduced to finding earlier prefix values equal to P[r] XOR target, using a frequency map. This is the pair-count principle in [[BITS-03.03]].

### Where the picture breaks

The lamp wall represents the OR of a window while it expands in only one direction. Removing an earlier reading can turn lamps off again. The state compression depends on nested intervals with a fixed endpoint. It does not say arbitrary interval OR queries can be updated by clearing the bits of the removed value.

### Mistakes and misconceptions

> [!watch] Storing distinct values without counts
> For the readings `1 2 2 4`, two intervals end at the last place and have the OR 6: `2 4` and `2 2 4`. If you store only the value 6, you count one. The values are few, but each can stand for many starts. Keep pairs of value and count.

> [!watch] Forgetting the interval with one element
> When 4 arrives, the old states are extended to 6 and 7. The interval that consists only of the 4 has no older one that it could come from. Without it, one value per position is missing. Add `(a[r], 1)` in each round.

> [!watch] Merging only identical old masks
> The old masks are 1 and 3, and the new reading is 2. `1 | 2 = 3` and `3 | 2 = 3`: two different masks have become equal. If you merge before the OR, two groups with the value 3 remain, and the list can grow. Compute the new values first, then merge equal neighbours.

> [!watch] Expecting the same limit for XOR
> OR only gains bits, so it changes at most about 30 times. XOR can switch the same bit on and off again. For 1, 2, 4, 8 … or random values, almost every start gives a new value. Use prefix XORs and count pairs instead.

> [!watch] Counting intervals in 32 bits
> For 100,000 elements there are 5,000,050,000 intervals, and all may have the wanted value, for instance if all elements are equal. An `int` ends at about 2·10^9. Use `long long` for the answer; the counts per state may stay small.

> [!watch] Sorting the states by value
> The states stand in the order of the start positions, from near to far. In this order equal values are neighbours, and one pass merges them. If you sort or shuffle them, later questions such as "the shortest interval" lose their positions. Keep the order.

> [!watch] Dropping the value 0
> For `0, 0, 5` three intervals have the OR 0: two single ones and one of length 2. Code that skips "empty" masks loses them. For AND, 0 is even the usual end state. A value of 0 is a value like any other.

### Check yourself

Why can an OR chain change at most W times?

<details class="answer">
<summary>Count newly set bits</summary>

Each change turns on at least one bit that cannot turn off during expansion.

</details>

What does a group (6,2) mean?

<details class="answer">
<summary>Multiplicity</summary>

Two different starting positions give the value six. They share one group, because equal values behave alike in every later step.

</details>

How many intervals end at zero-based index i?

<details class="answer">
<summary>Choose a start</summary>

`i + 1`, one for each start from 0 to `i`. The counts in the state must add up to this number, and that is a good test.

</details>

For AND, which direction do bits change?

<details class="answer">
<summary>Nested larger intervals</summary>

Bits can disappear, but cannot reappear as more values are included.

</details>

Why can neighbouring equal masks be merged?

<details class="answer">
<summary>Same future behaviour</summary>

Equal masks give equal results with every later value, so they never separate again. Add their counts.

</details>

What is the maximum total matching intervals for n items?

<details class="answer">
<summary>All nonempty intervals</summary>

`n(n + 1)/2`, all intervals, for instance if all values are equal.

</details>

### Change one thing

Change the last element in the OR example from four to two. The last row becomes (2,3),(3,1), because the new singleton and the two previous starts with mask two merge.

### Variants and extensions

Range gcd also has small chains because a strict positive divisor reduction at least halves the value, with separate handling for zero. This enables similar compressed endpoint states. The proof must use the chain property of the particular operation.

### Verified program outputs

Here is what the finished program printed on some small cases. The input column shows the values in the order the program reads them.

{{trace: BITS-03/02.trace.md}}

### Quick recap

At a fixed endpoint, nested AND or OR masks form a containment chain with O(W) distinct values. Transform previous groups, add the singleton, merge equal neighbours and preserve multiplicities.
