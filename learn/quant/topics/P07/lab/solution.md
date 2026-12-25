# Lab solution

Per arrival, with f = 1 − h ÷ 1.2 for the ordinary customers:

- **captured:** h for every fill
- **price move:** −1 for every informed fill; ordinary fills average zero
- **fee:** 0.02 for every fill

```python
import random, statistics as st

def expected(h, q, fee=0.02):
    ordinary = (1 - q) * max(0, 1 - h / 1.2)
    informed = q if h < 1 else 0
    return h * (ordinary + informed), -informed, -fee * (ordinary + informed)

for q in (0.1, 0.4):
    print(f"q = {q}      captured   price move     fee     total")
    for h in (0.2, 0.4, 0.6, 0.8, 0.99):
        c, m, f = expected(h, q)
        print(f"  h = {h:<4}   {c:+.3f}      {m:+.3f}   {f:+.3f}   {c + m + f:+.3f}")

def day(h, q, rng, arrivals=100, fee=0.02):
    value = cash = 0.0
    stock = 0
    for _ in range(arrivals):
        jump = rng.choice((1, -1))
        if rng.random() < q:
            side = jump if h < 1 else 0                 # +1: the trader buys from the dealer
        else:
            side = rng.choice((1, -1)) if rng.random() < 1 - h / 1.2 else 0
        if side:
            cash += side * value + h - fee
            stock -= side
        value += jump
    return cash + stock * value

rng = random.Random(7)
for q, h in ((0.1, 0.6), (0.4, 0.99)):
    r = [day(h, q, rng) for _ in range(1000)]
    print(f"100 arrivals, q = {q}, h = {h}: average {st.fmean(r):.1f}   spread {st.stdev(r):.1f}   days with a loss {sum(x < 0 for x in r) / 1000:.0%}")
```

```text
q = 0.1      captured   price move     fee     total
  h = 0.2    +0.170      -0.100   -0.017   +0.053
  h = 0.4    +0.280      -0.100   -0.014   +0.166
  h = 0.6    +0.330      -0.100   -0.011   +0.219
  h = 0.8    +0.320      -0.100   -0.008   +0.212
  h = 0.99   +0.255      -0.100   -0.005   +0.150
q = 0.4      captured   price move     fee     total
  h = 0.2    +0.180      -0.400   -0.018   -0.238
  h = 0.4    +0.320      -0.400   -0.016   -0.096
  h = 0.6    +0.420      -0.400   -0.014   +0.006
  h = 0.8    +0.480      -0.400   -0.012   +0.068
  h = 0.99   +0.500      -0.400   -0.010   +0.090
100 arrivals, q = 0.1, h = 0.6: average 21.5   spread 52.5   days with a loss 28%
100 arrivals, q = 0.4, h = 0.99: average 9.4   spread 48.4   days with a loss 33%
```

1. to 3. A wider quote earns more per trade and loses ordinary customers. The informed ones stay, as long as h is below their gain of 1.

| | Best quote in the list | Earned per arrival |
|---|---|---|
| q = 0.1 | **0.6** | 0.219 |
| q = 0.4 | **0.99** | 0.090 |

With many informed traders the narrow quotes lose money, and 0.6 just about breaks even. The dealer is not being greedy with 0.99. The narrow quote would be a gift to people who know more. This is how a market gets wide just before important news.

In the second world the best quote sits at the edge of what is allowed. At h = 1 the informed traders would stop coming, and so the result jumps there. A best value at an edge is a reason to look at the model again.

4. Over 100 arrivals the average is about 22, and the spread between days is about **52**. More than one day in four ends with a loss, although every quote had a positive expected value. The price keeps moving while you hold what the last customers left you. The usual answer is to shift both quotes a little so that the next customer takes the stock off your hands.
