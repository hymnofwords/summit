"""G08 lab: two engines and a hand ledger, with separate decision, fill and mark times.

Clock for every bar t:
    1. the market opens, and an order decided after close t-1 fills at open t
    2. the market closes, and wealth is marked at close t
    3. the rule sees closes up to t and decides the holding it wants next

Standard library only. Run from the Summit folder:
    python learn/quant/topics/G08/lab/dual_backtest.py
"""

from fractions import Fraction as F


def trend_targets(closes, size):
    """Up: own `size`. Down: short `size`. Unchanged, or no earlier close: hold nothing."""
    out = [0]
    for before, now in zip(closes, closes[1:]):
        out.append(size if now > before else -size if now < before else 0)
    return out


def vector_engine(opens, closes, targets, cash, fee):
    """Whole columns at once. No memory of cash, so it cannot refuse an order."""
    assert len(opens) == len(closes) == len(targets)
    n = len(closes)
    held = [0] + targets[:-1]          # owned after the open
    before = [0] + held[:-1]           # owned overnight, before the open
    last = [closes[0]] + closes[:-1]   # previous close
    wealth, out = cash, []
    for t in range(n):
        night = before[t] * (opens[t] - last[t])
        day = held[t] * (closes[t] - opens[t])
        wealth += night + day - fee * abs(held[t] - before[t])
        out.append((t, wealth))
    return out


def event_engine(bars, targets, cash, fee=0, order_fee=0, funding="borrow", fill_limit=None):
    """One event at a time, with a cash account.

    funding: "borrow" lets cash go negative, "reject" drops a buy it cannot pay for,
             "cap" buys as many whole shares as the cash allows.
    fill_limit: {bar: most shares that can fill at that open}.
    """
    position, log = 0, []
    for t, bar in enumerate(bars):
        position *= bar.get("split", 1)
        cash += position * bar.get("dividend", 0)
        order = 0
        if t > 0 and targets[t - 1] is not None:
            order = targets[t - 1] - position
        if order > 0 and funding != "borrow":
            affordable = max(0, (cash - order_fee) // (bar["open"] + fee))
            if order > affordable:
                order = 0 if funding == "reject" else int(affordable)
        if fill_limit and t in fill_limit:
            order = max(-fill_limit[t], min(fill_limit[t], order))
        if order:
            cash -= order * bar["open"] + fee * abs(order) + order_fee
            position += order
        log.append({"bar": t, "fill": order, "cash": cash, "position": position, "wealth": cash + position * bar["close"]})
    return log


def first_difference(a, b):
    """First row where two (bar, wealth) lists disagree. A missing row is a disagreement."""
    for k in range(max(len(a), len(b))):
        x, y = a[k] if k < len(a) else None, b[k] if k < len(b) else None
        if x != y:
            return {"row": k, "first": x, "second": y}
    return None


def wealth_rows(log):
    return [(r["bar"], r["wealth"]) for r in log]


def run(opens, closes, targets, cash, fee, **kw):
    bars = [{"open": o, "close": c} for o, c in zip(opens, closes)]
    return event_engine(bars, targets, cash, fee, **kw)


def show(title, log):
    print(title)
    for r in log:
        print(f"  day {r['bar']}: fill {r['fill']:+d}, position {r['position']:+d}, cash {float(r['cash']):.2f}, wealth {float(r['wealth']):.2f}")


def main():
    # Third witness: numbers worked out by hand, not by either engine.
    # Close 99, close 100, buy at 110, close 111: the gain is 1. Opening at 95 instead: 16.
    for next_open, gain in ((110, 1), (95, 16)):
        opens, closes, targets = [99, 100, next_open], [99, 100, 111], [0, 1, 0]
        log = run(opens, closes, targets, 1000, 0)
        assert log[-1]["wealth"] == 1000 + gain
        assert first_difference(vector_engine(opens, closes, targets, 1000, 0), wealth_rows(log)) is None

    # Reference tape: buy 4 at 100, two-for-one split, dividend 0.25, sell 8 at 49, fee 1 per order.
    tape = [{"open": 99, "close": 99}, {"open": 100, "close": 102},
            {"open": 51, "close": 50, "split": 2, "dividend": F(1, 4)}, {"open": 49, "close": 49}]
    log = event_engine(tape, [4, None, 0, None], 1000, order_fee=1)
    assert [r["wealth"] for r in log] == [1000, 1007, 1001, 992]
    # Only half the sale fills: the other 4 shares stay in the account at their market price.
    half = event_engine(tape, [4, None, 0, None], 1000, order_fee=1, fill_limit={3: 4})
    assert half[-1]["position"] == 4 and half[-1]["wealth"] == 992

    # The lab data.
    opens, closes = [50, 51, 53, 52, 48, 52], [50, 52, 52, 49, 51, 50]
    targets, fee = trend_targets(closes, 10), F(1, 10)
    print("targets after each close:", targets)
    trend = run(opens, closes, targets, 1000, fee)
    show("trend rule", trend)
    vec = vector_engine(opens, closes, targets, 1000, fee)
    assert first_difference(vec, wealth_rows(trend)) is None
    hold = run(opens, closes, [10] * 6, 1000, fee)
    assert first_difference(vector_engine(opens, closes, [10] * 6, 1000, fee), wealth_rows(hold)) is None
    print("always hold 10: final wealth", float(hold[-1]["wealth"]))

    # A disclosed fiction: filling at the same close the rule needed. Not a result anyone could trade.
    same_close = vector_engine([closes[0]] + closes[:-1], closes, targets, 1000, fee)
    print("same rule, filled at the close it was decided on:", float(same_close[-1][1]))

    # Checks that need no known answer.
    assert all(w == 1000 for _, w in vector_engine(opens, closes, [0] * 6, 1000, fee))
    free = vector_engine(opens, closes, targets, 1000, 0)
    mirror = vector_engine(opens, closes, [-x for x in targets], 1000, 0)
    assert all((a - 1000) == -(b - 1000) for (_, a), (_, b) in zip(free, mirror))
    later = closes[:-1] + [500]
    assert trend_targets(later, 10)[:-1] == targets[:-1], "a future price changed an earlier order"

    # Faults.
    peek = vector_engine(opens, closes, targets[1:] + [0], 1000, fee)
    print("target used one day early, first difference:", first_difference(peek, wealth_rows(trend))["row"])
    assert first_difference([(0, 1), (1, 2)], [(0, 1)]) == {"row": 1, "first": (1, 2), "second": None}

    # Not enough money, then a sale that only partly fills.
    for policy in ("reject", "cap", "borrow"):
        r = run([30, 31], [30, 33], [10, 0], 200, fee, funding=policy)[-1]
        print(f"200 cash, wants 10 at 31, {policy}: position {r['position']}, cash {float(r['cash']):.2f}, wealth {float(r['wealth']):.2f}")
    print("G08 dual_backtest.py PASS")


if __name__ == "__main__":
    main()
