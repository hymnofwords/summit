---
id: OS-03.03
title: "MLFQ, proportional share and Linux CFS / EEVDF"
level: L3
hard: false
prereqs: ["OS-03.02"]
cues: ["MLFQ", "multi-level feedback queue", "gaming the scheduler", "priority boost", "lottery scheduling", "stride scheduling", "CFS", "completely fair scheduler", "vruntime", "red-black tree", "EEVDF", "nice value"]
---

> [!story] Observing runners without knowing their finish time
> A race director doesn't know which jobs are sprints and which are marathons. So she puts every new runner in the fast **express lane** (`Q_top`) for 10 seconds. Runners who finish or stop for water (**I/O-bound**) stay in the express lane. Runners who keep sprinting nonstop (**CPU-bound**) get gently moved down one lane (`Q_mid`, then `Q_low`) with longer uninterrupted slices. Every few minutes, a whistle resets everyone back to the top lane so no marathoner gets left behind forever!

Real operating systems do not know future burst lengths. Two legendary designs solve this cleanly: the **Multi-Level Feedback Queue (MLFQ)** (basis of Windows, macOS, FreeBSD) and **fair-share schedulers** (**Linux CFS**, recently upgraded to **EEVDF**).

### Multi-Level Feedback Queue (MLFQ)

MLFQ keeps several priority queues `Q_high ... Q_low`. Higher queues use **shorter time slices** (snappy response); lower queues use **longer time slices** (low switch overhead for batch jobs).

Its five classic rules (per Arpaci-Dusseau / OSTEP):

1. If `Priority(A) > Priority(B)`, **`A` runs** (`B` waits).
2. If `Priority(A) == Priority(B)`, run in **Round Robin**.
3. **New jobs start at the top priority queue** (optimistically assume short/interactive!).
4. **Anti-gaming rule**: once a job uses up its **total time allotment** at a given level (regardless of how many times it yielded for I/O in between!), its priority drops down one level.
5. **Periodic priority boost**: after every time period $S$, move **all** jobs back to the top queue.

Look how brilliantly Rules 4 and 5 fix two classic bugs:
- **Without Rule 4 (gaming the scheduler)**: a malicious program runs for 9.9 ms of a 10 ms slice, issues a dummy 1-byte I/O, resets its timer, and monopolises the top queue forever!
- **Without Rule 5 (starvation & phase change)**: a CPU-bound job stuck in `Q_low` starves whenever interactive tasks stay busy—and if a long batch job *later* becomes interactive (e.g., opens a UI prompt), it could never climb back up!

### Proportional-share scheduling: lottery & stride

Instead of aiming for optimal turnaround, proportional-share schedulers guarantee each job a **weighted fraction of CPU time** (tickets):
- **Lottery scheduling**: hold $T$ tickets total; draw a random winning ticket every quantum. Probabilistic, zero state, works nicely with ticket inflation/currency, yet noisy over short windows.
- **Stride scheduling**: **deterministic** twin of lottery! Assign each job $\text{stride} = C / \text{tickets}$ (where $C$ is a large constant). Always pick the job with the smallest `pass` counter, then add `pass += stride`. Exact fairness over every window!

### Linux CFS (Completely Fair Scheduler)

CFS (default in Linux from 2007 to 2023) is essentially a sleek, continuous version of stride scheduling!

- **Virtual runtime (`vruntime`)**: tracks how much CPU time a task has consumed, **weighted by its `nice` value** (`-20` highest weight $\to$ `vruntime` ticks **slowly**; `0` default $\to$ 1:1; `+19` lowest weight $\to$ `vruntime` ticks **fast**):
  $$\Delta\text{vruntime} = \Delta t_{\text{actual}} \times \frac{\text{weight}(\text{nice}=0)}{\text{weight}(\text{task})}$$
- **Data structure**: all runnable tasks sit inside a **red-black tree** ([[DS-21]]) keyed by `vruntime`. Picking the next task is $O(1)$ (cached leftmost node); re-inserting after running is $O(\log N)$.
- **Latency & granularity**: CFS targets running every runnable task at least once per `sched_latency` (~6–24 ms), clamped below by `min_granularity` (~0.75–3 ms) so context switches don't explode when 500 tasks are runnable.
- **New / waking task handling**: a task waking up from 10 seconds of sleep would have a tiny `vruntime` and hog the CPU for 10 seconds if left alone! CFS floors waking tasks near `min_vruntime - thresh`, giving them an instant interactive boost without letting them starve others.

#### Linux EEVDF (Earliest Eligible Virtual Deadline First, Linux 6.6+)

EEVDF replaced CFS to unify fairness and **latency sensitivity**: each task specifies a **weight** (share) *and* a **request length / slice** (deadline urgency). Only tasks that are **eligible** (haven't run ahead of their fair share yet) compete, and the scheduler picks the eligible task with the **earliest virtual deadline**—giving short interactive slices snappier latency without ad-hoc CFS heuristics!

### Common mistakes

> [!watch] Setting `nice -20` thinking it means "zero CPU for everyone else"
> `nice` is **proportional weight**, not strict static priority (unlike POSIX `SCHED_FIFO` real-time)! Each `nice` step changes CPU share by roughly **~10%** (weight factor ~1.25×), so a `nice +19` task still gets guaranteed CPU slices.

> [!watch] Forgetting why waking I/O tasks don't starve batch jobs in CFS
> Clamping `vruntime` near `min_vruntime` on wakeup keeps sleeping tasks responsive *without* accumulating infinite credit from sleeping all night.

### Check yourself

<details class="answer">
<summary>Two jobs share a CPU in stride scheduling with `C = 10,000`: Job A has 100 tickets (`stride = 100`), Job B has 25 tickets (`stride = 400`). Both start at `pass = 0`. Show the first 5 chosen jobs and their updated `pass` values.</summary>

1. Tie (`0,0`) $\to$ **A** runs (`pass_A = 100`, `pass_B = 0`).
2. `0 < 100` $\to$ **B** runs (`pass_A = 100`, `pass_B = 400`).
3. `100 < 400` $\to$ **A** runs (`pass_A = 200`, `pass_B = 400`).
4. `200 < 400` $\to$ **A** runs (`pass_A = 300`, `pass_B = 400`).
5. `300 < 400` $\to$ **A** runs (`pass_A = 400`, `pass_B = 400`).
Exact 4:1 ratio (`A, B, A, A, A`)!
</details>

<details class="answer">
<summary>In MLFQ, why do lower-priority queues receive *longer* time quanta than higher-priority queues?</summary>

High queues hold interactive/I/O-bound tasks that rarely consume a full slice anyway and need fast response. Low queues hold CPU-bound batch jobs that benefit from fewer context switches and warmer caches.
</details>
