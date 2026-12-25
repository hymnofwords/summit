---
id: QT-M01.FRAME
title: "Random walks to diffusions"
---

A share typically moves about 1.26% in a day. How much does it typically move in **four** days?

Not 5.04%. About **2.52%**. In sixteen days, about 5%, not 20%. Random movement grows with the **square root** of time, because ups and downs partly cancel.

Option prices, risk limits and the choice of holding period all rest on that one fact. To use it properly we build the standard model of random motion: take a coin-toss walk, make the steps smaller and more frequent in exactly the right proportion, and see what survives. The result is a path that never stops wiggling, however closely you look.

![A random walk seen with a few large steps and then with many small ones.](figures/walk.svg)

### The five steps

1. **Information and adapted choices.** What you are allowed to know when.
2. **Scaled random walks.** Why step size goes as the square root.
3. **Brownian motion.** Its strange and useful properties.
4. **Drift, diffusion and jumps.** The parts of a price model.
5. **Simulation diagnostics.** Making sure the code matches the maths.

> [!watch] A model
> Real prices have fat tails, changing volatility and gaps. This is the baseline you measure those against, not a description of markets.
