"""Rolling maximum, a price-level index, a search tree, a currency graph and a small dynamic programme."""
import heapq
import random
from bisect import bisect_left, insort
from collections import deque
from itertools import product
from math import log


def rolling_simple(x, w):
    """Reference: look at every value of every window."""
    return [max(x[i - w + 1:i + 1]) for i in range(w - 1, len(x))]


def rolling_memory(x, w):
    """Remember the maximum; look again only when it leaves the window. Returns result and values looked at."""
    out, best, looked = [], None, 0
    for i in range(len(x)):
        looked += 1
        if best is None or x[i] >= x[best]:
            best = i
        elif best <= i - w:
            best = max(range(i - w + 1, i + 1), key=lambda k: (x[k], k))
            looked += w
        if i >= w - 1:
            out.append(x[best])
    return out, looked


def rolling_queue(x, w):
    """Keep only values that can still become the maximum. Returns result and values looked at."""
    out, q, looked = [], deque(), 0
    for i, v in enumerate(x):
        looked += 1
        while q and x[q[-1]] <= v:                          # smaller and older: can never win again
            q.pop()
            looked += 1
        q.append(i)
        if q[0] <= i - w:
            q.popleft()
        if i >= w - 1:
            out.append(x[q[0]])
    return out, looked


rng = random.Random(1)
for _ in range(3000):                                       # small, with many equal values: the nasty cases
    x = [rng.randint(0, 4) for _ in range(rng.randint(1, 14))]
    w = rng.randint(1, len(x))
    assert rolling_simple(x, w) == rolling_memory(x, w)[0] == rolling_queue(x, w)[0]
print("rolling maximum, 20,000 values, window 500: values looked at")
walk = [0.0]
for _ in range(19_999):
    walk.append(walk[-1] + rng.gauss(0, 1))
for name, x in (("random walk", walk), ("always falling", list(range(20_000, 0, -1)))):
    print(f"  {name:15} simple {500 * 19_501:>10,}   memory {rolling_memory(x, 500)[1]:>10,}   queue {rolling_queue(x, 500)[1]:>7,}")


class HeapSide:
    """Best (highest) price of one side. Deleted prices stay in the heap until they reach the top."""
    def __init__(self):
        self.size, self.heap = {}, []

    def change(self, price, by):
        if price not in self.size:
            self.size[price] = 0
            heapq.heappush(self.heap, -price)
        self.size[price] += by
        if self.size[price] == 0:
            del self.size[price]

    def best(self):
        while self.heap and -self.heap[0] not in self.size:
            heapq.heappop(self.heap)
        return -self.heap[0] if self.heap else None


class SortedSide:
    """The same with a sorted list: also knows the best five levels."""
    def __init__(self):
        self.size, self.prices = {}, []

    def change(self, price, by):
        if price not in self.size:
            insort(self.prices, price)
        self.size[price] = self.size.get(price, 0) + by
        if self.size[price] == 0:
            del self.size[price]
            del self.prices[bisect_left(self.prices, price)]

    def best(self):
        return self.prices[-1] if self.prices else None


a, b, truth, most = HeapSide(), SortedSide(), {}, 0
for step in range(50_000):
    p = 1000 + rng.randint(-20, 20) if rng.random() < 0.5 or not truth else max(truth)
    by = -truth[p] if p in truth and rng.random() < 0.7 else rng.randint(1, 9)
    truth[p] = truth.get(p, 0) + by
    if truth[p] == 0:
        del truth[p]
    a.change(p, by)
    b.change(p, by)
    assert a.best() == b.best() == (max(truth) if truth else None)
    most = max(most, len(a.heap))
print(f"\nprice levels: 50,000 changes, all three agree after every one; heap held up to {most} entries for at most 41 prices")


def height(keys, balanced):
    """Height of a search tree after inserting keys; balanced = AVL rotations."""
    H = lambda n: n[3] if n else 0

    def fix(n):
        n[3] = 1 + max(H(n[1]), H(n[2]))
        return n

    def turn(n, side):                                      # the child on `side` moves up
        c = n[side]
        n[side], c[3 - side] = c[3 - side], n
        fix(n)
        return fix(c)

    def put(n, k):
        if n is None:
            return [k, None, None, 1]
        side = 1 if k < n[0] else 2
        n[side] = put(n[side], k)
        fix(n)
        if balanced and H(n[side]) - H(n[3 - side]) > 1:
            if H(n[side][3 - side]) > H(n[side][side]):
                n[side] = turn(n[side], 3 - side)
            n = turn(n, side)
        return n

    root = None
    for k in keys:
        root = put(root, k)
    return root[3]


print("\nheight of a search tree with 800 prices")
mixed = rng.sample(range(800), 800)
print(f"  random order: {height(mixed, False)}, with rotations {height(mixed, True)};  sorted order: {height(range(800), False)}, with rotations {height(range(800), True)}")

rates = {("EUR", "USD"): 1.1000, ("USD", "EUR"): 0.9088, ("USD", "JPY"): 150.00, ("JPY", "USD"): 0.006640,
         ("EUR", "JPY"): 165.40, ("JPY", "EUR"): 0.006040, ("EUR", "GBP"): 0.8500, ("GBP", "EUR"): 1.1760, ("GBP", "USD"): 1.2930, ("USD", "GBP"): 0.7710}


def best_chain(start, goal, rates):
    """Bellman-Ford: length of an edge = -log(rate), so the shortest way is the largest product."""
    names = {c for pair in rates for c in pair}
    far, before = {c: float("inf") for c in names}, {}
    far[start] = 0.0
    for lap in range(len(names)):
        changed = False
        for (f, t), r in rates.items():
            if far[f] - log(r) < far[t] - 1e-12:
                far[t], before[t], changed = far[f] - log(r), f, True
        if not changed:
            break
    if changed:
        return None                                         # still improving after n laps: a circle that earns money
    way = [goal]
    while way[-1] != start:
        way.append(before[way[-1]])
    return way[::-1], 2.718281828459045 ** -far[goal]


print("\nGBP to JPY:", best_chain("GBP", "JPY", rates), "| via USD only:", round(1.2930 * 150, 2))
print("with GBP/USD at 1.2990:", best_chain("GBP", "JPY", rates | {("GBP", "USD"): 1.2990}))


def best_trades(p, fee):
    """Largest profit, holding 0 or 1 unit, fee per purchase."""
    cash, hold = 0.0, float("-inf")
    for v in p:
        cash, hold = max(cash, hold + v), max(hold, cash - v - fee)
    return cash


def every_way(p, fee):
    best = 0.0
    for pos in product((0, 1), repeat=len(p) - 1):          # position held overnight
        gain = sum(h * (b - a) for h, a, b in zip(pos, p, p[1:]))
        best = max(best, gain - fee * sum(h and not k for k, h in zip((0,) + pos, pos)))
    return best


for _ in range(300):
    p = [rng.randint(1, 12) for _ in range(rng.randint(2, 9))]
    assert abs(best_trades(p, 2) - every_way(p, 2)) < 1e-9
print("\nbest trades with hindsight, prices 10 13 12 16 9 14, fee 2:", best_trades([10, 13, 12, 16, 9, 14], 2), "| 300 random cases agree with trying all ways")
