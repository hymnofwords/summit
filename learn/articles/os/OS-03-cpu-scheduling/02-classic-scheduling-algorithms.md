---
id: OS-03.02
title: "Classic scheduling algorithms: FIFO, SJF, SRTF, RR and priority"
level: L2
hard: false
prereqs: ["OS-03.01"]
cues: ["FIFO", "FCFS", "convoy effect", "SJF", "shortest job first", "SRTF", "shortest remaining time first", "Round Robin", "time quantum", "priority scheduling", "aging", "Gantt chart"]
---

> [!story] The grocery checkout line
> One customer pushes a mountain of three overflowing carts (**100 items**) straight into the single register ahead of three people holding just a carton of milk (**1 item each**). Letting the giant cart go first (**FIFO**) forces three quick shoppers to stand angrily for 10 minutes (**convoy effect**). Letting the milk shoppers go first (**SJF**) clears almost everyone immediately with zero extra checkout work!

Let us compare the five textbook scheduling algorithms on the **exact same workload** so you can see every trade-off numerically.

**Workload:**

| Job | Arrival Time ($A$) | Burst Time ($B$) | Priority (lower = higher) |
|---|---:|---:|---:|
| `P1` | 0 | 8 | 2 |
| `P2` | 1 | 4 | 1 |
| `P3` | 2 | 2 | 3 |
| `P4` | 3 | 1 | 2 |

*(Ignore context-switch cost for clarity; ties break by arrival order then job ID.)*

### 1. FIFO / FCFS (First-In, First-Out — non-preemptive)

```text
|      P1 (8)      |   P2 (4)   | P3(2) |P4|
0                  8           12      14  15
```

- Turnaround: `P1=8, P2=11, P3=12, P4=12` $\implies$ avg = **10.75**
- Response: `P1=0, P2=7, P3=10, P4=11` $\implies$ avg = **7.00**
- Waiting: `P1=0, P2=7, P3=10, P4=11` $\implies$ avg = **7.00**

FIFO suffers the **convoy effect**: short jobs (`P3`, `P4`) get trapped behind long job `P1`.

### 2. SJF (Shortest Job First — non-preemptive)

At `t=0`, only `P1` has arrived so `P1` runs to completion (`0..8`). At `t=8`, `{P2(4), P3(2), P4(1)}` are waiting; pick shortest first: `P4`, then `P3`, then `P2`.

```text
|      P1 (8)      |P4| P3(2) |   P2 (4)   |
0                  8  9      11           15
```

- Turnaround: `P1=8, P4=6, P3=9, P2=14` $\implies$ avg = **9.25**
- Response: `P1=0, P4=5, P3=7, P2=10` $\implies$ avg = **5.50**
- Waiting: `P1=0, P4=5, P3=7, P2=10` $\implies$ avg = **5.50**

### 3. SRTF (Shortest Remaining Time First — preemptive SJF)

Whenever a new job arrives, compare its burst against the **remaining** time of the running job:
- `t=0`: `P1` runs (`rem=8`).
- `t=1`: `P2(4)` arrives; `P1` has `rem=7 > 4` $\implies$ **preempt!** `P2` runs.
- `t=2`: `P3(2)` arrives; `P2` has `rem=3 > 2` $\implies$ **preempt!** `P3` runs.
- `t=3`: `P4(1)` arrives; `P3` has `rem=1` (tie; keep `P3` to avoid pointless switch!). `P3` finishes at `t=4`.
- `t=4`: shortest waiting is `P4(1)` (`4..5`), then `P2(3)` (`5..8`), then `P1(7)` (`8..15`).

```text
|P1|P2| P3(2) |P4|  P2(3)  |     P1 (7)      |
0  1  2       4  5         8                15
```

- Turnaround: `P3=2, P4=2, P2=7, P1=15` $\implies$ avg = **6.50** (provably **optimal** average turnaround and waiting!)
- Response: `P1=0, P2=0, P3=0, P4=1` $\implies$ avg = **0.25**
- Waiting: `P3=0, P4=1, P2=3, P1=7` $\implies$ avg = **2.75**

*Fatal flaw of SJF/SRTF*: the OS **cannot see the future** to know exact CPU burst lengths—and a steady stream of short jobs **starves** long jobs like `P1` forever!

### 4. Round Robin (RR, time quantum `q = 2`)

Preempt after at most `q = 2` ticks and rotate to the back of the FIFO ready queue. *(Convention: new arrivals enter the queue before the just-preempted job re-queues at the same timestamp.)*

- `0..2`: `P1` runs (`rem=6`); `P2(1)` and `P3(2)` arrive $\to$ queue `[P2, P3, P1]`
- `2..4`: `P2` runs (`rem=2`); `P4(3)` arrives $\to$ queue `[P3, P1, P4, P2]`
- `4..6`: `P3` runs (finishes at `6`!) $\to$ queue `[P1, P4, P2]`
- `6..8`: `P1` runs (`rem=4`) $\to$ queue `[P4, P2, P1]`
- `8..9`: `P4` runs (finishes at `9`!) $\to$ queue `[P2, P1]`
- `9..11`: `P2` runs (finishes at `11`!) $\to$ queue `[P1]`
- `11..15`: `P1` runs (`rem=0`, finishes at `15`!)

```text
| P1 | P2 | P3 | P1 |P4| P2 |   P1 (4)   |
0    2    4    6    8  9   11           15
```

- Turnaround: `P1=15, P2=10, P3=4, P4=6` $\implies$ avg = **8.75**
- Response: `P1=0, P2=1, P3=2, P4=5` $\implies$ avg = **2.00** (everybody starts promptly!)
- Waiting: `P1=7, P2=6, P3=2, P4=5` $\implies$ avg = **5.00**

**Quantum `q` rule of thumb**: choose `q` large enough that context-switch cost (e.g., 10–50 µs) is **< 1–5% of `q`**, yet small enough (< 10–50 ms) that interactive apps feel instant.

### 5. Priority scheduling & aging

Always run the ready job with the highest priority (numerically lowest above). Works great when priorities reflect real urgency, yet low-priority jobs suffer **starvation**. Classic fix: **aging**—gradually boost a job's priority the longer it sits waiting in the ready queue!

### Summary table on our workload

| Algorithm | Avg Turnaround | Avg Response | Avg Waiting |
|---|---:|---:|---:|
| **FIFO** | 10.75 | 7.00 | 7.00 |
| **SJF** (non-preemptive) | 9.25 | 5.50 | 5.50 |
| **SRTF** (preemptive) | **6.50** | **0.25** | **2.75** |
| **Round Robin (`q=2`)** | 8.75 | 2.00 | 5.00 |

### Common mistakes

> [!watch] Setting Round Robin `q` too small expecting faster turnaround
> If three identical 10-second jobs share RR with `q = 1`, all three finish at ~`28, 29, 30` (avg turnaround = **29 s**!) versus FIFO's `10, 20, 30` (avg turnaround = **20 s**!). RR **improves response time**, *not* equal-job turnaround—plus real context-switch overhead makes tiny `q` even worse!

### Check yourself

<details class="answer">
<summary>What happens to Round Robin as time quantum $q \to \infty$?</summary>

No job is ever preempted before finishing—Round Robin degenerates identically into **FIFO / FCFS**.
</details>

<details class="answer">
<summary>Why is SRTF practically impossible to implement exactly in a general-purpose OS?</summary>

The kernel cannot know in advance how long a thread's next CPU burst will last before it blocks or exits—it can only *predict* from past history (exponential moving average) or adapt dynamically via **MLFQ** ([[OS-03.03]]).
</details>
