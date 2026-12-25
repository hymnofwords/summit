---
id: QT-L07.FRAME
title: "Discrete and fast rules 25-27"
---

Your model says: hold 0.4 of a contract in this market, 0.4 in that one, 0.3 in another. You cannot. Contracts come whole. With modest capital, simple rounding gives zero everywhere, and your carefully diversified system holds nothing.

A second problem appears at the other end. A fast rule that buys dips and sells rallies looks wonderful on daily closes, and then meets reality: orders that do not fill, costs on every turn, and the one day the dip keeps dipping.

![A continuous ideal position and the whole-contract staircase that tracks it.](figures/steps.svg)

### The five steps

1. **Choosing whole contracts.** The best integer portfolio.
2. **Tracking error and costs.** How close is close enough.
3. **Fast reversal.** Trading small swings with resting orders.
4. **Safer entry.** Guards against the bad cases.
5. **Liquidity and size.** How much the market can take.
