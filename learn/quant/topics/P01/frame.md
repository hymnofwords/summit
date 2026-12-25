---
id: QT-P01.FRAME
title: "Matching and reconstruction"
---

C02 showed matching by hand. Now you write the programs, and there are **two** of them.

The **matcher** belongs to the exchange. It receives orders, decides who trades and announces what happened. The **reconstructor** belongs to you. It reads those announcements and rebuilds the book on your own machine.

If your copy drifts from the real book, every signal you compute from it is wrong, and nothing crashes to tell you.

![Orders go into the exchange matcher, messages come out, and your program rebuilds the book from them.](figures/two.svg)

### The five steps

1. **Orders and participants.** What the matcher accepts.
2. **Priority and depth.** The data structure.
3. **Messages.** Add, execute, cancel, replace.
4. **Gaps and snapshots.** What to do when a message goes missing.
5. **Auctions, hidden size and feeds.** What you cannot see.

### Can you skip this?

> [!pause] Try it
> You know 300 shares are waiting at a price. Your order joined before 100 of them. Can you tell that from the total?

<details class="answer">
<summary>Answer</summary>

**No.** A total says nothing about who is where in the queue.

</details>
