---
id: QT-I01.FRAME
title: "Forecast baselines"
---

A model predicts tomorrow's share price and is wrong by only **0.8%** on average. Impressive?

Say "tomorrow's price will equal today's" and you are also wrong by about 0.8%. The model has learned nothing. It looks accurate because prices do not move much in a day.

Every forecast needs an opponent: a rule so simple that beating it means something. This topic builds those opponents, and the scorecard to compare them with.

![A price series with three simple forecasts fanning out from the last point.](figures/baselines.svg)

### The five steps

1. **Trend, season and horizon.** What shape is there to forecast?
2. **Naive, drift and seasonal rules.** The opponents.
3. **Residuals.** What is left after a forecast.
4. **Error measures.** Scoring points and ranges.
5. **Judgement.** Overrides, and keeping them honest.
