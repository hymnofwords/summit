---
id: ARC-06.05
title: "Writing cache-friendly code"
level: L3
hard: false
prereqs: ["ARC-06.03"]
cues: ["cache-friendly code", "row-major column-major", "AoS vs SoA", "array of structs", "struct of arrays", "cache blocking", "loop tiling", "matrix multiply tiling", "false sharing", "cache line padding"]
---

> [!story] Serving soup one table at a time vs running back and forth
> Imagine multiplying two huge grids of numbers stored row-by-row on index cards. A naive loop fetches a row from Grid A and jumps down every card of a *column* in Grid B—pulling a whole 64-byte sleeve just to read one number, then throwing the sleeve away before reading the next. Reordering the loop (or working on small sticky-note tiles that fit on your desk) does the **exact same arithmetic** yet runs **10× to 30× faster**.

Understanding [[ARC-06.01]]–[[ARC-06.04]] lets you write software that works *with* the silicon instead of fighting it. Five practical habits capture 90% of real-world cache speedups.

### 1. Match loop order to memory layout (row-major vs column-major)

In C, C++, Rust, Go, and Python/NumPy (default), 2D arrays are stored **row-major**: `M[r][c]` and `M[r][c+1]` sit side by side. (In Fortran, Julia, and MATLAB, they are **column-major**.)

Compare classic matrix multiply (`C += A * B`, size `N × N` of 8-byte `double`s):

| Loop Order | Inner Loop Access Pattern (`k` or `j` moving +1) | Cache Behaviour |
|---|---|---|
| `i, j, k` (naive) | `A[i][k]` stride 1; `B[k][j]` **stride `N`!** | **Terrible** — `B` misses almost every access for large `N` |
| `i, k, j` (reordered) | `A[i][k]` invariant; `B[k][j]` stride 1; `C[i][j]` stride 1! | **Fast!** — sequential streaming + prefetcher friendly (often 5×–10× faster) |

In the `i, k, j` loop, you simply hoist `a_ik = A[i][k]` into a register, then zip straight across rows of `B` and `C`:
```python
for i in range(N):
    for k in range(N):
        a = A[i][k]
        for j in range(N):
            C[i][j] += a * B[k][j]
```

### 2. Cache blocking (loop tiling)

Even `i, k, j` loses speed once a row of `B` exceeds L1/L2 capacity—by the time `i` advances, early rows of `B` have already been evicted! **Tiling (blocking)** splits `A`, `B`, `C` into square $T \times T$ sub-matrices small enough that **all three tiles fit simultaneously in L1/L2**:

- Choose $T$ such that $3 \cdot T^2 \cdot \text{sizeof(element)} \le \text{L1 or L2 size}$.
- Example for 32 KiB L1D and 8-byte `double`s: $3 \cdot T^2 \cdot 8 \le 32{,}768 \implies T^2 \le 1365 \implies T \approx \mathbf{32}$.
- Working inside `32×32` blocks reuses each loaded cache line **$T = 32$ times** before evicting it, cutting DRAM bandwidth by a factor of $O(T)$!

### 3. Struct of Arrays (SoA) vs Array of Structs (AoS)

Suppose a game stores 1,000,000 particles, each 64 bytes (`x, y, z, vx, vy, vz, colour, name, flags, ...`), and a hot loop only updates `x += vx`.

- **AoS** (`Particle particles[N]`): every 64-byte cache line loaded holds **1** particle's `x` and `vx` plus 48–56 bytes of cold data (`name`, `colour`). **80%+ of cache and RAM bandwidth is wasted!**
- **SoA** (`float x[N], y[N], vx[N], ...`): every 64-byte cache line holds **16 consecutive `x` floats**—100% cache utilization **and** instant SIMD vectorisation ([[ARC-08.03]])!

### 4. Contiguous containers over pointer chasing

Arrays / vectors beat linked lists and pointer-heavy binary trees for almost all practical sizes because contiguous elements yield spatial locality and predictable hardware prefetching. Even a binary heap beats a pointer-based tree; **B-trees** (many keys packed per cache-line node) beat red-black trees in databases and standard maps.

### 5. Watch out for false sharing and power-of-two strides

- **False sharing** (multicore): Thread 0 increments `counters[0]` and Thread 1 increments `counters[1]`. Because both sit inside the same 64-byte cache line, the line ping-pongs between cores' L1 caches on every write! Fix: accumulate into thread-local variables, or pad/align each thread's counter to `64` bytes (`alignas(64)`).
- **Power-of-two strides**: walking a `1024 × 1024` `float` matrix (`4096` bytes/row) column-by-column lands *every* row in the exact same L1 set, causing 100% conflict misses. Changing stride slightly or tiling fixes it completely.

### Common mistakes

> [!watch] Assuming big-O alone determines runtime
> Traversing an array in column-major order and row-major order are both $O(N^2)$, yet differ by **10×–30×** on large arrays due purely to cache lines and TLB misses!

> [!watch] Over-padding tiny structs unconditionally
> Padding every struct to 64 bytes fixes false sharing *only* for cross-thread hot writes—doing it to read-mostly data wastes 8× cache capacity and slows your code down!

### Check yourself

<details class="answer">
<summary>A `float` array (4 bytes each) of size 1024×1024 is summed row-major vs column-major (64-byte cache lines, no prefetching). Approximately how many times more cache misses does column-major suffer?</summary>

Each 64-byte cache line holds **16 `float`s**. Row-major gets 1 miss per 16 elements (`N^2 / 16`). Column-major misses on **every** element (`N^2`, assuming the matrix exceeds cache)—roughly **16× more cache misses** (plus huge TLB thrashing!).
</details>

<details class="answer">
<summary>If you update `x`, `y`, and `z` *always together* on every particle, is AoS or SoA better?</summary>

When all fields in a small struct (say 12–16 bytes) are accessed together every time, **AoS** keeps them in the same single cache line lookup—simpler and fast! SoA shines when hot loops touch only a *subset* of a large struct, or when auto-vectorising across elements.
</details>
