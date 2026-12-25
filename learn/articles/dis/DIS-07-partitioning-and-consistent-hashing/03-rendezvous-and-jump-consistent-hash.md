---
id: DIS-07.03
title: "Rendezvous hashing, Jump Consistent Hash and Maglev"
level: L3
hard: true
prereqs: ["DIS-07.02"]
cues: ["rendezvous hashing", "HRW", "Highest Random Weight", "jump consistent hash", "Maglev hashing", "minimal disruption", "weighted nodes"]
---

Consistent hash rings need $O(NV)$ memory and careful vnode tuning. Three elegant modern alternatives outperform rings in specific settings.

### 1. Rendezvous hashing (Highest Random Weight / HRW)

For any key `k` and active node list `S`:
- Compute a combined score $w_i = h(k, \text{node}_i)$ for **every** node $i \in S$.
- Pick the node with the **maximum score**: $\arg\max_{i \in S} w_i$.

Why engineers love HRW:
- **Zero ring data structure, zero vnode variance:** Perfectly uniform balance *mathematically*!
- **Exact minimal disruption:** If node `X` dies, *only* keys that picked `X` fall back to their **2nd-highest** node — every other key stays untouched!
- **Replica selection is built in:** Just take the top $R$ scoring nodes!
- **Weighted nodes:** Scale score using $-\text{weight}_i / \ln(u_i)$ where $u_i \in (0, 1)$ is uniform hash (weighted rendezvous).
- **Only downside:** $O(N)$ per lookup (blazing fast for $N \le 100$ servers; slow if $N = 100{,}000$).

### 2. Jump Consistent Hash (Lamping & Veach, 2014)

Google's **Jump Consistent Hash** maps a 64-bit integer key to `N` numbered buckets **`0 .. N-1`** using **zero memory**, exact uniform balance, minimal movement ($1/(N+1)$ when growing $N \to N+1$), and **$O(\ln N)$ time** — in just **6 lines of code**:

```python
def jump_consistent_hash(key: int, num_buckets: int) -> int:
    b, j = -1, 0
    while j < num_buckets:
        b = j
        key = ((key * 2862933555777941757) + 1) & 0xFFFFFFFFFFFFFFFF
        j = int((b + 1) * (float(1 << 31) / float((key >> 33) + 1)))
    return b
```

**Strict limitation:** You can **only** grow or shrink `num_buckets` at the **tail** (bucket `N - 1`). If middle bucket `3` out of `10` dies, Jump Hash cannot skip `3` cleanly without pairing with a failover mapping — making it ideal for **logical shard IDs** (e.g., mapping keys → 1024 fixed logical shards, where a separate directory assigns shards to live servers).

### 3. Maglev hashing (Google edge load balancer)

Google's **Maglev** L4 load balancer needs **$O(1)$ per-packet lookup** at millions of packets/sec *plus* arbitrary backend removal with near-minimal connection disruption. Each backend generates a pseudo-random permutation of a prime-sized table $M$ (e.g., `65537`), and backends take **round-robin turns** filling their next unoccupied table slot!

Result: **guaranteed uniform load** (every backend gets $\lfloor M/N \rfloor$ or $\lceil M/N \rceil$ slots!), single-array-index **$O(1)$ lookup**, and minimal table churn when one backend fails.

<details class="answer">
<summary>Check: Which algorithm fits best for routing requests across 40 named cache servers where any random server may reboot independently, with zero vnode skew?</summary>

**Rendezvous hashing (HRW).** With $N = 40$, scoring 40 hashes takes microseconds, requires zero ring metadata or vnodes, balances load almost perfectly, and handles arbitrary single-server removals with minimal key churn.
</details>
