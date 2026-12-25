"""R04 Lab: Bagging variance cut, random OOB overlap leak & calibration metrics.

All data are synthetic and offline (Python stdlib + NumPy).
Run: python learn/quant/topics/R04/lab/ensembles_lab.py
"""

from __future__ import annotations

import math
import numpy as np


def fit_best_stump(x: np.ndarray, y: np.ndarray) -> tuple[float, int]:
    """Fit a 1D decision stump predicting +1/-1 on either side of threshold t."""
    best_err = len(y) + 1
    best_t, best_dir = 0.0, 1
    for t in np.quantile(x, np.linspace(0.1, 0.9, 17)):
        for d in (1, -1):
            pred = np.where(x <= t, d, -d)
            err = int(np.sum(pred != y))
            if err < best_err:
                best_err = err
                best_t, best_dir = float(t), d
    return best_t, best_dir


def predict_stump(x: np.ndarray, stump: tuple[float, int]) -> np.ndarray:
    t, d = stump
    return np.where(x <= t, d, -d)


def brier_score(probs: np.ndarray, y01: np.ndarray) -> float:
    return float(np.mean((probs - y01) ** 2))


def log_loss(probs: np.ndarray, y01: np.ndarray) -> float:
    p = np.clip(probs, 1e-6, 1.0 - 1e-6)
    return float(-np.mean(y01 * np.log(p) + (1.0 - y01) * np.log(1.0 - p)))


def lab_sheet() -> None:
    """The small cases from the lab sheet."""
    y = np.array([4.0, 2.0, 3.0, -5.0, -3.0, -7.0])
    later = np.array([2.0, 5.0, 1.0, -4.0, -8.0, -3.0])
    split = [(y[:k], y[k:]) for k in range(1, 6)]
    sums = [float(((a - a.mean()) ** 2).sum() + ((b - b.mean()) ** 2).sum()) for a, b in split]
    k = int(np.argmin(sums)) + 1
    trees = {
        "no_split": np.full(6, y.mean()),
        "one_split": np.r_[np.full(k, y[:k].mean()), np.full(6 - k, y[k:].mean())],
        "six_leaves": y,
    }
    print(f"sheet_split: best_after_row={k} sums={[round(s, 2) for s in sums]}")
    for name, f in trees.items():
        print(f"sheet_{name}: train_sse={((y - f) ** 2).sum():.0f} later_sse={((later - f) ** 2).sum():.0f}")
    model = np.full(6, y.mean())
    for r in (1, 2):
        resid = y - model
        model = model + 0.5 * np.r_[np.full(3, resid[:3].mean()), np.full(3, resid[3:].mean())]
        print(f"sheet_boost_round{r}: model={model[[0, 3]].tolist()} train_sse={((y - model) ** 2).sum():.0f}")
    won = np.array([1] * 6 + [0] * 4 + [1] * 4 + [0] * 6, dtype=float)
    for name, p in (("model", np.r_[np.full(10, 0.8), np.full(10, 0.4)]), ("base_rate", np.full(20, 0.5)), ("repaired", np.r_[np.full(10, 0.6), np.full(10, 0.4)])):
        print(f"sheet_probs_{name}: brier={brier_score(p, won):.3f} logloss={log_loss(p, won):.3f}")


def main() -> None:
    lab_sheet()
    rng = np.random.default_rng(77)

    # 1. Bagging variance reduction on noisy 1D threshold problem
    n = 160
    x_data = rng.normal(0.0, 1.0, size=n)
    true_prob = 1.0 / (1.0 + np.exp(-2.0 * x_data))
    y_data = np.where(rng.uniform(size=n) < true_prob, 1, -1)

    single_preds = []
    bag_preds = []
    x_grid = np.linspace(-1.5, 1.5, 61)
    for _ in range(30):
        idx = rng.integers(0, n, size=n)
        stump = fit_best_stump(x_data[idx], y_data[idx])
        single_preds.append(predict_stump(x_grid, stump))

        bag_sum = np.zeros_like(x_grid)
        for _b in range(25):
            bidx = rng.integers(0, n, size=n)
            bag_sum += predict_stump(x_grid, fit_best_stump(x_data[bidx], y_data[bidx]))
        bag_preds.append(bag_sum / 25.0)

    var_single = float(np.mean(np.var(np.array(single_preds), axis=0)))
    var_bag = float(np.mean(np.var(np.array(bag_preds), axis=0)))
    assert var_bag < var_single * 0.25

    # 2. Random OOB leak vs honest chronological holdout on overlapping 10-day return labels
    # Pure random walk: true future predictability is exactly zero
    prices = np.cumsum(rng.normal(0.0, 1.0, size=320)) + 100.0
    horizon = 10
    # Feature = price index (or smooth regime proxy) -> neighbouring days share 9/10 of the same return
    t_idx = np.arange(300, dtype=float)
    fwd_ret = prices[horizon : 300 + horizon] - prices[:300]
    y_ov = (fwd_ret > 0).astype(int)

    # Nearest-neighbour lookup (mimicking a deep tree leaf memorizing nearby time regimes)
    oob_hits = []
    rng_oob = np.random.default_rng(9)
    for _ in range(5):
        bag = rng_oob.choice(300, size=200, replace=True)
        in_bag = set(bag.tolist())
        bag_arr = np.array(sorted(in_bag))
        for i in range(300):
            if i not in in_bag:
                nearest = bag_arr[int(np.argmin(np.abs(bag_arr - i)))]
                oob_hits.append(int(y_ov[nearest] == y_ov[i]))
    oob_acc = float(np.mean(oob_hits))

    # Chronological holdout (last 100 bars trained strictly on <= 189 so labels don't overlap)
    chrono_pred = int(np.mean(y_ov[:190]) >= 0.5)
    chrono_acc = float(np.mean(y_ov[200:] == chrono_pred))
    assert oob_acc > 0.72
    assert oob_acc > chrono_acc + 0.15

    # 3. Calibration check: overconfident 0.85 forecast on a 50/50 outcome vs honest 0.50
    y_coin = np.array([0, 1] * 100, dtype=float)
    p_honest = np.full(200, 0.50)
    p_overconf = np.full(200, 0.85)
    brier_honest, brier_over = brier_score(p_honest, y_coin), brier_score(p_overconf, y_coin)
    ll_honest, ll_over = log_loss(p_honest, y_coin), log_loss(p_overconf, y_coin)
    assert abs(brier_honest - 0.25) < 1e-9
    assert brier_over > brier_honest
    assert ll_over > ll_honest

    # 4. Soft-margin intuition: 1 outlier costs less in bounded hinge than huge hard-margin flip
    margin_good, margin_noise = 1.2, -0.5
    hinge_good = max(0.0, 1.0 - margin_good)
    hinge_noise = max(0.0, 1.0 - margin_noise)
    assert hinge_good == 0.0 and hinge_noise == 1.5

    print(f"bagging_variance: single={var_single:.4f} -> bagged={var_bag:.4f}")
    print(f"oob_leak_demo: random_oob_acc={oob_acc:.3f} vs chrono_holdout_acc={chrono_acc:.3f}")
    print(
        f"calibration: honest(brier={brier_honest:.3f}, ll={ll_honest:.3f}) "
        f"vs overconf_0.85(brier={brier_over:.3f}, ll={ll_over:.3f})"
    )
    print("R04 ensembles_lab.py PASS")


if __name__ == "__main__":
    main()
