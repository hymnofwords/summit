"""B06 reference lab: safe NumPy array returns, views vs copies, and numerical stability.

Run:
    python learn/quant/topics/B06/lab/arrays_lab.py
"""

import numpy as np


def simple_returns_loop(prices):
    if len(prices) < 2:
        return []
    out = []
    for i in range(1, len(prices)):
        prev = prices[i - 1]
        if prev <= 0:
            raise ValueError(f"non-positive starting price at index {i - 1}: {prev}")
        out.append(prices[i] / prev - 1.0)
    return out


def simple_returns_array(prices):
    p = np.asarray(prices, dtype=np.float64)
    if p.ndim != 1:
        raise ValueError(f"expected 1D array, got shape {p.shape}")
    if p.size < 2:
        return np.empty(0, dtype=np.float64)
    if np.any(~np.isfinite(p)) or np.any(p[:-1] <= 0):
        raise ValueError("prices must be finite and previous prices strictly positive")
    return p[1:] / p[:-1] - 1.0


def elementwise_weighted_return(weights, returns):
    w = np.asarray(weights, dtype=np.float64)
    r = np.asarray(returns, dtype=np.float64)
    if w.shape != r.shape:
        raise ValueError(f"SHAPE_MISMATCH: weights {w.shape} != returns {r.shape} (blocking accidental broadcast)")
    return w * r


def run_self_tests():
    # 1. Parity with loop and exact n - 1 length (no wraparound / no extra first row)
    sample = [100.0, 102.0, 101.0, 105.0, 105.0]
    arr_r = simple_returns_array(sample)
    loop_r = simple_returns_loop(sample)
    assert arr_r.shape == (4,)
    assert np.allclose(arr_r, loop_r, atol=1e-15, rtol=0.0)

    # 2. Shape one and empty return empty (0,) cleanly
    assert simple_returns_array([100.0]).shape == (0,)
    assert simple_returns_array([]).shape == (0,)

    # 3. Zero starting price rejected loudly
    zero_caught = False
    try:
        simple_returns_array([0.0, 10.0])
    except ValueError:
        zero_caught = True
    assert zero_caught

    # 4. Accidental broadcasting ((3, 1) * (3,)) blocked loudly
    bcast_caught = False
    try:
        elementwise_weighted_return(np.array([[0.5], [0.3], [0.2]]), np.array([0.01, -0.02, 0.03]))
    except ValueError as err:
        bcast_caught = "SHAPE_MISMATCH" in str(err)
    assert bcast_caught

    # 5. View shares memory; copy isolates edits; setflags(write=False) blocks post-lock views
    #    (while a pre-existing view created before the lock still retains its own writeable flag).
    raw = np.array([100.0, 102.0, 101.0, 105.0], dtype=np.float64)
    early_view = raw[1:3]
    copy_arr = raw[1:3].copy()
    assert np.shares_memory(raw, early_view) is True
    assert np.shares_memory(raw, copy_arr) is False
    copy_arr[0] = 0.0
    assert raw[1] == 102.0

    raw.setflags(write=False)
    late_view = raw[1:3]
    assert raw.flags.writeable is False
    assert late_view.flags.writeable is False
    assert early_view.flags.writeable is True
    ro_caught = False
    try:
        late_view[0] = 0.0
    except ValueError:
        ro_caught = True
    assert ro_caught, "new view created after setflags(write=False) must be read-only"
    early_view[0] = 999.0
    assert raw[1] == 999.0, "pre-existing view created before lock still mutates raw buffer"

    # 6. Centred variance beats naive E[X^2] - E[X]^2 on large offset
    shifted = np.array([1e9 + 1.0, 1e9 + 2.0, 1e9 + 3.0], dtype=np.float64)
    exact_var = 2.0 / 3.0
    stable_var = float(np.var(shifted))
    naive_var = float(np.mean(shifted ** 2) - np.mean(shifted) ** 2)
    assert abs(stable_var - exact_var) < 1e-12
    assert abs(naive_var - exact_var) > 1e-1

    print("B06 arrays_lab.py PASS · loop parity, edge shapes, view/copy guard & stable variance verified")


def worksheet():
    """The small cases from the lab instructions."""
    p = np.array([80.0, 84.0, 84.0, 63.0, 70.0])
    right = simple_returns_array(p)
    rolled = p / np.roll(p, 1) - 1.0
    print("\nworksheet returns, percent")
    print("  slices :", (100 * right).round(3).tolist(), "mean", round(100 * right.mean(), 3))
    print("  np.roll:", (100 * rolled).round(3).tolist(), "mean", round(100 * rolled.mean(), 3))

    w = np.array([[0.6], [0.3], [0.1]])
    r = np.array([0.02, -0.04, 0.05])
    print("  portfolio return, matching shapes:", round(float(elementwise_weighted_return(w.ravel(), r).sum()), 6))
    print("  shapes (3, 1) and (3,):", (w * r).shape, "sum", round(float((w * r).sum()), 6))

    raw = p.copy()
    a = raw[1:4]
    b = raw[1:4].copy()
    a[2] = 0.0
    b[0] = 999.0
    print("  raw after both edits:", raw.tolist())
    print("  5000 x 400 float64:", 5000 * 400 * 8 / 1e6, "MB; 50000 x 50000:", 50000**2 * 8 / 1e9, "GB")


if __name__ == "__main__":
    run_self_tests()
    worksheet()
