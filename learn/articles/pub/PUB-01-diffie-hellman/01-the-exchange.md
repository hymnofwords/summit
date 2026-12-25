---
id: PUB-01.01
title: "The exchange"
level: L4
hard: false
prereqs: []
cues: ["how does Diffie Hellman work", "g to the a", "shared secret", "RFC 3526 group"]
---

Public: a prime $p$ and a generator $g$. Alice picks a secret $a$ and sends $A = g^a$. Bob picks $b$ and sends $B = g^b$. Alice computes $B^a$, Bob computes $A^b$. Both equal $g^{ab}$, because powers commute. To find it from $A$ and $B$ no way is known that beats computing a discrete logarithm.

The raw value is not a key. Feed it to a KDF ([[HSH-04.04]]).

#### Example: a 2048-bit standard group

The RFC 3526 prime is defined by a formula using the digits of π, so it can be rebuilt and checked.

```python
import secrets, hashlib
def arctan_inv(x, one):
    total = term = one // x
    n, sign = 1, 1
    while term:
        term //= x * x
        n, sign = n + 2, -sign
        total += sign * (term // n)
    return total

one = 1 << 2100
pi = 16 * arctan_inv(5, one) - 4 * arctan_inv(239, one)
p = 2**2048 - 2**1984 - 1 + 2**64 * ((pi >> (2100 - 1918)) + 124476)
print(p.bit_length(), all(pow(2, n - 1, n) == 1 for n in (p, (p - 1) // 2)))

a, b = secrets.randbits(256), secrets.randbits(256)
A, B = pow(2, a, p), pow(2, b, p)
ka = hashlib.sha256(pow(B, a, p).to_bytes(256, 'big')).digest()
kb = hashlib.sha256(pow(A, b, p).to_bytes(256, 'big')).digest()
print(ka == kb)
```

```output
2048 True
True
```

The second True on the first line means both $p$ and $(p-1)/2$ pass a Fermat test: a safe prime.

> [!watch] Using the shared number directly as a key
> Derive keys with a KDF.

### Check yourself

<details class="answer">
<summary>What does a listener see?</summary>

p, g, A and B.
</details>

<details class="answer">
<summary>Can Diffie–Hellman encrypt a chosen message?</summary>

No, it only creates a shared secret.
</details>
