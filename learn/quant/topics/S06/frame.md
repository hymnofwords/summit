---
id: QT-S06.FRAME
title: "Operations and model governance"
version: 2
---

On Wednesday your paper account loses 2,000. That is five times a normal bad day. Nothing in the market looks unusual.

After three hours somebody remembers: "I changed one line on Tuesday at 17:40. It was only a small thing." Nobody wrote down which line. The old file is gone.

The change may even be harmless. The trouble is that you cannot find out, and you cannot go back.

This topic is about running a strategy for months: what to write down, what to watch, and what to do on a day like that Wednesday.

### The five steps

1. **Changing it.** A record of every change, and a way back.
2. **Watching it.** Is the data still the kind the model learned from?
3. **Explaining it.** Why paper earns less than the backtest.
4. **A bad day.** Stop, keep the evidence, rebuild the day, go back.
5. **Ending it.** Switch off a strategy, and delete what must be deleted.

### Can you skip this?

> [!pause] Try it
> A new version has bought 200 shares by mistake. You go back to the old version. Its tests pass. Is the incident over?

<details class="answer">
<summary>Answer</summary>

**No.** Going back changes the program, not the position. You still own the 200 shares, and somebody has to decide what to do with them. You also do not know yet why the tests of the new version missed the fault.

</details>
