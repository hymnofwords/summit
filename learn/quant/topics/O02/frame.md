---
id: QT-O02.FRAME
title: "Rate options and measure choice"
---

A company borrows at a floating rate and fears it will rise. It buys protection that pays whenever the rate goes above 4%. What is that protection worth?

It looks like a call option, and you priced those in N05. But there is a knot: the discount rate and the thing you are betting on are **both interest rates**, and they move together. You cannot pull the discounting outside the average as if it were a constant.

The way out is one of the neatest moves in finance: measure values in a different "money", chosen so that the awkward part disappears. This is the change of numeraire from M03, put to work.

![A cap is a strip of separate caplets, one for each interest period.](figures/strip.svg)

### The five steps

1. **Forward measures.** Pick the money that removes the knot.
2. **Caps and floors.** Protection, one period at a time.
3. **Swaptions.** The right to enter a swap.
4. **Black versus normal.** Two languages for one price.
5. **Adjustments.** When the forward is not the expected value.
