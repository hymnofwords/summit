---
id: OS-05.04
title: "Deadlock detection, recovery and debugging"
level: L3
hard: false
prereqs: ["OS-05.01"]
cues: ["deadlock detection", "wait-for graph", "cycle detection", "deadlock recovery", "victim selection", "rollback", "ostrich algorithm", "lockdep", "debugging deadlock"]
---

> [!story] The tow truck instead of traffic lights
> Imagine a city with no traffic lights or roundabout rules. Drivers simply drive freely; occasionally four cars jam an intersection. Every minute, a helicopter looks down for closed bumper-to-bumper loops (**wait-for graph cycle detection**), lifts one car out (**victim abort / rollback**), and traffic instantly flows again! That is literally how PostgreSQL, MySQL, and SQL Server handle deadlocks.

When lock ordering is hard to enforce globally (such as ad-hoc user SQL transactions locking arbitrary rows in arbitrary orders!), systems allow deadlocks to happen, **detect** them, and **recover**.

### Detection: wait-for graphs (single-instance)

Collapse resource nodes out of the RAG ([[OS-05.01]]): draw a directed edge `P1 -> P2` whenever `P1` waits for a lock currently held by `P2`.
- Run **DFS cycle detection** ($O(V + E)$): any directed cycle = **guaranteed deadlock**!
- *(For **multi-instance** resources, run a matrix reduction nearly identical to Banker's safety check using `Request[i] <= Work` instead of `Need[i] <= Work`: any process left with `Finish[i] == false` is deadlocked!)*

### Recovery options (once detected)

1. **Abort / roll back a victim** *(standard in databases!)*:
   - Choose the cheapest victim to kill/abort (fewest writes done, youngest transaction, lowest priority, fewest locks held).
   - **Guard against starvation**: track how many times a transaction has been chosen as victim so the same job isn't aborted forever!
   - Databases automatically **roll back** the victim's uncommitted changes cleanly using the undo log ([[DB-06]]), raising a retryable error (`serialization_failure` / `deadlock detected`).
2. **Abort all deadlocked processes**: blunt, guarantees clearing the cycle.
3. **Checkpoint and rollback** (rare in general OSes; costly memory/disk snapshots).
4. **Resource preemption**: forcibly snatch a resource (only works for safely saveable state like memory pages/CPU, **not** mutexes guarding half-mutated structs!).

### The Ostrich Algorithm

If a deadlock happens once every 50 years (for example, an obscure edge case inside a hardware driver) and preventing it slows down the hot path by 20%, many general-purpose OSes pragmatically **ignore it** ("stick your head in the sand") and let the user/watchdog restart the frozen process or machine. Engineering is about risk × cost, not dogma!

### Real-world deadlock debugging playbook

When a real program hangs in production:

1. **Confirm it's deadlock vs CPU loop / slow I/O**: check CPU usage (`top`/`htop`). Deadlocked threads sit at **0% CPU**.
2. **Capture full stack traces of ALL threads**:
   - Java: `jstack <pid>` (even prints `"Found one Java-level deadlock"` automatically!).
   - C/C++/Rust/Python: `gdb -ex "thread apply all bt"`, `lldb`, `py-spy dump`, or Go `SIGQUIT` goroutine dumps.
3. **Draw the Wait-For Graph** from the thread stacks: note which thread is parked inside `lock()` and which thread owns that lock.
4. **Catch potential cycles *before* they deadlock in production**:
   - **Linux kernel `lockdep`**: records *every* lock-order pair `(A held -> B acquired)` observed at runtime and screams the instant *any* reverse pair `(B held -> A acquired)` occurs—even if no actual timing collision happened!
   - **ThreadSanitizer (`-fsanitize=thread`)**: includes runtime lock-order-inversion detection for C/C++/Rust/Go!

### Common mistakes

> [!watch] Running cycle detection on every single lock acquire in a hot loop
> Checking a wait-for graph on every nanosecond lock would destroy throughput! Databases sleep briefly (e.g., `deadlock_timeout = 1 s` in PostgreSQL) and **only** run the cycle detector if a lock wait actually lasts that long!

> [!watch] Killing a process mid-lock without cleaning up shared state
> Killing a *thread* inside a shared process leaves its mutexes locked forever or data half-updated! Always kill/restart at the **process** or **transactional** boundary.

### Check yourself

<details class="answer">
<summary>Given wait edges `T1 -> T2`, `T2 -> T3`, `T3 -> T4`, `T4 -> T2`, `T5 -> T1`, which threads are actually *inside* the deadlock cycle, and how many need to be aborted to break it?</summary>

The cycle is **`T2 -> T3 -> T4 -> T2`** (`T1` and `T5` are merely *blocked behind* the cycle, not part of it). Aborting **just one** thread in the cycle (`T2`, `T3`, or `T4`) breaks the cycle and lets everyone else finish!
</details>

<details class="answer">
<summary>Why is PostgreSQL's `deadlock_timeout = 1s` trick so effective?</summary>

99.99% of lock waits finish in microseconds, so paying zero cycle-detection overhead for short waits makes the common path blazing fast while still resolving genuine deadlocks within a second!
</details>
