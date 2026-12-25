---
id: ADV-05.04
title: "Secret-sharing MPC: GMW, BGW, Beaver triples and SPDZ"
level: L7
hard: true
prereqs: []
cues: ["GMW", "BGW", "Beaver triple", "SPDZ", "additive secret sharing", "information-theoretic MAC", "MPC multiplication"]
---

Instead of garbling Boolean gates, **secret-sharing MPC** splits every private input $x$ across $n$ parties as shares $[x] = (x_1, \dots, x_n)$ over $\mathbb{F}_p$ (or $\mathbb{F}_2$ for **GMW**!):

- **Addition `[x] + [y]` is completely FREE (zero messages!):** Each party computes $x_i + y_i \bmod p$ locally!
- **Multiply by public constant `c * [x]` is FREE:** Each party computes $c \cdot x_i \bmod p$ locally!
- **Multiplication `[x] * [y]` is the hard part!** It needs **communication**:

### 1. BGW (Ben-Or, Goldwasser, Wigderson, 1988)
Uses **Shamir $t$-of-$n$ shares**: multiplying two degree-$t$ polynomials yields a degree-$2t$ polynomial—requiring **degree reduction** via one round of sharing (`n >= 2t + 1` passive, `n >= 3t + 1` active malicious). **Unconditionally (information-theoretically) secure!**

### 2. Beaver Triples (1991) — Fast Online Multiplication!
Precompute (offline, before inputs are even known!) random secret-shared triples **`([a], [b], [c])`** such that **`c = a * b mod p`**!

To multiply `[x] * [y]` **online**:
1. Parties open **$d = [x] - [a]$** and **$e = [y] - [b]$** (safe! $a$ and $b$ are completely random one-time pads!).
2. Each party computes **locally**:
   $$[x \cdot y] = [c] + d \cdot [b] + e \cdot [a] + d \cdot e$$
   *(Wait—check the algebra! $c + (x-a)b + (y-b)a + (x-a)(y-b) = ab + xb - ab + ya - ab + xy - xb - ya + ab = \mathbf{x y}$! Add $d \cdot e$ to party 1's share only!)*

### 3. SPDZ (Damgård, Pastro, Smart, Zakarias, 2012)
Achieves **malicious security even with a DISHONEST MAJORITY** (all but 1 party can cheat!) by attaching an **unconditionally secure MAC share** `[\alpha * x]` (where global MAC key $\alpha$ is itself secret-shared!). At the end, parties verify $\sum \alpha_i y - \sum m_i = 0$—catching **even a 1-bit cheat** with probability $1 - 1/p$!

### Working Beaver-Triple MPC Multiplication in Python

```python
# For learning only: 3-party additive secret-sharing multiplication via Beaver triple!
import secrets

p = 1000000007

def share(val):
    s1, s2 = secrets.randbelow(p), secrets.randbelow(p)
    s3 = (val - s1 - s2) % p
    return [s1, s2, s3]

def open_val(shares):
    return sum(shares) % p

x, y = 123, 456  # private inputs
sx, sy = share(x), share(y)

# Offline precomputed Beaver triple: c = a * b mod p
a, b = secrets.randbelow(p), secrets.randbelow(p)
c = (a * b) % p
sa, sb, sc = share(a), share(b), share(c)

# Online step 1: compute & open masked differences d = x - a, e = y - b
d = open_val([(sx[i] - sa[i]) % p for i in range(3)])
e = open_val([(sy[i] - sb[i]) % p for i in range(3)])

# Online step 2: each party computes their share of x*y locally (d*e added to party 0 only!)
s_xy = [(sc[i] + d * sb[i] + e * sa[i] + (d * e if i == 0 else 0)) % p for i in range(3)]
print(f"Expected x*y = {x*y}, MPC reconstructed = {open_val(s_xy)}")
```

```output
Expected x*y = 56088, MPC reconstructed = 56088
```

### Check yourself

<details class="answer">
<summary>Why is revealing `d = x - a` and `e = y - b` completely safe during Beaver-triple multiplication?</summary>

Because `a` and `b` are uniformly random secret-shared values used **only once**—acting as exact **one-time pads** that hide `x` and `y` perfectly!
</details>

<details class="answer">
<summary>How does SPDZ protect against malicious parties even when all but one party collude?</summary>

Every shared value carries a secret-shared **information-theoretic MAC** (`alpha * x` under a global secret-shared key `alpha`). Any party trying to tamper with their share breaks the final MAC check except with negligible probability $1/p$.
</details>
