"""T06 / P10 lab: frozen event tape, queue rules, failure injection, and latency comparison.

Standard library only. Run from summit-2:
    python learn/quant/topics/T06/lab/desk_lab.py
"""


def queue_fill(order_qty, ahead, behind, cancels, mkt_sell, rule):
    total_other = ahead + behind
    if rule == "pessimistic":
        cancels_ahead = max(0, cancels - behind)
    elif rule == "proportional":
        cancels_ahead = cancels * (ahead / total_other)
    elif rule == "optimistic":
        cancels_ahead = min(ahead, cancels)
    else:
        raise ValueError(rule)
    eff_ahead = max(0.0, ahead - cancels_ahead)
    return max(0.0, min(float(order_qty), mkt_sell - eff_ahead))


def detect_gaps(seq_ids):
    missing = []
    for i in range(1, len(seq_ids)):
        if seq_ids[i] != seq_ids[i - 1] + 1:
            missing.extend(range(seq_ids[i - 1] + 1, seq_ids[i]))
    return missing


def check_cap(filled, working, new_order_qty, inv_limit):
    """Risk gate check including filled, working, and proposed new order."""
    potential = filled + working + new_order_qty
    return potential <= inv_limit, potential


def replay_ord2_events(events, start_working=80):
    """Idempotent replay of order lifecycle events with duplicate fill-ID protection."""
    seen_fills = set()
    filled = 0
    cancelled = 0
    working = start_working
    ignored_dups = []
    for ev in events:
        if ev["type"] == "fill":
            if ev["fill_id"] in seen_fills:
                ignored_dups.append(ev["fill_id"])
                continue
            seen_fills.add(ev["fill_id"])
            filled += ev["qty"]
            working -= ev["qty"]
        elif ev["type"] == "cancel_confirm":
            cancelled += working
            working = 0
    return filled, cancelled, working, ignored_dups


def main():
    tape_seq = [1001, 1002, 1003, 1004, 1005, 1006, 1007, 1008, 1009, 1010]
    assert detect_gaps(tape_seq) == []

    # Part 1: ORD-1 already resting in a 700-share bid (200 ahead, 100 ours, 400 behind)
    fills = {r: queue_fill(100, 200, 400, 150, 180, r) for r in ("pessimistic", "proportional", "optimistic")}
    assert fills["pessimistic"] <= fills["proportional"] <= fills["optimistic"]
    assert fills == {"pessimistic": 0.0, "proportional": 30.0, "optimistic": 100.0}
    assert {r: queue_fill(100, 200, 400, 150, 180, r) for r in ("pessimistic", "proportional", "optimistic")} == fills

    print("Part 1: Queue rules on frozen tape (snapshot: ORD-1 Buy 100 @ 99.95 resting, ahead=200, behind=400, cancels=150, sell=180)")
    for r, q in fills.items():
        markout = 0.0 if q == 0 else q * (99.90 - 99.95)
        print(f"  {r:12s}: fill={q:5.0f}, markout_at_99.90={markout:+6.2f}")

    # Part 2A: Gap detection & deliberate cap-breach test
    dropped_seq = [s for s in tape_seq if s != 1005]
    missing = detect_gaps(dropped_seq)
    assert missing == [1005]

    inv_limit = 120
    prop_ok, prop_pot = check_cap(filled=30, working=70, new_order_qty=100, inv_limit=inv_limit)
    opt_ok, opt_pot = check_cap(filled=100, working=0, new_order_qty=100, inv_limit=inv_limit)
    assert (prop_ok, prop_pot) == (False, 200)
    assert (opt_ok, opt_pot) == (False, 200)

    # Part 2B: Valid late-fill & restart dedup tape (ORD-1 70 working cancelled first, then ORD-2 Buy 80 sent -> 30+80=110 <= 120)
    valid_ok, valid_pot = check_cap(filled=30, working=0, new_order_qty=80, inv_limit=inv_limit)
    assert (valid_ok, valid_pot) == (True, 110)

    ord2_events = [
        {"seq": 1008, "type": "fill", "fill_id": "FILL-7", "qty": 40, "price": 99.85},
        {"seq": 1008, "type": "cancel_confirm"},
        {"seq": 1009, "type": "fill", "fill_id": "FILL-7", "qty": 40, "price": 99.85},
    ]
    filled2, cancelled2, working2, dups = replay_ord2_events(ord2_events, start_working=80)
    assert (filled2, cancelled2, working2, dups) == (40, 40, 0, ["FILL-7"])
    prop_inv_dedup = int(fills["proportional"]) + filled2
    prop_inv_bug = prop_inv_dedup + 40
    assert prop_inv_dedup == 70 and prop_inv_bug == 110

    print("\nPart 2: Failure injection & reconciliation")
    print(f"  dropped seq 1005 -> detected missing={missing} (action: halt quoting & snapshot resync)")
    print(f"  Case A (deliberate cap breach): prop 30 filled + 70 working + 100 new = {prop_pot} > {inv_limit} -> BLOCKED")
    print(f"  Case B (valid tape, ORD-2 Buy 80 after ORD-1 cancel confirm): potential={valid_pot} <= {inv_limit} -> ALLOWED")
    print(f"  ORD-2 replay: filled={filled2}, cancelled={cancelled2}, working={working2}, ignored_dups={dups}")
    print(f"  proportional total inventory: dedup={prop_inv_dedup} vs buggy_double_book={prop_inv_bug}")

    # Part 3: Policy held fixed, latency varied (M/M/1 service rate mu=10,000 msg/s -> service time 1/mu = 0.1 ms)
    mu = 10000.0
    service_ms = 1000.0 / mu
    print("\nPart 3: Fixed quote policy, varying M/M/1 latency (mu=10,000 msg/s, service 1/mu=0.1 ms)")
    print("  policy: bid = mid - 0.05 - 0.01*inv, ask = mid + 0.05 - 0.01*inv, inv_limit = 120 (incl. in-flight)")
    for arrival, cancel_fill_ratio in ((5000, 1.2), (9500, 3.5), (9900, 9.0)):
        total_ms = 1000.0 / (mu - arrival)
        queue_ms = total_ms - service_ms
        print(f"  arrival={arrival:4d}/s -> total_system={total_ms:4.1f} ms | queue_wait={queue_ms:4.1f} ms | sample_cancel_to_fill={cancel_fill_ratio:.1f}")
    print("T06 desk_lab.py PASS")


if __name__ == "__main__":
    main()
