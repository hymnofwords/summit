"""Coverage of a 95% interval: predictor fixed in advance, best of many, and best of many judged on fresh data."""
import numpy as np

rng = np.random.default_rng(3)
N, REPS = 250, 4000


def fit(x, y):
    """Slope through zero, its standard error; x: reps x days x predictors, y: reps x days."""
    sxx = (x**2).sum(1)
    b = (x * y[:, :, None]).sum(1) / sxx
    s2 = ((y[:, :, None] - b[:, None, :] * x) ** 2).sum(1) / (N - 1)
    return b, np.sqrt(s2 / sxx)


print("true slope 0.05 for every predictor, noise 1, 250 days, 4,000 repetitions")
print("predictors   fixed   best, same data   best, fresh data   mean size of its slope")
for k in (1, 5, 20, 100):
    cover = np.zeros(3)
    slope = 0.0
    done = 0
    for _ in range(REPS // 200):
        x = rng.standard_normal((200, N, k))
        beta = np.full(k, 0.05)
        noise = np.sqrt(max(0.0, 1 - 0.05**2 * (k - 1)))    # the whole noise around one predictor stays 1
        y = x @ beta + noise * rng.standard_normal((200, N))
        b, se = fit(x, y)
        i = np.abs(b / se).argmax(1)
        row = np.arange(200)
        x2 = rng.standard_normal((200, N, k))
        y2 = x2 @ beta + noise * rng.standard_normal((200, N))
        b2, se2 = fit(x2, y2)
        cover[0] += np.sum(np.abs(b[:, 0] - 0.05) < 1.97 * se[:, 0])
        cover[1] += np.sum(np.abs(b[row, i] - 0.05) < 1.97 * se[row, i])
        cover[2] += np.sum(np.abs(b2[row, i] - 0.05) < 1.97 * se2[row, i])
        slope += np.abs(b[row, i]).sum()
        done += 200
    c = cover / done
    print(f"{k:10}   {c[0]:.1%}   {c[1]:14.1%}   {c[2]:15.1%}   {slope / done:.3f}")

# Delta method: how uncertain is a Sharpe ratio?
print("\nSharpe ratio of 500 days, 20,000 repetitions: spread found by simulation, and by formula")
rare_loss = lambda n: np.where(rng.random(n) < 0.05, -np.sqrt(19), 1 / np.sqrt(19))   # mean 0, variance 1
for name, draw in (("normal", rng.standard_normal), ("many small gains, rare large losses", rare_loss)):
    r = 0.1 + draw((20_000, 500))
    s = r.mean(1) / r.std(1)
    z = draw(4_000_000)
    z = (z - z.mean()) / z.std()
    g, kurt = (z**3).mean(), (z**4).mean()
    formula = np.sqrt((1 - g * 0.1 + (kurt - 1) / 4 * 0.01) / 500)
    print(f"{name:38} skew {g:5.1f}, kurtosis {kurt:5.1f}: {s.std():.4f} and {formula:.4f}; plain 1/sqrt(n) {500**-.5:.4f}")
