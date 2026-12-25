---
id: PUB-03.02
title: "Scalar multiplication and ECDH"
level: L5
hard: false
prereqs: [PUB-03.01]
cues: ["double and add", "Montgomery ladder", "ECDH", "curve discrete logarithm"]
---

$kP$ is computed by **double-and-add**, one step per bit of $k$. Its timing depends on the bits, so libraries use a **ladder** that does the same work for 0 and 1.

**ECDH:** Alice sends $aG$, Bob sends $bG$, both get $abG$. The best general attack on a good curve takes about $\sqrt{n}$ steps for group size $n$: 256-bit curves give about 128 bits.

#### Example: break a 40-bit curve logarithm

```python
p = 2**31 - 1
a = 3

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

G = (2, 5)
secret = 98765
target = mul(secret, G)
m = 400
baby, P = {}, None
for j in range(m):
    baby[P] = j
    P = add(P, G)
big = mul(m, G)
minus = (big[0], -big[1] % p)
Q = target
for i in range(m):
    if Q in baby:
        print(i * m + baby[Q] == secret or mul(i * m + baby[Q], G) == target)
        break
    Q = add(Q, minus)
```

```output
True
```

Here $b$ is whatever puts $G$ on the curve; the formulas never use it. At 256 bits this search would take about $2^{128}$ steps.

> [!watch] Using the shared point as a key
> Hash it through a KDF.

### Check yourself

<details class="answer">
<summary>Why can curve keys be short?</summary>

Only square-root attacks are known on good curves.
</details>

<details class="answer">
<summary>Why a ladder?</summary>

So timing does not depend on secret bits.
</details>
