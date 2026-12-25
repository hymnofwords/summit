## The 60-second version

A **transaction** groups one or more reads and writes into a single logical unit that either commits completely or leaves zero trace. **ACID** defines the contract a relational database offers so application code does not have to reimplement crash safety and concurrency bugs by hand.

```sql
BEGIN;
UPDATE accounts SET balance = balance - 100 WHERE id = 1 AND balance >= 100;
UPDATE accounts SET balance = balance + 100 WHERE id = 2;
INSERT INTO ledger (from_id, to_id, amount) VALUES (1, 2, 100);
COMMIT; -- or ROLLBACK if any check fails
```

- **A**tomicity (all-or-nothing), **C**onsistency (invariants preserved), **I**solation (concurrent transactions don't corrupt each other), **D**urability (committed writes survive crashes) ([[DB-05.01]]).
- Weaker isolation exposes real bugs: dirty reads, non-repeatable reads, phantom reads, **lost updates**, and **write skew** ([[DB-05.02]]).
- SQL defines four standard **isolation levels**—`READ UNCOMMITTED`, `READ COMMITTED`, `REPEATABLE READ`, and `SERIALIZABLE`—though real engines (notably PostgreSQL and MySQL InnoDB) interpret them via MVCC snapshots ([[DB-05.03]]).
- **Conflict serializability** is proven by checking that the schedule's **precedence graph** is acyclic (DAG) ([[DB-05.04]]).

## Use this when

**Two or more writes must succeed or fail together** (bank transfer, order + inventory decrement, signup + audit log). Wrap them in `BEGIN ... COMMIT` ([[DB-05.01]]).

**Balances go negative or counters silently drop increments under load.** You have a **lost update** or **read-modify-write** race under `READ COMMITTED`. Use atomic SQL updates (`SET balance = balance - ?`), `SELECT ... FOR UPDATE`, or higher isolation ([[DB-05.02]], [[DB-05.03]]).

**Two doctors both go off call, or two bookings double-book the same slot.** That is **write skew**—a multi-row invariant that Snapshot Isolation (`REPEATABLE READ`) cannot prevent without explicit locking or `SERIALIZABLE` ([[DB-05.02]], [[DB-05.03]]).

**A test asks whether an interleaved schedule is serializable.** Draw the conflict precedence graph and look for cycles ([[DB-05.04]]).

**Not this topic:** *how* databases physically implement ACID using locking (2PL), MVCC, SSI, Write-Ahead Logging (WAL), and ARIES crash recovery belongs in [[DB-06]].

### Half a transfer

A game moves ten coins from Ana, who has thirty, to Bo, who has five. The server stops after writing Ana's new balance of twenty. What totals should players see after recovery?

A complete transfer leaves twenty and fifteen. An abandoned transfer leaves thirty and five. Both add to thirty-five. Putting the two writes in one transaction lets recovery keep or discard them together. Checking the total catches a missing half, though you still need to check who actually received the coins.

## When you're stuck on a problem like this

Diagnose concurrency bugs systematically:

1. **Write down the business invariant** (e.g., `balance >= 0`, `at least 1 doctor on call`, `unique username`).
2. **Trace two overlapping transactions $T_1$ and $T_2$ line by line.** Try interleaving their reads before either writes!
3. **Check whether the conflict is on the same row or across different rows.** Same-row write races are stopped by row locks, atomic updates, or Snapshot Isolation's first-committer-wins rule. Cross-row invariants (**write skew**) require `SERIALIZABLE`, materialised lock rows, or database constraints (`UNIQUE`, `EXCLUDE`).
4. **Always add retry logic** when running at `SERIALIZABLE` (or optimistic concurrency): serialization failures (`SQLSTATE 40001`) are normal and expected!

### Quick anomaly checklist

| anomaly | happens on | plain symptom |
|---|---|---|
| dirty read | uncommitted write | $T_2$ sees $T_1$'s rolled-back change |
| dirty write | overlapping uncommitted writes | partial mix of $T_1$ and $T_2$'s updates |
| non-repeatable read | re-reading same row | row value changes mid-transaction |
| phantom read | re-running same `WHERE` query | new matching row appears mid-transaction |
| lost update | read-modify-write same row | $T_2$ overwrites $T_1$'s increment |
| write skew | disjoint writes sharing a read precondition | invariant breaks across two rows |

## Cheat card

**ANSI SQL Isolation Levels (and real-world caveats):**

| level | dirty read | non-repeatable | phantom | write skew |
|---|---|---|---|---|
| `READ UNCOMMITTED` | possible* | possible | possible | possible |
| `READ COMMITTED` (PG default) | prevented | possible | possible | possible |
| `REPEATABLE READ` (MySQL default) | prevented | prevented | prevented in PG/MySQL MVCC** | **possible in PG!** |
| `SERIALIZABLE` | prevented | prevented | prevented | **prevented** |

*\*PostgreSQL maps `READ UNCOMMITTED` to `READ COMMITTED`. \*\*ANSI spec allows phantoms under `REPEATABLE READ`, whereas snapshot-based engines prevent them for reads while still permitting write skew unless using true `SERIALIZABLE` (SSI).*

**Important defaults:** `READ COMMITTED` is fast but unsafe for naive read-modify-write in app code. Never perform slow HTTP calls or user prompts inside an open database transaction—it holds locks/snapshots open and stalls the entire database!
