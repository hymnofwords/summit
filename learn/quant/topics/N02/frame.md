---
id: QT-N02.FRAME
title: "Parity and bounds"
---

How much should an option cost? That is hard: it depends on how much the price may move.

But there is an easier question: **do these prices agree with each other?** A call, a put, the share and some cash are tied together. You can check the tie with no forecast at all. You only compare what two packages pay at the end. If they pay the same in every case, they should cost the same today.

### The five steps

1. **Discounted strike and forward.** Money later is not money now.
2. **Put–call parity.** The equation linking calls and puts.
3. **Synthetic positions.** Building one thing out of others.
4. **Strike bounds.** Rules that prices at different strikes must obey.
5. **Early exercise and dividends.** What changes when you may act early.

### One habit for the whole topic

A gap on a screen is not money. It becomes money only if you can trade **every leg** at the prices you would really get, and still be ahead after fees.

### Can you skip this?

> [!pause] Try it
> A call and a put have the same strike and expiry. You own the call and have sold the put. At expiry the price is 20 above the strike. What do you receive? And 20 below?

<details class="answer">
<summary>Answer</summary>

**+20** above (your call pays). **−20** below (the put you sold costs you). The package is simply "price minus strike". If that was obvious and you can also turn it into an equation for today's prices, skim lessons 2 and 3.

</details>
