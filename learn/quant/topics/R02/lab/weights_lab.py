"""R02 Lab: Concurrency, uniqueness, time decay, FFD vs d=1, entropy & causality.

All data are synthetic and offline (Python stdlib + NumPy).
Run: python learn/quant/topics/R02/lab/weights_lab.py
"""

from __future__ import annotations

import math
import numpy as np


def compute_concurrency_and_uniqueness(spans: list[tuple[int, int]], n_bars: int) -> tuple[list[int], list[float]]:
    """Compute bar concurrency c_t and average uniqueness u_bar_i for each [t0, t1] label."""
    conc = [0] * n_bars
    for t0, t1 in spans:
        for t in range(t0, t1 + 1):
            conc[t] += 1
    avg_u = []
    for t0, t1 in spans:
        vals = [1.0 / conc[t] for t in range(t0, t1 + 1)]
        avg_u.append(sum(vals) / len(vals))
    return conc, avg_u


def next_draw_probabilities(spans: list[tuple[int, int]], drawn: list[int]) -> list[float]:
    """Sequential bootstrap with replacement: chance of each label after some rows were drawn."""
    scores = []
    for t0, t1 in spans:
        shares = [1.0 / (1 + sum(spans[j][0] <= t <= spans[j][1] for j in drawn)) for t in range(t0, t1 + 1)]
        scores.append(sum(shares) / len(shares))
    return [s / sum(scores) for s in scores]


def next_step_entropy(bits: list[int]) -> float:
    """Entropy (bits) of the next value once the current value is known."""
    total = 0.0
    for state in (0, 1):
        followers = [b for a, b in zip(bits, bits[1:]) if a == state]
        total += len(followers) / (len(bits) - 1) * shannon_entropy_binary(followers)
    return total


def apply_time_decay(uniqueness: list[float], clf_last_w: float = 0.5) -> list[float]:
    """Linear time decay along cumulative uniqueness (Lopez de Prado Ch 4)."""
    cum_u = np.cumsum(uniqueness)
    total = float(cum_u[-1])
    if clf_last_w >= 0.0:
        slope = (1.0 - clf_last_w) / total
    else:
        slope = 1.0 / ((clf_last_w + 1.0) * total)
    const = 1.0 - slope * total
    decayed = np.maximum(0.0, const + slope * cum_u)
    # Normalize so sum(weights) == N_rows (preserves regularization scale).
    normed = decayed * (len(uniqueness) / float(np.sum(decayed)))
    return [float(w) for w in normed]


def ffd_weights(d: float, tol: float = 1e-2) -> np.ndarray:
    """Fixed-width window fractional differencing weights until |w_k| < tol."""
    weights = [1.0]
    k = 1
    while True:
        w_k = -weights[-1] * ((d - k + 1.0) / k)
        if abs(w_k) < tol or k >= 500:
            break
        weights.append(w_k)
        k += 1
    return np.array(weights, dtype=float)


def apply_ffd(series: np.ndarray, d: float, tol: float = 1e-2) -> np.ndarray:
    """Causal fixed-width fractional differentiation (NaN for warmup < W-1)."""
    w = ffd_weights(d, tol=tol)
    width = len(w)
    out = np.full(len(series), np.nan, dtype=float)
    w_rev = w[::-1]
    for t in range(width - 1, len(series)):
        out[t] = float(np.dot(w_rev, series[t - width + 1 : t + 1]))
    return out


def shannon_entropy_binary(bits: list[int]) -> float:
    """Shannon entropy (in bits) of a binary sequence."""
    if not bits:
        return 0.0
    p1 = sum(bits) / len(bits)
    p0 = 1.0 - p1
    h = 0.0
    if p0 > 0:
        h -= p0 * math.log2(p0)
    if p1 > 0:
        h -= p1 * math.log2(p1)
    return h


