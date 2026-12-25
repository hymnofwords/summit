---
id: DB-05.02
title: "Concurrency anomalies explained"
level: L3
hard: false
prereqs: ["DB-05.01"]
cues: ["dirty read", "dirty write", "non-repeatable read", "fuzzy read", "phantom read", "lost update", "read skew", "write skew", "read-modify-write"]
---

Full isolation—pretending only one transaction runs at a time—makes concurrent databases slow if implemented naively. To trade safety for speed knowingly, you must first recognise every way two overlapping transactions can corrupt each other's view or data.

Let `R(x)` denote reading item `x`, and `W(x, v)` denote writing `v` to `x`.

### 1. Dirty read (W-R conflict on uncommitted data)

Transaction $T_1$ updates balance `x` from `100` to `0`, $T_2$ reads `x = 0`, and then $T_1$ **aborts** (restoring `x = 100`). $T_2$ made decisions (e.g., declining a card!) using data that legally never existed.

### 2. Dirty write (W-W conflict on uncommitted data)

$T_1$ updates `listing.owner = Alice` and `listing.price = 10`. $T_2$ concurrently updates `listing.owner = Bob` and `listing.price = 20`. If writes interleave—$T_1$ writes owner, $T_2$ writes owner, $T_2$ writes price, $T_1$ writes price—the row ends up saying **Bob owns it for 10**! Every sensible database forbids dirty writes, even at the lowest isolation level.

### 3. Non-repeatable (fuzzy) read

$T_1$ reads `x = 100`. $T_2$ modifies `x = 200` and commits. $T_1$ reads `x` again inside the *same* transaction and sees `200`. A single report can show inconsistent numbers between its header and its line items!

### 4. Phantom read

$T_1$ runs `SELECT COUNT(*) FROM bookings WHERE room = 5 AND day = 'Mon'` and gets `0`. $T_2$ **inserts** a new booking matching that `WHERE` predicate and commits. $T_1$ re-runs the same query and sees `1`. Notice this is trickier than non-repeatable read because locking *existing* rows cannot lock a row that didn't exist yet!

### 5. Lost update (read-modify-write race)

Two transactions both increment counter `x` (initially `10`):

```text
T1: R(x) -> 10
T2: R(x) -> 10
T1: W(x, 11); COMMIT
T2: W(x, 11); COMMIT   <-- T1's increment is silently erased! Final x = 11, not 12.
```

> [!watch] `READ COMMITTED` does NOT prevent lost updates!
> If your application code does `val = SELECT count; UPDATE count = val + 1;`, `READ COMMITTED` happily commits both writes!
>
> **Fixes:** (1) atomic in-SQL update `UPDATE counters SET n = n + 1 WHERE id = 1` (takes an exclusive row lock automatically), (2) explicit `SELECT ... FOR UPDATE`, (3) optimistic concurrency `UPDATE ... SET n = 11, version = 2 WHERE id = 1 AND version = 1` (check affected rows = 1), or (4) `REPEATABLE READ` (in MVCC engines with first-committer-wins) / `SERIALIZABLE`.

### 6. Read skew (fractured read)

A bank customer has ₹500 in checking (`A`) and ₹500 in savings (`B`). $T_1$ reads `A = 500`. Meanwhile $T_2$ transfers ₹100 from `B` to `A` and commits (`A = 600, B = 400`). Now $T_1$ reads `B = 400` and concludes the customer has only **₹900**! Each individual read was committed, yet the combination never existed at any single point in time. **Snapshot Isolation** eliminates read skew completely.

### 7. Write skew (the sneaky multi-row bug)

Two doctors (Alice and Bob) are on call. The hospital invariant is: **at least one doctor must stay on call.**

```text
Initial state: Alice = on_call, Bob = on_call (count = 2)

T1 (Alice): SELECT COUNT(*) WHERE on_call  --> 2 (>= 2, safe!)
T2 (Bob):   SELECT COUNT(*) WHERE on_call  --> 2 (>= 2, safe!)
T1 (Alice): UPDATE doctors SET on_call = false WHERE name = 'Alice'; COMMIT
T2 (Bob):   UPDATE doctors SET on_call = false WHERE name = 'Bob';   COMMIT

Final state: ZERO doctors on call!
```

Notice that $T_1$ and $T_2$ modified **two different rows**, so neither row locking nor Snapshot Isolation's first-committer-wins check detects a write-write conflict! Only true `SERIALIZABLE` isolation (or explicitly locking the shared parent/guard row with `SELECT ... FOR UPDATE`) stops write skew.

> [!pause] Pause and check
> Why does `UPDATE accounts SET balance = balance - 100 WHERE id = 1 AND balance >= 100` avoid a lost update under `READ COMMITTED`, whereas reading the balance in Python and then issuing `UPDATE accounts SET balance = :new_balance` fails?
> <details class="answer">
> <summary>Reveal answer</summary>
> The atomic `UPDATE` acquires a row-level exclusive lock and, in engines like PostgreSQL, re-evaluates the `WHERE` clause and reads the latest committed `balance` after waiting for any concurrent updater to finish. The two-step Python read-modify-write releases no lock during the read, allowing a second transaction to read the same stale balance and overwrite the first update.
> </details>
