# Lab solution

```python
import math, random

def wait(rate, u):
    return -math.log(1 - u) / rate

rng = random.Random(4)
n = 100_000
print("wait at u=0 and u=0.5:", wait(0.5, 0) + 0, round(wait(0.5, 0.5), 3))

w = sorted(wait(0.5, rng.random()) for _ in range(n))
print("waits:     mean", round(sum(w) / n, 3), " median", round(w[n // 2], 3))

y = sorted(math.exp(rng.gauss(0, 0.5)) for _ in range(n))
print("lognormal: mean", round(sum(y) / n, 3), " median", round(y[n // 2], 3))

print("squares below 0.25:", sum(rng.random() ** 2 < 0.25 for _ in range(n)) / n)

for size in (1_000, 10_000, 100_000):
    print(size, "draws, |Z| > 3 in five runs:",
          [sum(abs(rng.gauss(0, 1)) > 3 for _ in range(size)) for _ in range(5)])
```

```text
wait at u=0 and u=0.5: 0.0 1.386
waits:     mean 2.002  median 1.38
lognormal: mean 1.132  median 0.999
squares below 0.25: 0.50012
1000 draws, |Z| > 3 in five runs: [4, 2, 2, 4, 3]
10000 draws, |Z| > 3 in five runs: [32, 40, 30, 25, 25]
100000 draws, |Z| > 3 in five runs: [252, 282, 252, 272, 272]
```

1. The wait is 0 at u = 0 and 1.386 at u = 0.5. That second number is the **median**, because half of all u lie below 0.5.
2. The mean is 1 ÷ 0.5 = 2 and the median ln 2 ÷ 0.5 = 1.386. A few long waits pull the mean up.
3. The median of Y is e⁰ = 1, because half of the X values are below 0. The mean is e^(0.5² ÷ 2) = 1.133. It is larger, because e^x stretches the high side more than the low side.
4. Half. A square is below 0.25 exactly when the uniform is below 0.5.
5. The chance of |Z| > 3 is 0.27%.

| Draws | Expected count | Typical miss | In percent |
|---|---|---|---|
| 1,000 | 2.7 | 1.6 | 61% |
| 10,000 | 27 | 5.2 | 19% |
| 100,000 | 270 | 16 | 6% |

The five runs with 1,000 draws jump between 2 and 4. For a count that is steady to about 6% you need 100,000 draws. The typical miss is close to the square root of the expected count.
