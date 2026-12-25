---
id: QT-O03.FRAME
title: "Models of the curve"
---

Today's yield curve tells you the price of money for every date. So is anything left to model?

Here is a bond paying 5 a year for two years, which the issuer may buy back ("call") at 100 after one year. Two models both reproduce **today's** bond prices perfectly. One values the callable bond at **100.72**, the other at **100.26**.

Same curve, different prices. The curve says where money is expected to cost what. It says nothing about **how much that could change**, and a right to choose later is worth exactly as much as things can change.

![Two trees with the same starting rate; one spreads rates more widely than the other.](figures/trees.svg)

### The five steps

1. **Short-rate dynamics.** One random rate that generates the whole curve.
2. **Mean reversion and negative rates.** How rates are allowed to move.
3. **Fitted trees.** Matching today exactly.
4. **Forward-rate drift.** What no-arbitrage forces.
5. **Market models and several curves.** Modelling what is actually traded.
