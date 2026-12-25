---
id: QT-I05.FRAME
title: "Conditional volatility"
---

Is tomorrow's market going up or down? Very hard to say.

Is tomorrow going to be a **big** day or a quiet one? That you can say something about. After a violent day the next few are usually violent too. After a calm week, calm tends to continue.

This is one of the most useful regularities in finance, because position size, option value and risk limits all depend on **how much** things may move, not on which way.

![Returns over time, small for a stretch, then large in a burst, then settling.](figures/cluster.svg)

### The five steps

1. **Measuring volatility.** From closes, ranges and intraday data.
2. **Clustering.** Seeing it, testing it, modelling it.
3. **EWMA and GARCH.** Two simple recursions that work.
4. **Asymmetry and tails.** Falls and rises are not alike.
5. **Horizons and scoring.** Looking further, and judging forecasts.

**The rule throughout:** the forecast for tomorrow may use only what is known tonight.
