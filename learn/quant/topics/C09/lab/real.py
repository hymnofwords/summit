"""Real cross rates and the day the Swiss franc was set free."""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "shared" / "real"))
from load import fx

f = fx()
day = f.loc["2014-12-31"]
print(f"2014-12-31: EUR/USD {day.USD}, EUR/JPY {day.JPY}, EUR/CHF {day.CHF}")
print(f"USD/JPY = {day.JPY / day.USD:.2f}, USD/CHF = {day.CHF / day.USD:.4f}, CHF/JPY = {day.JPY / day.CHF:.2f}")

print("\nEUR/CHF around 15 January 2015")
for d, v in f.CHF.loc["2015-01-12":"2015-01-20"].items():
    print(d.date(), v)
floor = f.CHF.loc["2011-09-07":"2015-01-14"]
r = np.log(floor).diff().dropna()
print(f"\nfrom 2011-09-07 to 2015-01-14: lowest {floor.min()}, daily volatility {r.std() * 100:.2f}%")
move = np.log(f.CHF.loc["2015-01-15"] / f.CHF.loc["2015-01-14"])
print(f"move on 15 January {move * 100:.1f}% = {abs(move) / r.std():.0f} daily standard deviations")
capital, position = 5_000, 125_000
loss = position * (1 - f.CHF.loc["2015-01-15"] / f.CHF.loc["2015-01-14"])
print(f"long EUR {position:,} against francs with EUR {capital:,}: loss about {loss:,.0f} at the old rate")
usd = np.log(f.USD).diff()
print("\ncorrelation of daily changes against the euro:")
print(np.log(f[["USD", "JPY", "GBP", "AUD", "NOK"]]).diff().corr().round(2).to_string())
