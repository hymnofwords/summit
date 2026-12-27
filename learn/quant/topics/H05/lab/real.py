"""Search 50 rules on real currencies, then ask how good the best would be in worlds without any pattern."""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "shared" / "real"))
from load import fx

codes = ["USD", "JPY", "GBP", "CHF", "AUD", "CAD", "NOK", "SEK", "NZD", "PLN", "ZAR"]
r = -np.log(fx()[codes]).diff().dropna().values
r = r / r.std(0)
np.clip(r, -6, 6, out=r)  # one day of the franc should not decide the test
split = 4000


def search(x):
    """Sharpe ratio of every rule: go with the sign of the move from `slow` to `fast` days ago."""
    level = np.vstack([np.zeros(x.shape[1]), np.cumsum(x, 0)])
    out = {}
    for fast in (0, 1, 5, 10, 21):
        for slow in (2, 5, 10, 15, 21, 30, 42, 63, 90, 126, 189, 252):
            if slow <= fast:
                continue
            t = np.arange(253, len(x) - 1)
            signal = np.sign(level[t - fast] - level[t - slow])
            pnl = (signal * x[t + 1]).mean(1)
            out[fast, slow] = pnl.mean() / pnl.std() * 252 ** 0.5
    return out


real = search(r[:split])
best = max(real, key=real.get)
print(f"{len(real)} rules on the first {split} days: best {best} with Sharpe {real[best]:.2f}, worst {min(real.values()):.2f}, average {np.mean(list(real.values())):.2f}")

rng = np.random.default_rng(11)
null = []
for _ in range(100):
    # Whole days stay together (correlation kept); random signs per 5-day block remove any drift or trend.
    signs = np.repeat(rng.choice([-1, 1], split // 5 + 1), 5)[:split]
    order = np.concatenate([np.arange(5) + 5 * k for k in rng.permutation(split // 5)])
    null.append(max(search((r[:split] * signs[:, None])[order]).values()))
null = np.sort(null)
print(f"best of {len(real)} in 100 worlds without a pattern: average {null.mean():.2f}, 95% below {null[94]:.2f}")
print(f"p value of the real best: {(1 + np.sum(null >= real[best])) / 101:.2f}")
later = search(r[split:])
print(f"\nthe chosen rule afterwards ({len(r) - split} days): {later[best]:+.2f}; average of all rules afterwards {np.mean(list(later.values())):+.2f}")
keys = list(real)
print(f"correlation of the {len(keys)} results before and after: {np.corrcoef([real[k] for k in keys], [later[k] for k in keys])[0, 1]:+.2f}")
