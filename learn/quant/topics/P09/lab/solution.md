# Lab solution

```python
import math, random

rng = random.Random(8)
truth = shown = 0.0
A, B_last, B_true = [], [], []
for minute in range(100_000):
    truth += rng.gauss(0, 1)                            # the same news for both shares
    if rng.random() < 0.2:
        shown = truth                                   # B trades, its last price is updated
    if minute % 5 == 4:
        A.append(truth); B_last.append(shown); B_true.append(truth)

diff = lambda x: [q - p for p, q in zip(x, x[1:])]

def corr(x, y):
    mx, my = sum(x) / len(x), sum(y) / len(y)
    top = sum((i - mx) * (j - my) for i, j in zip(x, y))
    return top / math.sqrt(sum((i - mx) ** 2 for i in x) * sum((j - my) ** 2 for j in y))

a, last, true = diff(A), diff(B_last), diff(B_true)
print(f"A now with B next:  last trades {corr(a[:-1], last[1:]):+.3f}   true values {corr(a[:-1], true[1:]):+.3f}")
print(f"B now with A next:  last trades {corr(last[:-1], a[1:]):+.3f}   (typical error {1 / math.sqrt(len(a)):.3f})")
print(f"same five minutes:  last trades {corr(a, last):+.3f}   true values {corr(a, true):+.3f}")

prices = [100 + rng.choice((-0.01, 0.01)) for _ in range(100_000)]
d = diff(prices)
m = sum(d) / len(d)
cov = sum((x - m) * (y - m) for x, y in zip(d, d[1:])) / (len(d) - 1)
print(f"flat price with bounce: link between neighbours {cov / (sum((x - m) ** 2 for x in d) / len(d)):+.2f}   Roll's spread {2 * math.sqrt(-cov):.4f}")
```

```text
A now with B next:  last trades +0.367   true values +0.004
B now with A next:  last trades -0.000   (typical error 0.007)
same five minutes:  last trades +0.463   true values +1.000
flat price with bounce: link between neighbours -0.50   Roll's spread 0.0200
```

1. to 3. Both shares receive exactly the same news in the same minute. Nobody leads. Yet with last trades A seems to predict B with a correlation of **+0.37**, and B does not predict A. With the true values the link is zero.

The explanation is the old price. B trades only every fifth minute on average. If it did not trade at the end of an interval, its last price is out of date and the news shows up in the **next** interval. You are not predicting B. You are predicting when its price gets updated. And you cannot trade at that old price.

There is a second symptom. The link in the same five minutes is 0.46 instead of 1.00. So a hedge ratio computed from last trades would be far too small.

Before you believe in a leader, ask how old each price is, and repeat the test with quotes instead of trades.

4. The flat price jumps between 99.99 and 100.01. Neighbouring changes have a link of **−0.5**: after a jump up the next one can only be down or nothing. Roll's formula turns that into a spread of **0.0200**, the true value. It works here because nothing else moves. If real news comes in the same direction twice, the covariance can turn positive, and then the formula has no answer.
