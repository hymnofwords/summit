"""How well can a family of rules explain pure chance? Rademacher averages, and the arithmetic of patches."""
import numpy as np

rng = np.random.default_rng(8)
N = 500


def rademacher(outputs, draws=2000):
    """outputs: rules x days. Average over coin sequences of the best agreement with the coins."""
    eps = rng.choice([-1.0, 1.0], (draws, outputs.shape[1]))
    return np.abs(eps @ outputs.T).max(1).mean() / outputs.shape[1]


print("500 days, rules that say +1 or -1. Best agreement with coins, averaged over 2,000 coin sequences")
print("rules    unrelated    slowly varied    limit sqrt(2 ln(2m) / n)")
walk = np.cumsum(rng.standard_normal((1, N + 1000)), 1)
total = np.concatenate([[0.0], np.cumsum(walk[0])])
for m in (1, 10, 100, 1000):
    free = rng.choice([-1.0, 1.0], (m, N))
    looks = np.linspace(20, 900, m).astype(int)
    ma = np.array([[np.sign(walk[0, t] - (total[t + 1] - total[t + 1 - k]) / k) for t in range(1000, 1000 + N)] for k in looks])
    print(f"{m:5}    {rademacher(free):9.3f}    {rademacher(ma):13.3f}    {np.sqrt(2 * np.log(2 * m) / N):10.3f}")

x = rng.standard_normal((N, 200))
print("\nlinear forecasts with d inputs and weights of total length 1: average best agreement, and sqrt(d / n)")
for d in (1, 10, 50, 200):
    eps = rng.choice([-1.0, 1.0], (2000, N))
    print(f"  d = {d:3}: {np.linalg.norm(eps @ x[:, :d], axis=1).mean() / N:.3f}   {np.sqrt(d / N):.3f}")

print("\npatches: length 16, step 8")
for L in (96, 336, 512):
    k = (L - 16) // 8 + 2                                    # one more because the end is padded
    print(f"  {L} days: {k} patches, attention table {L * L:,} -> {k * k:,} ({L * L / k / k:.0f} times smaller)")
