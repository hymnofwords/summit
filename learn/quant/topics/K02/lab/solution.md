# Lab solution

OLS fit on days `0..199`: **`a0 = −2.1519`**, **`b0 = 2.0502`**.

### Step 2: Three runs (before costs)

| Run | Profit | Worst | Trades |
|---|---:|---:|---:|
| frozen, no stop (entry 1.5) | −9.6 | −11.8 | 4 |
| frozen, stop (entry 1.5, stop 4) | +3.3 | −0.7 | 3 |
| filtered (entry 0.5) | +4.4 | −6.2 | 32 |
| filtered (entry 1.5) | 0.0 | 0.0 | 0 |

After the drift starts at day 300, the frozen ratio sees a gap that never closes. The filter adapts and keeps trading, but with eight times as many trades, so costs could erase its lead. At entry `1.5` the filter makes no trades because adapting the ratio erases the gap before it reaches `1.5`.

### Step 3: Stationarity specification

Regression: `Δs[t] = c + γ * s[t-1] + ε[t]` (deterministic term: intercept only; lag order: 0; spread built with `a0 = −2.1519`, `b0 = 2.0502` **estimated on days `0..199`**, which overlaps both test windows). Because the hedge ratio is fitted in-sample rather than known in advance, the stricter Engle-Granger `−3.34` cutoff applies instead of the plain DF `−2.87` cutoff.

| Window | Intercept `c` | Slope `γ` | `t`-stat | vs DF 5% (`−2.87`) | vs EG 5% (`−3.34`) |
|---|---:|---:|---:|---|---|
| Days `0..299` | −0.0444 | −0.0762 | **−3.28** | rejects unit root | does not reject |
| Days `0..599` | +0.0417 | −0.0009 | **−0.37** | does not reject | does not reject |

What remains uncertain: failing to reject a unit root does **not** prove the spread is a random walk (power is limited in small samples with slow mean reversion), and passing the plain DF cutoff on days `0..299` is misleading because `a0` and `b0` were fitted on the first 200 days of the same window (so the stricter Engle-Granger cutoff applies).

### Step 4: Frozen execution stress (`frozen, stop`, 3 trades, 69 days in market, `h_entry` frozen at entry)

Shocking borrow and partial fill **separately** before combining them isolates each effect:

| Scenario | `y` P&L | `x` Hedge P&L | Gross P&L | Fees | Borrow | Net P&L |
|---|---:|---:|---:|---:|---:|---:|
| Baseline (100% hedge, no costs) | +4.33 | −1.01 | +3.32 | 0.00 | 0.00 | **+3.32** |
| Borrow only (100% hedge, 3% borrow) | +4.33 | −1.01 | +3.32 | 0.00 | −0.89 | **+2.42** |
| Fees only (100% hedge, 0.20 RT) | +4.33 | −1.01 | +3.32 | −0.60 | 0.00 | **+2.72** |
| Partial fill only (60% hedge, no costs) | +4.33 | −0.61 | +3.72 | 0.00 | 0.00 | **+3.72** |
| **Combined (60% hedge + 3% borrow + fees)** | +4.33 | −0.61 | +3.72 | −0.60 | −0.60 | **+2.53** |

*(Unhedged `40% × h` residual = `+0.40`; unrounded combined net = `4.3270 − 0.6058 − 0.6000 − 0.5960 = +2.5252`, shown as `+2.53`.)*

Separating the shocks reveals what the combined table alone hides: on a fully hedged book, borrow (`−0.89`) costs **more** than commissions (`−0.60`). Partial fill (`60%`) cut borrow to `−0.60` and added `+0.40` on this seed only by luck — leaving `40%` of the hedge unfilled exposes the book to uncompensated directional market risk in other regimes.

Step 5 is open for your own run. One seed is an illustration, not evidence.
