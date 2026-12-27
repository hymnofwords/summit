"""Conditional expectation on a small tree, stopping times, and the limit that defines the Ito integral."""
from itertools import product

import numpy as np

print("three days, up 10 or down 8, up has chance 0.4; X = price at the end, start 100")
paths = {p: (100 + sum(10 if s == "U" else -8 for s in p), 0.4 ** p.count("U") * 0.6 ** p.count("D")) for p in product("UD", repeat=3)}
for known in (1, 2):
    for start in product("UD", repeat=known):
        group = [v for p, v in paths.items() if p[:known] == start]
        prob = sum(w for _, w in group)
        print(f"  known {''.join(start):2}: chance {prob:.2f}, average of X there {sum(x * w for x, w in group) / prob:7.2f}")
print(f"  known nothing: {sum(x * w for x, w in paths.values()):.2f}")

print("\nfair walk, stop at +1 or after n steps")
for n in (1, 11, 101, 1001):
    alive = np.zeros(2 * n + 3)
    alive[n + 1] = 1.0
    won = 0.0
    for _ in range(n):
        new = np.zeros_like(alive)
        new[1:] += alive[:-1] / 2
        new[:-1] += alive[1:] / 2
        won += new[n + 2]
        new[n + 2] = 0.0
        alive = new
    left = alive.sum()
    mean_left = (alive * (np.arange(len(alive)) - n - 1)).sum() / left
    print(f"  n = {n:4}: stopped at +1 with chance {won:.4f}; otherwise on average at {mean_left:7.2f}; mean {won + left * mean_left:.4f}")

print("\nsum of W times the next step of W on [0, 1]: mean squared distance between n steps and 2n steps")
rng = np.random.default_rng(5)
fine = rng.standard_normal((40_000, 256)) / 16
for n in (4, 16, 64, 128):
    def total(steps):
        d = fine.reshape(len(fine), steps, -1).sum(2)
        w = np.cumsum(d, axis=1) - d                        # value before the step
        return (w * d).sum(1)
    a, b = total(n), total(2 * n)
    print(f"  n = {n:3}: {np.mean((a - b) ** 2):.5f}   formula 1/(4n) = {1 / (4 * n):.5f}   average square of the sum itself: {np.mean(b**2):.3f}")
