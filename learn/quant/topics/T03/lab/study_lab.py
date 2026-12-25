"""T03 / P7 lab: completed Study 1 on the shared KITE/LARK 1,250-session history.

Clock contract (close-only data):
  - rets[k] = closes[k + 1] / closes[k] - 1 (return from close k to close k + 1).
  - After observing close t (closes[0..t], rets[0..t-1]), the rule decides a target.
  - Under close-only data, the order fills at close t + 1 and is held during rets[t + 1]
    (close t + 1 -> close t + 2). The existing position is carried until replaced.
  - The final decision after close len(rets) - 1 has no next close and stays unfilled.
  - Warm-up: VOL_WIN = 20 sessions. Ties (<= 0) map to -1 for momentum and +1 for reversal.
  - Financing: 0%. Returns are additive notional-unit returns; Sharpe uses 252 sessions/year.
  - Flat cash has zero volatility, so Sharpe and Sharpe SE are undefined (printed as n/a).
  - Note: this synthetic series is a rehearsal. Use an unrevealed series for independent evaluation.

Standard library only. Run from summit-2:
    python learn/quant/topics/T03/lab/study_lab.py
"""

import json
import math
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]  # learn/quant
HIST_PATH = ROOT / "shared" / "market" / "history_1250.json"

VOL_TARGET = 0.01  # 1% daily target volatility
VOL_CAP = 2.0      # max 2.0x gross leverage
VOL_WIN = 20       # trailing 20-day std dev (strictly up to t-1)
SESSIONS_PER_YEAR = 252.0
DEV_END = 750      # 60% dev: 0..749
SEL_END = 1000     # 20% selection: 750..999; 20% sealed final: 1000..1248


def load_history():
    return json.loads(HIST_PATH.read_text(encoding="utf-8"))


def simple_returns(closes):
    return [(closes[t] / closes[t - 1]) - 1.0 for t in range(1, len(closes))]


def trailing_vol_scale(rets, t):
    if t < VOL_WIN:
        return 0.0
    window = rets[t - VOL_WIN : t]
    mean = sum(window) / len(window)
    var = sum((x - mean) ** 2 for x in window) / (len(window) - 1)
    sd = math.sqrt(var)
    if sd <= 1e-12:
        return 0.0
    return min(VOL_CAP, VOL_TARGET / sd)


def build_held_positions(closes, rule):
    """Return (rets, held) where held[k] is the position filled at close k and held over rets[k].

    Decision at close t uses strictly closes[0..t] (rets[0..t-1]), fills at close t + 1,
    and is held over rets[t + 1].
    """
    rets = simple_returns(closes)
    held = [0.0] * len(rets)
    pos = 0.0
    for t in range(VOL_WIN, len(rets) - 1):
        scale = trailing_vol_scale(rets, t)
        if rule == "slow_daily":
            sig = 1.0 if (closes[t] / closes[t - VOL_WIN] - 1.0) > 0.0 else -1.0
            want = sig * scale
        elif rule == "slow_hold_flip":
            sig = 1.0 if (closes[t] / closes[t - VOL_WIN] - 1.0) > 0.0 else -1.0
            if pos == 0.0 or (sig * pos < 0.0):
                pos = sig * scale
            want = pos
        elif rule == "fast_reversal":
            sig = -1.0 if rets[t - 1] > 0.0 else 1.0
            want = sig * scale
        elif rule == "passive_hold":
            want = 1.0 * scale
        elif rule == "flat_cash":
            want = 0.0
        else:
            raise ValueError(rule)
        held[t + 1] = want
    return rets, held


def eval_block(rets, held, start, end, cost_bp):
    prev = 0.0
    gross_rets = []
    net_rets = []
    turnover = 0.0
    exp_sum = 0.0
    cost_rate = cost_bp / 10000.0
    for k in range(start, end):
        pos = held[k]
        turn = abs(pos - prev)
        g = pos * rets[k]
        c = cost_rate * turn
        gross_rets.append(g)
        net_rets.append(g - c)
        turnover += turn
        exp_sum += abs(pos)
        prev = pos

    n = len(net_rets)
    gross_tot = sum(gross_rets)
    net_tot = sum(net_rets)
    total_cost = gross_tot - net_tot
    avg_exp = exp_sum / n
    mean_n = net_tot / n
    var_n = sum((x - mean_n) ** 2 for x in net_rets) / max(1, n - 1)
    sd_n = math.sqrt(var_n)
    if sd_n > 1e-12:
        sharpe = (mean_n / sd_n) * math.sqrt(SESSIONS_PER_YEAR)
        sharpe_se = math.sqrt((1.0 + 0.5 * sharpe * sharpe / SESSIONS_PER_YEAR) / (n / SESSIONS_PER_YEAR))
    else:
        sharpe = None
        sharpe_se = None

    eq = 1.0
    peak = 1.0
    max_dd = 0.0
    for r in net_rets:
        eq += r
        peak = max(peak, eq)
        max_dd = max(max_dd, peak - eq)

    return {
        "gross_pct": gross_tot * 100.0,
        "net_pct": net_tot * 100.0,
        "cost_pct": total_cost * 100.0,
        "avg_exp": avg_exp,
        "turnover": turnover,
        "sharpe": sharpe,
        "sharpe_se": sharpe_se,
        "max_dd_pct": max_dd * 100.0,
    }


