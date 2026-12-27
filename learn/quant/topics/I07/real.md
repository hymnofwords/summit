# Real data · Three components of the US yield curve

*Real market data: US Treasury par yields, up to 30 November 2026. The files are in `learn/quant/shared/real/`, the sources in `SOURCES.txt` there. This sheet does not count towards completing the topic.*

### The case

Eight maturities, 5,203 days. If you want to hedge a bond portfolio, do you need eight instruments?

![Loadings of the first three components: level, slope, curvature.](figures/real-loadings.svg)

### Your task

1. Covariance matrix of the daily changes in basis points, eigenvalues and eigenvectors.
2. Name the first three by their shape.
3. Do they stay the same between 2009–2015 and 2022–2024? Do the components of the first half explain the second?
4. A butterfly 0.5 / −1 / 0.5 in 2, 5 and 10 years: which risk remains?

### The result

```output
all years: 5203 days
share of variance    84.5% 11.0% 2.4% 1.0%
maturity                 1y     2y     3y     5y     7y    10y    20y    30y
1 level                0.19   0.32   0.36   0.41   0.42   0.39   0.35   0.34   sd 14.1 bp
2 slope               -0.45  -0.47  -0.36  -0.12   0.06   0.22   0.41   0.46   sd 5.1 bp
3 curvature            0.78  -0.02  -0.22  -0.33  -0.25  -0.06   0.24   0.34   sd 2.4 bp

2009-2015: shares 88.7% 7.8% 1.5% | level  0.05  0.18  0.27  0.39  0.44  0.44  0.43  0.41

2022-2024: shares 86.9% 10.0% 1.8% | level  0.27  0.39  0.41  0.41  0.39  0.35  0.29  0.27

three components of 2006-2015 explain 98.1% of the variance after 2015
butterfly 0.5 / -1 / 0.5: risk share of components 1-4: 25% 0% 20% 23%
```

### What it says

**98% with three numbers.** Level 84.5%, slope 11.0%, curvature 2.4%. Nobody told the calculation what a level is; the shape came out by itself.

**The level is not flat.** All loadings have the same sign, but 1 year has only 0.19 against 0.42 for seven years. In 2009–2015 it was as little as 0.05: the central bank held the short rate at zero, so the short end *could not* move. In 2022–2024, when it raised rates quickly, it was 0.27.

**The space remains, the axes turn.** The three components from 2006–2015 explain 98.1% of the variance after 2015, although the individual loadings have changed. For *hedging* this is good news; for the *interpretation* ("component 2 is the slope") it is a warning.

**A butterfly is not neutral to the level.** Equal sensitivities give 0.5 × 0.32 − 0.41 + 0.5 × 0.39 = −0.06. That is little, but the level moves by 14 bp a day, so it still makes up 25% of the risk. The curvature, for which the trade was built, delivers only 20%. The rest lies in the small components: specific noise of single maturities.

### Questions

**1.** How many basis points does the 5-year yield move with a level move of one standard deviation?

<details class="answer">
<summary>Solution</summary>

0.41 × 14.1 = **5.8 bp**.

</details>

**2.** A portfolio has sensitivities of +10,000 a basis point in 2 years and −10,000 in 10. Risk from component 1 and from component 2?

<details class="answer">
<summary>Solution</summary>

Component 1: 10,000 × (0.32 − 0.39) × 14.1 = **−9,900**. Component 2: 10,000 × (−0.47 − 0.22) × 5.1 = **−35,200**. So mainly a slope position.

</details>

**3.** Which weights w₂ and w₁₀ (with −1 in 5 years) make the butterfly neutral to components 1 and 2?

<details class="answer">
<summary>Solution</summary>

0.32a + 0.39b = 0.41 and −0.47a + 0.22b = −0.12: a = **0.54**, b = **0.61**.

</details>

**4.** The analysis was done with changes. What would have happened with *levels*?

<details class="answer">
<summary>Solution</summary>

Levels wander: almost everything would load on one component that only describes the common trend from 2006 to 2026. Spurious relations (I03). Always use changes.

</details>

**5.** Would you use the covariance or the correlation matrix here?

<details class="answer">
<summary>Solution</summary>

The **covariance**: all variables have the same unit (basis points), and the differences in volatility are information. With shares and currencies mixed, the correlation.

</details>

### The whole program

Run it with `python learn/quant/topics/I07/lab/real.py` from the project folder (needs numpy and pandas). Try the task on your own first.

<details class="spoiler">
<summary>Show the code</summary>

```python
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
```

</details>
