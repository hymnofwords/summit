# Lab solution

```python
from itertools import product

def solve(p, goal=4):
    h = [0.0] * goal + [1.0]                       # chance of reaching the goal from 0, 1, ..., goal
    for _ in range(10_000):
        for i in range(1, goal):
            h[i] = p * h[i + 1] + (1 - p) * h[i - 1]
    return h

def formula(p, start, goal=4):
    if p == 0.5:
        return start / goal
    r = (1 - p) / p
    return (1 - r ** start) / (1 - r ** goal)

def ruin_within(p, rounds, start=2, goal=4):
    d = [0.0] * (goal + 1)
    d[start] = 1.0
    for _ in range(rounds):
        new = [0.0] * (goal + 1)
        new[0], new[goal] = d[0], d[goal]           # stopped stays stopped
        for i in range(1, goal):
            new[i + 1] += p * d[i]
            new[i - 1] += (1 - p) * d[i]
        d = new
    return d[0]

def by_paths(p, rounds=4, start=2, goal=4):
    ruined = 0.0
    for path in product((1, -1), repeat=rounds):
        x, chance = start, 1.0
        for step in path:
            chance *= p if step == 1 else 1 - p
            if 0 < x < goal:
                x += step
        ruined += chance * (x == 0)
    return ruined

for p in (0.45, 0.5):
    h = solve(p)
    print(f"p = {p}: reaching 4 from 1, 2, 3 chips {[round(v, 3) for v in h[1:4]]}   formula from 2: {formula(p, 2):.3f}")
    print("   ruined within 2, 4, 100 rounds:", [round(ruin_within(p, n), 4) for n in (2, 4, 100)], "  all 16 paths:", round(by_paths(p), 4))
```

```text
p = 0.45: reaching 4 from 1, 2, 3 chips [0.18, 0.401, 0.671]   formula from 2: 0.401
   ruined within 2, 4, 100 rounds: [0.3025, 0.4522, 0.599]   all 16 paths: 0.4522
p = 0.5: reaching 4 from 1, 2, 3 chips [0.25, 0.5, 0.75]   formula from 2: 0.500
   ruined within 2, 4, 100 rounds: [0.25, 0.375, 0.5]   all 16 paths: 0.375
```

1. and 2. With p = 0.45 you reach 4 chips with chance **0.401**, so you are ruined with chance 0.599. The two ends stay fixed at 0 and 1 while the middle settles. The formula with r = 0.55 ÷ 0.45 gives the same.
3. After 2 rounds only one path has ruined you, lose and lose: 0.55² = 0.3025. After 4 rounds it is 0.452. After 100 rounds nearly every game is over, and the figure has reached the final 0.599.
4. In 4 rounds you can lose in three ways: two losses at once, or one win and one loss in either order, followed by two losses. That is 0.3025 + 2 × 0.45 × 0.55 × 0.3025 = 0.4522. The list of all 16 paths agrees.
5. At p = 0.5 the game is even and the chance is simply 2 ÷ 4 = **0.5**. A drop of only five points in the win chance costs you ten points in the end. With more chips on the table the same small edge would cost far more, because it works against you in more rounds.
