# Lab · Two ledgers, one answer

You hold 10 shares. Closing prices and actions:

| Day | Close | Action |
|---|---|---|
| 0 | 100 | |
| 1 | 99 | ex-dividend 2 per share |
| 2 | 50 | 2 for 1 split |
| 3 | 51 | |

Assume the dividend is reinvested at the close of its ex-date (treat it as paid then; fractions of a share allowed).

1. Ledger A: raw prices, shares and cash. Give wealth on every day.
2. Ledger B: daily total returns, chained.
3. Show they agree on day 3.
4. What goes wrong if ledger A also uses a dividend-adjusted price?

### One market, eight topics

Shared market rows for KITE (2 to 13 March 2026):

| Day | 4 | 5 | 6 | Event |
|---|---|---|---|---|
| Close | 103 | 106 | 54 | Day 5: ex-dividend **1** per share (paid Day 8). Day 6: **2-for-1 split** |

You hold **38 shares** after Day 4.

1. Compute the Day 4→5 total return (including the ex-dividend) and the Day 5→6 total return (including the 2-for-1 split).
2. How many shares do you hold on Day 6, and what dividend cash is owed to you from Day 5?
