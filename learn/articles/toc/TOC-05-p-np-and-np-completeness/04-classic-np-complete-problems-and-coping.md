---
id: TOC-05.04
title: "Classic NP-complete problems and coping"
level: L5
hard: false
prereqs: ["TOC-05.03"]
cues: ["Karp 21 NP-complete problems", "VERTEX COVER", "INDEPENDENT SET", "CLIQUE", "SUBSET SUM", "HAMILTONIAN CYCLE", "3-COLORING", "approximation algorithms", "FPT fixed-parameter tractable", "pseudo-polynomial"]
---

> [!story] Karp's 1972 domino cascade
> One year after Cook's theorem, Richard Karp published a landmark paper reducing SAT to **21 classic combinatorial problems** in graphs, sets, logic, and arithmetic. Suddenly, thousands of problems that researchers had failed to crack for decades collapsed into a single equivalence class.

### The core NP-complete reduction web

#### 1. `CLIQUE` $\iff$ `INDEPENDENT SET` $\iff$ `VERTEX COVER`

All three graph problems are simple one-line reductions from one another (and we already proved `3-SAT` $\le_P$ `CLIQUE` in [[TOC-05.02]]!):

- **`CLIQUE` $\le_P$ `INDEPENDENT SET`:** Given $(G, k)$, output the **complement graph** $(\overline{G}, k)$ (flip edges and non-edges). A subset $S \subseteq V$ has all edges in $G$ iff it has *no* edges in $\overline{G}$.
- **`INDEPENDENT SET` $\le_P$ `VERTEX COVER`:** Given $(G, k)$, output $(G, |V| - k)$. A subset $S$ is an independent set (no edge has both endpoints in $S$) iff its complement $V \setminus S$ is a vertex cover (every edge has at least one endpoint in $V \setminus S$).

#### 2. `3-SAT` $\le_P$ `3-COLORING`

Given a 3-CNF formula, build a base triangle of three nodes labelled **`TRUE`**, **`FALSE`**, and **`BASE`** (any valid 3-coloring assigns them three distinct colors, defining what "true" and "false" mean). For each variable $x$, connect $x$ and $\neg x$ to each other and both to `BASE`—forcing them to receive opposite colors (`TRUE` and `FALSE`). For each clause $(a \lor b \lor c)$, attach a 5-vertex **OR-gadget** (built from triangles) that is 3-colorable *if and only if* at least one of its three input literals is colored `TRUE`.

#### 3. `3-SAT` $\le_P$ `SUBSET SUM` (base-10 digit gadget!)

Given variables $x_1, \dots, x_n$ and clauses $C_1, \dots, C_m$, represent integers in base 10 with $n + m$ columns (first $n$ columns for variables, last $m$ columns for clauses):
- For each variable $x_i$, create two numbers $y_i$ and $z_i$: both have `1` in column $x_i$; $y_i$ has `1` in every clause column where $x_i$ appears positively, and $z_i$ has `1` in every clause column where $\neg x_i$ appears.
- For each clause $C_j$, create two **slack numbers** $g_j$ (digit `1` in column $C_j$) and $h_j$ (digit `2` in column $C_j$—actually `1` and `1` works too! With 3 literals per clause, between 1 and 3 literals are true, so adding 0, 1, or 2 slack lifts the sum to exactly **3**!).
- Set target $t$ to have digit `1` in every variable column and digit `3` in every clause column.

No column can ever sum to $\ge 10$ (at most 5 ones in any column), so **no carries occur**! Digit `1` in column $x_i$ forces choosing *exactly one* of $y_i$ or $z_i$ (a truth assignment). Digit `3` in column $C_j$ can be reached using slack digits `{0, 1, 2}` iff **at least 1** literal in $C_j$ is true!

#### 4. `HAMILTONIAN CYCLE` and `TSP`

Reducing `3-SAT` $\le_P$ `HAMPATH` creates one "diamond" gadget per variable (traversing left-to-right means `true`; right-to-left means `false`) and attaches one clause node bridged across the matching literal segments. Adding edge weights (0/1 or 1/2) immediately yields `HAMCYCLE` $\le_P$ **Traveling Salesperson Problem (`TSP`)**!

### Weak vs strong NP-completeness

Because `SUBSET SUM` uses **exponentially large integers** encoded in binary, it admits an $O(n \cdot T)$ dynamic programming algorithm ([[DP-01]]). That runtime is polynomial in the numeric value $T$—not in the bit-length $\log T$! Such algorithms are called **pseudo-polynomial**, and problems that become polynomial when numbers are written in unary are **weakly NP-complete**. By contrast, problems like `3-SAT`, `CLIQUE`, and `3-PARTITION` remain NP-complete even with small unary numbers (**strongly NP-complete**).

### Coping with NP-completeness in practice

Meeting an NP-complete problem doesn't end engineering—it guides which tool to reach for:

| strategy | idea | classic example |
|---|---|---|
| **Exact solvers (SAT/ILP)** | CDCL, branch-and-bound, cutting planes | solving million-variable industrial SAT instances |
| **Approximation algorithms** | poly-time guarantee within factor $\alpha$ of OPT | 2-approx Vertex Cover (maximal matching); 1.5-approx Christofides for metric TSP |
| **Fixed-parameter tractable (FPT)** | $O(f(k) \cdot n^c)$ when parameter $k$ is small | Vertex Cover of size $k$ in $O(1.2738^k + kn)$ |
| **Special structural cases** | restrict input graphs/formulas | 2-SAT, trees, bipartite Vertex Cover (König's theorem), planar graphs |
| **Local search & heuristics** | give up optimality guarantees | simulated annealing, Lin–Kernighan for TSP, genetic algorithms |

> [!pause] Check your understanding
> Why does the classic greedy 2-approximation for Vertex Cover (repeatedly pick any uncovered edge $(u, v)$ and add *both* $u$ and $v$ to the cover) guarantee a cover at most twice the optimal size?
>
> <details class="answer">
> <summary>Show answer</summary>
> The picked edges share no endpoints (they form a matching $M$). Any optimal vertex cover must include **at least one** endpoint of every edge in $M$, so $\text{OPT} \ge |M|$. Our greedy cover adds both endpoints, giving size $2|M| \le 2 \cdot \text{OPT}$!
> </details>
