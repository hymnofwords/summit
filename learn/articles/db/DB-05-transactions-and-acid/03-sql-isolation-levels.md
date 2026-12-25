---
id: DB-05.03
title: "SQL isolation levels"
level: L3
hard: true
prereqs: ["DB-05.02"]
cues: ["READ UNCOMMITTED", "READ COMMITTED", "REPEATABLE READ", "SERIALIZABLE", "ANSI SQL isolation", "snapshot isolation", "SQLSTATE 40001", "SELECT FOR UPDATE", "retry loop", "lost update"]
---

In 1992, the ANSI SQL standard defined four **isolation levels** from weakest (fastest) to strongest (strictest). Real databases implement them differently—most modern engines use **MVCC (Multi-Version Concurrency Control)** rather than pure locking—so knowing both the standard table *and* actual PostgreSQL/MySQL behaviour is vital.

### The ANSI SQL-92 standard matrix

| isolation level | dirty read | non-repeatable read | phantom read |
|---|---|---|---|
| `READ UNCOMMITTED` | allowed | allowed | allowed |
| `READ COMMITTED` | prevented | allowed | allowed |
| `REPEATABLE READ` | prevented | prevented | allowed |
| `SERIALIZABLE` | prevented | prevented | prevented |

> [!watch] Why the ANSI table is famously incomplete
> In 1995, Berenson et al. (*A Critique of ANSI SQL Isolation Levels*) proved that ANSI SQL-92 failed to define **lost update**, **read skew**, and **write skew**—and failed to capture **Snapshot Isolation**, which prevents phantoms in reads yet still allows write skew!

### How real engines actually behave

| level | PostgreSQL behaviour | MySQL InnoDB behaviour |
|---|---|---|
| `READ UNCOMMITTED` | treated identically to `READ COMMITTED` (never dirty reads!) | allows dirty reads |
| `READ COMMITTED` | **default.** New snapshot at the start of *each statement*. | new consistent read snapshot per statement |
| `REPEATABLE READ` | **Snapshot Isolation.** Snapshot frozen at first query of transaction. Prevents phantoms AND lost updates (aborts 2nd writer on same row). **Still allows write skew!** | **default.** Consistent MVCC snapshot for plain reads; gap/next-key locks for locking reads/writes prevent phantoms; plain reads can still suffer write skew. |
| `SERIALIZABLE` | **Serializable Snapshot Isolation (SSI).** Full serializability with *zero* reader blocking, aborting dangerous rw-antidependency cycles with `40001`. | strict Two-Phase Locking (turns plain `SELECT` into `SELECT ... LOCK IN SHARE MODE`). |

### Setting isolation and handling retries

```sql
BEGIN TRANSACTION ISOLATION LEVEL SERIALIZABLE;
-- ... read precondition, update rows ...
COMMIT;
```

Under `REPEATABLE READ` (PG) or `SERIALIZABLE`, the database is legally allowed to abort a transaction mid-flight or at `COMMIT` with a **serialization failure** (standard `SQLSTATE 40001` in PostgreSQL, deadlock `1213` in MySQL). That is not a crash—it is the database protecting your invariants!

Wrap such transactions in a small bounded retry loop with jittered exponential backoff:

```python
import time, random

def run_serializable(conn, fn, max_retries=5):
    for attempt in range(max_retries):
        try:
            with conn.transaction():          # BEGIN ... COMMIT / ROLLBACK
                conn.execute("SET LOCAL TRANSACTION ISOLATION LEVEL SERIALIZABLE")
                return fn(conn)
        except Exception as exc:
            # Check SQLSTATE == '40001' (serialization_failure)
            if getattr(exc, "sqlstate", None) != "40001" or attempt == max_retries - 1:
                raise
            time.sleep(0.01 * (2 ** attempt) * (0.5 + random.random()))
```

Crucially, `fn(conn)` must be **idempotent** with respect to external side effects (don't charge a credit card inside `fn` before `COMMIT` succeeds!).

### Explicit row-level locking (`SELECT ... FOR UPDATE`)

When you want to stay on `READ COMMITTED` for high throughput while serializing *one specific invariant* (like reserving a ticket or debiting a wallet):

- `SELECT ... FOR UPDATE` locks matching rows exclusively until commit, forcing concurrent contenders on those rows to wait.
- `SELECT ... FOR UPDATE SKIP LOCKED` powers fast SQL **job queues**—workers atomically claim unlocked pending rows without blocking each other!
- `SELECT ... FOR UPDATE NOWAIT` fails immediately instead of waiting if a row is already locked.

Always lock multiple rows in a **consistent global order** (e.g., `ORDER BY id ASC`) to prevent deadlocks ([[DB-06.01]]).

> [!pause] Pause and check
> In PostgreSQL, if two transactions run at `REPEATABLE READ` and both execute `UPDATE accounts SET balance = balance - 10 WHERE id = 1`, what happens?
> <details class="answer">
> <summary>Reveal answer</summary>
> The first transaction locks row `1` and commits. The second transaction waits until the first commits, then notices the row was modified *after* the second transaction's snapshot began and aborts with `ERROR: could not serialize access due to concurrent update` (`SQLSTATE 40001`)—preventing a lost update!
> </details>
