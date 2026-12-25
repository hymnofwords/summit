---
id: DB-05.01
title: "Why transactions exist and ACID"
level: L2
hard: false
prereqs: ["DB-01"]
cues: ["ACID", "atomicity", "consistency", "isolation", "durability", "BEGIN", "COMMIT", "ROLLBACK", "SAVEPOINT", "autocommit", "crash halfway"]
---

> [!story] The disappearing hundred rupees
> Transferring money from account A to account B takes two steps: subtract 100 from A, then add 100 to B. Without a transaction, a power cut, network drop, or divide-by-zero error between step 1 and step 2 leaves A short by 100 and B unchanged—money vanishes into thin air. Meanwhile, a second user checking the bank's total balance between the two steps sees the bank missing 100 rupees.

A **transaction** is the database's promise to turn a multi-statement sequence into an indivisible logical action. Every statement runs in one of three states: **active**, **committed** (permanent), or **aborted / rolled back** (completely undone). Note that most SQL clients enable **autocommit** by default, wrapping each individual statement in its own implicit single-statement transaction unless you explicitly call `BEGIN` (or `START TRANSACTION`).

![Transaction lifecycle from BEGIN through ACTIVE reads and writes to COMMIT (visible and durable) or ROLLBACK (fully undone), alongside the four ACID guarantees.](img/overview.svg)

### The four pillars of ACID

| letter | property | what it promises | who mainly enforces it |
|---|---|---|---|
| **A** | **Atomicity** | All operations of the transaction succeed, or *none* leave any visible effect (no half-finished writes). | Undo log / WAL / MVCC abort |
| **C** | **Consistency** | Every valid transaction takes the database from one invariant-satisfying state to another. | Constraints (`UNIQUE`, `CHECK`, FK) **AND** application logic |
| **I** | **Isolation** | Concurrent transactions execute as if they did not interfere with one another (degree depends on isolation level). | Locks (2PL) / MVCC / SSI |
| **D** | **Durability** | Once `COMMIT` returns success, the changes survive crashes, kills, and power loss. | WAL `fsync` to non-volatile storage |

> [!why] Why "C" is the odd one out
> Atomicity, Isolation, and Durability are **database engine guarantees** about how operations execute and survive crashes. **Consistency** is primarily an **application-level invariant** (such as "sum of debits equals sum of credits"). The database can check declared constraints (`NOT NULL`, `FOREIGN KEY`, `CHECK`, `UNIQUE`), and it helps protect invariants using Atomicity and Isolation—but if your code writes a buggy transfer that subtracts 100 and adds 200, ACID will faithfully commit your bug!

### Savepoints: partial rollbacks inside a transaction

Sometimes a transaction wants to recover from a *single* failing sub-step without discarding earlier work. SQL provides **savepoints**:

```sql
BEGIN;
INSERT INTO orders (customer_id, total) VALUES (7, 500);
SAVEPOINT after_order;

INSERT INTO coupons_used (order_id, code) VALUES (101, 'EXPIRED');
-- Suppose that fails a CHECK or FK constraint:
ROLLBACK TO SAVEPOINT after_order;

-- Order insert is still alive!
COMMIT;
```

### What NOT to put inside a transaction

Open transactions consume locks, hold back MVCC garbage collection (`VACUUM` in PostgreSQL), and pin database connections from the pool. **Never** keep a transaction open while:
- Calling an external HTTP payment gateway or sending an email.
- Waiting for user input.
- Processing huge batch loops (chunk large backfills into batches of 500–5,000 rows).

Instead, compute external side effects outside the transaction, or use the **transactional outbox pattern**: write an event row into an `outbox` table inside the same local transaction, and let a background worker publish it reliably.

> [!pause] Pause and check
> Suppose a database skips `fsync()` on `COMMIT` to go 10× faster. Which ACID property breaks, and does Atomicity still hold?
> <details class="answer">
> <summary>Reveal answer</summary>
> **Durability** breaks: a committed transaction living only in OS page cache can vanish on a sudden power loss. Atomicity still holds *if* the WAL ensures that partial uncommitted modifications are never flushed without being rolled back (all-or-nothing still holds: the lost transaction simply vanishes as if it had never committed).
> </details>
