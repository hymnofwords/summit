# Lab solution

```python
import numpy as np

rng = np.random.default_rng(5)

def totals(r):
    """Total return of each of the 20 rules. The sum of the last k days decides the next day."""
    c = np.concatenate([[0], np.cumsum(r)])
    out = []
    for k in range(1, 21):
        signal = c[k:-1] - c[:-1 - k] > 0
        out.append(r[k:][signal].sum())
    return np.array(out)

def two_nulls(r):
    real = totals(r)
    best = real.argmax()
    shuffled = np.array([totals(rng.permutation(r)) for _ in range(199)])
    p_a = (1 + (shuffled[:, best] >= real[best]).sum()) / 200
    p_b = (1 + (shuffled.max(1) >= real[best]).sum()) / 200
    return best + 1, real[best], p_a, p_b

k, total, p_a, p_b = two_nulls(rng.normal(0, 1, 500))
print(f"winner: k = {k}, total {total:.1f}%   null A p = {p_a:.3f}   null B p = {p_b:.3f}")

many = np.array([two_nulls(rng.normal(0, 1, 500))[2:] for _ in range(200)])
print("share of 200 pure-noise studies with p <= 0.05:  A", (many[:, 0] <= 0.05).mean(), "  B", (many[:, 1] <= 0.05).mean())
```

```text
winner: k = 19, total 27.7%   null A p = 0.010   null B p = 0.045
share of 200 pure-noise studies with p <= 0.05:  A 0.32   B 0.07
```

1. to 4. In this sample the rule with k = 19 wins with 27.7%.

| Comparison | p | What it asks |
|---|---|---|
| A: shuffle, run **only the winner** | 0.010 | is this rule better than chance? |
| B: shuffle, run **all 20**, keep the best | 0.045 | is the best of 20 better than the best of 20 by chance? |

The returns are pure noise, so both should say "nothing here". This sample happens to be a lucky one, and even B falls just below 5%. The last line shows what happens over 200 such studies: A cries wolf in **32%** of them, B in about 7%, close to the 5% it promises. A forgets that the winner was picked **because** it looked good.

5. Shuffling assumes that the days are **exchangeable**: any order of them would have been equally likely. That is true for this noise. Real returns have calm and wild stretches, and shuffling single days destroys them. Shuffle whole blocks of days in that case.

The smallest p you can report is (1 + 0) ÷ (199 + 1) = **1/200 = 0.005**. If no shuffle beats the real result, write "p = 0.005 with 199 shuffles" and never "p = 0".
