"""R06 Lab: Kaplan-Meier, log-rank comparison & competing risks (fill vs cancel).

All data are synthetic and offline (Python stdlib only).
Run: python learn/quant/topics/R06/lab/survival_lab.py
"""

from __future__ import annotations

import math


def kaplan_meier(events: list[tuple[float, int]]) -> list[tuple[float, float, int]]:
    """Return [(t, S(t), n_at_risk)] where status 1 = event, 0 = right-censored."""
    times = sorted({t for t, _ in events})
    surv = 1.0
    out = []
    for t in times:
        n_risk = sum(1 for ti, _ in events if ti >= t)
        d_ev = sum(1 for ti, st in events if ti == t and st == 1)
        if d_ev > 0:
            surv *= 1.0 - d_ev / n_risk
        out.append((t, surv, n_risk))
    return out


def log_rank_z(group_a: list[tuple[float, int]], group_b: list[tuple[float, int]]) -> float:
    """Two-sample log-rank Z statistic comparing survival curves across all event times."""
    all_t = sorted({t for t, st in group_a + group_b if st == 1})
    o_minus_e = 0.0
    var_sum = 0.0
    for t in all_t:
        na = sum(1 for ti, _ in group_a if ti >= t)
        nb = sum(1 for ti, _ in group_b if ti >= t)
        n = na + nb
        da = sum(1 for ti, st in group_a if ti == t and st == 1)
        db = sum(1 for ti, st in group_b if ti == t and st == 1)
        d = da + db
        if n <= 1:
            continue
        ea = d * (na / n)
        o_minus_e += da - ea
        var_sum += (na * nb * d * (n - d)) / (n * n * (n - 1))
    return o_minus_e / math.sqrt(var_sum) if var_sum > 0 else 0.0


def competing_risks_cif(orders: list[tuple[float, int]]) -> dict:
    """Compute honest CIF_fill, CIF_cancel vs biased naive 1 - KM_fill / 1 - KM_cancel.

    status: 1 = FILLED, 2 = CANCELLED, 0 = right-censored (session end).
    """
    times = sorted({t for t, _ in orders})
    s_overall = 1.0
    s_km_fill = 1.0
    s_km_cancel = 1.0
    cif_fill = 0.0
    cif_cancel = 0.0

    for t in times:
        n_risk = sum(1 for ti, _ in orders if ti >= t)
        d_fill = sum(1 for ti, st in orders if ti == t and st == 1)
        d_cancel = sum(1 for ti, st in orders if ti == t and st == 2)
        d_any = d_fill + d_cancel
        if d_any > 0:
            # Honest Aalen-Johansen CIF uses s_overall right BEFORE time t
            cif_fill += s_overall * (d_fill / n_risk)
            cif_cancel += s_overall * (d_cancel / n_risk)
            s_overall *= 1.0 - d_any / n_risk
        if d_fill > 0:
            # Naive KM treats cancellations as harmless independent censoring
            s_km_fill *= 1.0 - d_fill / n_risk
        if d_cancel > 0:
            s_km_cancel *= 1.0 - d_cancel / n_risk

    return {
        "s_overall": s_overall,
        "cif_fill": cif_fill,
        "cif_cancel": cif_cancel,
        "naive_fill": 1.0 - s_km_fill,
        "naive_cancel": 1.0 - s_km_cancel,
    }


def mean_wait(rates: list[tuple[float, float]]) -> float:
    """Average wait for a stepwise constant hazard, given as (length, rate); the last length is ignored."""
    surv, total = 1.0, 0.0
    for i, (length, rate) in enumerate(rates):
        stay = 0.0 if i == len(rates) - 1 else math.exp(-rate * length)
        total += surv * (1.0 - stay) / rate
        surv *= stay
    return total


def main() -> None:
    # 1. Kaplan-Meier with censoring: S(t) stays flat on censor-only timestamps
    sample = [(2, 1), (3, 0), (5, 1), (7, 0), (9, 1), (12, 1)]
    km = kaplan_meier(sample)
    km_map = {t: round(s, 4) for t, s, _ in km}
    assert abs(km_map[2] - 5 / 6) < 1e-3
    assert km_map[3] == km_map[2]  # censored-only bar does not lower survival
    assert abs(km_map[5] - (5 / 6) * (3 / 4)) < 1e-3

    # 2. Log-rank comparison: fast fills (tight spread) vs slow fills (wide spread)
    fast_q = [(1, 1), (2, 1), (2, 1), (3, 1), (4, 1), (5, 0), (6, 1)]
    slow_q = [(4, 1), (6, 1), (8, 1), (9, 1), (10, 0), (11, 1), (12, 1)]
    z = log_rank_z(fast_q, slow_q)
    assert z > 1.8

    # 3. Competing risks on 10 limit orders: 4 fill, 5 cancel, 1 end-of-day censored
    orders = [
        (1, 2), (2, 1), (3, 2), (4, 1), (5, 2),
        (6, 2), (7, 1), (8, 2), (9, 1), (10, 0),
    ]
    cr = competing_risks_cif(orders)
    # Exact probability conservation
    assert abs((cr["cif_fill"] + cr["cif_cancel"]) - (1.0 - cr["s_overall"])) < 1e-12
    # Naive 1 - KM overstates both probabilities, and here the two add up to more than 100%
    assert cr["naive_fill"] > cr["cif_fill"] + 0.15
    assert (cr["naive_fill"] + cr["naive_cancel"]) > 1.05

    # 2b. The small two-group case from the lab sheet
    z_sheet = log_rank_z([(1, 1), (2, 1), (3, 0)], [(2, 1), (4, 1), (5, 1)])

    # 4. A hazard ratio of 0.5 doubles the average wait only if the rate is constant
    waits = {
        "constant": (mean_wait([(0, 0.3)]), mean_wait([(0, 0.15)])),
        "jump_after_2s": (mean_wait([(2, 0.3), (0, 3.0)]), mean_wait([(2, 0.15), (0, 1.5)])),
    }
    assert abs(waits["constant"][1] / waits["constant"][0] - 2.0) < 1e-12
    assert waits["jump_after_2s"][1] / waits["jump_after_2s"][0] < 1.8

    print(f"km_curve={km_map} log_rank_Z={z:.2f} log_rank_Z_sheet={z_sheet:.2f}")
    for name, (a, b) in waits.items():
        print(f"mean_wait_{name}: base={a:.2f}s ratio_0.5={b:.2f}s factor={b / a:.2f}")
    print(f"filled_share_with_cancel_rate_0.1: base={0.3 / 0.4:.2f} ratio_0.5={0.15 / 0.25:.2f}")
    print(
        f"competing_risks: cif_fill={cr['cif_fill']:.3f} cif_cancel={cr['cif_cancel']:.3f} "
        f"sum={cr['cif_fill'] + cr['cif_cancel']:.3f} (<=1.0)"
    )
    print(
        f"naive_biased_km: 1-KM_fill={cr['naive_fill']:.3f} 1-KM_cancel={cr['naive_cancel']:.3f} "
        f"sum={cr['naive_fill'] + cr['naive_cancel']:.3f} (>1.0)"
    )
    print("R06 survival_lab.py PASS")


if __name__ == "__main__":
    main()
