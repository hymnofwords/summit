"""R08 Lab: Bet sizing, portfolio caps, deterministic sharding & challenger gate.

All data are synthetic and offline (Python stdlib only).
Run: python learn/quant/topics/R08/lab/decision_lab.py
"""

from __future__ import annotations

import hashlib
import math
import random


def norm_cdf(x: float) -> float:
    return 0.5 * (1.0 + math.erf(x / math.sqrt(2.0)))


def prob_to_bet_size(p: float, side: int = 1, step_size: float | None = None) -> float:
    """Lopez de Prado Ch 10 bet size from calibrated binary probability."""
    if p <= 0.0:
        raw = -1.0
    elif p >= 1.0:
        raw = 1.0
    else:
        z = (p - 0.5) / math.sqrt(p * (1.0 - p))
        raw = 2.0 * norm_cdf(z) - 1.0
    sized = side * raw
    if step_size is not None:
        sized = round(sized / step_size) * step_size
    return max(-1.0, min(1.0, sized))


def enforce_constraints(raw_weights: dict[str, float], max_name: float = 0.25, max_gross: float = 1.0) -> dict[str, float]:
    """Clip single-name exposure, then scale down if gross leverage exceeds max_gross."""
    clipped = {k: max(-max_name, min(max_name, v)) for k, v in raw_weights.items()}
    gross = sum(abs(v) for v in clipped.values())
    if gross > max_gross and gross > 0.0:
        scale = max_gross / gross
        clipped = {k: v * scale for k, v in clipped.items()}
    return clipped


def task_seed(run_seed: int, fold_id: str) -> int:
    """Deterministic per-fold seed independent of worker scheduling order."""
    digest = hashlib.sha256(f"{run_seed}:{fold_id}".encode("utf-8")).digest()
    return int.from_bytes(digest[:8], "big")


def eval_fold(fold_id: str, values: list[float], run_seed: int) -> tuple[str, float]:
    rng = random.Random(task_seed(run_seed, fold_id))
    jitter = rng.uniform(-1e-3, 1e-3)
    return fold_id, math.fsum(v + jitter for v in values)


def sharded_reduce(folds: dict[str, list[float]], run_seed: int, reverse_finish: bool) -> tuple[float, set[str]]:
    """Run whole folds independently and reduce strictly in sorted fold_id order."""
    order = sorted(folds.keys(), reverse=reverse_finish)
    # Simulate workers finishing in arbitrary order
    results = {}
    for fid in order:
        k, val = eval_fold(fid, folds[fid], run_seed)
        results[k] = val
    # Canonical sorted reduction
    canonical_total = math.fsum(results[k] for k in sorted(results.keys()))
    return canonical_total, set(results.keys())


def release_gate(champ: dict, chall: dict, max_latency_ms: float) -> tuple[bool, str]:
    """Reject challengers that improve offline loss alone while failing SLA or net economics."""
    if chall["latency_ms"] > max_latency_ms:
        return False, "LATENCY_SLA_BREACH"
    if chall["net_sharpe"] <= champ["net_sharpe"]:
        return False, "NO_NET_SHARPE_LIFT"
    if chall["brier"] > champ["brier"] + 0.01:
        return False, "CALIBRATION_REGRESSION"
    return True, "PROMOTE_CHALLENGER"


def lab_sheet() -> None:
    """The hand cases from the lab sheet."""
    probs = [0.60, 0.62, 0.58, 0.61, 0.80, 0.60]
    exact = [prob_to_bet_size(p) for p in probs]
    steps = [prob_to_bet_size(p, step_size=0.25) for p in probs]
    turn = lambda s: sum(abs(b - a) for a, b in zip(s, s[1:]))
    print(f"sheet_sizes: exact={[round(m, 3) for m in exact]} steps={steps}")
    print(f"sheet_turnover: exact={turn(exact):.3f} steps={turn(steps):.2f}")

    wish = {"A": 0.60, "B": 0.50, "C": -0.40, "D": 0.30}
    cap_first = enforce_constraints(wish, max_name=0.25, max_gross=0.90)
    gross = sum(abs(v) for v in wish.values())
    scale_first = {k: max(-0.25, min(0.25, v * 0.90 / gross)) for k, v in wish.items()}
    for name, w in (("cap_then_scale", cap_first), ("scale_then_cap", scale_first)):
        print(f"sheet_{name}: {({k: round(v, 3) for k, v in w.items()})} gross={sum(map(abs, w.values())):.2f} net={sum(w.values()):.2f}")

    base = {"F0": 10, "F1": 20, "F2": 30, "F3": 40}
    draws = [0.1, 0.2, 0.3, 0.4]
    for name, order in (("F0_first", sorted(base)), ("F3_first", sorted(base, reverse=True))):
        print(f"sheet_shared_stream_{name}: {sum(base[f] * (1 + d) for f, d in zip(order, draws)):.0f}")


