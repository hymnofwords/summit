# Lab solution

### Study 1 · Rehearsal example (KITE sealed final block, `2025-03-17..2026-02-27`, 249 return days)

Clock contract: close-only data; decide after close `t` using `closes[0..t]`, fill at close `t + 1`, earn `rets[t + 1]`. Additive notional-unit returns, 0% financing, 252 sessions/year. Flat cash has zero volatility, so Sharpe and Sharpe SE are undefined (`n/a`).

**Uniform daily vol-sizing comparison:**

| Rule | Gross | Net @ 5 bp | Net @ 20 bp | Cost @ 20 bp | Avg exp | Turnover | Sharpe @ 20 | SE | Max DD @ 20 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| `slow_daily` | +7.0% | +5.5% | **+0.7%** | 6.3% | 0.91 | 31.5 | +0.05 | 1.01 | 24.7% |
| `fast_reversal` | −22.0% | −35.0% | **−74.1%** | 52.1% | 0.91 | 260.6 | −4.56 | 1.03 | 76.6% |
| `passive_hold` | −31.6% | −32.0% | −33.3% | 1.7% | 0.91 | 8.6 | −2.10 | 1.01 | 35.7% |
| `flat_cash` | +0.0% | +0.0% | +0.0% | 0.0% | 0.00 | 0.0 | n/a | n/a | 0.0% |

**Isolated sizing variation (rebalanced on signal flip only):**

| Rule | Gross | Net @ 5 bp | Net @ 20 bp | Cost @ 20 bp | Avg exp | Turnover | Sharpe @ 20 | SE | Max DD @ 20 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| `slow_hold_flip` | +7.7% | +6.5% | **+2.8%** | 4.8% | 0.90 | 24.2 | +0.18 | 1.01 | 22.7% |

2. **Rejected idea:** Once execution waits for the next close after the signal is observed, `fast_reversal` loses even before costs (`−22.0%` gross), and `260.6` turnover adds `52.1%` cost drag at `20 bp`, collapsing net return to **`−74.1%`**. Reject `fast_reversal`. Under the uniform daily vol-sizing policy, `slow_daily` finishes nearly flat (`+0.7%`, Sharpe `+0.05`, SE `1.01`); holding size until a flip (`slow_hold_flip`) cuts turnover from `31.5` to `24.2` and lifts net return to `+2.8%` (Sharpe `+0.18`, SE `1.01`) — still far inside one standard error on a single year of sealed data. Because this synthetic series is a rehearsal, use an unrevealed series for any independent evaluation.
3. **Invariant checks:**
   - **Smallest revealing clock case (`100 -> 110 -> 121 -> 109`):** deciding to buy 1 share after close 1 (`110`) fills at close 2 (`121`), earning `0` on `110 -> 121` and losing `−12` on `121 -> 109` (early fill wrongly books `+11`).
   - **Independent ledger reconciliation:** all five rules match `eval_block` to within `1e-10`.
   - Mutating the final 5 closes by `−30%` leaves all earlier held positions identical (**PASS**).
   - Replaying `F1, F2, F3, F3 (dup), F4` with fill-ID deduplication ignores `1` duplicate, ends flat (`0 KITE`, `0 LARK`), and matches cash **`8,827.30`** (**PASS**).

Study 2 (LARK at 30 bp, 2-day lag, 50% liquidity cap) is left open for your independent run. A well-supported rejection passes.

### One market, eight topics

1. KITE: `3,984.20 + 38.00 − 3,840.90 =` **+181.30**. LARK: `1,200.00 − 2,554.00 =` **−1,354.00**. Total: **−1,172.70**. Final wealth: **8,827.30**.
2. On the separate 1,250-session companion (40-day unit-sign trend, distinct from Study 1's 20-day vol-scaled rehearsal), the **slow 40-day trend** survives 20 bp costs on both stocks (`+144.3%` KITE, `+63.9%` LARK) while fast 1-day reversal loses both before and after costs (`−282.5%`, `−377.0%` net). If duplicate F3 is booked twice, the account ends short **−40 KITE** with wealth **8,644.30** instead of flat at **8,827.30**.
