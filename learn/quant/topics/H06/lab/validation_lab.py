"""H06 lab: purging, embargo, path counts, Sharpe tests and the precision a target needs.

Standard library only. Run from the Summit folder:
    python learn/quant/topics/H06/lab/validation_lab.py
"""

import itertools
import math
import random
from statistics import NormalDist

N01 = NormalDist()


def purge_and_embargo(intervals, test_rows, embargo):
    """Sort every row into test, purged, embargoed or train.

    intervals[i] = (first day, last day) of row i's outcome, both days included.
    A row is purged when it shares a day with any test outcome.
    The embargo starts after the last outcome day of each separate test block.
    """
    test = set(test_rows)
    spans = sorted(intervals[i] for i in test)
    blocks = []
    for a, b in spans:
        if blocks and a <= blocks[-1][1] + 1:
            blocks[-1][1] = max(blocks[-1][1], b)
        else:
            blocks.append([a, b])
    out = {"test": sorted(test), "purged": [], "embargoed": [], "train": []}
    for i, (a, b) in enumerate(intervals):
        if i in test:
            continue
        if any(a <= end and b >= start for start, end in spans):
            out["purged"].append(i)
        elif any(end < a <= end + embargo for _, end in blocks):
            out["embargoed"].append(i)
        else:
            out["train"].append(i)
    return out


def shared_days(intervals, rows_a, rows_b):
    """Slow, separate check: write out every day and compare the two lists."""
    days = lambda rows: {d for i in rows for d in range(intervals[i][0], intervals[i][1] + 1)}
    return days(rows_a) & days(rows_b)


def check_split(intervals, split):
    rows = [i for part in split.values() for i in part]
    assert sorted(rows) == list(range(len(intervals))), "every row must be used exactly once"
    assert not shared_days(intervals, split["train"], split["test"]), "training shares a day with the test"
    for i in split["purged"]:
        assert shared_days(intervals, [i], split["test"]), "purged a row that shares no day"


def cpcv_counts(blocks, tested):
    splits = list(itertools.combinations(range(blocks), tested))
    paths = {sum(b in s for s in splits) for b in range(blocks)}
    assert len(paths) == 1
    return len(splits), paths.pop()


def expected_best_noise(trials, sd):
    """Approximate average of the best of `trials` independent noise Sharpe ratios."""
    g = 0.5772156649
    return sd * ((1 - g) * N01.inv_cdf(1 - 1 / trials) + g * N01.inv_cdf(1 - 1 / (trials * math.e)))


def sharpe_test(sr, hurdle, days, skew=0.0, kurt=3.0):
    """PSR: how far sr sits above the hurdle, as a normal-curve area. All per day."""
    return N01.cdf((sr - hurdle) * math.sqrt(days - 1) / math.sqrt(1 - skew * sr + (kurt - 1) / 4 * sr**2))


def min_track_record(sr, hurdle, skew=0.0, kurt=3.0, confidence=0.95):
    """Days needed. No length is enough when the estimate does not beat the hurdle."""
    if sr <= hurdle:
        return math.inf
    z = N01.inv_cdf(confidence)
    return 1 + (1 - skew * sr + (kurt - 1) / 4 * sr**2) * (z / (sr - hurdle)) ** 2


def bet_sharpe(p, win, loss, bets):
    """Yearly Sharpe ratio of `bets` independent bets. `loss` is negative."""
    return ((win - loss) * p + loss) / ((win - loss) * math.sqrt(p * (1 - p))) * math.sqrt(bets)


def needed_hit_rate(target, win, loss, bets):
    lo, hi = -loss / (win - loss), 1 - 1e-12  # break-even up to certainty
    for _ in range(200):
        mid = (lo + hi) / 2
        lo, hi = (mid, hi) if bet_sharpe(mid, win, loss, bets) < target else (lo, mid)
    return hi


def show(name, split):
    print(f"{name}: " + ", ".join(f"{k} {len(v)}" for k, v in split.items()))


def main():
    # Part 1. 50 daily rows, outcome days t to t+4, test rows 20 to 29, embargo 2.
    fixed = [(t, t + 4) for t in range(50)]
    split = purge_and_embargo(fixed, range(20, 30), 2)
    check_split(fixed, split)
    show("fixed horizon", split)
    print("  purged", split["purged"], "embargoed", split["embargoed"])

    # Row 12 now holds for 10 days and reaches into the test.
    longer = [(t, t + (10 if t == 12 else 4)) for t in range(50)]
    split = purge_and_embargo(longer, range(20, 30), 2)
    check_split(longer, split)
    assert 12 in split["purged"]
    show("row 12 holds longer", split)

    # The mistake: ending the test at its last start day instead of its last outcome day.
    wrong = [i for i, (a, b) in enumerate(fixed) if b < 20 or a > 29 + 2]
    print("  leak if the test is cut at day 29: rows", [i for i in wrong if shared_days(fixed, [i], range(20, 30))])

    # Random horizons and two separate test blocks, checked day by day.
    rng = random.Random(6)
    for _ in range(300):
        spans = [(t, t + rng.randint(0, 9)) for t in range(60)]
        tested = list(range(10, 16)) + list(range(35, 42))
        check_split(spans, purge_and_embargo(spans, tested, rng.randint(0, 4)))
    # Outcomes [2,5] and [5,8] share day 5. Outcomes [2,4] and [5,8] share nothing.
    assert purge_and_embargo([(2, 5), (5, 8)], [1], 0)["purged"] == [0]
    assert purge_and_embargo([(2, 4), (5, 8)], [1], 0)["train"] == [0]

    # Live trading at day 20: only outcomes already finished are known.
    print("rows a live trader could train on before day 20:", sum(b < 20 for _, b in fixed))

    # Part 2. Paths.
    for blocks, tested in ((5, 2), (8, 2)):
        print(f"{blocks} blocks, {tested} tested: splits and paths", *cpcv_counts(blocks, tested))

    # Part 3. Hit rate and target.
    p, win, loss, bets, seen = 0.60, 1.0, -1.2, 200, 400
    needed = needed_hit_rate(1.0, win, loss, bets)
    se = math.sqrt(p * (1 - p) / seen)
    print(f"yearly Sharpe {bet_sharpe(p, win, loss, bets):.2f}, hit rate needed for 1.0: {needed:.4f}")
    print(f"standard error {se:.4f}, chance the true hit rate is too low: {N01.cdf((needed - p) / se):.2f}")
    print("H06 validation_lab.py PASS")


if __name__ == "__main__":
    main()
