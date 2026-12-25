---
id: AI-05.01
title: "Decision trees: ID3 and CART"
level: L4
hard: false
prereqs: ["AI-01"]
cues: ["decision tree", "ID3", "C4.5", "CART", "Gini impurity", "entropy", "information gain", "gain ratio", "regression tree", "axis-aligned splits"]
---

> [!story] Playing Twenty Questions with your data
> A **decision tree** learns the smartest possible sequence of yes/no questions to isolate each class as quickly as possible. Ask a great first question—*"does the email contain the word `lottery`?"*—and one branch turns almost pure spam while the other turns mostly ham. Repeat recursively inside each branch until every leaf is clean.

![Axis-aligned decision tree feature-space splits and Random Forest majority voting](img/overview.svg)

### Impurity measures

At any node holding a subset $S$ of training examples with class proportions $p_1, \dots, p_K$:

1. **Entropy (used by ID3 / C4.5):**
   $$H(S) = -\sum_{k=1}^{K} p_k \log_2 p_k$$
   (`0` when pure, $\log_2 K$ when uniform across all $K$ classes; for binary, max = `1.0` at 50/50.)

2. **Gini impurity (default in CART / scikit-learn):**
   $$G(S) = 1 - \sum_{k=1}^{K} p_k^2$$
   Probability of misclassifying a randomly drawn item if you label it randomly according to the node's distribution. (`0` when pure, max `0.5` for binary at 50/50.) Slightly faster than entropy because it avoids logarithms, and produces nearly identical trees!

3. **Regression impurity (Variance / MSE):**
   Predict the mean target $\bar{y}_S$ of samples in node $S$, and measure $\text{MSE}(S) = \frac{1}{|S|} \sum_{i \in S} (y_i - \bar{y}_S)^2$.

### Greedy top-down induction

Finding the *globally optimal* smallest decision tree is **NP-complete**. Instead, **ID3**, **C4.5**, and **CART** build trees greedily from root to leaves: pick the single split $(j, t)$ that maximises **impurity decrease (Information Gain)**:

$$\text{IG}(S, \text{split}) = I(S) - \sum_{v \in \text{children}} \frac{|S_v|}{|S|}\, I(S_v)$$

- **ID3 (Quinlan, 1986):** Handles categorical features with multi-way splits (one child per category) using entropy. *Flaw:* favours features with many distinct values (like `user_id`!), which split data into tiny pure leaves that fail to generalise.
- **C4.5 (Quinlan, 1993):** Fixes this with **gain ratio** (dividing IG by split entropy), adds numeric thresholds, missing-value handling, and post-pruning.
- **CART (Breiman et al., 1984):** Builds strictly **binary** trees (`x_j <= t` vs `x_j > t`) for both classification (Gini) and regression (MSE).

#### Worked split calculation (binary Gini)

Suppose a parent node holds **6 positive, 4 negative** examples:
$$G(\text{parent}) = 1 - (0.6^2 + 0.4^2) = 1 - 0.52 = 0.48$$
Candidate split sends `(5 pos, 1 neg)` left ($|S_L| = 6$) and `(1 pos, 3 neg)` right ($|S_R| = 4$):
- $G(L) = 1 - ((5/6)^2 + (1/6)^2) = 1 - 26/36 \approx 0.278$
- $G(R) = 1 - ((1/4)^2 + (3/4)^2) = 1 - 10/16 = 0.375$
- Weighted child Gini $= 0.6(0.278) + 0.4(0.375) = 0.167 + 0.150 = 0.317$.
- **Gini gain** $= 0.48 - 0.317 = \mathbf{0.163}$.

### Strengths and quirks of single trees

- **Zero feature scaling needed:** monotone transformations (like `log(x)` or multiplying by 1000) do not change split orderings at all!
- **Natural interactions:** combining `age < 25` then `income > 80k` captures non-linear corners effortlessly.
- **High variance (instability):** Changing even 10 training rows can swap the root split and completely reshape the entire tree!
- **Axis-aligned staircase:** Fitting a diagonal line $y = x_1 + x_2$ requires dozens of jagged horizontal/vertical steps.

> [!pause] Check your understanding
> Why does ID3's raw information gain prefer splitting on `transaction_id` (unique per row) over genuinely informative features?
>
> <details class="answer">
> <summary>Show answer</summary>
> Splitting on a unique ID puts exactly 1 training row in every leaf! Every child node is 100% pure (entropy = `0`), producing the maximum possible information gain—yet totally useless on any unseen transaction!
> </details>
