"""H04 lab: what a search finds when there is nothing to find.

Needs numpy. Everything is seeded. Run from the Summit folder:
    python learn/quant/topics/H04/lab/overfit_lab.py
"""

import math

import numpy as np

YEAR = 252


def sharpe(x):
    return x.mean(axis=-1) / x.std(axis=-1, ddof=1) * math.sqrt(YEAR)


def noise_search(rng, rules, days=YEAR):
    """Rules that guess at random. Score them on one year, then look at the next."""
    first, second = rng.normal(size=(rules, days)), rng.normal(size=(rules, days))
    a, b = sharpe(first), sharpe(second)
    best = int(a.argmax())
    return a, b, best


def evolve(points, score, target, a, b, c, weight, take):
    """One step of differential evolution, written out."""
    mixed = [points[a][k] + weight * (points[b][k] - points[c][k]) for k in range(2)]
    trial = [mixed[k] if k in take else points[target][k] for k in range(2)]
    return mixed, trial, score(trial) < score(points[target])


def lookback_scores(moves, lookbacks):
    """Follow the sign of the last k moves. Decide first, earn the next move."""
    total = np.concatenate(([0.0], np.cumsum(moves)))
    out = []
    for k in lookbacks:
        t = np.arange(max(lookbacks), len(moves))
        out.append(float(sharpe(np.sign(total[t] - total[t - k]) * moves[t])))
    return out


def yes_no_entropy(p):
    return -(p * math.log2(p) + (1 - p) * math.log2(1 - p))


def main():
    # Small table for the lab sheet: 12 rules, two years.
    a, b, best = noise_search(np.random.default_rng(21), 12)
    print("rule:   " + " ".join(f"{i:>5}" for i in range(1, 13)))
    print("year 1: " + " ".join(f"{x:5.2f}" for x in a))
    print("year 2: " + " ".join(f"{x:5.2f}" for x in b))
    print(f"best in year 1: rule {best + 1}, {a[best]:.2f}, then {b[best]:.2f}")

    # Repeat the whole search on fresh noise.
    rng = np.random.default_rng(5)
    for rules in (12, 200, 500):
        runs = [noise_search(rng, rules) for _ in range(400)]
        top = np.array([x[0][x[2]] for x in runs])
        later = np.array([x[1][x[2]] for x in runs])
        print(f"{rules} noise rules: winner averages {top.mean():.2f}, one winner in ten beats {np.quantile(top, 0.9):.2f}, next year {later.mean():.2f}")
        if rules == 200:
            print(f"   share of noise winners at 2.40 or more: {(top >= 2.4).mean():.0%}")
    same = np.array([sharpe(rng.normal(size=YEAR)) for _ in range(2000)])
    print(f"500 copies of one noise rule: the best is that rule, average {same.mean():.2f}")

    # Neighbouring settings in noise.
    ks, near, far, bumps = list(range(10, 31)), [], [], []
    for _ in range(300):
        s = lookback_scores(rng.normal(size=2 * YEAR), ks)
        near.append((s[10], s[11])); far.append((s[0], s[20]))
        i = int(np.argmax(s)); around = s[max(0, i - 2): i + 3]
        bumps.append((s[i], min(around)))
    near, far, bumps = map(np.array, (near, far, bumps))
    print(f"noise, link between scores at 20 and 21 days {np.corrcoef(near.T)[0, 1]:.2f}, at 10 and 30 days {np.corrcoef(far.T)[0, 1]:.2f}")
    high = bumps[bumps[:, 0] > 1]
    print(f"noise, best score above 1 in {len(high)} of 300; all neighbours still above 0.5 in {(high[:, 1] > 0.5).mean():.0%} of those")

    # One step of differential evolution.
    pts = dict(A=(1, 4), B=(5, 2), C=(4, 0), D=(2, 1))
    score = lambda p: (p[0] - 3) ** 2 + (p[1] - 1) ** 2
    print("evolution step:", evolve(pts, score, "A", "B", "C", "D", 0.5, {1}), score(pts["A"]), score((1, 1.5)))

    # A rare flag.
    moves = [0.1] * 95 + [-3.0] * 5
    print(f"rare flag: total {sum(moves):.1f}, skipping the five losses {sum(moves[:95]):.1f}, skipping five random days {sum(moves) * 0.95:.1f} on average, entropy {yes_no_entropy(0.05):.2f} bits")
    print("H04 overfit_lab.py PASS")


if __name__ == "__main__":
    main()