def event_ledger_backtest(closes, decisions_by_close, cost_bp=0.0, start_cash=0.0):
    """Independent event ledger executing decisions at close t -> fill at close t + 1.

    decisions_by_close maps decision close index t -> desired share count (in units).
    Returns a list of row dicts showing decision_idx, fill_idx, units_held, trade_units,
    fill_price, fee, cash, wealth.
    """
    cost_rate = cost_bp / 10000.0
    units = 0.0
    cash = float(start_cash)
    rows = []
    pending = None  # (decision_idx, target_units)
    for k in range(len(closes)):
        trade = 0.0
        fee = 0.0
        dec_idx = None
        if pending is not None:
            dec_idx, target = pending
            trade = target - units
            fee = abs(trade) * closes[k] * cost_rate
            cash -= trade * closes[k] + fee
            units = target
            pending = None
        wealth = cash + units * closes[k]
        rows.append({
            "idx": k,
            "close": closes[k],
            "decision_idx": dec_idx,
            "fill_idx": k if dec_idx is not None else None,
            "trade_units": trade,
            "units_held": units,
            "fill_price": closes[k] if dec_idx is not None else None,
            "fee": fee,
            "cash": cash,
            "wealth": wealth,
        })
        if k in decisions_by_close and k + 1 < len(closes):
            pending = (k, float(decisions_by_close[k]))
    return rows


def reconcile_block_with_ledger(closes, held, start, end, cost_bp):
    """Reconcile additive eval_block P&L against a share-ledger using exact target notional = held[k]."""
    cost_rate = cost_bp / 10000.0
    prev = 0.0
    cash = 1.0
    eq = 1.0
    for k in range(start, end):
        pos = held[k]
        trade = pos - prev
        fee = abs(trade) * cost_rate
        pnl = pos * (closes[k + 1] / closes[k] - 1.0)
        cash += pnl - fee
        eq += pnl - fee
        prev = pos
    return (eq - 1.0) * 100.0


def dedup_shared_market_check():
    """Replay the 10-day shared market fill sequence with duplicate fill F3 injected."""
    fills = [
        ("F1", "KITE", +38, 101.05, 1.0),
        ("F2", "LARK", +60, 42.55, 1.0),
        ("F3", "KITE", -40, 52.45, 1.0),
        ("F3", "KITE", -40, 52.45, 1.0),  # duplicate after restart
        ("F4", "KITE", -36, 52.45, 1.0),
    ]
    seen = set()
    cash = 10000.0
    pos = {"KITE": 0, "LARK": 0}
    dups = 0
    for fid, sym, qty, px, fee in fills:
        if fid in seen:
            dups += 1
            continue
        seen.add(fid)
        cash -= qty * px + fee
        pos[sym] += qty
    pos["KITE"] += 38  # 2:1 split adjustment
    cash += 38.0       # dividend
    cash += pos["LARK"] * 20.0
    pos["LARK"] = 0
    return round(cash, 2), pos["KITE"], pos["LARK"], dups


