# Lab solution

1. The sell takes the best price first, and at one price the oldest order first.

| Step | Buyer | Quantity | Price | Sell order still open |
|---|---|---|---|---|
| 1 | P | 300 | 25.10 | 300 |
| 2 | Q | 200 | 25.10 | 100 |
| 3 | R | 100 | 25.08 | 0 |

R has 400 left and keeps its place at 25.08. The seller's average price is (500 × 25.10 + 100 × 25.08) ÷ 600 = **25.0967**.

2. With a limit of 25.10 the first two steps are the same: 500 shares sold. The last 100 may not go to R, because 25.08 is below the limit. They **wait as a sell order at 25.10**. The best buy is now 25.08 and the best sell 25.10.
3. **Q** trades first. P gave up its place by cancelling and now stands behind Q, at the same price and with the same size. In a queue, time is worth something, and a cancel gives it away.
