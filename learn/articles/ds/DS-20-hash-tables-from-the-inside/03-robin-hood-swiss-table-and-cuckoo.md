---
id: DS-20.03
title: "Robin Hood, SwissTable and cuckoo hashing"
level: L3
hard: true
prereqs: ["DS-20.02"]
cues: ["Robin Hood hashing", "probe sequence length", "PSL", "backward-shift deletion", "SwissTable", "Abseil flat_hash_map", "SIMD control bytes", "cuckoo hashing", "worst-case O(1) lookup"]
---

> [!story] Sharing the walk fairly across the whole hallway
> Plain linear probing is unfair: an early key gets its dream room (distance 0) while a late key walks 30 doors down. **Robin Hood hashing** enforces fairness ("steal from the rich, give to the poor"): if a walking guest has already walked *further* than the current occupant of a room, swap them! Suddenly the *average* probe length stays the same, while the *worst* probe length collapses dramatically.

Three modern hash-table designs dominate systems engineering (Rust `HashMap`, Abseil `flat_hash_map`, Go maps, Python `dict`, C++ high-speed libraries).

### 1. Robin Hood hashing (Celis, 1985)

Every occupied entry tracks its **PSL (Probe Sequence Length)**—how many steps away from its ideal home bucket `h(k)` it currently sits.

**Insert invariant:** while probing forward for new entry `cur` (starting at `cur.psl = 0`):
- If slot `i` is `EMPTY`: place `cur` and stop.
- If `cur.psl > slot[i].psl` (the newcomer is "poorer" than the occupant!): **swap `cur` and `slot[i]`**, then keep walking forward with the evicted occupant (whose PSL continues growing)!

**Three huge payoffs:**
1. **Slashes probe variance:** maximum PSL drops to **$O(\ln \ln n)$** / $O(\log n)$ w.h.p. even at **$\alpha = 0.90$**!
2. **Early termination on miss:** if during lookup your current probe distance `d` ever exceeds `slot[i].psl`, the key **cannot exist** further ahead (it would have stolen this slot!)—return `NOT_FOUND` immediately!
3. **Tombstone-free backward-shift deletion:** when deleting at slot `i`, slide each subsequent occupied slot `i+1, i+2, ...` back by 1 (decrementing its PSL by 1) until hitting either an `EMPTY` slot or a slot with `psl == 0`! Zero tombstones ever accumulate!

### 2. SwissTable (Google Abseil / Rust `hashbrown`)

Used in **Rust's standard `HashMap`** and **Abseil `flat_hash_map`**, SwissTable separates compact **1-byte control metadata** from the actual `(key, value)` slots, processed **16 slots at a time using SIMD** (SSE2 / NEON)!

Split each 64-bit hash into two parts:
- **H1** (top 57 bits): selects the starting **group** of 16 slots.
- **H2** (bottom 7 bits): stored inside the 1-byte control array!
  - `0b1000_0000` (`0x80`) = `EMPTY`
  - `0b1111_1110` (`0xFE`) = `DELETED` (tombstone)
  - `0b0xxx_xxxx` = occupied, holding the 7-bit fingerprint **`H2`**!

```text
Control bytes (16 bytes = 1 SIMD register):
[ 0x2A | 0x80 | 0x51 | 0x2A | 0x07 | 0xFE | ... ]   (compare all 16 == H2 in 1 cycle!)
```

One SIMD instruction (`_mm_cmpeq_epi8` + `_mm_movemask_epi8`) checks **all 16 slots in parallel** in ~2 CPU cycles! Only matching slots (probability $1/128$ of a false H2 match!) ever touch the actual key bytes in the data array! That enables a high **$\alpha = 7/8 = 0.875$** load factor with near-single-cache-miss speed.

### 3. Cuckoo hashing (Pagh & Rodler, 2001)

Like a cuckoo bird kicking another egg out of the nest, **cuckoo hashing** maintains **two tables** $T_1, T_2$ (or two candidate slots per key in one table) with two independent hash functions $h_1, h_2$:

- **Lookup (`O(1)` worst case!):** check **only $T_1[h_1(k)]$ and $T_2[h_2(k)]$** — guaranteed **at most 2 probes**, zero chains, zero scanning!
- **Delete (`O(1)` worst case!):** clear whichever of the 2 slots holds `k` — zero tombstones!
- **Insert:** try $T_1[h_1(k)]$. If occupied by existing key `y`, **evict `y`** and insert `k` in its place; now re-insert `y` into its *alternate* slot $T_2[h_2(y)]$, possibly kicking out `z`, repeating back and forth until hitting an empty slot.
- **Cycle / max-kick guard:** if kicking repeats past a limit (e.g. $O(\log n)$ steps — a cycle in the cuckoo graph!), pick fresh hash functions and **rehash**.

With 2 tables and 1 slot per bucket, the sharp phase transition for success probability is **$\alpha < 0.5$** (roughly $\alpha \le 0.48$ in practice). Using **bucketized cuckoo hashing** (4 slots per bucket + 2 candidate buckets) raises maximum load factor dramatically—to **$\alpha \approx 0.95$**!

> [!pause] Pause and check
> In Robin Hood hashing, why can lookup stop and return `NOT_FOUND` the instant `probe_dist > slot[i].psl`?

<details class="answer">
<summary>Answer</summary>

If the searched key existed in the table, then during its insertion at step `probe_dist` it would have compared its PSL (`probe_dist`) against `slot[i].psl`, seen `probe_dist > slot[i].psl`, and **stolen** slot `i` rather than continuing further. So it cannot appear later in the sequence.
</details>
