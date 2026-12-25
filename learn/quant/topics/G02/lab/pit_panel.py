"""G02 reference lab: point-in-time universe panel with restatement, index change, and bankruptcy.

Run:
    python learn/quant/topics/G02/lab/pit_panel.py
"""


def build_session_panel(master_ids, membership, delisted_on, quotes, fundamentals, session_date, as_of_date, quarantined=None):
    quarantined = quarantined or set()
    eligible = []
    exclusions = {"DELISTED": [], "NOT_IN_INDEX": [], "STALE_DATA": [], "QUARANTINED": []}

    for iid in sorted(master_ids):
        if iid in quarantined:
            exclusions["QUARANTINED"].append(iid)
            continue
        if iid in delisted_on and session_date >= delisted_on[iid]:
            exclusions["DELISTED"].append(iid)
            continue
        in_idx = any(
            m["instrument_id"] == iid
            and m["member_from"] <= session_date
            and (m["member_to"] is None or session_date < m["member_to"])
            for m in membership
        )
        if not in_idx:
            exclusions["NOT_IN_INDEX"].append(iid)
            continue
        q = quotes.get((iid, session_date))
        if q is None:
            exclusions["STALE_DATA"].append(iid)
            continue

        # Select latest fundamental vintage known on or before as_of_date
        vintages = [
            f for f in fundamentals
            if f["instrument_id"] == iid
            and f["known_from"] <= as_of_date
            and (f["known_to"] is None or as_of_date < f["known_to"])
        ]
        if len(vintages) > 1:
            raise ValueError(f"OVERLAPPING_VINTAGE for {iid} at {as_of_date}")
        eps = vintages[0]["eps"] if vintages else None
        eligible.append({"instrument_id": iid, "ret": q, "eps": eps})

    total_excluded = sum(len(v) for v in exclusions.values())
    assert len(eligible) + total_excluded == len(master_ids), "exclusion accounting mismatch"
    return {
        "session_date": session_date,
        "as_of_date": as_of_date,
        "eligible": eligible,
        "exclusion_counts": {k: len(v) for k, v in exclusions.items()},
        "exclusions": exclusions,
    }


def audit_against_survivor_list(panel, current_constituents):
    pit_ids = {row["instrument_id"] for row in panel["eligible"]}
    cur_ids = set(current_constituents)
    if pit_ids != cur_ids:
        dropped = sorted(pit_ids - cur_ids)
        added_early = sorted(cur_ids - pit_ids)
        raise ValueError(
            f"SURVIVORSHIP_BIAS_DETECTED at {panel['session_date']}: dropped={dropped} added_early={added_early}"
        )


def run_self_tests():
    master = ["WIN_A", "WIN_B", "BANKR", "NEW_C"]
    membership = [
        {"instrument_id": "WIN_A", "member_from": "2025-01-01", "member_to": None},
        {"instrument_id": "WIN_B", "member_from": "2025-01-01", "member_to": None},
        {"instrument_id": "BANKR", "member_from": "2025-01-01", "member_to": "2026-06-01"},
        {"instrument_id": "NEW_C", "member_from": "2026-06-01", "member_to": None},
    ]
    delisted = {"BANKR": "2026-06-01"}
    quotes = {
        ("WIN_A", "2026-01-15"): 0.10,
        ("WIN_B", "2026-01-15"): 0.10,
        ("BANKR", "2026-01-15"): -0.80,
        ("WIN_A", "2026-07-15"): 0.05,
        ("WIN_B", "2026-07-15"): 0.03,
        ("NEW_C", "2026-07-15"): 0.02,
    }
    fundamentals = [
        {"instrument_id": "WIN_A", "eps": 2.00, "known_from": "2025-11-05", "known_to": "2026-05-01"},
        {"instrument_id": "WIN_A", "eps": 1.40, "known_from": "2026-05-01", "known_to": None},  # restatement!
    ]

    # Session 1 (as_of Jan 15 -> vintage v1 EPS = 2.00, BANKR included, NEW_C excluded NOT_IN_INDEX)
    p1 = build_session_panel(master, membership, delisted, quotes, fundamentals, "2026-01-15", "2026-01-15")
    assert [r["instrument_id"] for r in p1["eligible"]] == ["BANKR", "WIN_A", "WIN_B"]
    assert p1["exclusion_counts"] == {"DELISTED": 0, "NOT_IN_INDEX": 1, "STALE_DATA": 0, "QUARANTINED": 0}
    win_a_v1 = [r for r in p1["eligible"] if r["instrument_id"] == "WIN_A"][0]
    assert win_a_v1["eps"] == 2.00
    true_mean_s1 = sum(r["ret"] for r in p1["eligible"]) / len(p1["eligible"])
    assert abs(true_mean_s1 - (-0.20)) < 1e-12

    # Session 1 re-viewed as_of Jul 15 -> sees restated EPS = 1.40 (vintage v2!)
    p1_v2 = build_session_panel(master, membership, delisted, quotes, fundamentals, "2026-01-15", "2026-07-15")
    win_a_v2 = [r for r in p1_v2["eligible"] if r["instrument_id"] == "WIN_A"][0]
    assert win_a_v2["eps"] == 1.40

    # Session 2 (Jul 15): BANKR DELISTED, NEW_C now ELIGIBLE
    p2 = build_session_panel(master, membership, delisted, quotes, fundamentals, "2026-07-15", "2026-07-15")
    assert [r["instrument_id"] for r in p2["eligible"]] == ["NEW_C", "WIN_A", "WIN_B"]
    assert p2["exclusion_counts"] == {"DELISTED": 1, "NOT_IN_INDEX": 0, "STALE_DATA": 0, "QUARANTINED": 0}

    # Current constituent list (WIN_A, WIN_B, NEW_C) MUST FAIL audit on Session 1!
    current_list = ["WIN_A", "WIN_B", "NEW_C"]
    audit_failed = False
    try:
        audit_against_survivor_list(p1, current_list)
    except ValueError as err:
        audit_failed = "SURVIVORSHIP_BIAS_DETECTED" in str(err) and "BANKR" in str(err) and "NEW_C" in str(err)
    assert audit_failed, "current constituent list must fail PIT audit on Session 1"

    print("G02 pit_panel.py PASS · restatement vintages, exclusion counts & survivorship audit verified")


