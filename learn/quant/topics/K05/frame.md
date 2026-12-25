---
id: QT-K05.FRAME
title: "Intraday and event rules"
---

Some trading ideas are tied to a **moment**: the market opens far below yesterday's close, a company publishes results, an index changes its members, one firm offers to buy another.

The idea is usually easy to say. The hard part is time. What did you know **at that instant**, and what price could you still get after knowing it?

![A news item, a delay, a decision and a fill in that order.](figures/chain.svg)

### The five steps

1. **Opening gaps.** Buying or selling a jump at the open.
2. **News.** How fast you learn and how fast prices move.
3. **Leveraged funds.** Trading they are forced to do.
4. **Index changes and mergers.** Known dates, uncertain outcomes.
5. **Auctions.** A price you cannot see in advance, and limited room.

### Can you skip this?

> [!pause] Try it
> A rule says: "if the official closing price is below the average, buy at that closing price." What is wrong?

<details class="answer">
<summary>Answer</summary>

The closing price is only known **after** the orders for it are in. The rule uses information it cannot have yet.

</details>
