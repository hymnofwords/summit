# Lab · What did this sale really cost?

You decide to **sell 200 shares** when the middle price is **50.00**. When the order arrives, the middle is **49.90** and buyers offer 49.87. You sell **80 at 49.85** and **40 at 49.80**. Fees are **6**. You cancel the rest when the price is **49.60**.

### Part 1: split the cost

1. What would a perfect sale have brought in? What do you have now, counting cash and the 80 unsold shares at 49.60? The difference is the shortfall.
2. Now build it from parts: delay, execution, fees and missed shares. The two totals must match.
3. Split the execution part into half the spread and the rest.
4. The price rises to **50.30** instead of falling to 49.60. Which parts change? Was this order well executed?

### Part 2: find the double charge

5. A backtest sells at 49.87 and then subtracts another 0.03 a share "for the spread". On 120 shares, how much is charged twice?
6. A broker charges 0.02 a share with a minimum of 1.50. What does an order for 30 shares at 50 cost, in money and in bp?

### Part 3: size

7. A strategy earns 10 bp per round trip before costs. Fixed costs are 3 bp. Impact is 2 bp at 50,000 and grows with the square root. Find the break-even size.
8. Make a table of profit for at least six sizes and find the best one. How far below the break-even size is it?
9. Run it again with all costs 1.5 times higher. What happens to both sizes?

**Hand in:** both shortfall totals, your answer to "was it well executed?", and the size you would trade with one reason.

### One market, eight topics

Shared market Day 4 fills (half-spread **0.05**, fee **1** per fill):

| Stock | Ordered | Filled | Open (arrival) | Fill price | Fee | Missed |
|---|---|---|---|---|---|---|
| KITE | 38 | 38 | 101.00 | 101.05 | 1 | 0 |
| LARK | 95 | 60 | 42.50 | 42.55 | 1 | 35 |

1. Compute the execution cost (spread paid) plus fee for each order against the Day 4 open.
2. Why does the missed LARK quantity of 35 shares still affect shortfall if you later decide to judge the order against Day 4's close of 43.00?
