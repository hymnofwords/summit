---
id: QT-N05.FRAME
title: "Continuous pricing"
---

In N04 you priced an option on a tree. Shrink the steps without limit and the tree becomes a single formula, **Black–Scholes–Merton**.

For a share at 100, a call with strike 100, one year, 5% rates and 20% volatility, it gives **10.45**.

Notice what you did **not** have to supply: any opinion about whether the share will go up. The formula is the cost of copying the option by trading the share and cash, adjusting all the time. Five inputs, of which four can be read off and one, volatility, cannot. That one is where the argument is, so traders usually quote the price **as** a volatility.

![The call price curves above its payoff at expiry and approaches it.](figures/curve.svg)

### The five steps

1. **Self-financing replication.** Copying the option.
2. **The pricing equation.** What the copy forces the price to obey.
3. **Lognormal expectation.** The same answer as an average.
4. **Carry and dividends.** Holding costs and income.
5. **Implied volatility.** Running the formula backwards, carefully.

> [!watch] Assumptions
> Constant volatility and rate, no jumps, continuous costless trading, short selling allowed, exercise only at expiry. Real markets break several.
