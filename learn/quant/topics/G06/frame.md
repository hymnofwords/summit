---
id: QT-G06.FRAME
title: "Order state machine"
version: 2
---

You press Cancel. Is the order gone?

Not yet. Your message is still on its way to the exchange, and the order can fill while it travels. A program that writes "cancelled" at once now has the wrong cash, the wrong shares, and money it thinks it can spend twice.

An order goes through stages, and only certain messages move it from one to the next. Writing those stages down is called a **state machine**.

### The five steps

1. **Before sending.** Checks, reserved cash and an order ID.
2. **The answer.** Yes, no, or silence.
3. **Part by part.** Filled, cancelled and still working.
4. **Crossing messages.** A fill that meets a cancel.
5. **Once only.** Repeated messages and daily comparison.

### Can you skip this?

> [!pause] Try it
> You have an order to buy 10 at 100, and 1,000 of cash is reserved for it. You send a cancel. Before any reply, how much of the 1,000 may you use for another order?

<details class="answer">
<summary>Answer</summary>

**None.** The order may be filling at this moment.

</details>
