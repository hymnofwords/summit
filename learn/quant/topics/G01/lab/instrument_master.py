"""G01 reference lab: permanent instrument IDs, ticker reuse, two venues & bitemporal closes.

Run:
    python learn/quant/topics/G01/lab/instrument_master.py
"""


def resolve_ticker(mappings, ticker, venue, as_of_date):
    hits = [
        m["instrument_id"]
        for m in mappings
        if m["ticker"] == ticker
        and m["venue"] == venue
        and m["valid_from"] <= as_of_date
        and (m["valid_to"] is None or as_of_date < m["valid_to"])
    ]
    if len(hits) > 1:
        raise ValueError(f"OVERLAPPING_TICKER_INTERVAL for {ticker} on {venue} at {as_of_date}")
    return hits[0] if hits else None


def append_close_revision(records, *, instrument_id, venue, trade_date, close_ticks, known_from):
    # Close out active open-ended revision for same (instrument_id, venue, trade_date)
    for r in records:
        if (
            r["instrument_id"] == instrument_id
            and r["venue"] == venue
            and r["trade_date"] == trade_date
            and r["known_to"] is None
        ):
            if known_from <= r["known_from"]:
                raise ValueError("NON_MONOTONIC_REVISION_TIME")
            r["known_to"] = known_from
    records.append({
        "instrument_id": instrument_id,
        "venue": venue,
        "trade_date": trade_date,
        "close_ticks": close_ticks,
        "known_from": known_from,
        "known_to": None,
    })


def get_close_as_of(records, instrument_id, venue, trade_date, as_of_utc):
    hits = [
        r for r in records
        if r["instrument_id"] == instrument_id
        and r["venue"] == venue
        and r["trade_date"] == trade_date
        and r["known_from"] <= as_of_utc
        and (r["known_to"] is None or as_of_utc < r["known_to"])
    ]
    if len(hits) > 1:
        raise ValueError("OVERLAPPING_REVISIONS")
    return hits[0]["close_ticks"] if hits else None


def run_self_tests():
    # 1. Ticker reuse: SIMX belongs to Alpha (INS-0001), vacant Jul-Aug 2024, reused by Beta (INS-0002)
    mappings = [
        {"instrument_id": "INS-0001", "venue": "XSIMA", "ticker": "SIMX", "valid_from": "2022-01-01", "valid_to": "2024-07-01"},
        {"instrument_id": "INS-0002", "venue": "XSIMA", "ticker": "SIMX", "valid_from": "2024-09-01", "valid_to": None},
    ]
    assert resolve_ticker(mappings, "SIMX", "XSIMA", "2023-05-01") == "INS-0001"
    assert resolve_ticker(mappings, "SIMX", "XSIMA", "2024-06-30") == "INS-0001"
    assert resolve_ticker(mappings, "SIMX", "XSIMA", "2024-07-01") is None  # vacant boundary
    assert resolve_ticker(mappings, "SIMX", "XSIMA", "2024-08-15") is None
    assert resolve_ticker(mappings, "SIMX", "XSIMA", "2024-09-01") == "INS-0002"

    # 2. Two venues with distinct closes + delayed correction on XSIMA
    closes = []
    append_close_revision(closes, instrument_id="INS-0002", venue="XSIMA", trade_date="2026-12-18", close_ticks=10000, known_from="2026-12-18T21:00:00Z")
    append_close_revision(closes, instrument_id="INS-0002", venue="XSIMB", trade_date="2026-12-18", close_ticks=10025, known_from="2026-12-18T22:00:00Z")
    # Delayed correction arrives 3 days later for XSIMA
    append_close_revision(closes, instrument_id="INS-0002", venue="XSIMA", trade_date="2026-12-18", close_ticks=10050, known_from="2026-12-23T14:00:00Z")

    # Earlier view reconstructed cleanly (correction CANNOT alter historical decision!)
    assert get_close_as_of(closes, "INS-0002", "XSIMA", "2026-12-18", "2026-12-18T20:00:00Z") is None
    assert get_close_as_of(closes, "INS-0002", "XSIMA", "2026-12-18", "2026-12-21T09:00:00Z") == 10000
    assert get_close_as_of(closes, "INS-0002", "XSIMB", "2026-12-18", "2026-12-18T21:30:00Z") is None
    assert get_close_as_of(closes, "INS-0002", "XSIMB", "2026-12-18", "2026-12-18T22:00:00Z") == 10025
    # After correction arrives on Dec 23 14:00Z:
    assert get_close_as_of(closes, "INS-0002", "XSIMA", "2026-12-18", "2026-12-23T13:59:59Z") == 10000
    assert get_close_as_of(closes, "INS-0002", "XSIMA", "2026-12-18", "2026-12-23T14:00:00Z") == 10050
    assert len(closes) == 3  # original row preserved, never overwritten!

    print("G01 instrument_master.py PASS · ticker reuse, multi-venue closes & bitemporal revisions verified")


def worksheet():
    """The tables from the lab instructions."""
    mappings = [
        {"venue": "NORD", "ticker": "KLP", "instrument_id": "I-07", "valid_from": "2023-01-01", "valid_to": "2025-03-01"},
        {"venue": "NORD", "ticker": "KLPX", "instrument_id": "I-07", "valid_from": "2025-03-01", "valid_to": None},
        {"venue": "NORD", "ticker": "KLP", "instrument_id": "I-22", "valid_from": "2025-06-02", "valid_to": None},
        {"venue": "SUDR", "ticker": "KLP", "instrument_id": "I-07", "valid_from": "2023-01-01", "valid_to": None},
    ]
    print("\nworksheet lookups")
    for ticker, venue, day in [("KLP", "NORD", "2025-02-28"), ("KLP", "NORD", "2025-03-01"), ("KLPX", "NORD", "2025-03-01"),
                               ("KLP", "NORD", "2025-06-02"), ("KLP", "SUDR", "2025-06-02")]:
        print(f"  {ticker} on {venue} at {day}: {resolve_ticker(mappings, ticker, venue, day)}")

    print("profit: shares", round(300 * (40.90 - 41.20) * 1, 2), "| futures", round(-2 * (1198.25 - 1204.50) * 50, 2))
    print("exposure at the last price: shares", round(300 * 40.90, 2), "| futures", round(-2 * 1198.25 * 50, 2))

    closes = []
    for venue, ticks, known in [("NORD", 4090, "2026-03-10T17:05:00Z"), ("SUDR", 4105, "2026-03-10T21:10:00Z"),
                                ("NORD", 4060, "2026-03-12T09:30:00Z")]:
        append_close_revision(closes, instrument_id="I-07", venue=venue, trade_date="2026-03-10", close_ticks=ticks, known_from=known)
    print("closes of I-07 for 2026-03-10, by time of asking")
    for venue, as_of in [("NORD", "2026-03-10T17:00:00Z"), ("SUDR", "2026-03-10T18:00:00Z"), ("NORD", "2026-03-11T08:00:00Z"),
                         ("NORD", "2026-03-12T09:30:00Z"), ("SUDR", "2026-03-12T10:00:00Z")]:
        print(f"  {venue} at {as_of}: {get_close_as_of(closes, 'I-07', venue, '2026-03-10', as_of)}")
    print("joined by ticker: 38.00 to 9.50 is", f"{100 * (9.50 / 38.00 - 1):.1f}%")


if __name__ == "__main__":
    run_self_tests()
    worksheet()
