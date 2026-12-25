## The 60-second version

Unlike k-NN ([[AI-01]]), which stores every training point and guesses by proximity, parametric linear models learn a compact weight vector $w$ that scores any input via $w^\top x + b$.

For predicting numbers, **ordinary least squares (OLS)** minimises squared residuals and has a closed-form solution via the **normal equations** (or QR/SVD for numerical stability) ([[AI-04.01]]). To prevent overfitting with many or collinear features, **Ridge ($L_2$)** shrinks all weights smoothly while **Lasso ($L_1$)** drives irrelevant weights to exact zero—performing automatic feature selection ([[AI-04.02]]).

For binary probabilities, **logistic regression** passes $w^\top x + b$ through a sigmoid and minimises convex **binary cross-entropy (log loss)** ([[AI-04.03]]). Finally, **support vector machines (SVMs)** maximise the geometric **margin** between classes using hinge loss, and the **kernel trick** (e.g. RBF) fits curved boundaries implicitly in high-dimensional feature spaces ([[AI-04.04]]).

## Use this when

**You want a fast, interpretable, convex baseline** before reaching for trees or neural networks ([[AI-04.01]], [[AI-04.03]]).

**Features outnumber samples ($d \gg n$) or are highly correlated**—add Ridge or Lasso regularisation ([[AI-04.02]]).

**You need calibrated class probabilities**—prefer logistic regression over raw SVM margins ([[AI-04.03]]).

**Medium-sized dataset with complex non-linear boundaries** and well-scaled numeric features—try an RBF-kernel SVM ([[AI-04.04]]).

**Not this topic:** tabular data with strong feature interactions and mixed categorical/missing values often favours gradient-boosted trees ([[AI-05]]). Images, audio, and raw text belong to deep learning ([[AI-06]]–[[AI-08]]).

### Two questions about one bus

You have departure times, traffic and weather for past trips. One student asks how many minutes the next bus will take. Another asks whether it will arrive within ten minutes.

The first target is a number, so an error of one minute can be distinguished from an error of twenty. The second target is a category. Predicting nine minutes when the trip takes eleven is close numerically but puts the trip on the wrong side of the cutoff. Choose the measure that matches the student's decision.

## When you're stuck on a problem like this

1. **Always standardise features (`(x - μ) / σ`)** before Ridge, Lasso, logistic regression with penalty, or SVMs—otherwise large-unit features pay tiny penalties! ([[AI-04.02]], [[AI-04.04]]).
2. **Never invert `X^T X` directly in code!** Solve the linear system using QR, Cholesky, or SVD (`np.linalg.lstsq`), because forming $X^\top X$ squares the condition number ([[AI-04.01]]).
3. **Never penalise the bias/intercept term $b$.** Regularise only the feature weights $w$ ([[AI-04.02]]).
4. **Pick the regularisation strength ($\lambda$ or $C$) by cross-validation**, not training error.

### Three classic pitfalls

**Using linear regression + MSE for binary classification.** Unbounded predictions blow up on easy confident points, and MSE with a sigmoid is *non-convex*—use cross-entropy!

**Forgetting $C$ is the *inverse* of $\lambda$ in scikit-learn.** Large `C` = weak regularisation (fits training points tightly, risks overfitting); small `C` = strong regularisation (wider margin).

**Expecting Lasso to pick all correlated copies.** If two features are identical, Ridge splits weight 50/50 between them; Lasso arbitrarily zeroes one out (Elastic Net blends both).

## Cheat card

| model | loss + penalty | key property |
|---|---|---|
| OLS linear regression | $\frac{1}{n}\|Xw - y\|_2^2$ | closed form $(X^\top X)^{-1}X^\top y$; BLUE under Gauss–Markov |
| Ridge ($L_2$) | $\text{MSE} + \lambda \|w\|_2^2$ | closed form $(X^\top X + \lambda I)^{-1}X^\top y$; smooth shrinkage |
| Lasso ($L_1$) | $\text{MSE} + \lambda \|w\|_1$ | sparse weights (exact zeros); no closed form (coord descent) |
| Logistic regression | $-\frac{1}{n}\sum [y\log\hat{p} + (1-y)\log(1-\hat{p})]$ | convex; outputs calibrated $P(y=1\mid x) = \sigma(w^\top x + b)$ |
| Linear SVM | $\frac{1}{2}\|w\|_2^2 + C\sum \max(0, 1 - y_i(w^\top x_i + b))$ | max margin $2/\|w\|$; depends only on support vectors |
| Kernel SVM (RBF) | $K(x, x') = \exp(-\gamma \|x - x'\|_2^2)$ | implicit $\infty$-dim feature map via dual form |

**Check you have it.** You should be able to derive the normal equations, explain geometrically why $L_1$ creates exact zeros while $L_2$ doesn't, differentiate sigmoid + cross-entropy, and compute the margin width $2/\|w\|$.
