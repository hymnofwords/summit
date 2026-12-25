---
id: PL-04.05
title: "Generational and concurrent GC"
level: L4
hard: true
prereqs: ["PL-04.04"]
cues: ["generational garbage collection", "weak generational hypothesis", "write barrier", "remembered set", "card table", "minor GC", "major GC", "concurrent GC", "incremental GC", "SATB", "colored pointers", "ZGC", "G1"]
---

> [!story] Recycling bins in the kitchen vs the city landfill
> Almost everything you throw away today was opened in the last hour—wrappers, coffee cups, junk mail. Books and furniture stay in your house for years. Emptying a tiny kitchen bin takes seconds; sweeping the entire house every time a napkin hits the floor wastes all day. Generational GC puts newly born objects in a small kitchen bin and rarely bothers scanning the furniture.

Modern runtimes (JVM HotSpot, .NET CLR, V8, OCaml, GHC) achieve both huge allocation throughput and sub-millisecond pauses by combining **generational collection** with **concurrent/incremental marking**.

### The weak generational hypothesis

Empirical measurements across decades and languages confirm a striking law: **most objects die young** (typically 90–98% of allocated objects become unreachable before surviving even a single short collection).

A generational collector splits the heap by object age:
- **Young generation (nursery / Eden + survivor spaces):** small (e.g. a few MB to tens of MB), fast bump-pointer allocation, collected frequently via **Cheney copying** (**minor GC**). Because almost everything is dead, minor GCs copy tiny live sets and finish in milliseconds.
- **Old / tenured generation:** objects that survive a threshold number of minor GCs (e.g. 5–15) are **promoted**. Collected rarely via mark-compact, mark-sweep, or region-based concurrent collection (**major / full GC**).

### Write barriers and card tables

Wait: to collect *only* the young generation safely without scanning the entire giant old generation, how do we find **old-to-young pointers** (say, a long-lived cache map pointing to a freshly allocated `User`)?

The compiler inserts a few instructions on every heap pointer store—a **write barrier**:

```pseudo
// Card table write barrier executed on obj.field = val
obj.field = val
cardTable[addressOf(obj) >> 9] = DIRTY    // 1 card covers 512 bytes
```

Instead of recording every individual pointer, the heap is divided into fixed 512-byte **cards**. A single byte store marks the card containing `obj` as `DIRTY` whenever *any* reference inside it is modified (a coarse **remembered set**). During minor GC, the collector scans only the dirty cards in the old generation as extra roots—typically a tiny fraction of the old heap!

### Concurrent and incremental GC

Classic stop-the-world (STW) tracing freezes all application threads while marking/copying runs. On a 64 GB heap, a full STW pause can last seconds. Modern collectors keep pauses tiny (often <1–10 ms) by letting the GC run **concurrently** alongside application threads:

| Approach | Key mechanism | Example collectors |
|---|---|---|
| **Incremental / Dijkstra barrier** | Mark newly stored pointer targets **grey** (insertion barrier) so black→white never forms | Go's tri-color concurrent mark-sweep (hybrid barrier) |
| **Snapshot-at-the-beginning (SATB)** | Write barrier records the *overwritten* old reference before it disappears, preserving the object graph as of mark start | JVM G1 (Garbage-First) |
| **Read barrier + colored pointers** | Store metadata bits inside unused upper pointer bits; load barriers self-heal moved pointers lazily on access | JVM ZGC, Shenandoah |

### Safepoints and the three-way GC trade-off

To inspect thread stacks reliably without tearing half-updated pointers, compilers emit **safepoint** polls (loop back-edges and function entries) where threads park briefly to publish their root registers.

Every GC design trades off the **GC trilemma**:
1. **Throughput:** fraction of CPU spent running your code rather than GC.
2. **Latency (pause time):** worst-case STW freeze experienced by a request.
3. **Memory footprint:** extra RAM headroom needed so the collector finishes before allocation fills the heap.

Increasing heap headroom generally improves throughput *and* lowers pause frequency simultaneously; demanding tiny footprint *and* ultra-low latency simultaneously is where even state-of-the-art collectors (ZGC, Go GC) work hardest.

> [!pause] Pause and check
> Suppose an object is allocated in the young generation, referenced *only* by an old-generation `HashMap`, and then a minor GC runs. Why does the minor GC not mistakenly collect it?

<details class="answer">
<summary>Answer</summary>

When the pointer was stored into the old-generation `HashMap`, the **write barrier** marked that old-generation card (or remembered-set entry) as dirty. Minor GC treats all pointers inside dirty old-generation cards as additional roots, discovers the young object, and preserves it.
</details>