def worksheet():
    """The six stocks from the lab instructions."""
    master = ["ALDR", "BRIX", "CORA", "DELF", "ELMO", "FENN"]
    spans = {"ALDR": ("2024-01-02", None), "BRIX": ("2024-01-02", None), "CORA": ("2024-01-02", "2026-03-02"),
             "DELF": ("2026-03-02", None), "ELMO": ("2024-01-02", None), "FENN": ("2024-01-02", "2025-12-01")}
    membership = [{"instrument_id": k, "member_from": a, "member_to": b} for k, (a, b) in spans.items()]
    s1, s2 = "2026-02-10", "2026-03-10"
    quotes = {(k, s1): v for k, v in {"ALDR": 0.03, "BRIX": -0.01, "CORA": -0.62, "DELF": 0.05, "ELMO": 0.02, "FENN": 0.01}.items()}
    quotes.update({(k, s2): v for k, v in {"ALDR": 0.01, "DELF": 0.04, "ELMO": 0.02, "FENN": 0.0}.items()})
    eps = [{"instrument_id": "ALDR", "eps": 1.10, "known_from": "2025-11-04", "known_to": "2026-02-24"},
           {"instrument_id": "ALDR", "eps": 0.70, "known_from": "2026-02-24", "known_to": None}]
    delisted = {"CORA": "2026-03-02"}

    print("\nworksheet sessions")
    p1 = build_session_panel(master, membership, delisted, quotes, eps, s1, s1)
    p2 = build_session_panel(master, membership, delisted, quotes, eps, s2, s2, quarantined={"ELMO"})
    for p in (p1, p2):
        rows = p["eligible"]
        print(f"  {p['session_date']}: eligible {[r['instrument_id'] for r in rows]} mean {100 * sum(r['ret'] for r in rows) / len(rows):.2f}%")
        print("    excluded:", {k: v for k, v in p["exclusions"].items() if v})

    today = ["ALDR", "BRIX", "DELF", "ELMO"]
    print(f"  members of {s2} used on {s1}: mean {100 * sum(quotes[(k, s1)] for k in today) / len(today):.2f}%")
    try:
        audit_against_survivor_list(p1, today)
    except ValueError as err:
        print("   ", err)
    later = build_session_panel(master, membership, delisted, quotes, eps, s1, s2)
    print("  ALDR earnings for", s1, "known then:", p1["eligible"][0]["eps"], "| known on", s2 + ":", later["eligible"][0]["eps"])
    print(f"  CORA from 3.80 to a final 0.95: {100 * (0.95 / 3.80 - 1):.0f}%")


if __name__ == "__main__":
    run_self_tests()
    worksheet()
