"""S04 lab: check orders before they go out, survive a bad morning, and resume only when the books match.

Whole cents, standard library only. Run from the Summit folder:
    python learn/quant/topics/S04/lab/paper_oms_lab.py
"""

LIMITS = {"order": 9_000_00, "gross": 20_000_00, "net": 15_000_00, "leverage": 0.6, "age": 1.0, "day_loss": 1_000_00}
WORKING = ("open", "cancel sent")


class PaperBook:
    def __init__(self, cash, limits=LIMITS):
        self.start, self.cash, self.limits = cash, cash, limits
        self.shares, self.orders, self.fills = {}, {}, {}
        self.halted, self.problems, self.events = False, [], []

    # What could happen if every waiting buy filled and no sell did, and the other way round.
    def reach(self, name):
        waiting = [o for o in self.orders.values() if o["name"] == name and o["state"] in WORKING]
        buys = sum(o["left"] for o in waiting if o["side"] == 1)
        sells = sum(o["left"] for o in waiting if o["side"] == -1)
        held = self.shares.get(name, 0)
        return held + buys, held - sells

    def reserved(self):
        return sum(o["left"] * o["limit"] for o in self.orders.values() if o["side"] == 1 and o["state"] in WORKING)

    def wealth(self, price):
        return self.cash + sum(q * price[n] for n, q in self.shares.items())

    def failed_checks(self, name, side, qty, limit, price, age):
        """Return the name of every check that fails. An empty list means the order may go out."""
        held = self.shares.get(name, 0)
        after = {n: self.reach(n) for n in set(self.shares) | {o["name"] for o in self.orders.values()} | {name}}
        # An order only reduces if, with everything waiting in the same direction, the position cannot pass zero.
        end = (after[name][0] if side == 1 else after[name][1]) + side * qty
        reduces = held * side < 0 and end * held >= 0
        hi, lo = after[name]
        after[name] = (hi + qty, lo) if side == 1 else (hi, lo - qty)
        gross = sum(max(abs(h), abs(l)) * price[n] for n, (h, l) in after.items())
        net = max(sum(h * price[n] for n, (h, _) in after.items()), -sum(l * price[n] for n, (_, l) in after.items()))
        wealth = self.wealth(price)
        tests = {
            "halted": self.halted,
            "order size": qty * limit > self.limits["order"],
            "gross": gross > self.limits["gross"] and not reduces,
            "net": net > self.limits["net"] and not reduces,
            "leverage": gross > self.limits["leverage"] * wealth and not reduces,
            "cash": side == 1 and qty * limit > self.cash - self.reserved(),
            "old price": age > self.limits["age"],
            "day loss": self.start - wealth > self.limits["day_loss"] and not reduces,
        }
        self.last = {"gross": gross, "net": net}
        return [k for k, bad in tests.items() if bad]

    def send(self, order_id, name, side, qty, limit, price, age=0.1):
        failed = self.failed_checks(name, side, qty, limit, price, age)
        if not failed:
            self.orders[order_id] = {"name": name, "side": side, "left": qty, "limit": limit, "state": "open"}
        return failed

    def fill(self, fill_id, order_id, qty, price):
        content = (order_id, qty, price)
        if fill_id in self.fills:
            if self.fills[fill_id] != content:
                self.halt(f"fill {fill_id} came twice with different content")
                return "conflict"
            return "seen before"
        order = self.orders[order_id]
        self.fills[fill_id] = content
        order["left"] -= qty
        if order["left"] == 0:
            order["state"] = "filled"
        self.cash -= order["side"] * qty * price
        self.shares[order["name"]] = self.shares.get(order["name"], 0) + order["side"] * qty
        return "booked"

    def halt(self, reason):
        self.halted = True
        self.problems.append(reason)
        for o in self.orders.values():
            if o["state"] == "open":
                o["state"] = "cancel sent"

    def open_orders(self):
        return {i: o["left"] for i, o in self.orders.items() if o["state"] in WORKING}

    def try_resume(self, broker, age, person_agrees):
        """The gate. Everything must match, no cancel may be unanswered, and a named person has to agree."""
        mine = {"cash": self.cash, "shares": {n: q for n, q in self.shares.items() if q}, "open": self.open_orders()}
        wrong = [k for k in mine if mine[k] != broker[k]]
        if any(o["state"] == "cancel sent" for o in self.orders.values()):
            wrong.append("cancel not answered")
        if age > self.limits["age"]:
            wrong.append("old price")
        if not person_agrees:
            wrong.append("nobody has agreed")
        self.halted = bool(wrong)
        return wrong


