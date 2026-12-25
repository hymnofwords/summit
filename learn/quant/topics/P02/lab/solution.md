# Lab solution

```python
import random

def tape(n, impact, seed):
    rng = random.Random(seed)
    value, mids, signs = 100.0, [], []
    for _ in range(n):
        sign = rng.choice((1, -1))                      # +1: the customer buys at the ask
        mids.append(value)
        signs.append(sign)
        value += impact * sign
    return mids, signs

def spreads(n, impact, seed=2):
    mids, signs = tape(n, impact, seed)
    print(f"impact {impact}, {n} trades: quoted 0.080   effective {2 * 0.04:.3f}", end="   realised")
    for horizon in (1, 10, 100):
        x = [2 * s * (mids[t] + 0.04 * s - mids[t + horizon]) for t, s in enumerate(signs[:n - horizon])]
        print(f"  {horizon}: {sum(x) / len(x):.3f}", end="")
    print()
    return [m + 0.04 * s for m, s in zip(mids, signs)]

prices = spreads(1_000, 0.0)
for every in (1, 10, 100):
    p = prices[::every]
    print(f"   every {every:3d}. trade: realised variance {sum((b - a) ** 2 for a, b in zip(p, p[1:])):.3f}")
spreads(1_000, 0.01)
spreads(200_000, 0.01)
```

```text
impact 0.0, 1000 trades: quoted 0.080   effective 0.080   realised  1: 0.080  10: 0.080  100: 0.080
   every   1. trade: realised variance 3.168
   every  10. trade: realised variance 0.352
   every 100. trade: realised variance 0.019
impact 0.01, 1000 trades: quoted 0.080   effective 0.080   realised  1: 0.060  10: 0.056  100: 0.053
impact 0.01, 200000 trades: quoted 0.080   effective 0.080   realised  1: 0.060  10: 0.060  100: 0.060
```

1. With a flat value all three spreads are **0.08**, at every horizon. The dealer keeps everything.
2. The value never moved, but the trades jump between 99.96 and 100.04. Counting every trade gives a variance of 3.17, every tenth 0.35, every hundredth 0.02. All of it is **bounce**. The more often you look, the more of it you count. The last figure rests on nine differences only, so it is rough.
3. and 4. Now each buy lifts the value by 0.01 and each sell lowers it.

| | Changed? | Why |
|---|---|---|
| Quoted | no, 0.08 | the quotes are still 0.04 on each side |
| Effective | no, 0.08 | it is measured at the moment of the trade |
| Realised | **yes, 0.06** | the value moves 0.01 against the dealer, and the full spread counts it twice |

In a single run of 1,000 trades the figures at longer horizons wander, 0.056 and 0.053. With 200,000 trades all three are 0.060. Later trades push the value up and down at random. They add noise and no cost.

So the customer pays 0.08 and the dealer keeps 0.06. The difference is the price of trading with people who know something.
