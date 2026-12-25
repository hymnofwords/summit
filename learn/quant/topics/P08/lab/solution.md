# Lab solution

You buy half a tick below the mid. If the price then rises by one tick you are 1.5 ahead, if it falls you are 0.5 behind.

1. At I = 0.6 the chance of a rise is 0.5 + 0.35 × 0.6 = 0.71.

| | Rise | Fall | Value |
|---|---|---|---|
| Ignoring fills | 0.71 × 1.5 | 0.29 × (−0.5) | **+0.92** |
| You are filled | 0.71 × 0.2 = 0.142 | 0.29 | |
| Given a fill | 0.142 ÷ 0.432 = 33% | 67% | **−0.5 × 0.67 + 1.5 × 0.33 = +0.16** |

The signal says 71% up. Among your fills it is only 33%.

```python
import random

def simulate(slope, n=200_000, seed=8):
    rng = random.Random(seed)
    out = []
    for _ in range(n):
        i = rng.uniform(-1, 1)
        up = rng.random() < 0.5 + slope * i
        filled = rng.random() < 0.2 if up else True
        late = (1 if up else -1) if rng.random() < 0.8 else rng.choice((1, -1))   # a message that comes afterwards
        out.append((i, up, filled, late))
    return out

value = lambda up: 1.5 if up else -0.5                  # bought half a tick below the mid
mean = lambda v: sum(v) / len(v)

data = simulate(0.35)
print("band of I        if always filled   given a fill   filled")
for k in range(10):
    band = [d for d in data if -1 + k * 0.2 <= d[0] < -0.8 + k * 0.2]
    print(f"{-1 + k * 0.2:+.1f} to {-0.8 + k * 0.2:+.1f}   {mean([value(u) for _, u, _, _ in band]):+15.2f}"
          f"   {mean([value(u) for _, u, f, _ in band if f]):+12.2f}   {mean([f for _, _, f, _ in band]):6.0%}")

def rule(d, limit):
    x = [value(u) for i, u, f, _ in d if i > limit and f]
    return round(mean(x), 3)

later = simulate(0.10, seed=9)
print("post when I > 0.36: earned per fill", rule(data, 0.36), "  in the later period", rule(later, 0.36))
print("direction guessed right from I:", round(mean([(i > 0) == u for i, u, _, _ in data]), 3),
      "  with the late message:", round(mean([(l > 0) == u for _, u, _, l in data]), 3))
```

```text
band of I        if always filled   given a fill   filled
-1.0 to -0.8             -0.12          -0.41      85%
-0.8 to -0.6             +0.03          -0.37      79%
-0.6 to -0.4             +0.16          -0.32      74%
-0.4 to -0.2             +0.28          -0.28      68%
-0.2 to +0.0             +0.43          -0.21      62%
+0.0 to +0.2             +0.57          -0.12      58%
+0.2 to +0.4             +0.71          -0.03      51%
+0.4 to +0.6             +0.85          +0.08      46%
+0.6 to +0.8             +1.00          +0.26      41%
+0.8 to +1.0             +1.13          +0.45      35%
post when I > 0.36: earned per fill 0.227   in the later period -0.086
direction guessed right from I: 0.674   with the late message: 0.9
```

2. and 3. If you ignore fills, posting looks good nearly everywhere. Given a fill it pays only when I is above about **0.36**, in the last three or four bands. And there you are filled less than half of the time.
4. In the later period the signal is weaker, and the old rule keeps posting. It earned 0.227 ticks per fill and now loses 0.086. The orders look the same as before. Only the money tells you, so watch the result per fill, not the number of fills.
5. The signal I guesses the direction in 67% of the cases. With the late message it is **90%**. The jump is the warning. That message was sent after your decision, partly because of the move you want to predict. Take it out, and check for every input when it **arrived**.
