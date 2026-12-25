---
id: DIS-01.04
title: "The work–span DAG model and Brent's theorem"
level: L2
hard: true
prereqs: ["DIS-01.01", "CPX-01"]
cues: ["work-span model", "DAG", "critical path", "span", "Brent's theorem", "greedy scheduler", "parallelism", "parallel slackness"]
---

Amdahl's law lumps a whole program into two crude buckets ("serial" vs "parallel"). To analyze real recursive and irregular algorithms — mergesort, graph search, matrix multiply — computer scientists use the **work–span DAG model** (Cilk / CLRS).

### Representing computation as a DAG

Model an execution as a **Directed Acyclic Graph (DAG)** where:
- Each **vertex** is a unit-time instruction/task.
- Each **directed edge** $(u \to v)$ means $v$ cannot start until $u$ completes (data dependency, `spawn`/`join`, barrier).

Two intrinsic hardware-independent numbers summarize the entire DAG:
1. **Work ($T_1$):** Total number of vertices (time on 1 processor).
2. **Span / Depth ($T_\infty$):** Length of the **longest directed path** — the critical path (time on *infinitely many* processors).

The ratio **$\bar{P} = T_1 / T_\infty$** is the algorithm's **average parallelism** (the maximum achievable speedup even with infinite cores).

### The two fundamental lower bounds

No scheduler — even an omniscient one — can finish faster than either:
- **Work law:** $T_P \ge \dfrac{T_1}{P}$ (each step completes at most $P$ unit tasks).
- **Span law:** $T_P \ge T_\infty$ (you cannot violate the critical path).

Combining them: $T_P \ge \max(T_1 / P, \; T_\infty)$.

### Brent's theorem and greedy scheduling

A scheduler is **greedy** if whenever ready tasks exist, it never leaves a core idle (at every step, if $\ge P$ tasks are ready it runs $P$; otherwise it runs *all* ready tasks).

**Theorem (Brent 1974):** Any greedy scheduler executing a DAG of work $T_1$ and span $T_\infty$ on $P$ processors finishes in time:

$$T_P \le \frac{T_1 - T_\infty}{P} + T_\infty \le \frac{T_1}{P} + T_\infty$$

**Proof sketch:** Classify every time step into two kinds:
- **Complete step:** All $P$ processors are busy, executing $P$ units of work. Since total work is $T_1$, there are at most $\lfloor T_1 / P \rfloor$ complete steps.
- **Incomplete step:** Fewer than $P$ tasks are ready, so **every** currently ready task runs simultaneously! That executes *all* nodes at the frontier of every remaining path, shortening the remaining longest path (**span**) by at least 1. Hence there are at most $T_\infty$ incomplete steps.

Summing both counts gives $T_P \le \lfloor T_1/P \rfloor + T_\infty$ (and keeping critical-path tasks separate refines it to $\frac{T_1 - T_\infty}{P} + T_\infty$).

> [!why] Why greedy scheduling is always within 2× of optimal
> Since $T_P^* \ge T_1/P$ and $T_P^* \ge T_\infty$, we get:
> $$T_P \le \frac{T_1}{P} + T_\infty \le 2 \cdot \max\left(\frac{T_1}{P}, T_\infty\right) \le 2 T_P^*$$
> Furthermore, whenever an algorithm has ample **parallel slackness** ($\bar{P} = T_1 / T_\infty \gg P$), the $T_\infty$ term vanishes and **efficiency approaches 100%** ($T_P \approx T_1 / P$)!

### Quick work–span reference

| Algorithm (input size $n$) | Work $T_1$ | Span $T_\infty$ | Parallelism $T_1 / T_\infty$ |
|---|---|---|---|
| Map (independent ops) | $O(n)$ | $O(1)$ | $\Theta(n)$ |
| Tree Reduction (sum/min) | $O(n)$ | $O(\log n)$ | $\Theta(n / \log n)$ |
| Blelloch Prefix Sum ([[DIS-02.01]]) | $O(n)$ | $O(\log n)$ | $\Theta(n / \log n)$ |
| Parallel Mergesort ([[DIS-02.02]]) | $O(n \log n)$ | $O(\log^2 n)$ | $\Theta(n / \log n)$ |
| Naive Fibonacci `fib(n)` | $\Theta(\phi^n)$ | $\Theta(n)$ | $\Theta(\phi^n / n)$ (wasteful!) |

<details class="answer">
<summary>Check: An algorithm has work $T_1 = 10^9$ ops and span $T_\infty = 10^6$ ops. What speedup does Brent's bound guarantee on $P = 100$ cores versus $P = 10{,}000$ cores?</summary>

- Parallelism $\bar{P} = 10^9 / 10^6 = 1000$.
- At **$P = 100$** (well below $\bar{P}$): $T_{100} \le 10^7 + 10^6 = 1.1 \times 10^7 \implies S \ge \mathbf{90.9\times}$ (near-linear!).
- At **$P = 10{,}000$** (far above $\bar{P}$): $T_{10000} \le 10^5 + 10^6 = 1.1 \times 10^6 \implies S \approx \mathbf{909\times}$ (strictly capped by span $1000\times$!).
</details>
