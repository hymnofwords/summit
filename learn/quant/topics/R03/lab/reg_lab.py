"""R03 Lab: Ridge, Lasso, fold-local pipeline & after-cost model comparison.

All data are synthetic and offline (Python stdlib + NumPy).
Run: python learn/quant/topics/R03/lab/reg_lab.py
"""

from __future__ import annotations

import math
import numpy as np


def fit_standardizer(x_train: np.ndarray) -> tuple[np.ndarray, np.ndarray]:
    """Fit column mean and std strictly on training fold."""
    mu = x_train.mean(axis=0)
    sd = np.where(x_train.std(axis=0) == 0.0, 1.0, x_train.std(axis=0))
    return mu, sd


def fit_ridge(x: np.ndarray, y: np.ndarray, lam: float) -> np.ndarray:
    """Closed-form Ridge regression on centred/scaled features."""
    p = x.shape[1]
    return np.linalg.solve(x.T @ x + lam * np.eye(p), x.T @ y)


def soft_threshold(z: float, gamma: float) -> float:
    if z > gamma:
        return z - gamma
    if z < -gamma:
        return z + gamma
    return 0.0


def fit_lasso_cd(x: np.ndarray, y: np.ndarray, lam: float, n_iter: int = 80) -> np.ndarray:
    """Simple coordinate-descent Lasso minimising 0.5/n ||y - Xb||^2 + lam ||b||_1."""
    n, p = x.shape
    beta = np.zeros(p, dtype=float)
    col_norm_sq = np.sum(x * x, axis=0) / n
    for _ in range(n_iter):
        for j in range(p):
            resid_wo_j = y - (x @ beta - x[:, j] * beta[j])
            rho = float(np.dot(x[:, j], resid_wo_j)) / n
            beta[j] = soft_threshold(rho, lam) / max(float(col_norm_sq[j]), 1e-12)
    return beta


def fold_local_hinge_knots(x_train_1d: np.ndarray) -> np.ndarray:
    """Compute quantile knot positions strictly inside the training fold."""
    return np.quantile(x_train_1d, [0.25, 0.50, 0.75])


def net_sharpe_from_preds(preds: np.ndarray, realized: np.ndarray, cost_per_turn: float = 0.0020) -> tuple[float, float, float]:
    """Convert raw forecasts to unit positions (+1/-1), deduct turnover costs, return (rmse, turn, net_sr)."""
    rmse = float(np.sqrt(np.mean((preds - realized) ** 2)))
    pos = np.sign(preds)
    turnover = np.abs(np.diff(np.concatenate([[0.0], pos])))
    net_ret = pos * realized - cost_per_turn * turnover
    sd = float(np.std(net_ret, ddof=1))
    sr = 0.0 if sd == 0.0 else float(np.mean(net_ret) / sd * math.sqrt(252.0))
    return rmse, float(np.mean(turnover)), sr


def hand_design() -> None:
    """The four-row case from the lab sheet: orthogonal inputs, squared error plus lam * penalty."""
    x = np.array([[-1, -1], [-1, 1], [1, -1], [1, 1]], dtype=float)
    y = np.array([-4.0, -2.0, 1.0, 5.0])
    x_new = np.array([[1, 1], [1, -1], [-1, 1]], dtype=float)
    y_new = np.array([2.5, 1.0, -1.5])
    models = {
        "ols": fit_ridge(x, y, 0.0),
        "ridge4": fit_ridge(x, y, 4.0),
        # fit_lasso_cd minimises 0.5/n * SSE + lam * |b|, so the sheet's 12 becomes 12 / (2 * 4)
        "lasso12": fit_lasso_cd(x, y, 12.0 / (2 * len(y))),
    }
    for name, b in models.items():
        print(f"hand_{name}: beta={np.round(b, 3).tolist()} later_mse={np.mean((x_new @ b - y_new) ** 2):.3f}")
    # Ridge does give an exact zero when an orthogonal input has no link with y.
    assert fit_ridge(x, 3.0 * x[:, 0], 4.0)[1] == 0.0
    # Same ridge after recording x1 in a unit with ten times larger numbers
    scaled = fit_ridge(x * np.array([10.0, 1.0]), y, 4.0)
    print(f"hand_ridge4_x1_times_10: beta1_in_old_unit={scaled[0] * 10:.3f}")

    ret = np.array([40, -30, 20, -10, 50, -20], dtype=float)
    for name, fc in (("A", np.array([10, -10] * 3, dtype=float)), ("B", np.full(6, 8.0))):
        pos = np.sign(fc)
        units = np.abs(np.diff(np.concatenate([[0.0], pos]))).sum()
        gross = float((pos * ret).sum())
        print(f"hand_model_{name}: rmse={np.sqrt(np.mean((fc - ret) ** 2)):.1f}bp gross={gross:.0f}bp units={units:.0f} net={gross - 30 * units:.0f}bp")


