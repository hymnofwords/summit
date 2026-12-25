# Lab solution

**Step 1.** Rows 3 and 4 are rejected. Row 3 has the side `buy`, which is not exactly `BUY`. Row 4 has no price, and a missing price is not zero.

**Steps 2 to 4.**

| Row | Cash | Shares | Mark | Wealth | Check: old shares × price move − fee | Return |
|---:|---:|---:|---:|---:|---|---:|
| start | 500.00 | 0 | 25.00 | 500.00 | | |
| 1 | 398.50 | 4 | 25.00 | 498.50 | 0 × 0 − 1.50 = −1.50 | −0.300% |
| 2 | 424.00 | 3 | 27.00 | 505.00 | 4 × 2 − 1.50 = +6.50 | +1.304% |
| 5 | 400.00 | 4 | 24.00 | 496.00 | 3 × (−3) − 0 = −9.00 | −1.782% |
| 6 | 446.50 | 2 | 24.00 | 494.50 | 4 × 0 − 1.50 = −1.50 | −0.302% |

The whole batch returns (494.50 − 500) / 500 = **−1.100%**. The re-marks add up to 0 + 8 − 9 + 0 = −1.00 and the fees to 4.50, which gives the same −5.50.

**Step 5.** Row 3 becomes a sale of 2 at 26.00 with a 1.50 fee. Cash is 424.00 + 52.00 − 1.50 = **474.50**, shares are 3 − 2 = **1**, and wealth is 474.50 + 26.00 = **500.50**.

Wealth looks normal. If row 3 had been rejected, wealth at the price 26.00 would be 424.00 + 3 × 26.00 = 502.00. The gap is only the 1.50 fee, because a sale at the mark price swaps shares for equal cash. The **position** is what is badly wrong: 1 share instead of 3, or instead of 5 if the row was meant as a purchase. From here every price move is earned on the wrong number of shares.

**Check your own work.** If your cash is right and your wealth is wrong, you probably used the old mark. If wealth is out by 1.50 or 3.00, look at the sign of a fee.
