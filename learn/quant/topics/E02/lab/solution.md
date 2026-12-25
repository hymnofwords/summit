# Lab solution

1. Of 1,000 customers, 200 are informed.

| | Buy | Sell | Total |
|---|---|---|---|
| Informed | 180 | 20 | 200 |
| Uninformed | 400 | 400 | 800 |
| Total | **580** | 420 | 1,000 |

Among the 580 buyers, 180 are informed: 180 ÷ 580 = **0.310**.

```python
import random

def posterior(prior, p_if_yes, p_if_no):
    total = prior * p_if_yes + (1 - prior) * p_if_no
    if total == 0:
        raise ValueError("this evidence is impossible under both answers")
    return prior * p_if_yes / total

for prior in (0, 0.01, 0.2, 0.5, 1):
    print(f"prior {prior}: after one buy {posterior(prior, 0.9, 0.5):.3f}")

once = posterior(0.2, 0.9, 0.5)
print("two buys:", round(posterior(once, 0.9, 0.5), 3), "  one buy, one sale:", round(posterior(once, 0.1, 0.5), 3))

rng = random.Random(7)
buys = informed_buys = 0
for _ in range(100_000):
    informed = rng.random() < 0.2
    if rng.random() < (0.9 if informed else 0.5):
        buys += 1
        informed_buys += informed
print("simulated share of informed customers among buyers:", round(informed_buys / buys, 3))
try:
    posterior(0.2, 0, 0)
except ValueError as e:
    print("refused:", e)
```

```text
prior 0: after one buy 0.000
prior 0.01: after one buy 0.018
prior 0.2: after one buy 0.310
prior 0.5: after one buy 0.643
prior 1: after one buy 1.000
two buys: 0.448   one buy, one sale: 0.083
simulated share of informed customers among buyers: 0.312
refused: this evidence is impossible under both answers
```

3. A prior of 0 stays 0 and a prior of 1 stays 1. No evidence can move someone who was certain from the start. With a prior of 1% even a buy leaves you below 2%: most buyers are still ordinary people, simply because there are so many of them.
4. After two buys the figure is **0.448**. You may chain the steps only if the two buys are independent **once you know the type** of the customer. If both buys belong to one order that was cut in two, you have counted the same evidence twice.
5. The simulated share is 0.312. With 58,000 buyers the typical error is about 0.002, so it fits.
