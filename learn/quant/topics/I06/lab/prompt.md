# Lab · Which pairs are really tied together?

You will build two pairs where you know the truth: one shares a stochastic trend, one is unrelated. Then you test them the way you would in a backtest, inside folds. Python with no extra packages is enough.

```python
import random

def pairs(seed, n=2000):
    r = random.Random(seed)
    w = u = a = b = 0.0
    linked, unrelated = [], []
    for _ in range(n):
        w += r.gauss(0, 1)                  # the shared stochastic trend
        u = 0.9 * u + r.gauss(0, 1)         # a gap that keeps returning to zero
        linked.append((20 + 1.6 * w + u, 50 + w))
        a += r.gauss(0, 1.6)
        b += r.gauss(0, 1)
        unrelated.append((20 + a, 50 + b))
    return linked, unrelated                # each row is (y, x)
```

**Folds.** Train on 500 rows and test on the next 250. Move forward 250 rows and repeat. That gives 6 folds.

**Rank test.** For two series, with no lagged differences: take today's changes and yesterday's levels, and subtract the average from each column. Let S00 be the 2 × 2 covariance of the changes, S11 that of the levels and S01 that between them (changes by levels). The two λ are the eigenvalues of inverse(S11) × transpose(S01) × inverse(S00) × S01. Then use the trace formula from lesson 4, with T the number of changes.

1. **Critical values.** Simulate 2,000 or more pairs of independent random walks of 501 rows with no drift. Find the 95th percentile of trace(0). For trace(1), do the same with one walk on its own (its λ is the squared correlation between change and previous level). Compare with the numbers quoted in lesson 4 and explain any difference.
2. **Predict first.** For seed 7, which pair will show the higher price correlation in each fold? What rank will each have?
3. For each fold and pair, using **training rows only**, report the price correlation, the rank and the regression of y on x. Freeze that regression and report the root mean square of the spread in training and in test.
4. **A lookalike.** Write a third generator: both prices share the walk w with coefficient 1, and each also has its own small walk with step size 0.15 (start at 20 and 50). Predict its correlation and rank, then run it.
5. Repeat over 200 seeds. For each of the three pairs, what share of folds gets rank 0, 1 and 2? What share has correlation above 0.8?
6. In two or three sentences: why can a high price correlation not establish a stable spread?
7. **Adding up.** A firm has total = East + West, and East = East1 + East2. Base forecasts for (total, East, West, East1, East2) are (200, 130, 80, 70, 52) with error variances (16, 9, 4, 4, 4). Reconcile them with the variance-weighted method, then write a check that asserts **both** adding rules hold.
