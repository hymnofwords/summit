---
id: QT-I08.FRAME
title: "Latent states"
---

A hedger needs to know how many units of an index fund offset one share of a stock. The honest answer is: a number that **moves**, and that nobody can see. All you get is each day's prices, which hint at it through a lot of noise.

A quantity you care about but cannot observe is a **latent state** (latent means hidden). Fair value, the current trend, today's hedge ratio and today's volatility are all examples.

![A hidden state moves from day to day; each day produces one noisy reading of it.](figures/chain.svg)

This topic builds one tool for the job, the **Kalman filter**. It is a loop with two moves: **predict** where the hidden number is, then **correct** that prediction using the new reading. It also keeps track of how unsure it is.

### The five steps

1. **State and observation equations.** Writing down what is hidden and what is seen.
2. **Prediction covariance.** How unsure you are before the next reading.
3. **Innovation and gain.** How far a new reading should move you.
4. **Filtering and smoothing.** What you knew then, and what you know now.
5. **Moving hedge ratios.** The tool applied to a trading problem.

### Can you skip this?

> [!pause] Try it
> You believe a value is 20, with variance 9. A new reading says 30, and the reading has noise variance 9. Where should your estimate go?

<details class="answer">
<summary>Answer</summary>

To **25**. Both sources are equally trustworthy, so go halfway. If you can also say why the new variance is 4.5, and why a smoothed estimate must not be used in a backtest, skim this topic.

</details>
