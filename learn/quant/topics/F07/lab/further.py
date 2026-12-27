"""A rule change for half of the shares: what did it do to the spread? Simulated, so the true answer is known (-0.80 bp)."""
import numpy as np

rng = np.random.default_rng(4)
SHARES, WEEKS, START, TRUE = 40, 60, 30, -0.80              # 20 shares get the new rule from week 30


def market(extra_trend=0.0, rng=rng):
    level = rng.normal(6, 1.5, SHARES)[:, None]             # each share has its own usual spread
    level[:20] += 2                                         # the treated ones are less liquid
    common = np.cumsum(rng.normal(0, 0.15, WEEKS)) + np.where(np.arange(WEEKS) >= START, 1.0, 0)   # the whole market gets dearer
    own = np.zeros((SHARES, WEEKS))
    shock = rng.normal(0, 0.45, (SHARES, WEEKS))
    own[:, 0] = shock[:, 0]
    for t in range(1, WEEKS):
        own[:, t] = 0.8 * own[:, t - 1] + shock[:, t]       # a share that is wide stays wide for weeks
    y = level + common + own
    y[:20, START:] += TRUE
    y[:20] += extra_trend * np.arange(WEEKS)
    return y


def did(y, start=START, last=WEEKS):
    """Change of each share, then treated minus untreated. One number per share, so the shares are the clusters."""
    change = y[:, start:last].mean(1) - y[:, :start].mean(1)
    a, b = change[:20], change[20:]
    return a.mean() - b.mean(), np.sqrt(a.var(ddof=1) / 20 + b.var(ddof=1) / 20)


def naive_se(y):
    """Pretends that every share-week is a separate piece of evidence."""
    before, after = y[:, :START], y[:, START:]
    r = np.concatenate([before - before.mean(1, keepdims=True), after - after.mean(1, keepdims=True)], 1)
    r = r - np.stack([r[:20].mean(0)] * 20 + [r[20:].mean(0)] * 20)
    return np.sqrt(r.var() * (1 / (20 * START) + 1 / (20 * (WEEKS - START))) * 2)


y = market()
t0, t1, c0, c1 = y[:20, :START].mean(), y[:20, START:].mean(), y[20:, :START].mean(), y[20:, START:].mean()
print("average spread in bp      before    after   change")
print(f"  with the new rule      {t0:7.2f}  {t1:7.2f}  {t1 - t0:7.2f}")
print(f"  without                {c0:7.2f}  {c1:7.2f}  {c1 - c0:7.2f}")
d, se = did(y)
print(f"  difference of the changes: {d:.2f}, standard error {se:.2f} (by share), {naive_se(y):.2f} (every week counted separately)")

gaps = y[:20].mean(0) - y[20:].mean(0)
base = gaps[START - 6:START].mean()
print("\ngap treated minus untreated in six-week blocks, last block before the change = 0")
print("  " + "  ".join(f"{gaps[k:k + 6].mean() - base:5.2f}" + (" |" if k == START - 6 else "") for k in range(0, WEEKS, 6)))
fake, fake_se = did(y, 15, START)
print(f"placebo: pretend the change came in week 15, use only weeks 0 to 29: {fake:.2f}, standard error {fake_se:.2f}")

w = market(extra_trend=-0.03, rng=np.random.default_rng(4))
d2, se2 = did(w)
f2, fs2 = did(w, 15, START)
print(f"\nsame market, but the treated shares were already improving by 0.03 a week: estimate {d2:.2f} (true -0.80), placebo {f2:.2f}, error {fs2:.2f}")

sims = [(did(m)[0], did(m)[1], naive_se(m)) for m in (market() for _ in range(2000))]
s = np.array(sims)
for name, col, z in (("by share", 1, 2.02), ("every week separately", 2, 1.96)):
    print(f"2,000 markets, 95% interval {name}: contains the truth in {np.mean(np.abs(s[:, 0] - TRUE) < z * s[:, col]):.1%}")

print("\ntwo rule dates, no untreated shares, effect grows by 1 each period (periods 0 to 4; early from 1, late from 3)")
Y = np.zeros((2, 5))
D = np.zeros((2, 5))
for g, first in enumerate((1, 3)):
    for t in range(5):
        if t >= first:
            Y[g, t], D[g, t] = -(t - first + 1), 1
demean = lambda a: a - a.mean(1, keepdims=True) - a.mean(0, keepdims=True) + a.mean()
dd = demean(D)
print("  true average effect", round(Y[D == 1].mean(), 2), "| regression with share and period effects", round((dd * Y).sum() / (dd * D).sum(), 2))
print("  weight of each treated period:", np.round(dd / (dd * D).sum(), 2)[0][1:], np.round(dd / (dd * D).sum(), 2)[1][3:])
