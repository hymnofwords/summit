---
id: PL-07.01
title: "Shared memory, data races and happens-before"
level: L2
hard: false
prereqs: ["PL-04.01"]
cues: ["concurrency vs parallelism", "data race", "race condition", "happens-before", "memory ordering", "acquire release", "mutex", "deadlock", "Coffman conditions", "livelock", "starvation"]
---

> [!story] Two chefs reading the same chalkboard
> Concurrency is one chef juggling a simmering soup, a baking loaf, and chopping onions—switching cleanly while things wait. Parallelism is two chefs cooking simultaneously on two stoves. When both chefs scribble on the *same* chalkboard without taking turns, one erases the other's line mid-sentence—and worse, modern CPUs rearrange chalkboard updates behind your back unless you write down strict ordering fences.

![Comparison of shared-memory lock contention, CSP channels, and actor mailbox message passing](img/overview.svg)

### Data race vs logical race condition

These two terms are distinct and both matter:
- **Data race:** two threads access the same memory location concurrently, *at least one* access is a write, and there is no synchronisation ordering them. In C/C++, a data race is **undefined behaviour** (the compiler may assume no race exists and transform code catastrophically).
- **Race condition:** a *logic* flaw where correctness depends on unlucky interleaving—even if every individual variable access is protected by a lock! Classic example (TOCTOU, *check-then-act*):

```pseudo
// No data race if getBalance/setBalance lock individually,
// YET still a race condition: two threads can both pass the `if`!
if account.getBalance() >= 100:
    account.setBalance(account.getBalance() - 100)
```

### The happens-before relation and memory ordering

Compilers and CPU cores reorder independent loads and stores, and CPUs hold writes in per-core **store buffers** before flushing them to cache coherence protocols. Therefore, intuitive sequential interleaving (**sequential consistency**) is *not* what hardware executes by default.

Language memory models (C++11, Rust, Java JMM, Go) define safety through Leslie Lamport's **happens-before ($\to_{hb}$)** partial order:
- Program order within one thread creates happens-before edges.
- **Release / acquire pairs:** unlocking a mutex (or an atomic `store(release)`) **synchronises-with** a subsequent lock of the *same* mutex (or atomic `load(acquire)`), guaranteeing every write made *before* the release is visible *after* the acquire.
- Transitivity: if $A \to_{hb} B$ and $B \to_{hb} C$, then $A \to_{hb} C$.

If two conflicting accesses have no happens-before edge linking them, there is a data race.

### Locks, deadlocks and the four Coffman conditions

A **mutex** guarantees mutual exclusion around a critical section. Unfortunately, locks **do not compose**: if `transfer(A, B)` locks `A` then `B`, while another thread runs `transfer(B, A)` locking `B` then `A`, both freeze forever—a **deadlock**.

Deadlock requires all four **Coffman conditions** simultaneously:
1. **Mutual exclusion** (resource held exclusively).
2. **Hold and wait** (holding one lock while waiting for another).
3. **No preemption** (locks cannot be forcibly taken away).
4. **Circular wait** (cycle in the wait-for graph).

Breaking *any one* prevents deadlock—the most practical fix is **total lock ordering** (always lock the account with the smaller `id` first). Two related liveness bugs:
- **Livelock:** threads keep running and actively changing state in response to each other (like two polite people sidestepping left-right in a hallway) without making progress.
- **Starvation:** a thread is indefinitely bypassed by higher-priority or luckier threads (fixed with fair queues).

> [!why] Why Rust eliminates data races at compile time
> Rust's borrow checker enforces *either* many shared immutable refs (`&T`) *or* one exclusive mutable ref (`&mut T`)—and marks types `Send` (safe to transfer between threads) and `Sync` (safe to share by reference). Because a data race requires concurrent unsynchronised mutation + aliasing, safe Rust makes data races a **compile error** (note: logical race conditions and deadlocks remain possible).

> [!pause] Pause and check
> Suppose Thread 1 writes `data = 42; ready.store(true, release);` and Thread 2 loops `while !ready.load(acquire) {} print(data);`. Why is `print(data)` guaranteed to output `42`?

<details class="answer">
<summary>Answer</summary>

The `release` store synchronises-with the `acquire` load that observes `true`. By transitivity of happens-before: `data = 42` $\to_{hb}$ `ready.store(true)` $\to_{hb}$ `ready.load() == true` $\to_{hb}$ `print(data)`. Neither the compiler nor the CPU may reorder `data = 42` past the release or `print(data)` before the acquire.
</details>
