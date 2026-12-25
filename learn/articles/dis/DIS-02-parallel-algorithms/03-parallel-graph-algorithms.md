---
id: DIS-02.03
title: "Parallel graph algorithms: BFS and connected components"
level: L3
hard: true
prereqs: ["DIS-02.01", "GR-01"]
cues: ["parallel BFS", "level-synchronous BFS", "direction-optimizing BFS", "connected components", "Shiloach-Vishkin", "pointer jumping", "compare-and-swap"]
---

Graph algorithms are notoriously tricky to parallelize: memory accesses are **irregular and pointer-chasing**, vertex degrees are heavily skewed (power-law social/web graphs), and naive parallel updates race on shared `visited[]` flags.

### Level-synchronous parallel BFS

Standard BFS explores vertices strictly layer by layer (distance `0`, `1`, `2`, …). All vertices inside the current **frontier $F$** can expand their outgoing edges simultaneously:

```pseudo
frontier = [source]
parent[source] = source
while frontier is not empty:
    next_frontier = []
    parallel for u in frontier:
        for v in adj[u]:
            if CAS(parent[v], UNVISITED, u):  // atomic claim!
                append v to thread-local buffer
    next_frontier = parallel_compact(all thread-local buffers)
    frontier = next_frontier
```

Using **atomic `CAS` (Compare-And-Swap)** ensures every vertex $v$ joins `next_frontier` **exactly once** (avoiding exponential duplicate growth!). Total work is $O(V + E)$ plus atomic contention, and span scales with graph diameter $D$ times $O(\log n)$ compaction per level — ideal for low-diameter real-world graphs ($D \approx 6\text{–}20$).

> [!why] Direction-optimizing BFS (Beamer et al.)
> On scale-free graphs, once a frontier touches millions of hubs, **top-down** scanning checks *every* outgoing edge only to discover 95% of neighbors are *already visited*! Switching dynamically to **bottom-up** mode iterates over each **unvisited** vertex $v$ and checks its neighbors — stopping **on the very first neighbor found inside `frontier`!** That cuts edge checks by $10\times$–$50\times$ at the widest levels.

### Pointer jumping and Shiloach–Vishkin connected components

How do you find **connected components** in $O(\log n)$ parallel rounds on an undirected graph?
Think of every vertex holding a `parent[v]` pointer initialized to itself (`parent[v] = v`). Two steps alternate in parallel until no pointer changes:

1. **Hooking:** For every edge $(u, v)$ in parallel, if `parent[u] != parent[v]`, hook the *larger* root under the *smaller* root (`parent[max_root] = min_root`).
2. **Shortcut (Pointer jumping):** In parallel for every vertex $v$, set `parent[v] = parent[parent[v]]`. Every round **halves the depth** of every rooted tree!

With full hooking rules (**Shiloach–Vishkin / SV**), trees contract to flat stars in **$O(\log V)$ rounds**, giving total work $O((V + E) \log V)$ and span $O(\log^2 V)$. Even simpler asynchronous union-find variants with lock-free atomic CAS routinely process billion-edge graphs in under a second on a single multi-socket server!

<details class="answer">
<summary>Check: If you replace `CAS(parent[v], UNVISITED, u)` in parallel BFS with a non-atomic `if parent[v] == UNVISITED: parent[v] = u`, what goes wrong?</summary>

Two threads examining edges `(u1, v)` and `(u2, v)` simultaneously both read `UNVISITED`, both overwrite `parent[v]`, and **both append `v` to `next_frontier`**. Duplicate vertices multiply catastrophically across levels, destroying work efficiency (and potentially causing race-corrupted outputs).
</details>
