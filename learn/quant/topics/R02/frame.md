---
id: QT-R02.FRAME
title: "Frame · Weights and transformations"
level: L2
version: 2
status: numerically_verified
---

You have clean labels. Two problems remain before fitting a model.

**The rows repeat each other.** If you take a new five-day trade every day, neighbouring trades share four of their five days. Twenty such rows from one crash describe a single crash, not twenty.

**The inputs are awkward.** Raw prices wander off to levels the model has never seen. Plain returns stay in a familiar range but forget where the price was last month.

### The five steps

1. **Event concurrency.** Count how many labels are active on each bar.
2. **Uniqueness and sequential bootstrap.** Turn that count into a weight, and into a fairer way of drawing rows.
3. **Time decay and class weighting.** Give old rows less weight, and stop the model from ignoring a rare class.
4. **Fractional differencing.** A middle road between prices and returns.
5. **Entropy, structural and book features.** Three more kinds of input, and what they do not tell you.

One test covers all of them: **add new rows at the end of the data. Nothing calculated for earlier rows may change.**
