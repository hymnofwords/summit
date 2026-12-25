# Lab solution

```python
import math, random, statistics as st

rng = random.Random(8)

def poisson_times(rate, end):
    t, out = 0.0, []
    while True:
        t += rng.expovariate(rate)
        if t >= end:
            return out
        out.append(t)

def per_minute(times, minutes):
    c = [0] * minutes
    for t in times:
        if t < minutes:
            c[int(t)] += 1
    return c

M = 20_000
buys, sells = poisson_times(3, M), poisson_times(2, M)
both = sorted(buys + sells)
c = per_minute(both, M)
print("plain:     mean", round(st.fmean(c), 2), " variance", round(st.pvariance(c), 2))
print("buy share", round(len(buys) / len(both), 3), " mean gap", round(both[-1] / len(both), 3))

clustered = both + [t + 0.01 * rng.random() for t in both if rng.random() < 0.5]
c = per_minute(clustered, M)
print("clustered: mean", round(st.fmean(c), 2), " variance", round(st.pvariance(c), 2))

def estimates(n=1000):
    u = [rng.random() for _ in range(n)]
    plain = sum(map(math.exp, u)) / n
    half = u[: n // 2]
    anti = sum(math.exp(v) + math.exp(1 - v) for v in half) / n
    f = [math.exp(v) for v in u]
    mu, mf = st.fmean(u), st.fmean(f)
    b = sum((a - mu) * (g - mf) for a, g in zip(u, f)) / sum((a - mu) ** 2 for a in u)
    return plain, anti, mf - b * (mu - 0.5)

runs = list(zip(*(estimates() for _ in range(200))))
var = [st.pvariance(r) for r in runs]
for name, r, v in zip(("plain", "antithetic", "control"), runs, var):
    print(f"{name:11s} average {st.fmean(r):.5f}   sd {math.sqrt(v):.5f}   variance ratio {var[0] / v:.0f}")
```

```text
plain:     mean 5.02  variance 5.06
buy share 0.6  mean gap 0.199
clustered: mean 7.54  variance 12.58
plain       average 1.71806   sd 0.01616   variance ratio 1
antithetic  average 1.71835   sd 0.00273   variance ratio 35
control     average 1.71842   sd 0.00210   variance ratio 59
```

1. Two independent streams add up to one stream with rate 3 + 2 = 5. For a Poisson count the mean and the variance are both 5.
2. Three of every five arrivals are buys: 0.6. The mean gap is 1 ÷ 5 = 0.2 minutes.
3. Each arrival now brings 1 or 2 orders, 1.5 on average. The mean becomes 5 × 1.5 = **7.5**. For the variance use the average of the **square** of the group size, (1 + 4) ÷ 2 = 2.5, so 5 × 2.5 = **12.5**. When the variance of a count is well above its mean, suspect groups.
4. All three are centred on e − 1 = 1.71828. The second and third scatter far less.
5. The error shrinks with the square root of the number of draws. So the variance ratio tells you directly how much longer the plain method must run: about **35 times** against antithetic pairs and about **59 times** against the control. The theory gives 31 and 61. With 200 repeats the ratio itself is uncertain by roughly 15%.

Antithetic pairs worked because e^u only rises. For (u − 0.5)² the mirror image gives the same value again, and you would gain nothing.
