"""Pure-Python reference script for QT-A01 (What changes hands?).

Uses integer minor units (100 = 1.00) so there is zero floating-point drift.
Run: python learn/quant/topics/A01/lab/trade_ticket.py
"""


def run_partial_then_cancel(buyer_cash=10000, seller_units=2, limit_ticks=700, fill_qty=1, fill_price=700):
    buyer = {"cash": buyer_cash, "reserved": 0, "units": 0}
    seller = {"cash": 0, "units": seller_units}
    order = {"qty": 2, "filled": 0, "cancelled": 0, "remaining": 2, "limit": limit_ticks}
    seen_fills = set()

    def total():
        return buyer["cash"] + seller["cash"], buyer["units"] + seller["units"]

    def check(label):
        tc, tu = total()
        assert tc == buyer_cash and tu == seller_units, f"Conservation failed at {label}: {(tc, tu)}"
        assert order["filled"] + order["cancelled"] + order["remaining"] == order["qty"]

    # 1. Submit order (reserve buying power only; ownership does not move)
    buyer["reserved"] += order["qty"] * order["limit"]
    check("submit")

    # 2. Partial fill
    fill_id = "FIL-1"
    assert fill_id not in seen_fills and 0 < fill_qty <= order["remaining"]
    assert fill_price <= order["limit"]
    notional = fill_qty * fill_price
    buyer["reserved"] -= fill_qty * order["limit"]
    buyer["cash"] -= notional
    buyer["units"] += fill_qty
    seller["cash"] += notional
    seller["units"] -= fill_qty
    order["filled"] += fill_qty
    order["remaining"] -= fill_qty
    seen_fills.add(fill_id)
    check("partial_fill")

    # 3. Cancel confirmed for remaining shares
    cancelled = order["remaining"]
    buyer["reserved"] -= cancelled * order["limit"]
    order["cancelled"] += cancelled
    order["remaining"] = 0
    check("cancel_confirm")

    return {"buyer": buyer, "seller": seller, "order": order, "totals": total()}


if __name__ == "__main__":
    res = run_partial_then_cancel()
    assert res["buyer"] == {"cash": 9300, "reserved": 0, "units": 1}
    assert res["seller"] == {"cash": 700, "units": 1}
    assert res["totals"] == (10000, 2)
    print("A01 Python trace PASS:", res)