def main() -> None:
    # 1. Concurrency and uniqueness of P=[0,3], Q=[1,4], R=[3,7], S=[9,10] (bar 8 is not covered)
    spans = [(0, 3), (1, 4), (3, 7), (9, 10)]
    conc, avg_u = compute_concurrency_and_uniqueness(spans, n_bars=11)
    assert conc == [1, 2, 2, 3, 2, 1, 1, 1, 0, 1, 1]
    assert abs(avg_u[0] - (1 + 1 / 2 + 1 / 2 + 1 / 3) / 4) < 1e-9
    assert abs(avg_u[1] - (1 / 2 + 1 / 2 + 1 / 3 + 1 / 2) / 4) < 1e-9
    assert abs(avg_u[2] - (1 / 3 + 1 / 2 + 1 + 1 + 1) / 5) < 1e-9
    # Conservation check: sum(u_bar_i * len_i) == total covered bars (10)
    total_bar_credit = sum(u * (t1 - t0 + 1) for u, (t0, t1) in zip(avg_u, spans))
    assert abs(total_bar_credit - 10.0) < 1e-9

    # 1b. Sequential bootstrap: Q was drawn first, rows are replaced
    first = next_draw_probabilities(spans, drawn=[])
    after_q = next_draw_probabilities(spans, drawn=[1])
    assert all(abs(p - 0.25) < 1e-9 for p in first)
    assert abs(after_q[3] - 1 / 2.925) < 1e-9 and min(after_q) == after_q[1]

    # 2. Time decay preserves sum(weights) == N_rows and increases toward newer rows
    decayed = apply_time_decay(avg_u, clf_last_w=0.5)
    assert abs(sum(decayed) - len(avg_u)) < 1e-9
    assert decayed == sorted(decayed)

    # 3. FFD(d=1.0) equals plain first differences [1, -1]
    w_one = ffd_weights(1.0, tol=1e-4)
    assert len(w_one) == 2 and w_one[0] == 1.0 and w_one[1] == -1.0

    # 4. FFD(d=0.4) stays closer to the price level than plain d=1 differences
    rng = np.random.default_rng(123)
    log_price = np.cumsum(rng.normal(0.0, 0.01, size=400)) + 4.6
    ffd_04 = apply_ffd(log_price, d=0.4, tol=1e-2)
    diff_1 = apply_ffd(log_price, d=1.0, tol=1e-2)
    valid_mask = ~np.isnan(ffd_04)
    corr_04 = float(np.corrcoef(log_price[valid_mask], ffd_04[valid_mask])[0, 1])
    corr_10 = float(np.corrcoef(log_price[valid_mask], diff_1[valid_mask])[0, 1])
    assert corr_04 > 0.70
    assert abs(corr_10) < 0.25
    assert corr_04 > abs(corr_10) + 0.5

    # 5. Append-future invariance: adding 50 held-out bars cannot change past FFD values
    extended = np.concatenate([log_price, np.cumsum(rng.normal(0.0, 0.02, size=50)) + log_price[-1]])
    ffd_ext = apply_ffd(extended, d=0.4, tol=1e-2)
    assert np.allclose(ffd_04[valid_mask], ffd_ext[: len(log_price)][valid_mask], atol=1e-12)

    # 6. Binary Shannon entropy extremes
    h_fair = shannon_entropy_binary([0, 1] * 50)
    h_const = shannon_entropy_binary([1] * 100)
    assert abs(h_fair - 1.0) < 1e-9
    assert h_const == 0.0
    # The alternating series has an even mix and is still perfectly predictable from the last value.
    h_next = next_step_entropy([0, 1] * 50)
    assert h_next == 0.0

    print(f"conc={conc} avg_u={[round(x, 3) for x in avg_u]} decayed={[round(x, 3) for x in decayed]}")
    print(f"next_draw_after_Q={[round(p, 3) for p in after_q]}")
    print(f"ffd_weights_d0.4={[round(float(x), 4) for x in ffd_weights(0.4, 1e-2)[:5]]}")
    print(f"ffd_04: width={len(ffd_weights(0.4, 1e-2))} corr_with_level={corr_04:.3f} vs d=1 corr={corr_10:.3f}")
    print(f"append_future_invariant=True entropy_alternating={h_fair:.1f}b entropy_next_step={h_next:.1f}b entropy_const={h_const:.1f}b")
    print("R02 weights_lab.py PASS")


if __name__ == "__main__":
    main()
