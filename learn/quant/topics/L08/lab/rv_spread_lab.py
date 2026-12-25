"""L08 Lab: Relative-value spreads, butterfly, commodity carry & standalone margin stress.

All data are synthetic and offline (Python stdlib only).
Run: python learn/quant/topics/L08/lab/rv_spread_lab.py
"""

from __future__ import annotations

import math


def forward_price(spot: float, r: float, storage_u: float, conv_yield_y: float, t_years: float) -> float:
    return spot * math.exp((r + storage_u - conv_yield_y) * t_years)


def spread_vol(vol_a: float, vol_b: float, corr: float) -> float:
    """Typical daily swing of long leg A against short leg B, in dollars."""
    return math.sqrt(vol_a**2 + vol_b**2 - 2 * corr * vol_a * vol_b)


def leg_risk_and_cash(legs: list[dict]) -> dict:
    """Exposure in a shared one-volatility shock, with all legs and with one leg missing, plus margin without offsets."""
    net_dollar_vol = sum(leg["qty"] * leg["dollar_vol"] for leg in legs)
    net_notional = sum(leg["qty"] * leg["notional"] for leg in legs)
    # Worst single missed leg removes that leg's whole contribution
    worst_missed_abs_notional = max(abs(net_notional - leg["qty"] * leg["notional"]) for leg in legs)
    worst_missed_abs_dvol = max(abs(net_dollar_vol - leg["qty"] * leg["dollar_vol"]) for leg in legs)
    # No margin offsets between legs. Losses would come on top of this figure.
    standalone_margin = sum(abs(leg["qty"]) * leg["unit_margin"] for leg in legs)
    return {
        "net_dollar_vol": net_dollar_vol,
        "worst_missed_abs_notional": worst_missed_abs_notional,
        "worst_missed_abs_dvol": worst_missed_abs_dvol,
        "standalone_margin": standalone_margin,
    }


def main() -> None:
    # 1. Cross-instrument spread: 1 long A ($1,500 dvol) vs rounded short B ($550 dvol -> -3 contracts)
    spread_legs = [
        {"name": "A", "qty": 1, "notional": 100_000.0, "dollar_vol": 1500.0, "unit_margin": 6000.0},
        {"name": "B", "qty": -3, "notional": 33_000.0, "dollar_vol": 550.0, "unit_margin": 2000.0},
    ]
    stress_spread = leg_risk_and_cash(spread_legs)
    # Rounding residual = 1500 - 1650 = -150 dvol 
    assert stress_spread["net_dollar_vol"] == -150.0
    # Worst missed leg (if A misses, stuck naked short 3*550 = $1,650 dvol; if B misses, long $1,500)
    assert stress_spread["worst_missed_abs_notional"] == 100_000.0
    assert stress_spread["worst_missed_abs_dvol"] == 1650.0
    # The residual describes a shared shock only. The spread's own swing depends on correlation.
    assert abs(spread_vol(1500.0, 1500.0, 0.5) - 1500.0) < 1e-9  # exact match, yet as volatile as A alone
    assert spread_vol(1500.0, 1500.0, 1.0) == 0.0
    vol_08 = spread_vol(1500.0, 1650.0, 0.8)
    # Standalone un-offset margin = 6000 + 3*2000 = 12,000
    assert stress_spread["standalone_margin"] == 12_000.0

    # 2. Three-leg butterfly (+1, -2, +1): three instruments, 4 contracts to open, 8 for the round trip
    f1_0, f2_0, f3_0 = 100.0, 102.0, 104.0
    fly_entry = f1_0 - 2 * f2_0 + f3_0
    # Parallel shift +5 on all legs -> 0 P&L
    fly_shift = (f1_0 + 5) - 2 * (f2_0 + 5) + (f3_0 + 5)
    assert fly_shift == fly_entry
    # Belly falls -0.6 relative to wings -> +1.2 gross P&L before costs
    fly_curve = f1_0 - 2 * (f2_0 - 0.6) + f3_0
    fly_gross = fly_curve - fly_entry
    fly_sides = 2 * (1 + 2 + 1)
    fly_cost = fly_sides * 0.10  # 0.10 per contract per side
    fly_net = fly_gross - fly_cost
    assert abs(fly_gross - 1.2) < 1e-9
    assert abs(fly_net - 0.4) < 1e-9
    # Unequal spacing (years 2, 3, 6): equal weights keep a slope exposure, +3/-4/+1 does not
    years = (2, 3, 6)
    slope = lambda w: sum(a * b for a, b in zip(w, years))
    assert (slope((1, -2, 1)), slope((3, -4, 1))) == (2, 0)

    # 3. Commodity contango vs backwardation
    f_contango = forward_price(spot=100.0, r=0.04, storage_u=0.05, conv_yield_y=0.01, t_years=0.5)
    f_back = forward_price(spot=100.0, r=0.04, storage_u=0.05, conv_yield_y=0.20, t_years=0.5)
    f_mild = forward_price(spot=100.0, r=0.04, storage_u=0.05, conv_yield_y=0.05, t_years=0.5)
    assert f_mild > 100.0  # scarcer, but y is still below r + u = 9%
    assert f_contango > 100.0
    assert f_back < 100.0

    print(
        f"spread_stress: residual_dvol={stress_spread['net_dollar_vol']:.0f} "
        f"missed_leg_dvol={stress_spread['worst_missed_abs_dvol']:.0f} "
        f"standalone_margin=${stress_spread['standalone_margin']:.0f}"
    )
    print(f"spread_vol: corr_0.8={vol_08:.1f} corr_0.5_exact_match={spread_vol(1500.0, 1500.0, 0.5):.1f}")
    print(f"butterfly: parallel_pnl={fly_shift - fly_entry:.1f} curve_gross={fly_gross:.2f} round_trip_sides={fly_sides} net={fly_net:.2f}")
    print(f"commodity_fwd: y_1pct={f_contango:.2f} y_5pct={f_mild:.2f} y_20pct={f_back:.2f}")
    print("L08 rv_spread_lab.py PASS")


if __name__ == "__main__":
    main()
