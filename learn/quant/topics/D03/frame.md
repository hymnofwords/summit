---
id: QT-D03.FRAME
title: "Accumulation and integration"
---

Shares are trading at 100 per minute at the open, and the pace climbs steadily to 300 per minute ten minutes later. How many shares traded in those ten minutes?

It is not 100 × 10, and it is not 300 × 10. The rate kept changing. You need to add up "rate × a little bit of time" across the whole stretch. That adding up is **integration**.

It is the partner of D01. There you had a total and asked how fast it was changing. Here you have the speed of change and ask for the total. The same tool later gives you interest from a changing rate, the average price of a day's trading, and probability from a density.

![The area under a rising rate line from minute 0 to minute 10 is the total traded.](figures/area.svg)

### The five steps

1. **Sums and area.** Slice, multiply, add.
2. **The fundamental theorem.** Why undoing a derivative gives the total.
3. **Substitution.** Changing the variable, and the units with it.
4. **Weighted averages and flows.** Average price, piecewise rates, densities.
5. **Numerical integration.** When there is no neat formula, and how wrong you are.

> [!pause] Guess first
> For the story above, how many shares?

<details class="answer">
<summary>Answer</summary>

**2,000.** The pace rose evenly from 100 to 300, so it averaged 200 per minute for 10 minutes.

</details>
