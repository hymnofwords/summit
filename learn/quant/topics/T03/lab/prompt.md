# Lab · The study (Project P7: Independent trader)

### Study 1 · Completed example (KITE, 1,250-session synthetic history)

Generate the 1,250 weekday sessions (2021-05-17 to 2026-02-27, 1,249 daily returns) directly with Python standard library only:

```python
import math, random

def make_series(rng, end_price, drift_sd, noise_sd, rev_fast, n=1250, rho=0.95):
    slow, prev_eps, raw = 0.0, 0.0, [1.0]
    for _ in range(n - 1):
        slow = rho * slow + rng.gauss(0.0, drift_sd)
        eps = rng.gauss(0.0, noise_sd)
        raw.append(raw[-1] * math.exp(slow + eps - rev_fast * prev_eps))
        prev_eps = eps
    scale = end_price / raw[-1]
    return [round(p * scale, 4) for p in raw]

rng = random.Random(20260302)
kite = make_series(rng, 100.0, 0.00055, 0.011, 0.22)
lark = make_series(rng,  40.0, 0.00075, 0.012, 0.18)
```

- **Chronological split (60 / 20 / 20):** Development days 0 to 749 (750 days), Selection days 750 to 999 (250 days), **Sealed final** days 1000 to 1248 (2025-03-17 to 2026-02-27, 249 return days).
- **Execution clock (close-only data):** After observing close `t` (`closes[0..t]` / `rets[0..t-1]`), decide the target order. Fill at close `t + 1` and hold over `rets[t + 1]` (`close t+1 -> close t+2`). Carry the existing position until replacement; the final order after close 1248 stays unfilled. Financing is 0%, returns are additive notional-unit returns, annualised at 252 sessions/year. Flat cash has zero volatility, so Sharpe and SE are undefined (`n/a`). Note: this known synthetic series is a **rehearsal**; use an unrevealed series for independent evaluation.
- **Common risk scaling:** 1.0% daily target volatility estimated strictly from the trailing 20-day sample standard deviation up to t − 1, capped at 2.0x gross leverage.
- **Rules compared on identical dates (uniform daily vol-sizing first, then isolated flip-only sizing):**
  1. `slow_daily`: sign of trailing 20-day return (`closes[t] / closes[t-20] - 1`), resized daily.
  2. `fast_reversal`: opposite sign of yesterday's 1-day return (`rets[t-1]`), resized daily.
  3. `passive_hold`: constant long KITE at the same trailing-vol target.
  4. `flat_cash`: 0 return, 0 turnover (Sharpe and SE undefined / `n/a`).
  5. `slow_hold_flip` (isolated sizing variation): sign of trailing 20-day return, resized only on signal flip.

1. Run your study from the generator above. Report gross return, net return at 5 bp and 20 bp per unit traded, cost paid, average gross exposure, turnover, annualised Sharpe and standard error (SE), and worst additive drawdown for all four rules.
2. State which rule is **rejected** under 20 bp costs and why the sealed-block SE matters before making any live claim.
3. **Failure case (future-price invariance and same-day leak):** Mutate the final 5 closes (days 1245 to 1249) by −30%. Confirm target positions on days 1000 to 1243 are identical. Also replay the 10-day restart fill sequence below with duplicate fill F3 injected and confirm position ends flat (0, cash 8,827.30), not short −40.

### Study 2 · Second study (unanswered)

Do **not** look for an answer key for Study 2. Write a dated charter first, then run the exact same protocol on **LARK** with these shocks:

- Trading cost: **30 bp** per unit traded.
- Execution latency: **2-day lag** instead of 1-day lag.
- Liquidity cap: **50%** maximum position change per session (|Δpos| ≤ 0.50).

4. Report the same full table (gross, net, cost, exposure, turnover, Sharpe, SE, drawdown), log at least one rejected idea, and write a one-page go / no-go decision.

### Empty-folder rerun and hand-in checklist

- [ ] Copy your own script and fixed generator parameters into an empty folder, run it from scratch, and confirm every number matches your first run.
- [ ] Study 1 table verified with both 5 bp and 20 bp costs and explicit rejection.
- [ ] Future-price invariance check (−30% on final 5 closes) and duplicate-fill restart drill (F3) pass.
- [ ] Study 2 charter, results table, rejected idea, and one-page decision are saved separately.

### One market, eight topics

End-to-end reconciliation for the shared KITE/LARK market (start cash **10,000**, half-spread **0.05**, fee **1** per fill):

- Day 4 fills: **F1** buy 38 KITE @ 101.05, **F2** buy 60 LARK @ 42.55.
- Day 5: KITE ex-div 1/share (paid Day 8). Day 6: KITE 2-for-1 split (38 → 76).
- Day 7: LARK delisted at 20/share (paid Day 9).
- Day 9: **F3** sell 40 KITE @ 52.45, restart + duplicate **F3** (ignored), **F4** sell 36 KITE @ 52.45.

Companion 1,250-session history (40-day unit-sign trend vs 1-day reversal, distinct from Study 1's 20-day vol-scaled sealed rehearsal) at 20 bp per unit traded under next-close execution: KITE fast **−282.5%** (`−11.1%` gross) vs slow **+144.3%** (`+160.9%` gross); LARK fast **−377.0%** (`−96.0%` gross) vs slow **+63.9%** (`+93.7%` gross).

1. Reconcile KITE profit, LARK profit, total profit, and final wealth.
2. State which rule (fast or slow) survives realistic costs on the 1,250-session history, and what happens if duplicate fill F3 is not filtered.
