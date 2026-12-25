# Lab solution

```python
import math, random

def simulate(days, steps, gap=0.0, seed=11):
    """Each day: a jump overnight (size `gap`), then `steps` small moves worth 20% a year. Log prices."""
    rng = random.Random(seed)
    step = 0.2 / math.sqrt(252 * steps)
    price = close = 0.0
    out = []
    for _ in range(days):
        price += rng.gauss(0, gap)
        first = hi = lo = price
        for _ in range(steps):
            price += rng.gauss(0, step)
            hi, lo = max(hi, price), min(lo, price)
        out.append((price - close, hi - lo))
        close = price
    return [c * c for c, _ in out], [h * h / (4 * math.log(2)) for _, h in out]

def windows(v, n=21):
    vol = [math.sqrt(252 * sum(v[i:i + n]) / n) for i in range(0, len(v) - n + 1, n)]
    m = sum(vol) / len(vol)
    return f"average {m:.1%}  scatter {math.sqrt(sum((x - m) ** 2 for x in vol) / len(vol)):.1%}"

for name, steps, gap in (("no gaps, 100 steps", 100, 0.0), ("no gaps, 1,000 steps", 1000, 0.0), ("with night gaps", 100, 0.1 / math.sqrt(252))):
    close, rng_ = simulate(2000, steps, gap)
    print(f"{name:21s} close to close: {windows(close)}     range: {windows(rng_)}")

# forecast the next 21 days from the last `back` days, on data where volatility changes
rng = random.Random(3)
logvar, r2 = 0.0, []
for _ in range(20_000):
    logvar = 0.98 * logvar + 0.15 * rng.gauss(0, 1)
    r2.append(math.exp(logvar) * rng.gauss(0, 1) ** 2)
avg = lambda v: sum(v) / len(v)
for back in (5, 21, 63, 250):
    miss = [abs(avg(r2[t - back:t]) - avg(r2[t:t + 21])) for t in range(250, len(r2) - 21, 21)]
    print(f"forecast from the last {back:3d} days: average miss {avg(miss):.2f}")
```

```text
no gaps, 100 steps    close to close: average 20.0%  scatter 3.1%     range: average 18.9%  scatter 1.2%
no gaps, 1,000 steps  close to close: average 20.0%  scatter 3.3%     range: average 19.5%  scatter 1.5%
with night gaps       close to close: average 22.4%  scatter 3.4%     range: average 18.9%  scatter 1.2%
forecast from the last   5 days: average miss 0.85
forecast from the last  21 days: average miss 0.71
forecast from the last  63 days: average miss 0.76
forecast from the last 250 days: average miss 0.83
```

1. and 2. Without gaps the close-to-close estimate is right on average, but single months scatter by 3.1 points around 20%. The range estimate scatters by only 1.2, because it uses the whole day and not just its end. There is a price: with 100 steps a day it averages **18.9%**. The true high and low usually fall between two of your observations, so the range you see is too small. With 1,000 steps the average is 19.5%.
3. With gaps at night the true volatility rises to 22.4%, which is √(20² + 10²). Close-to-close sees that. The range estimate still says **18.9%**. It never looks at the night. If most of your risk comes from news after the close, that is the part you cannot leave out.
4. The last test uses data whose volatility drifts, and every forecast uses only the past. The scale is arbitrary; compare the rows. The best window is about **21 days**. Five days mostly repeat noise. A year is calm and remembers a market that is no longer there. The best length depends on how fast volatility changes, so choose it on old data and then leave it alone.
