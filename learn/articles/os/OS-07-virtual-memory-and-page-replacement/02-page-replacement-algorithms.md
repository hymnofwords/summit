---
id: OS-07.02
title: "Page replacement algorithms: OPT, FIFO, LRU, Clock and LFU"
level: L3
hard: false
prereqs: ["OS-07.01"]
cues: ["page replacement", "OPT", "Belady's MIN", "FIFO", "LRU", "Clock algorithm", "second chance", "enhanced clock", "LFU", "reference string", "page fault count"]
---

> [!story] Choosing which tool leaves the small toolbox
> When your 3-slot toolbox is full and you need a wrench, which tool goes back to the shed? A prophet tosses out whichever tool won't be needed for the longest time (**OPT**). A lazy clerk tosses out the one packed earliest (**FIFO**). A careful mechanic tosses out the one gathering the most dust (**LRU**)—or simply taps a chalk mark off tools as she glances around the circle (**Clock**).

When RAM has no free frames on a page fault, the OS picks a **victim frame** to evict. Let us trace the four classic algorithms on **3 physical frames** using the exact same reference string:

**Reference string:** `7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2` (13 accesses, starting empty).

### 1. FIFO (First-In, First-Out)

Evict the page loaded **earliest** (ignore subsequent hits!).

| Ref | `7` | `0` | `1` | `2` | `0` | `3` | `0` | `4` | `2` | `3` | `0` | `3` | `2` |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Frame | `7` | `7,0` | `7,0,1` | `2,0,1` | `2,0,1` | `2,3,1` | `2,3,0` | `4,3,0` | `4,2,0` | `4,2,3` | `0,2,3` | `0,2,3` | `0,2,3` |
| Fault? | **F** | **F** | **F** | **F** | H | **F** | **F** | **F** | **F** | **F** | **F** | H | H |

**FIFO total: 10 page faults.** (Notice `0` was hit right before `3`, yet FIFO evicted `0` two steps later anyway because it arrived early!)

### 2. OPT / Belady's MIN (Optimal — theoretical lower bound)

Evict the resident page that will **not be used for the longest time in the future**.

| Ref | `7` | `0` | `1` | `2` | `0` | `3` | `0` | `4` | `2` | `3` | `0` | `3` | `2` |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Frame | `7` | `7,0` | `7,0,1` | `2,0,1` | `2,0,1` | `2,0,3` | `2,0,3` | `2,4,3` | `2,4,3` | `2,4,3` | `2,0,3` | `2,0,3` | `2,0,3` |
| Fault? | **F** | **F** | **F** | **F** | H | **F** | H | **F** | H | H | **F** | H | H |

Check `2` arriving at step 4: `7` never appears again (evict `7`!). At `3`: `1` never appears again (evict `1`!). At `4`: `0` is at step 11, `2` at step 9, `3` at step 10 (evict `0`!).
**OPT total: 7 page faults.** Impossible to implement online (requires seeing the future), yet essential as a benchmark!

### 3. LRU (Least Recently Used)

Evict the resident page whose **last access was longest ago** (using the past to predict the future!).

| Ref | `7` | `0` | `1` | `2` | `0` | `3` | `0` | `4` | `2` | `3` | `0` | `3` | `2` |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| MRU→LRU | `7` | `0,7` | `1,0,7` | `2,1,0` | `0,2,1` | `3,0,2` | `0,3,2` | `4,0,3` | `2,4,0` | `3,2,4` | `0,3,2` | `3,0,2` | `2,3,0` |
| Fault? | **F** | **F** | **F** | **F** | H | **F** | H | **F** | **F** | **F** | **F** | H | H |

**LRU total: 9 page faults** (better than FIFO, worse than OPT—no exact timestamps needed? Actually exact LRU requires updating a list/timestamp on *every single memory read*, which is far too expensive for hardware/OS!).

### 4. Clock (Second-Chance) Algorithm *(how real OSes approximate LRU!)*

Arrange all frames in a **circular ring** with a **clock hand** pointer. Every PTE has a hardware **`R` (`Accessed` / Reference) bit** (set to `1` automatically on any read/write):
- On a **page fault**: inspect the frame at the clock hand:
  - If `R == 1`: clear `R = 0` (**second chance!**) and advance the hand.
  - If `R == 0`: **evict this frame!** Replace it with the new page (setting `R = 1`) and advance the hand.

*(Notice: when all frames are `R == 1`, one full lap clears everything and evicts the hand's starting frame—degrading smoothly to FIFO while sparing recently hit pages!)*

#### Enhanced Clock (prefers clean pages!)

Uses both **`R` (Referenced)** and **`M` (Modified / Dirty)** bits, favouring victims in this priority order:
1. `(R=0, M=0)` — neither recently used nor dirty (**free to evict!**).
2. `(R=0, M=1)` — unused recently, requires disk writeback.
3. `(R=1, M=0)` — recently used, clean.
4. `(R=1, M=1)` — recently used **and** dirty (worst victim!).

### 5. LFU (Least Frequently Used)

Tracks access counts and evicts the lowest count. Handles stable hot sets well, yet suffers from **historical pollution**: a page hammered 10,000 times during startup stays pinned forever even if dead afterwards! Needs periodic count decay/aging.

### Common mistakes

> [!watch] Moving a page to the back of the **FIFO** queue on a hit
> FIFO orders strictly by **load (insertion) time**, never by hit time! Moving on a hit turns FIFO into **LRU**.

> [!watch] Not setting `R = 1` on newly loaded pages in Clock
> A freshly loaded page should start with `R = 1` so it gets at least one full sweep before risking immediate eviction!

### Check yourself

<details class="answer">
<summary>On our reference string above (`7,0,1,2,0,3,0,4,2,3,0,3,2`), compare fault totals for FIFO, LRU, and OPT.</summary>

FIFO = **10**, LRU = **9**, OPT = **7**. (Notice 3 compulsory misses cannot be avoided? Actually 5 distinct pages `{7,0,1,2,3,4}` = **5 compulsory misses**—so OPT only took 2 extra misses!)
</details>

<details class="answer">
<summary>Why do real OSes prefer **Enhanced Clock** (using `R` and `M`) over plain Clock?</summary>

Evicting a **dirty** (`M=1`) page triggers an expensive disk writeback *plus* delays allocating the frame until the write completes. Preferring **clean** (`M=0`) victims cuts write I/O latency dramatically!
</details>
