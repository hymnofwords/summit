# Lab · Build the answer column by hand

You have a few trades, a short price series and three small bar tables. Turn them into rows and labels. Pen and paper, a spreadsheet or your own code all work.

### Part A · Sampling

| Trade time | 1 | 2 | 3 | 4 |
|---|---|---|---|---|
| Price | 100 | 101 | 102 | 103 |
| Quantity | 40 | 70 | 10 | 100 |

1. Close a dollar bar as soon as at least 10,000 has traded, then start again from zero. At which times do bars close, and how much cash is in each?

Closing prices, numbered from 0: **100.0, 100.3, 100.4, 103.5, 103.2, 99.8**.

2. Run a CUSUM filter with a threshold of 0.025 on the log returns (the log return is the natural logarithm of price ÷ previous price). At which numbers does an event fire?

### Part B · Three barriers

Each trade is long and starts at the close of bar 0, at 100. Volatility at entry is 2%, and both multipliers are 2.

| Bar | Path 1 high / low | Path 2 high / low | Path 3 high / low |
|---|---|---|---|
| 1 | 102 / 99 | 101 / 99 | 106 / 94 |
| 2 | 105 / 100 | 101 / 99 | |

3. Calculate the two price barriers.
4. Path 1, time limit 5 bars: label and `label_end`.
5. Path 2, time limit **2** bars: label and `label_end`.
6. Path 3, time limit 5 bars: give the answer under each of the two policies for unclear bars.

### Part C · Meta-labels

7. The primary model chose a side for four finished trades. Fill in the meta-label.

| Side | −1 | +1 | +1 | −1 |
|---|---|---|---|---|
| Barrier label | −1 | −1 | 0 | unknown |

### Failure case

Take path 2 again with a time limit of **5** bars. The table still ends at bar 2. A quick script would return 0. Say what is wrong with that, and write a one-line check that catches it.

### Hand in

- bar times, event numbers, barriers and labels with their `label_end`;
- the meta-labels;
- the check for the failure case, and one sentence on why path 1 may not be used for training at bar 1.
