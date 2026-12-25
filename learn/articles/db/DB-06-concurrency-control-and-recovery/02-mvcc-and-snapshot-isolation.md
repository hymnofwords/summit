---
id: DB-06.02
title: "MVCC and snapshot isolation"
level: L4
hard: true
prereqs: ["DB-06.01"]
cues: ["MVCC", "multi-version concurrency control", "snapshot isolation", "readers never block writers", "xmin", "xmax", "version chain", "undo log", "VACUUM", "garbage collection", "first-committer-wins", "wraparound"]
---

Under Strict 2PL, a long analytical report holding shared locks stalls every writer, and every writer stalls readers. **Multi-Version Concurrency Control (MVCC)** eliminates that battle with a simple principle: **never overwrite a row in place—keep multiple timestamped versions of it**.

> [!picture] Readers read history; writers append the future
> When transaction $T$ starts, it receives a logical snapshot (the set of transactions already committed). It reads the newest committed version of each row *from its snapshot*. **Readers never block writers, and writers never block readers!**

### Two major physical storage designs

| design | example engines | where old versions live | read cost | update cost |
|---|---|---|---|---|
| **Append-only tuple storage** | PostgreSQL | directly inside the heap table pages | fast for recent versions; `VACUUM` cleans dead tuples | appends a new row + updates indexes (unless HOT) |
| **Delta / Undo-log storage** | MySQL InnoDB, Oracle | main table holds **latest** version; older versions linked backward in **undo log** | fast for latest; older reads walk undo chain | updates in place + writes undo delta |

In **PostgreSQL**, every row tuple carries two hidden transaction-ID headers:
- `xmin`: the transaction ID that created this version.
- `xmax`: `0` if still live, or the transaction ID that deleted/updated (superseded) this version.

When `UPDATE users SET name = 'Mira' WHERE id = 1` runs, PostgreSQL marks the old tuple's `xmax = cur_tx` and inserts a brand-new tuple with `xmin = cur_tx, xmax = 0`. Both rows sit in the heap briefly so concurrent older snapshots still see the old name, while newer snapshots see `'Mira'`.

### How Snapshot Isolation checks write-write conflicts

Under **Snapshot Isolation**, two concurrent writers modifying the **same row** cannot both commit (**first-committer-wins** / first-updater-wins):
- When $T_1$ updates row `r` and commits, `r`'s latest committed version is now newer than $T_2$'s snapshot.
- When $T_2$ tries to update `r`, the engine detects the concurrent modification and aborts $T_2$ (preventing lost updates!).
- However, if $T_1$ updates row `r1` and $T_2$ updates row `r2`, both succeed—which is why plain Snapshot Isolation still allows **write skew** ([[DB-05.02]]).

### Garbage collection (VACUUM) and operational pitfalls

Keeping dead versions forever would explode disk usage and slow scans. Background workers reclaim obsolete tuples older than the **oldest active snapshot** (`autovacuum` in PostgreSQL, the purge thread in InnoDB):

- **Long-running transactions stall cleanup:** one forgotten `psql` session left `idle in transaction` for hours freezes the cleanup horizon, causing rapid **table bloat** and slowing *every* query on the server!
- **Transaction ID wraparound (PostgreSQL):** 32-bit transaction IDs cycle every ~4 billion transactions (~2 billion in the future/past). `VACUUM FREEZE` marks ancient rows permanently visible so IDs stay safely ordered; ignoring autovacuum warnings can eventually force PostgreSQL into read-only emergency mode.
- **Secondary index maintenance:** PostgreSQL's append-only design uses **HOT (Heap-Only Tuple)** updates when the modified column isn't indexed *and* the new tuple fits on the same 8 KiB page—leaving a forward chain so indexes don't need updating!

> [!pause] Pause and check
> Why does updating one non-indexed column on a 100-million-row PostgreSQL table with 10 indexes benefit from setting `fillfactor = 80` on the heap table?
> <details class="answer">
> <summary>Reveal answer</summary>
> Leaving 20% free space on each heap page lets PostgreSQL place the new MVCC row version on the **same page**, enabling a **HOT (Heap-Only Tuple)** update—avoiding inserting 10 new pointers into all 10 indexes and drastically reducing write amplification and bloat!
> </details>
