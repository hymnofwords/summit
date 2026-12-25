"""H02 lab: strategy return against investor return, path, ratios and when the square root fails.

Standard library only. Run from the Summit folder:
    python learn/quant/topics/H02/lab/performance_lab.py
"""

import math
import statistics as st


def strategy_return(periods):
    """periods: (wealth at the start, after any deposit or withdrawal; wealth at the end)."""
    out = 1.0
    for start, end in periods:
        if start <= 0:
            return None
        out *= end / start
    return out - 1


def investor_rate(flows):
    """flows: (time, amount the investor pays in (+) or takes out (-)). Rate per period, by bisection."""
    value = lambda r: sum(a * (1 + r) ** -t for t, a in flows)
    lo, hi = -0.99, 10.0
    for _ in range(200):
        mid = (lo + hi) / 2
        lo, hi = (mid, hi) if value(mid) < 0 else (lo, mid)
    return lo


def yearly_growth(start, end, years):
    if start <= 0 or end <= 0 or years <= 0:
        return None
    return (end / start) ** (1 / years) - 1


def sharpe(excess, per_year):
    if len(excess) < 2:
        return None
    s = st.stdev(excess)
    return None if s < 1e-12 else st.fmean(excess) / s * math.sqrt(per_year)


def sortino(excess, per_year):
    down = math.sqrt(sum(min(x, 0) ** 2 for x in excess) / len(excess))
    return None if down == 0 else st.fmean(excess) / down * math.sqrt(per_year)


def drawdowns(wealth):
    peak, depth, below, longest = wealth[0], 0.0, 0, 0
    for w in wealth:
        peak, below = (w, 0) if w >= peak else (peak, below + 1)
        depth, longest = min(depth, w / peak - 1), max(longest, below)
    return dict(depth=depth, longest=longest, now=wealth[-1] / peak - 1, recovered=wealth[-1] >= peak)


def deepest_slowly(wealth):
    """Separate check: every earlier point against every later one."""
    return min(b / a - 1 for i, a in enumerate(wealth) for b in wealth[i:])


def annual_factor(link, n):
    """How much n periods' variance really grows when each return is linked to the one before."""
    return n + 2 * sum((n - k) * link**k for k in range(1, n))


def main():
    # The account in the lab sheet.
    periods = [(2000, 2200), (4000, 3600), (3600, 3960), (3000, 3150)]
    flows = [(0, 2000), (1, 1800), (3, -960), (4, -3150)]
    twr, irr = strategy_return(periods), investor_rate(flows)
    gain = 3150 + 960 - 2000 - 1800
    balance = 0
    for t in range(5):
        balance = balance * (1 + irr) + dict(flows).get(t, 0)
    assert abs(balance) < 1e-6
    print(f"strategy {twr:.2%} over 4 periods, {(1 + twr) ** 0.25 - 1:.2%} per period; investor gained {gain}, {irr:.2%} per period")

    a, b, c = [100, 106, 112, 119, 126], [100, 130, 78, 104, 126], [100, 120, 84, 90, 96]
    for name, w in (("path A", a), ("path B", b), ("path C", c)):
        d = drawdowns(w)
        assert abs(d["depth"] - deepest_slowly(w)) < 1e-12
        r = [y / x - 1 for x, y in zip(w, w[1:])]
        print(f"{name}: yearly growth over 4 years {yearly_growth(w[0], w[-1], 4):.2%}, average return {st.fmean(r):.2%}, deepest fall {d['depth']:.1%}, longest below the peak {d['longest']}, now {d['now']:.1%}, recovered {d['recovered']}")
    assert drawdowns(c)["recovered"] is False and abs(drawdowns(c)["depth"] - (-0.30)) < 1e-12

    months = [0.02, -0.01, 0.03, 0.00, -0.02, 0.04]
    print(f"six months: mean {st.fmean(months):.2%}, deviation {st.stdev(months):.2%}, yearly Sharpe {sharpe(months, 12):.2f}, yearly Sortino {sortino(months, 12):.2f}")
    assert sharpe([0.0] * 6, 12) is None and sharpe([0.01] * 6, 12) is None and sharpe([0.01], 12) is None and sortino([0.01, 0.02], 12) is None
    for link in (-0.2, 0.0, 0.3, 0.5):
        print(f"link {link:+.1f}: the square-root rule shows {math.sqrt(annual_factor(link, 12) / 12):.2f} times the true yearly Sharpe")
    print("H02 performance_lab.py PASS")


if __name__ == "__main__":
    main()
