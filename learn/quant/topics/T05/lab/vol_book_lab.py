"""T05 / P9 lab: standalone volatility book defence, hedge selection, and model risk.

Standard library only (uses math.erf for Black-Scholes). Run from summit-2:
    python learn/quant/topics/T05/lab/vol_book_lab.py
"""

import math


def norm_cdf(x):
    return 0.5 * (1.0 + math.erf(x / math.sqrt(2.0)))


def bs_price(kind, spot, strike, t_years, vol, rate=0.0):
    if t_years <= 0:
        return max(0.0, spot - strike) if kind == "call" else max(0.0, strike - spot)
    sqrt_t = math.sqrt(t_years)
    d1 = (math.log(spot / strike) + (rate + 0.5 * vol * vol) * t_years) / (vol * sqrt_t)
    d2 = d1 - vol * sqrt_t
    if kind == "call":
        return spot * norm_cdf(d1) - strike * math.exp(-rate * t_years) * norm_cdf(d2)
    return strike * math.exp(-rate * t_years) * norm_cdf(-d2) - spot * norm_cdf(-d1)


def bs_greeks(kind, spot, strike, t_years, vol, rate=0.0):
    """Delta per share, gamma per 1-point spot move, vega per 1 vol-point (0.01)."""
    sqrt_t = math.sqrt(t_years)
    d1 = (math.log(spot / strike) + (rate + 0.5 * vol * vol) * t_years) / (vol * sqrt_t)
    pdf = math.exp(-0.5 * d1 * d1) / math.sqrt(2.0 * math.pi)
    delta = norm_cdf(d1) if kind == "call" else norm_cdf(d1) - 1.0
    gamma = pdf / (spot * vol * sqrt_t)
    vega_per_pt = spot * pdf * sqrt_t * 0.01
    return delta, gamma, vega_per_pt


def main():
    # Part 1: Unhedged 1-day shock (kept separate from hedge exercise)
    gamma0, vega0, theta0 = -40.0, -6000.0, 900.0
    quiet_g = 0.5 * gamma0 * (2 ** 2)
    quiet_pnl = quiet_g + 0.0 + theta0
    gap_g = 0.5 * gamma0 * ((-8) ** 2)
    gap_v = vega0 * 5.0
    gap_pnl = gap_g + gap_v + theta0
    margin_old, margin_new = 50000.0, 85000.0
    margin_hike = margin_new - margin_old
    cash_need = -gap_pnl + margin_hike

    print("Part 1: Unhedged 1-day scenarios (delta=0, gamma=-40, vega=-6000/pt, theta=+900/day)")
    print(f"  quiet (dS=+2, dv=0): gamma={quiet_g:+.0f}, vega=+0, theta={theta0:+.0f}, total={quiet_pnl:+.0f}")
    print(f"  gap   (dS=-8, dv=+5): gamma={gap_g:+.0f}, vega={gap_v:+.0f}, theta={theta0:+.0f}, total={gap_pnl:+.0f}")
    print(f"  margin hike: {margin_old:.0f} -> {margin_new:.0f} (+{margin_hike:.0f}); total cash need = {cash_need:.0f}")
    assert gap_g == -1280 and gap_v == -30000 and gap_pnl == -30380 and cash_need == 65380

    # Part 2: Hedge selection (Option A: g=4, v=200, d=50; Option B: g=1, v=400, d=40)
    det = 4.0 * 400.0 - 1.0 * 200.0
    a_exact = (40.0 * 400.0 - 6000.0 * 1.0) / det
    b_exact = (4.0 * 6000.0 - 40.0 * 200.0) / det
    d_exact = a_exact * 50.0 + b_exact * 40.0
    a_int, b_int = 7, 11
    res_gamma = gamma0 + 4.0 * a_int + 1.0 * b_int
    res_vega = vega0 + 200.0 * a_int + 400.0 * b_int
    added_delta = 50.0 * a_int + 40.0 * b_int
    hedged_gap_gv = 0.5 * res_gamma * ((-8) ** 2) + res_vega * 5.0

    print("\nPart 2: Hedge selection and discrete rounding")
    print(f"  exact: A={a_exact:.3f}, B={b_exact:.3f}, added_delta={d_exact:+.2f}")
    print(f"  rounded (7 A + 11 B): res_gamma={res_gamma:+.0f}, res_vega={res_vega:+.0f}, added_delta={added_delta:+.0f} (sell {added_delta:.0f} shares)")
    print(f"  gap day gamma+vega P&L: unhedged={gap_g + gap_v:+.0f} vs hedged={hedged_gap_gv:+.0f}")
    assert res_gamma == -1 and res_vega == -200 and added_delta == 790 and hedged_gap_gv == -1032

    # Part 3: Full Black-Scholes vs skewed model + vol twist
    # Position: short 100 30d K=95 puts, long 100 180d K=100 calls (spot=100, r=0)
    s0, t_short, t_long = 100.0, 30.0 / 365.0, 180.0 / 365.0
    qty = 100.0
    def book_val(spot, vp, vc):
        return -qty * bs_price("put", spot, 95.0, t_short, vp) + qty * bs_price("call", spot, 100.0, t_long, vc)

    v_flat = book_val(s0, 0.20, 0.20)
    v_skew = book_val(s0, 0.24, 0.19)
    dp_d, dp_g, dp_v = bs_greeks("put", s0, 95.0, t_short, 0.24)
    dc_d, dc_g, dc_v = bs_greeks("call", s0, 100.0, t_long, 0.19)
    net_d = qty * (dc_d - dp_d)
    net_g = qty * (dc_g - dp_g)
    net_v = qty * (dc_v - dp_v)

    # Vol twist: spot -8 -> 92, short put vol +15 pts (24% -> 39%), long call vol +2 pts (19% -> 21%)
    v_twist_full = book_val(92.0, 0.39, 0.21)
    twist_full_pnl = v_twist_full - v_skew
    twist_greek_pnl = net_d * (-8.0) + 0.5 * net_g * 64.0 + (-qty * dp_v * 15.0 + qty * dc_v * 2.0)
    parallel_greek_pnl = net_d * (-8.0) + 0.5 * net_g * 64.0 + net_v * 2.0

    print("\nPart 3: Full Black-Scholes vs skewed model and vol twist (short 100 30d K=95P, long 100 180d K=100C)")
    print(f"  flat BS (20%/20%): {v_flat:+.2f}")
    print(f"  skewed  (24%/19%): {v_skew:+.2f}, model diff = {v_skew - v_flat:+.2f}")
    print(f"  skewed Greeks: delta={net_d:+.2f}, gamma={net_g:+.2f}, vega={net_v:+.2f}/pt")
    print(f"  twist (S=92, put +15pt, call +2pt): full_reprice={twist_full_pnl:+.2f}, bucketed_greek={twist_greek_pnl:+.2f}, parallel_+2pt_greek={parallel_greek_pnl:+.2f}")
    assert abs(v_skew - v_flat) > 50.0
    assert twist_full_pnl < parallel_greek_pnl - 100.0
    print("T05 vol_book_lab.py PASS")


if __name__ == "__main__":
    main()
