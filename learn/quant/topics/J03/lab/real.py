"""Does diversification hold when it is needed? Twenty-seven years of currencies against the euro."""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "shared" / "real"))
from load import fx

codes = ["USD", "JPY", "GBP", "CHF", "AUD", "CAD", "NOK", "SEK", "NZD", "PLN", "ZAR"]
r = -np.log(fx()[codes]).diff().dropna()  # gain of the currency against the euro
n = len(codes)


def average_correlation(x):
    c = np.corrcoef(x.values.T)
    return (c.sum() - n) / (n * (n - 1))


def ratio(x):
    """Average volatility divided by the volatility of the equal-risk mix."""
    z = x / x.std()
    return 1 / z.mean(1).std()


print("period        average correlation   diversification ratio (perfect: 3.32)")
for a, b in (("1999", "2026"), ("2004", "2006"), ("2008-09", "2009-03"), ("2012", "2014"), ("2020-02", "2020-05"), ("2022", "2024")):
    x = r.loc[a:b]
    print(f"{a:7} {b:7} {average_correlation(x):12.2f} {ratio(x):20.2f}")

mix = (r / r.std()).mean(1)
worst = mix.nsmallest(20)
print("\nworst day of the equal-risk mix:", worst.index[0].date(), f"{worst.iloc[0] / mix.std():.1f} sd")
z = r / r.std()
bad = z.loc[mix < mix.quantile(0.02)]
print(f"on the worst 2% of days {(bad < 0).sum(1).mean():.1f} of {n} currencies fall together")
c = r.loc["2008-09":"2009-03"].corr().round(2)
print("\nautumn 2008, correlation with AUD:", c["AUD"].drop("AUD").to_dict())
