## The 60-second version

Transactions look effortless from SQL because two deep subsystems work underneath: **concurrency control** lets thousands of transactions run simultaneously without corrupting state, and **crash recovery** restores a consistent database after a sudden power loss.

```text
Concurrency Control:
  Pessimistic (2PL / Strict 2PL)  -> lock before reading/writing; readers block writers
  MVCC (Snapshot Isolation)       -> keep row versions; readers never block writers
  Optimistic / SSI                -> run freely, validate/track rw-edges, abort conflicts

Crash Recovery (STEAL + NO-FORCE + WAL + ARIES):
  1. Analysis -> scan forward from checkpoint: rebuild ATT (active txns) & DPT (dirty pages)
  2. Redo     -> replay forward from min recLSN (repeating history!)
  3. Undo     -> walk backward undoing losers, logging CLRs so re-crashes are idempotent
```

- **Strict 2PL** guarantees conflict serializability and strictness, plus needs deadlock detection (wait-for graph) or prevention (`wait-die` / `wound-wait`) ([[DB-06.01]]).
- **MVCC** gives every reader a consistent snapshot without read locks, shifting work to version garbage collection (`VACUUM` / purge) ([[DB-06.02]]).
- **OCC** validates read/write sets at commit; **SSI** upgrades Snapshot Isolation to full serializability by aborting consecutive rw-antidependency edges (`T1 -rw-> T2 -rw-> T3`) ([[DB-06.03]]).
- **Write-Ahead Logging (WAL)** flushes sequential log records to disk before dirty data pages (enabling fast `STEAL / NO-FORCE` buffering) ([[DB-06.04]]).
- **ARIES** recovers crashes cleanly in three passes—Analysis, Redo, Undo—using LSNs and Compensation Log Records (CLRs) ([[DB-06.05]]).

## Use this when

**Two queries deadlock periodically in production.** Check lock ordering across transactions, shorten transaction duration, and add retry logic ([[DB-06.01]]).

**PostgreSQL tables bloat or `autovacuum` falls behind.** Long-running transactions or idle-in-transaction sessions pin old MVCC snapshots and block dead-tuple cleanup ([[DB-06.02]]).

**You need full `SERIALIZABLE` isolation without readers blocking writers.** Use PostgreSQL's SSI and watch for `SQLSTATE 40001` retries under high contention ([[DB-06.03]]).

**Designing a storage engine, journaled file system, or replicated log.** WAL, `fsync` ordering, fuzzy checkpoints, and ARIES undo/redo invariants are the gold-standard blueprint ([[DB-06.04]], [[DB-06.05]]).

**Not this topic:** choosing ANSI isolation levels in application SQL and identifying anomalies like write skew live in [[DB-05]].

### Two people edit one score

Two sessions read a score of 10. One adds two and saves 12. The other adds five to its earlier copy and saves 15. Why is the final score two points short?

Both calculations started from 10. A serial run would start the second calculation at 12 and end at 17. A version check can detect that the second writer used an old copy. It can then reread 12 and repeat the addition. Retrying the old write of 15 would lose the points again.

## When you're stuck on a problem like this

Separate **concurrency** questions from **recovery** questions:

1. **Deadlocks?** Draw a wait-for graph (`Ti -> Tj` means `Ti` waits on a lock held by `Tj`). A cycle is a deadlock; fix by imposing a global lock acquisition order ([[DB-06.01]]).
2. **Stale reads or invisible bloat?** Trace transaction snapshot IDs (`xmin`/`xmax` or version chain timestamps) ([[DB-06.02]]).
3. **Why did a commit vanish after a crash?** Check the WAL rule: was the commit log record flushed with `fsync` *before* replying success? ([[DB-06.04]]).
4. **Why does ARIES Redo replay even *aborted* transactions?** "Repeating history" brings every page to its exact pre-crash physical state so Undo can apply cleanly using CLRs without double-undoing during a crash-during-recovery ([[DB-06.05]]).

## Cheat card

| scheme | readers block writers? | prevents write skew? | abort rate under contention |
|---|---|---|---|
| Strict 2PL | yes | yes (with gap/predicate locks) | deadlocks possible |
| MVCC Snapshot Isolation | **no** | no | low (ww-conflicts only) |
| OCC | no | yes | high under hotspots |
| SSI (PG `SERIALIZABLE`) | **no** | **yes** | modest (false positives possible) |

**Buffer manager policies & recovery needs:**
- **STEAL** (may flush uncommitted pages early) $\implies$ requires **UNDO** log.
- **NO-FORCE** (need not flush dirty data pages at commit) $\implies$ requires **REDO** log.
- Real DBMSs use **STEAL + NO-FORCE** because it maximizes throughput—paid for by WAL + ARIES.

**WAL Golden Rule:** Log record describing a change **must reach durable storage (`fsync`) before** either (a) the dirty data page is written to disk, or (b) `COMMIT` returns success to the client.
