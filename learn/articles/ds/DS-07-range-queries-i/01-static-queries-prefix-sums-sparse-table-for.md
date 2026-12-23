---
id: DS-07.01
title: "Static queries (prefix sums, sparse table for O(1) minimum)"
level: L4
hard: false
prereqs: [LNG-18]
cues: ["static queries (prefix sums, sparse table for O(1) minimum)"]
---

> [!story]
> A meteorological station keeps the daily rainfall for two hundred thousand days. A researcher sends another two hundred thousand questions, asking for the total rainfall or the smallest rainfall over specific periods. No recorded values will change. Scanning every requested period can take up to forty billion inspections. Since the array is static, we can prepare information once and reuse it across all questions.

### The picture

> [!picture] Milestones along a trail
> Imagine signs along a trail that show the total distance travelled from the start. To find the distance between two signs, subtract their distances from the start. Minimum queries are different: knowing the lowest elevation seen from the start to two points cannot tell you the lowest elevation between them. Instead, keep measurements for overlapping blocks of lengths one, two, four and eight.
>
> | In the situation | In the method |
> |---|---|
> | distance from start | prefix sum |
> | distance between milestones | difference of prefixes |
> | lowest elevation in a measured block | sparse-table minimum |
> | overlapping measured blocks | two power-of-two intervals covering the query |

![Prefix sums subtract two boundary totals, while a sparse table covers a minimum query with two overlapping blocks.](img/01.svg)

### The idea in plain words

For a static array, you can preprocess frequently requested quantities. A range sum is the sum of a prefix minus the sum of an earlier prefix. This gives an O(1) query once prefix sums are computed.

A range minimum does not have that subtraction property. A sparse table stores answers for many blocks whose lengths are powers of two. Two such blocks can cover any nonempty interval. For minimum, overlapping them is harmless because taking the minimum of a value twice does not change it.

Throughout the lesson, use zero-based array indices and half-open intervals [l,r). The interval includes l and excludes r. Its length is r-l. When a statement supplies one-based inclusive endpoints L,R, the corresponding half-open indices are L-1,R.

### A tiny example by hand

Take array a = [5,2,8,1,6,3]. Construct p[0]=0 and p[i+1]=p[i]+a[i].

| Boundary i | 0 | 1 | 2 | 3 | 4 | 5 | 6 |
|---|---:|---:|---:|---:|---:|---:|---:|
| p[i] | 0 | 5 | 7 | 15 | 16 | 22 | 25 |

To sum [1,5), use p[5]-p[1]=22-5=17. Check directly: a[1]+a[2]+a[3]+a[4]=2+8+1+6=17.

> [!pause] What is the minimum in [1,5)?
> The two prefix minima ending at boundaries one and five are five and one, but subtracting them does not represent a minimum.

The answer is one. Build a sparse table, where table[k][i] represents the minimum of the block starting at i of length 2^k.

| Level k | Length | Stored minima at valid starts |
|---|---:|---|
| 0 | 1 | 5,2,8,1,6,3 |
| 1 | 2 | 2,2,1,1,3 |
| 2 | 4 | 1,1,1 |

Query [1,6), length five. The largest power of two at most five is four. Use [1,5) and [2,6), each length four. Both have minimum one. Their union covers the full query, and their overlap is allowed.

### The precise version

A prefix sum vector contains n+1 entries. Start at zero, then add the next element at each boundary. The range result is p[r]-p[l]. This works for empty intervals too: p[l]-p[l]=0. It assumes 0<=l<=r<=n and that all prefix totals and differences fit the chosen type.

{{code: DS-07/range.hpp region=prefix}}

For a minimum sparse table, set level zero to the input array. Build each later row using two adjacent blocks of half the length. Their union is the larger block. Retain only valid starting indices for each level.

{{code: DS-07/range.hpp region=sparse}}

For a query of positive length len=r-l, choose k=floor(log2(len)), obtainable from bit_width(len)-1 for a positive unsigned value. Set length=2^k. Compare table[k][l], covering the first length items, with table[k][r-length], covering the last length items. Return the smaller. This function requires 0<=l<r<=n; an empty range has no ordinary minimum. If a task defines an identity for empty minima, handle that case separately.

No updates to the array are allowed after building these structures unless the preprocessed data is rebuilt or incrementally maintained by a different structure. Prefix sums and sparse tables are designed for static data.

### Why it works

For prefix sums, p[r] includes precisely a[0] through a[r-1]. p[l] includes a[0] through a[l-1]. Subtracting cancels exactly the terms before l, leaving a[l] through a[r-1]. This is a direct algebraic identity. It does not require positive values or a sorted array.

