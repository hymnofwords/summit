---
id: PL-04.02
title: "Heap allocation and manual management"
level: L2
hard: false
prereqs: ["PL-04.01"]
cues: ["heap allocation", "malloc", "free list", "first fit", "best fit", "buddy allocator", "slab allocator", "internal fragmentation", "external fragmentation", "coalescing", "RAII", "dangling pointer", "double free"]
---

> [!story] Running a parking lot with odd-sized vehicles
> Motorcycles, sedans, and buses arrive and leave in arbitrary order—never nicely LIFO like cafeteria trays. You have to keep a ledger of empty painted bays, pick a spot when a bus pulls in, and merge adjacent empty bays when two cars leave side by side. Even when 40% of the lot is empty in total, a bus still cannot park if every empty space is split into tiny gaps.

When an object's size is unknown at compile time or its lifetime must outlast its creating function, it goes on the **heap**—a pool of memory requested from the OS (via `brk`/`sbrk` or `mmap`) and carved up by a user-space **allocator** (`malloc`/`free`, jemalloc, mimalloc).

### Allocator strategies

| Strategy | How it works | Strength | Weakness |
|---|---|---|---|
| **Free list (first-fit)** | Linked list of free blocks; take the first block large enough and split remainder | Fast average search | Clusters small splinters near the front |
| **Free list (best-fit)** | Search for the smallest free block that fits | Tighter fit | Slower; leaves tiny unusable slivers |
| **Next-fit** | Resume searching from where the last allocation ended | Spreads allocations evenly | Slightly worse locality |
| **Segregated size classes / slab** | Separate free lists per rounded size (16, 32, 64, 128 B, ...) | $O(1)$ alloc/free, low lock contention | Internal padding waste |
| **Buddy allocator** | Blocks have size $2^k$; split a block into two equal "buddies" and merge via XOR when both are free | Fast $O(\log N)$ split/coalesce, zero metadata search | Up to ~25–50% internal rounding waste |

### Fragmentation and coalescing

Two distinct forms of waste degrade heap efficiency:

- **Internal fragmentation:** unused bytes *inside* an allocated block (e.g. requesting 33 bytes from a 64-byte size class wastes 31 bytes).
- **External fragmentation:** enough *total* free bytes exist, yet they are broken into non-contiguous chunks too small to satisfy a large request.

To fight external fragmentation, free-list allocators perform **coalescing**: when freeing block `B`, check boundary tags (header + footer size bits) of the physically adjacent blocks `A` and `C`; if either is free, merge them into one larger block. Production allocators (jemalloc, tcmalloc, mimalloc) also keep **thread-local caches** so small allocations rarely acquire a global mutex.

### The four classic manual-memory bugs

1. **Memory leak:** forgetting to `free()` unreachable memory until the process exhausts RAM.
2. **Dangling pointer / use-after-free (UAF):** freeing memory while another pointer still references it; later reads/writes corrupt whatever new object reused that address.
3. **Double-free:** calling `free(p)` twice corrupts free-list pointers (or triggers allocator aborts).
4. **Buffer overflow:** writing past the block boundary corrupts adjacent object data or heap chunk headers.

### RAII, arenas and ownership

Modern systems languages eliminate most manual `free()` bugs without tracing GC using two patterns:

- **RAII (Resource Acquisition Is Initialization)** in C++/Rust: tie a heap resource's lifetime to a stack-allocated owner object whose destructor (`drop`) frees the memory automatically on every exit path—including early returns and exceptions. Rust's borrow checker enforces at compile time that no dangling reference outlives the owner ([[PL-02.05]]).
- **Arena / bump allocation:** allocate thousands of short-lived objects (e.g. all AST nodes for one file in a compiler, or all allocations for one HTTP request) by simply bumping a pointer forward. When the phase finishes, free the entire arena in **one $O(1)$ reset**!

> [!pause] Pause and check
> A program requests 1,000 objects of 65 bytes each from a buddy allocator whose minimum block size is 32 bytes. How much memory is allocated, and which kind of fragmentation is that?

<details class="answer">
<summary>Answer</summary>

Each 65-byte request rounds up to the next power of two, 128 bytes—so $1000 \times 128 = 128{,}000$ bytes are allocated, wasting 63 bytes per object (49%). That is **internal fragmentation** (waste inside the allocated blocks).
</details>
