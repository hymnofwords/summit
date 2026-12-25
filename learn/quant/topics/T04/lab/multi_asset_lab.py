"""T04 Lab: Multi-asset breadth, executable lots, collateral haircuts, FX & attribution.

All data are synthetic and offline (Python stdlib only).
Run: python learn/quant/topics/T04/lab/multi_asset_lab.py
"""

from __future__ import annotations

import math


def effective_bets(n_sleeves: int, avg_corr: float) -> float:
    """Equal-weight effective independent bets N_eff = N / (1 + (N - 1) * rho)."""
    return n_sleeves / (1.0 + (n_sleeves - 1.0) * avg_corr)


def lots_nearest(target: float, contract: float) -> int:
    """Closest whole number of contracts, with ties away from zero."""
    return int(math.copysign(math.floor(abs(target) / contract + 0.5), target))


def lots_capped(target: float, contract: float) -> int:
    """Largest position that does not exceed the size of the target (toward zero)."""
    return math.trunc(target / contract)


def main() -> None:
    # 1. Effective bets, ordinary weeks and bad weeks
    calm, bad = effective_bets(5, 0.20), effective_bets(5, 0.80)
    assert abs(effective_bets(4, 0.85) - 1.1268) < 0.001
    print(f"effective_bets: calm={calm:.2f} bad_weeks={bad:.2f}")

    # 2. The example from lesson 3: floor makes a short position larger than its target
    assert math.floor(-150_000 / 40_000) == -4
    assert lots_capped(-150_000, 40_000) == -3 and lots_nearest(-150_000, 40_000) == -4

    # 3. Three targets in dollars -> whole contracts. Z is worth 25,000 euros at 1.10.
    targets = {"X": 130_000.0, "Y": -170_000.0, "Z": 90_000.0}
    contract = {"X": 35_000.0, "Y": 45_000.0, "Z": 25_000.0 * 1.10}
    gross_limit = 400_000.0
    for name, rule in (("nearest", lots_nearest), ("capped", lots_capped), ("floor", lambda t, c: math.floor(t / c))):
        lots = {k: rule(targets[k], contract[k]) for k in targets}
        held = {k: lots[k] * contract[k] for k in targets}
        left = {k: round(targets[k] - held[k]) for k in targets}
        gross, net = sum(abs(v) for v in held.values()), sum(held.values())
        print(f"{name}: lots={lots} residual={left} gross={gross:.0f} net={net:.0f} gross_ok={gross <= gross_limit}")

    # 4. The risk budget is halved while Y's market is closed
    half = {k: lots_capped(targets[k] / 2, contract[k]) for k in targets}
    stuck = dict(half, Y=lots_capped(targets["Y"], contract["Y"]))
    for name, lots in (("half_budget_all_trade", half), ("half_budget_Y_closed", stuck)):
        held = [lots[k] * contract[k] for k in targets]
        print(f"{name}: lots={lots} gross={sum(map(abs, held)):.0f} net={sum(held):.0f}")

    # 5. Collateral and financing stress
    margin = 3 * 9_000 + 3 * 12_000 + 3 * 7_000
    bonds, borrowed = 100_000.0, 600_000.0
    cover, cover_stress, margin_stress = bonds * 0.92, bonds * 0.80, margin * 1.25
    print(f"margin={margin} cover={cover:.0f} spare={cover - margin:.0f} | stress margin={margin_stress:.0f} cover={cover_stress:.0f} spare={cover_stress - margin_stress:.0f}")
    print(f"extra_interest_1.5pts={borrowed * 0.015:.0f}")

    # 6. Additive bridge on capital of 500,000
    capital = 500_000
    bridge = {"signal": 37_000, "financing": -8_000, "fx": 15_500, "execution": -4_500}
    net_cash = sum(bridge.values())
    ex_fx = net_cash - bridge["fx"]
    print(f"bridge: net={net_cash} ({net_cash / capital:.1%}) without_fx={ex_fx} ({ex_fx / capital:.1%})")
    assert net_cash == 40_000 and ex_fx == 24_500
    print("T04 multi_asset_lab.py PASS")


if __name__ == "__main__":
    main()
