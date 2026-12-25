---
id: QT-J01.FRAME
title: "Risk units and capital"
---

Your model says "buy oil". **How many** contracts?

One contract of one market can move a few dozen pounds on a normal day. One contract of another can move thousands. So "buy one of each" is not an equal bet. It is whatever the exchange happened to choose when it designed the contracts.

This topic turns a signal into a position in a fixed order: decide how much money you are willing to see swing, measure how much one contract swings, and divide.

![A forecast passes through a risk budget, the risk of one contract, rounding and limit checks before it becomes a position.](figures/chain.svg)

### The five steps

1. **Forecast versus position.** An opinion is not a number of contracts.
2. **Cash volatility of one contract.** Price, volatility, multiplier and exchange rate.
3. **Volatility target and leverage.** How big the whole swing should be.
4. **Whole contracts and cash limits.** Rounding, small accounts and margin.
5. **Gross, net and margin.** Three ways of saying "how big", which disagree.

### Quick check before you start

> [!pause] Try it
> A position has a standard deviation of 200 pounds a day. You triple the number of contracts. What is the new standard deviation?

<details class="answer">
<summary>Answer</summary>

**600**. Scaling a position scales the standard deviation by the same amount (the variance grows nine times). If that surprised you, revisit E05 lesson 1.

</details>

> [!pause] Try it
> A future is quoted at 80 and one contract has a multiplier of 500. The price rises by 1. What do you make on 2 contracts?

<details class="answer">
<summary>Answer</summary>

2 × 1 × 500 = **1,000**. If you got 2, revisit G01 lesson 2 on multipliers.

</details>
