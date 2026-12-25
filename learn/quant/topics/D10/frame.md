---
id: QT-D10.FRAME
title: "Numerical optimisation"
---

So far you solved optimisation problems with algebra. Most real ones have no formula. A computer must **walk** towards the answer: start somewhere, take a step, look, take another.

Three questions decide whether you can trust where it ends up. Which way to step? How far? And when to stop? Get the second one wrong and each step overshoots further than the last, until the numbers overflow.

![A walk down a bowl: sensible steps settle at the bottom, oversized steps bounce outward.](figures/steps.svg)

### The five steps

1. **Losses.** What "best fit" means is your choice.
2. **Gradient and Newton steps.** Two ways to pick a direction and size.
3. **Line search and trust regions.** Refusing bad steps.
4. **Removing equality constraints.** Fewer variables, same problem.
5. **Barriers and residuals.** Handling inequalities, and knowing when to stop.

> [!pause] Guess first
> The typical value of 1, 2, 3, 4 and 100: is it 22 or 3?

<details class="answer">
<summary>Answer</summary>

Both can be defended. 22 is the average, 3 is the middle value. Lesson 1: each minimises a different loss.

</details>
