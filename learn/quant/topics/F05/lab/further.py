"""A band around a whole curve: the empirical distribution of n returns."""
import numpy as np

rng = np.random.default_rng(11)
N, REPS = 500, 4000
GRID = np.linspace(0.02, 0.98, 97)


def norm_cdf(x):                                            # good to seven digits
    t = 1 / (1 + 0.2316419 * np.abs(x))
    tail = np.exp(-x * x / 2) / np.sqrt(2 * np.pi) * t * (0.319381530 + t * (-0.356563782 + t * (1.781477937 + t * (-1.821255978 + t * 1.330274429))))
    return np.where(x > 0, 1 - tail, tail)


def sample(phi, reps, n=N):
    e = rng.standard_normal((reps, n))
    x = np.empty_like(e)
    x[:, 0] = e[:, 0]
    for t in range(1, n):
        x[:, t] = phi * x[:, t - 1] + np.sqrt(1 - phi**2) * e[:, t]
    return norm_cdf(x)                                      # uniform on [0, 1], still dependent


def curve(u):
    """Share of values below each grid point."""
    return np.stack([(u <= g).mean(-1) for g in GRID], -1)


print("500 days, 4,000 repetitions. How often does the band contain the truth?")
print("dependence   one point   every point, same band   every point, Kolmogorov band   95% of sqrt(n) x largest gap")
half = 1.96 * np.sqrt(GRID * (1 - GRID) / N)
limits = {}
for phi in (0.0, 0.5, 0.9):
    gap = np.abs(curve(sample(phi, REPS)) - GRID)
    top = gap.max(1)
    limits[phi] = np.quantile(top, 0.95) * np.sqrt(N)
    print(f"phi = {phi:3}    {np.mean(gap[:, 48] < half[48]):8.1%}   {np.mean((gap < half).all(1)):22.1%}   {np.mean(top < 1.358 / np.sqrt(N)):28.1%}   {limits[phi]:10.2f}")

print("\nblock bootstrap of the largest gap, dependence 0.5, 150 samples x 300 resamples")
data = sample(0.5, 150)
for block in (1, 10, 25):
    inside = 0
    for u in data:
        base = curve(u)
        k = N // block
        start = rng.integers(0, N - block + 1, (300, k))
        pick = (start[:, :, None] + np.arange(block)).reshape(300, -1)
        cells = np.searchsorted(GRID, u)                    # first grid point at or above each value
        count = np.zeros((300, len(GRID) + 1))
        np.add.at(count, (np.arange(300)[:, None], cells[pick]), 1)
        boot = np.cumsum(count, 1)[:, :-1] / (k * block)
        width = np.quantile(np.abs(boot - base).max(1), 0.95)
        inside += np.abs(base - GRID).max() < width
    print(f"  blocks of {block:2} days: band contains the whole curve in {inside / len(data):.0%} of samples")
