# Lab solution

1. Bond A pays only at one year, so d₁ = 97 ÷ 100 = **0.97**. For bond B take away what the first coupon is worth and look at the rest:

   d₂ = (98.50 − 4 × 0.97) ÷ 104 = **0.909808**

   The spot rates are 1 ÷ 0.97 − 1 = **3.093%** and 0.909808^(−½) − 1 = **4.840%**.

2. Bond A: 100 × 0.97 = 97.00. Bond B: 4 × 0.97 + 104 × 0.909808 = 98.50. If your curve does not give back the prices it came from, stop here.
3. Change of B for one basis point:

| What moves | Change in price |
|---|---|
| only the one-year rate | −0.00038 |
| only the two-year rate | −0.01805 |
| both | **−0.01842** |

The two single changes add up to −0.01843. The tiny rest is curvature.

4. The yield of B is **4.804%**. One basis point more changes the price by −0.01843. Almost the same as moving both rates, and still another question: the yield is **one** blended rate for all payments, and the curve has a rate for each date.
5. Higher rates make later money worth less, so every sign is negative. The two-year rate matters about 48 times more, because it discounts 104 of the 108 you will receive, and it does so for two years.
