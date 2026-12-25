# Lab · Follow a drifting hedge ratio

The data is simulated, so you can see the hidden β that a real market would never show you. The generator is written out so that everyone gets the same numbers.

```python
import math

def data(seed=7, n=600):
    s = seed
    def u():
        nonlocal s
        s = (s * 48271) % 2147483647
        return s / 2147483647
    def z():
        return math.sqrt(-2 * math.log(u())) * math.cos(2 * math.pi * u())
    beta, xs, ys, bs = 1.2, [], [], []
    for t in range(n):
        beta += 0.03 * z()
        x = z()
        xs.append(x)
        bs.append(beta)
        ys.append(beta * x + 1.5 * z())
    return xs, ys, bs
```

For each day t from 101 to 600 (list positions 100 to 599), make three estimates of β using **days before t only**:

1. **Fixed:** least squares through the origin on days 1 to 100, never changed. The formula is Σxy ÷ Σx².
2. **Rolling:** the same formula on the 60 days before t.
3. **Filtered:** start at the fixed value with P = 0.04, then update from day 101 onwards. Use Q = 0.0009 and R = 2.25. The estimate for day t is the one held before reading day t.

Then:

1. Predict the ranking before you run anything.
2. For each method report two errors over days 101 to 600: the root mean square of (estimate − true β), and of (y − estimate × x).
3. Explain why the second set of numbers differ much less than the first.
4. Rerun the filter with Q one hundred times larger and one hundred times smaller. Describe what each does.
5. Set day 401's x and y to 1,000,000. Show that all estimates for days up to 401 are unchanged.
6. Add the backward smoother and report its β error. State why it cannot be compared with the other three.
7. Repeat question 2 for seeds 1 to 20. In how many does the filter have the smallest β error?

In real data there is no true β. Say which of your scores you could still compute.
