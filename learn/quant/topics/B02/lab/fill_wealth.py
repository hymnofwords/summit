"""B02 reference lab: guarded signed fill cost, running wealth, and independent edge-case tests.

Run:
    python learn/quant/topics/B02/lab/fill_wealth.py
"""


def _require_int(value, name, *, allow_zero=False):
    if isinstance(value, bool) or not isinstance(value, int):
        raise ValueError(f"{name} must be an integer, got {value!r}")
    if allow_zero:
        if value < 0:
            raise ValueError(f"{name} must be >= 0, got {value}")
    else:
        if value <= 0:
            raise ValueError(f"{name} must be > 0, got {value}")
    return value


def signed_fill_cost(side, qty, price_ticks, fee_ticks=0):
    """Return (cash_delta_ticks, qty_delta) for one validated fill."""
    q = _require_int(qty, "qty", allow_zero=False)
    p = _require_int(price_ticks, "price_ticks", allow_zero=False)
    f = _require_int(fee_ticks, "fee_ticks", allow_zero=True)

    notional = q * p
    if side == "BUY":
        return -(notional + f), q
    if side == "SELL":
        return notional - f, -q
    raise ValueError(f"invalid side: {side!r} (expected 'BUY' or 'SELL')")


def simple_return(start_wealth, end_wealth):
    """Return fractional change (end - start) / start; refuses non-positive start."""
    if start_wealth is None or end_wealth is None:
        raise ValueError("missing wealth value")
    if isinstance(start_wealth, bool) or isinstance(end_wealth, bool):
        raise ValueError("wealth values must be numeric, not bool")
    if start_wealth <= 0:
        raise ValueError(f"cannot compute return from non-positive start: {start_wealth}")
    return (end_wealth - start_wealth) / start_wealth


def run_wealth_ledger(starting_cash_ticks, fills, initial_mark_ticks=0):
    """Apply validated fills sequentially and record running wealth with invariant checks."""
    cash = _require_int(starting_cash_ticks, "starting_cash_ticks", allow_zero=True)
    mark = _require_int(initial_mark_ticks, "initial_mark_ticks", allow_zero=True)
    qty = 0
    history = [{"step": 0, "cash": cash, "qty": qty, "mark": mark, "wealth": cash, "step_return": None}]

    for idx, fill in enumerate(fills, start=1):
        prev_wealth = history[-1]["wealth"]
        prev_qty = qty
        prev_mark = mark

        cash_delta, qty_delta = signed_fill_cost(
            side=fill["side"],
            qty=fill["qty"],
            price_ticks=fill["price_ticks"],
            fee_ticks=fill.get("fee_ticks", 0),
        )
        fee = fill.get("fee_ticks", 0)
        price = fill["price_ticks"]

        cash += cash_delta
        qty += qty_delta
        mark = price
        wealth = cash + qty * mark

        # Invariant: change in wealth equals re-mark of the prior position minus the fee
        assert wealth - prev_wealth == prev_qty * (mark - prev_mark) - fee

        step_ret = simple_return(prev_wealth, wealth) if prev_wealth > 0 else None
        history.append({
            "step": idx,
            "cash": cash,
            "qty": qty,
            "mark": mark,
            "wealth": wealth,
            "step_return": step_ret,
        })

    return history


def assert_raises(exc_type, fn, *args, match=None, **kwargs):
    try:
        fn(*args, **kwargs)
    except exc_type as err:
        if match is not None and match not in str(err):
            raise AssertionError(f"Expected {match!r} in {str(err)!r}")
        return
    raise AssertionError(f"Expected {exc_type.__name__} from {fn.__name__}{args!r}")


