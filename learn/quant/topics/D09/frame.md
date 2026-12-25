---
id: QT-D09.FRAME
title: "Duality and constraints"
---

A risk rule says no more than 70% of the money may sit in one asset. A manager asks: "**What is that rule costing us?** Should we ask for 75%?"

And after a solver returns a portfolio: "**How do you know** it is the best one? Did you just stop searching?"

Both have the same answer. Every constrained problem has a partner problem, its **dual**, whose variables are prices on the rules. Those prices tell you which limits are biting and what relaxing them is worth, and the partner's value proves how good your answer is.

![The true best value sits between a lower bound from the dual and the value of any allowed choice.](figures/sandwich.svg)

### The five steps

1. **Lagrange multipliers.** Putting a price on breaking a rule.
2. **Weak and strong duality.** Bounds that close in on the truth.
3. **Constraint qualifications.** When the prices do not exist.
4. **KKT conditions.** The checklist for a solution.
5. **Shadow prices and bounds.** What a limit is worth, and how far off you are.

> [!pause] Guess first
> You must minimise x² and x must be at least 2. If the rule were loosened to 1.9, roughly how much would the minimum fall?

<details class="answer">
<summary>Answer</summary>

About **0.4**: from 4 to 3.61, a fall of 0.39. That rate of 4 per unit is the multiplier.

</details>
