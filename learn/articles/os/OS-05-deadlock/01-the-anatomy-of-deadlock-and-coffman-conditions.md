---
id: OS-05.01
title: "The anatomy of deadlock and the four Coffman conditions"
level: L3
hard: false
prereqs: ["OS-04.02"]
cues: ["deadlock", "AB-BA deadlock", "Coffman conditions", "mutual exclusion", "hold and wait", "no preemption", "circular wait", "livelock", "starvation", "resource allocation graph", "RAG"]
---

> [!story] Four cars at a four-way stop
> Four drivers enter a tight intersection at the exact same second—each one blocks the bumper of the car to their right. Nobody can move forward until the car in front clears, and nobody can back up because traffic sits behind them. Everyone keeps their engine idling peacefully forever (**0% progress, 0% work**).

A **deadlock** occurs when a set of threads or processes is permanently blocked because every member is waiting for a resource currently held by another member in the same set.

![Resource allocation graph illustrating a two-process circular-wait deadlock cycle (P1 holds R1, waits for R2; P2 holds R2, waits for R1) alongside the four Coffman conditions.](img/overview.svg)

### The classic AB-BA deadlock

```text
  Thread 1:                       Thread 2:
    lock(A)  [succeeds]             lock(B)  [succeeds]
    lock(B)  [WAITS on T2...]       lock(A)  [WAITS on T1...]
```

Neither thread can ever reach `unlock()`! Notice the bug can hide silently for *months* in production until an unlucky timer preemption hits right between `lock(A)` and `lock(B)`.

### Deadlock vs Livelock vs Starvation

| Condition | CPU Usage | Thread State | Will it resolve on its own? |
|---|---|---|---|
| **Deadlock** | ~0% (sleeping) | Blocked forever in a wait cycle | **No** (permanent) |
| **Livelock** | High (~100%) | Actively changing state/retrying yet cancelling each other out (like two polite people stepping left/right in a hallway!) | Unlikely unless jitter/backoff breaks symmetry |
| **Starvation** | Varies | Ready or waiting; *other* threads keep winning ahead of it | Possibly (unfairness, not total gridlock) |

### The four Coffman conditions

Edward Coffman (1971) proved that deadlock can arise **if and only if all four** conditions hold simultaneously:

1. **Mutual Exclusion**: at least one resource is non-shareable (only one thread may hold it at a time, e.g., a mutex or printer).
2. **Hold and Wait**: a thread holds at least one resource while actively blocking to acquire another resource held by someone else.
3. **No Preemption**: resources cannot be forcibly yanked away from a holder; the holder must release them voluntarily.
4. **Circular Wait**: there exists a closed chain $\{T_0, T_1, \dots, T_{k-1}\}$ where $T_0$ waits for a resource held by $T_1$, ..., and $T_{k-1}$ waits for a resource held by $T_0$.

### Resource-Allocation Graphs (RAG)

A **RAG** is a directed graph with two node types: **processes/threads** (circles `P1, P2`) and **resource types** (boxes `R1, R2`, with dots inside showing available *instances*):
- **Request edge** (`P -> R`): `P` is waiting for an instance of `R`.
- **Assignment edge** (`R -> P`): one instance of `R` is currently held by `P`.

```text
  Single-instance cycle (DEFINITE deadlock):
     P1 ---> R2 ---> P2 ---> R1 ---> P1

  Multi-instance cycle (NO deadlock!):
     P1 ---> R2 (2 dots: dot1->P2, dot2->P3)
     P2 ---> R1 (2 dots: dot1->P1, dot2->P4)
     (P3 and P4 hold resources with NO outgoing wait edges!
      When P3 finishes, it releases R2 -> P1 finishes -> P2 finishes!)
```

**Golden theorem**:
- If every resource type has **only 1 instance**: **cycle $\iff$ deadlock**!
- If some resource types have **multiple instances**: cycle is **necessary, NOT sufficient** (another thread holding a spare instance outside the cycle might finish and release it!).

### Common mistakes

> [!watch] Assuming every cycle in a multi-instance RAG means deadlock
> Always check whether any process holding an instance in the cycle can complete without waiting and free it!

> [!watch] Forgetting non-lock resources cause deadlock too
> Two threads waiting on each other's **pipes, condition variables, `join()`, or network RPCs** satisfy all four Coffman conditions just as easily as mutexes!

### Check yourself

<details class="answer">
<summary>What is the classic Dining Philosophers scenario mapped to the four Coffman conditions?</summary>

(1) **Mutual exclusion**: each fork is held by 1 philosopher. (2) **Hold and wait**: pick up left fork, wait for right fork. (3) **No preemption**: can't grab a fork from a neighbour. (4) **Circular wait**: all 5 grab their left fork and wait forever on their right neighbour.
</details>

<details class="answer">
<summary>Can a single-threaded program ever deadlock?</summary>

**Yes!** Calling `lock()` twice on a non-reentrant mutex (self-deadlock), or calling `read()` on a pipe/socket waiting for data that the same thread was supposed to write!
</details>
