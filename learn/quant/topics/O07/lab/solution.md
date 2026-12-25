# Lab solution

Revenue = output × (benchmark + basis) + 80,000 × (80 − benchmark).

| Case | Oil sold | Hedge | Total | Per barrel produced |
|---|---|---|---|---|
| a: 60, −2 | 5.80 | +1.60 | **7.40 million** | 74 |
| b: 60, −15 | 4.50 | +1.60 | **6.10** | 61 |
| c: 110, −2 | 10.80 | −2.40 | **8.40** | 84 |
| d: −5, −10 | −1.50 | +6.80 | **5.30** | 53 |
| e: 60, only 50,000 produced | 2.90 | +1.60 | **4.50** | 90 |

2. On the way from 80 to 110 you must pay 80,000 × 30 = **2.4 million** in margin. When the price then falls to 60, you get all of it back and 1.6 million more.

3. What the hedge did in each case:

- **a and c:** it worked. A move of 50 in the benchmark changed your price per barrel only from 74 to 84. The rest comes from the 20,000 barrels you did not hedge.
- **b:** the benchmark was hedged and the **local** price was not. The basis cost 1.3 million.
- **d:** with a price below zero you pay to have the oil taken away. The hedge still pays, because it is a simple difference.
- **e:** you sold more futures than you had oil. 90 per barrel looks great here only because the price fell. Had it risen to 110, the 30,000 barrels too many would have cost 900,000.

And the cash: 2.4 million is more than the credit line of **1.5 million**. On the path 80, 110, 60 the company is closed out at the top, although the hedge would have been right in the end. In case d the loan is not touched at all.

4. A logarithm of −5 does not exist. Work with differences in money, as above. A program that computes log returns will stop here, or worse, drop the row without telling you.
