---
id: QT-A09.FRAME
title: "Model language and evidence"
---

A research note says:

$$q^*_t = 10 \times \mathbf{1}\left[C_t > \frac{1}{3}\sum_{k=0}^{2} C_{t-k}\right]$$

It looks like it needs a mathematician. In plain words it says: "after today's close, **want 10 shares if the price is above its three-day average, otherwise want none**".

Trading research is written in this compressed language. You need to unpack it without guessing, because a wrong guess about one small letter below the line can let tomorrow's price sneak into today's decision. Then the test looks brilliant and the real trading loses.

This topic teaches you to read the symbols, and then to ask the second question: **where did each number come from, and did we have it in time?**

### The five steps

1. **Symbols, small labels and units.** What a letter stands for.
2. **Equations in time.** Which day each number belongs to.
3. **Indicators, sums and products.** Three symbols that do most of the work.
4. **Where numbers come from.** Source, age and permission.
5. **A four-line rule, rebuilt.** Words, ledger, pseudocode.

### Can you skip this?

> [!pause] Try it
> A rule computes a signal from today's closing price and assumes you bought at that same closing price. What is wrong?

<details class="answer">
<summary>Answer</summary>

You only know the close **once it has happened**. Unless you can show a way to decide before it and still trade at it, the first price you can honestly use is a later one.

</details>
