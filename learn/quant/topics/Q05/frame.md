---
id: QT-Q05.FRAME
title: "Joint execution and structure"
---

On your screen, a share is offered at 10.00 on one exchange and bid at 10.02 on another. Buy here, sell there, two cents, no risk.

You send both orders. The buy fills. The sell does not: that 10.02 had gone before your order arrived. Now you own shares you never wanted, and the price is falling.

A trade with two parts is only safe when **both** happen. This topic is about the gap between them.

![Two venues with orders travelling at different speeds, one arriving after the quote has gone.](figures/legs.svg)

### The five steps

1. **Correlated legs.** Trading two related things.
2. **Imbalance-aware execution.** Timing with the book.
3. **Routing.** Choosing where to send.
4. **Latency.** Acting on an old picture.
5. **Stability and fairness.** Your effect on the market, and the rules.
