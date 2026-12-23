---
id: TR-04.03
title: "Subtree queries with a BIT"
level: L5
hard: false
prereqs: [TR-04.02]
cues: ["subtree queries with a BIT"]
---

> [!story]
> A warehouse network is organised as a rooted tree. Every depot reports its current stock count. A regional manager asks for the sum under their depot, while individual stock counts change throughout the day. The static prefix array from the previous lesson answers queries quickly, but an update near its beginning changes nearly every prefix. At 200,000 operations, rebuilding those prefixes can dominate the runtime.

### The picture

> [!picture]
> Picture a stock ledger with subtotal slips covering carefully chosen blocks of adjacent entries. Each entry belongs to a handful of slips. When the entry changes, repair those slips. To obtain a prefix total, read a few disjoint slips that together cover the prefix. This is the arrangement maintained by a binary indexed tree (BIT), also called a Fenwick tree.
>
> | In the situation | In the method |
> |---|---|
> | Depot's line in ledger | Flattened index tin[u] |
> | Subtotal slip | Internal BIT cell |
> | Changing stock by a difference | Point addition |
> | Subtracting two prefix totals | Subtree sum |

![A BIT's covered blocks and a subtree query expressed as a difference of prefixes.](img/03.svg)

### The idea in plain words

A subtree query already has two array boundaries. The DFS order does not change when a vertex value changes. Only one number at one position of the flattened array changes.

We need an array data structure that supports frequent point changes and sums of ranges. A BIT stores partial totals over blocks of different lengths. A changed array position affects only logarithmically many blocks. A prefix query also needs only logarithmically many blocks.

The BIT supports adding a difference to a cell. The problem may instead say to set the cell to a new value. Remember its old value. Subtract the old value from the requested value and add the resulting difference. Then remember the new value. This small conversion is essential for repeated updates.

### A tiny example by hand

Recall preorder 0,1,3,4,2,5,6 and flattened values 8,-2,6,3,5,-4,7. For the internal BIT diagram, use positions 1 through 7. The entry at index i of the flattened array has internal position i+1.

Each internal cell k stores the sum of the final lowbit(k) entries ending at position k. The lowbit of a positive integer is its smallest power of two present in binary. For example, 6 is binary 110, so its lowbit is 2.

| BIT cell k | Covered external indices | Sum |
|---:|---|---:|
| 1 | [0,1) | 8 |
| 2 | [0,2) | 6 |
| 3 | [2,3) | 6 |
| 4 | [0,4) | 15 |
| 5 | [4,5) | 5 |
| 6 | [4,6) | 1 |
| 7 | [6,7) | 7 |

A query for vertex 1 needs the sum [1,4). To calculate prefix(4), start at cell 4, collect 15, then subtract its lowbit 4 and stop at zero. To calculate prefix(1), collect cell 1, which is 8, and stop. The result is 15 - 8 = 7.

Now change vertex 3 from 6 to 10. Its entry index is 2, so the internal position is 3. The difference is 10 - 6 = 4. Add four to cell 3. Its lowbit is 1, so next visit 4. Add four to cell 4. Its lowbit is 4, so next would be 8, beyond the BIT. The updated cells are 3 = 10 and 4 = 19.

Vertex 1 now has sum 19 - 8 = 11. The prefix through all seven entries visits cells 7,6,4. The sum becomes 7 + 1 + 19 = 27.

> [!pause] Why did the update leave cell 6 unchanged? Identify its covered external indices.

Cell 6 covers [4,6). The changed index 2 lies outside it. A query for the second branch still returns its original sum of 8.

### The precise version

The public interface uses zero-based positions and half-open intervals. Internally, the BIT uses a vector of n+1 cells, where index zero is unused. The add operation takes a zero-based i, increments it once, then adds delta to every internal cell visited by repeatedly adding the lowbit.

Prefix(r) accepts a count of the first r entries. Its internal initial cell is already r. Repeatedly add bit[r] to the result and subtract the lowbit until r is zero. Range(l,r) returns prefix(r) - prefix(l).

Build the BIT with n point additions of the initial values in entry order. For a vertex assignment u,x, compute delta = x - value[u], modify the cell at tin[u], and store x. For a subtree request u, call range(tin[u],tout[u]).

The interface permits prefix(0), which returns zero, and prefix(n), which covers all entries. Point additions in this lesson always have an index between 0 and n-1.

### Why it works

Each internal BIT cell k represents a block of length lowbit(k) ending at k. For a prefix ending at internal position r, the final block covers [r-lowbit(r)+1,r] in internal indexing. Removing that block leaves an earlier prefix ending at r-lowbit(r).

Every step removes an entire disjoint suffix block, decreases the end and clears one set bit of the end index. Eventually the prefix is empty. The collected blocks therefore partition the original prefix, so their stored totals add to the correct answer.

For an update at internal position k, the first visited cell contains that position. Adding lowbit(k) moves to the next larger block containing the current block. To see the parent relation, write k in binary, with its lowest set bit at position b. Adding 2^b clears the trailing run of ones and sets a higher bit. The resulting block has a length at least twice as large and covers the previous block. The Fenwick blocks are aligned power-of-two ranges. The containing blocks form exactly this chain until the next block would end outside n. Consequently every affected stored subtotal changes by delta exactly once.

All other cells store sums of unchanged array entries. Starting from zeros and adding the initial values maintains the block invariant. On a later assignment the difference precisely represents the change to one external array position.

Finally, the interval proof from [[TR-04.02]] establishes that this range sum is the subtree sum. Combining the two arguments protects both the data structure and the tree interpretation.

### What it costs

A prefix removes at least one set bit each step, so there are at most O(log n) steps. The containing blocks visited by add grow by at least a factor of two at each step, giving the same bound. Each query obtains two prefixes. Each assignment makes one addition.

Building through repeated additions costs O(n log n). Linear construction of a BIT is possible, but the version used here keeps the initialisation easy to read. For 200,000 vertices and 200,000 operations, each prefix or addition visits at most about eighteen cells. This is practical with normal contest limits.

The adjacency list, Tour, stored values and BIT each use O(n) memory. With absolute values bounded by one billion and n at most 200,000, a subtotal is at most 200 trillion in absolute value. An assignment can change a value by two billion. Use long long for both stored values and delta.

### C++20 code

{{code: TR-04/tree.hpp region=bit}}

The lowbit expression i & -i is used only when i is positive. The add loop begins by incrementing the public index. Starting that loop at internal zero would prevent progress because lowbit(0) is zero. Prefix begins at r and handles zero by skipping its loop.

The vector size is n+1. The strict loop condition in add keeps every write inside it. Prefix accepts n because that is the last valid internal cell. The range wrapper supplies the half-open convention to its callers.

{{code: TR-04/tree.hpp region=subtree}}

The SubtreeSums constructor retains a reference to the Tour and copies the values. Keep the Tour alive for as long as this object exists. The constructor visits every vertex, adds its initial value to its entry position and starts from an empty BIT.

The assignment routine performs the difference calculation before overwriting the old value. The query routine passes both boundaries untouched.

### Example problem E1

A company stores the balance of each office. An audit system needs two commands. One replaces an office's balance after a correction. The other reports the combined balance of the office and all descendants. A balance may be negative. The reporting structure contains 100,000 offices and the operations arrive online.

Build the adjacency list and Tour once. Create SubtreeSums from the initial balances. For every command read its type and vertex. Convert one-based labels if necessary. For a replacement, read the new signed value and call assign. For a report, print query.

Try this sequence on the seven-vertex example. Query 1 returns 7. Set vertex 3 to 10 and query 1 returns 11. Set vertex 3 to 10 again. The second assignment has difference zero, so the answer remains 11. Set vertex 3 to -1. The difference is -11. The values under 1 are now -2,-1,3, which sum to zero. Vertex 2 still totals 8 and the root totals 16.

A useful hand test is to place every value at one. Query a leaf and expect one. Query the root and expect n. Set one leaf to zero. Query its ancestors and expect their counts to drop by one. Query its siblings and expect their totals to remain unchanged.

The query problem is solved with O((n+q) log n) time. The traversal supplies the interval, and the BIT handles value changes. No tree walk is needed after preprocessing.

### Picking the data structure

For point assignment and range sum, the BIT is a short solution with a small memory footprint. For point assignment and range maximum, you can use a segment tree over the same flattened values. For range assignment or range addition over a subtree with range sum, a lazy segment tree over the flattened array may be suitable. The mapping stays the same, but the operations provided by the structure must match the problem.



### Where the picture breaks

The subtotal slips work because every update changes each relevant sum by a known difference. A request to replace an entire range of values involves many individual changes. This point-change BIT alone does not support that request in logarithmic time.

### Mistakes and misconceptions

> [!watch] Adding the new value
> A leaf with value 5 set to 7 becomes 12 if you add 7. Add 2.

> [!watch] Forgetting the stored value
> Set 5 to 7 then to 9. Using the old 5 again adds 4 and gives 11. Store each new value.

> [!watch] Updating the vertex label
> If tin[3] is 2, adding at index 3 changes vertex 4. Always map through tin.

> [!watch] Starting the loop at position 0
> The lowest set bit of 0 is 0, so `i += i & -i` stays at 0: an endless loop. The vertex with the entry number 0 is the root, so the very first update hangs. Add 1 to every position first.

> [!watch] Adding one to the right end
> Vertex 1 has the range `[1, 4)`. In the tree the positions count from 1, so you may think of `prefix(5)`. That already contains the value 5 of vertex 2, and the sum is 12 instead of 7. The two shifts cancel: `prefix(4) - prefix(1)`.

> [!watch] Assuming values must be positive
> A leaf of value -7 has sum -7. BIT addition and prefix subtraction work for signed values.

> [!watch] Sums in `int`
> Three offices with 10^9 each lie below one cell of the tree: 3 · 10^9 does not fit. The single values were harmless, and small tests pass. Make cells, differences and answers `long long`.

### Check yourself

Which cells does index 0 update in a BIT of length 7?

<details class="answer">
<summary>Convert to internal 1.</summary>

Cells 1, 2 and 4: index 0 is position 1, and each step adds the lowest set bit.

</details>

Which cells does prefix(6) visit?

<details class="answer">
<summary>Subtract the lowbit.</summary>

Cells 6 and 4. `6 = 110`: remove the lowest one and you get `100 = 4`, remove the next and you get 0, where the walk ends.

</details>

What is the difference if value -4 becomes 5?

<details class="answer">
<summary>New minus old.</summary>

9, because `5 - (-4) = 9`.

</details>

Does changing a value invalidate tin or tout?

<details class="answer">
<summary>Think about what DFS uses.</summary>

No. They depend only on the shape of the tree and the order of the walk.

</details>

How do you find the sum of all vertices?

<details class="answer">
<summary>Use the root's boundaries.</summary>

Ask for the root: its range covers all positions.

</details>

Can a standard sum BIT maintain arbitrary range minimum after assignments?

<details class="answer">
<summary>Does prefix subtraction recover minimum?</summary>

No. When the smallest value grows, a cell cannot tell which one is the next smallest. Use a segment tree.

</details>

### Change one thing

Start with values 8,-2,6,3,5,-4,7 in entry order. Change vertex 5 from -4 to 1. Internal position 6 changes by +5, and the next position 8 is outside the array. Vertex 2's sum becomes 13 while vertex 1 stays 7.

### Variants and extensions

A point increment operation can call b.add directly with the given delta, provided the remembered value is also incremented if later assignments are supported. A static sum uses prefix arrays for O(1) queries. For a dynamic minimum or maximum, keep the same Tour and replace the BIT with a segment tree.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: TR-04/03.trace.md}}

### Quick recap

Treat vertex changes as point additions at tin[u]. Maintain the previous value so assignment becomes a difference. Query the BIT over [tin[u],tout[u]) and expect logarithmic time per operation.
