"""Trend and reversal on eleven real currencies, before and after costs."""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "shared" / "real"))
from load import fx

codes = ["USD", "JPY", "GBP", "CHF", "AUD", "CAD", "NOK", "SEK", "NZD", "PLN", "ZAR"]
r = -np.log(fx()[codes]).diff().dropna()
vol = np.sqrt((r ** 2).ewm(halflife=30).mean()).shift(1)
level = r.cumsum()


def run(position, cost_bp):
    """Yesterday's rates decide, today's fixing fills, tomorrow's move is earned."""
    p = (position / vol).clip(-300, 300).shift(1).fillna(0) * 0.01 / len(codes) ** 0.5
    gross = (p.shift(1) * r).sum(1).iloc[300:]
    turnover = p.diff().abs().sum(1).shift(1).iloc[300:]
    net = gross - turnover * cost_bp / 1e4
    ann = lambda x: x.mean() / x.std() * 252 ** 0.5
    return ann(gross), ann(net), turnover.mean() * 252, gross


print("rule                     gross Sharpe   net at 2 bp   net at 5 bp   turnover a year")
curves = {}
for name, pos in (("trend 20 days", np.sign(level.diff(20))), ("trend 60 days", np.sign(level.diff(60))),
                  ("trend 250 days", np.sign(level.diff(250))), ("reversal 1 day", -np.sign(r)), ("reversal 5 days", -np.sign(level.diff(5)))):
    g, n2, turn, curve = run(pos, 2)
    curves[name] = curve
    print(f"{name:24} {g:10.2f} {n2:13.2f} {run(pos, 5)[1]:13.2f} {turn:15.0f}x")
years = len(curves["trend 60 days"]) / 256
print(f"\n{years:.0f} years: standard error of a Sharpe ratio about {years ** -0.5:.2f}")
c = curves["trend 60 days"]
print("\ntrend 60 days, gross Sharpe by period:")
for a, b in (("2000", "2007"), ("2008", "2014"), ("2015", "2020"), ("2021", "2026")):
    x = c.loc[a:b]
    print(f"{a}-{b}: {x.mean() / x.std() * 252 ** 0.5:+.2f}")
franc = c.copy()
print(f"\nresult on 15 January 2015: {c.loc['2015-01-15'] / c.std():+.1f} sd of a usual day")
