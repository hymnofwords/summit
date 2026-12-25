---
id: QT-P02.FRAME
title: "Intraday market quality"
---

"Is this market good to trade in?" has several answers: how wide is it, what did trades really cost, and how much of that did the liquidity provider keep?

The measurements are easy to compute and easy to get wrong. The answer changes with the time of day, with how you count time, and with how often you sample prices.

![Spread and volume are high at the open, fall in the middle of the day and rise again into the close.](figures/day.svg)

### The five steps

1. **Clocks.** Count seconds, trades or shares.
2. **The daily pattern.** Compare like with like.
3. **Tick size.** When the price grid binds.
4. **Three spreads.** Quoted, effective, realised.
5. **Gaps, jumps and noise.** Why sampling faster can mislead.

### Can you skip this?

> [!pause] Try it
> The true value of a share never changes. Trades alternate between the bid and the ask. Does the trade price look volatile?

<details class="answer">
<summary>Answer</summary>

**Yes.** It jumps by the spread every time, although nothing about the value moved.

</details>
