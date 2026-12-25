---
id: QT-N06.FRAME
title: "Greeks as a P&L explanation"
---

Yesterday your call was worth 10.45. Today the share is up 2, volatility is up 1 point, and the call is worth **12.11**. You made 1.66. **Where did it come from?**

The answer is a short table: so much from the share moving, so much from that move being large, so much from volatility, so much lost to the passing day. Each line uses a **Greek**, a sensitivity of the option price to one input.

A desk runs this every day. If the table adds up, you understand your risk. If a large piece is left over, something is wrong: a model, a data feed or your assumption about what you hold.

![A bar breakdown of one day's option profit into delta, gamma, vega and theta.](figures/explain.svg)

### The five steps

1. **Delta.** Exposure to the share, and hedging it.
2. **Gamma.** How delta changes.
3. **Theta.** What a day costs.
4. **Vega and rho.** Volatility and rates.
5. **Cross effects and totals.** Adding up a book.

Numbers throughout: share 100, strike 100, one year, rate 5%, volatility 20%, no dividends.
