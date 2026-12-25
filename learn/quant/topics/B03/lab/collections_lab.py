"""B03 reference lab: order-preserving fill deduplication and fast vs naive rolling mean.

Run:
    python learn/quant/topics/B03/lab/collections_lab.py
"""

from collections import deque
import math


def dedup_fills(fills):
    """Deduplicate by fill_id while preserving first-seen event order.

    - Exact duplicate (same fill_id, same payload): skip cleanly.
    - Different fill_id at the same price/qty: keep both!
    - Conflicting duplicate (same fill_id, different payload): raise ValueError.
    """
    seen_by_id = {}
    out = []
    for fill in fills:
        fid = fill.get("fill_id")
        if not isinstance(fid, str) or not fid.strip():
            raise ValueError(f"missing or invalid fill_id: {fid!r}")
        payload = (
            fill["side"],
            fill["qty"],
            fill["price_ticks"],
            fill.get("fee_ticks", 0),
        )
        if fid not in seen_by_id:
            seen_by_id[fid] = payload
            out.append(fill)
        elif seen_by_id[fid] == payload:
            continue
        else:
            raise ValueError(
                f"conflicting duplicate for {fid}: had {seen_by_id[fid]}, got {payload}"
            )
    return out


def sort_fills_deterministic(fills):
    """Sort fills by (timestamp, sequence_number, fill_id) without mutating input."""
    return sorted(fills, key=lambda f: (f["ts"], f["seq"], f["fill_id"]))


def rolling_mean_naive(values, window):
    if window <= 0:
        raise ValueError("window must be > 0")
    out = []
    for i in range(window - 1, len(values)):
        chunk = values[i - window + 1 : i + 1]
        out.append(math.fsum(chunk) / window)
    return out


def rolling_mean_fast(values, window):
    if window <= 0:
        raise ValueError("window must be > 0")
    q = deque()
    running_sum = 0.0
    out = []
    for x in values:
        q.append(x)
        running_sum += x
        if len(q) > window:
            running_sum -= q.popleft()
        if len(q) == window:
            out.append(running_sum / window)
    return out


def assert_raises(exc_type, fn, *args):
    try:
        fn(*args)
    except exc_type:
        return
    raise AssertionError(f"Expected {exc_type.__name__}")


def run_self_tests():
    # 1. Exact duplicate dropped, order preserved, different IDs at same price survive
    raw = [
        {"fill_id": "F1", "side": "BUY", "qty": 1, "price_ticks": 700, "fee_ticks": 10},
        {"fill_id": "F2", "side": "BUY", "qty": 1, "price_ticks": 700, "fee_ticks": 10},
        {"fill_id": "F1", "side": "BUY", "qty": 1, "price_ticks": 700, "fee_ticks": 10},
        {"fill_id": "F3", "side": "SELL", "qty": 2, "price_ticks": 750, "fee_ticks": 10},
    ]
    cleaned = dedup_fills(raw)
    assert [f["fill_id"] for f in cleaned] == ["F1", "F2", "F3"]

    # 2. Conflicting duplicate raises visible ValueError (qty mismatch and fee mismatch)
    conflict_qty = [
        {"fill_id": "F1", "side": "BUY", "qty": 1, "price_ticks": 700, "fee_ticks": 10},
        {"fill_id": "F1", "side": "BUY", "qty": 2, "price_ticks": 700, "fee_ticks": 10},
    ]
    assert_raises(ValueError, dedup_fills, conflict_qty)

    conflict_fee = [
        {"fill_id": "F1", "side": "BUY", "qty": 1, "price_ticks": 700, "fee_ticks": 10},
        {"fill_id": "F1", "side": "BUY", "qty": 1, "price_ticks": 700, "fee_ticks": 0},
    ]
    assert_raises(ValueError, dedup_fills, conflict_fee)

    # 3. Deterministic tie-breaking sort
    unsorted = [
        {"ts": "2026-12-24T09:30:01Z", "seq": 2, "fill_id": "B"},
        {"ts": "2026-12-24T09:30:01Z", "seq": 1, "fill_id": "C"},
        {"ts": "2026-12-24T09:30:00Z", "seq": 9, "fill_id": "A"},
    ]
    assert [f["fill_id"] for f in sort_fills_deterministic(unsorted)] == ["A", "C", "B"]

    # 4. Fast rolling mean matches naive oracle on normal and edge cases
    prices = [10, 12, 14, 16, 15, 19, 13]
    fast = rolling_mean_fast(prices, 3)
    naive = rolling_mean_naive(prices, 3)
    assert fast == [12.0, 14.0, 15.0, 50.0 / 3.0, 47.0 / 3.0]
    assert all(abs(a - b) < 1e-12 for a, b in zip(fast, naive))

    # Shorter than window returns empty list
    assert rolling_mean_fast([10, 12], 5) == []
    assert_raises(ValueError, rolling_mean_fast, [10, 12], 0)

    # 5. Demonstrate float catastrophic cancellation risk with running sum vs fsum
    spiky = [1e16, 1.0, 2.0, 3.0]
    drift_fast = rolling_mean_fast(spiky, 3)
    exact_naive = rolling_mean_naive(spiky, 3)
    assert drift_fast[-1] != exact_naive[-1], "expected float drift after 1e16 leaves window"

    print("B03 collections_lab.py PASS · dedup, sorting, rolling mean & drift check verified")
    print("dedup_ids:", [f["fill_id"] for f in cleaned], "window3:", [round(x, 4) for x in fast])


def worksheet():
    """The batch from the lab instructions, in arrival order."""
    def row(fid, ts, seq, side, qty, price):
        return {"fill_id": fid, "ts": ts, "seq": seq, "side": side, "qty": qty, "price_ticks": price, "fee_ticks": 10}

    batch = [
        row("K7", "10:00:02", 5, "BUY", 2, 812),
        row("K4", "10:00:01", 3, "BUY", 1, 805),
        row("K5", "10:00:01", 4, "BUY", 1, 805),
        row("K4", "10:00:01", 3, "BUY", 1, 805),
        row("K9", "10:00:03", 7, "SELL", 2, 830),
        row("K8", "10:00:02", 6, "SELL", 1, 815),
        row("K2", "10:00:00", 1, "BUY", 3, 801),
    ]
    late = row("K9", "10:00:03", 7, "SELL", 3, 830)

    def report(name, fills):
        ordered = sort_fills_deterministic(fills)
        prices = [f["price_ticks"] for f in ordered]
        position = sum(f["qty"] if f["side"] == "BUY" else -f["qty"] for f in ordered)
        print(f"  {name}: {[f['fill_id'] for f in ordered]} position {position}")
        print(f"    sums {[sum(prices[i:i + 3]) for i in range(len(prices) - 2)]}"
              f" means {[round(m, 3) for m in rolling_mean_fast(prices, 3)]}")

    print("\nworksheet batch")
    report("by fill_id", dedup_fills(batch))
    try:
        dedup_fills(batch + [late])
    except ValueError as err:
        print("  with row 8:", err)
    by_value = {}
    for f in batch:
        by_value.setdefault((f["side"], f["qty"], f["price_ticks"]), f)
    report("by (side, qty, price)", list(by_value.values()))


if __name__ == "__main__":
    run_self_tests()
    worksheet()
