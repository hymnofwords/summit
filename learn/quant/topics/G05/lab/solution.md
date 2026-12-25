# Lab solution

| | Cash | Holdings | Liabilities | Wealth | Profit check |
|---|---|---|---|---|---|
| A | 7,840 | 2,640 | 0 | 10,480 | realised 240 + unrealised 240 |
| B | 13,160 | −2,820 | 12 | 10,328 | realised 160 + unrealised 180 − fee 12 |
| C | 15,000 | −4,850 | 150 | 10,000 | price gain 150 − dividend 150 |
| D | 9,600 | 0 | 0 | 9,600 | settlement −400 (notional 29,600 is not an asset) |

No account has receivables.

### One market, eight topics

1. After Day 4 fills, cash is `10,000 − 3,840.90 − 2,554.00 =` **3,605.10**.
   - **End of Day 7:** cash **3,605.10**, owed **1,238.00** (`38` dividend + `1,200` LARK payout), KITE marked `76 × 54 = 4,104.00` (**mark age = 1 session**, carried forward from Day 6 because Day 7 has no KITE close — flag it as stale rather than inventing a price), wealth **8,947.10**.
   - **End of Day 9:** cash **8,827.30**, owed **0.00**, positions **0**, wealth **8,827.30**. Total change: `+181.30` (KITE) `− 1,354.00` (LARK) `= −1,172.70`.
