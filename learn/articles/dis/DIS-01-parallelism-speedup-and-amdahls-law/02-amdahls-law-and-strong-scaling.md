---
id: DIS-01.02
title: "Amdahl's law, strong scaling and the Karp–Flatt metric"
level: L1
hard: false
prereqs: ["DIS-01.01"]
cues: ["Amdahl's law", "strong scaling", "serial fraction", "diminishing returns", "Karp-Flatt metric", "overhead"]
---

In 1967, Gene Amdahl formalized the sobering limit of **strong scaling** — throwing more processors $P$ at a **fixed-size problem** to finish sooner.

### Derivation of Amdahl's law

Normalize total sequential runtime to $T_1 = 1$. Suppose a fraction **$s \in [0, 1]$** is inherently **serial** (parsing input, acquiring a global lock, merging final output), while the remaining **$1 - s$** parallelizes *perfectly* with zero communication or scheduling overhead across $P$ processors.

Runtime on $P$ processors is:
$$T_P = s + \frac{1 - s}{P}$$

Therefore, speedup is:

$$S(P) = \frac{1}{s + \dfrac{1 - s}{P}} \quad\xrightarrow{P \to \infty}\quad \frac{1}{s}$$

Even with an **infinite supercomputer**, speedup never exceeds $1/s$!

### Numerical table: the tyranny of the serial fraction

| Serial fraction $s$ | $P = 4$ | $P = 16$ | $P = 64$ | $P = 1024$ | $P = \infty$ (cap) |
|---|---|---|---|---|---|
| 50% (`0.50`) | 1.60× | 1.88× | 1.97× | 2.00× | **2.0×** |
| 10% (`0.10`) | 3.08× | 6.40× | 8.77× | 9.91× | **10.0×** |
| 5% (`0.05`) | 3.48× | 9.14× | 15.42× | 19.63× | **20.0×** |
| 1% (`0.01`) | 3.88× | 13.91× | 39.26× | 91.18× | **100.0×** |

Notice the stark engineering lesson: at $s = 5\%$, going from **64 cores to 1,024 cores** (a $16\times$ hardware bill!) buys only $15.4\times \to 19.6\times$ (+27% faster). Cutting the serial section from $5\%$ to $1\%$ yields a far bigger win!

```python
def amdahl(s: float, p: int) -> float:
    return 1.0 / (s + (1.0 - s) / p)

def karp_flatt(measured_speedup: float, p: int) -> float:
    return (1.0 / measured_speedup - 1.0 / p) / (1.0 - 1.0 / p)

for p in (2, 4, 8, 16, 64):
    sp = amdahl(0.05, p)
    print(f"P={p:2d}: speedup={sp:5.2f}x, efficiency={sp/p*100:5.1f}%, e={karp_flatt(sp, p):.3f}")
```

### Diagnosing bottlenecks: the Karp–Flatt metric

In real systems, slowdown comes from *both* truly serial code *and* parallel overheads (locks, barriers, network sync, load imbalance). Solving Amdahl's equation for the **experimentally determined serial fraction $e$** gives the **Karp–Flatt metric** (for $P > 1$):

$$e = \frac{\frac{1}{S(P)} - \frac{1}{P}}{1 - \frac{1}{P}}$$

Watch how $e$ behaves as you increase $P$:
- **$e$ stays constant** → slowdown is caused by genuinely **inherently serial code**.
- **$e$ steadily increases with $P$** → slowdown comes from **parallel overhead** (lock contention, false sharing, all-to-all communication, memory-bus saturation, or stragglers)!

> [!why] Amdahl applies to ANY optimization, not just parallelism
> If a component accounts for 20% of runtime, even making it infinitely fast (zero seconds!) speeds up the entire program by at most $1 / 0.8 = 1.25\times$. Always profile *before* optimizing.

<details class="answer">
<summary>Check: Your server takes 100 s on 1 core. You want a 10× speedup (10 s) using 32 cores. What is the maximum tolerable serial fraction $s$?</summary>

Set $10 = \frac{1}{s + (1 - s)/32} \implies s + \frac{1 - s}{32} = 0.1 \implies \frac{31}{32} s = 0.1 - 0.03125 = 0.06875 \implies s \approx \mathbf{0.071}$ (**7.1%**). Any serial fraction above 7.1% makes 10× impossible on 32 cores.
</details>
