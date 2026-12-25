---
id: AI-02.02
title: "Informed search and A*"
level: L3
hard: false
prereqs: ["AI-02.01"]
cues: ["A* search", "heuristic function", "admissible heuristic", "consistent heuristic", "monotone heuristic", "greedy best-first search", "Manhattan distance", "relaxed problem heuristic", "IDA*"]
---

> [!story] Giving the explorer a compass
> Uniform Cost Search expands outward in concentric circles of cost $g(n)$—equally eager to explore *away* from the airport as *toward* it. Adding a **heuristic** $h(n)$ estimating the remaining cost to the goal bends those circles into a sleek teardrop aimed directly at the destination.

### Best-first search: greedy vs $\text{A}^*$

A **heuristic function** $h(n) \ge 0$ estimates the cheapest path cost from state $n$ to a goal state ($h(\text{goal}) = 0$).

- **Greedy Best-First Search** prioritises by $f(n) = h(n)$ alone: fast, rushes toward the goal, but **neither complete** (without cycle detection) **nor optimal**—it happily walks into a dead-end canyon behind a wall.
- **$\text{A}^*$ Search** combines cost-so-far with estimated cost-to-go:

$$f(n) = g(n) + h(n)$$

So $f(n)$ is the estimated *total* cost of the cheapest solution passing through node $n$.

```pseudo
function A_star(start, goal, h):
    open = min_heap ordered by f = g + h, push (h(start), 0, start)
    g_best = { start: 0 }
    parent = {}
    while open not empty:
        (_, g, u) = pop_min(open)
        if g > g_best[u]: continue    // skip stale heap entry
        if u == goal: return reconstruct_path(parent, u)
        for each (v, step_cost) in neighbors(u):
            new_g = g + step_cost
            if new_g < g_best.get(v, +inf):
                g_best[v] = new_g
                parent[v] = u
                push(open, (new_g + h(v), new_g, v))
    return FAILURE
```

### Admissibility and consistency (optimality guarantees)

Let $h^*(n)$ denote the *true* optimal cost from $n$ to a goal.

1. **Admissible (never overestimates):** $0 \le h(n) \le h^*(n)$ for every node $n$.
   - *Theorem:* **$\text{A}^*$ tree search** is optimal if $h$ is admissible. (Proof: if a suboptimal goal $G_2$ with $f(G_2) = g(G_2) > C^*$ were popped before an optimal goal, some frontier node $n$ on the optimal path satisfies $f(n) = g(n) + h(n) \le g(n) + h^*(n) = C^* < f(G_2)$, so $n$ would have been popped first—contradiction!)
2. **Consistent / monotone (triangle inequality):** For every edge $n \xrightarrow{a} n'$ with cost $c(n, a, n')$:
   $$h(n) \le c(n, a, n') + h(n')$$
   - Consistency **implies admissibility** (by induction backward from the goal where $h = 0$).
   - Consistency ensures **$f$-values never decrease along any path**:
     $$f(n') = g(n') + h(n') = g(n) + c(n, a, n') + h(n') \ge g(n) + h(n) = f(n)$$
   - *Theorem:* **$\text{A}^*$ graph search** is optimal if $h$ is consistent: the very *first* time any node $u$ is popped from the priority queue, its $g(u)$ is guaranteed optimal!

*(If $h$ is admissible but **not** consistent, graph search must allow re-opening a previously closed node if a cheaper path arrives later—the pseudocode above handles this cleanly because `g_best[v]` checks strictly smaller cost rather than a permanent `closed` set!)*

### Designing strong heuristics by relaxation

How do you invent admissible heuristics that don't cheat? **Relax the problem** by removing rules—the optimal cost of the easier problem is guaranteed $\le h^*(n)$!

- **2D grid pathfinding:** Allow diagonal moves $\to$ **Chebyshev/octile** distance. Drop diagonal moves (4-way grid) $\to$ **Manhattan distance** $|x_1 - x_2| + |y_1 - y_2|$. Drop the grid entirely $\to$ **Euclidean distance**.
- **8-puzzle / 15-puzzle:**
  - $h_1$: number of misplaced tiles.
  - $h_2$: sum of Manhattan distances of every tile to its goal slot.
  - Since $h_2(n) \ge h_1(n)$ everywhere and both are admissible, **$h_2$ dominates $h_1$**: $\text{A}^*$ with $h_2$ expands no more nodes (and usually far fewer!) than with $h_1$.
- **Pointwise maximum:** If $h_1$ and $h_2$ are both admissible, $h(n) = \max(h_1(n), h_2(n))$ is also admissible and dominates both!

When memory runs out (e.g. solving the 15-puzzle or Rubik's cube), **Iterative Deepening $\text{A}^*$ ($\text{IDA}^*$)** replaces the depth limit of IDDFS with an **$f$-cost threshold**, giving optimal solutions in linear $O(d)$ space!

> [!pause] Check your understanding
> On a 4-connected grid where moving up/down/left/right costs 1, is `h(n) = 1.5 * Manhattan(n)` admissible? What happens if you use it in $\text{A}^*$?
>
> <details class="answer">
> <summary>Show answer</summary>
> **No**, because on an empty grid the true cost equals Manhattan distance, so multiplying by 1.5 overestimates! Using it turns $\text{A}^*$ into **weighted $\text{A}^*$**: it runs much faster by greedily zooming toward the goal, and is guaranteed to return a solution within at most **1.5× optimal cost** (bounded suboptimal).
> </details>
