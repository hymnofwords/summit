---
id: DS-20.04
title: "Resizing, sizing and FKS perfect hashing"
level: L2
hard: false
prereqs: ["DS-20.02"]
cues: ["hash table resizing", "amortized doubling", "incremental resizing", "Redis dict", "prime vs power of two", "FKS perfect hashing", "two-level hashing", "minimal perfect hash"]
---

> [!story] Moving a warehouse while keeping the shop open
> When a hash table outgrows its load-factor threshold, it must move every key into a bigger array. Closing the shop for an entire afternoon to move 10 million boxes freezes every customer (**stop-the-world doubling**). **Incremental resizing** opens the new warehouse next door, sends new items there, and moves just 1–2 boxes per customer visit until the old warehouse is empty.

### Amortized doubling vs incremental resizing

- **Standard geometric resizing** doubles capacity ($m \to 2m$) whenever $\alpha$ crosses the threshold, rehashing all $n$ elements. Total cost across $n$ inserts is $O(n)$, so **amortised cost is $O(1)$ per insert**—yet the *single* insert triggering the resize suffers an $O(n)$ latency spike (hundreds of milliseconds on a large map!).
- **Incremental resizing** (used in **Redis `dict`** and real-time systems): keep **two tables** `ht[0]` (old) and `ht[1]` (new, $2\times$ size) plus a cursor `rehashidx`:
  - **Insertions** always go into `ht[1]`.
  - **Lookups and deletions** check `ht[0]`, and if not found check `ht[1]`.
  - On *every* operation (insert/lookup/delete), migrate **1 non-empty bucket** (or a small constant number) from `ht[0][rehashidx]` to `ht[1]`.
  - When `ht[0]` becomes empty, replace `ht[0] = ht[1]` and free the old table.
  - Result: **strict $O(1)$ worst-case work per step** (no latency spikes!), using $3\times$ memory temporarily during migration.

### Power-of-two vs prime table sizes

| Table size $m$ | Bucket mapping | Trade-off |
|---|---|---|
| **Power of two** ($2^k$) | `h & (m - 1)` (~1 CPU cycle!) | **Ignores upper bits of `h`!** Requires a strong bit-mixing hash function |
| **Prime** ($p$) | `h % p` (~10–40 cycles integer div, or fast Barrett/Lemire multiply-shift) | Mixes all bits automatically; resists stride patterns like multiples of 8 |

*(Pro tip: **Lemire's fastrange trick** computes `(u64(h) * u64(m)) >> 32` for any 32-bit `m`—no division instruction and uses the **high** bits!)*

### FKS two-level static perfect hashing

Suppose your key set $S$ of size $n$ is **static** (never changes after construction)—for instance, language keywords, compiler opcodes, DNS blocklists, or dictionary words. Can you guarantee **zero collisions** and **strict $O(1)$ worst-case lookup** in **$O(n)$ total space**?

Fredman, Komlós, and Szemerédi (1984) proved **yes** with an astonishingly simple **two-level scheme**:

1. **Level 1:** pick a universal hash function $h$ mapping $n$ keys into $m = n$ buckets. Let $c_i$ be the number of keys landing in bucket $i$. Repeat picking $h$ (expected **$< 2$ tries!**) until:
   $$\sum_{i=0}^{n-1} c_i^2 < 4n$$
   *(Why? By universal hashing, $E[\sum \binom{c_i}{2}] \le \binom{n}{2}/n < n/2$, so $E[\sum c_i^2] = E[\sum c_i + 2\sum\binom{c_i}{2}] < 2n$. By Markov's inequality, $\Pr[\sum c_i^2 \ge 4n] \le 1/2$!)*
2. **Level 2:** for each bucket $i$ with $c_i > 0$, allocate a tiny secondary table $S_i$ of **size $m_i = c_i^2$** and pick a random universal hash $h_i$ until $S_i$ has **zero collisions**! (With $c_i^2$ slots and $c_i$ keys, collision probability is $\le \binom{c_i}{2}/c_i^2 < 1/2$, so expected tries $< 2$!)

- **Total space:** $\sum_{i=0}^{n-1} c_i^2 < 4n = O(n)$!
- **Lookup:** compute $i = h(k)$, then compute $j = h_i(k)$ in $S_i$, compare `S_i[j].key == k` — **at most 2 array reads, guaranteed $O(1)$ worst case, zero loops!**
- **Build time:** expected **$O(n)$**!

> [!pause] Pause and check
> Suppose a static set of $n$ keys hashes uniformly into a *single* table of size $n^2$ (no second level). What is the probability of zero collisions? Why do we use **two** levels in FKS instead?

<details class="answer">
<summary>Answer</summary>

With one table of size $n^2$, expected colliding pairs are $\binom{n}{2}/n^2 < 1/2$, so at least half of random hashes are completely collision-free—*but* a single table takes $O(n^2)$ space (1 TB for $10^6$ keys!). FKS applies the quadratic-space trick only *inside each small bucket* $c_i^2$, summing to $< 4n = O(n)$ total space!
</details>
