"""B04 reference lab: versioned messy CSV parser + atomic recorded pagination check.

Run:
    python learn/quant/topics/B04/lab/parse_vendor.py
"""

import csv
from datetime import datetime, timezone
import hashlib
import io
import re

PARSER_VERSION = "b04-v2"
UTC_TS_RE = re.compile(r"\d{4}-\d{2}-\d{2}T\d{2}:\d{2}:\d{2}Z")

CANONICAL_ALIASES = {
    "fill_id": ("fill_id", "exec_id"),
    "ts": ("ts", "timestamp"),
    "issuer": ("issuer", "company"),
    "side": ("side",),
    "qty": ("qty", "quantity"),
    "price_ticks": ("price_ticks", "trade_px"),
}


def resolve_header_map(fieldnames):
    available = set(fieldnames or [])
    col_map = {}
    for canonical, candidates in CANONICAL_ALIASES.items():
        hits = [c for c in candidates if c in available]
        if not hits:
            raise ValueError(f"SCHEMA_MISSING_COLUMN: need one of {candidates}")
        if len(hits) > 1:
            raise ValueError(f"SCHEMA_AMBIGUOUS_COLUMN: found both {hits}")
        col_map[canonical] = hits[0]
    return col_map


def parse_utc_ts(raw):
    s = (raw or "").strip()
    if not UTC_TS_RE.fullmatch(s):
        raise ValueError("BAD_TIMESTAMP")
    try:
        dt = datetime.fromisoformat(s.replace("Z", "+00:00"))
    except ValueError as err:
        raise ValueError("BAD_TIMESTAMP") from err
    return dt.astimezone(timezone.utc).isoformat().replace("+00:00", "Z")


def parse_vendor_csv_bytes(raw_bytes):
    checksum = hashlib.sha256(raw_bytes).hexdigest()
    text = raw_bytes.decode("utf-8-sig")
    reader = csv.DictReader(io.StringIO(text, newline=""))
    col_map = resolve_header_map(reader.fieldnames)

    valid = []
    rejects = []
    total_input = 0

    for line_no, row in enumerate(reader, start=2):
        total_input += 1
        try:
            fid = (row[col_map["fill_id"]] or "").strip()
            if not fid:
                raise ValueError("MISSING_FILL_ID")
            ts = parse_utc_ts(row[col_map["ts"]])
            issuer = (row[col_map["issuer"]] or "").strip()
            side = (row[col_map["side"]] or "").strip()
            if side not in ("BUY", "SELL"):
                raise ValueError("INVALID_SIDE")
            qty_raw = (row[col_map["qty"]] or "").strip()
            if not qty_raw:
                raise ValueError("INVALID_QTY")
            qty = int(qty_raw)
            if qty <= 0:
                raise ValueError("INVALID_QTY")
            px_raw = (row[col_map["price_ticks"]] or "").strip()
            if not px_raw:
                raise ValueError("MISSING_PRICE")
            price_ticks = int(px_raw)
            if price_ticks <= 0:
                raise ValueError("INVALID_PRICE")

            valid.append({
                "fill_id": fid,
                "ts": ts,
                "issuer": issuer,
                "side": side,
                "qty": qty,
                "price_ticks": price_ticks,
            })
        except ValueError as err:
            reason = str(err) if str(err).isupper() or "_" in str(err) else f"PARSE_ERROR: {err}"
            rejects.append({"line": line_no, "reason": reason, "raw": dict(row)})

    assert len(valid) + len(rejects) == total_input
    return {
        "parser_version": PARSER_VERSION,
        "source_checksum": checksum,
        "total_input_rows": total_input,
        "valid": valid,
        "rejects": rejects,
    }


def fetch_all_pages(fetch_page):
    items = []
    cursor = "START"
    seen_cursors = set()
    expected_total = None

    while cursor is not None:
        if cursor in seen_cursors:
            raise RuntimeError(f"PAGINATION_LOOP: {cursor!r}")
        seen_cursors.add(cursor)
        resp = fetch_page(cursor)
        if resp.get("status") != 200:
            raise RuntimeError(f"INCOMPLETE_FETCH: cursor={cursor!r} status={resp.get('status')}")
        if expected_total is None and "total" in resp:
            expected_total = resp["total"]
        items.extend(resp.get("items", []))
        cursor = resp.get("next_cursor")

    if expected_total is not None and len(items) != expected_total:
        raise RuntimeError(f"SHORT_HISTORY: expected {expected_total}, got {len(items)}")
    return items


