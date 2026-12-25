---
id: QT-F06.FRAME
title: "Classification and calibration"
---

You build a model to warn of bad fills. It is right **87%** of the time. Your colleague's model says "never a bad fill" about every order and is right **90%** of the time.

Is theirs better? It is useless: it never warns of anything. Yours may save a great deal of money.

Forecasting yes-or-no events needs different habits from forecasting a number. You want a **probability**, you want that probability to be honest, and only then do you decide what to do, using the cost of being wrong in each direction.

![A model turns features into a probability, and a separate threshold based on costs turns it into an action.](figures/pipeline.svg)

### The five steps

1. **Regression or classification.** What kind of thing you are predicting.
2. **Logistic odds.** The workhorse model.
3. **Discriminant analysis and neighbours.** Two other ways to draw the line.
4. **Confusion and costs.** Counting each kind of mistake.
5. **Calibration and scoring.** Is 30% really 30%?
