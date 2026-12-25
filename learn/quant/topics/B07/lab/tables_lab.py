"""B07 reference lab: pandas table alignment, merge cardinality, and honest missingness.

Run:
    python learn/quant/topics/B07/lab/tables_lab.py
"""

import pandas as pd


def safe_enrich(prices, ref, key="symbol", *, allow_many_to_many=False):
    if allow_many_to_many:
        return pd.merge(prices, ref, on=key, how="left")
    merged = pd.merge(prices, ref, on=key, how="left", validate="many_to_one")
    assert len(merged) == len(prices), "left many_to_one join changed row count"
    return merged


def run_self_tests():
    prices = pd.DataFrame([
        {"date": "2026-12-21", "symbol": "AAPL", "close": 100.0},
        {"date": "2026-12-22", "symbol": "AAPL", "close": 102.0},
        {"date": "2026-12-21", "symbol": "MSFT", "close": 200.0},
    ])

    # Duplicate reference key for AAPL
    bad_ref = pd.DataFrame([
        {"symbol": "AAPL", "sector": "Tech"},
        {"symbol": "AAPL", "sector": "Consumer"},
        {"symbol": "MSFT", "sector": "Tech"},
    ])

    # 1. Unguarded merge silently multiplies AAPL's 2 rows into 4 (total 5 instead of 3!)
    unguarded = pd.merge(prices, bad_ref, on="symbol", how="left")
    assert len(unguarded) == 5, f"expected row multiplication to 5, got {len(unguarded)}"

    # 2. Guarded merge fails loudly with MergeError
    rejected = False
    try:
        safe_enrich(prices, bad_ref)
    except pd.errors.MergeError:
        rejected = True
    assert rejected, "expected MergeError on duplicate reference key"

    # 3. Clean reference table passes and preserves row count
    clean_ref = pd.DataFrame([
        {"symbol": "AAPL", "sector": "Tech"},
        {"symbol": "MSFT", "sector": "Tech"},
    ])
    enriched = safe_enrich(prices, clean_ref)
    assert len(enriched) == len(prices) == 3

    # 4. Pivot long -> wide preserves missing MSFT quote on 2026-12-22 as NaN (NOT 0!)
    wide = prices.pivot(index="date", columns="symbol", values="close")
    assert pd.isna(wide.loc["2026-12-22", "MSFT"])
    assert wide.loc["2026-12-22", "AAPL"] == 102.0

    # 5. Grouped returns prevent cross-symbol bleed and keep missing days NaN
    ordered = prices.sort_values(["symbol", "date"]).reset_index(drop=True)
    ordered["ret"] = ordered.groupby("symbol")["close"].pct_change(fill_method=None)
    assert pd.isna(ordered.loc[0, "ret"])  # AAPL day 1
    assert abs(ordered.loc[1, "ret"] - 0.02) < 1e-12  # AAPL day 2
    assert pd.isna(ordered.loc[2, "ret"])  # MSFT day 1 (NOT AAPL -> MSFT!)

    # 6. Duplicate (date, symbol) rejected loudly by pivot()
    dup_prices = pd.concat([prices, prices.iloc[[0]]], ignore_index=True)
    dup_caught = False
    try:
        dup_prices.pivot(index="date", columns="symbol", values="close")
    except ValueError:
        dup_caught = True
    assert dup_caught, "pivot() must reject duplicate (date, symbol)"

    print("B07 tables_lab.py PASS · row explosion caught, NaN preserved, grouped returns clean")


def worksheet():
    """The two tables from the lab instructions."""
    prices = pd.DataFrame(
        [("Mon", "OAKS", 20.0), ("Mon", "RIVR", 50.0),
         ("Tue", "OAKS", 19.0), ("Tue", "RIVR", 52.0),
         ("Wed", "DUNE", 8.0), ("Wed", "OAKS", 19.0),
         ("Thu", "DUNE", 8.4), ("Thu", "OAKS", 20.9), ("Thu", "RIVR", 53.0)],
        columns=["day", "symbol", "close"])
    days = ["Mon", "Tue", "Wed", "Thu"]
    pct = lambda frame: (100 * frame).round(2).to_string(na_rep="-")

    print("\nworksheet, wide table")
    wide = prices.pivot(index="day", columns="symbol", values="close").loc[days]
    print(wide.to_string(na_rep="-"))
    print("returns from the wide table, percent")
    print(pct(wide.pct_change(fill_method=None)))

    order = prices.assign(n=prices["day"].map(days.index)).sort_values(["symbol", "n"]).reset_index(drop=True)
    order["grouped"] = order.groupby("symbol")["close"].pct_change(fill_method=None)
    order["ungrouped"] = order["close"].pct_change(fill_method=None)
    print("returns from the long table, percent")
    shown = order[["symbol", "day", "close"]].assign(grouped=100 * order["grouped"], ungrouped=100 * order["ungrouped"])
    print(shown.round(2).to_string(index=False, na_rep="-"))

    ref = pd.DataFrame([("RIVR", "Water"), ("OAKS", "Timber"), ("OAKS", "Paper")], columns=["symbol", "sector"])
    joined = pd.merge(prices, ref, on="symbol", how="left")
    fixed = safe_enrich(prices, ref.drop_duplicates("symbol"))
    print("rows: prices", len(prices), "| merged", len(joined), "| after repair", len(fixed),
          "| without a sector", int(fixed["sector"].isna().sum()))
    print("returns after filling gaps with 0, percent")
    print(pct(wide.fillna(0).pct_change(fill_method=None)))


if __name__ == "__main__":
    run_self_tests()
    worksheet()
