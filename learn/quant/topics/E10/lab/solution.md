# Lab solution

1. Limits 1 to 10, value 5.5. You are 1 from value on each side, so **+1 per customer**.
2. An informed customer who knows "high" values the ticket at 8 and buys at 6.5; "low" means 3 and they sell at 4.5. You lose 1.5 to each. Per customer: 0.75 × 1 − 0.25 × 1.5 = **+0.375**.
3. With half-width h: 0.75h = 0.25 × (2.5 − h), so h = 0.625. **4.875 bid, 6.125 ask.**
4. **6.125**, which is why it was the ask. (Chance of high given a buy is 0.625.)
5. Faces 2, 4, 6, 8, 10: value **6**. Low (2, 4) averages 3, high (6, 8, 10) averages 8, with chances 0.4 and 0.6. Given a buy, high has chance 5/7, so ask = **6.57**. Given a sell, high has chance 9/19, so bid = **5.37**. The two distances from 6 are no longer equal.
6. Short 3 gives a shift of −0.2 × (−3) = +0.6. Quote **5.97 at 7.17**.

### Round 4 · Noisy signal (`80%` accurate, `25%` informed)

7. `E[die | signal = "high"] = 0.8 × 8 + 0.2 × 3 =` **`7.0`**. `E[die | signal = "low"] = 0.8 × 3 + 0.2 × 8 =` **`4.0`**.
8. At `4.5 / 6.5`: an informed customer buys on `"high"` (dealer loses `7.0 − 6.5 = 0.5`) and sells on `"low"` (dealer loses `4.5 − 4.0 = 0.5`). Profit per customer: `0.75 × 1.0 − 0.25 × 0.5 =` **`+0.625`** (higher than Round 2's `+0.375`, because the signal is weaker).
9. Break-even half-width `h`: `0.75 h = 0.25 × (1.5 − h) → h =` **`0.375`**, quote **`5.125` bid / `5.875` ask**.
10. **Failure case:** Quoting `5.5 ± 0.25` (`5.25 / 5.75`) earns `0.75 × 0.25 − 0.25 × 1.25 =` **`−0.125` per customer** — losing steadily because the spread does not pay for informed selection.

Round 5 is left open for your own derivation.
