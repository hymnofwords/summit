"""Rolling forecasts against the naive one: levels and volatility of exchange rates."""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "shared" / "real"))
from load import fx

s = fx()["USD"].dropna()
p = np.log(s.to_numpy())
START, H = 1250, 5                                          # five years to learn, forecast one week ahead


def ar1(x):
    """Fit x[t+1] = a + b x[t]; forecast H steps ahead from the last value."""
    X = np.c_[np.ones(len(x) - 1), x[:-1]]
    a, b = np.linalg.lstsq(X, x[1:], rcond=None)[0]
    f = x[-1]
    for _ in range(H):
        f = a + b * f
    return f


origins = range(START, len(p) - H, H)                       # no overlapping targets
forecast = {
    "naive: last value": lambda h: h[-1],
    "drift: last value + average change": lambda h: h[-1] + H * (h[-1] - h[0]) / (len(h) - 1),
    "average of all values": lambda h: h.mean(),
    "average of the last 20": lambda h: h[-20:].mean(),
    "AR(1), refitted every time": ar1,
}
truth = np.array([p[t + H - 1] for t in origins])           # h = p[:t], last known value is p[t - 1]
err = {k: np.array([f(p[:t]) for t in origins]) - truth for k, f in forecast.items()}
print(f"EUR/USD, {len(truth)} weekly forecasts, {s.index[START].date()} to {s.index[len(p) - 1].date()}")
print("error of the level                    RMSE in %   against naive     t of the difference")
base = err["naive: last value"] ** 2
for k, e in err.items():
    d = e**2 - base
    t = d.mean() / d.std(ddof=1) * np.sqrt(len(d)) if d.any() else float("nan")
    print(f"  {k:36} {100 * np.sqrt((e**2).mean()):7.3f}   {np.sqrt((e**2).mean() / base.mean()):10.3f}   {t:17.1f}")

r = np.abs(np.diff(p)) * 100                                # size of the daily move
weeks = np.array([r[t:t + H].mean() for t in range(0, len(r) - H + 1, H)])
o = range(250, len(weeks))
real = np.array([weeks[i] for i in o])
v = {
    "naive: last week": [weeks[i - 1] for i in o],
    "average of all weeks": [weeks[:i].mean() for i in o],
    "average of the last 12 weeks": [weeks[i - 12:i].mean() for i in o],
}
level, smooth = weeks[:250].mean(), []
for i in range(250, len(weeks)):
    smooth.append(level)
    level = 0.85 * level + 0.15 * weeks[i]
v["exponential smoothing 0.15"] = smooth
print(f"\naverage daily move of the week, {len(real)} forecasts")
base = ((np.array(v["naive: last week"]) - real) ** 2)
for k, f in v.items():
    d = (np.array(f) - real) ** 2 - base
    t = d.mean() / d.std(ddof=1) * np.sqrt(len(d)) if d.any() else float("nan")
    print(f"  {k:36} {np.sqrt(((np.array(f) - real) ** 2).mean()):7.3f}   {np.sqrt(((np.array(f) - real) ** 2).mean() / base.mean()):10.3f}   {t:17.1f}")

cheat = [weeks[max(0, i - 6):i + 6].mean() for i in o]      # centred average: uses the future
print(f"  {'average of 12 weeks AROUND the date':36} {np.sqrt(((np.array(cheat) - real) ** 2).mean()):7.3f}   {np.sqrt(((np.array(cheat) - real) ** 2).mean() / base.mean()):10.3f}   (look-ahead)")
