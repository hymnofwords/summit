# Going further · Your tree against the library

*Optional. This sheet goes deeper than the five lessons and does not count towards completing the topic.*

### N04.05.b · Agreeing to the last digit

You have written an option tree. Is it right? A comparison with a recognised library is a strong test, *if* you can explain every difference. We take an American put: share 100, strike 105, rate 5%, dividend yield 2%, volatility 25%, from 15 January to 15 July 2027. The library is QuantLib.

### Difference 1: what is half a year?

Own first calculation with T = 0.5: 9.162. The library says 9.139. A difference of 0.02: too large for rounding.

```output
181 days: 'half a year' = 0.5, actual days / 365 = 0.495890
```

Between the two dates lie 181 days. With the common convention days/365 that is 0.4959 years, not 0.5. Another library setting (days/360) yields yet another price. **Contracts have dates, not times.** The conversion is an agreement (C07), and you have to know it.

For the European put, where there is a formula, both then agree:

```output
QuantLib 1.44.1, days / 365, continuous rates
  European, formula              8.902891   own minus library -1.6e-14
  European, with days / 360      8.936618
```

Difference 10⁻¹⁴, the accuracy of the computer. With this, all *inputs* are proved equal: days, rates, dividends, volatility. What still differs must lie in the *tree*.

### Difference 2: the probability

```output
  American tree        library   own minus library: exact chance   simple chance   simple, last step missing
    100 steps         9.155971                          -2.9e-05        +2.0e-13        -4.4e-02
    101 steps         9.138198                          -2.9e-05        +2.2e-13        -8.8e-03
   1001 steps         9.140006                          -2.9e-06        +0.0e+00        -1.1e-03
   2000 steps         9.139269                          +1.1e-03        +1.1e-03        -1.1e-12
```

With 100 steps, 0.00003 is missing. That is small, but not zero, and with the same number of steps two equal trees ought to give *equal* numbers.

There are two usual formulas for the probability of an up-step:

- exact: q = (e^((r−d)Δt) − 1/u)/(u − 1/u). The share then earns the riskless rate exactly in every step.
- simple: q = ½ + ½ × (r − d − σ²/2)√Δt/σ. Equal up to a small error that disappears as the steps become finer.

With the simple one, the difference drops to 10⁻¹³. So this is what the library uses.

### Difference 3: a step is missing

With 2,000 steps the gap is suddenly larger: 0.0011, in spite of the finer tree. And with 1,001 steps it is zero. This is not noise.

A guess: with certain numbers of steps, the library does not count the payoff at the *last* point in time. Then its result would have to equal a tree with one step fewer, ending one step earlier. Last column: **10⁻¹²**. The guess is right.

```output
  all step numbers from 100 to 399: {'complete': 251, 'last step missing': 49, 'neither': 0}
  American, its grid method      9.139848
```

![Our tree swings around the limit; at some step numbers the library lies clearly below.](figures/steps.svg)

Of 300 step numbers, 251 are complete, for 49 the last step is missing, and none is unexplained. The probable cause is that two times which ought to be equal differ in the last binary digit, so that "not later than expiry" is answered with no. We have *not* read this in the source code. It is a conclusion from the numbers, for version 1.44.1 and for the American exercise only.

Is it serious? With 2,000 steps 0.001 is missing on 9.14. With 150 to 200 steps it is up to 0.02, as the picture shows. For a rough price that is unimportant. But a price that jumps when you go from 1,000 to 1,001 steps ruins every *difference* calculated from it, for example a delta from two trees.

> [!why] The method is worth more than the result
> First make the simplest case agree (European, formula). Then change *one* thing at a time. A difference that you can explain down to 10⁻¹² is a proof. A difference "of about 0.02, probably rounding" is an unanswered question.

> [!watch] A library is not the truth
> It is well tested, but it has its own conventions, approximations and corners. And two programs can agree and both be wrong for your *contract*: discrete dividends, a holiday at expiry, settlement in shares. First read the contract, then compare.

### Exercises

**1.** The library gives 8.936618 with days/360, and 8.902891 with days/365. Which T does the first correspond to?

<details class="answer">
<summary>Solution</summary>

181/360 = **0.5028** years. More time, a higher price here.

</details>

**2.** With 100 and 101 steps the tree yields 9.156 and 9.138. The grid method says 9.1398. What simple trick makes the tree better?

<details class="answer">
<summary>Solution</summary>

Take the average of both: **9.1471**. The tree swings around the limit, depending on where the strike lies between the nodes. The average is closer than the 100-step value; even better are trees that place a node exactly at the strike.

</details>

**3.** Your European price agrees to 10⁻¹⁴, but the American one is *below* the European. What is wrong?

<details class="answer">
<summary>Solution</summary>

That is impossible: the American has all the rights of the European, and more. Probably you do not compare with the immediate payoff at each node, or you calculate the payoff from the wrong price (index shifted by one).

</details>

**4.** You want to compute a delta by pricing at 100 and at 100.01. Why is difference 3 dangerous there?

<details class="answer">
<summary>Solution</summary>

Delta is about the difference of the prices divided by 0.01. If the step is missing in one of the prices but not in the other, 0.0011/0.01 = **0.11** is added to the delta. Always use the same number of steps and the same dates, or read the delta off *one* tree.

</details>

### The whole program

Run it with `python learn/quant/topics/N04/lab/further.py` from the project folder. Try the task on your own first.

<details class="spoiler">
<summary>Show the code</summary>

```python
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
```

</details>