For the sparse table, prove the preprocessing by induction on k. At level zero each block contains one element, so its stored minimum is correct. At level k>0, split [i,i+2^k) at i+2^(k-1). By induction both half-block minima are correct. The smaller of those two is the minimum of their union, so the stored minimum at level k is correct.

For a nonempty range of length len, choose p=2^floor(log2(len)). Then p<=len<2p. The first block [l,l+p) and last block [r-p,r) both lie inside the requested interval. Since len<2p, they overlap or meet; in particular l+p>=r-p. Their union is exactly [l,r). Every requested value belongs to at least one block, and no value outside the range belongs to either.

The minimum of the whole interval is therefore the minimum of the two stored block minima. Repeated elements from the overlap do not affect this result. Taking min(x,x) equals x. This is called idempotence. It is the algebraic reason the overlapping-block trick works.

For sum, the overlap would be double-counted, so querying two overlapping power-of-two sum blocks would give the wrong result in general. One option for associative operations such as sum is to decompose the query into disjoint power-of-two blocks and combine them in O(log n), but direct prefix sums are simpler and faster for static sums. For an operation without an inverse or the needed idempotence, evaluate a different data structure.

### What it costs

Prefix preprocessing reads each element once, taking O(n) time. It stores n+1 totals in O(n) space. Each query uses two vector accesses and a subtraction, O(1).

Sparse table level k contains n-2^k+1 entries. There are floor(log2 n)+1 levels for n>=1, giving O(n log n) preprocessing and storage. Each minimum query accesses two entries and applies min, O(1). Computing the largest power by bit_width is a constant-time word operation in our bounded integer setting.

For n=200,000 there are eighteen levels, k=0 through 17. The upper bound n times eighteen is 3.6 million 64-bit entries, about 28.8 million bytes. The actual triangular table is smaller, but allocator and vector overhead also matter. If the memory limit is 32 MiB, this may be close once the rest of the program is included. A segment tree with logarithmic queries and linear storage could be better.

For prefix sums with n=200,000 and absolute element value up to one billion, a prefix total has absolute value at most 2*10^14, which fits signed 64-bit. A range difference also fits under this bound because it represents no more than n terms. A signed 32-bit prefix type would overflow. Choose the type before constructing the table.

### Example problem E1: Rainfall reports

Rainfall amounts for six days are 5,2,8,1,6,3. The researcher asks for one-based inclusive days two through five. Convert this to zero-based [1,5). The total is p[5]-p[1]=17. The minimum is queried with a block of length four, which happens to equal the requested interval. Both sparse-table starts refer to the same block. Taking its minimum twice is valid and yields one.

A second query asks for days four through six, meaning [3,6), length three. Choose block length two. The first block [3,5) has minimum one, and the last block [4,6) has minimum three. Their union covers days four through six. The final minimum is one.

For a single-element range, length is one, so k=0 and both blocks are the same single element. This is a direct consequence of the construction, not a special-case bug. For an empty sum query, return zero. An empty minimum query is invalid unless the statement gives it a defined identity.

### Example problem E2: Minimum height between two points

A maintenance system records heights at positions along a track. It asks for the lowest height on many intervals. Suppose heights are [7,4,9,2,6,5,8] and query [1,7). The length is six, largest power of two four. Compare the minimum of [1,5) = [4,9,2,6] with [3,7) = [2,6,5,8]. Both minima are two.

If the output asks for the position of the minimum rather than its value, store pairs (height,index) and combine using a lexicographic comparison. This returns the smallest height, breaking equal heights by smallest index. The operation min on pairs is still idempotent, so the same two-block proof works. Choose the tie rule specified by the problem.

If the query asks for the maximum instead, replace min with max throughout the table and query. If it asks for gcd, that operation is also associative and idempotent for nonnegative gcd values, allowing the same overlap trick. For bitwise OR and AND the same algebraic overlap property holds. For XOR, overlapping elements cancel rather than contribute once, so the two-overlapping-block formula is not valid; use prefix XOR.

### Example problem E3: Updating the recorded data

Now suppose day two's rainfall is corrected from two to ten. Every prefix boundary after day two changes by eight. Rebuilding the whole prefix table after every update costs O(n). A sparse table entry covering that index may also change, and many blocks contain it. The static preprocessing becomes stale.

If queries and updates are interleaved, use a dynamic structure designed for them. A Fenwick tree handles point additions and range sums in logarithmic time. A segment tree can support range minimum under point replacements. The next lessons explain those contracts. The key decision is whether the data remains fixed after preprocessing.

### Where the picture breaks

Subtracting trail milestones works because distances add and subtraction removes the earlier part. Minimum elevations cannot be recovered by subtracting earlier minima. Sparse table blocks solve a different algebraic problem. Their overlap is safe for idempotent operations, whereas addition would count the overlap twice.

