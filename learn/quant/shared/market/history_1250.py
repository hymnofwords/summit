"""Generate and verify 1,250 earlier synthetic sessions for KITE and LARK.

Run: python learn/quant/shared/market/history_1250.py
Standard library only. Writes history_1250.json with a fixed seed and verifies
true next-close execution (close-only data):
  - Signal at close t uses strictly closes[0..t] (rets[0..t-1]).
  - Order fills at close t + 1 and earns return rets[t + 1] (close t+1 -> close t+2).
  - The order decided at the final close stays unfilled.
"""
from datetime import date, timedelta
import json
import math
from pathlib import Path
import random

OUT_PATH = Path(__file__).parent / "history_1250.json"
SEED = 20260302
N_SESSIONS = 1250
FIRST_LIVE_DATE = date(2026, 3, 2)  # Day 1 of market.json
COST_BP = 20.0  # per unit of position traded (comparable to market.json spread + fee)


def trading_dates(n: int, before: date) -> list[str]:
    """Return n weekday ISO dates ending strictly before `before`."""
    days = []
    cur = before - timedelta(days=1)
    while len(days) < n:
        if cur.weekday() < 5:
            days.append(cur.isoformat())
        cur -= timedelta(days=1)
    days.reverse()
    return days


def generate_series(rng: random.Random, n: int, end_price: float, drift_sd: float, noise_sd: float, rho_slow: float, rev_fast: float) -> list[float]:
    """Generate a synthetic price series ending at `end_price`.

    Log return r_t = slow_t + eps_t - rev_fast * eps_{t-1}, where:
      - slow_t is a persistent AR(1) drift regime (gives low-turnover trend signal)
      - eps_t is short-horizon i.i.d. Gaussian shock
      - -rev_fast * eps_{t-1} creates short-horizon bounce that disappears when
        execution waits for the next close after the signal is observed.
    """
    log_rets = []
    slow = 0.0
    prev_eps = 0.0
    for _ in range(n - 1):
        slow = rho_slow * slow + rng.gauss(0.0, drift_sd)
        eps = rng.gauss(0.0, noise_sd)
        r = slow + eps - rev_fast * prev_eps
        prev_eps = eps
        log_rets.append(r)

    raw = [1.0]
    for r in log_rets:
        raw.append(raw[-1] * math.exp(r))
    scale = end_price / raw[-1]
    return [round(p * scale, 4) for p in raw]


def backtest_rule(prices: list[float], signal_fn, cost_bp: float) -> dict:
    """True next-close execution on close-only data.

    rets[k] = prices[k + 1] / prices[k] - 1.
    After observing close t (rets[0..t-1]), signal_fn(rets, t) chooses a target in {-1, 0, +1}.
    The order fills at close t + 1 and is held during rets[t + 1] (prices[t + 1] -> prices[t + 2]).
    The final decision at t = len(rets) - 1 has no subsequent tradable close and stays unfilled.
    """
    rets = [prices[t] / prices[t - 1] - 1.0 for t in range(1, len(prices))]
    held = [0.0] * len(rets)
    for t in range(len(rets) - 1):
        held[t + 1] = float(signal_fn(rets, t))

    pos = 0.0
    gross = 0.0
    turnover = 0.0
    daily_net = []
    cost = cost_bp / 10_000.0
    for k in range(len(rets)):
        target = held[k]
        traded = abs(target - pos)
        g = target * rets[k]
        n = g - traded * cost
        gross += g
        turnover += traded
        daily_net.append(n)
        pos = target

    mean_n = sum(daily_net) / len(daily_net)
    var_n = sum((x - mean_n) ** 2 for x in daily_net) / max(1, len(daily_net) - 1)
    sd_n = math.sqrt(var_n)
    sharpe = (mean_n / sd_n) * math.sqrt(252) if sd_n > 1e-12 else None
    return {
        "grossPct": gross * 100.0,
        "netPct": sum(daily_net) * 100.0,
        "turnover": turnover,
        "sharpeNet": sharpe,
        "dailyVolPct": math.sqrt(sum(r * r for r in rets) / len(rets)) * 100.0,
    }


def fast_reversal(rets: list[float], t: int) -> int:
    if t < 1:
        return 0
    return -1 if rets[t - 1] > 0 else 1


def slow_trend(rets: list[float], t: int, lookback: int = 40) -> int:
    if t < lookback:
        return 0
    s = sum(rets[t - lookback : t])
    return 1 if s > 0 else -1


def build_dataset() -> dict:
    rng = random.Random(SEED)
    dates = trading_dates(N_SESSIONS, FIRST_LIVE_DATE)
    # KITE ends near 100 (market.json day 1 close = 100), LARK near 40 (day 1 close = 40).
    kite = generate_series(rng, N_SESSIONS, end_price=100.0, drift_sd=0.00055, noise_sd=0.011, rho_slow=0.95, rev_fast=0.22)
    lark = generate_series(rng, N_SESSIONS, end_price=40.0, drift_sd=0.00075, noise_sd=0.012, rho_slow=0.95, rev_fast=0.18)
    return {
        "about": "1,250 synthetic weekday sessions preceding market.json (2026-03-02) for KITE and LARK, built with a fixed seed.",
        "version": 1,
        "seed": SEED,
        "sessionCount": N_SESSIONS,
        "method": (
            "Each stock's log return is r_t = slow_t + eps_t - rev_fast * eps_{t-1}, "
            "where slow_t is an AR(1) drift with rho=0.95 (drift_sd=0.00055 KITE, 0.00075 LARK), "
            "eps_t is Gaussian noise (sd=0.011 KITE, 0.012 LARK), and rev_fast=0.22 (KITE) / 0.18 (LARK). "
            "Prices are rescaled so the final session closes at 100.00 (KITE) and 40.00 (LARK)."
        ),
        "sessions": dates,
        "prices": {
            "KITE": kite,
            "LARK": lark,
        },
    }


def main():
    data = build_dataset()
    OUT_PATH.write_text(json.dumps(data, separators=(",", ":")), encoding="utf-8")
    print(f"Wrote {OUT_PATH.name}: {data['sessionCount']} sessions ({data['sessions'][0]} .. {data['sessions'][-1]})")
    print("Clock contract: decide after close t (using closes[0..t]), fill at close t+1, earn rets[t+1].")

    for sym in ("KITE", "LARK"):
        px = data["prices"][sym]
        f0 = backtest_rule(px, fast_reversal, 0.0)
        s0 = backtest_rule(px, slow_trend, 0.0)
        f20 = backtest_rule(px, fast_reversal, COST_BP)
        s20 = backtest_rule(px, slow_trend, COST_BP)
        print(
            f"{sym} (daily vol {f0['dailyVolPct']:.2f}%): "
            f"FAST gross={f0['grossPct']:+.1f}% net@{COST_BP:.0f}bp={f20['netPct']:+.1f}% (turn={f0['turnover']:.0f}) | "
            f"SLOW gross={s0['grossPct']:+.1f}% net@{COST_BP:.0f}bp={s20['netPct']:+.1f}% (turn={s0['turnover']:.0f})"
        )
        assert s20["netPct"] > f20["netPct"], f"{sym}: expected slow net > fast net after {COST_BP} bp costs"
        assert s20["netPct"] > 0 and f20["netPct"] < 0, f"{sym}: expected slow profitable and fast unprofitable after costs"
        assert f0["grossPct"] < 0, f"{sym}: under true next-close execution, 1-day reversal loses gross as well as net"

    print("history_1250.py PASS")


if __name__ == "__main__":
    main()
