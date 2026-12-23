---
id: DS-07.02
title: "Fenwick tree (point update with prefix sum, range update with point query, range update with ran"
level: L4
hard: false
prereqs: [DS-07.01]
cues: ["Fenwick tree (point update with prefix sum, range update with po"]
---

> [!story]
> A concert organiser keeps a record of daily ticket sales. Many people ask for the total sold during a week, but sales figures may also be corrected at any time. A static prefix table makes each query cheap, yet correcting the first day's value invalidates every later prefix. Rebuilding after each edit is too expensive. We need a structure where a change affects only a small number of stored totals.

### The picture

> [!picture] A set of overlapping labelled envelopes
> Each envelope ends at a numbered position and covers a block of consecutive records. Small envelopes cover one record, larger ones cover two, four or eight. To obtain a prefix total, pull out the last envelope that fits the prefix, then move left to the boundary just before it. A single changed record affects only the envelopes containing that record.
>
> | In the situation | In the method |
> |---|---|
> | envelope number i | positive internal Fenwick index i |
> | envelope size | lowest set bit i & -i |
> | contents | sum of its aligned block |
> | walking left by envelope size | prefix query |

![Fenwick blocks ending at indices one through eight, with sizes equal to their lowest set bits.](img/02.svg)

### The idea in plain words

A Fenwick tree, also known as a Binary Indexed Tree, stores block sums at carefully chosen positions. It is a compact dynamic prefix-sum structure. Each internal position i stores the sum of the last lowbit(i) elements ending there. A prefix can be decomposed into a small number of these blocks. When one array element changes, update exactly the blocks that contain it.

We expose zero-based element indices and half-open range queries. Internally the Fenwick positions are one-based. The distinction matters because index zero has no positive lowest set bit and cannot participate in the update loop.

### A tiny example by hand

Take a=[3,1,4,2,5,0,6,2]. Internal position i describes the first i elements as a boundary, so block [i-lowbit(i),i) uses zero-based array indices.

| i | binary i | lowbit(i) | Stored range | Sum |
|---:|---|---:|---|---:|
| 1 | 0001 | 1 | [0,1) | 3 |
| 2 | 0010 | 2 | [0,2) | 4 |
| 3 | 0011 | 1 | [2,3) | 4 |
| 4 | 0100 | 4 | [0,4) | 10 |
| 5 | 0101 | 1 | [4,5) | 5 |
| 6 | 0110 | 2 | [4,6) | 5 |
| 7 | 0111 | 1 | [6,7) | 6 |
| 8 | 1000 | 8 | [0,8) | 23 |

To compute the sum of the first seven elements, start at i=7. Add bit[7]=6. Move left by lowbit(7)=1 to i=6. Add bit[6]=5. Move left by two to i=4. Add bit[4]=10. Move left by four to zero. The sum is 21.

> [!pause] Which stored blocks change when array index two increases by five?
> Convert index two to internal index three. Follow i plus its lowest set bit.

Start at three, whose singleton covers array index two. It moves to four, whose block covers indices zero through three. Then it moves to eight, which covers everything. Add five to bit[3], bit[4] and bit[8]. The other stored blocks do not cover index two and should stay unchanged.

### The precise version

For a positive internal index i, lowbit(i)=i&(-i), where -i is the arithmetic negation. In the positive int range used by this code, lowbit is positive. It is the power of two represented by the lowest set bit of i. For example, six is 0110 in binary and its lowest set bit has value two.

To add delta at external index index, begin i=index+1. While i<=n, add delta to bit[i], then advance by lowbit(i). A prefix query prefix(r) begins at i=r because the first r elements occupy external indices zero through r-1. Add bit[i] and subtract lowbit(i) until i is zero.

{{code: DS-07/range.hpp region=fenwick}}

Range(l,r) computes prefix(r)-prefix(l). It assumes 0<=l<=r<=n. Add(index,delta) assumes 0<=index<n. It changes the value by delta. To assign a new value x, either retain the old array value or recover it with range(index,index+1), then add x-old.

The build method constructs the tree from an array of exactly the same size as the constructor argument. It clears existing node values, then processes positive indices in increasing order. Add the element a[i-1] into bit[i]. Transfer bit[i] to its parent j=i+lowbit(i) if the parent exists. Each child contribution is processed before its parent.

### Why it works

First understand lowbit. For positive i, the binary representation ends with some zero bits and then a one. Negating i in two's-complement arithmetic inverts bits and adds one. ANDing with i leaves the lowest set bit alone. This yields a power of two. Within the index bounds of our program, i and -i are representable.

