---
id: DIS-02.02
title: "Parallel sorting and merging"
level: L2
hard: true
prereqs: ["DIS-02.01", "DIS-01.04"]
cues: ["parallel mergesort", "parallel merge", "bitonic sort", "sorting network", "sample sort", "parallel radix sort"]
---

Standard sequential mergesort splits an array in two — both recursive halves are trivially independent! Yet if you keep the **merge step sequential** ($T_{\text{merge}} = \Theta(n)$), the critical path becomes:
$$T_\infty(n) = T_\infty(n/2) + \Theta(n) = \Theta(n)$$
Total parallelism collapses to $O(\log n)$! Unlocking high parallelism requires **parallelizing the merge itself**.

### Parallel merge via binary-search splitting

To merge two sorted arrays $A$ (length $n_1$) and $B$ (length $n_2$) with $n_1 \ge n_2$:
1. Pick the median element $x = A[m]$ where $m = \lfloor n_1 / 2 \rfloor$.
2. Run **binary search** on $B$ to find the index $q$ where all elements $B[0..q-1] < x$ and $B[q..] \ge x$.
3. Place $x$ directly at final output index **`m + q`**.
4. **In parallel**, recursively merge `(A[0..m-1], B[0..q-1])` into `out[0..m+q-1]` and `(A[m+1..], B[q..])` into `out[m+q+1..]`.

Because every step shrinks the larger array by at least half (and overall size drops by at least $1/4$ in the worst case), the span obeys:
$$T_\infty(n) = T_\infty(3n/4) + O(\log n) = \mathbf{O(\log^2 n)}$$
while total work stays **$O(n)$** (work-efficient!). Plugging parallel merge into mergesort yields:
- Work: $T_1(n) = \mathbf{O(n \log n)}$
- Span: $T_\infty(n) = \mathbf{O(\log^3 n)}$ (and refining with pipelining/co-rank lowers span to $O(\log^2 n)$ or $O(\log n \log \log n)$!).

### Bitonic sort (data-oblivious sorting networks)

On **GPUs, SIMD lanes, and FPGAs**, data-dependent branching causes warp divergence. A **bitonic sorting network** executes a **fixed, input-independent schedule of compare-and-swap gates**:
- A *bitonic sequence* rises monotonically then falls (or is a cyclic shift of one).
- Comparing element $i$ with $i + n/2$ splits any bitonic sequence of length $n$ into two bitonic sequences of length $n/2$ where every element in the first half is $\le$ every element in the second!
- Sorting proceeds recursively by merging pairs into alternating ascending/descending bitonic blocks.

Cost: $T_1 = \Theta(n \log^2 n)$ work (an extra $\log n$ factor — **not** work-efficient for huge CPU arrays), **$T_\infty = \Theta(\log^2 n)$** span, ideal for small/medium fixed-size GPU blocks and hardware circuits.

### Sample sort (distributed clusters)

On $P$ networked machines (MPI/Spark), multi-round merging wastes network bandwidth. **Sample sort** sorts in **one single all-to-all shuffle**:
1. Each machine sorts its local slice of size $n/P$.
2. Each picks $s$ evenly spaced **oversampled splitters** and sends them to a coordinator.
3. Coordinator sorts all $P \cdot s$ samples and picks **$P - 1$ global pivots**, partitioning the key space into $P$ balanced buckets.
4. Every machine binary-searches its sorted slice against the pivots and shuffles each range to its target owner machine.
5. Each machine performs one local $P$-way merge.

| Algorithm | Work $T_1$ | Span $T_\infty$ | Best hardware fit |
|---|---|---|---|
| Parallel mergesort (seq merge) | $O(n \log n)$ | $O(n)$ (poor!) | Only tiny $P$ |
| Parallel mergesort (par merge) | $O(n \log n)$ | $O(\log^2 n)$–$O(\log^3 n)$ | Multicore CPUs |
| Bitonic sort | $O(n \log^2 n)$ | $O(\log^2 n)$ | GPUs, SIMD, FPGAs |
| Sample sort | $O(n \log n)$ | Low sync rounds | Distributed clusters |

<details class="answer">
<summary>Check: In parallel merge, if `A = [2, 5, 8, 12, 19]` (`m = 2`, `x = 8`) and `B = [1, 4, 7, 10, 15]`, where is `8` written in the merged output?</summary>

Binary search finds `q = 3` (`B[0..2] = [1, 4, 7]` are strictly smaller than `8`, while `B[3] = 10 >= 8`). So `8` lands directly at output index `m + q = 2 + 3 = 5`, splitting the merge into two independent subproblems of lengths 5 and 4.
</details>
