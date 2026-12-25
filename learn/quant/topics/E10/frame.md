---
id: QT-E10.FRAME
title: "Quote under incomplete information"
---

Someone says: "Here are two dice under a cup. I will pay their total. Make me a market."

They want two numbers from you: a price at which you will **buy** (your bid) and a price at which you will **sell** (your ask). You have to say them now, without seeing the dice. Then they trade against you, and ask again.

This is the classic trading-interview game, and it is also a small model of a real dealer's day. You never know the true value. You still have to quote, and then learn from what happens.

![The quoting loop: estimate, quote, get filled or not, update, quote again.](figures/loop.svg)

You already have the pieces. A04 showed that the person trading with you may know more than you. C03 showed that a dealer's holdings are an unwanted bet. E05 gave you averages within cases. Here you use all three at once, quickly and out loud.

### The five steps

1. **Mental arithmetic and bounds.** Get a safe range, then a number.
2. **Fair price and utility.** Why the average is not always what you would pay.
3. **Signal-dependent quotes.** What a hint, and then a fill, do to your prices.
4. **Inventory and risk aversion.** Why your prices move when your position does.
5. **A changed rule.** How to revise calmly in the middle of a round.

### Can you skip this?

> [!pause] Try it
> A coin decides whether a ticket is worth 0 or 100. You quote 45 bid, 55 ask. Someone who has seen the coin buys from you. What is the ticket worth now, and what have you made?

<details class="answer">
<summary>Answer</summary>

It is worth **100**, because a person who saw the coin would only pay 55 for a winner. You made **−45**.

</details>
