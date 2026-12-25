# Lab solution

The model: each day 1% of the gap disappears and noise with a size of 0.35 is added. You hold a position of 100 that earns when the gap shrinks. The rule closes the trade when half of your own money is gone.

```python
import random

def run(leverage, seed, fee=False, days=500):
    rng = random.Random(seed)
    start = cash = 100 / leverage                 # own money behind a position of 100
    gap = 2.0
    for _ in range(days):
        new = 0.99 * gap + rng.gauss(0, 0.35)
        cash -= new - gap                         # a wider gap is a loss
        if fee:
            cash -= 0.002 + (0.01 if new > 4 else 0)
        gap = new
        if cash < start / 2:
            return True, cash - start
    return False, cash - start

path = 2.0 * 0.99 ** 500
print(f"without noise the gap ends at {path:.2f}: a gain of {2 - path:.2f} on a position of 100")
print("leverage   fee   forced out   average result (% of own money)")
for fee in (False, True):
    for leverage in (2, 5, 10):
        r = [run(leverage, s, fee) for s in range(2000)]
        out = sum(forced for forced, _ in r) / 2000
        print(f"{leverage:8d}   {'yes' if fee else 'no ':3s}   {100 * out:9.1f}%   {sum(p for _, p in r) / 2000 * leverage:+.1f}%")
```

```text
without noise the gap ends at 0.01: a gain of 1.99 on a position of 100
leverage   fee   forced out   average result (% of own money)
       2   no          0.0%   +4.0%
       5   no          0.0%   +10.1%
      10   no          7.8%   +15.5%
       2   yes         0.0%   +1.4%
       5   yes         0.2%   +3.5%
      10   yes        18.1%   -0.1%
```

1. Without noise the gap goes from 2 to almost 0. **In every row of the table you are right about the direction.**
2. and 3. Without a fee:

| Leverage | Own money | Gap that ends the trade | Forced out |
|---|---|---|---|
| 2 | 50 | 27 | never |
| 5 | 20 | 12 | never |
| 10 | 10 | 7 | 7.8% |

Twice the leverage should give twice the result: 10.1% × 2 = 20.2%. You get 15.5%. The missing part was lost by those who were closed out at the widest point and were not there when the gap came back.

4. The fee is small, 0.002 a day, plus 0.01 when the gap is above 4. Over 500 days it eats most of a gain of 2. At leverage 10 the average drops to about **zero** and 18% are forced out. The fee is highest exactly when the trade already hurts.

The model is still too kind. The noise is even, the lender never changes the rules, and nobody else is selling the same trade.
