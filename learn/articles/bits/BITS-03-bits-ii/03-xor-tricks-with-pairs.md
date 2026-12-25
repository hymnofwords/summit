---
id: BITS-03.03
title: "XOR tricks with pairs"
level: L4
hard: false
prereqs: [BITS-03.02]
cues: ["XOR tricks with pairs"]
---

> [!story]
> A network engineer records a numeric identifier for each packet. She wants the sum of XOR values over every unordered pair of identifiers. Comparing all pairs is quadratic. With two hundred thousand identifiers there are nearly twenty billion pairs. Yet XOR operates independently in each bit. Count the pairs contributing to a bit rather than calculating every pair directly.

### The picture

> [!picture] Two queues at each bit
> For a particular bit, place every identifier in a zero queue or a one queue according to its value at that bit. A pair formed by taking one item from each queue has XOR bit one. A pair within one queue has XOR bit zero. Count cross-queue pairs and multiply by the bit's numeric value.
>
> | In the situation | In the method |
> |---|---|
> | zero queue | values with bit b clear |
> | one queue | values with bit b set |
> | cross-queue pairing | XOR bit b set |
> | sum of weighted counts | total pair XOR |

![For one bit, zero and one buckets produce zeros-times-ones unordered pairs.](img/03.svg)

### The idea in plain words

XOR compares two bits. They produce one exactly when they differ. At a bit position b, if z input values have zero and o have one, exactly z*o unordered pairs contribute 2^b to the total. Add that product across all bit positions.

A different XOR pair problem asks how many unordered pairs have XOR exactly K. The per-bit count is insufficient for equality across an entire word. There, use the identity x XOR y=K if and only if y=x XOR K.

### A tiny example by hand

Take values 1,2,3, represented in two bits as 01,10,11.

| Unordered pair | XOR |
|---|---:|
| 1,2 | 3 |
| 1,3 | 2 |
| 2,3 | 1 |

The sum is six. Instead count by bit.

| Bit b | Zero count | One count | Cross pairs | Contribution |
|---|---:|---:|---:|---:|
| 0 | 1 | 2 | 2 | 2 |
| 1 | 1 | 2 | 2 | 4 |

> [!pause] Why is the cross-pair count two rather than four?
> Each pair is unordered. Choosing the zero-side member and one-side member identifies the pair exactly once.

The total is 2+4=6. If the problem asks for ordered pairs with distinct indices, each unordered pair contributes twice. If it includes self-pairs, those have XOR zero and add nothing to the sum, though they could matter for a count of pairs equal to zero.

### The precise version

For each bit from zero through W-1, count set bits among all array entries. Subtract from n to get the zero count. Compute ones * zeros * (one shifted by b). Add to the answer.

{{code: BITS-03/bits.hpp region=xor_pairs}}

The same region also contains the exact-target pair counter. Initialize a map of frequencies of previously processed values. For each current x, look up x XOR K among earlier entries and add that frequency. Then insert the current x. Processing in order avoids counting a pair twice.

The code uses unsigned 64-bit arithmetic. It assumes the final sum and intermediate products fit that type. The sum can be as large as C(n,2)(2^W-1). For n=200,000 and W=30, that bound exceeds signed and unsigned 64-bit limits in the worst case. In such a problem, use a wider type if exact output is required, or handle modular arithmetic carefully if the statement asks for a remainder. The sample pair-sum practice limits W to twenty, making its maximum total fit.

For a range XOR problem, use prefix XOR. The XOR of an interval [l,r) equals P[l] XOR P[r], where P[0]=0 and P[r] is the XOR of the first r items. Process prefix values in increasing index order and count earlier P[l] that equal P[r] XOR K. Including the initial zero prefix is crucial because intervals starting at zero must be represented.

{{code: BITS-03/bits.hpp region=ranges}}

The range compression method in the previous lesson handles OR and AND, but XOR lacks its small-state monotonicity. The prefix identity is how XOR brings the pair problem back.

### Why it works

