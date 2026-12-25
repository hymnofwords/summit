"""B09 reference lab: one-command reproducible audit, summary table, and honest SVG chart.

Run:
    python learn/quant/topics/B09/lab/repro_report.py
"""

import csv
import hashlib
import io
import json
import math
from pathlib import Path
import statistics
import tempfile

DEFAULT_PARAMS = {
    "as_of_date": "2026-12-24",
    "unit": "SIM",
    "sort_keys": ["date", "symbol"],
}


def build_report(raw_rows, params, out_dir):
    """Build audit.json, summary.csv, and chart.svg deterministically from raw_rows."""
    out_path = Path(out_dir)
    out_path.mkdir(parents=True, exist_ok=True)

    # Stable deterministic sort (reject duplicate (date, symbol) keys loudly)
    ordered = sorted(raw_rows, key=lambda r: (r["date"], r["symbol"]))
    seen = set()
    for r in ordered:
        key = (r["date"], r["symbol"])
        if key in seen:
            raise ValueError(f"DUPLICATE_KEY: {key}")
        seen.add(key)

    # Group by symbol cleanly in sorted order
    by_sym = {}
    for r in ordered:
        by_sym.setdefault(r["symbol"], []).append(r)

    summary_rows = []
    total_missing = 0
    for sym in sorted(by_sym.keys()):
        rows = by_sym[sym]
        vals = [float(r["close"]) for r in rows if r["close"] not in ("", None)]
        n_missing = len(rows) - len(vals)
        total_missing += n_missing
        mean_v = statistics.fmean(vals) if vals else None
        med_v = statistics.median(vals) if vals else None
        std_v = statistics.stdev(vals) if len(vals) >= 2 else None
        summary_rows.append({
            "symbol": sym,
            "n_obs": len(vals),
            "n_missing": n_missing,
            "mean": round(mean_v, 4) if mean_v is not None else "",
            "median": round(med_v, 4) if med_v is not None else "",
            "std": round(std_v, 4) if std_v is not None else "",
            "min": round(min(vals), 4) if vals else "",
            "max": round(max(vals), 4) if vals else "",
            "unit": params["unit"],
            "as_of_date": params["as_of_date"],
        })

    # Write deterministic CSV (LF newlines, UTF-8)
    csv_buf = io.StringIO(newline="")
    writer = csv.DictWriter(
        csv_buf,
        fieldnames=["symbol", "n_obs", "n_missing", "mean", "median", "std", "min", "max", "unit", "as_of_date"],
        lineterminator="\n",
    )
    writer.writeheader()
    writer.writerows(summary_rows)
    csv_text = csv_buf.getvalue()
    (out_path / "summary.csv").write_text(csv_text, encoding="utf-8", newline="\n")

    # Build simple honest SVG chart for first symbol breaking line across missing slots
    sym0 = sorted(by_sym.keys())[0]
    series = by_sym[sym0]
    obs_vals = [float(r["close"]) for r in series if r["close"] not in ("", None)]
    y_min = math.floor(min(obs_vals) - 1)
    y_max = math.ceil(max(obs_vals) + 1)
    x_step = 500 / max(1, len(series) - 1)

    segments = []
    cur = []
    for idx, r in enumerate(series):
        if r["close"] in ("", None):
            if cur:
                segments.append(cur)
                cur = []
        else:
            x = 80 + idx * x_step
            y = 180 - ((float(r["close"]) - y_min) / max(1e-9, y_max - y_min)) * 120
            cur.append((round(x, 2), round(y, 2)))
    if cur:
        segments.append(cur)

    seg_svg = "".join(
        f'<polyline points="{" ".join(f"{x},{y}" for x, y in seg)}" fill="none" stroke="#f59e0b" stroke-width="2.5"/>'
        for seg in segments if len(seg) >= 2
    ) + "".join(
        # A price with a gap on both sides has no line, so it needs a dot.
        f'<circle cx="{seg[0][0]}" cy="{seg[0][1]}" r="3" fill="#f59e0b"/>'
        for seg in segments if len(seg) == 1
    )
    svg_text = (
        f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 640 220">'
        f'<title>{sym0} Close ({params["unit"]}) as of {params["as_of_date"]}</title>'
        f'<text x="20" y="28" font-size="13">{sym0} Close ({params["unit"]}) · as of {params["as_of_date"]} UTC</text>'
        f'<line x1="80" y1="180" x2="580" y2="180" stroke="#52525b"/>'
        f'<line x1="80" y1="60" x2="80" y2="180" stroke="#52525b"/>'
        f'{seg_svg}'
        f'<text x="330" y="206" text-anchor="middle" font-size="10">n={len(obs_vals)} observed · {len(series)-len(obs_vals)} missing · unit: {params["unit"]}</text>'
        f'</svg>\n'
    )
    (out_path / "chart.svg").write_text(svg_text, encoding="utf-8", newline="\n")

    # Write audit.json (note: canonical hash is over the sorted rows so shuffling raw order matches!)
    canonical_bytes = json.dumps(ordered, sort_keys=True, separators=(",", ":")).encode("utf-8")
    audit = {
        "as_of_date": params["as_of_date"],
        "unit": params["unit"],
        "params": params,
        "total_rows": len(ordered),
        "total_missing": total_missing,
        "canonical_data_sha256": hashlib.sha256(canonical_bytes).hexdigest(),
        "summary_sha256": hashlib.sha256(csv_text.encode("utf-8")).hexdigest(),
        "chart_sha256": hashlib.sha256(svg_text.encode("utf-8")).hexdigest(),
    }
    audit_text = json.dumps(audit, indent=2, sort_keys=True) + "\n"
    (out_path / "audit.json").write_text(audit_text, encoding="utf-8", newline="\n")
    return audit


