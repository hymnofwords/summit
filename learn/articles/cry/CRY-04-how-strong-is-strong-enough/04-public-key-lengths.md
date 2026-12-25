---
id: CRY-04.04
title: "Public-key lengths and fair comparison"
level: L3
hard: false
prereqs: [CRY-04.01]
cues: ["RSA key size", "why RSA keys are so long", "3072 bit RSA equals 128", "key size comparison", "factoring records"]
---

A 128-bit cipher key and a 128-bit RSA key are not equal. Public keys are attacked by solving a mathematical problem, such as **factoring**, and those attacks are far faster than trying everything. They are **sub-exponential**: cost grows more slowly than $2^n$. So public keys must be much longer.

| security | cipher key | RSA or classic Diffie–Hellman | elliptic curve |
|---:|---:|---:|---:|
| 112 | (3DES, retired) | 2048 | 224 |
| 128 | 128 | 3072 | 256 |
| 192 | 192 | 7680 | 384 |
| 256 | 256 | 15360 | 512 |

These follow NIST's tables. Elliptic curves stay short because no sub-exponential attack is known on well-chosen curves.

#### Example: estimate the factoring cost

The best general method, the number field sieve, has a cost formula. Its constants ignored, it gives a feel for the curve:

```python
from math import exp, log
def bits(n):
    L = n * log(2)
    return (64 / 9) ** (1 / 3) * L ** (1 / 3) * log(L) ** (2 / 3) / log(2)

for n in (1024, 2048, 3072):
    print(n, round(bits(n)))
```

```output
1024 87
2048 117
3072 139
```

The numbers run a little above the official ones, because the formula drops small terms. Notice the shape: tripling the key length adds far less than triple the security.

### Choosing a size

Ask two things: **how long** must the secret last, and **who** wants it. Records in 1996 were about 129 digits; the public record is now RSA-896 (reported September 2026). Schneier's advice was to be conservative, because predictions have been wrong. A large quantum computer would break RSA and curves outright, so the answer there is new methods, not longer keys.

> [!watch] Comparing raw bit counts across families
> Compare security levels.

> [!watch] Picking today's minimum for long-lived secrets
> Add margin, or plan replacement.

### Check yourself

<details class="answer">
<summary>Which RSA size matches AES-128?</summary>

3072 bits.
</details>

<details class="answer">
<summary>Why are elliptic-curve keys shorter?</summary>

No fast shortcut like the sieve is known for them.
</details>
