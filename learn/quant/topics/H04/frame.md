---
id: QT-H04.FRAME
title: "Selection and overfitting"
version: 2
---

We made 200 trading rules that guess at random and scored each on one year of data. The best one had a yearly Sharpe ratio of about **2.8**. In the next year, winners like it averaged **0**.

Nobody cheated. We only looked at many things and kept the best one.

Most backtests are chosen this way, by a computer or by a person trying one more idea. This topic shows how to tell a discovery from a lucky pick.

### The five steps

1. **Inputs.** Do they mean the same thing over time, and are they useful?
2. **Search.** What an optimiser really does.
3. **Settings together.** Why changing one at a time misleads.
4. **The winner.** Compare it with the best of nothing.
5. **Before you believe it.** Neighbours, reasons and fresh data.

### Can you skip this?

> [!pause] Try it
> You test 100 worthless rules. Each has a 5% chance of passing by luck. How many pass, on average?

<details class="answer">
<summary>Answer</summary>

**5.** And the chance that at least one passes is above 99%, if the tests do not depend on each other.

</details>
