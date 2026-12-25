"""G04 lab: clean a small tape, sign the trades, build bars three ways and check nothing is lost.

Prices are whole cents. Standard library only. Run from the Summit folder:
    python learn/quant/topics/G04/lab/tape_bars.py
"""

import random

# (message, minute received, kind, details)
LAB_TAPE = [
    (1, 0, "quote", dict(bid=8000, bid_size=200, ask=8008, ask_size=600)),
    (2, 0, "trade", dict(price=8008, qty=50)),
    (3, 0, "trade", dict(price=8000, qty=150)),
    (4, 1, "trade", dict(price=8000, qty=100)),
    (5, 1, "quote", dict(bid=8010, bid_size=100, ask=8006, ask_size=100)),
    (6, 1, "trade", dict(price=7980, qty=300, late=True)),
    (8, 3, "quote", dict(bid=8004, bid_size=300, ask=8008, ask_size=100)),
    (9, 3, "trade", dict(price=8008, qty=250)),
    (10, 3, "trade", dict(price=8004, qty=100)),
    (11, 3, "cancel", dict(message=4)),
]
LESSON_TAPE = [
    (1, 0, "quote", dict(bid=5000, bid_size=300, ask=5004, ask_size=100)),
    (2, 0, "trade", dict(price=5004, qty=100)),
    (3, 0, "trade", dict(price=5000, qty=200)),
    (4, 1, "quote", dict(bid=5006, bid_size=100, ask=5002, ask_size=100)),
    (5, 1, "trade", dict(price=5004, qty=100)),
    (6, 1, "trade", dict(price=4990, qty=400, late=True)),
    (7, 3, "quote", dict(bid=5006, bid_size=200, ask=5010, ask_size=600)),
    (8, 3, "trade", dict(price=5010, qty=300)),
    (9, 3, "trade", dict(price=5006, qty=100)),
    (10, 3, "trade", dict(price=5010, qty=200)),
    (11, 3, "cancel", dict(message=9)),
]


def mid_and_micro(q):
    if q["bid"] >= q["ask"]:
        return None
    total = q["bid_size"] + q["ask_size"]
    return (q["bid"] + q["ask"]) / 2, (q["bid"] * q["ask_size"] + q["ask"] * q["bid_size"]) / total


def missing_messages(tape):
    seen = [m[0] for m in tape]
    return sorted(set(range(seen[0], seen[-1] + 1)) - set(seen))


def clean(tape):
    """Usable trades with a sign from the last good quote. Late and cancelled trades are set aside."""
    cancelled = {m[3]["message"] for m in tape if m[2] == "cancel"}
    good, aside, last_mid, last_price = [], [], None, None
    for number, minute, kind, d in tape:
        if kind == "quote" and mid_and_micro(d):
            last_mid = mid_and_micro(d)[0]
        if kind != "trade":
            continue
        if number in cancelled or d.get("late"):
            aside.append(number)
            continue
        compare = d["price"] - last_mid if last_mid is not None else 0
        if compare == 0 and last_price is not None:
            compare = d["price"] - last_price
        good.append(dict(message=number, minute=minute, price=d["price"], qty=d["qty"], sign=(compare > 0) - (compare < 0)))
        last_price = d["price"]
    return good, aside


def bar(trades):
    p = [t["price"] for t in trades]
    return dict(open=p[0], high=max(p), low=min(p), close=p[-1], volume=sum(t["qty"] for t in trades),
                value=sum(t["qty"] * t["price"] for t in trades), messages=[t["message"] for t in trades])


def time_bars(trades, minutes):
    out = []
    for m in range(minutes):
        inside = [t for t in trades if t["minute"] == m]
        out.append((m, bar(inside) if inside else None))
    return out


def volume_bars(trades, target):
    """Close a bar at the first trade that reaches the target. Trades are never split."""
    done, open_bar = [], []
    for t in trades:
        open_bar.append(t)
        if sum(x["qty"] for x in open_bar) >= target:
            done.append(bar(open_bar))
            open_bar = []
    return done, bar(open_bar) if open_bar else None


def flow_counts(signs):
    buys, sells = signs.count(1), signs.count(-1)
    longest = current = 0
    previous = None
    for s in signs:
        current = current + 1 if s == previous else 1
        longest, previous = max(longest, current), s
    return dict(net=buys - sells, larger_side=max(buys, sells), longest_streak=longest)


def bounce_correlation(n=20000, seed=4):
    """The true price never moves. Each trade lands on the bid or the ask at random."""
    rng = random.Random(seed)
    price = [rng.choice((5000, 5010)) for _ in range(n)]
    change = [b - a for a, b in zip(price, price[1:])]
    m = sum(change) / len(change)
    top = sum((a - m) * (b - m) for a, b in zip(change, change[1:]))
    return top / sum((a - m) ** 2 for a in change)


def money(cents):
    return f"{cents / 100:.2f}"


def report(tape, target):
    print("missing messages:", missing_messages(tape) or "none")
    for number, _, kind, d in tape:
        if kind == "quote":
            r = mid_and_micro(d)
            print(f"message {number}:", "crossed, not used" if r is None else f"mid {money(r[0])}, microprice {money(r[1])}")

    trades, aside = clean(tape)
    print("trades set aside:", aside, "| signs:", {t["message"]: t["sign"] for t in trades})
    volume, value = sum(t["qty"] for t in trades), sum(t["qty"] * t["price"] for t in trades)
    print("shares", volume, "money", money(value))

    minute = time_bars(trades, 4)
    for m, b in minute:
        print(f"  minute {m}:", "no trades" if b is None else f"open {money(b['open'])} high {money(b['high'])} low {money(b['low'])} close {money(b['close'])} shares {b['volume']}")
    done, tail = volume_bars(trades, target)
    print(f"{target}-share bars:", [(b["messages"], b["volume"]) for b in done], "unfinished:", (tail["messages"], tail["volume"]))
    for group in ([b for _, b in minute if b], done + [tail]):
        assert sum(b["volume"] for b in group) == volume and sum(b["value"] for b in group) == value
    print("flow:", flow_counts([t["sign"] for t in trades]))


def main():
    print("THE LAB TAPE")
    report(LAB_TAPE, 200)
    print("THE LESSON TAPE")
    report(LESSON_TAPE, 300)
    assert flow_counts([1, -1, 1, -1, 1]) == dict(net=1, larger_side=3, longest_streak=1)

    # Two different stories, one bar.
    as_trades = lambda prices: [dict(price=p, qty=1, message=0) for p in prices]
    assert bar(as_trades([5000, 5050, 4950, 5010])) == bar(as_trades([5000, 4950, 5050, 5010]))
    print(f"link between one price change and the next when nothing moves: {bounce_correlation():.2f}")
    print("G04 tape_bars.py PASS")


if __name__ == "__main__":
    main()
