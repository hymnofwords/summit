---
id: CMP-06.02
title: "Register allocation"
level: L4
hard: true
prereqs: ["CMP-05.02"]
cues: ["register allocation", "interference graph", "graph coloring", "Chaitin-Briggs", "spilling", "coalescing", "live interval", "linear scan", "register pressure", "rematerialization"]
---

> [!story] Seating guests at a tiny dinner table
> Your IR casually invents 200 temporary variables (`%t1` .. `%t200`), pretending the CPU has infinite fast registers. Your real x86-64 chip gives you only **16** general-purpose registers (and ARM64 gives **31**). **Register allocation** is assigning every temporary a seat at the table so no two guests who need to talk at the same time share a chair—and kicking the least-missed guests out to the hallway (stack **spilling**) when the table overflows.

Register allocation is arguably the single highest-impact backend pass: a register hit takes ~0 cycles, while a spilled stack access hits L1 cache (~4 cycles plus extra load/store instructions).

### The interference graph and $k$-coloring

First, run **live-variable analysis** ([[CMP-05.02]]) to know which virtual registers are live at every instruction. Two virtual registers `u` and `v` **interfere** (connect them with an undirected edge `(u, v)`) if one is **live** at the exact point where the other is **defined** (they cannot hold the same physical register!).

Assigning `k` physical registers so no interfering pair shares a register is **literally graph $k$-coloring**—which is **NP-complete** for $k \ge 3$!

### Chaitin–Briggs graph coloring heuristic

Greg Chaitin (1981) and Preston Briggs (1994) turned $k$-coloring into a practical algorithm:

1. **Build:** construct the interference graph from liveness info.
2. **Simplify:** while the graph has any node `v` with **degree `< k`**:
   - Push `v` onto a stack and remove `v` (and its edges) from the graph.
   - *(Insight: no matter what colors its `< k` neighbours later receive, at least one of the `k` colors will always be free for `v`!)*
3. **Potential spill (Briggs's optimistic twist):** if every remaining node has degree `>= k`, pick the node with lowest `spillCost / degree` (weighting loop depth by $10^{\text{depth}}$!), push it onto the stack *without giving up yet*, and keep simplifying.
4. **Select (pop and color):** pop nodes off the stack one by one and assign any color unused by already-colored neighbours. (Thanks to Briggs, a "potential spill" often *still gets colored* if two of its neighbours happened to share the same color!)
5. **Actual spill & repeat:** if a node truly has zero free colors, insert stack `load`/`store` code around its uses/defs (or **rematerialize** cheap constants like `mov r, 42` instead of loading from memory!) and restart from step 1.

*(Optional bonus pass: **Coalescing** merges two non-interfering nodes connected by a `move r1 = r2` instruction to delete redundant copies—being careful not to raise node degrees past `k`!)*

### Linear scan register allocation (for JITs)

Graph coloring produces superb code, yet building and iterating an interference graph can be slow for a JIT compiling interactively. **Linear scan** (Poletto & Sarkar, 1999) trades ~5–10% runtime code quality for **$O(n \log n)$ blazing compile speed**:

1. Flatten each variable's liveness to a single contiguous interval `[start, end]`, sorted by `start`.
2. Sweep left-to-right maintaining a list `active` of currently occupied intervals sorted by `end`:
   - **Expire old intervals:** free registers of any interval whose `end <= cur.start`.
   - If a free register exists → assign it and insert `cur` into `active`.
   - Otherwise → **spill** whichever of `cur` or the interval in `active` with the **furthest-away `end` point** (evicting the variable that ties up a register longest!).

> [!pause] Pause and check
> Suppose `x` is defined at line 1, read at line 2, and *never read again*. `y` is defined at line 3 and read at line 4. Do `x` and `y` share an edge in the interference graph? What if `x` is also read at line 5?

<details class="answer">
<summary>Answer</summary>

If `x` dies at line 2, it is *not* live when `y` is defined at line 3—no edge! They safely reuse the exact same physical register. If `x` is read at line 5, then `x` *is* live at `y`'s definition (line 3), so `(x, y)` gets an interference edge and they must occupy different registers.
</details>
