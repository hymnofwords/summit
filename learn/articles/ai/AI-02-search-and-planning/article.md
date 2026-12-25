## The 60-second version

Many classic AI problems—route finding, Rubik's cube, chess, robot task scheduling—are solved by **searching** a graph of states without any training data. **Uninformed search** (BFS, DFS, Iterative Deepening DFS, Uniform Cost Search) explores systematically using zero domain hints, balancing completeness, optimality, time, and memory ([[AI-02.01]]).

**Informed search** adds a heuristic estimate $h(n)$ of remaining cost to the goal. **$\text{A}^*$** expands nodes by $f(n) = g(n) + h(n)$ and guarantees optimal paths whenever $h$ is **admissible** (never overestimates) for tree search, or **consistent** (satisfies the triangle inequality) for graph search ([[AI-02.02]]).

Against an opponent, **minimax** evaluates alternating max/min moves, and **alpha-beta pruning** cuts off Provably irrelevant subtrees without changing the result—effectively doubling reachable search depth with good move ordering ([[AI-02.03]]). Finally, **classical planning (STRIPS)** factors states into logical facts and actions with preconditions/effects, letting solvers derive domain-independent heuristics automatically ([[AI-02.04]]).

## Use this when

**Pathfinding on maps, grids, or state graphs** where you have a cheap lower-bound heuristic (Euclidean or Manhattan distance) ([[AI-02.02]]).

**Memory is tight on huge trees**—use IDDFS instead of BFS to get BFS optimality with $O(bd)$ space instead of $O(b^d)$ ([[AI-02.01]]).

**Building an engine for a deterministic, turn-based, zero-sum game** (chess, checkers, Othello, Connect Four) ([[AI-02.03]]).

**Sequencing symbolic actions** (logistics, robotic manipulation, deployment pipelines) with preconditions and effects ([[AI-02.04]]).

**Not this topic:** learning from data belongs to [[AI-01]] / [[AI-04]]–[[AI-09]]. Stochastic environments and learned value functions belong to MDPs ([[AI-03]]) and reinforcement learning ([[AI-10]]).

### The short route with an expensive toll

A direct road to school costs nine coins. A route through the park costs two coins to reach the park and three more to reach school. Which route would a search that counts edges prefer?

Breadth-first search finds the one-edge route first. A search ordered by total cost explores the park at cost two and discovers a route costing five. With nonnegative costs, uniform-cost search can stop when the goal comes out of the priority queue. Stopping when the goal first appears would miss the cheaper route.

## When you're stuck on a problem like this

1. **Formulate the problem tuple cleanly:** initial state, actions/transitions, step costs, goal test ([[AI-02.01]]).
2. **Check heuristic admissibility!** Solve a *relaxed* version of the problem (drop constraints: allow walls to be crossed, tiles to teleport) to guarantee $h(n) \le h^*(n)$ ([[AI-02.02]]).
3. **Never check the goal when *generating* a node in UCS or $\text{A}^*$.** Always run the goal test when *popping* from the priority queue, or you can return a suboptimal path! ([[AI-02.02]]).
4. **Order best moves first in alpha-beta.** Checking strong captures/killers first boosts pruning from $O(b^m)$ down toward $O(b^{m/2})$ ([[AI-02.03]]).

### Three classic pitfalls

**Using an inadmissible heuristic and expecting optimal $\text{A}^*$.** If $h(n)$ overestimates even slightly, $\text{A}^*$ behaves like weighted/greedy search—faster, but possibly suboptimal.

**Running BFS on weighted edges.** BFS minimises *number of edges*, not total cost; use **Uniform Cost Search (Dijkstra)** when step costs vary.

**Forgetting state-space cycles in DFS/IDDFS.** Without tracking visited states on the current path (or graph closed set), search can loop indefinitely between reversible actions.

## Cheat card

| algorithm | complete? | optimal? | time | space |
|---|---|---|---|---|
| BFS | yes (finite $b$) | unit costs | $O(b^d)$ | $O(b^d)$ |
| DFS | no (infinite depth) | no | $O(b^m)$ | $O(bm)$ |
| IDDFS | yes (finite $b$) | unit costs | $O(b^d)$ | $O(bd)$ |
| UCS (Dijkstra) | yes (costs $\ge \epsilon > 0$) | yes | $O(b^{1+\lfloor C^*/\epsilon \rfloor})$ | $O(b^{1+\lfloor C^*/\epsilon \rfloor})$ |
| $\text{A}^*$ | yes | yes (admissible/consistent $h$) | exponential worst-case | stores all frontier/closed |
| Minimax | yes (finite tree) | yes | $O(b^m)$ | $O(bm)$ |
| Alpha-Beta | yes (finite tree) | yes (same as minimax) | $O(b^{m/2})$ best order | $O(bm)$ |

**Key rules.**
- Admissible: $0 \le h(n) \le h^*(n)$.
- Consistent: $h(n) \le c(n, a, n') + h(n')$ (implies admissible + $f$ non-decreasing).
- Dominating heuristic: $h_2(n) \ge h_1(n)$ everywhere (both admissible) $\implies h_2$ expands $\le$ nodes than $h_1$.
- Alpha-beta cutoff: prune whenever $\beta \le \alpha$.

**Check you have it.** You should be able to justify why IDDFS wastes only a tiny constant factor over BFS, prove $\text{A}^*$ optimality under consistency, trace an alpha-beta pruning tree by hand, and compute a delete-relaxation heuristic in STRIPS.
