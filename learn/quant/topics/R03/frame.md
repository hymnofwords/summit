---
id: QT-R03.FRAME
title: "Frame · Regularisation and flexible baselines"
level: L2
version: 2
status: numerically_verified
---

Daily returns are mostly noise. Give an ordinary regression 50 inputs that resemble each other and it finds a pattern in the noise: a weight of +42 on one input and −41 on its near twin. On past data that looks clever. On new data it falls apart.

This topic covers methods that hold a regression back. They are cheap, you can look inside them, and any larger model should have to beat them.

### The five steps

1. **Bias and variance.** Why a slightly wrong but steady model can win.
2. **Ridge, lasso and elastic net.** Three ways to charge a price for large weights.
3. **Feature selection, PCR and PLS.** Use fewer inputs, or combine them into a few new ones.
4. **Splines and additive models.** Curves that bend gently.
5. **Nested comparison.** Tune and test without letting later data in, then compare after trading costs.
