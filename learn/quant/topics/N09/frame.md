---
id: QT-N09.FRAME
title: "Hedged volatility P&L"
---

You buy an option at 20% volatility because you expect the share to move more than that. You hedge it so that direction does not matter. The share then really does move at 25%. You are right.

And you lose money.

It happens. The big moves came when your option had drifted far from the strike and had little curvature left; the quiet days came when it had plenty. This topic follows the money step by step, so you can see where it goes.

![A price path with hedge trades marked: selling after rises, buying after falls.](figures/hedge.svg)

### The five steps

1. **Discrete hedging.** The ledger.
2. **Gamma against realised movement.** The daily formula.
3. **Cost bands.** Hedging less to pay less.
4. **Gaps, skew and model risk.** What the formula leaves out.
5. **Review and bias.** Judging your own trade honestly.
