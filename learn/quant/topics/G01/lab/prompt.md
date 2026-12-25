# Lab · One company, two names, two exchanges

Work on paper, in a spreadsheet, or in your own code. Intervals include the first day and leave out the last one.

**Table A · tickers**

| Exchange | Ticker | Instrument | From | To |
|---|---|---|---|---|
| NORD | KLP | I-07 | 2023-01-01 | 2025-03-01 |
| NORD | KLPX | I-07 | 2025-03-01 | open |
| NORD | KLP | I-22 | 2025-06-02 | open |
| SUDR | KLP | I-07 | 2023-01-01 | open |

**Table B · contract terms**

| Instrument | Kind | Tick | Multiplier | Currency |
|---|---|---:|---:|---|
| I-07 | share | 0.01 | 1 | EUR |
| I-30 | future | 0.25 | 50 | EUR |

**Table C · closes of I-07 for Tuesday 2026-03-10, in order of arrival (UTC)**

| Exchange | Close | Received |
|---|---:|---|
| NORD | 40.90 | 2026-03-10 17:05 |
| SUDR | 41.05 | 2026-03-10 21:10 |
| NORD | 40.60 (correction) | 2026-03-12 09:30 |

1. Which instrument is behind each of these? KLP on NORD on 2025-02-28 · KLP on NORD on 2025-03-01 · KLPX on NORD on 2025-03-01 · KLP on NORD on 2025-06-02 · KLP on SUDR on 2025-06-02. Which event in table A is a rename and which is a reuse?
2. You hold 300 shares of I-07, and the price goes from 41.20 to 40.90. You are short 2 contracts of I-30, and the price goes from 1,204.50 to 1,198.25. Calculate the profit or loss of each, and the exposure at the last price.
3. Rewrite table C with the columns exchange, revision, close, known from, known to.
4. Which close do you get in each case? NORD asked at 2026-03-10 17:00 · SUDR at 2026-03-10 18:00 · NORD at 2026-03-11 08:00 · NORD at 2026-03-12 09:30 · SUDR at 2026-03-12 10:00.
5. **Break it on purpose.**
   - A rule says "buy at 08:00 on 11 March if yesterday's NORD close was below 40.75". What does it do with your table from step 3? What does it do if the correction has overwritten the first close?
   - Someone joins prices by ticker. On NORD, KLP last traded at 38.00 under its first owner and starts at 9.50 under its second. What return appears?

**Hand in:** the five lookups, the four amounts from step 2, your table of revisions, the five answers from step 4 and both parts of step 5.
