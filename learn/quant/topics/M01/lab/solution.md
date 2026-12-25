# Lab solution

```python
import math, random

rng = random.Random(1)
fine = [rng.gauss(0, math.sqrt(1 / 1024)) for _ in range(1024)]
print("pieces   sum of squares   sum of sizes")
for block in (1, 2, 4, 8, 16, 32, 64, 128, 256):
    inc = [sum(fine[i:i + block]) for i in range(0, 1024, block)]
    print(f"{len(inc):6d}   {sum(x * x for x in inc):14.3f}   {sum(abs(x) for x in inc):12.2f}")

def end_values(t, bug=False, steps=16, paths=10_000):
    dt = t / steps
    size = dt if bug else math.sqrt(dt)
    return [sum(rng.gauss(0, size) for _ in range(steps)) for _ in range(paths)]

for t in (1, 4):
    good, bad = end_values(t), end_values(t, bug=True)
    print(f"t = {t}: variance {sum(x * x for x in good) / len(good):.3f}   with the bug {sum(x * x for x in bad) / len(bad):.3f}")
```

```text
pieces   sum of squares   sum of sizes
  1024            1.006          25.77
   512            0.980          17.93
   256            1.013          13.04
   128            1.060           9.29
    64            1.199           7.13
    32            1.295           5.33
    16            1.802           4.04
     8            1.540           2.80
     4            1.618           2.30
t = 1: variance 1.010   with the bug 0.062
t = 4: variance 4.118   with the bug 0.988
```

3. All rows come from **the same** path, seen with fewer and fewer points.
   - The sum of **squares** stays near 1. That is the elapsed time. The fewer pieces, the rougher the estimate: its typical error is √(2 ÷ n), so 0.04 with 1,024 pieces and 0.7 with 4.
   - The sum of **sizes** keeps growing the closer you look: 2.3, 4.0, 7.1, 13.0, 25.8. It roughly doubles each time the number of pieces is four times larger. A path of this kind has no finite length.
4. The variance of the end value is 1 at t = 1 and 4 at t = 4: the variance equals the time.
5. The bug uses σ × Δt where σ × √Δt belongs. With 16 steps the variance falls from 1 to 1 ÷ 16 = 0.06. The plot still looks like a wiggly line, so your eye will not catch it. The check from step 4 does. Use t = 1 for it: at t = 4 the wrong value is 4² ÷ 16 = 1, and someone who expects "about 1" would nod.
