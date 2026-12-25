---
id: ARC-06.02
title: "Cache geometry and address mapping"
level: L3
hard: true
prereqs: ["ARC-06.01"]
cues: ["cache geometry", "tag index offset", "direct-mapped cache", "set-associative cache", "fully associative cache", "valid bit", "dirty bit", "cache metadata overhead"]
---

> [!story] Filing cabinets with numbered drawers
> Suppose you have 64 file folders holding recipes from millions of possible page numbers. In a **direct-mapped** cabinet, page `P` can live in *only one* specific drawer (`P mod 64`)—fast to find, yet two popular recipes needing Drawer 5 evict each other constantly. In a **4-way set-associative** cabinet, you have 16 drawers, each holding **4 folders**—you look up `P mod 16` and quickly check all 4 slots. In a **fully associative** cabinet, any recipe goes anywhere—no collisions, yet you must search every single folder at once.

When the CPU issues a memory address, the cache hardware must decide in **one or two nanoseconds** whether that exact 64-byte line is present, and if so, return the requested bytes. It achieves this by slicing the address into three bit fields:

```text
|<-------------- Address width (A bits) -------------->|
+----------------------+----------------+--------------+
|      Tag (t bits)    | Index (s bits) | Offset (b)   |
+----------------------+----------------+--------------+
```

- **Offset ($b$ bits)**: picks which byte inside the cache line (`block_size` = $2^b$ bytes).
- **Index ($s$ bits)**: picks which **set** to look in (`num_sets` = $S = 2^s$).
- **Tag ($t = A - s - b$ bits)**: stored alongside each cache line to verify the block currently living there matches the requested upper address bits.

### Three cache organisations

Given data capacity $C$, block/line size $B$, and associativity $k$ (ways per set):
$$S = \frac{C}{B \cdot k}$$

| Organisation | Ways ($k$) | Sets ($S$) | Lookup hardware | Conflict risk | Typical use |
|---|---:|---:|---|---|---|
| **Direct-mapped** | 1 | $C / B$ | 1 tag comparator (fastest) | High | Simple embedded / L1 prototypes |
| **$k$-way set-associative** | $2, 4, 8, 16$ | $C / (B \cdot k)$ | $k$ parallel tag comparators | Low | **L1 (4–8 way), L2 (8–16 way), L3 (12–16 way)** |
| **Fully associative** | $C / B$ | 1 | Comparator on every entry (expensive, power-hungry) | Zero | Small **TLBs** (32–64 entries), victim caches |

### Worked example: slicing bits & computing total SRAM overhead

Consider a **32-bit byte-addressed** machine with a **32 KiB, 4-way set-associative** write-back cache using **64-byte lines**.

1. **Line size** $B = 64 = 2^6$ bytes $\implies$ **Offset** $b = \mathbf{6\text{ bits}}$ (`addr[5:0]`).
2. **Number of lines** $= 32\text{ KiB} / 64\text{ B} = 2^{15} / 2^6 = 2^9 = \mathbf{512\text{ lines}}$.
3. **Number of sets** $S = 512 / 4 = 128 = 2^7$ sets $\implies$ **Index** $s = \mathbf{7\text{ bits}}$ (`addr[12:6]`).
4. **Tag bits** $t = 32 - 7 - 6 = \mathbf{19\text{ bits}}$ (`addr[31:13]`).

Now compute the **metadata bits per line** (assuming 1 valid bit + 1 dirty bit + 19 tag bits; ignoring LRU bits for a moment):
- Metadata per line $= 1 + 1 + 19 = 21\text{ bits}$.
- Total metadata $= 512 \times 21 = 10{,}752\text{ bits} = 1{,}344\text{ bytes} \approx 1.31\text{ KiB}$.
- Total SRAM $= 32\text{ KiB data} + 1.31\text{ KiB metadata} = \mathbf{33.31\text{ KiB}}$ (~4.1% overhead).

#### Worked access lookup

Suppose the CPU reads `addr = 0x0040_1288`:
- Binary low 13 bits (`0x1288`): `1 0010 1000 1000`
  - **Offset** (`bits 5:0`): `001000` = byte `8` inside the 64-byte line.
  - **Index** (`bits 12:6`): `1001010` = set `74`.
  - **Tag** (`bits 31:13`): `0x0040_1288 >> 13` = `0x00200`.
- Hardware jumps directly to **set 74**, compares `0x00200` against all **4 ways** in parallel, checks `valid == 1`, and if one matches, returns the requested word starting at byte `8`!

### Why use middle bits for Index (not upper bits)?

Consecutive addresses change in the **low** bits (right above the offset). Using middle bits as the **Index** spreads consecutive array cache lines evenly across all sets (`0, 1, 2, ..., S-1`). If upper bits were used instead, an entire 1 MiB array would map to the exact same single set!

### Common mistakes

> [!watch] Confusing `valid` bit with `dirty` bit
> **Valid = 1** means the slot holds real memory data (starts `0` on power-up or flush). **Dirty = 1** (only in write-back caches) means the CPU modified that line and RAM is currently out of date.

> [!watch] Computing `sets = cache_size / block_size` on a set-associative cache
> That formula gives the **total number of lines**, not sets! You must also divide by associativity `k`.

> [!watch] Assuming cache size changes the offset width
> Offset bits depend **solely** on cache line size (`log2(B)`). Changing capacity or associativity moves bits between `Tag` and `Index`, never `Offset`.

### Check yourself

<details class="answer">
<summary>For a 48-bit address, 64 KiB 8-way cache with 64-byte lines, find Offset, Index, and Tag bits.</summary>

- Offset: $\log_2(64) = \mathbf{6}$ bits.
- Lines: $65{,}536 / 64 = 1024$. Sets: $1024 / 8 = 128 = 2^7 \implies$ Index: $\mathbf{7}$ bits.
- Tag: $48 - 7 - 6 = \mathbf{35}$ bits.
</details>

<details class="answer">
<summary>How many index bits does a 32-entry fully associative cache have?</summary>

**0 bits!** There is only $S = 1$ set containing all 32 entries, so every address bit above the offset belongs to the Tag.
</details>
