---
id: QT-F05.FRAME
title: "Inference on dependent returns"
---

You measure a five-day return **every day** for four years. That gives about 1,000 numbers. A thousand observations sounds like strong evidence.

It is worth about **200**. Today's five-day return and yesterday's share four of their five days. You have mostly written the same thing down five times.

Time series are full of this. Returns, volatility and labels carry over from one moment to the next, and the textbook error bar, which assumes each row is fresh, comes out far too narrow. This topic is about getting the width right.

![Five consecutive five-day windows overlap each other heavily.](figures/overlap.svg)

### The five steps

1. **Autocorrelation and variance.** Measuring the carry-over.
2. **Block bootstrap.** Resampling without destroying time.
3. **HAC errors.** A formula for the same problem.
4. **Overlapping observations.** The most common self-deception.
5. **Rolling windows and change.** Signal or wobble?
