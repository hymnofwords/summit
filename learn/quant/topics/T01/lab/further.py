"""Two interview games worked out exactly, and what a hint is worth."""
from fractions import Fraction as F
from itertools import product

# Game 1: two dice, you may buy the total at a price. What changes if one player sees one die?
rolls = list(product(range(1, 7), repeat=2))
print("fair price of the total of two dice:", F(sum(a + b for a, b in rolls), 36))
for seen in (1, 3, 6):
    group = [a + b for a, b in rolls if a == seen]
    print(f"  after seeing a {seen}: {sum(group) / len(group)}")
for spread in (0, 1, 2):
    bid, ask = 7 - F(spread, 2), 7 + F(spread, 2)
    gain = sum(max(F(a) + F(7, 2) - ask, bid - a - F(7, 2), 0) for a in range(1, 7)) / 6
    print(f"  you quote {float(bid)} at {float(ask)}: the player who sees one die earns {float(gain):.3f} per round")

# Game 2: roll up to three times, keep the last roll. When do you stop?
value = F(7, 2)
print("\none roll left:", float(value))
for left in (2, 3):
    keep = [r for r in range(1, 7) if r > value]
    value = sum(max(F(r), value) for r in range(1, 7)) / 6
    print(f"{left} rolls left: keep {keep}, worth {float(value):.4f}")

# Game 3: the highest of two hidden cards wins; you see yours and may swap it once for a new one (cards 1 to 10, with replacement)
def win(limit_a, limit_b):
    def dist(limit):
        p = [F(0)] * 11
        for first in range(1, 11):
            if first >= limit:
                p[first] += F(1, 10)
            else:
                for second in range(1, 11):
                    p[second] += F(1, 100)
        return p
    a, b = dist(limit_a), dist(limit_b)
    return sum(a[i] * b[j] * (F(1) if i > j else F(1, 2) if i == j else 0) for i in range(1, 11) for j in range(1, 11))

print("\nswap below a limit: my chance against an opponent with limit 6")
print("  " + "  ".join(f"{k}: {float(win(k, 6)):.3f}" for k in range(4, 10)))
best = {k: max(range(1, 11), key=lambda m: win(m, k)) for k in range(1, 11)}
print("best answer to each limit of the opponent:", best)
