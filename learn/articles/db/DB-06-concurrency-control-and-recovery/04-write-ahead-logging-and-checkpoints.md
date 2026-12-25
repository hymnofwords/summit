---
id: DB-06.04
title: "Write-ahead logging and checkpoints"
level: L4
hard: false
prereqs: ["DB-06.02", "OS-01"]
cues: ["WAL", "write-ahead logging", "LSN", "log sequence number", "STEAL", "NO-FORCE", "fuzzy checkpoint", "fsync", "group commit", "redo log", "undo log", "shadow paging"]
---

If a database server loses power right now, RAM vanishes instantly while disk holds an unpredictable mix of old and new pages. **Write-Ahead Logging (WAL)** guarantees both **Atomicity** and **Durability** without forcing slow random disk writes on every `COMMIT`.

### Why STEAL + NO-FORCE wins

A buffer pool manager makes two independent policy choices:

| policy axis | option A | option B |
|---|---|---|
| May an **uncommitted** dirty page be flushed to disk? | **NO-STEAL** (pin in RAM) | **STEAL** (flush freely if RAM is tight) |
| Must all **committed** dirty pages be flushed at `COMMIT`? | **FORCE** (slow random I/O!) | **NO-FORCE** (keep in RAM; flush lazily) |

- **NO-STEAL + FORCE** would make crash recovery trivial—but fails when a transaction exceeds RAM, and turns every `COMMIT` into dozens of slow random page writes!
- Real DBMSs choose **STEAL + NO-FORCE** for maximum speed and unlimited transaction size. The price is two recovery capabilities:
  - **STEAL** requires **UNDO** (rolling back dirty uncommitted pages that hit disk before a crash).
  - **NO-FORCE** requires **REDO** (reapplying committed changes whose dirty data pages were still only in RAM when power died).

### The Write-Ahead Logging (WAL) protocol

Instead of flushing scattered 8 KiB data pages on commit, the database **appends compact, sequential log records** to an append-only log file on disk. Every log record gets a monotonically increasing **Log Sequence Number (LSN)**, and every data page records `pageLSN` (the LSN of the last log record applied to it).

Each update log record contains `(LSN, prevLSN, txID, type, pageID, before_image/UNDO, after_image/REDO)`.

> [!why] The two unbreakable WAL rules
> 1. **Durability / REDO rule:** On `COMMIT`, append a `COMMIT` log record and call **`fsync()`** on the log *before* returning success to the client. Dirty data pages can stay safely in RAM and flush later.
> 2. **Atomicity / UNDO rule:** Before flushing *any* dirty data page `P` to disk, ensure the WAL has been flushed at least up to **`P.pageLSN`** (`flushedLSN >= P.pageLSN`). That way, if we crash after writing `P`, the UNDO info is already safely on disk!

To amortize the latency of `fsync()` (~0.1–2 ms on SSDs), databases use **group commit**: batching commit records from dozens of concurrent transactions into a single `fsync()` call, jumping throughput from hundreds to tens of thousands of commits per second!

### Checkpoints: bounding recovery time

Without checkpoints, crash recovery would have to replay the entire WAL since the day the database was born. A **checkpoint** records a safe starting point so older log entries can be archived or truncated.

- **Naive (sharp) checkpoint:** freeze all writes, flush all dirty pages, record checkpoint. Causes awful latency pauses.
- **Fuzzy checkpoint (used in ARIES / PostgreSQL):** allow normal transactions to keep running! Write `BEGIN_CHECKPOINT`, snapshot two tiny in-memory tables—the **Active Transaction Table (ATT)** and the **Dirty Page Table (DPT)**—and write `END_CHECKPOINT` (plus update a fixed master record on disk pointing to the latest completed checkpoint's LSN).

*(Note: some engines like SQLite also support **shadow paging / rollback journals**, copying untouched pages before modifying them—simpler for embedded single-writer files, while WAL scales far better for concurrent servers.)*

> [!pause] Pause and check
> Suppose a database crashes after a transaction flushed its dirty page to disk, *before* the transaction called `COMMIT`. Which recovery mechanism fixes that page, and which WAL rule guaranteed the needed information survived the crash?
> <details class="answer">
> <summary>Reveal answer</summary>
> **UNDO** restores the page to its pre-transaction state. It succeeds because the **UNDO WAL rule** required flushing the log record containing the before-image (`flushedLSN >= pageLSN`) *before* allowing the dirty page onto disk.
> </details>