### Mistakes and misconceptions

> [!watch] Mixing up the ends of the range
> "From 2 to 5" counted from 1, both included, is `[1, 5)` in the array from 0. If you subtract 1 from both ends, you get `[1, 4)`, and the last value is missing: 11 instead of 17. Convert once, directly after reading.

> [!watch] Leaving out the empty prefix
> Without `p[0] = 0`, the sum from the first element on has nothing to subtract, or reads `p[-1]`. For `[0, 3)` you need `p[3] - p[0] = 15 - 0`. The array of prefixes has one more entry than the data.

> [!watch] Subtracting prefix minima
> For the last two values, 6 and 3, the minimum is 3. The prefix minimum up to the end is 1, from an element far in front. It cannot be taken out again, since a minimum does not remember what it covered. Use a sparse table.

> [!watch] A block that is longer than the query
> For a query of length 5, a block of 8 reaches beyond the range and may find a smaller value outside. Take the **largest** power of two that is not greater than the length, here 4. Two such blocks always cover the range.

> [!watch] Adding two overlapping blocks
> For `[1, 5)` with length 4 one block is enough. For `[1, 6)` the blocks `[1, 5)` and `[2, 6)` share three values. Their sums, 17 and 18, add up to 35 instead of 20. For the minimum the overlap does no harm, for sums it does.

> [!watch] Asking for an empty range
> For `l = r` the length is 0, and the logarithm of 0 is not defined. The program computes a strange level and reads outside. Decide what an empty range should return, for the minimum "infinity", and test for it first.

> [!watch] Using the old table after a change
> If `a[2]` changes from 8 to 0, all prefixes from 3 on and many blocks are out of date. The answers look normal and are wrong. Rebuilding costs `O(n)` or more for each change. With changes, use a Fenwick or segment tree.

### Check yourself

What is the sum over [l,r) in terms of p?

<details class="answer">
<summary>Cancel earlier terms</summary>

`p[r] - p[l]`: everything before `r`, without everything before `l`.

</details>

Why has the prefix vector n+1 entries?

<details class="answer">
<summary>Include boundaries</summary>

There is one boundary before the first element and one after each element.

</details>

For length 13, what block size does sparse query use?

<details class="answer">
<summary>Largest power of two</summary>

Eight, the largest power of two that is not greater than 13. The two blocks overlap in three places.

</details>

Why can the two blocks overlap for minimum?

<details class="answer">
<summary>Idempotence</summary>

min(x,x)=x, so repeated elements do not change the result.

</details>

What is the preprocessing complexity of the sparse table?

<details class="answer">
<summary>Count levels</summary>

`O(n log n)` time and memory: one row for each power of two up to `n`.

</details>

Can static prefix sums answer queries quickly after arbitrary point changes?

<details class="answer">
<summary>Check freshness</summary>

No. One changed element makes every later prefix wrong, up to `n` of them. A Fenwick tree repairs only `O(log n)` entries.

</details>

### Change one thing

Change a=[5,2,8,1,6,3] to include a negative value at index two, replacing eight by -8. The prefix-sum formula still works, and the sparse minimum on [1,5) becomes -8. Neither proof assumes nonnegative elements.

### The same trick for squares in a grid

A grid never changes, and you get many questions: the smallest value inside a given **square**. Store `t[k][i][j]`, the minimum of the square of side `2^k` with its top left corner at `(i, j)`. Four squares of side `2^(k-1)` make one of side `2^k`.

For a question with side `s`, take the largest `2^k ≤ s`. Put one stored square in each corner of the asked square. Four such squares cover it, because `2 · 2^k > s`. They overlap, and for a minimum that does no harm.

Look at side 5. Here `2^k = 4`. The four corners start at `(i, j)`, `(i + 1, j)`, `(i, j + 1)` and `(i + 1, j + 1)`.

A grid of 1000 × 1000 needs 10 levels, so 10 million numbers. For general **rectangles** you need two exponents, one for the height and one for the width. That is about 100 tables, or 100 million numbers: 400 MB as `int`. Read the memory limit before you choose it. If all questions have the same size, sliding-window minima along the rows and then along the columns are enough ([[DS-12.03]]).

### Variants and extensions

Static associative range queries can use disjoint decompositions when overlap is unsafe. The choice between simple prefixes, an idempotent sparse table and a dynamic tree follows from the operation's algebra and the update pattern.

### Verified program outputs

The finished program printed these results. The inputs are written in the order the program reads them.

{{trace: DS-07/01.trace.md}}

### Quick recap

Prefix sums give O(1) static range sums by cancellation. Sparse tables give O(1) static nonempty minima after O(n log n) preprocessing, because overlapping minimum blocks preserve the answer.
