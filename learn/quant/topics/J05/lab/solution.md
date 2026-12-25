# Lab solution

1. Both earn 0.10 per unit on average, so most people size them the same, or prefer B because it nearly always wins.
2. The best fraction is p − (1 − p) ÷ win.
   - A: 0.55 − 0.45 ÷ 1 = **0.10**
   - B: 0.99 − 0.01 ÷ 0.11111 = **0.90**

```python
import numpy as np

def growth(f, win, p):
    if p < 1 and f >= 1:
        return -np.inf                                   # one loss takes everything
    return p * np.log(1 + win * f) + (1 - p) * np.log(1 - f)

bets = {"A": (1.0, 0.55, 0.53), "B": (1 / 9, 0.99, 0.95)}
rng = np.random.default_rng(5)
for name, (win, p, worse) in bets.items():
    f = p - (1 - p) / win
    print(f"{name}: best fraction {f:.2f}   growth per bet {growth(f, win, p):.4f}"
          f"   if the chance is really {worse}: {growth(f, win, worse):+.4f}")
    wins = rng.binomial(1000, p, 10_000)
    log10 = (wins * np.log(1 + win * f) + (1000 - wins) * np.log(1 - f)) / np.log(10)
    print(f"   10,000 runs of 1,000 bets: median 10^{np.median(log10):.1f}   worst 10^{log10.min():.1f}"
          f"   below the start {100 * (log10 < 0).mean():.1f}%")

print("B at fraction 1: chance of no loss in 50 bets", round(0.99 ** 50, 3), " in 1,000 bets", f"{0.99 ** 1000:.5f}")
print("money after 50 wins in a row:", round((10 / 9) ** 50))
```

```text
A: best fraction 0.10   growth per bet 0.0050   if the chance is really 0.53: +0.0010
   10,000 runs of 1,000 bets: median 10^2.2   worst 10^-3.9   below the start 5.7%
B: best fraction 0.90   growth per bet 0.0713   if the chance is really 0.95: -0.0246
   10,000 runs of 1,000 bets: median 10^31.0   worst 10^18.5   below the start 0.0%
B at fraction 1: chance of no loss in 50 bets 0.605  in 1,000 bets 0.00004
money after 50 wins in a row: 194
```

3. Bet A at 0.10 grows to about 150 times the start in the median run. Still, almost 6% of the runs end with a loss after 1,000 good bets. Bet B looks unbeatable: even the worst run is a huge number.
4. Now make each win chance a little worse.

| | Average profit per unit | Growth at the old fraction |
|---|---|---|
| A, 0.53 | +0.06 | still **up** |
| B, 0.95 | +0.056 | **down** |

B still earns money on average. You lose anyway, because 0.90 is far too much for the new chance: a loss leaves you with a tenth. And how would you notice? At 0.99 you see one loss in 100 bets, at 0.95 five. A short history cannot tell you which one you have.

5. At fraction 1 a single loss takes everything. But the chance of **no** loss in 50 bets is about 60%, and those runs show the money multiplied by 194. So most short simulations look brilliant. Over 1,000 bets only about 4 in 100,000 runs survive.

The lesson is about size. The smaller and rarer the losses you have seen, the less you know about them, and the further you should stay below the formula.
