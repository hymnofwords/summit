---
id: QT-S04.FRAME
title: "Paper order management"
version: 2
---

On 1 August 2012 the trading firm Knight Capital switched on new software. In the first 45 minutes of the day it sent more than 4 million orders while trying to carry out 212 orders from customers. The firm lost more than 460 million dollars.

The mistake was not in a trading idea. It was in the part that sends orders.

That part is called the **order management system**. It stands between a decision and the market. You can build one for a **paper** account, where the money is not real, and break it on purpose until it holds.

### The five steps

1. **Before sending.** Checks that can say no.
2. **While waiting.** Money that is promised but not yet spent.
3. **Afterwards.** Compare your books with the broker's.
4. **Stopping.** Halt, cancel, restart, and the gate before you resume.
5. **Loose ends.** Every open problem has a name on it.

### Can you skip this?

> [!pause] Try it
> Your program crashed and is back. Your cash and your shares match the broker's. The broker also shows one open order that your program does not know. May you start trading again?

<details class="answer">
<summary>Answer</summary>

**No.** That order can fill at any moment and change both numbers. Cash, shares **and** open orders must match first.

</details>
