---
id: DIS-01.03
title: "Gustafson's law and weak scaling"
level: L2
hard: false
prereqs: ["DIS-01.02"]
cues: ["Gustafson's law", "weak scaling", "scaled speedup", "strong vs weak scaling", "Sandia National Labs"]
---

Amdahl's law looks deeply pessimistic — if just 2% of your code is serial, why do supercomputers have **millions** of cores? In 1988, John Gustafson observed that scientists rarely buy a $1000\times$ larger cluster to solve *yesterday's* tiny problem in milliseconds; instead, they solve a **$1000\times$ larger problem** (higher-resolution weather grids, bigger datasets, more frames) in roughly the *same wall-clock time*.

### Derivation of Gustafson's law (scaled speedup)

Look from the perspective of the **parallel run** taking total time $T_P = 1$ on $P$ processors. Let **$s'$** be the fraction of *parallel runtime* spent in the serial section, and **$1 - s'$** be the fraction spent in the parallel section across all $P$ processors.

How long would that *same huge problem* take on a **single processor**?
$$T_1 = s' + P(1 - s')$$

Dividing by $T_P = 1$ yields **Gustafson's scaled speedup**:

$$S_{\text{scaled}}(P) = s' + P(1 - s') = P - s'(P - 1)$$

No hard asymptote! As long as the serial part stays fixed (e.g., reading config or outputting a summary) while parallel work scales with $P$, speedup grows **linearly with $P$**!

### Amdahl vs Gustafson side by side

Suppose serial runtime is $s' = 0.05$ (5%) on $P = 100$ processors:
- **Amdahl (strong scaling, fixed problem):** $S(100) = \frac{1}{0.05 + 0.95/100} = \mathbf{16.8\times}$.
- **Gustafson (weak scaling, fixed time):** $S_{\text{scaled}}(100) = 0.05 + 100(0.95) = \mathbf{95.05\times}$!

| Dimension | Amdahl's law | Gustafson's law |
|---|---|---|
| Scaling mode | **Strong scaling** | **Weak scaling** |
| What stays constant? | Total problem size $n$ | Work per processor $n/P$ (and wall time) |
| Serial fraction $s$ measured on | Sequential run ($T_1$) | Parallel run ($T_P$) |
| Formula | $\frac{1}{s + (1 - s)/P}$ | $P - s'(P - 1)$ |
| Asymptote as $P \to \infty$ | Hard cap $1/s$ | Unbounded linear $O(P)$ |
| Typical workload | Latency-critical request, single query | Scientific simulation, video rendering, big-data ETL |

> [!booknote] They do not contradict each other!
> Amdahl and Gustafson are mathematically identical — just parameterized differently! If a problem of size $W$ yields Gustafson's parallel serial fraction $s'$, its sequential serial fraction is $s = \frac{s'}{s' + P(1 - s')}$ (which shrinks as $P$ grows!). Plugging that $s$ into Amdahl's formula recovers Gustafson's number *exactly*.

### Where weak scaling still breaks

Gustafson assumes communication and synchronization costs stay flat per processor as $P$ grows. In reality, **global all-to-all operations** (reductions, sorting shuffles, barrier syncs, memory contention) often scale as $O(\log P)$ or $O(P)$, gradually degrading efficiency on massive clusters.

<details class="answer">
<summary>Check: A parallel render farm runs a scene across 64 GPUs in 100 s, spending 2 s in serial setup/compositing and 98 s rendering frames in parallel. What is Gustafson's scaled speedup?</summary>

$s' = 2 / 100 = 0.02$. Thus $S_{\text{scaled}}(64) = 64 - 0.02(63) = \mathbf{62.74\times}$ (meaning one GPU would need $62.74 \times 100 = 6274\text{ s}$ for that same high-detail render).
</details>