def recount(start, orders, fills):
    """Separate check: cash and shares from the list of fills alone."""
    cash, shares = start, {}
    for order_id, qty, price in fills.values():
        o = orders[order_id]
        cash -= o["side"] * qty * price
        shares[o["name"]] = shares.get(o["name"], 0) + o["side"] * qty
    return cash, shares


def main():
    price = {"X": 5000, "Y": 8000, "Z": 2000}
    b = PaperBook(30_000_00)

    def ask(label, *order, **kw):
        failed = b.send(*order, price, **kw)
        print(f"  {label}: {'sent' if not failed else 'refused, ' + ' + '.join(failed)}"
              f" (gross {b.last['gross'] / 100:,.0f}, net {b.last['net'] / 100:,.0f})")

    print("part 1: the checks")
    ask("1 buy 150 X", "1", "X", 1, 150, 5000)
    assert b.fill("E1", "1", 100, 5000) == "booked"
    ask("2 sell 100 Y", "2", "Y", -1, 100, 8000)
    ask("3 buy 100 Z, price 2 seconds old", "3", "Z", 1, 100, 2000, age=2.0)
    ask("4 buy 200 Z", "4", "Z", 1, 200, 2000)
    ask("5 buy 500 Z", "5", "Z", 1, 500, 2000)
    print(f"  cash {b.cash / 100:,.0f}, reserved {b.reserved() / 100:,.0f}, free {(b.cash - b.reserved()) / 100:,.0f}")

    print("part 2: the bad morning")
    b.orders["2"]["state"] = "rejected"
    b.halt("hedge order 2 rejected, X is not hedged")
    ask("6 buy 10 X", "6", "X", 1, 10, 5000)
    print("  fill while the cancel is on its way:", b.fill("E2", "1", 30, 4990), "| reserved", b.reserved() / 100)
    # Restart: a new book is made from the saved orders and fills, then the broker repeats E2.
    fresh = PaperBook(30_000_00)
    fresh.orders, fresh.fills = b.orders, dict(b.fills)
    fresh.cash, fresh.shares = recount(30_000_00, b.orders, b.fills)
    fresh.halted, fresh.problems = True, b.problems
    assert (fresh.cash, fresh.shares) == (b.cash, b.shares)
    print("  after the restart E2 comes again:", fresh.fill("E2", "1", 30, 4990))
    print(f"  cash {fresh.cash / 100:,.2f}, shares {fresh.shares}, open {fresh.open_orders()}")

    print("part 3: may we resume?")
    broker = {"cash": 23_503_00, "shares": {"X": 130}, "open": {"1": 20}}
    print("  first try:", fresh.try_resume(broker, 0.2, True))
    fresh.orders["1"]["state"] = "cancelled"
    broker["open"] = {}
    print("  cancel confirmed, nobody asked:", fresh.try_resume(broker, 0.2, False))
    print("  cancel confirmed, a person agrees:", fresh.try_resume(broker, 0.2, True) or "resumed")

    print("part 4: a falling price")
    price["X"] = 4200
    print(f"  wealth {fresh.wealth(price) / 100:,.2f}, loss today {(fresh.start - fresh.wealth(price)) / 100:,.2f}")
    print("  buy 10 X:", fresh.send("7", "X", 1, 10, 4200, price) or "sent")
    print("  sell 200 X:", fresh.send("8", "X", -1, 200, 4200, price) or "sent")
    print("  sell 130 X:", fresh.send("9", "X", -1, 130, 4200, price) or "sent")
    print("  sell 130 X again:", fresh.send("10", "X", -1, 130, 4200, price) or "sent")

    # Checks that only appear with other numbers: cash, and waiting buys and sells that must not cancel each other out.
    small = PaperBook(5_000_00, {**LIMITS, "leverage": 5})
    assert small.send("a", "Z", 1, 160, 2000, price) == []
    assert small.send("b", "Z", 1, 100, 2000, price) == ["cash"]
    both = PaperBook(100_000_00, {**LIMITS, "gross": 10_000_00})
    assert both.send("a", "Z", 1, 400, 2000, price) == [] and both.send("b", "Z", -1, 400, 2000, price) == []
    assert "gross" in both.send("c", "Z", 1, 200, 2000, price)
    assert both.reach("Z") == (400, -400)
    print("S04 paper_oms_lab.py PASS")


if __name__ == "__main__":
    main()
