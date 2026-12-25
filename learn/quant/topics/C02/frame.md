---
id: QT-C02.FRAME
title: "How an order fills"
---

You now know who is in a market. This topic is about the machine in the middle: the **order book**, a list of everybody's waiting orders.

It follows strict rules. If you know them you can work out, by hand, the price you will get and your place in the queue. If you do not, the price will surprise you.

![An order book: sell orders above, buy orders below, and the best of each facing across the spread.](figures/book.svg)

The book above is used in most examples. Each block is one order. Orders at the same price stand in a queue, **first come on the left**.

### The five steps

1. **Order words and lifetimes.** What you can ask for, and for how long.
2. **Ticks and lots.** The grid every order must sit on.
3. **Price-time priority.** Who trades first.
4. **Auctions and other sharing rules.** When the queue rule is different.
5. **Partial fills, cancels and routing.** What happens to the rest.

### Can you skip this?

> [!pause] Try it
> Sell orders waiting: 50 at 7.00, then 80 at 7.02. You send "buy 90, pay no more than 7.02". What do you pay?

<details class="answer">
<summary>Answer</summary>

50 at 7.00 and 40 at 7.02, total 630.80. Not 90 at 7.02.

</details>
