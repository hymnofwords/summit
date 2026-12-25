---
id: QT-B08.FRAME
title: "Clocks in data"
version: 2
---

Many backtests that look brilliant have one thing wrong: they use a number a few minutes, or a few weeks, before anyone could have read it.

Nothing crashes when this happens. The table looks normal. The profit is simply not real.

### The five steps

1. **Three times.** When it happened, when it was published, when you could trade.
2. **Time zones.** One hour that happens twice.
3. **Bars.** A bar is finished at its end, not its start.
4. **Windows.** Averages that look only backwards.
5. **Matching.** Give each decision the right signal, or none.

### Can you skip this?

> [!pause] Try it
> A bar covers trades from 09:30:00 up to, but not including, 09:35:00. When is its closing price known?

<details class="answer">
<summary>Answer</summary>

At **09:35**. A table that stamps this bar 09:30 can hand you the close five minutes early.

</details>
