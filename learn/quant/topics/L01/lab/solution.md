# Lab solution

**Gap** = 240 − 248 = −8. The new contract is cheaper, so the unadjusted series understates the result by 8 points.

**Series**

| Series | Mon | Tue | Wed | Thu | Fri |
|---|---|---|---|---|---|
| unadjusted | 250 | 253 | 248 | 243 | 241 |
| difference | 242 | 245 | 240 | 243 | 241 |
| ratio | 241.94 | 244.84 | 240 | 243 | 241 |

The real move is (248 − 250) + (241 − 240) = **−1 point**. The unadjusted series shows −9.

**Ledger** (1 point is worth 150)

| Day | Price cash | Fees | Interest | Balance |
|---|---|---|---|---|
| Mon | −30 | −9 | 0.00 | 29,961.00 |
| Tue | +450 | | 5.99 | 30,416.99 |
| Wed | −780 then −30 | −18 | 6.08 | 29,595.07 |
| Thu | +450 | | 5.92 | 30,050.99 |
| Fri | −300 | | 6.01 | 29,757.00 |

**Reconcile**

- Old contract: (247.8 − 250.2) × 150 = −360. New contract: (241 − 240.2) × 150 = +120. Price total −240.
- Fees 27, interest 24.00. So −240 − 27 + 24.00 = **−243.00**, matching 29,757.00 − 30,000.
- From the difference series: −1 × 150 = −150. Three fills each paid 0.2, so spread is 0.6 × 150 = 90. −150 − 90 − 27 + 24.00 = −243.00.

**Percentage return**: (248 ÷ 250) × (241 ÷ 240) − 1 = **−0.387%**, and 241 ÷ 241.94 − 1 gives the same.

The difference series gives 241 ÷ 242 − 1 = −0.413%. Its early levels are not prices anyone could trade, so the denominator is wrong.
