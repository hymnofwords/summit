---
id: DS-20.02
title: "Separate chaining vs open addressing"
level: L2
hard: false
prereqs: ["DS-20.01"]
cues: ["separate chaining", "open addressing", "linear probing", "quadratic probing", "double hashing", "primary clustering", "secondary clustering", "tombstone deletion", "probe count formulas"]
---

> [!story] Overflow tents vs walking down the hotel hallway
> When two guests get assigned room #42, you have two choices. **Separate chaining** hangs a bunk-bed chain off room #42 (storing extra nodes outside the main hallway). **Open addressing** refuses extra rooms—the guest simply walks down the hallway (`43, 44, 45...`) checking doors until finding an empty room right inside the main array.

### Separate chaining

Each bucket `table[i]` holds the head of a small linked list (or dynamic array) of colliding `(key, value)` entries.
- **Pros:** simple deletion (just unlink the node); tolerates load factors $\alpha > 1$ smoothly; stable pointers/references to entries on resize (required by C++ `std::unordered_map`!).
- **Cons:** every entry incurs a separate heap allocation + `next` pointer overhead + **pointer chasing** (each hop is a potential L2/L3/DRAM cache miss!).
- **Expected probes** (assuming uniform hashing, load factor $\alpha = n/m$):
  - **Unsuccessful lookup:** $1 + \alpha$ (scan whole bucket; or $\alpha$ comparisons).
  - **Successful lookup:** $1 + \frac{\alpha}{2}$ (on average, half the chain).

### Open addressing

All `(key, value)` entries live **directly inside one flat contiguous array** (requiring $\alpha < 1$). On collision at slot $h(k)$, probe a deterministic sequence $h(k, 0), h(k, 1), h(k, 2), \dots \pmod m$:

| Probing scheme | Formula $h(k, i) \pmod m$ | Clustering behaviour | Cache locality |
|---|---|---|---|
| **Linear probing** | $(h_1(k) + i) \bmod m$ | **Primary clustering:** contiguous runs grow snowballs because longer runs are more likely to be hit next! | **Best** (stays inside the same 64-byte cache line!) |
| **Quadratic probing** | $(h_1(k) + c_1 i + c_2 i^2) \bmod m$ | Eliminates primary clustering; suffers **secondary clustering** (same $h_1$ → same path) | Good initially, spreads out |
| **Double hashing** | $(h_1(k) + i \cdot h_2(k)) \bmod m$ (with $\gcd(h_2, m) = 1$) | Eliminates *both* primary and secondary clustering! | Poorer (random jumps across RAM) |

### Exact expected probe counts (Knuth's analysis)

Under **uniform / double hashing** ($\alpha = n/m < 1$):

$$E[\text{miss}] \approx \frac{1}{1 - \alpha} \qquad\qquad E[\text{hit}] \approx \frac{1}{\alpha}\ln\frac{1}{1 - \alpha}$$

Under **linear probing** (primary clustering penalises high $\alpha$ sharply!):

$$E[\text{miss}] \approx \frac{1}{2}\left(1 + \frac{1}{(1 - \alpha)^2}\right) \qquad\qquad E[\text{hit}] \approx \frac{1}{2}\left(1 + \frac{1}{1 - \alpha}\right)$$

Look at the dramatic numbers as $\alpha$ approaches $1$:

| Load factor $\alpha$ | Linear (hit / miss) | Uniform / Double (hit / miss) |
|---|---|---|
| `0.50` | `1.50` / **`2.50`** | `1.39` / `2.00` |
| `0.75` | `2.50` / **`8.50`** | `1.85` / `4.00` |
| `0.90` | `5.50` / **`50.50`** | `2.56` / `10.00` |
| `0.95` | `10.50` / **`200.50`** | `3.15` / `20.00` |

*Surprise:* at moderate loads ($\alpha \le 0.7$), **linear probing often beats double hashing in real wall-clock speed** because reading 4 consecutive entries from one 64-byte L1 cache line takes ~4 cycles total, whereas 2 random cache misses cost ~100–300 cycles!

### Deletion and tombstones

In open addressing, setting a deleted slot back to `EMPTY` **breaks lookup correctness** for any key that probed *past* that slot during insertion!

The classic fix marks deleted slots as **`TOMBSTONE`** (a special sentinel):
- **Lookup** skips over tombstones and stops only at a truly `EMPTY` slot.
- **Insert** may reuse the *first* tombstone encountered (after confirming the key does not already exist later in the probe chain!).

> [!watch] Watch out: tombstone pollution
> Even if you delete 90% of keys so live load $\alpha_{\text{live}} = 0.05$, if 85% of slots hold tombstones then misses still scan through 90% of the table! Track `tombstones` separately and trigger a table rehash/cleanup whenever `(live + tombstones) / m > threshold`. (Better yet: Robin Hood hashing eliminates tombstones completely—see [[DS-20.03]]!)

> [!pause] Pause and check
> In quadratic probing $(h_1(k) + i^2) \bmod m$, why is choosing $m = \text{prime}$ important? (Alternatively, for $m = 2^k$, what formula visits all $m$ slots?)

<details class="answer">
<summary>Answer</summary>

With prime $m$, the first $\lceil m/2 \rceil$ probes are guaranteed distinct (so an insert always succeeds if $\alpha < 0.5$). With $m = 2^k$, using **triangular numbers** $h_1(k) + \frac{i(i+1)}{2} \bmod 2^k$ is mathematically guaranteed to visit *every single slot* exactly once before repeating!
</details>
