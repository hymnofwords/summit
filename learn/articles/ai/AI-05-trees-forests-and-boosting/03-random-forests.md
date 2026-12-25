---
id: AI-05.03
title: "Random forests"
level: L4
hard: false
prereqs: ["AI-05.02"]
cues: ["random forest", "feature subsampling", "max_features", "decorrelating trees", "ExtraTrees", "extremely randomized trees", "permutation importance", "impurity importance bias"]
---

> [!story] Breaking the dominant-feature monopoly
> In plain bagging, if one strong feature (say `credit_score`) sits in the data, *every single bootstrap tree* picks `credit_score` as its root split. All 500 trees look nearly identical—high correlation $\rho$—so averaging barely helps! **Random Forests** tell each split *"you may only inspect a random handful of features."* Sometimes `credit_score` isn't in the draw, forcing other useful features to step up and creating truly diverse trees.

### The Random Forest algorithm (Breiman, 2001)

A **Random Forest** adds exactly one extra tweak on top of bagging ([[AI-05.02]]):

```pseudo
function train_random_forest(D, B, m):
    forest = []
    for b = 1 to B:
        D_b = bootstrap_sample(D, size=|D|)
        tree = grow_deep_tree(D_b, features_per_split=m)
        // Inside each split: randomly pick m out of d features
        // (fresh random subset at EVERY node, NOT once per tree!)
        // and choose the best split strictly among those m features.
        forest.append(tree)
    return forest
```

Typical defaults for the feature subset size $m$ (called `max_features` in scikit-learn):
- **Classification:** $m = \lfloor \sqrt{d} \rfloor$
- **Regression:** $m = \lfloor d / 3 \rfloor$ (or $d$ when few features exist)

By restricting each split to a fresh random subset of $m$ features, the pairwise correlation $\rho$ between trees plummets—dropping the $\rho\sigma^2$ floor from [[AI-05.02]] far below plain bagging, at only a tiny cost in single-tree bias!

*(**ExtraTrees / Extremely Randomized Trees** pushes randomness even further: instead of searching for the optimal threshold per feature, it picks a **random threshold** for each of the $m$ candidate features and takes the best among those $m$ random cuts—often faster and even lower variance!)*

### Why Random Forests rarely overfit with more trees

Increasing `n_estimators` ($B$) **does not** increase model complexity in the overfitting sense: the ensemble simply converges to the expected prediction over random tree draws (driving $\frac{1-\rho}{B}\sigma^2 \to 0$). Overfitting in a Random Forest is controlled instead by tree depth (`max_depth`, `min_samples_leaf`) and `max_features`.

### Feature importance: MDI vs permutation importance

Random Forests come with two ways to ask *"which features mattered most?"*:

1. **Mean Decrease in Impurity (MDI / Gini importance):** Sum the weighted impurity reductions contributed by feature $j$ across all splits in all trees.
   > [!watch] MDI is biased and computed on training data!
   > MDI systematically **over-scores continuous and high-cardinality features** (because they offer more split thresholds to chase noise!) and can rate pure random noise IDs higher than useful binary features!

2. **Permutation importance (much more reliable):** Compute validation (or OOB) score first. Then randomly **shuffle** column $j$ across the validation rows (breaking its relationship with $y$ while keeping its marginal distribution intact) and measure how much the validation score *drops*. A big drop means feature $j$ genuinely carried predictive signal!

*(For strongly correlated features `A` and `B`, note permutation importance splits credit—or drops both slightly—because when `A` is shuffled, trees fall back on `B`!)*

### Practical tuning checklist

- Start with `n_estimators = 300` (more if variance still drops), `oob_score = True`.
- Compare `max_features = 'sqrt'`, `0.3`, `0.5`, and `'log2'`.
- On noisy datasets, raise `min_samples_leaf` (`3`, `5`, `10`) to smooth noisy leaves.
- For imbalanced classification, try `class_weight = 'balanced_subsample'` or tune the probability threshold on a validation PR curve.

> [!pause] Check your understanding
> What happens if you set `max_features = d` (all features) in a Random Forest?
>
> <details class="answer">
> <summary>Show answer</summary>
> Feature subsampling turns off completely, so the Random Forest reduces exactly to plain **bagging of decision trees** ([[AI-05.02]])!
> </details>
