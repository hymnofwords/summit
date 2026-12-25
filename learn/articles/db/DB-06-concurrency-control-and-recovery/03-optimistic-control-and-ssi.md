---
id: DB-06.03
title: "Optimistic control and SSI"
level: L5
hard: true
prereqs: ["DB-06.02"]
cues: ["optimistic concurrency control", "OCC", "validation phase", "SSI", "serializable snapshot isolation", "SIRead lock", "rw-antidependency", "dangerous structure", "SQLSTATE 40001", "false positive abort"]
---

Locking (2PL) pays lock-overhead on *every* read and stalls writers even when conflicts are rare. **Optimistic Concurrency Control (OCC)** and **Serializable Snapshot Isolation (SSI)** invert that bet: let transactions run unimpeded, and detect serializability violations only when they actually appear.

### Optimistic Concurrency Control (OCC)

Kung and Robinson (1981) split every transaction into three phases:
1. **Read phase:** read from the database freely and buffer *all* writes in a private local workspace (touching zero shared data!).
2. **Validation phase (at commit):** check whether any concurrently committing transaction wrote to any item inside this transaction's **read set** (and sometimes write set).
   - If validation fails $\implies$ discard the private workspace and **abort/retry**.
   - If validation succeeds $\implies$ proceed to write phase.
3. **Write phase:** atomically publish buffered writes to the database.

**Where OCC shines:** low-contention workloads, read-heavy apps, or distributed engines where holding network locks is too costly (also widely used at the app level via `version` columns: `UPDATE ... SET val = ?, version = version + 1 WHERE id = ? AND version = ?`).
**Where OCC struggles:** **hotspots** (e.g., incrementing one global counter under 100 concurrent clients) cause repeated wasted work and retry storms.

### Serializable Snapshot Isolation (SSI)

Snapshot Isolation (SI) is almost serializable—it prevents dirty reads, dirty writes, read skew, phantoms, and lost updates. In 2008, Cahill, Röhm, and Fekete proved a landmark theorem characterizing *every* non-serializable anomaly possible under Snapshot Isolation!

> [!why] The dangerous structure theorem (Fekete / Cahill)
> Under Snapshot Isolation, **every non-serializable execution contains a "dangerous structure"**: two **consecutive rw-antidependency edges** involving three transactions (or two in a 2-cycle):
>
> $$T_1 \xrightarrow{\text{rw}} T_2 \xrightarrow{\text{rw}} T_3$$
>
> where $T_3$ commits **first**! (Here $T_i \xrightarrow{\text{rw}} T_j$ means $T_i$ read a version of some row/predicate that $T_j$ later overwrote/inserted concurrently.)

Think back to the two-doctor write skew bug (`T1` and `T2`):
- `T1` read Bob (`on_call`), which `T2` later updated $\implies$ `T1 -rw-> T2`.
- `T2` read Alice (`on_call`), which `T1` later updated $\implies$ `T2 -rw-> T1`.
- That matches the pattern `T1 -rw-> T2 -rw-> T1`!

### How PostgreSQL implements SSI

PostgreSQL adds **SIRead (predicate) locks** on top of normal MVCC:
- SIRead locks **never block any transaction**—they are pure lightweight bookkeeping notes recording "which transaction read which row/page/index range".
- Whenever a writer modifies a tuple, it checks matching SIRead locks to record incoming/outgoing `rw` flags (`inConflict`, `outConflict`) on active and recently committed transactions.
- When **both** an incoming `rw` edge and an outgoing `rw` edge meet at the same pivot transaction $T_2$ (and $T_3$ has committed), PostgreSQL immediately aborts one transaction with `SQLSTATE 40001`!

### Trade-offs and practical caveats

- **Zero reader blocking:** reads remain nearly as fast as `REPEATABLE READ`.
- **Possible false positives:** checking only for two *consecutive* `rw` edges (rather than full cycle detection) is conservative—it occasionally aborts a schedule that would actually have been serializable, trading rare retries for tiny $O(1)$ bookkeeping overhead.
- **Lock promotion:** if a single transaction scans millions of rows, SIRead row locks promote to page or relation-level locks, increasing false-positive aborts on unrelated rows. Keep SSI transactions small and indexed!

> [!pause] Pause and check
> Why do SIRead locks in PostgreSQL's SSI *never* cause deadlocks?
> <details class="answer">
> <summary>Reveal answer</summary>
> Because SIRead locks are purely **non-blocking metadata**—no transaction ever waits to acquire an SIRead lock. Without waiting, wait-for cycles involving SIRead locks cannot form. (Conflicts are resolved by immediate abort rather than blocking.)
> </details>
