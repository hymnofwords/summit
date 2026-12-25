---
id: QT-P08.FRAME
title: "Imbalance and fill models"
---

900 shares are waiting to buy and 100 waiting to sell. Which way is the price likely to move next?

Probably up: the thin side is easier to use up. This is one of the clearest short-term patterns in an order book, and it is surprisingly hard to make money from. The times your buy order fills are **not** a random sample of the times you posted it.

![A heavy bid and a thin ask: the price is more likely to move up next.](figures/book.svg)

### The five steps

1. **Imbalance.** Measuring the two sides and their changes.
2. **Microprice.** A better guess than the midpoint.
3. **Labels.** Saying exactly what you predict.
4. **Fills.** What it is worth when you are actually filled.
5. **Calibration.** Do your probabilities hold up later?

### Can you skip this?

> [!pause] Try it
> Your model says the price will rise. You post a buy order at the bid and it fills. Should you be more or less confident of the rise?

<details class="answer">
<summary>Answer</summary>

**Less.** You were filled because someone sold into you, often just before a fall.

</details>
