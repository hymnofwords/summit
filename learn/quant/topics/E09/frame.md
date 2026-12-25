---
id: QT-E09.FRAME
title: "Bayesian simulation"
---

A new order type filled 7 times out of 10. What is its fill probability?

"70%" hides how little ten tries can tell you. The truth could well be 50%, or 85%. A better answer is a whole **curve** showing which values are believable.

For this problem the curve has a neat formula. For most real problems it does not. Then you can still **sample** from it, using a Markov chain that wanders around and spends more time where the values are more believable. That is a powerful trick, and an easy one to get quietly wrong.

![A broad prior and a sharper posterior after seeing 7 fills in 10.](figures/update.svg)

### The five steps

1. **Prior and likelihood.** The two ingredients.
2. **Conjugate updating.** When the answer is pure arithmetic.
3. **Metropolis.** Sampling a curve you cannot solve.
4. **Gibbs sampling.** One variable at a time.
5. **Mixing and prediction.** Can you trust the chain, and what does it forecast?

### Before you start

You need Bayes' rule (E02), the Beta curve (E04) and stationary distributions (E07).
