"""R05 Lab: Substitution effect, grouped MDA, PCA sign & cluster alignment.

All data are synthetic and offline (Python stdlib + NumPy).
Run: python learn/quant/topics/R05/lab/explain_lab.py
"""

from __future__ import annotations

import numpy as np


def mse(y_true: np.ndarray, y_pred: np.ndarray) -> float:
    return float(np.mean((y_true - y_pred) ** 2))


def perm_importance(x: np.ndarray, y: np.ndarray, beta: np.ndarray, cols: list[int], rng: np.random.Generator) -> float:
    """Out-of-sample MSE increase after applying the SAME permutation to `cols`."""
    base = mse(y, x @ beta)
    xp = x.copy()
    perm = rng.permutation(len(y))
    xp[:, cols] = xp[perm][:, cols]
    return mse(y, xp @ beta) - base


def align_sign(v_new: np.ndarray, v_ref: np.ndarray) -> np.ndarray:
    """Align eigenvector sign deterministically against reference loading."""
    return -v_new if float(np.dot(v_new, v_ref)) < 0.0 else v_new


def align_cluster_labels(raw_labels: np.ndarray, raw_centroids: np.ndarray, ref_centroids: np.ndarray) -> np.ndarray:
    """Relabel 2-cluster IDs to match reference centroids by minimum total Euclidean distance."""
    d_keep = float(np.linalg.norm(raw_centroids[0] - ref_centroids[0]) + np.linalg.norm(raw_centroids[1] - ref_centroids[1]))
    d_swap = float(np.linalg.norm(raw_centroids[0] - ref_centroids[1]) + np.linalg.norm(raw_centroids[1] - ref_centroids[0]))
    if d_swap < d_keep:
        return 1 - raw_labels
    return raw_labels.copy()


def lab_sheet() -> None:
    """The four-row model, the sign cases and the six-day gap table from the lab sheet."""
    a = np.array([1.0, 2.0, 3.0, 4.0])
    y = 2 * a
    rev, other = [3, 2, 1, 0], [1, 0, 3, 2]
    for name, wa, wb in (("model_1", 1.0, 1.0), ("model_2", 2.0, 0.0)):
        print(
            f"sheet_{name}: A={mse(y, wa * a[rev] + wb * a):.0f} B={mse(y, wa * a + wb * a[rev]):.0f} "
            f"group={mse(y, wa * a[rev] + wb * a[rev]):.0f} group_two_orders={mse(y, wa * a[rev] + wb * a[other]):.0f}"
        )
    ref = np.array([0.8, 0.6])
    for v in ([-0.6, -0.8], [0.6, -0.8]):
        v = np.array(v)
        print(f"sheet_dot {v.tolist()}: {np.dot(v, ref):.2f} -> {align_sign(v, ref).tolist()}")
    x = np.array([2.0, -2.0, 1.0, -1.0, 4.0, -4.0])
    seen = np.array([True, False, True, True, True, False])
    print(f"sheet_gaps: corr_seen_days={np.corrcoef(x[seen], x[seen])[0, 1]:.3f} corr_zero_filled={np.corrcoef(x, np.where(seen, x, 0.0))[0, 1]:.3f}")


def main() -> None:
    lab_sheet()
    rng = np.random.default_rng(42)

    # 1. Correlated clone substitution effect: feat_0 and feat_1 are near-identical
    n = 400
    f0 = rng.normal(0.0, 1.0, size=n)
    f1 = 0.99 * f0 + 0.14 * rng.normal(0.0, 1.0, size=n)
    noise = rng.normal(0.0, 1.0, size=n)
    x = np.column_stack([f0, f1, noise])
    y = 1.5 * f0 + rng.normal(0.0, 0.5, size=n)

    # Ridge splits credit evenly across correlated clones [~0.75, ~0.75, ~0.0]
    x_tr, y_tr = x[:200], y[:200]
    x_te, y_te = x[200:], y[200:]
    beta = np.linalg.solve(x_tr.T @ x_tr + 5.0 * np.eye(3), x_tr.T @ y_tr)

    imp_0 = perm_importance(x_te, y_te, beta, [0], np.random.default_rng(1))
    imp_1 = perm_importance(x_te, y_te, beta, [1], np.random.default_rng(2))
    imp_noise = perm_importance(x_te, y_te, beta, [2], np.random.default_rng(3))
    imp_group = perm_importance(x_te, y_te, beta, [0, 1], np.random.default_rng(4))

    assert imp_group > (imp_0 + imp_1) * 1.4
    assert abs(imp_noise) < 0.08

    # 2. PCA eigenvector sign flip & deterministic alignment
    v_ref = np.array([0.71, 0.70]) / np.linalg.norm([0.71, 0.70])
    v_flipped = -np.array([0.70, 0.71]) / np.linalg.norm([0.70, 0.71])
    assert float(np.dot(v_flipped, v_ref)) < -0.99
    v_aligned = align_sign(v_flipped, v_ref)
    assert float(np.dot(v_aligned, v_ref)) > 0.99

    # 3. Cluster label swap & alignment (0 = low vol, 1 = high vol)
    ref_c = np.array([[0.5], [2.5]])
    new_c = np.array([[2.4], [0.6]])  # swapped IDs
    raw_lbl = np.array([0, 0, 1, 1])
    aligned_lbl = align_cluster_labels(raw_lbl, new_c, ref_c)
    assert aligned_lbl.tolist() == [1, 1, 0, 0]

    # 4. Zero-filling missing returns shrinks correlation vs pairwise-complete
    r1 = rng.normal(0.0, 0.01, size=300)
    r2 = 0.85 * r1 + 0.52 * rng.normal(0.0, 0.01, size=300)
    missing = rng.uniform(size=300) < 0.30
    corr_complete = float(np.corrcoef(r1[~missing], r2[~missing])[0, 1])
    r2_zero = np.where(missing, 0.0, r2)
    corr_zero_filled = float(np.corrcoef(r1, r2_zero)[0, 1])
    assert corr_zero_filled < corr_complete - 0.10

    print(f"perm_imp: single=({imp_0:.3f}, {imp_1:.3f}) noise={imp_noise:.3f} vs grouped_01={imp_group:.3f}")
    print(f"pca_dot: before={np.dot(v_flipped, v_ref):.3f} -> aligned={np.dot(v_aligned, v_ref):.3f}")
    print(f"cluster_align: {raw_lbl.tolist()} -> {aligned_lbl.tolist()}")
    print(f"missing_corr: pairwise={corr_complete:.3f} vs zero_filled={corr_zero_filled:.3f}")
    print("R05 explain_lab.py PASS")


if __name__ == "__main__":
    main()
