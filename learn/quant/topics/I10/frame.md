---
id: QT-I10.FRAME
title: "Operational forecasting"
---

A desk has to work a large order tomorrow. How many shares will trade, on which venue, at what time of day? If the guess is too high, the order is pushed into a thin market and moves the price. If it is too low, the order does not finish.

Volume, message counts, order counts and staff workload are **operating** forecasts. They are usually easier to predict than returns, because people and exchanges keep timetables. But they bring their own trouble:

- several timetables at once (time of day, day of week, time of month),
- a trend that bends,
- places where most of the numbers are **zero**,
- totals that must equal the sum of their parts.

![One total splits into two venues, and each venue splits into three times of day.](figures/levels.svg)

### The five steps

1. **Several seasonal clocks.** Describing repeating patterns with a few waves.
2. **Trend, season, events.** Building a forecast from parts you can read.
3. **Zeros and limits.** Rare trades, and numbers that cannot go below 0 or above 1.
4. **Groups and combinations.** Making the parts add up, and averaging two forecasts.
5. **Choosing by features.** Deciding which method each series should get.

You already have the basics: splitting a series into layers and Fourier terms (I02), smoothing and ARIMA (I04), and reconciliation (I06). Here they are put to work together.

### Can you skip this?

> [!pause] Try it
> A venue had no block trade in 9 of the last 10 half hours. You forecast 0 every time and your average absolute error is very low. Is that a good forecast?

<details class="answer">
<summary>Answer</summary>

**Not for planning.** It says no block will ever trade, so the expected total is 0, which is too low. Lesson 3 explains why this error measure rewards it.

</details>
