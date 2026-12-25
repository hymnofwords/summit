# Lab · Three symbols, one gap and a bad reference table

These nine rows are all the closing prices you have. The market was open on all four days.

| Day | Symbol | Close |
|---|---|---:|
| Mon | RIVR | 50.00 |
| Mon | OAKS | 20.00 |
| Tue | RIVR | 52.00 |
| Tue | OAKS | 19.00 |
| Wed | OAKS | 19.00 |
| Wed | DUNE | 8.00 |
| Thu | RIVR | 53.00 |
| Thu | OAKS | 20.90 |
| Thu | DUNE | 8.40 |

The reference table is:

| Symbol | Sector |
|---|---|
| RIVR | Water |
| OAKS | Timber |
| OAKS | Paper |

Use paper, a spreadsheet (a pivot table is fine), or your own pandas code.

1. Make the wide table: one row per day, one column per symbol. Mark each empty cell clearly.
2. Calculate one-day returns from the wide table. Leave a gap wherever a price is missing.
3. Now sort the long table by symbol and day, and calculate each return from the row before it, starting again for each symbol. Which return differs from step 2, and what does it really measure?
4. Before you join the sectors, predict the number of rows. Then count them. Repair the reference table by keeping one sector for OAKS, and count again. Which symbol still has a problem after the repair?
5. **Break it on purpose.** Fill the empty cells of the wide table with 0 and repeat step 2. List every return that is now false.

**Hand in:** the wide table, both sets of returns, the row counts before and after the repair, and one or two sentences on steps 3 and 5.
