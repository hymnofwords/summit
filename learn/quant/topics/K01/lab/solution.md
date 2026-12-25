# Lab solution

```python
import random, math

def series(phi, seed=9, n=5000, vol=0.01):
    rng = random.Random(seed)
    r, out = 0.0, []
    for _ in range(n):
        r = phi * r + rng.gauss(0, vol * math.sqrt(1 - phi * phi))
        out.append(r)
    return out

def run(r, side, cost=0.0005, bug=False, lag=1, rebal=1):
    pos, g_sum, n_sum, turn_sum = 0, 0.0, 0.0, 0.0
    wg, wn = 1.0, 1.0
    start = 1 if bug else lag
    for t in range(start, len(r)):
        if bug:
            new = side * (1 if r[t] > 0 else -1)
        elif (t - start) % rebal == 0:
            new = side * (1 if r[t - lag] > 0 else -1)
        else:
            new = pos
        turn = abs(new - pos)
        g = new * r[t]
        nt = g - cost * turn
        g_sum += g; n_sum += nt; turn_sum += turn
        wg *= (1.0 + g); wn *= (1.0 + nt)
        pos = new
    years = len(r) / 250.0
    return g_sum / years, n_sum / years, wg ** (1 / years) - 1, wn ** (1 / years) - 1, turn_sum / years
```

### Results (20 years, cost 5 bp per unit traded)

| World | Variant | Additive gross | Additive net | Compounded gross | Compounded net | Turn/yr |
|---|---|---:|---:|---:|---:|---:|
| Trending (`+0.15`) | Momentum, lag 1, daily | +30.24% | +19.05% | +33.65% | +19.52% | 223.7 |
| Trending (`+0.15`) | Reversal, lag 1, daily | −30.24% | −41.42% | −27.00% | −34.74% | 223.7 |
| Trending (`+0.15`) | Momentum, lag 1, 5-day rebal | +6.50% | +3.91% | +5.41% | +2.71% | 52.0 |
| Trending (`+0.15`) | Momentum, lag 2, daily | +0.46% | −10.72% | −0.77% | −11.27% | 223.6 |
| Trending (`+0.15`) | Momentum, same-day bug | +197.80% | +186.62% | +614.06% | +539.01% | 223.7 |
| Reverting (`−0.15`) | Momentum, lag 1, daily | −25.06% | −38.42% | −23.12% | −32.75% | 267.2 |
| Reverting (`−0.15`) | Reversal, lag 1, daily | +25.06% | +11.69% | +26.91% | +11.04% | 267.2 |
| Reverting (`−0.15`) | Reversal, lag 1, 5-day rebal | +6.30% | +3.67% | +5.20% | +2.47% | 52.5 |
| Reverting (`−0.15`) | Reversal, lag 2, daily | −1.42% | −14.78% | −2.61% | −14.80% | 267.1 |
| Reverting (`−0.15`) | Momentum, same-day bug | +196.88% | +183.52% | +607.54% | +519.68% | 267.2 |

Keep additive fixed-exposure P&L and compounded wealth growth separate. Because the same-day bug earns nearly 200% additive gross per year, compounding magnifies it to over 600% per year; volatility drag pulls compounded returns slightly below additive returns when returns are small or negative.

Slowing rebalance frequency from daily to every 5 days cuts turnover from 224–267 down to ~52 per year, but also forfeits most of the 1-day signal. Adding a 1-day extra execution delay (`lag = 2`) wipes out the edge entirely before costs in both worlds.

### Stationary AR(1) price spread

With `s[t] = 0.85 * s[t - 1] + eps[t]` (`sigma = 1.0`, seed `9`, 5,000 steps): mean **−0.025**, std dev **1.884**. Threshold trading (`±1.0`) earns **+49.00/yr** gross and **+45.12/yr** net (at `0.05`/unit) on **77.8** turnover/yr.

A negative return autocorrelation (`phi = -0.15`) means consecutive *changes* tend to reverse; it does **not** guarantee that a price *spread* is stationary with a finite mean and variance (a random walk with bounce-back in changes or a drifting ratio can still wander without bound). Check the spread level itself for stationarity.

### One market, eight topics

1. `53 ÷ 54 − 1 =` **−1.85%** (`≤ 0`), so the rule decides after Day 8's close to **sell all 76 shares of KITE** at Day 9's open.
2. Once execution waits for the next close after the signal is observed, the 1-day bounce has already happened before the order fills, so fast reversal loses even before costs (`−11.1%` KITE, `−96.0%` LARK). Trading 9 to 16 times as often (`1,357–1,405` units vs `83–149`) then adds `271.4%` (KITE) and `281.0%` (LARK) of cost drag at 20 bp, driving net P&L to `−282.5%` and `−377.0%`. Note that this 1,250-session companion uses a 40-day unit-sign trend, distinct from T03's 20-day volatility-scaled sealed rehearsal.
