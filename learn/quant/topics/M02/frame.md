---
id: QT-M02.FRAME
title: "Stochastic calculus"
---

An investment averages **8% a year** with volatility 20%. What does the **typical** investor earn, compounded?

Not 8%. About **6%**. The missing 2% is not a fee. It comes from the same effect you met in A03, where up 10% then down 10% left you below where you began, now acting continuously.

Ordinary calculus would miss it, because it assumes curves look straight up close. Random paths never do. Their squared wiggles add up to something that does not vanish, and every formula gains one extra term. Learning where that term comes from is most of stochastic calculus.

![Many growth paths, with the average ending above the middle one.](figures/fan.svg)

### The five steps

1. **Simple integrands.** Trading gains as a sum.
2. **The Itô integral.** Its mean and variance.
3. **The Itô correction.** The extra term.
4. **Geometric Brownian motion.** The basic price model.
5. **Mean reversion.** The basic model for things that return.

> [!pause] Guess first
> Which is larger for such an investment after many years, the average outcome or the middle one?

<details class="answer">
<summary>Answer</summary>

The **average**. A few very large outcomes pull it up above what most people get.

</details>
