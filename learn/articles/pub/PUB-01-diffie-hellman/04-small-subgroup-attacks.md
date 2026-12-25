---
id: PUB-01.04
title: "Small-subgroup attacks"
level: L6
hard: true
prereqs: [PUB-01.03]
cues: ["small subgroup confinement", "Lim Lee attack", "validate public key", "invalid public value"]
---

Suppose $p-1$ has small factors and Alice reuses her secret $a$. Mallory sends a value $h$ of small order $r$ instead of $g^b$. The "shared secret" $h^a$ can take only $r$ values, so Alice's reply reveals $a \bmod r$. Repeat with other small factors and combine with the Chinese remainder theorem.

Defences: a safe prime, reject 0, 1 and $p-1$, check $h^q = 1$ for the subgroup order $q$, and do not reuse secrets.

#### Example

```python
from math import isqrt
def is_prime(n):
    return n > 1 and all(n % d for d in range(2, isqrt(n) + 1))

small = [7, 11, 13, 17, 19, 23]
base = 2 * 7 * 11 * 13 * 17 * 19 * 23
p = next(base * k + 1 for k in range(1, 500) if is_prime(base * k + 1))
secret = 3141592
x, mod = 0, 1
for r in small:
    h = next(pow(c, (p - 1) // r, p) for c in range(2, p) if pow(c, (p - 1) // r, p) != 1)
    reply = pow(h, secret, p)
    residue = next(i for i in range(r) if pow(h, i, p) == reply)
    x += mod * ((residue - x) * pow(mod, -1, r) % r)
    mod *= r
print(mod > secret, x == secret)
```

```output
True True
```

The secret came out whole, from six bad messages.

> [!watch] Skipping checks on received values
> They are attacker input.

### Check yourself

<details class="answer">
<summary>What does one bad value of order r leak?</summary>

The secret modulo r.
</details>

<details class="answer">
<summary>Why does a safe prime help?</summary>

There are no small subgroups beyond order 2.
</details>
