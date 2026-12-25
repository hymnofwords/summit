---
id: QT-S02.FRAME
title: "Retries and distributed state"
version: 2
---

You send an order to buy 100 shares. Five seconds pass and no reply comes. Do you send it again?

If the order got lost, sending again gives you the 100 shares you wanted. If only the **reply** got lost, you now own 200. From your chair, the two cases look exactly the same.

On one computer, a step either happens or it does not. Between computers there is a third case: **you do not know**. This topic is about acting safely when you do not know.

### The five steps

1. **Old copies.** A second machine that is a little behind.
2. **Busy keys.** Ten machines, and one of them does all the work.
3. **Lost updates.** Two programs change the same number at once.
4. **Silence.** What to do when no reply comes.
5. **One owner.** Stop a program that does not know it was replaced.

### Can you skip this?

> [!pause] Try it
> Program A runs your account. It freezes for ten seconds, so program B takes over. Then A wakes up and sends an order. A believes it is still in charge. Who must stop that order, and how?

<details class="answer">
<summary>Answer</summary>

Not A, because A does not know. The **ledger** that receives the order must refuse it. Each new owner gets a higher number, and the ledger refuses any number lower than the highest it has seen.

</details>
