---
id: DIS-02.01
title: "Parallel map, reduce and Blelloch scan (prefix sum)"
level: L2
hard: true
prereqs: ["DIS-01.04"]
cues: ["parallel map", "tree reduction", "prefix sum", "scan", "Blelloch", "upsweep", "downsweep", "stream compaction", "associative operator"]
---

Three higher-order primitives — **map**, **reduce**, and **scan** — express the vast majority of parallel algorithms on CPUs, GPUs, and clusters.

![Blelloch parallel exclusive prefix-sum showing upsweep reduce tree and downsweep scan tree](img/overview.svg)

### Map and tree reduction

- **Map:** Apply pure function $f$ to every element independently: $T_1 = O(n)$, $T_\infty = O(1)$.
- **Tree reduction:** Fold an **associative** binary operator $\oplus$ (like `+`, `min`, `max`, `*`, matrix multiply) pairwise in a balanced binary tree:
  - Total operations: $n - 1 \implies T_1 = \Theta(n)$ (work-efficient!).
  - Tree height: $\lceil \log_2 n \rceil \implies T_\infty = \Theta(\log n)$.

### Exclusive prefix sum (Blelloch scan)

Given array $A = [a_0, a_1, \dots, a_{n-1}]$ and identity element $0$, the **exclusive scan** produces:
$$\text{out}[i] = a_0 \oplus a_1 \oplus \dots \oplus a_{i-1} \qquad (\text{with } \text{out}[0] = 0)$$

Although every output appears to depend sequentially on the previous one, **Blelloch's algorithm (1990)** breaks that dependency using **two balanced-tree passes**, achieving **$O(n)$ work and $O(\log n)$ span** (assume $n$ is a power of 2):

1. **Upsweep (Reduce phase):** Build a binary tree bottom-up, replacing each right child at stride `d` with `left + right` (leaving the total sum at `A[n - 1]`).
2. **Zero root:** Save total if needed, then set `A[n - 1] = 0` (the identity element).
3. **Downsweep phase:** Walk top-down. For every parent pair `(left, right)`: save `t = A[left]`, set `A[left] = A[right]`, and set `A[right] = t + A[right]`.

```python
def blelloch_exclusive_scan(arr: list[int]) -> list[int]:
    a = list(arr)
    n = len(a)
    assert n > 0 and (n & (n - 1)) == 0, "n must be a power of 2"
    # 1. Upsweep (parallelizable inner loop at each level)
    stride = 1
    while stride < n:
        step = stride * 2
        for i in range(step - 1, n, step):
            a[i] += a[i - stride]
        stride = step
    # 2. Clear root
    a[n - 1] = 0
    # 3. Downsweep (parallelizable inner loop at each level)
    stride = n // 2
    while stride >= 1:
        step = stride * 2
        for i in range(step - 1, n, step):
            left = a[i - stride]
            a[i - stride] = a[i]
            a[i] += left
        stride //= 2
    return a

print(blelloch_exclusive_scan([3, 1, 7, 0, 4, 1, 6, 3]))
# Output: [0, 3, 4, 11, 11, 15, 16, 22]
```

#### Worked trace on `[3, 1, 7, 0, 4, 1, 6, 3]`

| Phase | Array state |
|---|---|
| Input | `[3, 1, 7, 0, 4, 1, 6, 3]` |
| Upsweep `stride=1` | `[3, 4, 7, 7, 4, 5, 6, 9]` |
| Upsweep `stride=2` | `[3, 4, 7, 11, 4, 5, 6, 14]` |
| Upsweep `stride=4` | `[3, 4, 7, 11, 4, 5, 6, 25]` |
| Clear root | `[3, 4, 7, 11, 4, 5, 6, 0]` |
| Downsweep `stride=4` | `[3, 4, 7, 0, 4, 5, 6, 11]` |
| Downsweep `stride=2` | `[3, 0, 7, 4, 4, 11, 6, 16]` |
| Downsweep `stride=1` | **`[0, 3, 4, 11, 11, 15, 16, 22]`** |

### Why scan is the Swiss Army knife of parallelism

- **Stream compaction (parallel filter):** Map predicate to `0/1` flags `[1,0,1,1,0,1]`, exclusive scan → `[0,1,1,2,3,3]`. Every element where `flag[i] == 1` writes in parallel to `out[scan[i]]` with **zero write conflicts**!
- **Parallel quicksort partition & radix sort:** Run compaction for `< pivot` and `>= pivot` (or bit `0` vs bit `1`).
- **Linear recurrences ($x_i = a_i x_{i-1} + b_i$):** Encode as associative $2 \times 2$ affine matrix multiplication and scan!

<details class="answer">
<summary>Check: What happens if you apply parallel tree reduction or scan to a *non-associative* operator like subtraction (`a - b`)?</summary>

Grouping order changes the result! `((10 - 3) - 2) = 5`, whereas `(10 - (3 - 2)) = 9`. Parallel trees only match sequential left-to-right semantics when the operator is associative.
</details>
