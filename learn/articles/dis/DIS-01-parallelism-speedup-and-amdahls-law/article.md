## The 60-second version

Adding CPU cores or servers only speeds up a program to the extent the work can actually run simultaneously without serial bottlenecks.

- **Concurrency vs parallelism:** **Concurrency** is *structuring* a program to deal with multiple overlapping tasks; **parallelism** is *executing* multiple operations at the exact same instant across multiple cores, SIMD lanes, or machines ([[DIS-01.01]]).
- **Amdahl's law (strong scaling):** For a fixed problem size where a fraction $s$ is strictly serial and $p = 1 - s$ parallelizes perfectly across $N$ processors, speedup is $S(N) = \frac{1}{s + (1 - s)/N}$, capped forever at $\mathbf{1/s}$ ([[DIS-01.02]]).
- **Gustafson's law (weak scaling):** If you grow the *problem size* proportionally with $N$ while keeping runtime fixed, scaled speedup grows linearly: $S_{\text{scaled}}(N) = N - s(N - 1) = s + N(1 - s)$ ([[DIS-01.03]]).
- **Work–span DAG model:** Represent dependencies as a DAG with total **work** $T_1$ and critical-path **span** $T_\infty$. **Brent's theorem** bounds any greedy $P$-core schedule by $\max(T_1/P, T_\infty) \le T_P \le \frac{T_1 - T_\infty}{P} + T_\infty$ (within $2\times$ of optimal!) ([[DIS-01.04]]).

## Use this when

**Deciding whether throwing more cores or GPUs at a slow job will help.** Measure the serial fraction $s$ first — Amdahl's law tells you the hard ceiling before you spend money ([[DIS-01.02]]).

**Diagnosing why scaling stops at 8 cores.** Compute the **Karp–Flatt metric** $e$ from measured speedups: if $e$ stays constant, you hit a serial bottleneck; if $e$ *grows* with $N$, you have communication, lock contention, or load-imbalance overhead ([[DIS-01.02]]).

**Analyzing parallel algorithms (sorting, scan, BFS).** Compare **work** $T_1$ against sequential $O(\cdot)$ and check **parallelism** $T_1 / T_\infty$ against your target core count $P$ ([[DIS-01.04]]).

**Not this topic:** concrete parallel algorithms (Blelloch scan, parallel sort, work-stealing deques) live in [[DIS-02]]; failures across networked machines live in [[DIS-03]].

### The minute nobody can share

A job spends one minute opening a dataset and nine minutes processing independent chunks. With nine workers and perfect division, how long does the whole job take?

The processing falls to one minute. Opening still takes one, giving two minutes overall and a fivefold speed-up. Even unlimited workers cannot erase that first minute. Timing the part that must happen in sequence tells you when improving it will help more than buying another worker.

## When you're stuck on a problem like this

Diagnose poor parallel speedup in four steps.

1. **Confirm you aren't work-inefficient.** Compare 1-thread time of the *parallel* version against the best *sequential* baseline — never celebrate $8\times$ speedup over an algorithm that started $10\times$ slower! ([[DIS-01.01]]).
2. **Plot speedup and Karp–Flatt $e$ vs $P$.** Rising $e$ points to lock contention, false sharing, or memory-bandwidth saturation rather than true serial logic ([[DIS-01.02]]).
3. **Check whether you are measuring strong or weak scaling.** Strong scaling keeps total input $n$ fixed; weak scaling keeps $n/P$ fixed ([[DIS-01.03]]).
4. **Compute algorithmic parallelism $T_1 / T_\infty$.** If $T_1 / T_\infty \ll P$, extra cores simply sit idle waiting on the critical path ([[DIS-01.04]]).

### Three small cases

**A batch job is 95% parallel; moving from 64 to 1,024 cores barely helps.** Amdahl gives $S(64) = 15.4\times$ and $S(1024) = 19.6\times$ (hard cap $20\times$). Optimizing the remaining 5% serial step down to 1% unlocks up to $100\times$!

**A climate simulation scales cleanly to 10,000 GPUs.** It uses **weak scaling** (Gustafson): each GPU simulates a finer grid patch of the same wall-clock duration, keeping the serial fraction tiny relative to total work.

**A recursive parallel program shows huge overhead on tiny subproblems.** Spawning tasks down to size 1 wastes time on scheduling. Coarsen the base case (fall back to sequential execution below a threshold, e.g., 1,024 elements).

## Cheat card

- **Speedup:** $S(P) = T_1 / T_P$ (use best sequential time for $T_1$!).
- **Efficiency:** $E(P) = S(P) / P \in (0, 1]$ (superlinear $E > 1$ happens only via cache-size effects).
- **Amdahl's law:** $S(P) = \frac{1}{s + (1 - s)/P} \le \frac{1}{s}$.
- **Karp–Flatt metric:** $e = \frac{1/S(P) - 1/P}{1 - 1/P}$.
- **Gustafson's law:** $S_{\text{scaled}}(P) = P - s(P - 1) = s + P(1 - s)$.
- **Work–span bounds:**
  - Work law: $T_P \ge T_1 / P$
  - Span law: $T_P \ge T_\infty$
  - Parallelism: $\bar{P} = T_1 / T_\infty$ (linear speedup requires $P \ll \bar{P}$)
  - Greedy scheduler (Brent): $T_P \le \frac{T_1 - T_\infty}{P} + T_\infty \le T_1/P + T_\infty$.
- **Flynn's taxonomy:** SISD, SIMD (vector/GPU), MISD, MIMD (multicore/clusters).
