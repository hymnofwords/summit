# Lab · Build a position table

Account in pounds. Capital 250,000. Volatility target 12% a year (divide by 16 for daily).

Rules:

- Each row is sized on its own, as if it were the only position.
- Contracts = (forecast ÷ 10) × daily budget ÷ cash volatility of one contract.
- Limits per row: notional at most 3 times capital; margin at most 25% of capital.
- Keep the smallest size, then round toward zero.
- An exchange rate older than 1 day is stale. Pound contracts use rate 1, age 0.

| Name | Forecast | Price | Daily vol | Multiplier | FX | FX age (days) | Margin |
|---|---|---|---|---|---|---|---|
| metal | +10 | 180 | 0.012 | 250 | 0.80 | 0 | 3000 |
| metal_big | +10 | 180 | 0.012 | 500 | 0.80 | 0 | 6000 |
| energy | -15 | 62 | 0.022 | 100 | 0.80 | 1 | 900 |
| stuck | +10 | 95 | 0.0 | 1000 | 1.0 | 0 | 2000 |
| asia | +8 | 30000 | 0.011 | 100 | 0.0052 | 5 | 1500 |
| rates | +20 | 98 | 0.0003 | 2500 | 0.85 | 0 | 400 |
| giant | +5 | 15000 | 0.014 | 50 | 1.0 | 0 | 45000 |

1. Before coding, predict how `metal_big` compares with `metal`.
2. Write `size(row, capital)` that returns the contracts, a status and, when it can, notional and margin. Use statuses `OK`, `CAPPED`, `TOO_SMALL`, `NO_RISK` and `STALE_FX`.
3. Print the table. For each row that is not `OK`, say in one sentence what a person should do.
4. Rerun with capital 25,000. Which rows change status?
5. Total the gross notional, net notional and margin of the sized rows. Why is this not yet a safe portfolio?