def main() -> None:
    lab_sheet()
    # 1. Calibrated probability -> bet size + discretisation reduces turnover & trade count
    assert abs(prob_to_bet_size(0.50, side=1)) < 1e-12
    probs = [0.50, 0.51, 0.49, 0.52, 0.50, 0.53, 0.51, 0.65, 0.66, 0.64, 0.65, 0.50]
    smooth = [prob_to_bet_size(p, side=1, step_size=None) for p in probs]
    disc = [prob_to_bet_size(p, side=1, step_size=0.25) for p in probs]
    turn_smooth = sum(abs(smooth[i] - smooth[i - 1]) for i in range(1, len(smooth)))
    turn_disc = sum(abs(disc[i] - disc[i - 1]) for i in range(1, len(disc)))
    trades_smooth = sum(1 for i in range(1, len(smooth)) if abs(smooth[i] - smooth[i - 1]) > 1e-9)
    trades_disc = sum(1 for i in range(1, len(disc)) if abs(disc[i] - disc[i - 1]) > 1e-9)
    assert turn_disc < turn_smooth and trades_disc < trades_smooth

    # 2. Portfolio constraint enforcement
    constrained = enforce_constraints({"A": 0.60, "B": 0.50, "C": -0.40, "D": 0.30}, max_name=0.25, max_gross=0.90)
    assert all(abs(w) <= 0.25 + 1e-12 for w in constrained.values())
    assert sum(abs(w) for w in constrained.values()) <= 0.90 + 1e-12

    # 3. Deterministic parallel sharding preserves fold membership & exact serial parity
    folds = {
        "F0": [0.01, -0.005, 0.007],
        "F1": [0.002, 0.008, -0.003],
        "F2": [-0.004, 0.006, 0.009],
        "F3": [0.003, -0.002, 0.005],
    }
    serial_tot, serial_keys = sharded_reduce(folds, run_seed=2026, reverse_finish=False)
    rev_tot, rev_keys = sharded_reduce(folds, run_seed=2026, reverse_finish=True)
    assert serial_keys == rev_keys == set(folds.keys())
    assert abs(serial_tot - rev_tot) <= 1e-12

    # 4. Release gate blocks offline-only winner
    champ = {"brier": 0.242, "net_sharpe": 0.95, "latency_ms": 2.0}
    bad_chall = {"brier": 0.236, "net_sharpe": 0.80, "latency_ms": 1.8}  # better Brier, worse net Sharpe
    slow_chall = {"brier": 0.235, "net_sharpe": 1.15, "latency_ms": 40.0}
    good_chall = {"brier": 0.237, "net_sharpe": 1.12, "latency_ms": 3.5}
    assert release_gate(champ, bad_chall, max_latency_ms=10.0) == (False, "NO_NET_SHARPE_LIFT")
    assert release_gate(champ, slow_chall, max_latency_ms=10.0) == (False, "LATENCY_SLA_BREACH")
    assert release_gate(champ, good_chall, max_latency_ms=10.0) == (True, "PROMOTE_CHALLENGER")

    print(f"turnover: smooth={turn_smooth:.3f} vs discretised={turn_disc:.3f}")
    print(f"sharding_diff={abs(serial_tot - rev_tot):.2e} folds={sorted(rev_keys)}")
    print("release_gate: offline_only=REJECTED latency_breach=REJECTED good_chall=PROMOTED")
    print("R08 decision_lab.py PASS")


if __name__ == "__main__":
    main()
