# Lab solution

```python
import random

def walk(levels, qty):
    """Average price for buying `qty` from the displayed (price, size) levels."""
    left, cost = qty, 0.0
    for price, size in levels:
        take = min(left, size)
        cost += take * price
        left -= take
        if left == 0:
            return cost / qty
    raise ValueError(f"only {qty - left} shares are shown")

book = [(10.00, 100), (10.01, 200), (10.03, 300)]
for qty in (100, 400, 700):
    try:
        print(f"buy {qty}: average {walk(book, qty):.4f}")
    except ValueError as e:
        print(f"buy {qty}: refused, {e}")

# 20 children, 10 steps apart; each pushes the middle up by 0.001, half of it fades over 50 steps
half_spread, push, gap, fade = 0.005, 0.001, 10, 50
mid = lambda t: sum(push * (1 - 0.5 * min(1, (t - s) / fade)) for s in range(0, 20 * gap, gap) if s < t)
paid = [mid(s) + half_spread for s in range(0, 20 * gap, gap)]
print("child slippage, against the middle just before it:", half_spread)
print("parent slippage, against the middle at the start: ", round(sum(paid) / 20, 5))
print("middle after the last child:", round(mid(191), 5), "  long after:", round(mid(1000), 5))

def no_impact(n=10_000, seed=1):
    rng = random.Random(seed)
    every, completed = [], []
    for _ in range(n):
        m, complete = 0.0, True
        for _ in range(20):
            m += rng.gauss(0, 0.001)
            if m > 0.002:                               # the price ran away: cancel the rest
                complete = False
                break
        every.append(m)
        if complete:
            completed.append(m)
    return sum(every) / n, sum(completed) / len(completed), len(completed) / n

print("true impact zero: all orders %+.5f   completed only %+.5f   completed %.0f%%" % (lambda a, b, c: (a, b, 100 * c))(*no_impact()))
```

```text
buy 100: average 10.0000
buy 400: average 10.0125
buy 700: refused, only 600 shares are shown
child slippage, against the middle just before it: 0.005
parent slippage, against the middle at the start:  0.01065
middle after the last child: 0.01145   long after: 0.01
true impact zero: all orders +0.00004   completed only -0.00338   completed 43%
```

1. 100 shares cost 10.00 each. 400 cost 10.0125 on average. For 700 there are only 600 on display, so the function **refuses**. If it returned the price of the 600, it would report a cost for a trade that did not happen.
2. and 3. Each child pays 0.005 above the middle **it finds**. Measured from the start the parent order pays **0.0107**, more than twice as much. The children are not getting worse at trading. Each one pushes the price up a little for the next, and the middle is already 0.011 higher at the end. After the order, half of that fades and 0.010 stays.

   A report that adds up only child slippage says "0.005, very good" and misses more than half of the cost.

4. Here the orders have **no effect at all** on the price. Over all orders the average move is zero. But the completed ones show **−0.0034**, a price that fell while you bought. It looks as if your buying made the price drop.

   Only 43% of the orders were completed: those where the price did not run away. The others were cancelled and left the sample. So measure impact on **all orders you started**, and count the unfilled part too.
