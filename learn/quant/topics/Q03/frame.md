---
id: QT-Q03.FRAME
title: "Mixing limit and market orders"
---

You must buy 10,000 shares by 4 pm. Bid 9.99, ask 10.01.

Cross the spread now and you pay 10.01: certain, and a penny above the middle. Or post a buy at 9.99 and wait: perhaps you save two pennies a share. Or perhaps nobody sells to you, the price climbs, and at 3:59 you pay 10.08.

Real execution mixes both, and keeps changing the mix as time runs out.

![A decision path: post a limit order, then either fill or cross later at a worse price.](figures/choice.svg)

### The five steps

1. **Fill intensity.** How likely is a fill at a given price?
2. **Queue uncertainty.** Your place in line, and partial fills.
3. **Opportunity cost.** The price of not filling.
4. **Cancel and catch up.** When to stop waiting.
5. **Volume targeting.** Trading in step with the market.