def run_self_tests():
    frozen = [
        {"date": "2026-12-20", "symbol": "SIMA", "close": "100"},
        {"date": "2026-12-21", "symbol": "SIMA", "close": "102"},
        {"date": "2026-12-22", "symbol": "SIMA", "close": ""},      # missing gap!
        {"date": "2026-12-23", "symbol": "SIMA", "close": "104"},
        {"date": "2026-12-24", "symbol": "SIMA", "close": "106"},
        {"date": "2026-12-20", "symbol": "SIMB", "close": "50"},
        {"date": "2026-12-24", "symbol": "SIMB", "close": "52"},
    ]
    shuffled = [frozen[i] for i in [4, 1, 6, 0, 3, 5, 2]]

    with tempfile.TemporaryDirectory() as d1, tempfile.TemporaryDirectory() as d2:
        a1 = build_report(frozen, DEFAULT_PARAMS, d1)
        a2 = build_report(shuffled, DEFAULT_PARAMS, d2)

        # Byte-for-byte identical outputs regardless of raw row order!
        assert a1 == a2
        for fname in ["audit.json", "summary.csv", "chart.svg"]:
            assert (Path(d1) / fname).read_bytes() == (Path(d2) / fname).read_bytes()

        # Verify chart breaks line across the missing day (2 separate polyline segments!)
        svg = (Path(d1) / "chart.svg").read_text(encoding="utf-8")
        assert svg.count("<polyline") == 2, "missing day must break the SVG line into 2 segments"
        assert "SIM" in svg and "2026-12-24" in svg

    print("B09 repro_report.py PASS · shuffled rows produce byte-identical audit, table & gapped chart")
    print("summary_sha256:", a1["summary_sha256"][:16])


def worksheet():
    """The rows from the lab instructions."""
    rows = [
        {"date": d, "symbol": s, "close": c} for d, s, c in [
            ("2026-11-12", "LUMO", "28.20"), ("2026-11-09", "NOVA", "7.20"), ("2026-11-10", "LUMO", "31.60"),
            ("2026-11-16", "LUMO", "29.40"), ("2026-11-09", "LUMO", "31.00"), ("2026-11-11", "LUMO", ""),
            ("2026-11-16", "NOVA", "7.50"), ("2026-11-13", "LUMO", "28.60"),
        ]
    ]
    open_days = ["2026-11-09", "2026-11-10", "2026-11-11", "2026-11-12", "2026-11-13", "2026-11-16"]
    params = {**DEFAULT_PARAMS, "as_of_date": "2026-11-16"}
    with tempfile.TemporaryDirectory() as d:
        audit = build_report(rows, params, d)
        print("\nworksheet summary.csv")
        print((Path(d) / "summary.csv").read_text(encoding="utf-8").strip())
        chart = (Path(d) / "chart.svg").read_text(encoding="utf-8")
        print("rows", audit["total_rows"], "| blank prices", audit["total_missing"], "| pieces of line for LUMO", chart.count("<polyline"))
        for sym in ("LUMO", "NOVA"):
            priced = {r["date"] for r in rows if r["symbol"] == sym and r["close"]}
            print(sym, "open days without a price:", [x for x in open_days if x not in priced])
        same = build_report(rows[::-1], params, d) == audit
        print("same result with the rows reversed:", same)
        try:
            build_report(rows + [{"date": "2026-11-16", "symbol": "NOVA", "close": "7.90"}], params, d)
        except ValueError as err:
            print("with a second NOVA row:", err)


if __name__ == "__main__":
    run_self_tests()
    worksheet()
