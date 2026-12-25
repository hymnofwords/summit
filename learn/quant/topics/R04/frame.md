---
id: QT-R04.FRAME
title: "Frame · Trees, margins and ensembles"
level: L2
version: 2
status: numerically_verified
---

A linear model adds up effects. Some effects depend on each other: heavy volume may mean one thing in a calm market and the opposite in a wild one. Trees and margin classifiers can represent that. They can also memorise noise very well.

### The five steps

1. **Tree splits and pruning.** How a tree is built, and how to cut it back.
2. **Bagging and forests.** Average many trees. Also: why the forest's built-in test score misleads on overlapping labels.
3. **Boosting.** Many small trees, each repairing what is left over.
4. **Margins and kernels.** Separate two groups with as much room as possible.
5. **Calibration and search budgets.** Does "70%" happen 70% of the time, and how many settings did you try?

Always compare against the linear baselines from R03.
