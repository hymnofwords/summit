"""A conditional probability by hand and by simulation: an alarm that is usually right."""
import numpy as np

rng = np.random.default_rng(3)
crisis, hit, false = 0.02, 0.90, 0.10
alarm = crisis * hit + (1 - crisis) * false
print(f"P(alarm) = {alarm:.4f}, P(crisis | alarm) = {crisis * hit / alarm:.4f}")
again = crisis * hit**2 / (crisis * hit**2 + (1 - crisis) * false**2)
print(f"two independent alarms: {again:.4f}")

for n in (1_000, 100_000, 10_000_000):
    c = rng.random(n) < crisis
    a = np.where(c, rng.random(n) < hit, rng.random(n) < false)
    k = a.sum()
    p = (a & c).sum() / k
    print(f"  {n:>10,} days: {k:>9,} alarms, crisis in {p:.4f} of them, plus or minus {1.96 * np.sqrt(p * (1 - p) / k):.4f}")

c = rng.random(10_000_000) < crisis
u = rng.random((2, 10_000_000))
bad = rng.random(10_000_000) < 0.5                          # half of all false alarms come from a shared data fault
one = np.where(c, u[0] < hit, u[0] < false)
two = np.where(bad, np.where(c, one, one), np.where(c, u[1] < hit, u[1] < false))
both = one & two
print(f"two alarms that share a data source half of the time: {(both & c).sum() / both.sum():.4f}")
