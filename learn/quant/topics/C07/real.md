# Real data · The bond market of 2020 to 2023

*Real market data: US Treasury par yields, up to 30 November 2026. The files are in `learn/quant/shared/real/`, the sources in `SOURCES.txt` there. This sheet does not count towards completing the topic.*

### The case

In August 2020 the US government borrowed for ten years at 0.52%. In October 2023 it paid 4.98%. "Government bonds are safe" was said by many who held them. What did duration and convexity say?

![Two US Treasury curves: one near zero, one near five percent.](figures/real-curves.svg)

### Your task

1. Take the par yields of 4 August 2020. A par bond has its yield as its coupon and costs 100. Calculate duration and convexity of the 10-year bond.
2. What does it lose if the yield jumps to the value of October 2023? Exactly, with duration only, with convexity.
3. Value it properly: on 19 October 2023 it has only about seven years left.
4. Determine from the 1-, 2- and 3-year par yields of October 2023 the discount factors, zero rates and forward rates.

### The result

```output
            2y     5y    10y    30y
2020-08-04   0.11   0.19   0.52   1.19
2023-10-19   5.14   4.95   4.98   5.11

10-year bond of August 2020: coupon 0.52%, duration 9.73, convexity 101.1
yield +4.46 points at once: exact -34.8, duration only -43.4, with convexity -33.4
three years later (7 years left, yield 5.0%): price 73.8
30-year bond, coupon 1.19%: price at 5.11% with 27 years left 42.9

Bootstrap of 2023-10-19 (yearly payments, a simplification)
1 years: par 5.44%  discount factor 0.9484  zero 5.44%  forward 5.44%
2 years: par 5.14%  discount factor 0.9047  zero 5.13%  forward 4.83%
3 years: par 5.01%  discount factor 0.8639  zero 5.00%  forward 4.73%
```

### What it says

**A low coupon means a long duration.** With a coupon of 0.52% nearly all the money comes at the end, so the duration is 9.73 of 10 years. In 2006, with a coupon of 5%, it was below 8. The bonds were thus at their most dangerous exactly when they paid the least.

**Duration alone exaggerates by nine points.** −43.4 instead of −34.8. For a change of 4.46 points the curvature must be included: +½ × 101.1 × 0.0446² = +10.1 points. That gives −33.4, and the rest is the third-order term.

**Time heals a little.** The bond has moved down the curve to seven years: price 73.8 instead of 65.2. Coupons of about 1.7 have been added. The 30-year bond with its coupon of 1.19% stands at **42.9**. That is a loss of 57% on a paper that nobody believes will default.

**Inverted curve, falling forwards.** One year costs 5.44%, two years 5.13%. So the market pays only 4.83% for the *second* year: it expected falling short rates, or it wanted to pay for the insurance of long bonds.

> [!why] Why the bank fails although the state pays
> The bond pays 100 in the end, as promised. Whoever can wait loses "only" the higher interest that they could have received elsewhere. Whoever must sell in 2023, because depositors want their money, turns the loss on paper into a real one. This happened to Silicon Valley Bank in March 2023.

### Questions

**1.** The loss with duration only is −43.4%, but duration 9.73 × 4.46 gives this directly. Calculate the convexity contribution yourself.

<details class="answer">
<summary>Solution</summary>

½ × 101.1 × 0.0446² = 0.1006: **+10.1** points. Together −33.3 (the program's −33.4 uses unrounded values).

</details>

**2.** What had one received in total (price 73.8 plus coupons for 3.2 years) from 100? And with 3-month bills at an average of, say, 1.7%?

<details class="answer">
<summary>Solution</summary>

73.8 + 1.7 = **75.5**. The bills: about 105.6. The difference of 30 is the price of ten years of fixed interest.

</details>

**3.** Check the forward of year 2 from the zero rates 5.44% and 5.13%.

<details class="answer">
<summary>Solution</summary>

1.0513²/1.0544 − 1 = **4.82%** (4.83% unrounded).

</details>

**4.** A bank holds 80 billion of such bonds with a duration of 5 and has 12 billion of equity. By how much must yields rise for the equity to be gone (without convexity)?

<details class="answer">
<summary>Solution</summary>

12/80 = 15% ÷ 5 = **3 points**. From 2020 to 2023 they rose by more than four.

</details>

**5.** The program uses the 7-year yield of the par curve for a bond with a coupon of 0.52%. What is imprecise about it?

<details class="answer">
<summary>Solution</summary>

The par yield belongs to a bond with a *5% coupon*. A paper with almost no coupons is nearly a **zero-coupon bond** and should be discounted with the zero rates. Here the difference is small, since the curve is flat between 5 and 10 years.

</details>

### The whole program

Run it with `python learn/quant/topics/C07/lab/real.py` from the project folder (needs numpy and pandas). Try the task on your own first.

<details class="spoiler">
<summary>Show the code</summary>

```python
"""Real yield curves: price, duration, and the bond market of 2020 to 2023."""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "shared" / "real"))
from load import yields

def price(coupon, y, years):
    """Price per 100 face; half-yearly coupons and compounding, all rates in percent."""
    n = np.arange(1, int(round(years * 2)) + 1)
    d = (1 + y / 200) ** -n
    return coupon / 2 * d.sum() + 100 * d[-1]


def duration_convexity(coupon, y, years, h=0.01):
    p, up, down = (price(coupon, y + k, years) for k in (0, h, -h))
    return -(up - down) / (2 * h / 100) / p, (up - 2 * p + down) / (h / 100) ** 2 / p


curve = yields()
low, high = curve.loc["2020-08-04"], curve.loc["2023-10-19"]
print("            2y     5y    10y    30y")
print("2020-08-04", *(f"{low[c]:6.2f}" for c in ("2y", "5y", "10y", "30y")))
print("2023-10-19", *(f"{high[c]:6.2f}" for c in ("2y", "5y", "10y", "30y")))

c = low["10y"]
D, C = duration_convexity(c, c, 10)
dy = (high["10y"] - c) / 100
print(f"\n10-year bond of August 2020: coupon {c}%, duration {D:.2f}, convexity {C:.1f}")
print(f"yield +{dy * 100:.2f} points at once: exact {price(c, high['10y'], 10) - 100:.1f}, "
      f"duration only {-D * dy * 100:.1f}, with convexity {(-D * dy + C * dy * dy / 2) * 100:.1f}")
# In October 2023 the bond has about 6.8 years left; read its yield between 5 and 7 years.
left = 7.0
print(f"three years later (7 years left, yield {high['7y']}%): price {price(c, high['7y'], left):.1f}")
c30 = low["30y"]
print(f"30-year bond, coupon {c30}%: price at {high['30y']}% with 27 years left {price(c30, high['30y'], 27):.1f}")

print("\nBootstrap of 2023-10-19 (yearly payments, a simplification)")
d = {}
for t, y in ((1, high["1y"]), (2, high["2y"]), (3, high["3y"])):
    d[t] = (1 - y / 100 * sum(d.values())) / (1 + y / 100)
    before = d.get(t - 1, 1.0)
    print(f"{t} years: par {y:.2f}%  discount factor {d[t]:.4f}  zero {(d[t] ** (-1 / t) - 1) * 100:.2f}%  forward {(before / d[t] - 1) * 100:.2f}%")
```

</details>
