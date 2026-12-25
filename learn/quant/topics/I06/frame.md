---
id: QT-I06.FRAME
title: "Multiple time series"
---

Two share prices have moved together for a year. You want to buy the one that looks cheap and sell the one that looks dear. Will the gap between them close, or was it never tied down at all?

Until now you mostly modelled one series at a time (I03, I04). Here several series move together, and three new questions appear:

- Does yesterday's move in one help to forecast the other?
- How does a surprise in one spread to the others over the next few days?
- Is there a combination of them that keeps coming back?

Each has a tempting shortcut that fails. The best known is "they are highly correlated, so the gap must close". It does not follow.

### The five steps

1. **Lead–lag.** Testing whether one series helps predict another, and what that does not show.
2. **VAR and impulse response.** Several series that feed each other.
3. **Cointegration.** Wandering series with a gap that does not wander.
4. **Rank and hedge ratio.** How many stable gaps there are, and how to size them.
5. **Reconciliation.** Forecasts for parts and totals that agree.

### Can you skip this?

> [!pause] Try it
> Two prices have a correlation of 0.99 over five years. Does that prove their difference stays in a band?

<details class="answer">
<summary>Answer</summary>

**No.** Two prices can rise together for years while the gap between them drifts further and further. Lesson 3 shows how.

</details>

If you need a refresher: AR models are in I04, unit root tests in I03, and least squares in D06.
