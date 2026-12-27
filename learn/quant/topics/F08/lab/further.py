"""Panels: the same shares over many days. Fixed effects, and too few groups."""
import numpy as np

rng = np.random.default_rng(6)

print("80 shares, 50 weeks. Does more trading narrow the spread? True effect -0.50")
quality = rng.normal(0, 1, 80)[:, None]                      # never observed
activity = 1.0 * quality + rng.normal(0, 1, (80, 50))
spread = 8 - 0.5 * activity - 1.5 * quality + rng.normal(0, 1, (80, 50))
slope = lambda x, y: ((x - x.mean()) * (y - y.mean())).sum() / ((x - x.mean()) ** 2).sum()
within = lambda a: a - a.mean(1, keepdims=True)
print(f"  all rows together          {slope(activity, spread):.2f}")
print(f"  only averages of the shares {slope(activity.mean(1), spread.mean(1)):.2f}")
print(f"  within each share          {slope(within(activity), within(spread)):.2f}")

print("\nno effect at all, but shocks shared by a whole day: how often is |t| above the limit (should be 5%)?")
print("days   rows    each row separate   by day, limit 1.96   by day, limit of t   wild bootstrap by day")
T95 = {5: 2.776, 10: 2.262, 50: 2.010}
for days in (5, 10, 50):
    n, hits, reps = 100, np.zeros(4), 1000
    signs = rng.choice([-1.0, 1.0], (399, days))
    for _ in range(reps):
        x = rng.normal(0, 1, (days, 1)) + rng.normal(0, 1, (days, n))
        y = rng.normal(0, 0.5, (days, 1)) + rng.normal(0, 1, (days, n))
        x -= x.mean()
        y -= y.mean()
        sxx = (x**2).sum()
        b = (x * y).sum() / sxx
        e = y - b * x
        plain = b / np.sqrt(e.var() / sxx)
        fix = days / (days - 1)
        t = b / np.sqrt(fix * ((x * e).sum(1) ** 2).sum()) * sxx
        # wild bootstrap: impose "no effect", flip the sign of whole days
        xy, xx = (x * y).sum(1), (x * x).sum(1)
        bb = signs @ xy / sxx
        score = signs * xy - bb[:, None] * xx
        tb = bb * sxx / np.sqrt(fix * (score**2).sum(1))
        hits += [abs(plain) > 1.96, abs(t) > 1.96, abs(t) > T95[days], np.mean(np.abs(tb) >= abs(t) - 1e-12) < 0.05]
    print(f"{days:4}   {days * n:5}   {hits[0] / reps:15.1%}   {hits[1] / reps:17.1%}   {hits[2] / reps:18.1%}   {hits[3] / reps:18.1%}")
