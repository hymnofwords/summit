# Lab solution

### Part 1: the gap

You pay 0.05 more than the shown price and receive 40.50 − 0.05 = 40.45 at the close.

| Delay | You pay | Result |
|---|---|---|
| 0 | 40.05 | **+0.40** |
| 1 second | 40.20 | +0.25 |
| 2 seconds | 40.33 | +0.12 |
| 5 seconds | 40.45 | **0.00** |

The first row is impossible. You would have to buy at the price in the very moment it appears, before you could have seen it. A test on daily data always shows you that row. Five seconds are enough to lose all of it.

### Part 2: the merger

2. The news came at 17:00, after the close at 16:00. The first price you could really have paid is the open of day 2, **24.20**. If the deal completes you earn 25.00 − 24.20 = **0.80**, before costs and the interest for 88 days.
3. If it fails you lose 24.20 − 19.00 = **5.20**. You break even when

   chance × 0.80 = (1 − chance) × 5.20, so chance = 5.20 ÷ 6.00 = **86.7%**.

   The trade wins small and often, and loses big and rarely. A long row of wins is what you would see even if the price were a little too high.

4. Buying at the close of day 1 shows 25.00 − 20.00 = **5.00**, more than six times the true gain. It uses news that was published an hour **after** that close. The date was right and the time of day was wrong. So store the time of every announcement, not only its date.