def run_self_tests():
    # Mock vendor CSV with: UTF-8 BOM, renamed column (trade_px), quoted comma, bad timestamp, missing price
    sample = (
        "\ufeffexec_id,timestamp,company,side,qty,trade_px\r\n"
        'F1,2026-12-24T09:30:01Z,"Acme, Inc.",BUY,2,700\r\n'
        'F2,2026-12-24T09:30:02Z,"Beta, Ltd.",SELL,1,710\r\n'
        'F3,2026-13-45T99:00:00Z,"Acme, Inc.",BUY,1,705\r\n'
        'F4,2026-12-24T09:30:04Z,"Acme, Inc.",BUY,1,\r\n'
        'F5,2026-12-24T09:30:05Z,"Gamma, Co.",BUY,3,720\r\n'
    ).encode("utf-8")

    res = parse_vendor_csv_bytes(sample)
    assert res["total_input_rows"] == 5
    assert len(res["valid"]) == 3
    assert len(res["rejects"]) == 2
    assert len(res["valid"]) + len(res["rejects"]) == res["total_input_rows"]
    assert res["valid"][0]["issuer"] == "Acme, Inc."
    assert [r["reason"] for r in res["rejects"]] == ["BAD_TIMESTAMP", "MISSING_PRICE"]
    assert [r["line"] for r in res["rejects"]] == [4, 5]

    # Recorded pagination: happy path
    pages_ok = {
        "START": {"status": 200, "total": 4, "items": ["a", "b"], "next_cursor": "p2"},
        "p2": {"status": 200, "total": 4, "items": ["c", "d"], "next_cursor": None},
    }
    assert fetch_all_pages(lambda c: pages_ok[c]) == ["a", "b", "c", "d"]

    # Recorded pagination: middle page 500 MUST raise instead of shortening history
    pages_fail = {
        "START": {"status": 200, "total": 6, "items": ["a", "b"], "next_cursor": "p2"},
        "p2": {"status": 500, "items": []},
        "p3": {"status": 200, "total": 6, "items": ["e", "f"], "next_cursor": None},
    }
    failed = False
    try:
        fetch_all_pages(lambda c: pages_fail[c])
    except RuntimeError as err:
        failed = "INCOMPLETE_FETCH" in str(err)
    assert failed, "expected INCOMPLETE_FETCH on HTTP 500"

    # Recorded pagination: silent short count caught even when status == 200
    pages_short = {
        "START": {"status": 200, "total": 4, "items": ["a", "b"], "next_cursor": "p2"},
        "p2": {"status": 200, "total": 4, "items": ["c"], "next_cursor": None},
    }
    short = False
    try:
        fetch_all_pages(lambda c: pages_short[c])
    except RuntimeError as err:
        short = "SHORT_HISTORY" in str(err)
    assert short, "expected SHORT_HISTORY when total != collected"

    print("B04 parse_vendor.py PASS · 3 valid + 2 explained rejects = 5 rows; pagination guards verified")


WORKSHEET_CSV = (
    "\ufeffexec_id,timestamp,company,side,qty,trade_px\r\n"
    'G1,2026-11-03T14:30:00Z,"Harbor, Lane & Co.",BUY,3,1205\r\n'
    "G2,2026-11-03T14:30:05Z,Northfield,SELL,2,1210\r\n"
    "G3,2026-11-31T14:30:09Z,Northfield,BUY,1,1208\r\n"
    'G4,2026-11-03T14:30:12Z,"Harbor, Lane & Co.",BUY,0,1207\r\n'
    "G5,2026-11-03T14:31:00Z,Quill & Sons,Buy,2,1206\r\n"
    "G6,2026-11-03T14:32:00Z,Quill & Sons,BUY,4,1199\r\n"
    "G7,2026-11-03T14:33:20Z,Northfield,SELL,1,\r\n"
)


def worksheet():
    """The file and the two downloads from the lab instructions."""
    signed = lambda rows: sum(r["qty"] if r["side"] == "BUY" else -r["qty"] for r in rows)
    res = parse_vendor_csv_bytes(WORKSHEET_CSV.encode("utf-8"))
    print("\nworksheet file:", res["total_input_rows"], "rows")
    print("  valid:", [r["fill_id"] for r in res["valid"]], "net quantity", signed(res["valid"]))
    for r in res["rejects"]:
        print(f"  reject: {r['raw']['exec_id']} {r['reason']}")

    kept, silent = [], 0
    for line in WORKSHEET_CSV.lstrip("\ufeff").splitlines()[1:]:
        parts = line.split(",")
        try:
            row = {"fill_id": parts[0], "ts": parse_utc_ts(parts[1]), "side": parts[3], "qty": int(parts[4]), "px": int(parts[5])}
            if row["side"] not in ("BUY", "SELL") or row["qty"] <= 0:
                raise ValueError
            kept.append(row)
        except ValueError:
            silent += 1
    print("  split(',') and skip errors keeps:", [r["fill_id"] for r in kept], "net quantity", signed(kept), "| lost silently:", silent)

    downloads = {
        "A": [["a1", "a2", "a3", "a4"], ["a5", "a6", "a7", "a8"], ["a9"]],
        "B": [["b1", "b2", "b3", "b4"], ["b5", "b6", "b7", "b7"], ["b9", "b10"]],
    }
    for name, pages in downloads.items():
        replies = {("START" if i == 0 else i): {"status": 200, "total": 10, "items": p, "next_cursor": i + 1 if i + 1 < len(pages) else None}
                   for i, p in enumerate(pages)}
        try:
            got = fetch_all_pages(lambda c: replies[c])
            print(f"  download {name}: count {len(got)} matches, different IDs {len(set(got))}")
        except RuntimeError as err:
            print(f"  download {name}: {err}")


if __name__ == "__main__":
    run_self_tests()
    worksheet()
