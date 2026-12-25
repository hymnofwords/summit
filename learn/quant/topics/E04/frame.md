---
id: QT-E04.FRAME
title: "Continuous distributions"
---

What is the chance that the next trade arrives in **exactly** 2 seconds? Not 2.001, not 1.9999999. Exactly 2.

The answer is **zero**. Yet some arrival time will certainly happen. When a quantity can take any value on a line (a waiting time, a return, a proportion) there are too many values to give each one a slice of probability. You give probability to **ranges** instead, and draw it as area under a curve.

That change in viewpoint is small, but it decides whether you size risk correctly. Choose a curve with tails that are too thin and you will declare a perfectly ordinary bad day impossible.

![The area under a density curve between two points is the probability of landing between them.](figures/area.svg)

### The five steps

1. **Density, cumulative function, quantiles.** Probability as area.
2. **Uniform and exponential.** Flat chance, and waiting.
3. **Normal, lognormal and Student.** Bells and their tails.
4. **Beta and gamma.** Uncertain proportions and longer waits.
5. **Transformations.** What happens to the curve when you change the variable.

### Can you skip this?

> [!pause] Try it
> Can the height of a probability density be 5?

<details class="answer">
<summary>Answer</summary>

**Yes.** Height is not probability. A density of 5 over a width of 0.2 has area 1, which is perfectly legal.

</details>
