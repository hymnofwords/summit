---
id: QT-T06.FRAME
title: "Electronic trading desk"
---

Your simulated market maker earns money beautifully. Then you discover it assumed that every time the price touched your quote, you were filled first.

In a real queue you are often last, and you get filled mostly when the price is about to move **through** you. Change that one assumption and the profit can turn into a loss.

This topic puts the whole desk together against a simulated market: rebuild the book, decide what really filled, quote, take a beating from load and failures, and check you behaved properly.

![A loop: messages build the book, the book drives quotes, quotes produce fills and inventory.](figures/loop.svg)

### The five steps

1. **Message reconstruction.** The book from events.
2. **Queue validation.** Would you have been filled?
3. **Quoting and execution.** Prices, inventory and markouts.
4. **Load and failures.** Behaviour when things break.
5. **Fairness review.** Fair conduct and fair testing.
