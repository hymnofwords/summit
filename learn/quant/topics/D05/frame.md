---
id: QT-D05.FRAME
title: "Matrices and state updates"
---

Your book rises and falls with two things: the stock market and interest rates. You have **300** units of exposure to the first and **500** to the second. Two instruments are available, and each one carries **both** kinds of exposure in different mixes.

How much of each cancels your risk exactly?

That is two unknowns and two conditions at once. With fifty risks and two hundred instruments it is the same question, only bigger. A **matrix**, a rectangular table of numbers with rules for using it, is how the question is written, solved and checked.

![Holdings go into a matrix and come out as exposures. Solving a system runs the arrow backwards.](figures/map.svg)

### The five steps

1. **Shape and transpose.** What the rows and columns mean.
2. **Linear systems and rank.** Solving for quantities, and when you cannot.
3. **Products and powers.** Applying one change after another.
4. **Inverses and solves.** Why you usually should not invert.
5. **State updates.** Carrying holdings through time.

> [!pause] Guess first
> Instrument 1 carries (1, 1) per unit and instrument 2 carries (1, 3). Which holdings give exposure (−300, −500), cancelling yours?

<details class="answer">
<summary>Answer</summary>

**−200** of the first and **−100** of the second. Lesson 2 shows how to find it.

</details>
