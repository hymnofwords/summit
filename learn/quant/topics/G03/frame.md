---
id: QT-G03.FRAME
title: "Price transformations"
---

C09 showed that a split or a dividend moves a share price without creating or destroying wealth. Your data does not know that. A raw price series shows a 50% crash on a split day, and a strategy will happily "buy the dip".

The cure is to **transform** prices. The danger is that the cure brings its own errors, and one of them quietly lets your backtest see the future.

![A raw price series jumps down at a split while the adjusted series stays continuous.](figures/jump.svg)

### The five steps

1. **Raw and adjusted.** Two series for two jobs.
2. **Splits.** Ratios for both price and quantity.
3. **Dividends.** Who is owed, and when it is paid.
4. **Total return and currency.** One number for what you really earned.
5. **Adjustment leakage.** How adjusted data tells you the future.

### Can you skip this?

> [!pause] Try it
> A share closes at 90, then at 31 the next day after a three for one split. What was the return?

<details class="answer">
<summary>Answer</summary>

31 × 3 = 93, and 93 ÷ 90 − 1 = **+3.33%**, not −65.6%.

</details>
