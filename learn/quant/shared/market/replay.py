"""Replay the ten-session market: decide after each close, trade at the next open, book everything.

Run: python learn/quant/shared/market/replay.py
Uses only the standard library. All results below come from market.json.
"""
import json
from pathlib import Path

MARKET = json.loads((Path(__file__).parent / "market.json").read_text(encoding="utf-8"))


def close_known(m, stock, day, at_day, use_latest=False):
    """The close of `day` as it was known after the close of `at_day`. None if there is no row."""
    row = next((r for r in m["prices"][stock] if r["day"] == day), None)
    if row is None:
        return None
    price = row["close"]
    for c in m["corrections"]:
        if c["stock"] == stock and c["day"] == day and (use_latest or c["knownBeforeOpenOfDay"] <= at_day):
            price = c["close"]
    return price


def total_return(m, stock, first, last, use_latest=False):
    """Return of one share from close to close, with splits and dividends. None if a price is missing."""
    start, end = (close_known(m, stock, d, last, use_latest) for d in (first, last))
    if start is None or end is None:
        return None
    shares, cash = 1, 0
    for day in range(first + 1, last + 1):
        for s in m["splits"]:
            if s["stock"] == stock and s["day"] == day:
                shares *= s["newForOne"]
        for d in m["dividends"]:
            if d["stock"] == stock and d["exDay"] == day:
                cash += shares * d["perShare"]
    return (shares * end + cash) / start - 1


def is_listed(m, stock, day):
    return not any(d["stock"] == stock and day >= d["day"] for d in m["delistings"])


def replay(m, use_latest=False, count_repeats=False):
    """Returns the orders, one line of accounts per day, and notes."""
    stocks = list(m["prices"])
    cash, shares = m["startCash"], dict.fromkeys(stocks, 0)
    owed = []                       # money on its way: (pay day, amount)
    mark, orders, days, notes = {}, [], [], []
    booked = set()
    lookback, budget = m["rule"]["lookback"], m["rule"]["budget"]

    for day in range(1, len(m["sessions"]) + 1):
        # Before the open: splits, dividends, delistings, payments.
        for s in m["splits"]:
            if s["day"] == day:
                shares[s["stock"]] *= s["newForOne"]
                mark[s["stock"]] /= s["newForOne"]
        for d in m["dividends"]:
            if d["exDay"] == day and shares[d["stock"]]:
                owed.append((d["payDay"], shares[d["stock"]] * d["perShare"]))
        for d in m["delistings"]:
            if d["day"] == day:
                owed.append((d["payDay"], shares[d["stock"]] * d["payout"]))
                shares[d["stock"]] = 0
        cash += sum(a for pay, a in owed if pay == day)
        owed = [(pay, a) for pay, a in owed if pay != day]

        # At the open: fills for orders that were decided after the last close.
        for f in (f for f in m["fills"] if f["day"] == day and "id" in f):
            order = next((o for o in orders if o["trade_day"] == day and o["stock"] == f["stock"]), None)
            if order is None:
                continue
            if f["id"] in booked and not count_repeats:
                notes.append(f"day {day}: {f['id']} came again and was ignored")
                continue
            booked.add(f["id"])
            row = next(r for r in m["prices"][f["stock"]] if r["day"] == day)
            side = 1 if f["quantity"] > 0 else -1
            price = row["open"] + side * m["costs"]["halfSpread"]
            cash -= f["quantity"] * price + m["costs"]["feePerFill"]
            shares[f["stock"]] += f["quantity"]
            order["filled"] += f["quantity"]

        # After the close: value the account, then decide.
        for s in stocks:
            price = close_known(m, s, day, day, use_latest)
            if price is not None:
                mark[s] = price
            elif shares[s]:
                notes.append(f"day {day}: no price for {s}, valued at the last one")
        due = sum(a for _, a in owed)
        days.append(dict(day=day, cash=cash, owed=due, **shares,
                         wealth=cash + due + sum(shares[s] * mark[s] for s in stocks)))
        if day == len(m["sessions"]):
            break
        for s in stocks:
            if day <= lookback or not is_listed(m, s, day + 1):
                continue
            r = total_return(m, s, day - lookback, day, use_latest)
            if r is None:
                notes.append(f"day {day}: no signal for {s}, nothing changed")
            elif r > 0 and shares[s] == 0:
                size = int(budget // close_known(m, s, day, day, use_latest))
                orders.append(dict(decided=day, trade_day=day + 1, stock=s, quantity=size, filled=0))
            elif r <= 0 and shares[s] > 0:
                orders.append(dict(decided=day, trade_day=day + 1, stock=s, quantity=-shares[s], filled=0))
    return orders, days, notes


def main():
    orders, days, notes = replay(MARKET)
    for o in orders:
        print(f"decided day {o['decided']}, traded day {o['trade_day']}: {o['stock']} order {o['quantity']}, filled {o['filled']}")
    print("day      cash     owed  KITE  LARK    wealth")
    for d in days:
        print(f"{d['day']:>3} {d['cash']:>9.2f} {d['owed']:>8.2f} {d['KITE']:>5} {d['LARK']:>5} {d['wealth']:>9.2f}")
    print("\n".join(notes))

    hindsight = replay(MARKET, use_latest=True)[0]
    print("with the corrected price used too early, orders decided on days", [o["decided"] for o in hindsight])
    double = replay(MARKET, count_repeats=True)[1][-1]
    print(f"booking F3 twice: {double['KITE']} KITE, wealth {double['wealth']:.2f}")


if __name__ == "__main__":
    main()
