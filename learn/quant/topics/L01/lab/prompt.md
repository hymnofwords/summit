# Lab · Rebuild one roll across a gap

You are long 3 contracts of 50 units each, tick 0.2. Account 30,000. All five days are business days.

| Day | Old settle | New settle |
|---|---|---|
| Mon | 250 | |
| Tue | 253 | |
| Wed | 248 | 240 |
| Thu | | 243 |
| Fri | | 241 |

Fills: buy old at 250.2 on Monday. On Wednesday sell old at 247.8 and buy new at 240.2. Keep the new position open.

Fee 3 per contract per trade. Interest is 0.02% a night on the last closing balance, rounded to two places each night.

1. Predict: will an unadjusted series overstate or understate your result, and by how many points?
2. Write the unadjusted, difference adjusted and ratio adjusted series. Use the old price for Wednesday in the unadjusted one.
3. Build the daily ledger.
4. Reconcile the final balance three ways: day by day, contract by contract, and from the difference series plus spread, fees and interest.
5. Compute the true percentage return of holding the chain (ignore costs), and check it against your ratio series.
6. State what would be wrong with computing that percentage from the difference series.
