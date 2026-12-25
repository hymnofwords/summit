---
id: QT-L01.FRAME
title: "Tradable chains"
---

You want to be long hazelnuts for two years. There is no such contract. There is a March contract, then a June one, then September, and each one **ends**.

So a long holding is really a **chain**: hold one contract, close it, open the next, and repeat. This topic shows how to do that without fooling yourself.

![The old contract closes at 100 on the same day the new one is at 104. The difference of 4 is a gap between two contracts, not a profit.](figures/gap.svg)

Join those two lines carelessly and your data says you made 4 on Wednesday. You did not. That one mistake can turn a losing idea into a winning backtest.

### The five steps

1. **The calendar.** The date you must be out by.
2. **Which contract.** A rule for when to move to the next one.
3. **One long price series.** Three ways to join contracts, and what each gets right.
4. **The account ledger.** Fills, daily cash, fees and interest.
5. **Units.** Multiplier, tick value and currency.

The contracts and prices here are invented. Real contract rules differ by market and can change, so read the current specification.

### Quick check before you start

> [!pause] Try it
> You are long one future with 100 units per contract. It settles at 50 yesterday and 48 today. What cash moves?

<details class="answer">
<summary>Answer</summary>

**200 leaves your account.** If that surprised you, revisit C08 lesson 3.

</details>

> [!pause] Try it
> Your signal uses today's closing price. Can it trade at today's closing price?

<details class="answer">
<summary>Answer</summary>

Not safely. You only know the close once it has happened. Act on the next opportunity (G08 lesson 1).

</details>
