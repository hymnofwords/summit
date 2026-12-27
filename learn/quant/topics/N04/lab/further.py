"""An American put, priced by our own tree and by QuantLib. Where does the difference come from?

The own part needs only numpy. For the comparison: python -m pip install QuantLib (in an environment of its own).
"""
from datetime import date
from math import erf, exp, log, sqrt

import numpy as np

S, K, RATE, DIV, VOL = 100.0, 105.0, 0.05, 0.02, 0.25
START, END = date(2027, 1, 15), date(2027, 7, 15)


def tree(t, steps, american=True, chance="exact"):
    dt = t / steps
    u = exp(VOL * sqrt(dt))
    q = (exp((RATE - DIV) * dt) - 1 / u) / (u - 1 / u)      # one step earns exactly the riskless rate
    if chance == "simple":                                  # the same to first order in dt
        q = 0.5 + 0.5 * (RATE - DIV - VOL**2 / 2) * sqrt(dt) / VOL
    price = S * u ** np.arange(-steps, steps + 1, 2.0)
    value = np.maximum(K - price, 0)
    for n in range(steps - 1, -1, -1):
        value = exp(-RATE * dt) * (q * value[1:] + (1 - q) * value[:-1])
        price = S * u ** np.arange(-n, n + 1, 2.0)
        if american:
            value = np.maximum(value, K - price)
    return value[0]


def black_scholes_put(t):
    N = lambda x: 0.5 * (1 + erf(x / sqrt(2)))
    d1 = (log(S / K) + (RATE - DIV + VOL**2 / 2) * t) / (VOL * sqrt(t))
    return K * exp(-RATE * t) * N(-(d1 - VOL * sqrt(t))) - S * exp(-DIV * t) * N(-d1)


days = (END - START).days
half, actual = 0.5, days / 365
print(f"{days} days: 'half a year' = 0.5, actual days / 365 = {actual:.6f}")
print("own numbers                       T = 0.5     T = days/365")
print(f"  European, formula            {black_scholes_put(half):10.6f}  {black_scholes_put(actual):10.6f}")
for steps in (100, 101, 2000):
    print(f"  European, tree {steps:4} steps    {tree(half, steps, False):10.6f}  {tree(actual, steps, False):10.6f}")
for steps in (100, 101, 2000):
    print(f"  American, tree {steps:4} steps    {tree(half, steps):10.6f}  {tree(actual, steps):10.6f}")

try:
    import QuantLib as ql
except ImportError:
    raise SystemExit("\nQuantLib is not installed: the comparison is left out.")

today, expiry = ql.Date(15, 1, 2027), ql.Date(15, 7, 2027)
ql.Settings.instance().evaluationDate = today


def library(engine, american, count=ql.Actual365Fixed()):
    flat = lambda r: ql.YieldTermStructureHandle(ql.FlatForward(today, r, count))   # continuous compounding
    process = ql.BlackScholesMertonProcess(ql.QuoteHandle(ql.SimpleQuote(S)), flat(DIV), flat(RATE),
                                           ql.BlackVolTermStructureHandle(ql.BlackConstantVol(today, ql.NullCalendar(), VOL, count)))
    exercise = ql.AmericanExercise(today, expiry) if american else ql.EuropeanExercise(expiry)
    option = ql.VanillaOption(ql.PlainVanillaPayoff(ql.Option.Put, K), exercise)
    option.setPricingEngine(engine(process))
    return option.NPV()


crr = lambda steps: lambda p: ql.BinomialVanillaEngine(p, "crr", steps)
grid = lambda p: ql.FdBlackScholesVanillaEngine(p, 2000, 2000)
print(f"\nQuantLib {ql.__version__}, days / 365, continuous rates")
euro = library(ql.AnalyticEuropeanEngine, False)
print(f"  European, formula            {euro:10.6f}   own minus library {black_scholes_put(actual) - euro:+.1e}")
print(f"  European, with days / 360    {library(ql.AnalyticEuropeanEngine, False, ql.Actual360()):10.6f}")
print("  American tree        library   own minus library: exact chance   simple chance   simple, last step missing")
for steps in (100, 101, 1001, 2000):
    v = library(crr(steps), True)
    short = tree(actual * (steps - 1) / steps, steps - 1, True, "simple")
    print(f"  {steps:5} steps       {v:10.6f}   {tree(actual, steps) - v:+31.1e}   {tree(actual, steps, True, 'simple') - v:+13.1e}   {short - v:+13.1e}")
counts = {"complete": 0, "last step missing": 0, "neither": 0}
for steps in range(100, 400):
    v = library(crr(steps), True)
    full = abs(tree(actual, steps, True, "simple") - v) < 1e-9
    short = abs(tree(actual * (steps - 1) / steps, steps - 1, True, "simple") - v) < 1e-9
    counts["complete" if full else "last step missing" if short else "neither"] += 1
print("  all step numbers from 100 to 399:", counts)
print(f"  American, its grid method    {library(grid, True):10.6f}")
