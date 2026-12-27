"""How to test a fast function against a slow one, and how to measure its growth."""
import random
import time
import tracemalloc
from collections import deque


def simple(x, w):
    return [max(x[i - w + 1:i + 1]) for i in range(w - 1, len(x))]


def suspect(x, w):
    """Stores values instead of positions."""
    out, q = [], deque()
    for i, v in enumerate(x):
        while q and q[-1] <= v:
            q.pop()
        q.append(v)
        if i >= w and len(q) > 1 and q[0] == x[i - w]:      # "the oldest value leaves"
            q.popleft()
        if i >= w - 1:
            out.append(q[0])
    return out


def correct(x, w):
    out, q = [], deque()
    for i, v in enumerate(x):
        while q and x[q[-1]] <= v:
            q.pop()
        q.append(i)
        if q[0] <= i - w:
            q.popleft()
        if i >= w - 1:
            out.append(x[q[0]])
    return out


def first_failure(f, values, tries, rng):
    for k in range(1, tries + 1):
        x = values(rng, rng.randint(1, 30))
        w = rng.randint(1, len(x))
        if f(x, w) != simple(x, w):
            return k, x, w
    return None


def shrink(f, x, w):
    """Remove values and lower the numbers as long as the error remains."""
    bad = lambda y, v: 1 <= v <= len(y) and f(y, v) != simple(y, v)
    again = True
    while again:
        again = False
        for y, v in [(x[:i] + x[i + 1:], v) for i in range(len(x)) for v in (w, w - 1)] + [(x, w - 1)] + [(x[:i] + [x[i] - 1] + x[i + 1:], w) for i in range(len(x)) if x[i] > 0]:
            if bad(y, v):
                x, w, again = y, v, True
                break
    return x, w


floats = lambda rng, n: [rng.random() for _ in range(n)]
few = lambda rng, n: [rng.randint(0, 3) for _ in range(n)]
print("version that stores values, test with 20,000 random lists")
print("  decimal numbers:   ", first_failure(suspect, floats, 20_000, random.Random(1)) or "no difference")
found = first_failure(suspect, few, 20_000, random.Random(1))
print(f"  whole numbers 0-3:  difference in list {found[0]}, {len(found[1])} values, window {found[2]}")
x, w = shrink(suspect, found[1], found[2])
print(f"  made smaller:       {x}, window {w}: fast {suspect(x, w)}, right {simple(x, w)}")
print("version that stores positions:", first_failure(correct, few, 20_000, random.Random(2)) or "no difference in 20,000 lists")

print("\nseconds when the length doubles, window = length / 10, falling values (best of 5)")
print("   length      simple   ratio       queue   ratio")
last = None
for n in (2_000, 4_000, 8_000, 16_000):
    x, row = list(range(n, 0, -1)), []
    for f in (simple, correct):
        best = 9e9
        for _ in range(5):
            t = time.perf_counter()
            f(x, n // 10)
            best = min(best, time.perf_counter() - t)
        row.append(best)
    r = [a / b for a, b in zip(row, last)] if last else [float("nan")] * 2
    print(f"{n:9,}   {row[0]:9.4f}   {r[0]:5.1f}   {row[1]:9.4f}   {r[1]:5.1f}")
    last = row

print("\nlargest extra memory for 200,000 values, window 20,000, result not kept")


def stream(x, w):
    q = deque()
    for i, v in enumerate(x):
        while q and x[q[-1]] <= v:
            q.pop()
        q.append(i)
        if q[0] <= i - w:
            q.popleft()


rng = random.Random(3)
for name, x in (("random", [rng.random() for _ in range(200_000)]), ("falling", list(range(200_000, 0, -1))), ("rising", list(range(200_000)))):
    tracemalloc.start()
    stream(x, 20_000)
    print(f"  {name:8} {tracemalloc.get_traced_memory()[1] / 1024:8.0f} KB")
    tracemalloc.stop()
