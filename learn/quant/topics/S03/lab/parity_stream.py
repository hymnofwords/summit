"""S03 lab: the same log added up at night and as it arrives, with a crash in the middle.

Standard library only. Run from the Summit folder:
    python learn/quant/topics/S03/lab/parity_stream.py
"""

LOG = [
    ("F1", "BUY", 10, 5000, 100),
    ("F2", "BUY", 5, 5200, 100),
    ("F2", "BUY", 5, 5200, 100),   # the broker sent it twice
    ("F3", "SELL", 8, 5150, 100),
    ("F4", "SELL", 4, 4900, 100),
]
START = 800_000   # cents


def apply_fill(state, fill, remember=True):
    """The one function both ways use. State is (cash in cents, shares, fills already booked)."""
    cash, shares, seen = state
    fill_id, side, qty, price, fee = fill
    if remember and fill_id in seen:
        if seen[fill_id] != fill:
            raise ValueError(f"{fill_id} came twice with different content")
        return state
    sign = 1 if side == "BUY" else -1
    return cash - sign * qty * price - fee, shares + sign * qty, {**seen, fill_id: fill}


def batch(log, remember=True):
    state = (START, 0, {})
    for fill in log:
        state = apply_fill(state, fill, remember)
    return state


def stream(log, crash_at, way, remember=True):
    """Read one by one. Crash once while handling place `crash_at`.

    way "books first": the books are saved, then the crash comes before the place is saved.
    way "place first": the place is saved, then the crash comes before the books are saved.
    way "together": both are saved in one step, and the crash comes just before it.
    """
    saved_state, saved_place, crashed, sent = (START, 0, {}), 0, False, []
    while saved_place < len(log):
        place = saved_place
        new = apply_fill(saved_state, log[place], remember)
        crash = place == crash_at and not crashed
        if way == "books first":
            saved_state = new
            if log[place][0] == "F3":
                sent.append("H3")          # a message to the broker leaves the machine
            if crash:
                crashed = True
                continue
            saved_place = place + 1
        elif way == "place first":
            saved_place = place + 1
            if crash:
                crashed = True
                continue
            saved_state = new
        else:
            if crash:
                crashed = True
                continue
            saved_state, saved_place = new, place + 1
    return saved_state, sent


def recount(log):
    """Separate check: sort the fills into a table of different IDs and add up columns."""
    table = {f[0]: f for f in log}.values()
    bought = sum(q for _, s, q, _, _ in table if s == "BUY")
    sold = sum(q for _, s, q, _, _ in table if s == "SELL")
    paid = sum(q * p for _, s, q, p, _ in table if s == "BUY")
    got = sum(q * p for _, s, q, p, _ in table if s == "SELL")
    return START - paid + got - sum(f[4] for f in table), bought - sold


def show(name, state):
    print(f"  {name}: cash {state[0] / 100:.2f}, shares {state[1]}")


def bar(events, end, wait):
    """One bar that ends at `end`. It closes once an event at `end + wait` or later has been seen."""
    newest, inside, late, closed_by = 0, 0, 0, None
    for happened, shares in events:
        if happened < end:
            if closed_by is None:
                inside += shares
            else:
                late += shares
        newest = max(newest, happened)
        if closed_by is None and newest - wait >= end:
            closed_by = happened
    return inside, late, closed_by


def main():
    night = batch(LOG)
    assert night[:2] == recount(LOG)
    print("the log")
    show("at night", night)
    for way in ("together", "books first", "place first"):
        state, sent = stream(LOG, 3, way)
        show(f"as it arrives, {way}, IDs remembered", state)
        if way == "books first":
            print("    messages H3 sent:", len(sent))
    assert stream(LOG, 3, "together")[0] == night == stream(LOG, 3, "books first")[0]
    show("as it arrives, books first, no memory of IDs", stream(LOG, 3, "books first", remember=False)[0])
    try:
        apply_fill(night, ("F1", "BUY", 10, 5020, 100))
        raise AssertionError("a changed repeat was accepted")
    except ValueError as err:
        print("  F1 again at another price:", err)

    # Seconds after 10:00:00, in the order in which the messages arrive. The bar is the first minute.
    trades = [(12, 30), (58, 20), (62, 70), (57, 50), (66, 10), (59, 40)]
    arrived = [12, 58, 62, 63, 66, 69]
    print("the bar from 10:00 to 10:01")
    print("  by arrival time:", sum(q for (_, q), a in zip(trades, arrived) if a < 60))
    for wait in (5, 6, 7):
        print(f"  waiting {wait} seconds: in time, late =", bar(trades, 60, wait)[:2])
    print("  complete:", sum(q for t, q in trades if t < 60))

    # F1 is corrected from 50.00 to 50.20 the next day: one entry takes it back, one books it again.
    entries = [("take back", 10 * 5000 + 100), ("book again", -(10 * 5020 + 100))]
    print("correction entries:", [(n, v / 100) for n, v in entries], "together", sum(v for _, v in entries) / 100)
    print("S03 parity_stream.py PASS")


if __name__ == "__main__":
    main()
