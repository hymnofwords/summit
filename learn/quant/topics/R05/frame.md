---
id: QT-R05.FRAME
title: "Frame · Explanations and unsupervised structure"
level: L2
version: 2
status: numerically_verified
---

A bar chart of "feature importance" looks like an explanation. It answers a narrow question: how much does **this model** lean on this column? Two models with identical forecasts can give two different charts.

Methods that look for groups or shared movements have a similar trap. Run them again and the same structure can come back with another sign or another number. It then looks as if the market had changed.

### The five steps

1. **Impurity and permutation importance.** Two ways to measure how much a model uses a column.
2. **Correlated predictors.** Why twins hide each other.
3. **Grouped and conditional shuffling.** Measure the twins together.
4. **Clustering, PCA and missing values.** Gaps and units can create structure that is not there.
5. **Stability over folds.** Line up signs and group numbers before comparing two periods.

Throughout: a model using a column is not evidence that the column **causes** anything.
