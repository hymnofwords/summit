# Lab solution

K × D = 58.50. Middle share price 61.22, so fair C − P is 2.72. Total fees for three legs: 0.07.

| Set | Synthetic sell / buy | Middle gap | Conversion before / after fees | Reversal before / after fees |
|---|---|---|---|---|
| A | 62.75 / 63.06 | +0.11 | −0.06 / −0.13 | −0.28 / −0.35 |
| B | 63.22 / 63.38 | +0.50 | +0.40 / +0.33 | −0.60 / −0.67 |
| C | 62.87 / 62.99 | +0.14 | +0.06 / −0.01 | −0.22 / −0.29 |

Conversion: sell call at bid, buy put at ask, buy share at ask, borrow 58.50. Reversal: buy call at ask, sell put at bid, sell share at bid, lend 58.50.

- **A:** leave it. The gap vanishes inside the spread.
- **B:** trade the conversion.
- **C:** leave it. The gap survives the spread but not the fees.

Set B at expiry: the share, the put and the sold call always add to 60, which repays the loan (58.50 / 0.975 = 60). At 45: 45 + 15 − 0 − 60 = 0. At 75: 75 + 0 − 15 − 60 = 0.

Still at risk: filling only some legs, stale quotes, a dividend you did not know about, a borrowing rate different from D, or American exercise if the contract turns out not to be European.
