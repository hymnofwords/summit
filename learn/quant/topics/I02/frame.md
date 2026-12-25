---
id: QT-I02.FRAME
title: "Structure and decomposition"
---

Daily trading volume jumps about. But part of the jumping is on a timetable: Mondays are quiet, expiry Fridays are huge, the weeks before a holiday thin out. On top of that sits a slow drift, and on top of that real surprise.

If you can **peel** the series into those layers, two things get easier. The predictable parts can be forecast by simple rules, and what is left over is where anything interesting lives.

![A series split into a smooth trend, a repeating season and a small remainder.](figures/layers.svg)

### The five steps

1. **Calendars and transformations.** Put the data on a fair footing.
2. **Decomposition.** Trend, season, remainder.
3. **STL and features.** A more robust split, and numbers describing a series.
4. **Regressors and Fourier terms.** Telling the model about the calendar.
5. **Back-transformation bias.** A trap when you undo a log.

> [!watch] One rule above all
> A forecast may only use what was known then. Many smoothing methods use both sides of each point, which means the **future**.
