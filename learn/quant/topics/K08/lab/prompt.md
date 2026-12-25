# Lab · Build an evidence table, then test a calm record

All sources and figures here are invented.

### Part A · Evidence table

For each note, write four things: **definition**, **unit**, **available from** and **main caveat**.

| Family | Note from the data vendor |
|---|---|
| asset | "Share index, dividends reinvested, in local currency. Level set at each day's close. Launched June 2015, history calculated from 1995." |
| style | "Cheap third minus expensive third of 500 shares, monthly, before trading and borrowing costs. Uses year-end accounts, which arrive up to 4 months later." |
| factor | "Inflation surprise: first release minus the forecast median. Released around the 12th of the following month." |
| private | "Office property index from quarterly appraisals, published 8 weeks after the quarter ends." |
| hedge fund | "Average of funds that report to us. Returns after fees. Funds may submit past history on joining." |
| survey | "Forecasters' expected 10-year inflation. Asked in the first week of February, May, August and November; published three weeks later." |

### Part B · Idea to rule

Thesis: "Countries whose shares are cheap go on to do better." Turn it into a rule that two people would carry out in the same way. Fill in the universe, the measure, when the measure is known, what you buy, how often, and what you compare with. Then give one thing your rule still leaves open to doubt.

### Part C · The calm fund

Reported quarterly returns in percent, in order. The quarter before the first reported 1.0.

```python
reported = [1.6, 2.0, -1.2, -4.4, -3.2, -0.4, 2.4, 3.6]
```

1. Find the reported drawdown, starting from a value of 100.
2. Assume the lesson 3 model with *a* = 0.6 and recover the true returns.
3. Find the drawdown of the recovered series and compare.
4. Repeat with *a* = 0.3. What does the difference between the two answers tell you?
