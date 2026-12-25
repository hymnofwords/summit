---
id: QT-G08.FRAME
title: "Two backtest engines"
version: 2
---

A backtest is a claim: "had I followed this rule, I would have ended with this much." One small slip in timing can turn a losing rule into a winner, and the chart will look just as smooth.

One defence is to build the test **twice, in two different ways**, and compare them day by day. A quick one that works on whole columns, and a slow one that lives through each day with a cash account.

![Two engines and a hand ledger each produce wealth by day, and the first row that differs is found.](figures/three-witnesses.svg)

### The five steps

1. **The clock.** When you know, when you order, when you own.
2. **Columns.** The fast engine.
3. **Events.** The slow engine, with cash.
4. **Limits.** What happens when you cannot pay or cannot get out.
5. **Compare.** Find the first row that differs, and do not trust agreement too much.

### Can you skip this?

> [!pause] Try it
> Your rule needs today's closing price of 100 to decide to buy. Tomorrow opens at 110 and you sell at 111. What did you make on one share?

<details class="answer">
<summary>Answer</summary>

**1**, before fees. The jump from 100 to 110 happened while you owned nothing.

</details>
