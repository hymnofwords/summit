---
id: OS-03.01
title: "Scheduling goals, bursts and metrics"
level: L2
hard: false
prereqs: ["OS-02.01"]
cues: ["CPU scheduling", "CPU burst", "IO burst", "preemptive vs non-preemptive", "dispatcher", "turnaround time", "response time", "waiting time", "throughput", "fairness", "starvation"]
---

> [!story] The emergency room vs the DMV
> At the DMV, everyone takes a ticket and waits strictly in order—simple and fair, yet someone needing a 10-second stamp gets stuck behind a 45-minute paperwork disaster. In an emergency room, triage jumps critical patients to the front immediately (**preemption**). Operating systems constantly balance both philosophies depending on whether a job is a background batch compile or a keystroke from your keyboard.

Every runnable thread cycles between two phases:
- **CPU burst**: actively executing instructions on a core.
- **I/O burst**: waiting on disk, network, user input, or a timer (`BLOCKED`).

![CPU scheduler state transition diagram showing New, Ready queue, Running CPU, Blocked queue, and Terminated with timer-interrupt preemption.](img/overview.svg)

Real workloads split into two distinct profiles:
- **I/O-bound** (text editors, shells, web servers): many **short** CPU bursts (<1 ms) separated by frequent I/O waits. Need **low response time** so they stay snappy and keep disks/NICs busy!
- **CPU-bound** (video encoders, compilers, scientific simulations): **long** uninterrupted CPU bursts. Need **high throughput** and minimal context-switch waste!

### Non-preemptive vs preemptive scheduling

- **Non-preemptive (cooperative)**: once a thread gets the CPU, it keeps it until it finishes, blocks on I/O, or voluntarily yields. Simple, minimal lock bugs inside tiny embedded kernels, yet a single infinite loop freezes the whole computer!
- **Preemptive**: a hardware **timer interrupt** fires periodically (e.g., every 1–10 ms), returning control to the kernel so the scheduler can forcibly yank the CPU away from a running thread and give it to another.

The **dispatcher** is the low-level module that actually performs the switch (switching contexts, switching to user mode, jumping to the resumed `PC`). Its cost is **dispatch latency**.

### The five fundamental scheduling metrics

For any job $J$ with arrival time $A$, total CPU burst time $B$, first-scheduled time $F$, and completion time $C$:

| Metric | Formula | What it measures | Who cares most? |
|---|---|---|---|
| **Turnaround time** | $T_{\text{turn}} = C - A$ | Total wall-clock time from arrival to finish | Batch jobs, builds, pipelines |
| **Response time** | $T_{\text{resp}} = F - A$ | Time from arrival until job **first** runs (or responds) | Interactive UIs, editors, RPC servers |
| **Waiting time** | $T_{\text{wait}} = T_{\text{turn}} - B$ | Total time spent sitting idle in the **Ready** queue | Fairness analysis |
| **Throughput** | $\text{jobs completed} / \text{unit time}$ | System work rate | Servers, batch clusters |
| **CPU utilisation** | $\text{busy time} / \text{total time}$ | Fraction of time CPU isn't idle | Data centres, cost efficiency |

Notice the tension! Minimising **turnaround** favours letting short jobs run uninterrupted to completion (fewer context switches). Minimising **response time** favours slicing time rapidly across *all* jobs (Round Robin), which adds switches and **hurts** turnaround when jobs have equal length!

### Starvation vs fairness

- **Starvation**: a ready job waits *indefinitely* because higher-priority or shorter jobs keep cutting in front of it.
- **Fairness**: every runnable job receives its promised share of CPU time (often weighted by priority/`nice` values).

### Common mistakes

> [!watch] Confusing *response time* with *turnaround time*
> A job that arrives at `t = 0`, runs for `1 ms` immediately, gets preempted, and finishes at `t = 100` has **response time = 0** (instant!) and **turnaround time = 100**.

> [!watch] Forgetting I/O wait time in `Waiting = Turnaround - Burst`
> For jobs that only compute (zero I/O), `Turnaround - Burst` equals ready-queue waiting time. If a job also blocks on I/O, subtract `IO_time` as well to get pure **ready-queue** waiting time.

### Check yourself

<details class="answer">
<summary>Job A arrives at `t = 2`, starts running at `t = 5`, gets preempted at `t = 7`, resumes at `t = 10`, and finishes at `t = 14`. Compute turnaround, response, and waiting time.</summary>

- Total CPU burst $B = (7-5) + (14-10) = 6$.
- Turnaround $= 14 - 2 = \mathbf{12}$.
- Response $= 5 - 2 = \mathbf{3}$.
- Waiting $= 12 - 6 = \mathbf{6}$ (waited `2..5` and `7..10`).
</details>

<details class="answer">
<summary>Why should an OS generally let an I/O-bound thread preempt a CPU-bound thread right away?</summary>

The I/O-bound thread runs for only a tiny burst, issues its next slow disk/network request (keeping I/O hardware overlapped in parallel with the CPU!), and immediately yields the core back to the CPU-bound job—boosting **both** responsiveness and total system throughput!
</details>
