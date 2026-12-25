## The 60-second version

When more runnable threads exist than CPU cores, the **scheduler** decides who runs next and for how long—constantly trading off **throughput/turnaround**, **interactive responsiveness**, **fairness**, and **overhead**.

- **Two key latency metrics**: **turnaround time** ($T_{\text{completion}} - T_{\text{arrival}}$) measures batch speed; **response time** ($T_{\text{first run}} - T_{\text{arrival}}$) measures interactive snappiness ([[OS-03.01]]).
- **Classic trade-offs**: **FIFO** suffers the convoy effect; **SJF/SRTF** provably minimises average turnaround/waiting time (yet requires knowing future burst lengths and can starve long jobs); **Round Robin** slashes response time using a **time quantum** $q$ ([[OS-03.02]]).
- **Real general-purpose schedulers** don't know the future! **MLFQ** learns interactivity dynamically (demoting CPU hogs, keeping I/O-bound tasks high, boosting periodically to stop starvation). **Linux CFS** (now evolving to **EEVDF**) picks the task with lowest weighted **virtual runtime (`vruntime`)** from a red-black tree ([[OS-03.03]]).
- **Multicore & real-time**: modern systems balance **cache affinity** vs load using per-core queues + **work stealing**. Real-time systems use **RMS** (static priority, $U \le n(2^{1/n}-1)$) or **EDF** (dynamic priority, $U \le 1$) ([[OS-03.04]]).

## Use this when

**You are drawing Gantt charts and calculating average turnaround, waiting, and response times.** Track exact arrival times, preemptions, and completion times carefully ([[OS-03.02]]).

**An interactive UI or audio stream stutters whenever a compiler build runs.** Tune scheduling priorities/`nice`, time slice length, or real-time deadlines ([[OS-03.03]], [[OS-03.04]]).

**You need to check whether periodic real-time tasks can meet every deadline on one CPU.** Compute total CPU utilisation $U = \sum (C_i / T_i)$ and compare against the RMS or EDF bound ([[OS-03.04]]).

**Not this topic:** process/thread structure lives in [[OS-02]], and priority inversion with locks lives in [[OS-04.05]].

### Who waits for the long job?

Three jobs arrive together needing eight, one and one milliseconds on a single core. Run them in that order without interruption. The waiting times are zero, eight and nine milliseconds.

Move the long job to the end. Now the waits are zero, one and two. The total processing time is still ten milliseconds, yet the average wait falls from nearly six to one. Ask what happens to that long job if short jobs keep arriving and always go first.

## When you're stuck on a problem like this

1. **Check preemptive vs non-preemptive!** SJF is non-preemptive; SRTF is preemptive SJF. Round Robin preempts at the end of quantum `q` ([[OS-03.02]]).
2. **Use the identity linking the metrics:** for any single-CPU run without idle gaps inside a job, `Waiting = Turnaround - TotalBurst`. It catches arithmetic errors immediately ([[OS-03.01]]).
3. **Check whether Round Robin re-queues a preempted job *before* or *after* a simultaneous arrival.** State your tie-breaking convention explicitly ([[OS-03.02]]).
4. **Watch the quantum `q` sweet spot.** Too huge $\to$ degenerates into FIFO (sluggish response). Too tiny $\to$ context-switch overhead dominates CPU time! ([[OS-03.02]]).

### Three small cases

**One 100-second video export runs before ten 1-second shell commands in FIFO.** Average turnaround explodes to ~105 s (**convoy effect**). Moving to SRTF or RR drops the shell commands to ~1–10 s.

**A crafty job stays permanently in the highest MLFQ queue by yielding 1 ms before its quantum expires.** Classic **gaming the scheduler**! Fix: track **cumulative** CPU time used at each priority level rather than resetting on every I/O yield (Rule 4 of OSTEP's MLFQ).

**Three periodic tasks total 85% CPU utilisation.** Rate-Monotonic Scheduling (RMS) cannot guarantee deadlines ($3(2^{1/3}-1) \approx 78\%$), yet **EDF** guarantees 100% deadline satisfaction since $0.85 \le 1.0$!

### Which lesson to open

- Bursts, preemption, turnaround/response/waiting metrics: [[OS-03.01]].
- FIFO, SJF, SRTF, Round Robin, priority + worked traces: [[OS-03.02]].
- MLFQ, starvation/gaming, Linux CFS (`vruntime`), EEVDF, lottery/stride: [[OS-03.03]].
- Multicore SQMS/MQMS, affinity, work stealing, RMS & EDF: [[OS-03.04]].

## Cheat card

| Algorithm | Preemptive? | Optimises | Main Weakness |
|---|---|---|---|
| **FIFO / FCFS** | No | Simplicity | Convoy effect (poor turnaround & response) |
| **SJF** | No | Avg turnaround (if all arrive together) | Needs future burst length; starves long jobs |
| **SRTF** | **Yes** | **Provably optimal avg turnaround/waiting** | Needs future burst length; starves long jobs |
| **Round Robin (RR)** | **Yes** (quantum $q$) | **Response time** & fairness | Context-switch cost if $q$ tiny; poor turnaround on equal jobs |
| **MLFQ** | Yes | Turnaround + response without knowing future | Needs tuning (boost interval, queue count) |
| **CFS / EEVDF** | Yes | Weighted fairness (`nice` shares) | Latency vs throughput trade-off (`min_granularity`) |
| **RMS** (real-time) | Yes | Static-priority periodic tasks | Bound $n(2^{1/n}-1) \to \ln 2 \approx 69.3\%$ |
| **EDF** (real-time) | Yes | Dynamic-priority periodic tasks | Optimal bound **$U \le 1.0$**; unpredictable on overload |

**One sentence:** You can't maximise turnaround, response time, and zero overhead all at once—every scheduler is a deliberate compromise among them.