Write the value of x XOR y as the sum over bit positions of 2^b times the indicator that their bits differ. The total over pairs becomes a double sum. It is a finite sum, so we can reverse the order: for each bit, count how many pairs differ there, then multiply by the weight.

The set of pairs differing at bit b consists exactly of one member from the zero group and one from the one group. There are z*o ways to choose these members. No unordered pair is counted twice at that bit because the members belong to distinct groups. A particular pair can contribute at several different bits; that is correct because XOR's numeric value includes every differing bit's weight.

For counting exact-target pairs, XOR is its own inverse: applying XOR with x twice returns the original value. If x XOR y=K, XOR both sides with x to obtain y=x XOR K. Conversely, if y=x XOR K, then x XOR y=K since x XOR x=0. This establishes the necessary and sufficient lookup value.

Before processing item i, the frequency map contains exactly items at indices earlier than i. Adding the frequency of x XOR K counts precisely the eligible earlier partners. Then inserting x preserves the map invariant. Every unordered pair has a unique later endpoint, so it is counted once. When K=0 the lookup is x itself. Reading the frequency before inserting x is particularly important, as otherwise an item could pair with itself.

The prefix XOR identity follows from associativity and cancellation. Write P[r] as P[l] XOR the interval XOR. XORing P[l] with it cancels the common prefix. Now each interval corresponds to a pair of prefixes with l<r. The exact-target pair algorithm counts these pairs in index order, preserving nonempty intervals.

### What it costs

The numeric pair XOR sum costs O(nW) time and uses constant extra storage beyond the array. One can also accumulate bit frequencies in a single pass using O(W) counters. For 20-bit values and 200,000 items, this is four million bit inspections.

The map-based exact-target count costs O(n log n) with an ordered std::map. A hash map can give expected linear time under appropriate hashing assumptions. If the value range is small, an array of counts provides O(1) lookup with deterministic performance. Its memory cost depends on the complete value universe, so avoid allocating an array of size 2^W for large W.

A count of unordered pairs can be as large as n(n-1)/2. If n=200,000 all values may be equal and K=0, yielding 19,999,900,000 pairs. Use a count type wide enough. When using multiplication, widen operands before multiplying.

### Example problem E1: Distances between tags

Five equipment tags are 0,1,1,2,3. We need the total XOR value of all unordered pairs.

At bit zero, values 1,1,3 are one and 0,2 are zero. The contribution is 3*2*1=6. At bit one, values 2,3 are one and 0,1,1 are zero. The contribution is 2*3*2=12. The total is 18.

Now ask how many pairs have XOR equal to two. Process values in input order.
- At 0, look for 2. None previously.
- At first 1, look for 3. None.
- At second 1, look for 3. None.
- At 2, look for 0. One.
- At 3, look for 1. Two.

The answer is three. An independent explicit pair enumeration gives the same pairs: one pair involving 0 and 2, and two involving a distinct occurrence of 1 and the single 3. This example shows why duplicates have to be counted with frequencies rather than stored in a set.

### Example problem E2: XOR over contiguous data

Readings are 3,1,2,3, and target interval XOR is 0. Prefix XORs, including the initial prefix, are 0,3,2,0,3.

| Prefix index | Prefix XOR | Earlier equal prefixes | Added |
|---:|---:|---:|---:|
| 0 | 0 | none | 0 |
| 1 | 3 | none | 0 |
| 2 | 2 | none | 0 |
| 3 | 0 | index 0 | 1 |
| 4 | 3 | index 1 | 1 |

The intervals are [0,3), containing 3,1,2, and [1,4), containing 1,2,3. Both have XOR zero. The initial zero prefix ensures the first one is counted.

For a nonzero target, we would look for the prefix XORed with that target. Equality of prefixes is the special case for K=0.

### Example problem E3: Other pair operations

For bitwise AND over pairs, a bit contributes exactly when both members have one. If o values have that bit, the unordered contribution is C(o,2) times 2^b. For bitwise OR, a bit fails to contribute only when both have zero. Count all C(n,2) pairs minus C(z,2). These formulas follow from the truth tables and the same reversal of a finite sum.

