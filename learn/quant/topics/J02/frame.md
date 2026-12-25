---
id: QT-J02.FRAME
title: "Blending forecasts"
---

You have two signals on the same market. One says **buy**, the other says **sell**. What do you hold?

You cannot hold two positions in one market for two reasons. You need **one** number. This topic builds that number in small, checkable steps, and then stops it from making you trade all day.

![Raw signals are scaled, capped, averaged with weights, rescaled, capped again and only then turned into a position.](figures/pipeline.svg)

J01 gave you the scale: a forecast of +10 is a normal-strength buy, −10 a normal-strength sell, and +20 or −20 the strongest allowed. Here you learn how to get signals onto that scale and how to mix them.

### The five steps

1. **One common scale.** Make signals comparable.
2. **Cap extreme values.** No single reading gets unlimited say.
3. **Forecast correlation.** Find out which signals are really the same opinion.
4. **Weights and the diversification multiplier.** Mix them, then restore the scale.
5. **Trade bands.** Ignore changes too small to be worth paying for.

### Quick check before you start

> [!pause] Try it
> The daily risk budget gives 20 contracts at a forecast of +10. How many do you hold at a forecast of −5?

<details class="answer">
<summary>Answer</summary>

**Sell 10** (that is, −10). If that surprised you, revisit J01 lesson 1.

</details>

> [!pause] Try it
> Two bets each have a standard deviation of 100 and a correlation of 0. Is the standard deviation of both together 200?

<details class="answer">
<summary>Answer</summary>

**No, about 141.** The variances add (10,000 + 10,000), and the square root of 20,000 is 141. If that surprised you, revisit E05 lesson 2.

</details>
