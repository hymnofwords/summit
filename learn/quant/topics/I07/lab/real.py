"""Principal components of real yield changes."""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "shared" / "real"))
from load import yields

names = ["1y", "2y", "3y", "5y", "7y", "10y", "20y", "30y"]
d = yields()[names].diff().dropna() * 100  # basis points


def components(x):
    w, v = np.linalg.eigh(np.cov(x.values.T))
    w, v = w[::-1], v[:, ::-1]
    # The sign of a component is arbitrary: make 30 years positive.
    return w, v * np.sign(v[-1])


w, v = components(d)
print("all years:", len(d), "days")
print("share of variance   ", " ".join(f"{s:.1%}" for s in w[:4] / w.sum()))
print("maturity            ", " ".join(f"{n:>6}" for n in names))
for k, label in enumerate(("1 level", "2 slope", "3 curvature")):
    print(f"{label:20}", " ".join(f"{a:6.2f}" for a in v[:, k]), f"  sd {w[k] ** 0.5:.1f} bp")

for start, end in (("2009", "2015"), ("2022", "2024")):
    w2, v2 = components(d.loc[start:end])
    print(f"\n{start}-{end}: shares", " ".join(f"{s:.1%}" for s in w2[:3] / w2.sum()), "| level", " ".join(f"{a:5.2f}" for a in v2[:, 0]))

early, late = d.loc[:"2015"], d.loc["2016":]
_, ve = components(early)
left = late.values - late.values @ ve[:, :3] @ ve[:, :3].T
print(f"\nthree components of 2006-2015 explain {1 - left.var(0).sum() / late.values.var(0).sum():.1%} of the variance after 2015")

# Duration-neutral butterfly, short 5y against 2y and 10y (sensitivity in units per basis point)
fly = np.zeros(8)
fly[[1, 3, 5]] = 0.5, -1, 0.5
exposure = fly @ v
risk = exposure ** 2 * w
print("butterfly 0.5 / -1 / 0.5: risk share of components 1-4:", " ".join(f"{r:.0%}" for r in risk[:4] / risk.sum()))
