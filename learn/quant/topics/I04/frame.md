---
id: QT-I04.FRAME
title: "Linear dynamics"
---

Today's value often leans on yesterday's. Or on yesterday's **surprise**. Put those two ideas together in different amounts and you get the standard family of time series models: AR, MA, ARIMA, exponential smoothing.

They are small: a handful of numbers. That is their strength. With noisy data a small model that is roughly right usually beats a large one that fits every wiggle.

The skill is not running the software. It is **reading the fingerprints** that say which model fits, and noticing when the answer is nonsense.

![Bars showing correlation at increasing lags, one set fading gradually and one stopping after the first.](figures/acf.svg)

### The five steps

1. **Lag operators and autocovariance.** The language.
2. **AR and MA.** Two ways of remembering.
3. **Differencing and ARIMA.** Handling wandering and seasons.
4. **Exponential smoothing.** Weighting the recent more.
5. **Regression with serial errors.** Adding outside variables.
