---
id: QT-O06.FRAME
title: "Exotics and alternative models"
---

An ordinary call only cares where the price **ends**. Many real contracts care about the **journey**: the average price, the highest price, or whether a level was ever touched.

Two paths that end at the same place can then pay completely different amounts. The model has to get the journey right, not just the destination, and that is much harder.

![Two paths end at the same price but one of them crossed a barrier on the way.](figures/paths.svg)

### The five steps

1. **Average, barrier, lookback.** Payoffs that remember.
2. **Digitals and monitoring.** Jumps in payoff, and how often you look.
3. **Jumps and changing volatility.** Beyond one constant number.
4. **Employee options.** Vesting, early exercise, dilution.
5. **Real options.** The value of being able to stop.

### Can you skip this?

> [!pause] Try it
> A contract is cancelled if the price ever touches 90. You check prices only on Fridays. Is it worth more or less than one checked every second?

<details class="answer">
<summary>Answer</summary>

**More.** Dips during the week go unnoticed, so it is cancelled less often.

</details>
