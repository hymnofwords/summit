## The 60-second version

A **decision tree** (ID3/CART) predicts by walking down a flowchart of axis-aligned yes/no questions (`age < 30?`), greedily splitting nodes to minimise **entropy**, **Gini impurity**, or **MSE** ([[AI-05.01]]). Unconstrained trees memorise noise (low bias, huge variance), so we constrain depth or prune them—or combine many trees!

**Bagging** trains deep trees on bootstrap resamples and averages them to slash **variance**. **Random Forests** go one step further: at each split, they only consider a random subset of features, **decorrelating** the trees so averaging works far better ([[AI-05.02]], [[AI-05.03]]).

**Boosting** attacks **bias** instead of variance, training shallow trees **sequentially** so each new tree fixes the mistakes of the previous ensemble. **AdaBoost** reweights misclassified points; **Gradient Boosting** fits pseudo-residuals (negative gradients of any differentiable loss); and **XGBoost/LightGBM** add second-order Taylor gains, regularised leaf weights, and histogram binning—dominating tabular data benchmarks ([[AI-05.04]]).

## Use this when

**Tabular data with mixed feature scales, skew, or missing values**—trees need zero feature scaling! ([[AI-05.01]], [[AI-05.04]]).

**You want a rock-solid, low-tuning workhorse** that resists overfitting out of the box—start with **Random Forest** ([[AI-05.03]]).

**You want maximum predictive accuracy on structured/tabular data** (fraud, churn, pricing, click-through rate)—use **XGBoost, LightGBM, or CatBoost** ([[AI-05.04]]).

**Not this topic:** raw images, audio, or natural text (deep learning dominates there: [[AI-07]], [[AI-08]]), or **extrapolating beyond training ranges** (trees output piecewise-constant leaf averages—never trending slopes!).

### What can a split teach us?

A box contains six ripe and four unripe peaches. Splitting by colour puts five ripe peaches on one side and one ripe plus four unripe on the other. How much did the split help?

Calling everything ripe made four mistakes. Calling the first group ripe and the second unripe makes one. A tree can ask another question about the mixed group. Before celebrating a perfect fit, check new peaches. A split that singles out one training example can look useful by accident.

## When you're stuck on a problem like this

1. **Always check Random Forest vs Gradient Boosting:** RF handles noisy labels gracefully and rarely blows up; GBDT usually wins on clean signal when tuned with early stopping ([[AI-05.03]], [[AI-05.04]]).
2. **Watch learning rate vs number of trees in boosting.** Lower learning rate ($\eta = 0.01\text{–}0.1$) + more trees + early stopping almost always beats a high learning rate ([[AI-05.04]]).
3. **High-cardinality categorical IDs?** One-hot encoding explodes tree splits; use target encoding or native categorical splits (CatBoost/LightGBM).
4. **Never trust naive impurity feature importance on correlated or high-cardinality features!** Use **permutation importance** or **SHAP** values instead.

### Three classic pitfalls

**Expecting trees to extrapolate trends.** Given house prices for 2010–2024, a tree predicting 2030 repeats the 2024 leaf average flatly.

**Over-tuning deep trees inside boosting.** Boosting uses *shallow* weak learners (`max_depth` 3–8); deep trees overfit residuals rapidly.

**Forgetting bagging lowers variance while boosting lowers bias.** Adding more trees to a Random Forest **never** overfits (just plateaus); adding too many trees to unregularised Gradient Boosting eventually **does** overfit!

## Cheat card

| method | strategy | reduces | key formula / parameter |
|---|---|---|---|
| ID3 / C4.5 | multi-way splits, info gain / gain ratio | — | $H(S) = -\sum_k p_k \log_2 p_k$ |
| CART | binary splits, Gini or MSE | — | $G(S) = 1 - \sum_k p_k^2$ |
| Bagging | parallel bootstrap trees, average | variance | `n_estimators`, bootstrap samples |
| Random Forest | bagging + random feature subset per split | variance | $m \approx \sqrt{d}$ (class.), $d/3$ (regr.); OOB validation |
| AdaBoost | sequential reweighting of hard points | bias | $\alpha_t = \frac{1}{2}\ln\frac{1-\epsilon_t}{\epsilon_t}$ |
| Gradient Boosting | sequential trees fit negative gradient $r_{im}$ | bias | $F_m = F_{m-1} + \eta h_m$ |
| XGBoost | 2nd-order Taylor + $L_2$ leaf penalty | bias + var | $w_j^* = -\frac{G_j}{H_j + \lambda}$, split gain $\frac{1}{2}[\dots] - \gamma$ |

**Check you have it.** You should be able to compute Gini impurity and information gain for a split by hand, explain why Random Forests decorrelate trees via feature subsampling, and derive the optimal leaf weight $w_j^* = -G_j/(H_j + \lambda)$ in XGBoost.
