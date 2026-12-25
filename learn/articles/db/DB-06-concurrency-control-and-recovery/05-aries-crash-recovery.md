---
id: DB-06.05
title: "ARIES crash recovery"
level: L5
hard: true
prereqs: ["DB-06.04"]
cues: ["ARIES", "analysis pass", "redo pass", "undo pass", "repeating history", "CLR", "compensation log record", "undoNextLSN", "recLSN", "pageLSN", "ATT", "DPT", "crash during recovery"]
---

**ARIES** (*Algorithms for Recovery and Isolation Exploiting Semantics*, Mohan et al., 1992) is the foundational crash-recovery algorithm behind DB2, SQL Server, InnoDB, and (in spirit) PostgreSQL. Its brilliance lies in handling **arbitrary crashes—including crashing repeatedly in the middle of recovery itself**!

### Data structures tracked by ARIES

Two small tables live in RAM during normal operation and are reconstructed during recovery:
- **ATT (Active Transaction Table):** lists every currently active transaction, its status (`running` / `committing`), and `lastLSN` (the newest log record it wrote).
- **DPT (Dirty Page Table):** lists every dirty page in the buffer pool alongside **`recLSN`**—the LSN of the *oldest* log record that first dirtied that page since it was last flushed to disk.

Every log record belonging to a transaction is linked backward by **`prevLSN`**.

### The three passes after a crash

ARIES starts from the **master record** on disk, locates the last completed `BEGIN_CHECKPOINT` record, and runs three passes:

#### Pass 1: Analysis (scan FORWARD from checkpoint to end of log)
Goal: figure out *which pages might be dirty* and *which transactions were losers* (uncommitted at crash time).
- Seed ATT and DPT from the checkpoint record.
- For every subsequent log record:
  - Add new transactions to ATT; update `ATT[tx].lastLSN = record.LSN`.
  - On `END` record, remove `tx` from ATT (finished completely).
  - On `UPDATE`/`CLR` touching page `P`: if `P` is not yet in DPT, add `(P, recLSN = record.LSN)`.
- When the scan hits the end of the log, every transaction remaining in ATT with status `running` is a **loser** that must be undone!

#### Pass 2: Redo (scan FORWARD from smallest `recLSN` in DPT — "repeating history")
Goal: reconstruct the **exact physical state** of the database at the moment of the crash—including actions of **aborted and loser transactions**!

For each `UPDATE` or `CLR` log record touching page `P`, we **skip** redoing it only if at least one of three checks proves it is already on disk:
1. `P` is **not** in DPT (never dirty since checkpoint).
2. `P` is in DPT, but `record.LSN < DPT[P].recLSN` (already flushed before this update).
3. Fetch `P` from disk: **`P.pageLSN >= record.LSN`** (already applied to `P`—makes Redo strictly **idempotent**!).

Otherwise, reapply the redo action and set `P.pageLSN = record.LSN`.

#### Pass 3: Undo (scan BACKWARD across loser transactions)
Goal: completely revert every uncommitted loser transaction in reverse LSN order.

Use a max-heap priority queue initialized with `ATT[tx].lastLSN` for every loser transaction. Repeatedly pop the largest `LSN`:
- If the record is an **`UPDATE`**:
  1. Undo its effect on the data page.
  2. **Write a Compensation Log Record (CLR)** describing the undo action, setting **`CLR.undoNextLSN = record.prevLSN`**!
  3. Push `record.prevLSN` (if non-null) into the priority queue; if null, write an `END` record for that transaction.
- If the record is a **`CLR`** (from an earlier abort or interrupted recovery!):
  - **Do NOT undo the CLR!** Simply jump straight to **`CLR.undoNextLSN`**!

> [!why] Why CLRs + "repeating history" make ARIES invincible
> Suppose the power fails again halfway through Undo. On the second restart, Redo replays the original updates *and* the CLRs already written (bringing the page right back to where the first recovery paused). Then Undo walks backward, sees each CLR, and **skips straight past already-undone steps** via `undoNextLSN`! Recovery never gets stuck in an undo-of-an-undo loop.

### Extra safety: torn pages

Because an 8–16 KiB database page spans multiple 512 B/4 KiB disk sectors, a power cut mid-write can produce a half-old, half-new **torn page**. Databases defend against this with:
- **Full-page writes (PostgreSQL):** log the entire page image the first time it is dirtied after each checkpoint.
- **Doublewrite buffer (MySQL InnoDB):** write dirty pages sequentially to a staging area first, `fsync`, then write to their real home.

> [!pause] Pause and check
> Why does ARIES Redo replay updates belonging to transactions that crashed before committing (loser transactions), only to undo them seconds later in Pass 3?
> <details class="answer">
> <summary>Reveal answer</summary>
> Repeating history ensures every physical page reaches the exact state corresponding to the end of the log, making **physiological logging** (byte-level changes within a known page structure, e.g., B+tree splits) safe to undo cleanly and keeping CLRs strictly redo-only so repeated crashes during recovery cannot leave inconsistent page states.
> </details>