Define the stored invariant: bit[i] is the sum of a over [i-lowbit(i),i). For prefix(r), that block is exactly the final lowbit(r) elements of [0,r). Subtracting lowbit(r) moves to the boundary before the block. The next step selects a block that ends there. These blocks are contiguous and disjoint. Repeating until r reaches zero partitions precisely the original prefix. Adding their stored sums therefore gives the correct prefix total.

Each subtraction clears the lowest set bit of the current positive index. Thus the number of steps equals the population count of the original r, at most O(log n). Range sums follow from cancellation of prefixes, just as in the static case.

Now consider an update at internal position p. It belongs to the block ending at p, so update bit[p]. The next containing block ending later is p+lowbit(p). Adding the lowest set bit carries into a higher bit, making the new block large enough to include the old block. Repeatedly following this relation yields all Fenwick blocks containing p.

Why are there no other containing blocks? For every possible block length 2^k, the stored blocks with that exact length have right endpoints whose lowest set bit equals 2^k. They are aligned and disjoint at that length. Once we move past an endpoint whose block contains p, the next endpoint of a larger containing block is reached by adding the current block length. Any intervening endpoint has a lower set bit and its shorter block starts after p. This follows from the binary carry: among positions strictly between i and i+lowbit(i), each has lowest bit smaller than lowbit(i) and its block lies entirely to the right of i. Thus following the parent relation visits exactly every block needing delta.

This is also a proof of linear construction. Regard i+lowbit(i) as the parent when it is within n. Every individual array value begins in its own node. A node transfers its fully accumulated block sum to its parent after receiving contributions from earlier children. Processing increasing indices is valid because every child index is smaller than its parent. The parent blocks thereby receive all component values exactly once. At the end every bit[i] holds the required aligned block sum.

### What it costs

Each update step increases the power of two of the lowest set bit, so there are at most O(log n) steps before the index exceeds n. Each prefix step clears one set bit, again O(log n). Range uses two prefixes, taking O(log n) time. The bit array has n+1 signed 64-bit entries. Its space is O(n).

Building by n point additions takes O(n log n). The linear build visits each index and transfers one node total at most once, taking O(n). For n=200,000 the bit array holds about 1.6 million bytes of element storage. A separate original array for assignments costs another similar amount.

As with static sums, bound the largest total and intermediate delta. For initial values of magnitude at most one billion and up to 200,000 additions with deltas of that magnitude, a safe crude bound on any block sum is 4*10^14, within signed 64-bit. Do not subtract two int values before assigning the difference into a 64-bit variable. Widen before subtracting if the operands are narrow.

Negative values do not break addition or subtraction. A Fenwick prefix-sum structure works equally well with negative entries. However, selection by cumulative frequency in [[DS-07.04]] depends on nonnegative frequencies, which is a stronger precondition.

### Tested input and output driver

{{code: DS-07/task02.cpp}}

### Example problem E1: Correcting sales records

Using the eight-element example, add five at index two. The array becomes [3,1,9,2,5,0,6,2]. Query range [1,5). Before the update the answer was 1+4+2+5=12. After the update it is 1+9+2+5=17.

Compute with the Fenwick tree. prefix(5) adds bit[5]=5 and bit[4]=15, obtaining twenty. prefix(1) adds bit[1]=3. Subtract to get seventeen. The update changed bit[4] from ten to fifteen, leaving bit[5] unchanged. This matches our direct computation.

Now suppose the correction is a replacement of index two with value four, reversing the update. The current value is nine, so the delta is -5. Calling add(index,4) instead would incorrectly increase the value to thirteen. Write down whether an operation description specifies add or assign before translating its input.

### Example problem E2: Range updates and point queries

A related operation adds a constant d to every element of [l,r) and asks for individual point values. Use a difference array D so a[i] equals the sum of D[0] through D[i]. Adding d to [l,r) means add d to D[l] and subtract d at D[r] if r<n. No other difference entries change.

A Fenwick tree holding D supports each boundary update in O(log n), and reading a single element is prefix(i+1). For initial array [2,4,4,7], the difference array is [2,2,0,3]. Add three to array range [1,3). Change D[1] by +3 and D[3] by -3, giving [2,5,0,0]. Prefix reconstruction gives [2,7,7,7].

