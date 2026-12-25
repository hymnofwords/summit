"""H03 lab: walk-forward folds with two different rules for the last training rows.

Row t is decided after close t. Its outcome runs from close t to close t + horizon.

Standard library only. Run from the Summit folder:
    python learn/quant/topics/H03/lab/walkforward_lab.py
"""

import random
import statistics


def make_folds(rows, horizon, fit_days, test_len, rule="known", window=None, fit_after_close=True):
    """rule "known":    the outcome was published before the fit.
    rule "disjoint": the outcome also shares no closing price with any test outcome.
    window: keep only the latest `window` usable rows (rolling). None keeps all (expanding).
    """
    folds = []
    for day in fit_days:
        last_close = day if fit_after_close else day - 1
        latest_end = last_close if rule == "known" else min(last_close, day - 1)
        past = [t for t in range(rows) if t < day]
        train = [t for t in past if t + horizon <= latest_end]
        dropped = [t for t in past if t + horizon > latest_end]
        if window is not None:
            train = train[-window:]
        folds.append({"day": day, "train": train, "dropped": dropped,
                      "test": [t for t in range(day, day + test_len) if t < rows]})
    return folds


def scale(train_values, values):
    """Mean and spread come from the training rows only."""
    m, s = statistics.fmean(train_values), statistics.stdev(train_values)
    return [(v - m) / s for v in values]


def correlation(a, b):
    return statistics.correlation(a, b)


def shuffled_versus_forward(seed, n=400, horizon=5):
    """Pure noise. The 'model' copies the outcome of the training row with the nearest date."""
    rng = random.Random(seed)
    moves = [rng.gauss(0, 1) for _ in range(n + horizon)]
    outcome = [sum(moves[t + 1:t + 1 + horizon]) for t in range(n)]
    nearest = lambda t, train: outcome[min(train, key=lambda s: abs(s - t))]

    order = list(range(n))
    rng.shuffle(order)
    guess, truth = [], []
    for k in range(5):
        test = order[k::5]
        train = sorted(set(order) - set(test))
        guess += [nearest(t, train) for t in test]
        truth += [outcome[t] for t in test]
    shuffled = correlation(guess, truth)

    guess, truth = [], []
    for fold in make_folds(n, horizon, range(100, n), 1):
        t = fold["test"][0]
        guess.append(nearest(t, fold["train"]))
        truth.append(outcome[t])
    return shuffled, correlation(guess, truth)


def span(ids):
    return f"{ids[0]}-{ids[-1]} ({len(ids)})" if ids else "none"


def main():
    rows, horizon, fit_days, test_len = 36, 3, [18, 24, 30], 6
    for rule in ("known", "disjoint"):
        for window in (None, 8):
            print(f"rule {rule}, {'expanding' if window is None else 'rolling 8'}")
            for f in make_folds(rows, horizon, fit_days, test_len, rule, window):
                assert all(t + horizon <= f["day"] for t in f["train"])
                if rule == "disjoint":
                    test_closes = {c for t in f["test"] for c in range(t, t + horizon + 1)}
                    train_closes = {c for t in f["train"] for c in range(t, t + horizon + 1)}
                    assert not test_closes & train_closes
                print(f"  fit after close {f['day']}: train {span(f['train'])}, dropped {span(f['dropped'])}, test {span(f['test'])}")

    # Same day, but the fit runs before the close is published.
    early = make_folds(rows, horizon, [18], test_len, fit_after_close=False)[0]
    print("fit before close 18: last training row", early["train"][-1])

    # Scaling. A jump in the later rows must not reach the first fold.
    x = [10.0 + t % 4 for t in range(rows)]
    jumped = x[:20] + [v + 500 for v in x[20:]]
    train = make_folds(rows, horizon, [18], test_len)[0]["train"]
    a = scale([x[t] for t in train], [x[t] for t in train])
    b = scale([jumped[t] for t in train], [jumped[t] for t in train])
    assert a == b
    whole = scale(jumped, [jumped[t] for t in train])
    print(f"row 0 scaled on its fold {b[0]:.2f}, scaled on everything {whole[0]:.2f}")

    runs = [shuffled_versus_forward(seed) for seed in range(40)]
    print(f"pure noise, average correlation: shuffled {statistics.fmean(r[0] for r in runs):.2f}, forward {statistics.fmean(r[1] for r in runs):.2f}")
    print("H03 walkforward_lab.py PASS")


if __name__ == "__main__":
    main()
