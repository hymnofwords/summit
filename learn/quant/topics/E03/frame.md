---
id: QT-E03.FRAME
title: "Discrete variables"
---

"Roll two dice. A ticket pays the **larger** of the two numbers. What would you pay for it?"

One die averages 3.5, so the larger of two must be worth more. But how much more? 4? 5? Guess now, then find out exactly in lesson 2.

A **random variable** is a number that an uncertain process will produce: the larger die, the number of your orders that fill, the number of trades arriving in the next minute. When it can only take separate values such as 0, 1, 2, it is **discrete**. A handful of standard shapes cover a surprising number of trading questions, provided you choose the right one.

![Bars show the chance of each value of the larger of two dice, rising from 1 in 36 to 11 in 36.](figures/max.svg)

### The five steps

1. **Mass function and cumulative function.** Listing the chances.
2. **Indicators and linearity.** Means without the full list.
3. **Bernoulli and binomial.** Successes in a fixed number of tries.
4. **Geometric and negative binomial.** Tries until success.
5. **Hypergeometric and Poisson.** Sampling without replacement, and arrivals in time.

### Choosing, at a glance

| You count | In | Shape |
|---|---|---|
| successes | a fixed number of independent tries | binomial |
| tries | until the first success | geometric |
| successes | a sample drawn without replacement | hypergeometric |
| arrivals | a stretch of time, at a steady rate | Poisson |
