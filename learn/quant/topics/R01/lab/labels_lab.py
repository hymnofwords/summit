"""R01 Lab: Dollar bars, CUSUM filter, triple-barrier labeling & meta-labels.

All data are synthetic and offline (Python stdlib only).
Run: python learn/quant/topics/R01/lab/labels_lab.py
"""

from __future__ import annotations

import math


def build_dollar_bars(trades: list[dict], threshold: float) -> list[dict]:
    """Aggregate ticks into bars closing whenever cumulative dollar turnover >= threshold."""
    bars = []
    cum_dollars = 0.0
    cum_vol = 0
    o = h = l = c = None
    for tr in trades:
        p, q, t = tr["price"], tr["qty"], tr["t"]
        if o is None:
            o = h = l = p
        h = max(h, p)
        l = min(l, p)
        c = p
        cum_vol += q
        cum_dollars += p * q
        if cum_dollars >= threshold:
            bars.append({"close_t": t, "open": o, "high": h, "low": l, "close": c, "vol": cum_vol, "dollars": cum_dollars})
            cum_dollars = 0.0
            cum_vol = 0
            o = h = l = c = None
    return bars


def cusum_events(prices: list[float], threshold: float) -> list[int]:
    """Symmetric CUSUM filter returning indices where cumulative return breaches threshold."""
    s_pos = 0.0
    s_neg = 0.0
    events = []
    for i in range(1, len(prices)):
        ret = math.log(prices[i] / prices[i - 1])
        s_pos = max(0.0, s_pos + ret)
        s_neg = min(0.0, s_neg + ret)
        if s_pos > threshold:
            events.append(i)
            s_pos = 0.0
        elif s_neg < -threshold:
            events.append(i)
            s_neg = 0.0
    return events


def triple_barrier_ohlc(
    bars: list[dict],
    entry_idx: int,
    sigma: float,
    pt: float,
    sl: float,
    max_horizon: int,
    policy: str = "unknown",
) -> dict:
    """Apply triple-barrier labeling to OHLC bars with explicit same-bar ambiguity handling."""
    p0 = bars[entry_idx]["close"]
    upper = p0 * (1.0 + pt * sigma)
    lower = p0 * (1.0 - sl * sigma)
    end_idx = min(len(bars) - 1, entry_idx + max_horizon)

    for j in range(entry_idx + 1, end_idx + 1):
        hit_up = bars[j]["high"] >= upper
        hit_dn = bars[j]["low"] <= lower
        if hit_up and hit_dn:
            # OHLC cannot determine whether high or low traded first inside bar j.
            if policy == "unknown":
                return {"label": "UNKNOWN", "label_end": j, "reason": "ambiguous_same_bar"}
            if policy == "conservative":
                return {"label": -1, "label_end": j, "reason": "ambiguous_assumed_stop"}
            raise ValueError(f"Unknown policy: {policy}")
        if hit_up:
            return {"label": 1, "label_end": j, "reason": "upper_barrier"}
        if hit_dn:
            return {"label": -1, "label_end": j, "reason": "lower_barrier"}

    if entry_idx + max_horizon > len(bars) - 1:
        # The data stopped before the time limit, so the outcome is not known yet.
        return {"label": "UNRESOLVED", "label_end": None, "reason": "data_ended_early"}
    return {"label": 0, "label_end": end_idx, "reason": "vertical_timeout"}


def meta_label(side: int, triple_label: int | str) -> int | str:
    """Map primary model side (+1/-1) and barrier outcome to take/skip meta-label {0, 1}."""
    if triple_label in ("UNKNOWN", "UNRESOLVED"):
        return triple_label
    if side not in (-1, 1):
        raise ValueError("side must be +1 or -1")
    return 1 if (side * triple_label) > 0 else 0


def visible_label(record: dict, as_of_t: int) -> int | str:
    """Guard ensuring no label is ever exposed before its label_end timestamp."""
    if record["label_end"] is None or as_of_t < record["label_end"]:
        raise RuntimeError(f"Leakage blocked: requested at t={as_of_t} before label_end={record['label_end']}")
    return record["label"]


