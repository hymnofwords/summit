"""S05 lab: a plain matcher, a fast one, and two that are fast and wrong, on the same tape.

Standard library only. Run from the Summit folder:
    python learn/quant/topics/S05/lab/perf_matcher.py            results that are the same on every run
    python learn/quant/topics/S05/lab/perf_matcher.py --time     times and memory on this computer
"""

import heapq
import random
import sys
import time
import tracemalloc
from collections import deque
from math import ceil

# (message, order ID, quantity, price). A cancel has no quantity or price.
SHEET = [
    ("sell", "S1", 5, 101), ("sell", "S2", 4, 100), ("sell", "S3", 6, 100), ("buy", "B1", 7, 100), ("cancel", "S3", 0, 0),
    ("buy", "B2", 8, 101), ("sell", "S4", 2, 99), ("buy", "B3", 5, 102), ("sell", "S5", 8, 101),
]


class Plain:
    """Easy to read: look at every waiting order each time."""

    def __init__(self, newest_first=False):
        self.waiting, self.count, self.newest_first = [], 0, newest_first

    def handle(self, msg):
        kind, oid, qty, price = msg
        self.count += 1
        if kind == "cancel":
            self.waiting = [o for o in self.waiting if o["id"] != oid]
            return []
        side = 1 if kind == "buy" else -1
        fills = []
        while qty:
            others = [o for o in self.waiting if o["side"] == -side and side * o["price"] <= side * price]
            if not others:
                break
            best = min(others, key=lambda o: (side * o["price"], -o["time"] if self.newest_first else o["time"]))
            take = min(qty, best["left"])
            fills.append((oid, best["id"], take, best["price"]))
            qty -= take
            best["left"] -= take
            if not best["left"]:
                self.waiting.remove(best)
        if qty:
            self.waiting.append({"id": oid, "side": side, "price": price, "left": qty, "time": self.count})
        return fills

    def book(self):
        return {o["id"]: o["left"] for o in self.waiting}


class Fast:
    """Orders wait in a queue for each price. A heap gives the best price."""

    def __init__(self):
        self.queues = {1: {}, -1: {}}
        self.prices = {1: [], -1: []}
        self.where = {}

    def best(self, side):
        heap, queues = self.prices[side], self.queues[side]
        while heap:
            price = -side * heap[0]
            queue = queues.get(price)
            while queue and queue[0][1] == 0:      # cancelled earlier, thrown away now
                queue.popleft()
            if queue:
                return price, queue
            heapq.heappop(heap)
            queues.pop(price, None)
        return None, None

    def handle(self, msg):
        kind, oid, qty, price = msg
        if kind == "cancel":
            order = self.where.pop(oid, None)
            if order:
                order[1] = 0
            return []
        side = 1 if kind == "buy" else -1
        fills = []
        while qty:
            at, queue = self.best(-side)
            if at is None or side * at > side * price:
                break
            order = queue[0]
            take = min(qty, order[1])
            fills.append((oid, order[0], take, at))
            qty -= take
            order[1] -= take
            if not order[1]:
                queue.popleft()
                del self.where[order[0]]
        if qty:
            order = [oid, qty]
            self.where[oid] = order
            if price not in self.queues[side]:
                self.queues[side][price] = deque()
                heapq.heappush(self.prices[side], -side * price)
            self.queues[side][price].append(order)
        return fills

    def book(self):
        return {oid: order[1] for oid, order in self.where.items()}


def run(matcher, tape, skip=()):
    fills, dropped = [], 0
    for i, msg in enumerate(tape):
        if i in skip:
            dropped += 1
        else:
            fills += matcher.handle(msg)
    return fills, dropped


def random_tape(n, seed):
    rng, tape, alive = random.Random(seed), [], []
    for i in range(n):
        if alive and rng.random() < 0.35:
            tape.append(("cancel", alive.pop(rng.randrange(len(alive))), 0, 0))
        else:
            kind = rng.choice(("buy", "sell"))
            tape.append((kind, f"{kind[0].upper()}{i}", rng.randint(1, 10), rng.randint(95, 105) + (-3 if kind == "buy" else 3)))
            alive.append(tape[-1][1])
    return tape


def first_difference(a, b):
    for i in range(max(len(a), len(b))):
        if (a[i] if i < len(a) else None) != (b[i] if i < len(b) else None):
            return i + 1
    return None


def percentile(values, p):
    """The smallest value that at least p percent of all values do not exceed."""
    return sorted(values)[ceil(p * len(values) / 100) - 1]


def measure(make, tape):
    matcher, times = make(), []
    for msg in tape:
        start = time.perf_counter_ns()
        matcher.handle(msg)
        times.append((time.perf_counter_ns() - start) / 1000)
    tracemalloc.start()
    run(make(), tape)
    memory = tracemalloc.get_traced_memory()[1]
    tracemalloc.stop()
    return [percentile(times, p) for p in (50, 95, 99)], memory


def main():
    good, _ = run(Plain(), SHEET)
    print("the lab tape:", good)
    assert run(Fast(), SHEET)[0] == good
    print("  newest first at the same price:", run(Plain(newest_first=True), SHEET)[0][:2])
    print("  cancel lost:", run(Plain(), SHEET, skip={4})[0][2:4])

    same = 0
    for seed in range(30):
        tape = random_tape(2000, seed)
        one, two = Plain(), Fast()
        a, b = run(one, tape)[0], run(two, tape)[0]
        assert first_difference(a, b) is None and one.book() == two.book()
        # Separate check: an order never fills more than it asked for, or after it was cancelled.
        asked, filled, cancelled = {}, {}, set()
        engine = Plain()
        for msg in tape:
            if msg[0] == "cancel":
                cancelled.add(msg[1])
            else:
                asked[msg[1]] = msg[2]
            for new, old, qty, _ in engine.handle(msg):
                assert old not in cancelled
                filled[new] = filled.get(new, 0) + qty
                filled[old] = filled.get(old, 0) + qty
        assert all(filled[o] <= asked[o] for o in filled)
        same += 1
    print(f"random tapes of 2,000 messages with identical fills and waiting orders: {same} of 30")
    tape = random_tape(2000, 0)
    plain = run(Plain(), tape)[0]
    wrong = run(Plain(newest_first=True), tape)[0]
    print(f"  tape 0: {len(plain)} fills. Newest first: first difference at fill {first_difference(plain, wrong)}")
    unnoticed = 0
    for seed in range(30):
        tape = random_tape(2000, seed)
        lossy, dropped = run(Fast(), tape, skip={700, 701, 702})
        assert dropped == 3
        unnoticed += first_difference(run(Fast(), tape)[0], lossy) is None
    print(f"  three messages dropped on each tape: the fills are still identical on {unnoticed} of 30")

    waits = [12] * 184 + [90] * 11 + [2000] * 5
    print("lab waits: mean", sum(waits) / len(waits), "p50, p95, p99", [percentile(waits, p) for p in (50, 95, 99)])
    waiting = (40_000 - 25_000) * 12
    print(f"lab burst: {waiting:,} waiting, the newest waits {waiting / 25_000:.1f} s, clear after {waiting / (25_000 - 10_000):.0f} s more")
    if "--time" in sys.argv:
        for name, make in (("plain", Plain), ("fast", Fast)):
            (p50, p95, p99), memory = measure(make, tape)
            print(f"{name}: p50 {p50:.1f}, p95 {p95:.1f}, p99 {p99:.1f} microseconds, peak memory {memory / 1000:.0f} kB, dropped 0")
    print("S05 perf_matcher.py PASS")


if __name__ == "__main__":
    main()
