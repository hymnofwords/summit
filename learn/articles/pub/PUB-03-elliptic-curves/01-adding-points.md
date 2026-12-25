---
id: PUB-03.01
title: "Adding points on a curve"
level: L5
hard: false
prereqs: []
cues: ["point addition", "point doubling", "point at infinity", "elliptic curve group"]
---

Over ordinary numbers: draw a line through $P$ and $Q$, find the third crossing, flip it over the x axis. That is $P + Q$. To double $P$, use the tangent. A vertical line meets "the point at infinity", which acts as zero. With these rules the points form a group.

Modulo a prime there is no picture, but the formulas are the same: slope $\lambda = (y_2 - y_1)/(x_2 - x_1)$ or $(3x^2 + a)/(2y)$, then $x_3 = \lambda^2 - x_1 - x_2$ and $y_3 = \lambda(x_1 - x_3) - y_1$.

#### Example: every point of a small curve

```python
p, a, b = 17, 2, 2
points = [(x, y) for x in range(p) for y in range(p) if (y * y - x**3 - a * x - b) % p == 0]

def add(P, Q):
    if P is None:
        return Q
    if Q is None:
        return P
    if P[0] == Q[0] and (P[1] + Q[1]) % p == 0:
        return None
    if P == Q:
        m = (3 * P[0] ** 2 + a) * pow(2 * P[1], -1, p)
    else:
        m = (Q[1] - P[1]) * pow(Q[0] - P[0], -1, p)
    x = (m * m - P[0] - Q[0]) % p
    return x, (m * (P[0] - x) - P[1]) % p

G, P, seen = (5, 1), None, []
for _ in range(19):
    P = add(P, G)
    seen.append(P)
print(len(points) + 1, seen[:3], seen[-1])
```

```output
19 [(5, 1), (6, 3), (10, 6)] None
```

18 points plus infinity make 19, a prime, so $G$ generates them all and $19G$ is infinity.

> [!watch] Forgetting infinity and the doubling case
> The formulas divide by zero.

### Check yourself

<details class="answer">
<summary>What is the inverse of (x, y)?</summary>

(x, −y).
</details>

<details class="answer">
<summary>Which formula is used when P equals Q?</summary>

The tangent slope.
</details>
