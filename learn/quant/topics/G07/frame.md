---
id: QT-G07.FRAME
title: "Transaction cost model"
version: 2
---

On paper you decide to buy at 100, and you own the shares at 100. In real life the price moves while the order travels, you pay to trade at once, some shares never fill, and the broker sends a bill.

Small costs decide a lot. A strategy that makes 0.10% per trade and pays 0.12% is a machine for losing money slowly.

### The five steps

1. **Fees.** What the bill says, and what it means per trade.
2. **Spread.** Count it once.
3. **Impact.** Your own order moves the price.
4. **Shortfall.** The full cost, including shares you never got.
5. **Capacity.** How much money a strategy can carry.

### Can you skip this?

> [!pause] Try it
> The middle price is 100.00 and sellers ask 100.05. You buy at 100.05. Your cost model then subtracts half the spread, 0.05. What is wrong?

<details class="answer">
<summary>Answer</summary>

The spread is charged **twice**. It is already inside the price you paid.

</details>
