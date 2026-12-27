"""Many predictors, few that matter: least squares against the lasso, and the price of having looked."""
import numpy as np

rng = np.random.default_rng(2)
N, K = 200, 5


def lasso(x, y, lam, sweeps=60):
    """Coordinate descent for 1/(2n) |y - xb|^2 + lam |b|_1; columns of x have mean square 1."""
    n, d = x.shape
    b, r = np.zeros(d), y.copy()
    active = range(d)
    for s in range(sweeps):
        move = 0.0
        for j in active:
            z = b[j] + x[:, j] @ r / n
            new = np.sign(z) * max(abs(z) - lam, 0.0)
            if new != b[j]:
                r += x[:, j] * (b[j] - new)
                move = max(move, abs(new - b[j]))
                b[j] = new
        active = range(d) if s % 5 == 4 else np.flatnonzero(b)
        if move < 1e-5 and s % 5 == 0:
            break
    return b


print("200 days, 5 useful predictors with weight 0.3, noise 1, 20 repetitions: average squared error of the fitted values")
print("    d   least squares   d/n     lasso   chosen   2 k ln(d) / n")
for d in (10, 50, 150, 1000):
    e_ols, e_lasso, size = [], [], []
    for _ in range(20):
        x = rng.standard_normal((N, d))
        x /= np.sqrt((x**2).mean(0))
        beta = np.zeros(d)
        beta[:K] = 0.3
        y = x @ beta + rng.standard_normal(N)
        b = lasso(x, y, np.sqrt(2 * np.log(d) / N))
        e_lasso.append(((x @ (b - beta)) ** 2).mean())
        size.append((b != 0).sum())
        if d < N:
            e_ols.append(((x @ (np.linalg.lstsq(x, y, rcond=None)[0] - beta)) ** 2).mean())
    ols = f"{np.mean(e_ols):.3f}   {d / N:.3f}" if e_ols else "not possible "
    print(f"{d:5}   {ols:>21}   {np.mean(e_lasso):.3f}   {np.mean(size):6.1f}   {2 * K * np.log(d) / N:.3f}")

print("\nlimit for |t| that holds for whichever single predictor you pick (5% error), 400,000 draws")
print("    d   unrelated   related 0.8   Bonferroni")
z = rng.standard_normal((400_000, 1))
top0, top8 = np.zeros(400_000), np.zeros(400_000)
marks = {1: 1.960, 10: 2.807, 100: 3.481}                    # normal quantile at 1 - 0.025 / d
for j in range(1, 101):
    e = rng.standard_normal(400_000)
    top0 = np.maximum(top0, np.abs(e))
    top8 = np.maximum(top8, np.abs(np.sqrt(0.8) * z[:, 0] + np.sqrt(0.2) * e))
    if j in marks:
        print(f"{j:5}   {np.quantile(top0, .95):9.2f}   {np.quantile(top8, .95):11.2f}   {marks[j]:10.2f}")
