# Lab · Is it really mispriced?

Build a synthetic forward from option quotes, then test three sets of quotes.

Setup for all three: European options, strike 60, D = 0.975, no dividend. The share is 61.20 bid, 61.24 ask. Fees per unit: 0.03 for each option leg, 0.01 for the share leg. Assume you can borrow and lend at the rate inside D.

| Set | Call bid / ask | Put bid / ask |
|---|---|---|
| A | 4.00 / 4.20 | 1.22 / 1.32 |
| B | 4.40 / 4.50 | 1.20 / 1.26 |
| C | 4.02 / 4.10 | 1.18 / 1.22 |

1. For each set, find the price at which you can buy and sell the synthetic forward.
2. Using middle prices only, how far is C − P from S − K × D?
3. Now use executable sides. Write out the conversion and the reversal for each set, and the result today of each, before and after fees.
4. For each set say: trade, or leave it. Name what made the screen gap disappear.
5. For any trade you keep, show the cash at expiry prices 45 and 75. Then list two things that could still go wrong.
