---
id: AI-02.01
title: "Uninformed search: BFS, DFS and IDDFS"
level: L3
hard: false
prereqs: ["GR-02"]
cues: ["uninformed search", "blind search", "state space search", "BFS", "DFS", "IDDFS", "iterative deepening", "uniform cost search", "branching factor", "frontier and explored set"]
---

> [!story] Exploring a maze without a compass
> Suppose you are dropped into an unfamiliar city with only a street map showing intersections and roads—no GPS arrow showing whether the airport lies north or south. Every intersection you reach looks equally promising. **Uninformed (blind) search** algorithms differ solely in which intersection from the waiting list (the **frontier**) they expand next.

A **search problem** is defined by five components: initial state $s_0$, available actions $\text{ACTIONS}(s)$, transition model $\text{RESULT}(s, a)$, goal test $\text{IS-GOAL}(s)$, and positive step cost $c(s, a, s')$. Every search maintains a **frontier** of generated-but-unexpanded nodes and, in **graph search**, an **explored (closed) set** to prevent revisiting states.

Let $b$ be the maximum branching factor, $d$ the depth of the shallowest goal, and $m$ the maximum depth of the state space.

![Search tree comparing uninformed BFS frontier expansion with A* pruned expansion](img/overview.svg)

### Breadth-first search (BFS)

BFS keeps the frontier as a **FIFO queue**, expanding all nodes at depth $0$, then depth $1$, then depth $2$, and so on. (See [[GR-02]] for implementation details.)
- **Complete?** Yes (if $b$ is finite).
- **Optimal?** Yes *only if* all step costs are equal.
- **Time & Space:** **$O(b^d)$**.

Because BFS stores the entire bottom level in RAM, **memory kills BFS long before time does**! With $b = 10$ and 1 KB per node, depth $d = 8$ requires 100 GB of RAM.

### Depth-first search (DFS)

DFS keeps the frontier as a **LIFO stack** (or recursion), plunging straight down one branch until hitting a dead end or goal.
- **Complete?** No in infinite state spaces (or graphs with cycles unless tracked).
- **Optimal?** No—it may return a wildly long winding path when a depth-2 solution sits next door.
- **Time:** $O(b^m)$ worst case.
- **Space:** **$O(bm)$**—linear in depth! At depth 8 with $b = 10$, DFS uses only ~80 KB instead of 100 GB.

### Iterative deepening DFS (IDDFS): the best of both worlds

**IDDFS** runs depth-limited DFS with limit $\ell = 0, 1, 2, \dots$ until a goal is found:

```pseudo
function IDDFS(problem):
    for limit = 0, 1, 2, ...:
        result = depth_limited_DFS(problem.start, limit)
        if result != CUTOFF:
            return result
```

Wait—doesn't re-expanding shallow levels waste massive work? **No!** In an exponential tree with branching factor $b$, the vast majority of nodes live on the **bottom level**:

$$N(\text{IDDFS}) = (d+1) \cdot 1 + d \cdot b + (d-1) \cdot b^2 + \dots + 1 \cdot b^d$$

For $b = 10$ and $d = 5$:
- Single BFS generates $1 + 10 + 100 + 1{,}000 + 10{,}000 + 100{,}000 = 111{,}111$ nodes.
- IDDFS generates $123{,}456$ nodes—only **~11% overhead**!

As $b$ grows, the overhead ratio converges to $\frac{b}{b-1}$ (for $b = 10$, just 1.11×; for $b = 2$, only 2×). Thus IDDFS achieves:
- **Complete & optimal** (unit costs, just like BFS),
- **Time:** $O(b^d)$,
- **Space:** **$O(bd)$** (just like DFS)!

### Uniform cost search (UCS / Dijkstra)

When actions have unequal positive costs $c(s, a, s') \ge \epsilon > 0$, BFS can pick a 2-hop path of cost 100 over a 3-hop path of cost 3. **Uniform Cost Search** replaces the FIFO queue with a **min-priority queue** ordered by path cost $g(n)$ from the start state.

> [!watch] Always test the goal when POPPING, never when pushing
> Suppose `start -> goal` costs 100, and `start -> mid -> goal` costs `1 + 1 = 2`. When `start` expands, `goal` is generated first with cost 100. If you returned immediately upon seeing it, you would miss the optimal cost-2 path! Testing the goal only when a node is **popped** guarantees no cheaper path remains in the frontier.

*(For unweighted/uniform-cost graphs where you know the goal state explicitly, **bidirectional search** expands simultaneously from `start` and `goal`, slashing time and space from $O(b^d)$ down to $O(b^{d/2})$!)*

> [!pause] Check your understanding
> In a search tree with branching factor $b = 3$ and shallowest goal at depth $d = 4$, how much RAM advantage does IDDFS give over BFS, roughly?
>
> <details class="answer">
> <summary>Show answer</summary>
> BFS holds roughly $b^d = 3^4 = 81$ nodes (and larger at deeper depths: at $d = 20$, $3^{20} \approx 3.5 \times 10^9$ nodes!). IDDFS holds only $b \cdot d = 3 \times 4 = 12$ nodes (at $d = 20$, just $60$ nodes!). Memory grows linearly with depth instead of exponentially.
> </details>
