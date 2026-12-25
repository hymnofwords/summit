---
id: QT-Q04.FRAME
title: "Inventory-aware quoting"
---

A dealer offers to buy at 99.99 and sell at 100.01, all day, earning two cents on each round trip. Then a run of sellers arrives. The dealer buys, buys, buys. Now they hold 50,000 shares and the price is falling.

The two cents a time is gone many times over.

The fix is simple to state: when you are long, **lower both quotes**. Sellers find you less attractive, buyers more. The position drains back.

![Bid and ask quotes shifting downward as the dealer's position grows long.](figures/skew.svg)

### The five steps

1. **Reservation price.** What the share is worth **to you now**.
2. **Width and skew.** How far apart, and how far shifted.
3. **State-dependent arrivals.** Order flow is not constant.
4. **Limits and the clock.** Never exceed, and finish.
5. **Toxic flow.** When the other side knows more.
