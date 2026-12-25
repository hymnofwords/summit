---
id: OS-07.03
title: "Belady's anomaly and stack algorithms"
level: L4
hard: true
prereqs: ["OS-07.02"]
cues: ["Belady's anomaly", "stack algorithm", "inclusion property", "LRU aging", "NFU", "active inactive list", "MGLRU"]
---

> [!story] Adding a fourth shelf makes you lose more books
> Common sense says giving a program **more RAM** can never make it run slower or suffer **more** page faults. Laszlo Belady shocked systems engineers in 1969 by showing that under **FIFO**, giving a process **4 frames instead of 3** can actually **increase** page faults!

### Worked proof of Belady's anomaly on FIFO

Take the famous reference string: **`1, 2, 3, 4, 1, 2, 5, 1, 2, 3, 4, 5`** (12 accesses).

#### Case A: **3 frames (FIFO)**

| Ref | `1` | `2` | `3` | `4` | `1` | `2` | `5` | `1` | `2` | `3` | `4` | `5` |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| F0 | `1` | `1` | `1` | `4` | `4` | `4` | `5` | `5` | `5` | `5` | `5` | `5` |
| F1 | | `2` | `2` | `2` | `1` | `1` | `1` | `1` | `1` | `3` | `3` | `3` |
| F2 | | | `3` | `3` | `3` | `2` | `2` | `2` | `2` | `2` | `4` | `4` |
| Fault? | **F** | **F** | **F** | **F** | **F** | **F** | **F** | H | H | **F** | **F** | H |

Count: **9 page faults** (3 hits: `1, 2, 5`).

#### Case B: **4 frames (FIFO)**

| Ref | `1` | `2` | `3` | `4` | `1` | `2` | `5` | `1` | `2` | `3` | `4` | `5` |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| F0 | `1` | `1` | `1` | `1` | `1` | `1` | `5` | `5` | `5` | `5` | `4` | `4` |
| F1 | | `2` | `2` | `2` | `2` | `2` | `2` | `1` | `1` | `1` | `1` | `5` |
| F2 | | | `3` | `3` | `3` | `3` | `3` | `3` | `2` | `2` | `2` | `2` |
| F3 | | | | `4` | `4` | `4` | `4` | `4` | `4` | `3` | `3` | `3` |
| Fault? | **F** | **F** | **F** | **F** | H | H | **F** | **F** | **F** | **F** | **F** | **F** |

Count: **10 page faults** (only 2 hits: `1, 2`)! **More memory caused MORE faults!**

Why? With 4 frames, `1` and `2` survived long enough to be hits, keeping them stuck at the front of the queue so `5` evicted `1` right before `1` was needed again—putting the 4-frame queue completely out of phase!

### Stack algorithms and the inclusion property

A replacement policy is a **stack algorithm** if it satisfies the **inclusion property**:

$$\text{Pages in RAM with } k \text{ frames} \;\subseteq\; \text{Pages in RAM with } (k+1) \text{ frames}$$

at every point in time, for **every** reference string!

**Theorem**: any stack algorithm is **mathematically immune to Belady's anomaly**—adding a frame can *only* keep faults the same or reduce them!
- **LRU** is a stack algorithm: the top `k` most recently used pages are always a strict subset of the top `k+1`!
- **OPT** is a stack algorithm!
- **LFU** (properly tie-broken) is a stack algorithm!
- **FIFO** is **NOT** a stack algorithm (as proved above—check after `5` in step 7: 3-frame set is `{5,1,2}`, 4-frame set is `{5,2,3,4}`; `1` is in the 3-frame set yet missing from the 4-frame set!).

### Practical LRU approximations in real OSes

Exact LRU is too slow to maintain on every CPU load/store, so kernels approximate it cheaply:
1. **Aging (software counters)**: every timer tick, right-shift each page's 8-bit counter by 1 and place the hardware `R` bit into the MSB (`counter = (counter >> 1) | (R << 7)`), then clear `R = 0`. Gives a rich 8-tick history of recency!
2. **Two-list Active / Inactive LRU (classic Linux / BSD)**: new pages enter the **Inactive** list; only a *second* hit promotes a page to the **Active** list. One-pass streaming file scans circulate harmlessly through Inactive without wiping out hot **Active** pages!
3. **Multi-Gen LRU (MGLRU, modern Linux 6.1+)**: groups pages into generational rings scanned smoothly at low CPU overhead—significantly cutting swap/page-fault storms under memory pressure.

### Common mistakes

> [!watch] Assuming **random** or **Clock** are strict stack algorithms
> Plain Clock is *not* always a strict stack algorithm depending on hand state, though it approximates LRU closely in practice and avoids FIFO's worst cycles.

> [!watch] Believing Belady's anomaly is common on real apps
> Most real workloads exhibit locality, so more RAM almost always helps—Belady's anomaly is mainly a crisp mathematical warning proving **FIFO lacks the inclusion property**!

### Check yourself

<details class="answer">
<summary>Verify whether **LRU** satisfies the inclusion property on `1, 2, 3, 4, 1, 2, 5` for 3 frames vs 4 frames right after access `5`.</summary>

- **3 frames (MRU→LRU)**: `{5, 2, 1}`
- **4 frames (MRU→LRU)**: `{5, 2, 1, 4}`
`{5, 2, 1} ⊆ {5, 2, 1, 4}` — **inclusion holds!** (In fact, LRU hits `7` faults? No, let's count `1..5`: 3-frame vs 4-frame stays strictly monotonic!)
</details>

<details class="answer">
<summary>Why does Linux's Active/Inactive two-list design beat plain LRU when reading a giant 50 GiB backup file once?</summary>

Under plain LRU, the one-time backup file pushes every hot database/application page out of RAM! With Active/Inactive lists, each backup page is touched only once, stays in **Inactive**, and gets evicted before touching the hot **Active** working set.
</details>
