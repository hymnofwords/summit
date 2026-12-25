# Lab · Against a frozen market (Project P10: Electronic desk)

### Fixed event tape (`ORD-1` already resting; Case A cap breach vs Case B valid late fill)

| Seq | Event | Details |
|---:|---|---|
| 1001 | Snapshot | `bid 99.95 × 700` with our `ORD-1` (`Buy 100 @ 99.95`) already resting (`ahead = 200`, `ours = 100`, `behind = 400`); `ask 100.05 × 400` |
| 1002 | Resting cancel | 150 cancelled at 99.95 (other participants) |
| 1003 | Market sell | 180 hits 99.95 |
| 1004 | Quote update | `mid` shifts to 99.90 |
| 1005 | Heartbeat | Sequence check marker (used in gap injection below) |
| 1006a | **Case A · Breach attempt** | Without cancelling `ORD-1` working shares (`30` filled + `70` working under proportional), try sending `ORD-2` (`Buy 100 @ 99.85`). Potential inventory = `200 > 120` cap (and even cancelling `70` first leaves `130 > 120`). Risk gate MUST **block** `ORD-2`. |
| 1006b | **Case B · Valid tape** | After `ORD-1`'s remaining `70` is confirmed cancelled (`0` working, `30` filled), send valid `ORD-2` (`Buy 80 @ 99.85`). Potential inventory = `30 + 80 = 110 ≤ 120` cap → allowed. |
| 1007 | Cancel request | Cancel sent for `ORD-2` (Case B) |
| 1008 | Late fill + cancel confirm | `FILL-7`: `ORD-2` fills `40 @ 99.85` while cancel is pending; remaining `40` confirmed cancelled |
| 1009 | Restart duplicate | Duplicate `FILL-7` (`40 @ 99.85`) arrives after process restart |
| 1010 | Window mark | End-of-window `mid = 99.90` |

### Part 1 · Queue rules on the identical event stream

1. Compute fills for `ORD-1` and markout at 99.90 under:
   - **Pessimistic** (all 150 cancels come from behind first);
   - **Proportional** (cancels split in proportion to `ahead / (ahead + behind)`);
   - **Optimistic** (all 150 cancels come from ahead first).
   Confirm `pessimistic ≤ proportional ≤ optimistic`, confirm identical fills on rerun, and state why queue rules must be compared on the **same order stream**.

### Part 2 · Failure injection & reconciliation

2. **Missing message:** Drop sequence **1005** (1004 → 1006). Show your gap detector flags 1005, halts quoting, and requests a fresh snapshot.
3. **Case A (cap breach) vs Case B (valid late fill + duplicate restart):** Verify Case A blocks `ORD-2` (`Buy 100`) at seq 1006a. On valid Case B (`ORD-2` `Buy 80` after `ORD-1` remaining 70 cancelled), replay events 1008–1009 and report `filled`, `cancelled`, `working`, and the final proportional total inventory (comparing deduplicated vs double-booked).

### Part 3 · Separate policy vs latency comparison

Hold the quote policy **fixed**:
`bid = mid − 0.05 − 0.01 × inv`, `ask = mid + 0.05 − 0.01 × inv`, `inv_limit = 120` (including in-flight orders).

4. Under an M/M/1 queue with service rate **μ = 10,000 msg/s** (service time `1/μ = 0.1 ms`), compute BOTH **mean total time in system** `1000 / (μ − λ)` ms AND **mean queue-only wait** `1000 / (μ − λ) − 1000 / μ` ms at arrival rates **5,000**, **9,500**, and **9,900 msg/s**. Explain why changing spread width at the same time as latency breaks attribution.
5. Check the 120 inventory cap in Case A under both proportional (`30 filled + 70 working + 100 new`) and optimistic (`100 filled + 100 new`).

### Part 4 · Failure case

6. List what breaks if: (a) duplicate `FILL-7` is booked twice; (b) in-flight orders are omitted from the inventory cap; (c) cancel patterns spike without monitoring for quote stuffing / abuse.

### Part 5 · Fresh variation (unanswered)

Do **not** look for an answer key for Part 5:

7. New tape: `ahead = 250`, `behind = 250`, resting cancel 100, market sell 210, missing sequence **2004**, and a **50% partial hedge** on any filled quantity. Compute all three queue fills, the gap action, and the net unhedged inventory.

### Empty-folder rerun & hand-in checklist

- [ ] Copy your own script and fixed inputs into an empty folder, run it from scratch, and confirm every number matches your first run.
- [ ] Confirm `pessimistic ≤ proportional ≤ optimistic` on the identical stream, gap 1005 caught, duplicate `FILL-7` ignored.
- [ ] Policy and latency separated; both total system time and queue-only wait reported; inventory cap includes filled + working + new.
- [ ] Unanswered Part 5 and cancel-pattern review completed.
