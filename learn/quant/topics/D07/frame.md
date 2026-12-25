---
id: QT-D07.FRAME
title: "Functions of many variables"
---

A portfolio's score depends on how much of **each** asset you hold. With two assets it is a landscape: east-west is the first holding, north-south the second, and height is how good the result is.

You want the top. Standing on a hillside, you need to know: which way is uphill, how steep, and whether the flat spot you reach is a summit, a valley floor or a **saddle**, flat like a mountain pass, rising one way and falling another.

Everything here is D01 (the slope of one variable) extended to many at once, with the vectors and matrices of D04 and D05 keeping the bookkeeping short.

![Contour lines around a summit on the left, and around a saddle on the right.](figures/contours.svg)

### The five steps

1. **Partial derivatives.** Move one input, freeze the rest.
2. **Gradients and Jacobians.** All the slopes together.
3. **Hessians.** Curvature, and what flat really means.
4. **The chain rule.** When the inputs themselves are moving.
5. **Constraints.** The best you can do with a budget.

> [!pause] Try it
> Revenue is price × volume. Price 20, volume 1,000. Price rises by 0.50 and volume falls by 10. Roughly what happens to revenue?

<details class="answer">
<summary>Answer</summary>

About **+300**: 1,000 × 0.50 from price, minus 20 × 10 from volume. The exact change is +295. Lesson 4 explains the 5.

</details>
