---
id: QT-P09.FRAME
title: "Transaction-level econometrics"
---

Look at daily prices of a busy share and a quiet one. The busy one seems to **lead**: what it does today, the quiet one does tomorrow. A trading strategy?

Often not. The quiet share's "closing price" may be a trade from 2 pm. Its reaction to the afternoon's news shows up in **tomorrow's** price only because nobody had traded it yet. You could not have bought at that stale price.

Trade-by-trade data is full of such effects: patterns made by **when and how things were recorded**.

![Trades of two shares on a timeline, the second trading rarely.](figures/clocks.svg)

### The five steps

1. **Non-synchronous sampling.** Prices from different moments.
2. **Spread-induced covariance.** Bounce between bid and ask.
3. **Discrete tick moves.** Prices that change in steps.
4. **Duration models.** The time between trades.
5. **Joint models.** Price, size and time together.
