---
id: QT-D08.FRAME
title: "Convex modelling"
---

You want the best portfolio, subject to rules: total positions no bigger than your capital, risk under a ceiling, not too much trading today.

Some problems like this are **easy** in a precise sense: a computer finds the best answer reliably, even with thousands of assets. Others look almost identical and are **hopelessly hard**. Add one rule, "hold at most 20 names", and you cross from one world to the other.

The dividing line is called **convexity**. Picture a bowl and an egg box. In a bowl, roll downhill from anywhere and you reach the one bottom. In an egg box you stop in whichever hollow is nearest, with no idea whether a deeper one exists.

![A bowl with one bottom beside a wavy surface with several hollows.](figures/bowl.svg)

### The five steps

1. **Convex sets.** Which collections of allowed choices have no dents.
2. **Convex functions.** Bowl-shaped costs, and how to build them.
3. **Problem classes.** Linear, quadratic and cone programmes.
4. **Norm balls.** The shapes your limits draw.
5. **Nonconvex rules.** The ones that break the guarantee.

> [!pause] Guess first
> "Hold either nothing or at least 100 shares." Is the set of allowed holdings dent-free?

<details class="answer">
<summary>Answer</summary>

**No.** 0 and 100 are allowed but 50, halfway between them, is not.

</details>
