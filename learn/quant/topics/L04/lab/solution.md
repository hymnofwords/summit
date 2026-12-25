# Lab solution

| Record | Forecast |
|---|---|
| 10 | -10 |
| 11 | 3.2 |
| 12 | 2.6 |
| 13 | 0.68 |
| 14 | -2.5 |
| 15 | -2 |
| 16 | 1 |

Part 8: the curve turns to backwardation, record 10 becomes +10, 11 becomes 11.2, 12 becomes 10.6, 13 becomes 8.68 and 16 becomes 11. Record 14 does not change: it uses spot, not the next contract. That difference is the tenor effect. A stale next quote would move 10 and not 14.

### Part 2 · Multi-day time-series check (days 12–59)

| Rule | Gross P&L | Turnover | Net @ 0.20/unit | Net @ 0.40/unit |
|---|---:|---:|---:|---:|
| 10 · Basic carry | −10.60 | 3.75 | −11.35 | −12.10 |
| 11 · Blend (60% trend / 40% carry) | +0.52 | 3.32 | −0.15 | −0.81 |
| 14 · Spot trend | +8.29 | 6.05 | **+7.08** | **+5.87** |
| 16 · Equal (50% trend / 50% carry) | −1.33 | 3.12 | −1.96 | −2.58 |

Carry loses when the curve flips against the prior roll slope, and blending slows the damage (with lower turnover than pure spot trend). Because **Rule 14** reads spot prices instead of the next futures contract, a stale `next` quote corrupts Rule 10 (and Rules 11 and 16) while leaving Rule 14 untouched.

**Daily-scale floor (`dv = max(0.2, rms_10d)`) sensitivity on the low-volatility path:** the 10-day RMS daily move is `0.0423`. Without the `0.2` floor, the trend forecast jumps to **`2.175`** (`position = 0.218`); with the `0.2` floor active, it stays damped at **`0.460`** (`position = 0.046`) — nearly a 5× reduction in quiet-market leverage. Always declare volatility floors explicitly in strategy specs. Step 11 is left open.
