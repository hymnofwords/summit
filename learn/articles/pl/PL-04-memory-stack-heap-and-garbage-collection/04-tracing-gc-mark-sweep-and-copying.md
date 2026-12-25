---
id: PL-04.04
title: "Tracing GC: mark-sweep and Cheney copying"
level: L3
hard: true
prereqs: ["PL-04.02"]
cues: ["tracing garbage collection", "mark and sweep", "mark-compact", "copying GC", "Cheney algorithm", "semispace", "tri-color marking", "root set", "reachability vs liveness"]
---

> [!story] Saving books from a burning library
> Instead of counting how many library cards mention each book, wait until the shelves get crowded. Then start from the index cards sitting right on the librarian's desk (the **roots**), follow every cross-reference inside those books, and place a bookmark in every volume you can reach. When you finish, either throw away every unmarked book (mark-sweep), or carry every marked book into an empty room across the hall and bulldoze the old one (copying).

**Tracing garbage collectors** discover live objects by graph traversal from the **root set**:
- CPU registers currently holding pointers
- Local pointer variables in every active call-stack frame (found via **stack maps** emitted by the compiler)
- Global / static variables
- Handles held by foreign/native code (e.g. JNI)

Notice a crucial semantic gap: a GC computes **reachability** (is there a pointer path from roots?), which is a conservative over-approximation of true **liveness** (will the program ever read this object again?). Storing unused objects in a global map keeps them reachable forever—a *logical memory leak*.

### Mark-sweep and mark-compact

John McCarthy invented **mark-sweep** in 1960 (for Lisp):
1. **Mark phase:** DFS/BFS from every root, setting a mark bit on each reachable object (skipping already-marked objects handles cycles naturally!).
2. **Sweep phase:** scan the *entire* heap linearly. Unmarked objects are returned to the free list; marked objects have their mark bit cleared for the next cycle.

Time complexity is $O(\text{live} + \text{heap size})$. Its downside is **fragmentation** (dead gaps remain scattered between live objects) and slower free-list allocation. **Mark-compact** fixes fragmentation by adding a pass that slides all surviving objects to the front of the heap and updates all pointers to their new addresses—trading extra passes for compact memory and fast bump-pointer allocation.

### Cheney's semispace copying collector

C. J. Cheney (1970) devised an extraordinarily clean **copying collector** that needs **no explicit recursion stack**:

Split memory into two equal halves: **From-space** (active allocations via a simple bump pointer) and **To-space** (empty). When From-space fills up:

1. Copy every root-referenced object to the start of To-space, leaving a **forwarding pointer** in the old From-space copy.
2. Maintain two pointers in To-space: `scan` (initially start of To-space) and `free` (next empty byte).
3. While `scan < free`:
   - Inspect every pointer field `p` inside the object at `scan`.
   - If `p` points to an object in From-space that has *already* been forwarded, update `p` to its forwarding address.
   - Otherwise, copy the target object to `free`, leave a forwarding pointer behind, advance `free`, and update `p` to the new copy.
   - Advance `scan` to the next object.
4. Swap the roles of From-space and To-space!

> [!why] Why Cheney's algorithm feels like magic
> The un-scanned suffix `[scan, free)` inside To-space acts as the **BFS queue**—using *zero* extra memory! Better still, collection time is strictly **$O(\text{live})$**: if 98% of objects in a nursery are dead garbage, Cheney never even touches them! Allocation is literally `p = free; free += size` (just like the stack!). Its only drawback is reserving 2× the memory for the empty semispace—which is why real VMs use copying collection mainly for the *small young generation* ([[PL-04.05]]).

### The tri-color marking abstraction

Edsger Dijkstra introduced the **tri-color invariant** to reason cleanly about tracing (especially incremental/concurrent tracing):

- **White:** not yet visited (candidates for collection at the end of marking).
- **Grey:** visited, *but its child pointers have not yet been scanned* (the worklist/front).
- **Black:** visited *and* all its child pointers scanned.

**Tri-color invariant:** *no black object may point directly to a white object* (without an intervening grey object). If the running program ("mutator") violates this while a concurrent GC runs—say, attaching a new white object to an already-black parent and overwriting the only grey reference to it—the collector would mistakenly free a live object! Concurrent GCs enforce the invariant with **write barriers** ([[PL-04.05]]).

> [!pause] Pause and check
> Suppose a 100 MB From-space has 99 MB of dead garbage and 1 MB of live objects. Compare the work done by mark-sweep versus Cheney's copying collector.

<details class="answer">
<summary>Answer</summary>

Mark-sweep must traverse the 1 MB of live objects *and* linearly sweep all 100 MB of heap slots to reclaim dead blocks. Cheney's copying collector copies and scans only the 1 MB of live objects and flips the spaces—never touching the 99 MB of dead garbage at all!
</details>
