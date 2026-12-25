---
id: QT-N08.FRAME
title: "Surface and smile risk"
---

Black–Scholes assumes one volatility for a share. Then look at real quotes: the option with strike 90 implies 24%, strike 100 implies 20%, strike 110 implies 18%. And three months implies something different from one year.

The share has one future. The market is telling you that the simple model's picture of it is wrong, and by how much at each point. Collect all these numbers and you get a **surface**: volatility against strike and expiry.

![A downward sloping smile curve of implied volatility across strikes for two expiries.](figures/smile.svg)

### The five steps

1. **Coordinates.** How to label a point so different options can be compared.
2. **Skew and term structure.** The shape and what it says.
3. **Interpolation.** Filling the gaps between quotes.
4. **Consistency.** Shapes that would allow free money.
5. **Scenarios.** How the surface moves when the share does.
