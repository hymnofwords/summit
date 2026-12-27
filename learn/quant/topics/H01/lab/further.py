"""Reproducing one figure of a paper: for which power of |return| is the memory strongest?"""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "shared" / "real"))
from load import fx

POWERS = [0.25, 0.5, 0.75, 1.0, 1.25, 1.5, 2.0, 3.0]


def acf(x, k):
    d = x - x.mean()
    return (d[k:] * d[:-k]).sum() / (d * d).sum()


print("average autocorrelation of |r|^p over lags 1, 5, 10, 50, 100; euro against ...")
print("power     " + "".join(f"{p:7}" for p in POWERS) + "   largest at")
wins = []
for name in ["USD", "JPY", "GBP", "CHF", "SEK", "NOK", "CAD", "AUD", "NZD"]:
    r = np.log(fx()[name]).diff().dropna().to_numpy()
    m = [np.mean([acf(np.abs(r) ** p, k) for k in (1, 5, 10, 50, 100)]) for p in POWERS]
    wins.append(POWERS[int(np.argmax(m))])
    print(f"{name:10}" + "".join(f"{v:7.3f}" for v in m) + f"   {wins[-1]}")
print("returns themselves, lag 1, USD:", round(acf(np.log(fx()["USD"]).diff().dropna().to_numpy(), 1), 3))

r = np.log(fx()["CHF"]).diff().dropna()
calm = r[r.index != "2015-01-15"].to_numpy()
m = [np.mean([acf(np.abs(calm) ** p, k) for k in (1, 5, 10, 50, 100)]) for p in POWERS]
print("CHF without 15 January 2015: " + "".join(f"{v:7.3f}" for v in m) + f"   {POWERS[int(np.argmax(m))]}")
