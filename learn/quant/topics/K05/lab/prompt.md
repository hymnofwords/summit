# Lab · A delayed gap and a broken deal

### Part 1: the gap

After a gap down, prices at seconds after the open are:

| Second | 0 | 1 | 2 | 5 | 10 | close |
|---|---|---|---|---|---|---|
| Price | 40.00 | 40.15 | 40.28 | 40.40 | 40.45 | 40.50 |

Buy when your feed shows the open, sell at the close. You pay 0.05 above the shown price to buy and receive 0.05 below to sell.

1. Compute the result for a feed delay of 0, 1, 2 and 5 seconds. Which result is impossible in practice?

### Part 2: the merger

Cash offer 25.00, announced on day 1 at 17:00. Sessions close at 16:00. Day 1 close 20.00, day 2 open 24.20. Deal completes on day 90 or fails to a price of 19.00.

2. Give the first honest entry price and the profit if it completes, per share.
3. Give the loss if it fails and the break-even completion chance.
4. What would a backtest that bought at the day 1 close have shown, and why is it false?
