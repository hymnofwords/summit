---
id: QT-D01.FRAME
title: "Limits and local change"
---

You hold a promise that someone will pay you 10,000 in a few years. Today it is worth less than 10,000, and how much less depends on the interest rate. The rate is about to move a little. **How much money do you gain or lose?**

You could recalculate everything for every possible new rate. It is far more useful to have one number that says "for each small step in the rate, the value moves this much". That number is a **derivative**, and traders meet it everywhere under other names: sensitivity, delta, duration, marginal cost.

![A curve with a straight line touching it at one point. Near that point the line and the curve are almost the same.](figures/tangent.svg)

The picture is the whole idea. Curves are awkward. Zoom in far enough on a smooth curve and it looks straight, and straight lines are easy.

### The five steps

1. **Function composition.** Chain small rules into a big one, so you can take it apart again.
2. **Limits and continuity.** What a rule is heading towards, and where it jumps.
3. **Difference quotients.** Measure change over a step, then shrink the step.
4. **Product and chain rules.** Get the rate of change of a big formula from its small parts.
5. **Implicit and inverse derivatives.** Find a rate of change even when you cannot solve for the thing you want.

You need A05 first: what a function is, slope, and the idea of an inverse.

### Can you skip this?

> [!pause] Try it
> A total cost is 0.01q². About how much does one more unit cost when q = 300?

<details class="answer">
<summary>Answer</summary>

About **6**. The rate of change of 0.01q² is 0.02q, and 0.02 × 300 = 6.

</details>

If that was easy, and you can also explain why a computer gets a derivative **wrong** when the step is extremely small, try the topic check first.
