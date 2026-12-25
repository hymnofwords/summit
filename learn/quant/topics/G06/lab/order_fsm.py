"""G06 lab: buy orders with reserved cash, late fills, repeated messages and conflicts.

Standard library only. Run from the Summit folder:
    python learn/quant/topics/G06/lab/order_fsm.py
"""


class Stop(Exception):
    """Something disagrees with our records. A person must look before trading goes on."""


class OrderBook:
    def __init__(self, cash):
        self.cash, self.shares = cash, 0
        self.orders, self.booked = {}, {}

    @property
    def reserved(self):
        return sum(o["working"] * o["limit"] for o in self.orders.values())

    @property
    def free(self):
        return self.cash - self.reserved

    def send(self, order_id, qty, limit):
        if order_id in self.orders:
            raise Stop(f"order ID {order_id} was used before")
        if qty <= 0 or limit <= 0 or qty * limit > self.free:
            return "refused by our own checks"
        self.orders[order_id] = dict(qty=qty, limit=limit, filled=0, cancelled=0, working=qty, state="sent")
        return "sent"

    def accepted(self, order_id):
        o = self.orders[order_id]
        if o["state"] == "sent":
            o["state"] = "live"

    def rejected(self, order_id):
        o = self.orders[order_id]
        if o["filled"]:
            raise Stop("rejected after a fill")
        o.update(state="rejected", cancelled=o["working"], working=0)

    def ask_cancel(self, order_id):
        self.orders[order_id]["state"] = "cancel sent"  # nothing is released here

    def fill(self, exec_id, order_id, qty, price):
        report = (order_id, qty, price)
        if exec_id in self.booked:
            if self.booked[exec_id] == report:
                return "repeat, ignored"
            raise Stop(f"{exec_id} came back with different details")
        o = self.orders[order_id]
        if qty > o["working"] or price > o["limit"]:
            raise Stop("fill does not fit the order")
        self.booked[exec_id] = report
        self.cash -= qty * price
        self.shares += qty
        o["filled"] += qty
        o["working"] -= qty
        self._close_if_done(o)
        return "booked"

    def cancel_confirmed(self, order_id, qty):
        """The exchange says how many shares it removed. We never assume it was the rest."""
        o = self.orders[order_id]
        if qty > o["working"]:
            raise Stop("more cancelled than we had working")
        o["cancelled"] += qty
        o["working"] -= qty
        self._close_if_done(o)

    def _close_if_done(self, o):
        assert o["filled"] + o["cancelled"] + o["working"] == o["qty"]
        if o["working"] == 0:
            o["state"] = "cancelled" if o["cancelled"] else "filled"
        elif o["state"] != "cancel sent":
            o["state"] = "live"


def slow_cash(start, fills):
    """Separate check: one line per execution ID, straight from the messages."""
    unique = {e: (q, p) for e, q, p in fills}
    return start - sum(q * p for q, p in unique.values()), sum(q for q, _ in unique.values())


def main():
    b = OrderBook(2000)
    line = lambda what: print(f"{what:<48} cash {b.cash:>5}  reserved {b.reserved:>5}  free {b.free:>5}  shares {b.shares}")
    line("start")
    b.send("P", 12, 60); line("send P: buy 12 at 60")
    b.send("Q", 20, 55); line("send Q: buy 20 at 55")
    r = b.send("R", 5, 40); line(f"R: buy 5 at 40, {r}")
    b.accepted("P"); line("P accepted; Q silent")
    b.fill("x1", "P", 5, 59); line("x1: P fills 5 at 59")
    b.ask_cancel("P"); line("ask to cancel P")
    r = b.send("R", 5, 40); line(f"R again, {r}")
    r = b.fill("x1", "P", 5, 59); line(f"x1 again, {r}")
    b.fill("x2", "P", 3, 60); line("x2: P fills 3 at 60")
    b.cancel_confirmed("P", 4); line("exchange cancels 4 of P")
    r = b.send("R", 5, 40); line(f"R again, {r}")
    try:
        b.fill("x2", "P", 4, 60)
        raise AssertionError("a conflict must stop the system")
    except Stop as e:
        line(f"STOP: {e}")
    b.rejected("Q"); line("Q was rejected, we asked")
    assert (b.cash, b.shares) == slow_cash(2000, [("x1", 5, 59), ("x1", 5, 59), ("x2", 3, 60)])
    p = b.orders["P"]
    assert (p["filled"], p["cancelled"], p["working"]) == (8, 4, 0)

    # The cancel confirmation overtakes a fill.
    c = OrderBook(1000)
    c.send("S", 9, 30); c.accepted("S")
    c.fill("y1", "S", 3, 30); c.ask_cancel("S")
    c.cancel_confirmed("S", 4)
    assert c.orders["S"]["working"] == 2 and c.reserved == 60, "two shares are not explained yet"
    c.fill("y2", "S", 2, 29)
    assert c.orders["S"]["state"] == "cancelled" and c.reserved == 0 and c.cash == 1000 - 90 - 58
    print("late fill after a cancel confirmation: booked, nothing left over")
    print("G06 order_fsm.py PASS")


if __name__ == "__main__":
    main()