Pair counts based on independent bits work when summing a bitwise numeric operation. They do not directly give the number of pairs satisfying an exact combined mask, because the memberships of the bit groups can be correlated. For equality to a target XOR the inverse identity provides the exact pair matching mechanism. For exact AND or OR, a different method such as subset counting on a small bit universe may be needed.

### Where the picture breaks

The queues are redrawn independently for every bit. A value belongs to different groups at different positions. The fact that two pairs differ at one bit tells you nothing about whether those same pairs differ at another bit. This is why separate bit contributions solve a numeric sum but not an exact-word equality count.

### Mistakes and misconceptions

> [!watch] Doubling unordered pairs
> For z=1,o=2, the cross-group count is two. Multiplying by two counts ordered pairs.

> [!watch] Removing equal values first
> For 5, 5 and the target 0 there is one pair: the two positions are different, although the values are equal. If you turn the list into a set, the pair disappears. Count with frequencies and keep every position.

> [!watch] Inserting before looking up
> For the target 0 the partner of `x` is `x` itself. If `x` is already in the table, it is paired with itself, and a list with a single element gives one pair instead of none. Look up first, then insert.

> [!watch] Leaving out the prefix 0
> For the list 6 and the target 6, the interval from the first element on needs the prefix XOR 0 in front of it. If the table starts empty, the answer is 0 instead of 1. Put one 0 into the table before the loop.

> [!watch] Using only one bit for a target
> You want pairs with XOR 3 and test only the lowest bit. For 4 and 5 it differs, so the pair is counted. But `4 XOR 5 = 1`. All bits must agree with the target, not only one. Look for the complete partner `x XOR K` in a table.

> [!watch] Overflow in "zeros times ones times value"
> For 100,000 numbers, half with a bit and half without, there are 2.5·10^9 pairs. Times `2^29` that is about 1.3·10^18: too much for 32 bits and close to the limit of 64. Convert before the first multiplication, and estimate the sum over all bits.

> [!watch] Using the XOR formula for AND
> XOR gives a 1 when the bits **differ**: `zeros · ones` pairs. AND gives a 1 when both are set: `ones · (ones − 1) / 2`. For the values 1, 2, 3 the sums are 6 and 3. Write the small truth table before you count.

### Check yourself

Bit with two zeros and three ones: unordered XOR pairs?

<details class="answer">
<summary>Choose one from each</summary>

Six: `2 · 3`. Every zero with every one gives a 1.

</details>

What if target XOR is zero?

<details class="answer">
<summary>Equal values</summary>

Then count pairs of equal values at different positions, because `a XOR b = 0` means exactly `a = b`.

</details>

Why look up x XOR K?

<details class="answer">
<summary>Cancel x</summary>

Because x XOR y=K exactly when y=x XOR K.

</details>

How does a self-pair affect XOR sum?

<details class="answer">
<summary>Same value cancels</summary>

It adds 0, because a number XOR itself is 0.

</details>

What if the answer counts ordered distinct pairs?

<details class="answer">
<summary>Both directions</summary>

Double the count or the sum. Each pair appears in both orders with the same XOR.

</details>

What is the interval XOR from prefix l to prefix r?

<details class="answer">
<summary>Cancel common prefix</summary>

`P[l] XOR P[r]`. Everything before `l` occurs twice and cancels.

</details>

### Change one thing

Change the original values 1,2,3 to 1,2,2. Bit zero has one one and two zeros, contributing two. Bit one has two ones and one zero, contributing four. The total stays six, although pair values change to 3,3,0.

### Variants and extensions

For very small bit widths, frequency arrays and transforms can compute many different pair targets together. For a single target, the previous-frequency lookup is straightforward and preserves pair multiplicity. For maximising XOR rather than summing it, a binary trie or XOR basis may be appropriate depending on the allowed choices.

### Verified program outputs

Here is what the finished program printed on some small cases. The input column shows the values in the order the program reads them.

{{trace: BITS-03/03.trace.md}}

### Quick recap

Sum pair XOR contributions by counting different-bit pairs. Count exact XOR targets with a previous-frequency map, and use prefix XOR whenever the pair represents an interval.
