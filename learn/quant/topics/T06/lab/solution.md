# Lab solution

### Part 1 · Queue rules on the identical event stream (`ORD-1` already resting, `Buy 100 @ 99.95`)

| Rule | Effective queue ahead | Fill | Markout @ `99.90` |
|---|---:|---:|---:|
| Pessimistic | `200` (all `150` behind) | **0** | `0.00` |
| Proportional | `200 − 150 × (200/600) = 150` | **30** | `−1.50` |
| Optimistic | `200 − 150 = 50` | **100** | `−5.00` |

`0 ≤ 30 ≤ 100`, and reruns produce identical fills. Comparing queue rules requires feeding the **same order stream**; changing order timing or size mixes queue assumptions with strategy differences.

### Part 2 · Failure injection & reconciliation

- **Missing sequence:** Dropping `1005` (`1004 → 1006`) is flagged immediately as `missing = [1005]`. Action: halt quoting and resync from a fresh snapshot before resuming.
- **Case A (deliberate cap breach):** Under proportional (`30 filled + 70 working`), sending `ORD-2` (`Buy 100`) yields `200 > 120` cap (even cancelling `70` first leaves `130 > 120`). Under optimistic (`100 filled`), sending `ORD-2` (`Buy 100`) also yields `200 > 120`. The risk gate **blocks** `ORD-2`; a blocked order never fills.
- **Case B (valid late fill & duplicate restart):** After `ORD-1`'s remaining `70` is confirmed cancelled (`0` working, `30` filled), `ORD-2` (`Buy 80`) yields `30 + 80 = 110 ≤ 120` → allowed. Replay of events 1008–1009 gives `filled = 40`, `cancelled = 40`, `working = 0`, `ignored_dups = ['FILL-7']`.
- **Proportional total inventory:** Deduplicated **`30 + 40 = 70`** (vs buggy double-booked **`110`**).

### Part 3 · Policy fixed, latency varied (M/M/1 service rate `μ = 10,000` msg/s, service `1/μ = 0.1` ms)

| Arrival rate `λ` (`msg/s`) | Total time in system `1/(μ − λ)` (`ms`) | Queue-only wait `1/(μ − λ) − 1/μ` (`ms`) | Note |
|---:|---:|---:|---|
| 5,000 | **0.2** | **0.1** | headroom available |
| 9,500 | **2.0** | **1.9** | utilisation hits 95% |
| 9,900 | **10.0** | **9.9** | near saturation |

Keep spread policy fixed when testing latency so effects stay attributable.

### Part 4 · Failure cases

- Double-booking `FILL-7` creates `40` phantom shares (`110` vs `70`), distorting skew and markout.
- Omitting working/in-flight orders lets exposure hit `200` against a `120` limit.
- High cancel-to-fill ratios without review can resemble abusive layering or quote stuffing; track and justify every cancel burst.

Part 5 is left open for your own work.
