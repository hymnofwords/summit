---
id: QT-F04.FRAME
title: "Regression as a risk model"
---

You own 100,000 of one share. The whole market drops 2% today. How much should you expect to lose, and how much of your daily wobble has nothing to do with the market at all?

A regression answers both. It splits each day's return into a part that **follows** something you can name, and a part that is **left over**. The first you can hedge. The second you must hold or size down.

Read that way, regression is not a crystal ball. It is an accounting of exposure, and like any account it can be fiddled by a single odd day, a missing variable or an error bar that is far too small.

![Points of share return against market return with a fitted line. Vertical gaps are the residuals.](figures/fit.svg)

### The five steps

1. **Simple regression.** One driver, a slope and a leftover.
2. **Multiple regression.** Several drivers, each holding the others fixed.
3. **Residual diagnostics.** What the leftovers tell you.
4. **Robust errors.** Error bars that survive messy data.
5. **Categories, interactions and logs.** Bending a straight line honestly.