def main() -> None:
    hand_design()
    rng = np.random.default_rng(2026)
    n_train, n_test, p = 100, 300, 20
    # Build strongly correlated predictor pairs + pure noise features
    z = rng.normal(0.0, 1.0, size=(n_train + n_test, p))
    x = z.copy()
    x[:, 1] = 0.96 * x[:, 0] + 0.28 * z[:, 1]
    x[:, 3] = 0.96 * x[:, 2] + 0.28 * z[:, 3]
    true_beta = np.zeros(p)
    true_beta[0] = 0.6
    true_beta[2] = -0.5
    # High noise realistic for daily financial prediction
    y = x @ true_beta + rng.normal(0.0, 1.5, size=n_train + n_test)

    x_tr, x_te = x[:n_train], x[n_train:]
    y_tr, y_te = y[:n_train], y[n_train:]

    # 1. Fit standardizer & knots inside training fold (no test peeking)
    mu, sd = fit_standardizer(x_tr)
    x_tr_s = (x_tr - mu) / sd
    x_te_s = (x_te - mu) / sd
    knots_tr = fold_local_hinge_knots(x_tr_s[:, 0])
    # Appending extreme future test values cannot shift training-fold knots
    x_tr_plus_future = np.concatenate([x_tr_s[:, 0], np.array([100.0, 200.0])])
    assert not np.allclose(knots_tr, fold_local_hinge_knots(x_tr_plus_future))

    # 2. Compare OLS (lam=0) vs Ridge (L2) vs Lasso (L1) on untouched test fold
    b_ols = fit_ridge(x_tr_s, y_tr, lam=1e-6)
    b_ridge = fit_ridge(x_tr_s, y_tr, lam=60.0)
    b_lasso = fit_lasso_cd(x_tr_s, y_tr, lam=0.22)

    mse_ols = float(np.mean((x_te_s @ b_ols - y_te) ** 2))
    mse_ridge = float(np.mean((x_te_s @ b_ridge - y_te) ** 2))
    mse_lasso = float(np.mean((x_te_s @ b_lasso - y_te) ** 2))
    lasso_zeros = int(np.sum(np.abs(b_lasso) < 1e-8))
    ridge_zeros = int(np.sum(np.abs(b_ridge) < 1e-8))

    assert mse_ridge < mse_ols
    assert mse_lasso < mse_ols
    assert lasso_zeros >= 10
    assert ridge_zeros == 0

    # 3. Lower-RMSE noisy model vs steadier economic-value winner AFTER transaction costs
    n_days = 400
    realized = 0.0008 + rng.normal(0.0, 0.01, size=n_days)
    # A made-up forecast that contains a quarter of the true return: smaller error, but it trades all the time
    noisy_pred = 0.25 * realized + rng.normal(0.0, 0.003, size=n_days)
    steady_pred = np.full(n_days, 0.0008)  # tiny constant long signal -> minimal turnover
    rmse_noisy, turn_noisy, sr_noisy = net_sharpe_from_preds(noisy_pred, realized, cost_per_turn=0.0045)
    rmse_steady, turn_steady, sr_steady = net_sharpe_from_preds(steady_pred, realized, cost_per_turn=0.0045)
    assert rmse_noisy < rmse_steady
    assert turn_noisy > turn_steady * 20
    assert sr_steady > sr_noisy

    print(f"test_mse: OLS={mse_ols:.3f} Ridge={mse_ridge:.3f} Lasso={mse_lasso:.3f}")
    print(f"zeros: Ridge={ridge_zeros}/{p} Lasso={lasso_zeros}/{p} knots_fold_local={np.round(knots_tr, 2).tolist()}")
    print(
        f"after_cost: noisy(rmse={rmse_noisy:.4f}, turn={turn_noisy:.2f}, netSR={sr_noisy:.2f}) "
        f"vs steady(rmse={rmse_steady:.4f}, turn={turn_steady:.3f}, netSR={sr_steady:.2f})"
    )
    print("R03 reg_lab.py PASS")


if __name__ == "__main__":
    main()
