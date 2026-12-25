---
id: PUB-03.04
title: "How curve code fails"
level: L6
hard: true
prereqs: [PUB-03.03]
cues: ["invalid curve attack", "point validation", "cofactor", "timing attack ECC"]
---

- **Invalid point:** the addition formulas do not use $b$. A point from another curve is processed happily, and that curve may have tiny subgroups.
- **Small cofactor:** some curves have a few points of small order to reject or clear.
- **Missing checks:** infinity, coordinates out of range.
- **Timing:** secret-dependent branches.

#### Example: leak a key through points on other curves

```python
p, a = 1009, 2
def add(P, Q):
    if P is None or Q is None:
        return P or Q
    if P[0] == Q[0] and (P[1] + Q[1]) % p == 0:
        return None
    m = (3 * P[0]**2 + a) * pow(2 * P[1], -1, p) if P == Q else (Q[1] - P[1]) * pow(Q[0] - P[0], -1, p)
    x = (m * m - P[0] - Q[0]) % p
    return x, (m * (P[0] - x) - P[1]) % p

def mul(k, P):
    R = None
    while k:
        if k & 1:
            R = add(R, P)
        P, k = add(P, P), k >> 1
    return R

secret = 4321
found = {}
for r in (3, 5, 7, 11, 13):
    for x in range(p):
        for y in range(1, 60):
            P = (x, y)
            if mul(r, P) is None:
                reply = mul(secret, P)
                i = next(i for i in range(r) if mul(i, P) == reply)
                found[r] = i
                break
        if r in found:
            break
x, mod = 0, 1
for r, i in found.items():
    x += mod * ((i - x) * pow(mod, -1, r) % r)
    mod *= r
print(sorted(found), x == secret)
```

```output
[3, 5, 7, 11, 13] True
```

The server never checked that the points were on its curve. One line stops it: test $y^2 = x^3 + ax + b$.

> [!watch] Trusting a received point
> Validate it, or use a design such as X25519 that is safe by construction.

### Check yourself

<details class="answer">
<summary>Why does a wrong-curve point work at all?</summary>

The formulas never use b.
</details>

<details class="answer">
<summary>What does each small-order point reveal?</summary>

The secret modulo that order.
</details>
