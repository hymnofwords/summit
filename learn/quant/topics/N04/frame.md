---
id: QT-N04.FRAME
title: "Trees and exercise policy"
---

Parity (N02) told you how call, put, share and cash prices must fit together. It could not tell you what **one** option is worth on its own. For that you need to say something about how the price can move.

A **tree** is the simplest way to say it. Over one step the share can go to one of two prices. Then from each of those, again to one of two. It is crude, but it is enough to price an option, show exactly which shares and cash would copy it, and decide when to exercise early.

### The five steps

1. **One-step replication.** Copy an option with shares and cash.
2. **No-arbitrage interval.** Which trees make sense, and when you get only a range of prices.
3. **Recombining tree.** Many steps, worked backwards.
4. **American backward induction.** Exercise or wait, at every point.
5. **Dividend and grid effects.** What a payout does, and why the number of steps matters.

### One habit for the whole topic

Always work **backwards**. You know what an option is worth on its last day. From there you step back one date at a time, until you reach today.

### Can you skip this?

> [!pause] Try it
> A share is 10. Next month it is either 12 or 8. Ignore interest. A ticket pays 4 if it is 12 and nothing if it is 8. How many shares, and how much borrowed cash, give exactly the same result? What is the ticket worth?

<details class="answer">
<summary>Answer</summary>

**One share and 8 borrowed.** It is worth 12 − 8 = 4 or 8 − 8 = 0. It costs 10 − 8 = **2** today. If you solved that quickly and can also say why the chance of going up never appeared, skim lessons 1 and 3.

</details>
