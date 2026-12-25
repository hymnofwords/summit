"""S02 lab: an old copy, a lost update, a silent broker and two owners of one account.

Standard library only. Run from the Summit folder:
    python learn/quant/topics/S02/lab/distributed_lab.py
"""

import sqlite3


class Ledger:
    """One account. It remembers the highest owner number it has seen and every order ID."""

    def __init__(self, cash):
        self.start, self.cash, self.owner, self.orders, self.history = cash, cash, 0, {}, []

    def register(self, number):
        if number < self.owner:
            return "refused"
        self.owner = number
        return f"owner {number}, cash {self.cash}"

    def order(self, number, order_id, cost):
        if number < self.owner:
            answer = "refused, old owner"
        elif order_id in self.orders:
            answer = "seen before, nothing changes" if self.orders[order_id] == cost else "refused, same ID with other content"
        elif cost > self.cash:
            answer = "refused, not enough cash"
        else:
            self.owner = number
            self.orders[order_id] = cost
            self.cash -= cost
            answer = "accepted"
        self.history.append((number, order_id, cost, answer))
        return answer


def recount(start, history):
    """Separate check: work out the cash from the list of answers only."""
    return start - sum(cost for _, _, cost, answer in history if answer == "accepted")


def two_owners():
    book = Ledger(5000)
    steps = [("order", 4, "K1", 1200), ("order", 4, "K2", 500), ("register", 5), ("order", 5, "K3", 900),
             ("order", 4, "K4", 300), ("order", 5, "K3", 900)]
    for step in steps:
        answer = book.register(step[1]) if step[0] == "register" else book.order(*step[1:])
        print(f"  {' '.join(map(str, step))}: {answer}")
    assert book.cash == recount(book.start, book.history) == 5000 - 1200 - 500 - 900
    print(f"  cash {book.cash}, orders {sorted(book.orders)}")


def lost_update():
    """Two workers read 800, then one takes 150 and the other adds 60."""
    endings = {}
    for last in ("take 150", "add 60"):
        results = {"take 150": 800 - 150, "add 60": 800 + 60}
        endings[last] = results[last]
    print("  both read first, last writer wins:", endings, "| right answer", 800 - 150 + 60)

    db = sqlite3.connect(":memory:")
    db.execute("CREATE TABLE account (id TEXT PRIMARY KEY, cash INTEGER, version INTEGER)")
    db.execute("INSERT INTO account VALUES ('A', 800, 1)")
    for change in (-150, 60):
        n = db.execute("UPDATE account SET cash = cash + ? WHERE id = 'A' AND cash + ? >= 0", (change, change)).rowcount
        assert n == 1
    print("  one instruction each:", db.execute("SELECT cash FROM account").fetchone()[0])
    refused = db.execute("UPDATE account SET cash = cash - 900 WHERE id = 'A' AND cash >= 900").rowcount
    print("  taking 900 changes", refused, "rows")

    # The version number: both read version 1, so the second write finds version 2 and changes nothing.
    db.execute("UPDATE account SET cash = 800, version = 1")
    write = "UPDATE account SET cash = ?, version = version + 1 WHERE id = 'A' AND version = ?"
    first, second = db.execute(write, (650, 1)).rowcount, db.execute(write, (860, 1)).rowcount
    cash, version = db.execute("SELECT cash, version FROM account").fetchone()
    retry = db.execute(write, (cash + 60, version)).rowcount
    assert (first, second, retry) == (1, 0, 1)
    print("  version check: second write changes 0 rows, after reading again the cash is", db.execute("SELECT cash FROM account").fetchone()[0])


def backlog(arriving, handled, seconds, after):
    """Messages waiting at the end of a burst, and the seconds needed to clear them. Checked second by second."""
    waiting = 0
    for _ in range(seconds):
        waiting += arriving - handled
    peak, clear = waiting, 0
    while waiting > 0:
        waiting += after - handled
        clear += 1
    assert peak == (arriving - handled) * seconds and clear == -(-peak // (handled - after))
    return peak, clear


def main():
    print("old copy: main record at change 81, copy at 78")
    print("  a decision that needs change 80 may use the copy:", 78 >= 80)
    print("  changes lost if the main machine dies now:", 81 - 78)
    print("lost update")
    lost_update()
    print("two owners")
    two_owners()
    print("busy key: 1,300 a second arrive, 800 are handled, for 20 seconds, then 300 a second arrive")
    print("  waiting at the end of the burst and seconds to clear:", backlog(1300, 800, 20, 300))
    print("S02 distributed_lab.py PASS")


if __name__ == "__main__":
    main()
