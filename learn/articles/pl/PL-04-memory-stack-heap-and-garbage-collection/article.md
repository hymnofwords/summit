## The 60-second version

Programs manage object lifetimes in two main regions: a fast LIFO **stack** for data tied to a function call, and a flexible **heap** for data whose size or lifetime outlives the call that created it.

- **Stack frames** (activation records) hold return addresses, saved registers, and local variables; allocation is one pointer bump and deallocation is automatic on return ([[PL-04.01]]).
- **Manual heap management** tracks free chunks via free lists, segregated size classes, or buddy allocators—risking fragmentation, leaks, dangling pointers, and double-frees unless disciplined by **RAII/ownership** ([[PL-04.02]]).
- **Reference counting** reclaims objects deterministically the moment their count hits zero, but pays atomic update overhead and leaks **reference cycles** without weak references or a cycle collector ([[PL-04.03]]).
- **Tracing GC** walks from **roots** (stack, globals, registers) to find live objects: **mark-sweep** frees in place (risking fragmentation), while **Cheney's copying collector** compacts live objects in $O(\text{live})$ time with bump-pointer allocation ([[PL-04.04]]).
- **Generational and concurrent GCs** exploit the **weak generational hypothesis** ("most objects die young") using write barriers and card tables, keeping pause times to sub-millisecond ranges ([[PL-04.05]]).

## Use this when

**A recursive function crashes with `StackOverflowError`.** Deep recursion ran out of fixed thread stack space (typically 1–8 MB); convert to an explicit heap stack or tail loop ([[PL-04.01]]).

**Memory usage climbs steadily in a long-running service.** Look for retained references in unbounded caches, unclosed listeners (GC leaks), or reference cycles (refcounting) ([[PL-04.03]], [[PL-04.04]]).

**Latency spikes show periodic "stop-the-world" freezes.** Tune young-generation sizing, reduce allocation churn in hot loops, or move to a concurrent/low-pause collector ([[PL-04.05]]).

**You are choosing between manual/RAII, refcounting, and tracing GC.** Match the workload: deterministic latency & small footprint → RAII/ownership; predictable simple runtime → refcounting + weak refs; high-throughput allocation of cyclic graphs → generational tracing GC.

**Not this topic:** OS virtual memory, page tables and `mmap` are in [[OS-01]]; escape analysis and register allocation in compilers are in [[CMP-05.04]] and [[CMP-06.02]].

### Can the collector reclaim this cycle?

Two objects point to each other. A variable on the stack also points to the first object. Now that variable goes out of scope. Can the program still reach either object?

Assume there are no other paths in. A tracing collector starts from live roots and follows references. It never reaches this pair, so it can reclaim both. Simple reference counting sees one incoming reference on each and keeps them. Drawing arrows from the roots explains why counting arrows alone can give a different answer.

## When you're stuck on a problem like this

1. **Check whether the object escapes the function.** If not, escape analysis (or stack allocation) removes heap pressure entirely ([[PL-04.01]]).
2. **Distinguish internal vs external fragmentation.** Wasted padding *inside* allocated blocks is internal; unusable gaps *between* blocks is external ([[PL-04.02]]).
3. **In refcounting, hunt for back-pointers.** Parent ↔ child, observer ↔ subject, and closure ↔ owner cycles leak unless one edge is `weak` ([[PL-04.03]]).
4. **Remember: GC proves *reachability*, not *liveness*.** An entry left in a global map is reachable forever even if never read again ([[PL-04.04]]).
5. **Measure allocation rate (MB/s), not just heap size.** Throughput GC cost depends primarily on live bytes copied; young-gen frequency depends on allocation rate ([[PL-04.05]]).

### Three small cases

**A Python program builds a doubly linked list and drops its head pointer.** Refcounts stay at 1 because neighbours point to each other; Python's cyclic GC eventually sweeps them, though `__del__` ordering historically complicated cleanup ([[PL-04.03]]).

**A Java service spends 20% CPU in GC with a tiny live set.** The young generation is too small, causing premature promotion into the old generation where collections are far more expensive ([[PL-04.05]]).

**A C program calls `free(p)` twice on the same pointer.** Corrupts the allocator's free-list metadata, causing arbitrary crashes or security vulnerabilities ([[PL-04.02]]).

## Cheat card

| Strategy | Reclaim timing | Handles cycles? | Fragmentation | Allocation cost | Typical runtime |
|---|---|---|---|---|---|
| Stack | On return (LIFO) | N/A | None | $O(1)$ bump | All languages |
| Manual / RAII | Explicit / scope exit | Via weak/arena | Yes | Free-list / slab | C, C++, Rust |
| Reference counting | Immediate at rc=0 | No (needs backup) | Yes | Free-list + atomic inc/dec | Python, Swift, Obj-C |
| Mark-sweep | At GC cycle | Yes | Yes | Free-list | Conservative GC, old Lisps |
| Copying (Cheney) | At GC cycle | Yes | None (compacts!) | $O(1)$ bump | Young gens (JVM, V8, OCaml) |
| Generational + concurrent | Frequent minor, rare major | Yes | Minimal | $O(1)$ bump in nursery | JVM (G1/ZGC), .NET, Go |

**The one sentence.** Stack frees automatically in LIFO order; the heap trades off manual ownership proofs, immediate refcounting overhead, or tracing GC throughput against pause times.