def main() -> None:
    # 1. Dollar bars adapt across quiet vs busy bursts
    trades = [
        {"t": 1, "price": 100.0, "qty": 40},   # 4,000
        {"t": 2, "price": 101.0, "qty": 70},   # 7,070 -> cumulative 11,070 -> bar 1
        {"t": 3, "price": 102.0, "qty": 10},   # 1,020
        {"t": 4, "price": 103.0, "qty": 100},  # 10,300 -> cumulative 11,320 -> bar 2
    ]
    dbars = build_dollar_bars(trades, threshold=10_000.0)
    assert len(dbars) == 2
    assert dbars[0]["close_t"] == 2 and dbars[1]["close_t"] == 4

    # 2. Symmetric CUSUM event filter fires only on meaningful cumulative moves
    prices = [100.0, 100.3, 100.4, 103.5, 103.2, 99.8]
    ev = cusum_events(prices, threshold=0.025)
    assert ev == [3, 5]

    # 3. Triple-barrier: clean upper hit, clean lower hit, timeout, and ambiguous double-hit
    ohlc = [
        {"open": 100, "high": 100, "low": 100, "close": 100},  # 0: entry
        {"open": 100, "high": 102, "low": 99,  "close": 101},  # 1: inside
        {"open": 101, "high": 105, "low": 100, "close": 104},  # 2: upper hit (+4%)
    ]
    res_up = triple_barrier_ohlc(ohlc, entry_idx=0, sigma=0.02, pt=2.0, sl=2.0, max_horizon=5)
    assert res_up == {"label": 1, "label_end": 2, "reason": "upper_barrier"}

    # Timeout case
    flat = [
        {"open": 100, "high": 100, "low": 100, "close": 100},
        {"open": 100, "high": 101, "low": 99,  "close": 100.5},
        {"open": 100, "high": 101, "low": 99,  "close": 100.2},
    ]
    res_to = triple_barrier_ohlc(flat, entry_idx=0, sigma=0.02, pt=2.0, sl=2.0, max_horizon=2)
    assert res_to == {"label": 0, "label_end": 2, "reason": "vertical_timeout"}

    # Same path, but a time limit of 5 bars while only 2 are available: no label yet
    res_short = triple_barrier_ohlc(flat, entry_idx=0, sigma=0.02, pt=2.0, sl=2.0, max_horizon=5)
    assert res_short["label"] == "UNRESOLVED"

    # Same-bar ambiguous double hit: never guess +1
    ambig = [
        {"open": 100, "high": 100, "low": 100, "close": 100},
        {"open": 100, "high": 106, "low": 94,  "close": 102},
    ]
    res_unk = triple_barrier_ohlc(ambig, entry_idx=0, sigma=0.02, pt=2.0, sl=2.0, max_horizon=5, policy="unknown")
    res_con = triple_barrier_ohlc(ambig, entry_idx=0, sigma=0.02, pt=2.0, sl=2.0, max_horizon=5, policy="conservative")
    assert res_unk["label"] == "UNKNOWN"
    assert res_con["label"] == -1

    # 4. Meta-labeling on long & short primary signals + ambiguous propagation
    assert meta_label(side=1, triple_label=1) == 1
    assert meta_label(side=-1, triple_label=-1) == 1  # short profited on lower hit
    assert meta_label(side=1, triple_label=-1) == 0
    assert meta_label(side=1, triple_label=0) == 0
    assert meta_label(side=-1, triple_label="UNKNOWN") == "UNKNOWN"

    # 5. Outcome availability guard blocks premature reads
    blocked = False
    try:
        visible_label(res_up, as_of_t=1)
    except RuntimeError:
        blocked = True
    assert blocked
    assert visible_label(res_up, as_of_t=2) == 1

    print(f"dollar_bars={[(b['close_t'], b['dollars']) for b in dbars]} cusum_events={ev}")
    print(f"triple_barrier: up={res_up} timeout={res_to} ambig_unk={res_unk['label']} ambig_con={res_con['label']}")
    print(f"data_ends_before_time_limit={res_short['label']}")
    print("meta_label(short, -1)=1 guard_blocked_before_label_end=True")
    print("R01 labels_lab.py PASS")


if __name__ == "__main__":
    main()