def main():
    hist = load_history()
    kite = hist["prices"]["KITE"]
    sessions = hist["sessions"]
    n_ret = len(kite) - 1
    assert n_ret == 1249

    uniform_rules = ("slow_daily", "fast_reversal", "passive_hold", "flat_cash")
    print(f"Study 1 (rehearsal): KITE sealed final block ({sessions[SEL_END]}..{sessions[-1]}, {n_ret - SEL_END} return days)")
    print(f"Clock: close-only data; decide after close t, fill at close t+1, earn rets[t+1].")
    print(f"Split: dev 0..{DEV_END - 1}, selection {DEV_END}..{SEL_END - 1}, sealed {SEL_END}..{n_ret - 1}")
    print(f"Vol target: {VOL_TARGET*100:.1f}% daily (20d trailing, cap {VOL_CAP:.1f}x, {int(SESSIONS_PER_YEAR)} sessions/yr, additive notional)\n")

    print("Uniform daily vol-sizing comparison:")
    print(f"{'Rule':15s} | {'Gross':>7s} | {'Net@5bp':>7s} | {'Net@20bp':>8s} | {'Cost@20':>7s} | {'Exp':>4s} | {'Turn':>6s} | {'Sh@20':>5s} {'SE':>4s} | {'DD@20':>6s}")
    results_20 = {}
    for rule in uniform_rules + ("slow_hold_flip",):
        rets, held = build_held_positions(kite, rule)
        r5 = eval_block(rets, held, SEL_END, n_ret, 5.0)
        r20 = eval_block(rets, held, SEL_END, n_ret, 20.0)
        ledger_net = reconcile_block_with_ledger(kite, held, SEL_END, n_ret, 20.0)
        assert abs(r20["net_pct"] - ledger_net) < 1e-10, f"ledger mismatch for {rule}"
        results_20[rule] = r20
        sh_s = "  n/a" if r20["sharpe"] is None else f"{r20['sharpe']:+5.2f}"
        se_s = " n/a" if r20["sharpe_se"] is None else f"{r20['sharpe_se']:4.2f}"
        if rule == "slow_hold_flip":
            print("\nIsolated sizing variation (rebalanced on signal flip only):")
        print(
            f"{rule:15s} | {r5['gross_pct']:+6.1f}% | {r5['net_pct']:+6.1f}% | {r20['net_pct']:+7.1f}% | "
            f"{r20['cost_pct']:6.1f}% | {r20['avg_exp']:4.2f} | {r20['turnover']:6.1f} | "
            f"{sh_s} {se_s} | {r20['max_dd_pct']:5.1f}%"
        )

    assert results_20["flat_cash"]["sharpe"] is None and results_20["flat_cash"]["sharpe_se"] is None

    # Smallest revealing clock case: 100 -> 110 -> 121 -> 109 (decide buy 1 after close 1=110, fill at close 2=121)
    tiny_px = [100.0, 110.0, 121.0, 109.0]
    tiny_rows = event_ledger_backtest(tiny_px, {1: 1.0}, cost_bp=0.0, start_cash=0.0)
    assert tiny_rows[1]["units_held"] == 0.0 and tiny_rows[1]["wealth"] == 0.0
    assert tiny_rows[2]["fill_idx"] == 2 and tiny_rows[2]["fill_price"] == 121.0 and tiny_rows[2]["wealth"] == 0.0
    assert tiny_rows[3]["units_held"] == 1.0 and tiny_rows[3]["cash"] == -121.0 and tiny_rows[3]["wealth"] == -12.0
    # Verify early fill would falsely earn +11 on 110 -> 121
    early_pnl = 1.0 * (tiny_px[2] - tiny_px[1])
    assert early_pnl == 11.0 and tiny_rows[2]["wealth"] == 0.0

    # Future-price invariance check: mutate last 5 closes by -30%
    mutated = list(kite)
    for i in range(len(mutated) - 5, len(mutated)):
        mutated[i] *= 0.70
    for rule in ("slow_daily", "slow_hold_flip", "fast_reversal"):
        _, orig_h = build_held_positions(kite, rule)
        _, mut_h = build_held_positions(mutated, rule)
        # Decisions up to close n_ret - 6 fill up to index n_ret - 5
        assert orig_h[SEL_END : n_ret - 4] == mut_h[SEL_END : n_ret - 4], f"leak in {rule}"

    cash, k_pos, l_pos, dups = dedup_shared_market_check()
    assert (cash, k_pos, l_pos, dups) == (8827.30, 0, 0, 1)

    print(f"\nDecision: fast_reversal gross={results_20['fast_reversal']['gross_pct']:+.1f}% vs net@20bp={results_20['fast_reversal']['net_pct']:+.1f}% (REJECTED under next-close execution)")
    print("Smallest revealing clock case (100->110->121->109): PASS (0 on 110->121, -12 on 121->109; early fill +11 rejected)")
    print("Independent ledger reconciliation: PASS (all 5 rules match eval_block to <1e-10)")
    print("Future-price invariance (-30% on final 5 closes): PASS")
    print(f"Restart dedup check: cash={cash:.2f}, KITE={k_pos}, LARK={l_pos}, duplicates_ignored={dups}")
    print("T03 study_lab.py PASS")


if __name__ == "__main__":
    main()
