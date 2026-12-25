---
id: OS-03.04
title: "Multiprocessor and real-time scheduling"
level: L4
hard: true
prereqs: ["OS-03.03"]
cues: ["multiprocessor scheduling", "SQMS", "MQMS", "cache affinity", "work stealing", "load balancing", "NUMA scheduling", "real-time scheduling", "hard vs soft real-time", "RMS", "rate monotonic", "EDF", "earliest deadline first"]
---

> [!story] Four checkout counters vs one shared queue
> Giving 64 CPU cores a **single global queue (SQMS)** means all 64 cores fight over one global lock, and threads bounce randomly across cores, losing warm L1/L2 caches! Giving **each core its own queue (MQMS)** eliminates contention and preserves warm caches—yet occasionally Core 3 finishes early while Core 7 still has five jobs waiting, so Core 3 politely **steals** a job from Core 7!

Moving from one CPU core to 8, 64, or 256 cores—and introducing strict **deadlines** for robots, audio, and flight controllers—adds two entirely new dimensions to scheduling.

### Multiprocessor scheduling: SQMS vs MQMS

| Design | Structure | Strengths | Weaknesses |
|---|---|---|---|
| **SQMS** (Single-Queue) | One global run queue shared by all cores | Automatic perfect load balance; simple | **Severe lock contention** at high core counts; destroys **cache affinity** (threads bounce cores!) |
| **MQMS** (Multi-Queue) | One local run queue per core (used by **Linux, Windows, macOS, Go**) | Zero lock contention on common path; strong **cache/TLB/NUMA affinity** | Possible **load imbalance** (one core idle while another is overloaded) |

#### Keeping MQMS balanced: work stealing & push/pull migration

- **Cache affinity**: a thread that just ran on Core 2 left warm lines in Core 2's L1/L2 caches and TLB! Moving it to Core 5 forces costly cold misses. Schedulers therefore prefer keeping threads **sticky** to their last core (or last L3/NUMA node).
- **Load balancing / work stealing**: when Core A's queue becomes empty (or significantly lighter than Core B's), the balancer migrates a waiting thread across—ideally preferring cores sharing the **same L3 cache / NUMA node** before crossing sockets!
- **Heterogeneous cores (big.LITTLE / P-cores & E-cores)**: modern phone and laptop chips mix fast Power cores with tiny Efficiency cores; the OS steers foreground/heavy threads to P-cores and background tasks to E-cores!

### Real-time scheduling: correctness includes *when*

In general-purpose computing, running slowly is annoying. In **real-time** systems:
- **Hard real-time** (airbag controller, pacemaker, avionics): missing **even one** deadline is a **catastrophic system failure**.
- **Soft real-time** (video call, game frame rate, live audio): occasional missed deadlines degrade quality yet remain survivable.

Consider $n$ independent, preemptive **periodic** tasks, where task $i$ runs for computation time $C_i$ every period $T_i$ (deadline = end of period $T_i$). Define **total CPU utilisation**:
$$U = \sum_{i=1}^{n} \frac{C_i}{T_i}$$

#### 1. Rate-Monotonic Scheduling (RMS — static priority)

**Rule**: assign fixed priorities inversely proportional to period—**shorter period = higher priority**! (Intuition: tighter recurring deadlines get priority.)

**Liu–Layland sufficient feasibility test** (guarantees all deadlines met if satisfied):
$$U \le n \left(2^{1/n} - 1\right)$$

- $n = 1$: $U \le 1.000$
- $n = 2$: $U \le 0.828$
- $n = 3$: $U \le 0.780$
- $n \to \infty$: $U \le \ln 2 \approx \mathbf{0.693}$ (69.3%!)

*(Note: this bound is **sufficient, not necessary**—a harmonic task set like periods `10, 20, 40` can still pass RMS all the way up to `U = 1.0`!)*

#### 2. Earliest Deadline First (EDF — dynamic priority)

**Rule**: at every instant, run whichever ready job has the **closest absolute deadline**!

**Necessary and sufficient single-CPU test**:
$$U \le 1.0$$

EDF is **optimal** on a single CPU: if *any* schedule can meet every deadline, EDF will! Its main weakness is **overload behaviour** (domino effect): if $U > 1$, EDF can cause a cascade of *every* task missing its deadline, whereas RMS guarantees the highest-priority (shortest-period) tasks still meet theirs!

#### Worked example: RMS vs EDF

Three tasks:
- `A`: $C_A = 1$, $T_A = 4$ ($1/4 = 0.25$)
- `B`: $C_B = 2$, $T_B = 6$ ($2/6 \approx 0.333$)
- `C`: $C_C = 3$, $T_C = 10$ ($3/10 = 0.30$)

Total utilisation: $U = 0.25 + 0.333 + 0.30 = \mathbf{0.883}$.
- **RMS bound for $n=3$**: $3(2^{1/3} - 1) \approx 0.780$. Since `0.883 > 0.780`, the Liu–Layland test **cannot guarantee** RMS succeeds (in fact, let's check `t=0..10`: `A` runs at `0..1`, `4..5`, `8..9` = 3 ticks; `B` runs at `1..3`, `6..8` = 4 ticks; `C` only gets `3..4`, `5..6`, `9..10` = 3 ticks, barely meeting `t=10` here, though general non-harmonic sets near 88% miss!).
- **EDF**: $0.883 \le 1.0 \implies$ **strictly guaranteed** to meet every deadline forever!

### Common mistakes

> [!watch] Assuming failing the Liu–Layland bound *proves* RMS misses a deadline
> The RMS bound is **sufficient, not necessary**. If $n(2^{1/n}-1) < U \le 1$, you must actually simulate up to the hyperperiod (LCM of periods) or run response-time analysis to know whether RMS succeeds.

> [!watch] Pinning threads blindly across unrelated workloads
> Hard CPU pinning boosts cache locality for dedicated HPC/DB workers, yet prevents the OS from spreading spikes onto idle cores—use soft affinity unless you control the whole machine.

### Check yourself

<details class="answer">
<summary>Two periodic tasks: `T1 = (C=2, T=5)` and `T2 = (C=2, T=10)`. What is $U$, and is the pair guaranteed schedulable under RMS and EDF?</summary>

$U = 2/5 + 2/10 = 0.4 + 0.2 = \mathbf{0.60}$. RMS bound for $n=2$ is `0.828`. Since `0.60 <= 0.828 <= 1.0`, **both RMS and EDF** are strictly guaranteed!
</details>

<details class="answer">
<summary>Why do safety-critical avionics controllers still frequently prefer RMS over EDF despite EDF's higher 100% utilisation bound?</summary>

RMS has fixed static priorities (simpler, lower runtime overhead, easier to certify) and **predictable overload degradation**: if a burst pushes $U > 1$, the most critical high-rate tasks continue meeting deadlines instead of cascading into total failure.
</details>
