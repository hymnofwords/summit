---
id: QT-P03.FRAME
title: "Queues and depletion"
---

You place a limit order to buy at 9.99. There are already 500 shares waiting at that price. Most venues serve them **first come, first served**. You are at the back of the line.

Will you be served? It depends on a race. Orders **join** the line, **leave** it by cancelling, and are **eaten** by incoming sellers. If the line empties, the price level is gone and the price moves. So the same small process answers two questions at once: **when will the price tick**, and **will my order fill**?

![A queue at the bid and one at the ask, with arrivals, cancellations and executions.](figures/queues.svg)

### The five steps

1. **Birth–death chain.** A line that grows and shrinks by one.
2. **The single queue.** How long until it empties.
3. **Bid and ask together.** Which side goes first.
4. **Zero-intelligence flow.** What random orders alone can produce.
5. **First passage and fills.** The probability you care about.

> [!watch] Simplification
> Here orders have size 1 and arrive without memory. Real flow has neither property. Lesson 5 shows where this breaks.