def run_self_tests():
    # 1. Signed fill cost hand-checked values
    assert signed_fill_cost("BUY", 2, 700, 100) == (-1500, 2)
    assert signed_fill_cost("SELL", 2, 700, 100) == (1300, -2)
    # Round-trip at identical price loses exactly both fees
    b_cash, b_qty = signed_fill_cost("BUY", 2, 700, 100)
    s_cash, s_qty = signed_fill_cost("SELL", 2, 700, 100)
    assert (b_cash + s_cash, b_qty + s_qty) == (-200, 0)

    # 2. Empty input returns baseline snapshot cleanly
    empty = run_wealth_ledger(10000, [])
    assert len(empty) == 1
    assert empty[0] == {"step": 0, "cash": 10000, "qty": 0, "mark": 0, "wealth": 10000, "step_return": None}

    # 3. Invalid sides, zero quantity, missing price, negative fee, bool — each distinguishable
    assert_raises(ValueError, signed_fill_cost, "BYU", 1, 700, 0, match="invalid side")
    assert_raises(ValueError, signed_fill_cost, "buy", 1, 700, 0, match="invalid side")
    assert_raises(ValueError, signed_fill_cost, "", 1, 700, 0, match="invalid side")
    assert_raises(ValueError, signed_fill_cost, "BUY", 0, 700, 0, match="qty must be > 0")
    assert_raises(ValueError, signed_fill_cost, "BUY", -3, 700, 0, match="qty must be > 0")
    assert_raises(ValueError, signed_fill_cost, "BUY", 1, None, 0, match="price_ticks must be an integer")
    assert_raises(ValueError, signed_fill_cost, "BUY", 1, 0, 0, match="price_ticks must be > 0")
    assert_raises(ValueError, signed_fill_cost, "BUY", 1, 700, -10, match="fee_ticks must be >= 0")
    assert_raises(ValueError, signed_fill_cost, "BUY", True, 700, 0, match="qty must be an integer")

    # 4. No silent division by zero or missing values
    assert_raises(ValueError, simple_return, 0, 100)
    assert_raises(ValueError, simple_return, -50, 100)
    assert_raises(ValueError, simple_return, None, 100)

    # 5. Repeated prices with zero fee leave wealth unchanged (0.0 step return)
    rep = run_wealth_ledger(10000, [
        {"side": "BUY", "qty": 1, "price_ticks": 700, "fee_ticks": 0},
        {"side": "BUY", "qty": 1, "price_ticks": 700, "fee_ticks": 0},
        {"side": "SELL", "qty": 1, "price_ticks": 700, "fee_ticks": 0},
    ], initial_mark_ticks=700)
    assert [row["wealth"] for row in rep] == [10000, 10000, 10000, 10000]
    assert [row["step_return"] for row in rep[1:]] == [0.0, 0.0, 0.0]

    # 6. Multi-fill run compared against A03 chained compounding
    fills = [
        {"side": "BUY", "qty": 2, "price_ticks": 700, "fee_ticks": 100},
        {"side": "SELL", "qty": 1, "price_ticks": 900, "fee_ticks": 100},
    ]
    hist = run_wealth_ledger(10000, fills, initial_mark_ticks=700)
    assert [r["cash"] for r in hist] == [10000, 8500, 9300]
    assert [r["qty"] for r in hist] == [0, 2, 1]
    assert [r["wealth"] for r in hist] == [10000, 9900, 10200]

    chained = 1.0
    for row in hist[1:]:
        chained *= 1.0 + row["step_return"]
    direct = simple_return(hist[0]["wealth"], hist[-1]["wealth"])
    assert abs((chained - 1.0) - direct) < 1e-12
    assert abs(direct - 0.02) < 1e-12

    print("B02 fill_wealth.py PASS · all invariants and edge cases verified")
    print("final:", hist[-1])


def worksheet():
    """The small batch from the lab instructions, in hundredths (2500 = 25.00)."""
    rows = [
        ("BUY", 4, 2500, 150),
        ("SELL", 1, 2700, 150),
        ("buy", 2, 2600, 150),
        ("BUY", 2, None, 150),
        ("BUY", 1, 2400, 0),
        ("SELL", 2, 2400, 150),
    ]
    good = []
    print("\nworksheet batch, start cash 500.00")
    for number, (side, qty, price, fee) in enumerate(rows, start=1):
        try:
            signed_fill_cost(side, qty, price, fee)
        except ValueError as err:
            print(f"  row {number} rejected: {err}")
        else:
            good.append({"side": side, "qty": qty, "price_ticks": price, "fee_ticks": fee})
    ledger = run_wealth_ledger(50000, good, initial_mark_ticks=2500)
    for r in ledger[1:]:
        print(f"  cash {r['cash']/100:.2f}  shares {r['qty']}  mark {r['mark']/100:.2f}"
              f"  wealth {r['wealth']/100:.2f}  return {100*r['step_return']:+.3f}%")
    whole = 100 * simple_return(ledger[0]["wealth"], ledger[-1]["wealth"])
    print(f"  whole batch {whole:+.3f}%")

    # The failure case: a bare else turns row 3 into a sale.
    after_two = ledger[2]
    cash = after_two["cash"] + 2 * 2600 - 150
    shares = after_two["qty"] - 2
    print(f"  bare else on row 3: cash {cash/100:.2f}  shares {shares}  wealth {(cash + shares*2600)/100:.2f}")


if __name__ == "__main__":
    run_self_tests()
    worksheet()
