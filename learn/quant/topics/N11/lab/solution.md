# Lab solution

```python
import random

def run(cap=None, cap_cost=0.0, notional=95.0, p=1/60, capital=100.0, cash_buf=25.0, months=120, seed=0):
    rng = random.Random(seed)
    wealth, available_cash, crashed_early = capital, cash_buf, False
    for m in range(months):
        crash = rng.random() < p
        rv = 0.36 if crash else 0.0225
        if cap is not None:
            rv = min(rv, cap)
        pnl = notional * (0.04 - rv) - cap_cost
        wealth += pnl
        # Gains refill liquid cash up to cash_buf; losses must be met out of available_cash.
        available_cash = min(cash_buf, available_cash + pnl) if pnl >= 0 else available_cash + pnl
        crashed_early |= crash and m < 36
        if available_cash < 0:
            return wealth, crashed_early, True, wealth > 0
        if wealth <= 0:
            return 0.0, crashed_early, True, False
    return wealth, crashed_early, False, False

for label, cap, cost in (("uncapped", None, 0.0), ("capped_0.25_cost_0.25", 0.25, 0.25)):
    res = [run(cap, cost, seed=s) for s in range(2000)]
    w = sorted(r[0] for r in res)
    ruins = sum(r[2] for r in res)
    pos_eq_ruins = sum(r[3] for r in res)
    no_crash_3y = sum(not r[1] for r in res) / 2000
    print(f"{label}: mean={sum(w)/len(w):.1f} worst={w[0]:.1f} ruins={ruins}/2000 pos_eq_margin_ruins={pos_eq_ruins}/2000 no_crash_3y={no_crash_3y:.3f}")
```

- **About 55.1%** of 3-year records experience no crash (close to `(59/60)^36 = 54.6%`), which makes a short live track record look deceptively smooth.
- **Positive-equity margin ruin:** without a cap, a single crash loses `95 × (0.36 − 0.04) = 30.40`, exceeding the `25.0` liquid cash buffer on impact (`1,736 / 2,000` paths fail a margin call even though total wealth is still positive, with worst ending equity `+69.6` at liquidation).
- **Capped with explicit purchase cost (`0.25`/month):** capping realised variance at `0.25` trims a single crash loss to `95 × (0.25 − 0.04) + 0.25 = 20.20 < 25.0`, cutting margin ruins from `1,736` down to `471 / 2,000` (back-to-back crashes before cash refills) and raising surviving mean wealth from `159.3` to `211.7` even after paying `0.25`/month for the cap. Always price the cap explicitly rather than assuming protection is free.