When the interval ends at n, there is no actual D[n] element in an n-sized structure. Omit the subtraction. Prefixes within the array still receive the correct addition. The combination of range addition and range sum needs additional data, often two Fenwick trees. A single difference tree directly provides point values, not the sum of those reconstructed values.

### Example problem E3: Choosing an operation

Suppose a sensor app frequently replaces readings and asks for the minimum reading during a period. A Fenwick sum query cannot switch its operation from addition to minimum. The range formula relies on an inverse, subtraction, and arbitrary point replacement can increase an earlier minimum. A segment tree with min at its nodes supports this contract naturally.

The next article [[DS-08]] provides segment trees. Choose Fenwick for its simple, compact additive interface when that is enough. Choose a structure based on the required operation and update guarantee, rather than assuming every tree supports every query.

### Where the picture breaks

The envelopes overlap in storage, but the blocks chosen for one prefix are disjoint. Updating every stored envelope indiscriminately would overcount. Follow the exact containing-block parent relation. Also, the envelope totals are additive; an arbitrary minimum or maximum value does not have the same subtraction rule.

### Mistakes and misconceptions

> [!watch] Calling add with external index n
> The array has 5 elements, with the indices 0 to 4. `add(5, x)` becomes the internal index 6, and the tree has only 5 real entries. The loop writes nothing or writes outside, and the value is lost. The number `n` is allowed as a **boundary** in `prefix(n)`, but it is not an element.

> [!watch] Starting the update at zero
> lowbit(0)=0 and the loop would not advance. Convert external index to i=index+1.

> [!watch] Stepping in the wrong direction
> A query for the first 6 elements visits 6 and 4, then 0. An update of position 3 visits 3, 4, 8. If you swap the two, the query runs to the end of the array and adds foreign blocks. Remember: the query goes **down**, the update goes **up**.

> [!watch] Using `add` to set a value
> To change 9 into 4 you call `add(i, 4)`, and the element becomes 13. The structure only knows differences. Keep the array itself as well and add `new - old`, here -5.

> [!watch] Sums in `int`
> Each value may be 10^9 and fit. Three of them together are already too large. The error appears only for large inputs, and often only in the high blocks. Use `long long` for the tree and for the result.

> [!watch] Searching in sums that can fall
> For the frequencies 2, -1, 3 the prefixes are 2, 1, 4. "The first prefix of at least 2" and "the last one below 2" are then not neighbours, and the descent may land wrongly. Sums themselves are fine with negative numbers; the **search** is not.

> [!watch] Building on top of old data
> In a file with several test cases the tree still holds the last case. Adding the new values gives sums of both. The linear building also assumes that the size fits. Create a new tree, or clear it completely, before each case.

### Check yourself

What block does bit[6] cover?

<details class="answer">
<summary>Compute lowbit two</summary>

`[4,6)` counted from 0. The last binary one of 6 stands for 2, so the block has two elements.

</details>

Which nodes change for external index 2 in n=8?

<details class="answer">
<summary>Internal index three</summary>

3, 4 and 8. The external index 2 is position 3 inside, and each step adds the last binary one.

</details>

Why do prefix blocks not overlap?

<details class="answer">
<summary>Move to previous boundary</summary>

Each step selects the last block of the current prefix then removes exactly that block.

</details>

How do you compute [l,r)?

<details class="answer">
<summary>Subtract prefixes</summary>

`prefix(r) - prefix(l)`, just as with ordinary prefix sums.

</details>

How do you set old value 9 to new value 4?

<details class="answer">
<summary>Use a delta</summary>

`add(index, -5)`: the difference between new and old.

</details>

What is the linear build complexity?

<details class="answer">
<summary>One transfer per node</summary>

`O(n)`: every position passes its block on to exactly one larger position.

</details>

### Change one thing

In the hand example, update index zero by negative three. Internal index one advances to two, four and eight. Those are all and only the blocks covering the first array element. Prefix seven decreases from 21 to 18.

### Variants and extensions

Fenwick trees can be used with coordinate compression when the keys are large but the number of distinct values is modest. They also support certain specialised algebraic operations under additional restrictions. For arbitrary associative range operations with point changes, consider a segment tree.

### Verified program outputs

The finished program printed these results. The inputs are written in the order the program reads them.

{{trace: DS-07/02.trace.md}}

### Quick recap

Fenwick node i stores [i-lowbit(i),i). Prefix queries move left by lowbit; point updates move right by lowbit. Use zero-based public indices, one-based internal nodes, safe sums and an explicit add-versus-set contract.
