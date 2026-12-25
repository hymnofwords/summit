---
id: CRY-07.04
title: "Discrete logarithms"
level: L6
hard: true
prereqs: [CRY-07.03]
cues: ["baby step giant step", "Pohlig-Hellman", "index calculus", "discrete logarithm problem"]
---

Given $g$, $p$ and $h = g^x$, find $x$.

- **Baby-step giant-step:** store $g^j$ for small $j$, then jump from $h$ in big steps until a match. About $\sqrt{q}$ time and memory, for a group of order $q$.
- **Pollard rho:** the same time, almost no memory.
- **Pohlig–Hellman:** if the order factors into small pieces, solve in each piece and combine.
- **Index calculus:** for numbers mod $p$, much faster. Most of the work depends only on $p$, so one huge computation serves every user of that prime. Fields of size $2^n$ are weaker still.

A 795-bit logarithm modulo a prime was computed in 2019.

#### Example: a smooth order falls at once

```python
from math import isqrt, prod
def bsgs(g, h, order, p):
    m = isqrt(order) + 1
    table = {pow(g, j, p): j for j in range(m)}
    step = pow(g, -m, p)
    for i in range(m):
        if h in table:
            return i * m + table[h]
        h = h * step % p

def is_prime(n):
    return n > 1 and all(n % d for d in range(2, isqrt(n) + 1))

small = [2, 3, 5, 7, 11, 13, 17, 19, 23]
p = next(prod(small) * k + 1 for k in range(1, 200) if is_prime(prod(small) * k + 1) and all(k % s for s in small))
k = (p - 1) // prod(small)
factors = small + ([k] if k > 1 else [])
g = next(g for g in range(2, p) if all(pow(g, (p - 1) // f, p) != 1 for f in small + [d for d in range(2, k + 1) if k % d == 0 and is_prime(d)]))
secret = 123456789 % (p - 1)
h = pow(g, secret, p)
x, mod = 0, 1
for f in factors:
    r = bsgs(pow(g, (p - 1) // f, p), pow(h, (p - 1) // f, p), f, p)
    x += mod * ((r - x) * pow(mod, -1, f) % f)
    mod *= f
print(x % mod == secret % mod)
```

```output
True
```

Instead of one search of size $p$, there are a few tiny ones. So groups use an order with a large prime factor.

> [!watch] A group whose order is all small primes
> The logarithm falls in pieces.

> [!watch] Everybody sharing a short prime
> One precomputation breaks them all.

### Check yourself

<details class="answer">
<summary>Time for baby-step giant-step in a group of order 2^60?</summary>

About 2^30.
</details>

<details class="answer">
<summary>Which attack uses the factors of the order?</summary>

Pohlig–Hellman.
</details>
