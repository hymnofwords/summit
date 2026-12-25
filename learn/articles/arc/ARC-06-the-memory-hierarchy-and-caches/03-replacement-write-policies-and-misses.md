---
id: ARC-06.03
title: "Replacement policies, write policies and the 3 Cs"
level: L3
hard: false
prereqs: ["ARC-06.02"]
cues: ["LRU", "pseudo-LRU", "FIFO replacement", "write-through", "write-back", "write-allocate", "no-write-allocate", "3 Cs", "compulsory miss", "capacity miss", "conflict miss", "coherence miss", "thrashing"]
---

> [!story] Keeping the bookshelf tidy
> When a new book arrives and your 4-slot shelf is full, someone has to go back to the warehouse. Do you return the book you haven't touched in the longest time (**LRU**), the one that arrived earliest (**FIFO**), or pick one at random? And if you scribbled margin notes in it (**write**), do you phone the warehouse immediately (**write-through**) or just write it all down when the book finally gets returned (**write-back**)?

Every cache miss forces two policy decisions: **which victim line to evict**, and **how writes update lower levels**. Understanding those plus the **3 Cs classification** tells you immediately *why* misses are happening and how to stop them.

### Eviction (replacement) policies

In a direct-mapped cache there is no choice—only one slot fits. In a $k$-way set-associative cache:

| Policy | How it chooses victim | Pros | Cons |
|---|---|---|---|
| **LRU** (Least Recently Used) | Longest time since last access | Exploits temporal locality well | Exact LRU needs $\lceil \log_2(k!) \rceil$ bits/set (expensive for $k \ge 8$) |
| **Tree Pseudo-LRU (PLRU)** | Binary tree of `(k-1)` direction bits pointing away from recent hits | Nearly matches LRU with tiny hardware | Occasional non-LRU victim on pathological patterns |
| **FIFO / Round-Robin** | Oldest *inserted* line | Simple counter | Can evict heavily used hot lines |
| **Random** | Arbitrary way | Zero state, avoids cyclic thrashing | Slightly higher miss rate on small caches |
| **RRIP / SRRIP** (modern LLCs) | Predicts re-reference interval | Resistant to giant streaming scans | More complex tuning |

Why do streaming scans crush naive LRU? If a program reads a 100 MiB video file once through a 32 MiB L3 cache, LRU eagerly evicts every hot lookup table to make room for dead video bytes (**cache pollution**). Modern Intel/AMD L3 caches use insertion policies (like SRRIP/DIP) that place suspected streaming lines near the eviction end so they don't wipe out hot working sets.

### Write policies: hit vs miss

| Situation | Option A | Option B |
|---|---|---|
| **Write hit** | **Write-through**: update cache *and* immediately send write down to next level (usually via a **write buffer**). Simpler; RAM always current; higher bus traffic. | **Write-back**: update *only* cache and set **`dirty = 1`**. Write back entire line only upon eviction. Cuts bandwidth dramatically when words are overwritten repeatedly! |
| **Write miss** | **Write-allocate** (fetch-on-write): load the missed line into cache first, then write it. Pairs naturally with **write-back**. | **No-write-allocate** (write-around): bypass cache and write straight to lower level. Pairs naturally with **write-through** (or streaming `movnti` writes). |

Almost all modern CPUs use **write-back + write-allocate** for L1/L2/L3 data caches because repeated writes to stack locals, counters, and arrays coalesce into a single DRAM writeback instead of hundreds.

### Classifying misses: the 3 Cs (+ Coherence)

Hill and Smith's classic taxonomy diagnoses **why** a miss occurred:

1. **Compulsory (cold) misses**: the *very first* time a block is ever accessed—unavoidable even with an infinite cache!
   - *Reduced by*: larger cache lines (spatial locality) or **hardware prefetching**.
2. **Capacity misses**: the cache cannot hold the program's entire **active working set**, even if it were *fully associative* with optimal replacement.
   - *Reduced by*: larger cache capacity, or **tiling/blocking** the algorithm so working sets fit.
3. **Conflict (collision) misses**: the working set *does* fit in cache, yet too many hot blocks map to the **same set** and evict each other (zero in a fully associative cache!).
   - *Reduced by*: higher **associativity**, victim cache, or avoiding power-of-two array strides.
4. **Coherence misses** (the "4th C" on multicore CPUs, see [[ARC-08.01]]): another core invalidated your cached line by writing to it (**true sharing** or **false sharing**).

#### Worked diagnosis: direct-mapped conflict miss

A direct-mapped cache has 64 sets with 64-byte lines (total size = **4 KiB**). A loop alternates reading `A[0]` at `0x0000` and `B[0]` at `0x1000` (4096 bytes apart).
- Both `0x0000` and `0x1000` have offset `0` and index `0` (`(0x1000 >> 6) % 64 = 64 % 64 = 0`)!
- Every single read evicts the other line—**100% miss rate** on just **two 64-byte lines** (128 bytes total)! That is a textbook **conflict miss**. Making the cache 2-way associative (or shifting `B` by 64 bytes) drops the steady-state miss rate to **0%**.

### Common mistakes

> [!watch] Confusing capacity misses with conflict misses
> Test mentally: *"Would this miss still happen in a fully associative cache of the **same byte size**?"* If **yes** $\to$ **capacity** miss. If **no** $\to$ **conflict** miss.

> [!watch] Thinking write-back is dangerous for crash consistency on RAM
> Write-back is completely invisible to CPU cores on the same coherent memory fabric. Persistence across power loss is a completely separate concern handled by disk/NVMe flushes (`fsync`, [[OS-08.03]]).

### Check yourself

<details class="answer">
<summary>In a 4-way write-back cache, a dirty line is evicted to make room for a read miss. How many DRAM transactions occur?</summary>

**Two**: (1) write the evicted dirty 64-byte line back to DRAM (often queued in a write-back buffer so it happens off the critical path), and (2) fetch the newly requested 64-byte line from DRAM.
</details>

<details class="answer">
<summary>Does doubling cache *line size* always reduce compulsory misses? What is the downside?</summary>

It reduces compulsory misses *when spatial locality exists* (one fetch loads more neighbouring bytes). Downsides: longer miss-transfer time, wasted bandwidth on random accesses, and **fewer total lines** in the same capacity (which can increase conflict misses and false sharing!).
</details>
