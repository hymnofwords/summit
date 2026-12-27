---
id: QT-S05.FRAME
title: "Performance engineering"
version: 2
---

You make a program eight times faster. On a test with 10,000 messages it loses three. Two of them were prices that were out of date a moment later. The third was a fill of 500 shares.

From now on your records say that you do not own those 500 shares.

Speed is worth having only if the answer stays the same. So this topic measures two things together, always: how fast, and whether anything changed.

### The five steps

1. **A budget for time.** Which step is slow, and does it matter?
2. **Arranging data.** Do less work instead of working faster.
3. **Measuring.** Find the slow part before you change it, and prove that the result is the same.
4. **Too many messages.** What a queue does to the age of your prices.
5. **The slow few.** Why an average hides the worst moments.

The code in this topic is Python. If you want to go further into speed, the optional C++ track begins with (S07).

### Can you skip this?

> [!pause] Try it
> A program spends 14 seconds reading a file and 0.2 seconds calculating. You make the calculation ten times faster. How much shorter is the whole run?

<details class="answer">
<summary>Answer</summary>

By 0.18 seconds out of 14.2, or about **1%**. The file is the slow part.

</details>
