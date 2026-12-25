---
id: QT-Q01.FRAME
title: "Execution benchmarks"
---

A fund decides to buy 100,000 shares. Buying them all at once would push the price up, so the order is spread over hours.

At the end the average price was 50.40. Was that good? It depends on **what you compare it with**, and each comparison rewards different behaviour.

![A large parent order is cut into small child orders through the day.](figures/parent.svg)

### The five steps

1. **Decision and arrival price.** The fairest starting lines.
2. **TWAP and VWAP.** Averages over the day.
3. **Percentage of volume.** Trade when others trade.
4. **Forecasting volume.** You do not know the day's total.
5. **Completion and urgency.** The cost of what you did not buy.

### Can you skip this?

> [!pause] Try it
> A buyer beats the day's average price by buying only in the first hour, after which the price soared and half the order was left. Good job?

<details class="answer">
<summary>Answer</summary>

**Not shown.** The half that was never bought now costs much more, and the average ignores it.

</details>
