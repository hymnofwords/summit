---
id: DB-06.01
title: "Two-phase locking and deadlocks"
level: L4
hard: true
prereqs: ["DB-05.04"]
cues: ["two-phase locking", "2PL", "strict 2PL", "SS2PL", "shared lock", "exclusive lock", "intention lock", "deadlock", "wait-for graph", "wait-die", "wound-wait", "lock escalation", "predicate lock"]
---

**Two-Phase Locking (2PL)** is the classic pessimistic concurrency protocol: instead of hoping conflicts won't happen, transactions acquire locks *before* touching data.

![Write-Ahead Logging rule flushing sequential log records before dirty data pages, followed by the three ARIES crash-recovery phases: Analysis forward, Redo forward, and Undo backward.](img/overview.svg)

### Lock compatibility and lock granularity

Basic read/write locks come in two modes:
- **Shared (`S`) lock** for reading (compatible with other `S` locks).
- **Exclusive (`X`) lock** for writing (incompatible with both `S` and `X`).

To allow locking an entire table cheaply without inspecting millions of row locks, databases also use **intention locks** (`IS`, `IX`, `SIX`) arranged in a hierarchy (Database $\to$ Table $\to$ Page $\to$ Row). Before taking a row `X` lock, a transaction acquires `IX` on the table—so a full-table `S` lock immediately sees the conflict in $O(1)$.

### Plain 2PL versus Strict 2PL

Plain **2PL** splits every transaction's lifetime into two phases:
1. **Growing phase:** may acquire locks, **cannot** release any lock.
2. **Shrinking phase:** may release locks, **cannot** acquire any new lock.

**Theorem:** every schedule permitted by 2PL is **conflict serializable** (the precedence graph mirrors the order of each transaction's *lock point*—the moment it holds all its locks—so cycles are impossible).

However, plain 2PL still permits **cascading aborts** if $T_2$ reads data released early by an uncommitted $T_1$ that later rolls back. **Strict 2PL** (and **Strong Strict 2PL / SS2PL**) fixes this simply:
- **Hold all exclusive (`X`) locks** (in SS2PL, *all* `S` and `X` locks) **until `COMMIT` or `ABORT`**.

Because nothing is overwritten or exposed until commit, Strict 2PL guarantees **conflict serializable, recoverable, cascadeless, AND strict** schedules!

### Handling phantoms: predicate and gap locks

Row locks only protect rows that *already exist*. To stop phantom inserts under 2PL, InnoDB uses **next-key locks** (locking both an index record and the gap right before it) so a concurrent `INSERT` into that scanned key range blocks until commit.

### Deadlocks: detection versus prevention

Two-phase locking cannot prevent cycles in waiting: $T_1$ holds lock A and waits for lock B; $T_2$ holds lock B and waits for lock A. Neither can ever proceed—a **deadlock**.

Databases handle deadlocks in two ways:

1. **Detection + Victim Abort (most common):** a background detector builds the **wait-for graph** (edge $T_i \to T_j$ if $T_i$ is waiting for a lock held by $T_j$). Periodically check for cycles; when found, abort one victim transaction (usually the youngest or one with the least undo work) and release its locks.
2. **Prevention using timestamps** (older transaction = smaller timestamp `TS`):
   - **Wait-Die** (non-preemptive): if older requests lock held by younger, **older waits**; if younger requests lock held by older, **younger aborts ("dies")**.
   - **Wound-Wait** (preemptive): if older requests lock held by younger, **older aborts ("wounds") younger**; if younger requests lock held by older, **younger waits**.

> [!why] Why your app should still prevent deadlocks
> Imposing a **strict global lock order** in application code—for example, when transferring between accounts `a` and `b`, always lock `MIN(a, b)` first and `MAX(a, b)` second—makes wait-for cycles mathematically impossible!

> [!pause] Pause and check
> Why does Wound-Wait avoid starvation when an aborted transaction restarts?
> <details class="answer">
> <summary>Reveal answer</summary>
> When an aborted transaction restarts, it keeps its **original** timestamp. Eventually it becomes the *oldest* transaction in the system, so it can wound younger holders and is never killed by newer arrivals—guaranteeing completion.
> </details>
